#!/usr/bin/env bash
# Interactive normal-user build; output remains local and ignored by Git.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
umask 077
mkdir -p local-evidence
id="$(date -u +%Y%m%dT%H%M%SZ)-$$"
log="local-evidence/build-$id.txt"
{
  echo '=== Sprint 3: build provenance ==='
  date -u '+UTC %Y-%m-%d %H:%M:%S'
  uname -sm
  grep -E '^(PRETTY_NAME|VERSION_ID)=' /etc/os-release
  df -h .
  if git rev-parse --is-inside-work-tree >/dev/null 2>&1; then
     git rev-parse HEAD
     echo 'Git status (empty means clean):'
     git status --short
  else echo 'No Git checkout: commit provenance unavailable'; fi
  ./build.sh
  echo '=== Poky commit ==='
  git -C poky rev-parse HEAD
  ./scripts/sprint3-image-evidence.sh
} 2>&1 | tee "$log"
echo "Build/artifact evidence: $log (review/redact before sharing)."
