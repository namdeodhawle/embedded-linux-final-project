#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")"
if [[ $(id -u) == 0 ]]; then
    printf '%s\n' 'Run as a normal user (not root).' >&2
    exit 1
fi
if [[ $(uname -m) != x86_64 ]]; then
    printf '%s\n' 'Use an x86-64 Linux build host.' >&2
    exit 1
fi
POKY_TAG=yocto-4.0.17
if [[ ! -d poky/.git ]]; then
    git clone --depth 1 --branch "$POKY_TAG" https://git.yoctoproject.org/poky poky
fi
if ! git -C poky rev-parse --verify "$POKY_TAG^{commit}" >/dev/null 2>&1 ||
    [[ $(git -C poky rev-parse HEAD) != $(git -C poky rev-parse "$POKY_TAG^{commit}") ]]; then
    echo "Existing poky checkout does not match $POKY_TAG. Inspect it; will not reset it." >&2
    exit 1
fi
git -C poky rev-parse HEAD
echo "Poky $POKY_TAG reference source ready."
