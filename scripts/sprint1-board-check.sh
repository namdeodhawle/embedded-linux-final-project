#!/bin/sh
# Run on the actual target via serial or SSH. Does not modify hardware.
set -eu
echo '=== Sprint 1 physical board evidence ==='
date -u '+UTC %Y-%m-%d %H:%M:%S'
model=$(tr -d '\000' </proc/device-tree/model)
printf 'Board model: %s\n' "$model"
case "$model" in *BeagleBone*Black*) ;; *) echo 'FAIL: unexpected board model' >&2; exit 1;; esac
arch=$(uname -m)
printf 'Architecture: %s\n' "$arch"
case "$arch" in armv7*|armv6*) ;; *) echo 'FAIL: unexpected architecture' >&2; exit 1;; esac
echo '=== Operating system ==='
cat /etc/os-release
grep -Eq '^ID="?poky"?$' /etc/os-release || { echo 'FAIL: expected Poky base image' >&2; exit 1; }
echo '=== Project image identification ==='
command -v health-client >/dev/null || { echo 'FAIL: project client missing; confirm flashed image' >&2; exit 1; }
command -v health-server >/dev/null || { echo 'FAIL: project server missing; confirm flashed image' >&2; exit 1; }
echo '=== Kernel and root filesystem ==='
uname -r
awk '$2=="/"{print $1,$3; exit}' /proc/mounts
cat /proc/cmdline
echo '=== Interface and routes ==='
ip -br addr
ip route
echo 'PASS: board identity and expected project packages checked.'
echo 'Ethernet reachability must also be verified from the development PC.'
