#!/usr/bin/env bash
# Run on the Ubuntu PC, AFTER booting health-monitor-image on the physical board.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
if [[ $# != 1 ]]; then echo "Usage: $0 BEAGLEBONE_IP" >&2; exit 2; fi
ip="$1"
echo '=== Ubuntu PC querying actual target ==='
make all
echo "Target address: $ip"
./out/health-client "$ip" 9000
sleep 6
./out/health-client "$ip" 9000
echo '=== Hardware identity, startup and logs from board (SSH) ==='
ssh -o ConnectTimeout=5 "root@$ip" 'sh -s' < scripts/verify-hardware.sh
echo '=== Demo commands finished ==='
