#!/usr/bin/env bash
# Current build uses serial console + TCP client, not remote root SSH.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
exec ./scripts/sprint3-accept.sh "$@" before
