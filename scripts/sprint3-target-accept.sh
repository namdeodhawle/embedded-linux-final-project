#!/bin/sh
# Run only ON the BeagleBone, as root from the authenticated serial console.
# Tests production service read-only; tests rotation in an isolated tmp directory.
set -eu
[ "$(id -u)" -eq 0 ] || { echo 'Run as root on the board'; exit 1; }
model="$(tr -d '\000' </proc/device-tree/model)"
case "$model" in *BeagleBone*Black*) ;; *) echo "Unexpected hardware: $model"; exit 1;; esac
arch="$(uname -m)"
case "$arch" in arm*) ;; *) echo "Unexpected architecture: $arch"; exit 1;; esac
. /etc/os-release
[ "${ID:-}" = poky ] || { echo "Unexpected OS ID: ${ID:-unknown} (expected poky)"; exit 1; }
echo '=== Physical target acceptance ==='
date -u '+UTC %Y-%m-%d %H:%M:%S'
printf 'Board: %s\nArchitecture: %s\nOS: %s\nKernel: %s\n' "$model" "$arch" "${PRETTY_NAME:-$ID}" "$(uname -r)"
printf 'Boot ID: '; cat /proc/sys/kernel/random/boot_id
printf 'Root filesystem: '; awk '$2=="/"{print $1,$3; exit}' /proc/mounts
echo '=== Network ==='
ip -4 addr show
echo '=== Production service ==='
systemctl is-enabled health-monitor.service
systemctl is-active health-monitor.service
systemctl show health-monitor.service -p MainPID -p User -p Group
command -v health-client
command -v health-server
sleep 6
health-client 127.0.0.1 9000
log=/var/lib/health-monitor/health.log
[ -s "$log" ]
for f in "$log" "$log.1"; do
    if [ -f "$f" ]; then
        bytes="$(wc -c < "$f")"
        printf '%s bytes: %s\n' "$f" "$bytes"
        [ "$bytes" -le 65536 ]
    fi
done
tail -n 3 "$log"
journalctl -u health-monitor.service -n 12 --no-pager
echo '=== Isolated forced rotation test ==='
tmp="$(mktemp -d)"
pid=
cleanup() {
    if [ -n "$pid" ]; then kill "$pid" 2>/dev/null || true; wait "$pid" 2>/dev/null || true; fi
    rm -rf "$tmp"
}
trap cleanup EXIT
trap 'exit 1' HUP INT TERM
health-server --bind 127.0.0.1 --port 19091 --interval 1 --log "$tmp/health.log" --max-log 256 >"$tmp/server.txt" 2>&1 &
pid=$!
i=0
while [ "$i" -lt 20 ]; do
    kill -0 "$pid" || { cat "$tmp/server.txt"; exit 1; }
    if [ -s "$tmp/health.log" ] && [ -s "$tmp/health.log.1" ]; then break; fi
    i=$((i+1))
    sleep 1
done
[ -s "$tmp/health.log" ] && [ -s "$tmp/health.log.1" ]
health-client 127.0.0.1 19091
kill "$pid"
wait "$pid"
pid=
for f in "$tmp/health.log" "$tmp/health.log.1"; do
    bytes="$(wc -c < "$f")"
    printf '%s bytes: %s\n' "$(basename "$f")" "$bytes"
    [ "$bytes" -le 256 ]
    cat "$f"
done
echo 'PASS board identity, local service, bounded production log and isolated rotation.'
