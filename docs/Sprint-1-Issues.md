> Historical sprint material. For the final configuration and acceptance, use [SPRINT3_START_HERE.md](../SPRINT3_START_HERE.md). The final image does not enable remote SSH; it uses authenticated serial-console administration and a separate Ethernet client.

# GitHub issue drafts — Sprint 1 and Sprint 2

Create these in your **official individual Classroom repository**, assign each issue solely to your own GitHub account, set the corresponding sprint label/milestone and link dependencies using real issue numbers. Planning IDs are not actual GitHub issue numbers.

## Sprint 1

### S1-A — Prepare Ubuntu 20.04 Yocto development environment (3 h)
**Description:** Install dependencies, obtain pinned Poky yocto-4.0.17 and verify prerequisites using scripts/sprint1-host-check.sh.
**DoD:** setup scripts are committed; host readiness report records OS, tools, available storage and exact Poky revision; preflight passes.
**Blocked by:** none (requires actual host, storage and network).
**Blocks:** S1-B.

### S1-B — Configure BeagleBone BSP and build project image (4 h)
**Description:** Configure beaglebone-yocto, systemd, local layer and project image. Validate files and run BitBake.
**DoD:** scripts/configuration committed, static checks pass, BitBake succeeds, and a .wic artifact is identified with actual checksum.
**Blocked by:** S1-A.
**Blocks:** S1-C, S3-A.

### S1-C — Boot the custom Linux image on BeagleBone Black Rev C (2 h)
**Description:** Safely flash removable microSD, boot the real board and check its identity.
**DoD:** record board model, ARM architecture, root filesystem, OS and project executable presence from the actual board; preserve evidence.
**Blocked by:** S1-B.
**Blocks:** S1-D.

### S1-D — Verify Ethernet and remote connectivity (2 h)
**Description:** Obtain actual target IPv4 address, check network interfaces and validate PC-to-board authenticated SSH/remote board command.
**DoD:** actual remote command succeeds, with target model/OS output. Record Ethernet interface/connection results without exposing private credentials.
**Blocked by:** S1-C.
**Blocks:** S3-B.

### Partial completion option (only if needed)
If static validation is done but BitBake cannot finish, edit the original S1-B description to a narrower DoD:
"Commit machine/layer/recipe and setup scripts; verify shell syntax, recipe source paths, license checksum and machine/tag/image selection."
After running the checks yourself and committing the code, close only this narrower issue. Create a follow-on issue "Complete actual Yocto BitBake build and identify .wic artifact" with S1-A dependency, actual blocker, updated estimate and linked S1-C/S3-A. Link both issues to each other. Maintain the total effort plan without counting the same work twice.

#### Closure comment template (adapt to actual observed results)
- Definition of Done verified: [criteria from edited issue]
- Code change: [actual GitHub commit URL]
- Testing performed: [commands personally run and observed output]
- Evidence: [actual sanitized output or commit link]
- Remaining scope: [linked follow-on issue or none]
- Blockers: [resolved/remaining with issue links]

For an original full hardware issue do not use a partial static validation comment to close it. Reference results in docs/evidence are provided for comparison; rerun before attesting to your own work.

## Sprint 2 (create and assign before Sprint 1 submission)

### S2-A — CPU, memory and uptime metrics (4 h)
Review/adapt and test metrics from /proc/stat, /proc/meminfo and /proc/uptime.
**DoD:** source and unit tests committed; CPU delta, memory calculation, uptime parser and invalid input tests pass; actual command/output linked.
**Blocked by:** none.
**Blocks:** S2-B and S2-C.

### S2-B — TCP server and remote client (5 h)
Review/adapt threaded snapshot, STATUS request protocol and client.
**DoD:** successful native client/server request, malformed/fragmented request, timeout, disconnect recovery, queued clients and graceful shutdown tests; actual results and commit recorded.
**Blocked by:** S2-A.
**Blocks:** S3-A.

### S2-C — Timestamped bounded logging and automated tests (2 h)
Review/adapt diagnostic JSON log and two-file rotation.
**DoD:** test confirms timestamped records, maximum file bounds and rotation; code/tests and output linked.
**Blocked by:** S2-A.
**Blocks:** S3-A.

