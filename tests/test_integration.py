#!/usr/bin/env python3
"""Linux-host integration tests. These are not BeagleBone hardware tests."""
import concurrent.futures
import json
from datetime import datetime
import os
from pathlib import Path
import socket
import subprocess
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]

def request(port, payload=b"STATUS\n"):
    with socket.create_connection(("127.0.0.1", port), timeout=3) as s:
        s.sendall(payload)
        data = b""
        while not data.endswith(b"\n"):
            chunk = s.recv(512)
            if not chunk:
                break
            data += chunk
        return data

def check_sample(data):
    row = json.loads(data)
    datetime.strptime(row["timestamp"], "%Y-%m-%dT%H:%M:%SZ")
    assert 0 <= row["cpu_percent"] <= 100
    assert 0 <= row["memory_percent"] <= 100
    assert row["uptime_seconds"] >= 0
    return row

def main():
    with socket.socket() as s:
        s.bind(("127.0.0.1", 0))
        port = s.getsockname()[1]
    with tempfile.TemporaryDirectory(prefix="health-monitor-it-") as tmp:
        log = Path(tmp) / "health.log"
        proc = subprocess.Popen(
            [str(ROOT / "out/health-server"), "--port", str(port), "--interval",
             "1", "--log", str(log), "--max-log", "256"],
            stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
        try:
            for _ in range(60):
                try:
                    payload = request(port)
                    if payload.startswith(b"{"):
                        check_sample(payload)
                        break
                except (OSError, ValueError):
                    pass
                if proc.poll() is not None:
                    raise AssertionError("server exited early")
                time.sleep(.1)
            else:
                raise AssertionError("no first sample")
            print("PASS: TCP reply contains valid live CPU, RAM and uptime")
            result = subprocess.check_output([str(ROOT / "out/health-client"),
                                              "127.0.0.1", str(port)], text=True)
            check_sample(result)
            print("PASS: compiled C client")
            with socket.create_connection(("127.0.0.1", port), timeout=3) as s:
                s.sendall(b"STA")
                time.sleep(.05)
                s.sendall(b"TUS\n")
                data = b""
                while not data.endswith(b"\n"):
                    chunk = s.recv(512)
                    if not chunk:
                        break
                    data += chunk
                check_sample(data)
            print("PASS: fragmented request")
            check_sample(request(port, b"STATUS\r\n"))
            check_sample(request(port, b"STATUS\nSTATUS\n"))
            print("PASS: CRLF and first-line framing")
            assert request(port, b"HELLO\n").startswith(b"ERROR")
            assert request(port, b"x"*31).startswith(b"ERROR")
            print("PASS: invalid and oversized requests")
            with socket.create_connection(("127.0.0.1", port), timeout=3):
                pass
            with concurrent.futures.ThreadPoolExecutor(max_workers=4) as pool:
                for data in pool.map(lambda _: request(port), range(12)):
                    check_sample(data)
            print("PASS: disconnect recovery and 12 queued client requests")
            for _ in range(70):
                if log.exists() and Path(str(log)+".1").exists():
                    break
                time.sleep(.1)
            else:
                raise AssertionError("log did not rotate")
            for f in (log, Path(str(log)+".1")):
                assert 0 < f.stat().st_size <= 256
                for row in f.read_text().splitlines():
                    check_sample(row)
            print("PASS: timestamped log records and two-file size bound")
            with socket.create_connection(("127.0.0.1", port), timeout=3) as idle:
                idle.settimeout(3.5)
                assert idle.recv(512) == b""
            check_sample(request(port))
            print("PASS: idle client timeout and subsequent service")
            proc.terminate()
            assert proc.wait(timeout=4) == 0
            print("PASS: graceful SIGTERM shutdown")
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
            out, err = proc.communicate()
            if proc.returncode != 0:
                print(out, err)
    assert subprocess.run([str(ROOT/"out/health-server"), "--port", "0"],
                          capture_output=True).returncode == 2
    for invalid in ("0", "65536", "-1", "not-a-port"):
        assert subprocess.run([str(ROOT/"out/health-client"), "127.0.0.1", invalid],
                              capture_output=True).returncode == 2
    print("PASS: CLI validation (server and client)")
    print("All Linux-host integration tests passed.")

if __name__ == "__main__":
    main()
