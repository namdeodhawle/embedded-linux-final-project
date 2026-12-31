# BeagleBone Black Rev C — Remote Linux Health Monitor

Individual embedded Linux project: a C monitor and TCP client, packaged in a custom Yocto Kirkstone image for a BeagleBone Black Rev C. The service collects CPU, memory and uptime, serves JSON status over an isolated Ethernet LAN, and maintains two size-limited log files.

- [Final submission checklist and rubric](SUBMIT_TODAY.md)
- [Start here: Sprint 3 and final delivery](SPRINT3_START_HERE.md)
- [Project Overview Wiki](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Project%E2%80%90Overview) (existing page uses a non-ASCII hyphen)
- [Schedule Wiki](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Schedule)
- [Live GitHub issues](https://github.com/namdeodhawle/embedded-linux-final-project/issues)
- [End-to-end audit](docs/FINAL_AUDIT.md) · [Sprint 2 report](docs/Sprint-2.md) · [Sprint 3 report](docs/Sprint-3.md)
- [Wiki and issue publication instructions](docs/Wiki-Publish.md)
- [Actual reference host transcript](docs/evidence/2026-12-31-final-submission-host-verification.txt)

## Native development (Linux host)

```sh
make all
make test
./scripts/sprint3-verify.sh
./scripts/host-demo.sh
```

Native testing does not establish target compatibility. See [final image and physical test instructions](docs/Hardware-Demo.md).

## Yocto build (Ubuntu 20.04 x86-64)

```sh
./scripts/install-host-deps.sh  # inspect before execution
./bootstrap.sh
./scripts/sprint1-host-check.sh
./scripts/sprint3-build.sh
```

The build pins Poky to yocto-4.0.17 and uses MACHINE=beaglebone-yocto and systemd. It requires substantial storage and time. The first build prompts for a unique lab root-console password. Do not commit the hash, build output, local evidence or the disk image. The final configuration removes development/passwordless access features and SSH server; use the authenticated serial console. The unauthenticated status endpoint is only for a trusted isolated LAN. Do not port-forward TCP 9000 or use this as a production service.

## Repository layout

| Path | Purpose |
|---|---|
| src/monitor.c and include/monitor.h | Metric collection, JSON and log rotation |
| src/server.c | Entry point, sampler thread and TCP server |
| client/client.c | Command-line TCP client |
| tests/ | Unit/integration tests and evidence-validator tests |
| meta-health-monitor/ | Image, application recipe, systemd unit, DHCP config |
| scripts/ | Host verification, image evidence, board acceptance and client validation |
| docs/ | Wiki-ready documents, audit, evidence, deployment guide |

## Verification status

The source package's native tests and static checks have been run in a reference Linux environment. The full BitBake build, generated image, physical board acceptance and final video are not yet verified in that environment. Update the actual GitHub repository and Wiki after reviewing the changes, performing your own build and recording authentic results. AI-assisted reference code and writing must be reviewed and attributed in accordance with course rules.
