#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
./scripts/sprint2-verify.sh
python3 tests/test_status_validation.py
echo '=== Sprint 3 native / static verification PASSED; BitBake and board not tested ==='
