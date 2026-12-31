#!/usr/bin/env bash
# On the Ubuntu PC. Record board identity/service independently via serial console.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
if [[ $# != 2 ]]; then
  echo "Usage: $0 BOARD_IPV4 before|after-restart|after-reboot" >&2; exit 2
fi
ip="$1"; phase="$2"
case "$phase" in before|after-restart|after-reboot) ;; *) exit 2;; esac
python3 - "$ip" <<'PY'
import ipaddress, sys
ip = ipaddress.IPv4Address(sys.argv[1])
if ip.is_loopback or ip.is_unspecified or ip.is_multicast or ip.is_reserved or ip.is_global:
    sys.exit("Use the actual target IPv4 on an isolated private LAN, not loopback/public.")
PY
umask 077
mkdir -p local-evidence
run="$(date -u +%Y%m%dT%H%M%SZ)-$$-$phase"
prefix="local-evidence/$run"
{
  echo "=== Target client phase: $phase ==="
  date -u '+UTC %Y-%m-%d %H:%M:%S'
  echo "Target: $ip"
  make all
  ./out/health-client "$ip" 9000 | tee "$prefix-first.json"
  sleep 7
  ./out/health-client "$ip" 9000 | tee "$prefix-second.json"
  python3 scripts/validate-status.py "$prefix-first.json" "$prefix-second.json"
  echo 'PASS remote client checks only; record hardware identity/service via serial separately.'
} 2>&1 | tee "$prefix.txt"
echo "Evidence: $prefix.txt"
