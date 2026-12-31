SUMMARY = "Lightweight Linux CPU, memory and uptime monitoring service"
DESCRIPTION = "Periodic system metric collection, bounded logging and TCP status server/client"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://LICENSE;md5=6dc0dc4187d9b9b6ff3d1671e2d12957"

# Use the same C sources for the native tests and the target build.
FILESEXTRAPATHS:prepend := "${THISDIR}/../../../src:${THISDIR}/../../../include:${THISDIR}/../../../client:${THISDIR}/../../../scripts:${THISDIR}/../../../:"

SRC_URI = "file://LICENSE file://monitor.h file://monitor.c file://server.c file://client.c \
           file://health-monitor.service file://10-health-monitor.network file://sprint3-target-accept.sh"

S = "${WORKDIR}"
inherit systemd useradd

USERADD_PACKAGES = "${PN}"
USERADD_PARAM:${PN} = "--system --user-group --no-create-home --shell /bin/false healthmon"
SYSTEMD_SERVICE:${PN} = "health-monitor.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_compile() {
    ${CC} ${CPPFLAGS} ${CFLAGS} -std=c11 -Wall -Wextra -I${S} \
        ${S}/server.c ${S}/monitor.c ${LDFLAGS} -pthread -o health-server
    ${CC} ${CPPFLAGS} ${CFLAGS} -std=c11 -Wall -Wextra \
        ${S}/client.c ${LDFLAGS} -o health-client
}

do_install() {
    install -d ${D}${bindir}
    install -m 0755 health-server health-client ${D}${bindir}/
    install -m 0755 ${WORKDIR}/sprint3-target-accept.sh ${D}${bindir}/health-target-accept
    install -d ${D}${systemd_system_unitdir}
    install -m 0644 ${WORKDIR}/health-monitor.service ${D}${systemd_system_unitdir}/
    install -d ${D}${sysconfdir}/systemd/network
    install -m 0644 ${WORKDIR}/10-health-monitor.network ${D}${sysconfdir}/systemd/network/
}

FILES:${PN} += "${systemd_system_unitdir}/health-monitor.service ${sysconfdir}/systemd/network/10-health-monitor.network"
