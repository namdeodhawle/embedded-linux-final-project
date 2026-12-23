# BeagleBone Black Embedded Linux Remote Health Monitoring System

> Reference planning draft. Personalize the Wiki and identify your actual contribution. Official Classroom repository and schedule links must be verified.

## Project Goals and Motivation

A small C application will provide remote visibility into the CPU, RAM and uptime of an unattended embedded Linux device. The BeagleBone Black runs a custom Yocto Linux image; a remote PC requests a JSON status snapshot over a trusted Ethernet LAN. A background sampling thread records timestamped measurements to a size-limited log. The service will launch automatically at system boot. No external sensors or dashboard are needed.

```mermaid
flowchart TD
    POWER["5V power supply"] --> BOARD["BeagleBone Black Rev C"]
    MEDIA["microSD: Yocto image"] --> BOARD
    BOARD --> OS["Yocto Embedded Linux"]
    OS --> APP["C application: CPU, RAM, uptime"]
    APP --> LOG["Timestamped log"]
    APP --> TCP["TCP server"]
    TCP <-->|"Ethernet / TCP"| PC["Remote PC"]
```

## Target Build System

Yocto Kirkstone, machine `beaglebone-yocto`, with a custom `meta-health-monitor` layer and systemd service. The reference implementation pins Poky tag `yocto-4.0.17`. Hardware image validation remains pending.

## Hardware Platform

One personally owned BeagleBone Black Rev C (TI AM3358 Cortex-A8, 512 MB RAM, 4 GB eMMC), microSD card, 5 V power supply, Ethernet network and Ubuntu 20.04 x86-64 development computer.

- [BeagleBone hardware reference](https://docs.beagleboard.org/boards/beaglebone/black/)
- [Yocto BSP reference](https://docs.yoctoproject.org/scarthgap/bsp-guide/bsp.html)

## Open Source Projects Used

No extra third-party library is required beyond the base Yocto/Linux platform, C/POSIX APIs, systemd and existing networking packages. See [Yocto](https://www.yoctoproject.org/), [Linux](https://www.kernel.org/) and [systemd](https://systemd.io/).

## Previous Content

Apply the earlier assignments' C programming, system interfaces, shell, Makefiles, TCP sockets, POSIX threads, synchronization, cross-compilation and image recipe concepts. The reference code is independently generated rather than copied from an earlier submitted assignment; document actual reuse and attribution.

## New Content

Delta-based CPU accounting from Linux counters, memory and uptime parsing, snapshot synchronization, a bounded two-file log, application-specific request/response protocol and repeatable physical target testing.

## Shared Material

Individual project; no other course is assumed. Confirm all reused material and contributions, including AI-assisted reference code, according to the course's Honor Code.

## Source Organization

All application, client, tests, scripts and Yocto configuration are planned in the official project source repository. Current personal working repo: [embedded-linux-final-project](https://github.com/namdeodhawle/embedded-linux-final-project). Update this link to the official Classroom repository if different. No additional application repo is necessary. Add the actual public project-board URL separately.

## Team Members

Individual project; use your own confirmed GitHub account.

## Schedule

Link to the actual Schedule Wiki page. The proposed effort is 33 hours: 11 hours per sprint.

## Status

Reference C implementation compiles and passes automated Linux host tests; full Yocto build, BeagleBone boot, networking and physical hardware tests have not been verified in the reference environment. Report your own actual test results and code contribution separately.

## Sprint 1 update

The reference repository now includes readiness and validation scripts, physical board identity checks and an authenticated Ethernet/SSH verification workflow. Static shell syntax, source paths and the native build/tests were independently rerun successfully in a Debian x86-64 reference environment. The intended Ubuntu 20.04 / BeagleBone target build, board boot and networking still need verification. No change to project objectives or target hardware was made.

Wiki edit message: Update Sprint 1 build and verification plan, reference test results, and next sprint scope.

[Schedule](Schedule)
