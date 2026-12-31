> Historical sprint material. For the final configuration and acceptance, use [SPRINT3_START_HERE.md](SPRINT3_START_HERE.md). The final image does not enable remote SSH; it uses authenticated serial-console administration and a separate Ethernet client.

# Sprint 1 — Submission and verification guide
## BeagleBone Black Rev C remote health monitoring system

This is an updated copy of the earlier reference ZIP, with Sprint 1-specific tests, evidence, issue drafts and instructions. It includes the application and later-sprint reference code but does not claim later sprint completion.

## 1. What is ready

- Existing C application/client, Yocto layer, pinned Poky checkout helper and build script.
- Static shell/recipe configuration checks and native unit/integration tests, run successfully in the reference x86-64 Linux environment.
- Host preflight, physical board identification and remote network verification scripts.
- Current Sprint 1 report, updated Wiki drafts, GitHub issues and Sprint 2 plan.

**Not verified:** building the Yocto image on your Ubuntu 20.04 host, flashing/booting the physical board, Ethernet/SSH tests, actual GitHub commits, Wiki publication or issue closure. The evidence under docs/evidence is reference-environment output, not student or board evidence.

## 2. Ubuntu 20.04: commands in order

Extract the ZIP into a new directory (or copy reviewed files into your official Classroom repository). Run commands as your normal account, not as root. The host dependencies script uses sudo to install packages; review it first.

```bash
chmod +x bootstrap.sh build.sh scripts/*.sh
./scripts/install-host-deps.sh
./bootstrap.sh
./scripts/sprint1-host-check.sh
./scripts/sprint1-check-config.sh
make test
```

For evidence, in Bash:

```bash
mkdir -p local-evidence
set -o pipefail
./scripts/sprint1-host-check.sh | tee local-evidence/host.txt
./scripts/sprint1-check-config.sh | tee local-evidence/config.txt
make test | tee local-evidence/native-tests.txt
./build.sh 2>&1 | tee local-evidence/yocto-build.txt
```

First build asks for a unique lab root password interactively. Do not record or disclose it. The hash and generated build directory are ignored. Successful BitBake output must be independently checked, not assumed from the scripts. The build requires significant storage and may take hours. Inspect the resulting image:

```bash
ls -lh build-bbb/tmp/deploy/images/beaglebone-yocto/
```

Identify the .wic artifact, record its checksum using sha256sum and keep the actual build result. This package does not ship a prebuilt image.

## 3. Physical hardware

Follow docs/Hardware-Demo.md to write the actual .wic image to a removable microSD card. **Writing an image erases the selected card.** Back up the card and do not select the computer drive or BeagleBone eMMC. Boot from microSD via the board's documented boot procedure.

On the board, run scripts/sprint1-board-check.sh via a serial console or after copying it to the board; retain output. The script checks the actual board model, ARM architecture, Poky OS, project executables and network interfaces. On your Ubuntu PC, use the actual LAN address:

```bash
./scripts/sprint1-network-check.sh BOARD_IPV4 | tee local-evidence/remote-network.txt
```

Replace BOARD_IPV4 with the actual Ethernet IPv4 address. Establish ordinary SSH authentication and verify the host key; if SSH is unavailable, use serial console to capture board evidence and investigate Ethernet/DHCP separately. Use a trusted isolated network. No cloud exposure.

Record a short real Sprint 1 demo (board, build output, boot evidence, Ethernet and SSH). The demo is optional unless your instructor additionally requires it; the provided Sprint 1 document requires actual code/tests and issue records, not a video. Do not simulate a hardware demo.

## 4. GitHub publication

1. Obtain the official course-created Classroom repository URL; the old personal repository may not be the correct submission.
2. Clone that repository, preserve its .git directory, and copy in the reviewed package contents. Confirm `git remote -v`, replace the README wiki links with actual official links, and inspect `git status`.
3. Do not commit local-evidence wholesale, passwords, hashes, private addresses, build caches or disk images. Review logs and redact sensitive information; commit only appropriate evidence files.
4. Review/adapt the source and document your actual contribution according to the course's Honor Code.
5. Commit and push the reviewed code:
   ```bash
   git add README.md SPRINT1_START_HERE.md Makefile .gitignore LICENSE .github src include client tests scripts meta-health-monitor bootstrap.sh build.sh docs
   git diff --cached --stat
   git commit -m "Add Sprint 1 build setup and verification"
   git push
   ```
6. Publish `docs/Project-Overview.md` and `docs/Schedule.md` to respective Wiki pages named Project Overview and Schedule. Replace placeholders, include actual issue/board URLs, and add Wiki edit message: "Update Sprint 1 implementation, test results and next sprint plan".
7. Create/edit issues using docs/Sprint-1-Issues.md. Assign to yourself. Record actual results, link commit(s), update blockers and close only verified work. Create assigned Sprint 2 issues even if Sprint 1 hardware tasks remain pending.
8. Peer review submission: submit your actual individual Classroom repository URL. Verify its public README links directly to the correct Project Overview Wiki.

## 5. Fastest valid path if the Yocto build is delayed

The supplied assignment allows partial issue scope to be redefined. After personally reviewing, running and committing the static/native checks, close a narrowly defined issue for configuration/test scaffolding only. Create a linked follow-on for real BitBake build and leave physical boot and Ethernet open/blocked. Do not label the entire original Sprint 1 scope complete without those results.

## 6. Exact rubric cross-reference

| Supplied Sprint 1 requirement | Package material | Still needed in your account/hardware |
|---|---|---|
| Check in all code; status matches issues | Source + build scripts + tests | Actual commit/push and status |
| Project Overview Wiki updates with edit message | docs/Project-Overview.md | Publish and verify |
| Schedule linked from overview with next sprint | docs/Schedule.md | Update actual dates/issue links |
| At least one closed issue assigned solely to individual | docs/Sprint-1-Issues.md | Run/review, assign, verify DoD, comment, close |
| Closed issue code link and actual tests | Closure comment templates; reference logs | Add actual commit and student-rerun results |
| Partial issue split and follow-on | Issue drafts and dependency tables | Create actual follow-on when needed |
| Sprint 2 assigned issues with DoD | docs/Sprint-1-Issues.md | Create, assign and link |
| Blockers maintained | Schedule and issue drafts | Record actual statuses |
| Submit individual repository URL | README structure | Verify official Classroom URL |

