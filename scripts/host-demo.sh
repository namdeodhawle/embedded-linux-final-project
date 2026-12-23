#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
make all
work="$(mktemp -d)"
port="${DEMO_PORT:-19000}"
pid=""
cleanup() {
    if [[ -n "$pid" ]]; then kill "$pid" 2>/dev/null || true; wait "$pid" 2>/dev/null || true; fi
    rm -rf "$work"
}
trap cleanup EXIT
printf '=== DEVELOPMENT-HOST DEMO (NOT BeagleBone hardware) ===\n'
printf 'Host architecture: '; uname -m
echo '$ ./out/health-server --bind 127.0.0.1 --port '"$port"' --interval 1 [temporary log]'
./out/health-server --port "$port" --interval 1 --log "$work/health.log" >"$work/server-output" 2>&1 &
pid=$!
for i in {1..30}; do
    if ./out/health-client 127.0.0.1 "$port" >"$work/status" 2>/dev/null; then break; fi
    sleep .2
done
kill -0 "$pid"
echo '$ ./out/health-client 127.0.0.1 '"$port"
cat "$work/status"
test -s "$work/status"
sleep 2
echo '$ ./out/health-client 127.0.0.1 '"$port"
./out/health-client 127.0.0.1 "$port"
echo '$ tail -n 2 [temporary log]'
tail -n 2 "$work/health.log"
kill "$pid"
wait "$pid"
pid=""
echo '$ make test'
make test
