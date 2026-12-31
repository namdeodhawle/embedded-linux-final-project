#!/usr/bin/env bash
# Compatibility entry point: host-side client only. Use health-target-accept on board.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
exec ./scripts/sprint3-accept.sh "$@" before
