#!/usr/bin/env bash
# Read-only readiness report; this does NOT install packages or build Yocto.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
echo '=== Sprint 1 host readiness ==='
date -u '+UTC %Y-%m-%d %H:%M:%S'
uname -sm
grep -E '^(PRETTY_NAME|VERSION_ID)=' /etc/os-release
echo '=== Available storage ==='
df -h "$ROOT"
echo '=== Host tools ==='
missing=0
for tool in git make gcc python3 tar xz wget gawk chrpath cpio diffstat socat texinfo unzip zstd openssl; do
    if [[ "$tool" == texinfo ]]; then tool=makeinfo; fi
    if command -v "$tool" >/dev/null; then
        printf 'FOUND %s\n' "$tool"
    else
        printf 'MISSING %s\n' "$tool"
        missing=1
    fi
done
echo '=== Poky revision ==='
if [[ -d poky/.git ]]; then
    git -C poky rev-parse HEAD
    git -C poky describe --tags --exact-match HEAD || true
else
    echo 'PENDING: run ./bootstrap.sh on the Ubuntu build host.'
    missing=1
fi
available_kb=$(df -Pk "$ROOT" | awk 'END {print $4}')
if (( available_kb < 90 * 1024 * 1024 )); then
    echo 'WARNING: less than 90 GiB available; free storage before attempting a full build.'
    missing=1
fi
if (( missing )); then
    echo 'Host not fully ready for Yocto; see warnings above.'
    exit 1
fi
echo 'Preflight basic checks passed; full BitBake build still required.'
