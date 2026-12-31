#!/usr/bin/env bash
# Verify shell syntax and that the recipe's local source files resolve.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$ROOT"
for script in bootstrap.sh build.sh scripts/*.sh; do
    case "$(head -n 1 "$script")" in
        *bash*) bash -n "$script" ;;
        *) sh -n "$script" ;;
    esac
    echo "PASS syntax: $script"
done
python3 - <<'PY'
import hashlib
from pathlib import Path
import re
root=Path.cwd()
recipe=root/'meta-health-monitor/recipes-apps/health-monitor/health-monitor_1.0.bb'
text=recipe.read_text()
image=root/'meta-health-monitor/recipes-core/images/health-monitor-image.bb'
assert image.exists()
assert (root/'meta-health-monitor/conf/layer.conf').is_file()
local_paths=[root/'src',root/'include',root/'client',root/'scripts',root,recipe.parent/'files']
for name in set(re.findall(r'file://([^\s;"\\]+)', text)):
    assert any((p/name).is_file() for p in local_paths), name
    print('PASS recipe file:', name)
expected=re.search(r'file://LICENSE;md5=([a-f0-9]+)',text).group(1)
assert hashlib.md5((root/'LICENSE').read_bytes()).hexdigest()==expected
print('PASS license checksum')
assert 'MACHINE = "beaglebone-yocto"' in (root/'build.sh').read_text()
assert 'POKY_TAG=yocto-4.0.17' in (root/'bootstrap.sh').read_text()
assert 'health-monitor-image' in (root/'build.sh').read_text()
print('PASS expected machine, Poky tag and image selection')
assert 'IMAGE_FEATURES:remove = "debug-tweaks allow-empty-password empty-root-password allow-root-login serial-autologin-root ssh-server-dropbear"' in image.read_text()
assert 'health-target-accept' in text
print('PASS static serial-only administration and target acceptance installation checks')
PY
echo 'Static configuration checks passed. This is NOT BitBake parsing or a target build.'
