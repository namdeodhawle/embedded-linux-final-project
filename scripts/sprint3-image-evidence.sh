#!/usr/bin/env bash
# Run after a successful BitBake build. No image flashing or secret collection.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")/.."
deploy="$PWD/build-bbb/tmp/deploy/images/beaglebone-yocto"
[[ -d "$deploy" ]] || { echo 'Missing deployment directory; run sprint3-build.sh first.' >&2; exit 1; }
select_artifact() {
    local ext="$1" expected="$deploy/health-monitor-image-beaglebone-yocto.$1"
    if [[ -f "$expected" ]]; then realpath "$expected"; return; fi
    local candidates=()
    mapfile -t candidates < <(find "$deploy" -maxdepth 1 -type f -name "health-monitor-image-beaglebone-yocto*.$ext" | sort)
    if [[ ${#candidates[@]} != 1 ]]; then
        echo "Expected exactly one .$ext artifact; inspect $deploy and latest build output." >&2
        return 1
    fi
    realpath "${candidates[0]}"
}
image="$(select_artifact wic)"
manifest="$(select_artifact manifest)"
grep -q '^health-monitor[[:space:]]' "$manifest" || { echo 'health-monitor missing from manifest' >&2; exit 1; }
echo "=== Image artifact checks (not proof of boot) ==="
date -u '+UTC %Y-%m-%d %H:%M:%S'
printf 'Image: %s\nManifest: %s\n' "$image" "$manifest"
ls -lh "$image" "$manifest"
file "$image"
sha256sum "$image" "$manifest"
grep -E '^(health-monitor|systemd|systemd-networkd)[[:space:]]' "$manifest"
echo 'PASS artifact exists, manifest includes health-monitor; record checksum before flashing.'
