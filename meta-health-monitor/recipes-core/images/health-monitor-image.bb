SUMMARY = "BeagleBone Black health-monitor demonstration image"
LICENSE = "MIT"
require recipes-core/images/core-image-minimal.bb

IMAGE_INSTALL:append = " health-monitor systemd-networkd iproute2"
# Keep physical administration on the authenticated serial console.
# Remove stock development features, including passwordless/root SSH.
IMAGE_FEATURES:remove = "debug-tweaks allow-empty-password empty-root-password allow-root-login serial-autologin-root ssh-server-dropbear"

# The build helper provides a unique, user-chosen hash in ignored local config.
# Never commit the password/hash or enable passwordless remote root access.
inherit extrausers
EXTRA_USERS_PARAMS = "usermod -p '${HEALTH_ROOT_HASH}' root;"
python () {
    if not d.getVar('HEALTH_ROOT_HASH'):
        bb.fatal('Set HEALTH_ROOT_HASH using ./build.sh before building this image.')
}
