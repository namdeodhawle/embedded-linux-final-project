#!/usr/bin/env bash
# Run the actual Sprint 2 native build and validation; record the real output.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
echo '=== Sprint 2: native Linux verification (NOT target hardware) ==='
date -u '+UTC %Y-%m-%d %H:%M:%S'
uname -sm
grep -E '^(PRETTY_NAME|VERSION_ID)=' /etc/os-release
gcc --version | head -n 1
python3 --version
echo '$ make clean'
make clean
echo '$ make test'
make test
echo '$ ./scripts/sprint1-check-config.sh'
./scripts/sprint1-check-config.sh
echo 'Sprint 2 native and static configuration verification passed.'
