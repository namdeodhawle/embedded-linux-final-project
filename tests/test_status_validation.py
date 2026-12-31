#!/usr/bin/env python3
"""Regression tests for Sprint 3 client-evidence validation (synthetic fixtures)."""
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

VALIDATOR = Path(__file__).resolve().parents[1] / "scripts" / "validate-status.py"

class ValidationTests(unittest.TestCase):
    def check(self, second_changes, expected):
        base = {"timestamp": "2026-12-31T00:00:00Z", "cpu_percent": 1.0,
                "memory_percent": 50.0, "uptime_seconds": 10.0}
        second = dict(base, timestamp="2026-12-31T00:00:07Z", uptime_seconds=17.0)
        second.update(second_changes)
        with tempfile.TemporaryDirectory() as tmp:
            a, b = Path(tmp) / "a.json", Path(tmp) / "b.json"
            a.write_text(json.dumps(base))
            b.write_text(json.dumps(second))
            result = subprocess.run([sys.executable, str(VALIDATOR), str(a), str(b)],
                                    capture_output=True, text=True)
        self.assertEqual(result.returncode, expected, result.stderr)

    def test_valid(self): self.check({}, 0)
    def test_out_of_range(self): self.check({"cpu_percent": 101}, 1)
    def test_boolean(self): self.check({"memory_percent": True}, 1)
    def test_nonfinite(self): self.check({"uptime_seconds": float("nan")}, 1)
    def test_no_uptime_progress(self): self.check({"uptime_seconds": 10}, 1)
    def test_no_timestamp_progress(self): self.check({"timestamp": "2026-12-31T00:00:00Z"}, 1)
    def test_invalid_timestamp(self): self.check({"timestamp": "bad"}, 1)

if __name__ == "__main__":
    unittest.main(verbosity=2)
