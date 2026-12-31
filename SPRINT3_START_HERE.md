# Sprint 3 — Start here

Prepared for the individual project `namdeodhawle/embedded-linux-final-project`, BeagleBone Black Rev C, Ubuntu 20.04 build host, Yocto Kirkstone. This package contains source, final integration scripts, host test evidence, corrected Wiki documents, issue drafts and a complete audit. It does not contain a built ARM image or fabricated hardware evidence.

## Recommended order

1. Read [FINAL_AUDIT.md](docs/FINAL_AUDIT.md). Review the code and your own contributions.
2. In your existing repository checkout, apply the package and run `./scripts/sprint3-verify.sh`. Use [Wiki-Publish.md](docs/Wiki-Publish.md) for safe Git commands and the actual Wiki update sequence.
3. Push verified source, update Sprint 2 and create missing issues; retain unfinished work open.
4. Run [Hardware-Demo.md](docs/Hardware-Demo.md) to build the image, flash a removable microSD, boot the board, check Ethernet and demonstrate service restart and reboot.
5. Record the real demo; fill [FINAL_EVIDENCE.md](docs/FINAL_EVIDENCE.md), update Sprint 3 Wiki and schedule, link commits and evidence before closing issues.
6. Confirm the exact repository required by Coursera. Submit the individual repository link, and the demo link if the final rubric requests it.

## Commands on the Ubuntu development PC

```sh
make all
./scripts/sprint3-verify.sh
./scripts/install-host-deps.sh
./bootstrap.sh
./scripts/sprint1-host-check.sh
./scripts/sprint3-build.sh
```

Use an ordinary user, Ubuntu 20.04 x86-64, adequate free disk space (target 90 GiB or more as a conservative minimum), at least 8 GiB RAM and a reliable network. Review the official prerequisite install script first. The pinned Yocto build may take considerable time.

After flashing/boot, the board command is:

```sh
health-target-accept
```

On the PC, replace BOARD_IPV4 with the board's actual private LAN IP:

```sh
./scripts/sprint3-accept.sh BOARD_IPV4 before
```

Serial console output establishes board identity and service state. The PC script validates two real network status responses. Complete the restart and re-boot phases as described in the guide.

## Final submission links

- [Individual GitHub repository](https://github.com/namdeodhawle/embedded-linux-final-project)
- [Project Overview Wiki](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Project%E2%80%90Overview)
- [Schedule Wiki](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Schedule)
- [Issues](https://github.com/namdeodhawle/embedded-linux-final-project/issues)

Do not submit the ZIP instead of the required repo URL unless the classroom specifically asks for it. Verify whether the course-created Classroom repo differs from the personal repo. The supplied Sprint 3 instructions (s3.docx) require a repository URL, checked-in working code, updated Project Overview and linked Schedule, and assigned, documented issues. They do not specifically require a separately uploaded disk image or video. Hardware acceptance remains a legitimate project objective; record it only if actually executed. See [SUBMIT_TODAY.md](SUBMIT_TODAY.md).
