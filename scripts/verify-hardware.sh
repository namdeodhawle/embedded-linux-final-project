#!/bin/sh
# Run ON the BeagleBone board (serial console or SSH), not on the build PC.
set -eu
echo "=== Actual hardware verification ==="
model="$(tr -d '\000' </proc/device-tree/model 2>/dev/null || true)"
printf 'Board model: %s\n' "$model"
case "$model" in *BeagleBone*Black*) ;; *) echo "Not a recognized BeagleBone Black; stopping." >&2; exit 1;; esac
printf 'Architecture: '; uname -m
printf 'Kernel: '; uname -r
printf 'OS: '; grep '^PRETTY_NAME=' /etc/os-release || true
printf 'Root filesystem: '; awk '$2=="/"{print $1,$3; exit}' /proc/mounts
echo "=== Ethernet interface ==="
ip -br addr
echo "=== Boot service state ==="
systemctl is-enabled health-monitor.service
systemctl is-active health-monitor.service
echo "=== Live local health response ==="
health-client 127.0.0.1 9000
echo "=== Log tail ==="
tail -n 3 /var/lib/health-monitor/health.log
echo "=== Service journal ==="
journalctl -u health-monitor.service -n 8 --no-pager
