#!/usr/bin/env bash
# Run from your Ubuntu PC. SSH must be set up on the actual board.
set -euo pipefail
if [[ $# != 1 || ! "$1" =~ ^[0-9]+\.[0-9]+\.[0-9]+\.[0-9]+$ ]]; then
    echo "Usage: $0 BOARD_IPV4" >&2
    exit 2
fi
ip="$1"
if [[ "$ip" == 127.* ]]; then
    echo 'Use the actual board LAN address, not loopback.' >&2
    exit 2
fi
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
echo '=== Sprint 1 remote access ==='
date -u '+UTC %Y-%m-%d %H:%M:%S'
if ! ping -c 3 -W 2 "$ip"; then
    echo 'ICMP failed; attempting SSH (ICMP may be blocked).'
fi
# Ordinary host key verification and authentication are preserved.
ssh -o ConnectTimeout=10 "root@$ip" 'sh -s' <"$ROOT/scripts/sprint1-board-check.sh"
echo 'PASS: authenticated remote board command completed.'
