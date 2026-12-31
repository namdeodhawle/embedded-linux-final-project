# BeagleBone Black Embedded Linux Remote Health Monitoring System

## Project goals and motivation

This individual project provides remote visibility of CPU load, memory utilization and uptime on an embedded Linux board. A C service periodically samples Linux system metrics and records timestamped JSON lines to a bounded log; a remote PC requests a fresh snapshot via TCP on an isolated Ethernet LAN. The Linux image integrates the service with systemd for automatic startup.

## Architecture

```mermaid
flowchart TD
  SD["microSD: Yocto image"] --> BBB["BeagleBone Black Rev C"]
  BBB --> SYS["Linux /proc + systemd"]
  SYS --> MON["C monitor: CPU, memory, uptime"]
  MON --> SNAP["Mutex-protected snapshot"]
  MON --> LOG["Timestamped log + one rotated file"]
  SNAP --> TCP["TCP STATUS service :9000"]
  TCP <-->|"Trusted Ethernet LAN"| PC["Linux PC / C client"]
```

## Target build system

Yocto Project Kirkstone (Poky tag `yocto-4.0.17`), `MACHINE = "beaglebone-yocto"`, custom layer `meta-health-monitor`, image recipe `health-monitor-image`, systemd and DHCP Ethernet. Planned build PC: Ubuntu 20.04 x86-64. Administration is through the authenticated serial console; remote monitoring is via TCP. The service runs as the unprivileged healthmon user. No passwordless or remote root administrative access is configured in the final image recipe.

## Hardware platform

BeagleBone Black Rev C (ARM Cortex-A8, 512 MB RAM, 4 GB eMMC), microSD, appropriate power supply, Ethernet cable and DHCP-enabled isolated lab LAN, plus a 3.3 V TTL serial adapter or available local console. Keep the existing eMMC intact.

- [BeagleBone Black hardware manual](https://docs.beagleboard.org/boards/beaglebone/black/)
- [Yocto 4.0.17 documentation](https://docs.yoctoproject.org/4.0.17/)

## Open source and previous content

Linux, Yocto, C/POSIX, systemd, and standard networking tools are the project foundations. Earlier course concepts include Makefiles, cross-compilation, sockets and threads. The project source includes AI-assisted reference material; review, test, document personal contributions and follow the course Honor Code. No undocumented assignment-code reuse is claimed.

## New content

CPU delta accounting, MemAvailable memory accounting, uptime parsing, synchronized snapshots, newline-delimited JSON, bounded two-file logging, image integration, host and target acceptance scripts.

## Source organization

[Individual source repository](https://github.com/namdeodhawle/embedded-linux-final-project)

- `src/server.c`: program entry point, TCP service and sampler
- `src/monitor.c`, `include/monitor.h`: metrics and logging
- `client/client.c`: remote client
- `tests/`: tests
- `meta-health-monitor/`: Yocto layer
- `scripts/`: build, test and demo utilities

## Team / shared material

Individual project: GitHub account [namdeodhawle](https://github.com/namdeodhawle). No other student contributions assumed.

## Schedule

[Schedule](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Schedule) · [Issues](https://github.com/namdeodhawle/embedded-linux-final-project/issues)

## Sprint 1 update

The build plan and static configuration were prepared. GitHub issue #3 reports a board boot but its evidence checklist is incomplete. Record the actual board, architecture, custom OS, image checksum and Ethernet results before considering target prerequisites verified.

## Sprint 2 update

CPU, RAM, uptime, TCP server/client and bounded timestamped log are implemented in the source package. The reference Linux tests passed ten C unit-test groups and ten Python integration-test groups. Sprint 2 source publication and the student's independent rerun remain to be completed/verified.

## Sprint 3 update

Prepared final image-generation workflow, image/manifest checksum evidence, serial-console target verification, remote client acceptance and restart/reboot test instructions. A stricter final image configuration removes debug-tweaks, passwordless access and SSH server; the existing application protocol is unchanged. The extra seven evidence-validator regression tests passed on the reference host. Full BitBake image generation, actual physical acceptance and the recorded demo remain pending until executed on the student setup.

**Wiki edit reason:** Update Sprint 2 implementation/test status and Sprint 3 workflow; correct machine/source links and accurately identify remaining target evidence.


[Sprint 2](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Sprint-2) · [Sprint 3](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Sprint-3) — verify these URLs after creating the pages.
