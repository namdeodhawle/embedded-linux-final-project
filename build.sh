#!/usr/bin/env bash
set -eo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD="$ROOT/build-bbb"
if [[ $(id -u) == 0 ]]; then
    echo 'Yocto must run as an ordinary user, not as root.' >&2; exit 1
fi
"$ROOT/bootstrap.sh"
# oe-init-build-env changes the current directory, and expects no nounset.
source "$ROOT/poky/oe-init-build-env" "$BUILD" >/dev/null
mkdir -p "$BUILD/conf"
# Keep generated config under build-bbb, never in Git.
if ! grep -q '^# health-monitor managed configuration$' conf/local.conf; then
    cat >>conf/local.conf <<'CONFIG'

# health-monitor managed configuration
MACHINE = "beaglebone-yocto"
INIT_MANAGER = "systemd"
PACKAGECONFIG:append:pn-systemd = " networkd"
IMAGE_FSTYPES:append = " wic"
require conf/health-monitor-local.inc
CONFIG
fi
if [[ ! -s conf/health-monitor-local.inc ]]; then
    if [[ ! -t 0 ]]; then
        echo 'Interactive first build required for local lab root password.' >&2; exit 1
    fi
    read -r -s -p "Choose a unique lab root password (at least 12 characters): " pass; echo
    read -r -s -p "Repeat: " confirmation; echo
    if [[ "$pass" != "$confirmation" || ${#pass} -lt 12 ]]; then
        echo 'Passwords did not match or were too short.' >&2; exit 1
    fi
    hash="$(printf '%s\n' "$pass" | openssl passwd -6 -stdin)"
    unset pass confirmation
    # Yocto extrausers example uses escaped dollar signs in the hash.
    escaped="$(printf '%s' "$hash" | sed 's/\$/\\$/g')"
    unset hash
    (umask 077; printf 'HEALTH_ROOT_HASH = "%s"\n' "$escaped" >conf/health-monitor-local.inc)
    unset escaped
fi
if ! grep -Fq "$ROOT/meta-health-monitor" conf/bblayers.conf; then
    bitbake-layers add-layer "$ROOT/meta-health-monitor"
fi
echo "Building health-monitor-image for beaglebone-yocto"
bitbake health-monitor-image
echo "Image artifacts: $BUILD/tmp/deploy/images/beaglebone-yocto/"
