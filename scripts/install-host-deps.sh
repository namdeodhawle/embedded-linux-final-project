#!/usr/bin/env bash
set -euo pipefail
# Review before running. apt installs official Ubuntu repository packages.
sudo apt update
sudo apt install build-essential chrpath cpio debianutils diffstat file gawk gcc git \
  iputils-ping libacl1 libegl1-mesa libsdl1.2-dev liblz4-tool mesa-common-dev locales python3 python3-git python3-jinja2 \
  python3-pexpect python3-pip python3-subunit socat texinfo unzip wget xz-utils zstd openssl
sudo locale-gen en_US.UTF-8
echo "Host dependencies installed; run ./bootstrap.sh and ./build.sh as a normal user."
