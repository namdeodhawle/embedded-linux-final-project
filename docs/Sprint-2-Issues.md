> Historical sprint material. For the final configuration and acceptance, use [SPRINT3_START_HERE.md](../SPRINT3_START_HERE.md). The final image does not enable remote SSH; it uses authenticated serial-console administration and a separate Ethernet client.

# Sprint 2 issue updates and Sprint 3 issue drafts

Use the official individual repository (personal working repo is namdeodhawle/embedded-linux-final-project). Assign each issue solely to yourself. Create actual issue links, assign Sprint 2/3 milestones and link dependencies in both directions. Planning IDs are not GitHub issue numbers. Replace COMMIT_URL, TEST_URL and logical IDs with actual links before closing. Closure comments below are templates, not claims of personal verification.

## S2-A — CPU, memory and uptime metrics (4 h)

**DoD**
- [ ] Commit src/monitor.c, include/monitor.h and tests/test_monitor.c.
- [ ] Strict native compile passes.
- [ ] CPU delta/guest accounting/overflow, memory, uptime and malformed input tests pass.
- [ ] Link actual test result and code commit.

Blocked by: none for native host work. Blocks: S2-B and S2-C.

**Closure comment after verifying:** Definition of Done verified for host metrics. Code: COMMIT_URL. I ran scripts/sprint2-verify.sh and confirmed CPU, memory, uptime and JSON unit tests (TEST_URL). Target verification is deferred to S3-A/S3-B.

## S2-B — TCP server and C client (5 h)

**DoD**
- [ ] Commit src/server.c, client/client.c and integration tests.
- [ ] Live JSON replies are verified via TCP and compiled client.
- [ ] Fragmented, CRLF, invalid/oversized and idle requests, disconnect recovery and 12 queued requests pass.
- [ ] SIGTERM shutdown and CLI port validation pass.
- [ ] Link actual results and commit.

Blocked by: S2-A. Blocks: S3-A.

**Closure comment after verifying:** Definition of Done verified for the host TCP prototype. Code: COMMIT_URL. I ran scripts/sprint2-verify.sh and confirmed response framing, client, malformed/timeout requests, queued requests and graceful shutdown (TEST_URL). Real board Ethernet is tracked by S3-B.

## S2-C — Timestamped bounded logging and regression tests (2 h)

**DoD**
- [ ] Commit logger, tests and verification script.
- [ ] Verify valid timestamped JSON and two-file rotation with 256-byte per-file limit.
- [ ] Verify exact threshold, repeat rotation, oversized record rejection and file error handling.
- [ ] Link actual test transcript and commit.

Blocked by: S2-A. Blocks: S3-A.

**Closure comment after verifying:** Definition of Done verified for host logging. Code: COMMIT_URL. I ran scripts/sprint2-verify.sh and confirmed exact size boundary, timestamped records, rotation and error cases (TEST_URL). Target file path, permissions and startup remain part of S3-B.

## S3-A — Integrate service into Yocto and build image (4 h)

**DoD**
- [ ] Verify Ubuntu prerequisites and pinned Poky checkout.
- [ ] Bootstrapping/build scripts and layer tracked; BitBake health-monitor-image completes for beaglebone-yocto.
- [ ] Record actual commit, successful build log, .wic artifact and checksum.
- [ ] Verify target filesystem contains health-server, health-client and enabled systemd unit.

Blocked by: S1-A, S1-B, S2-B and S2-C. Blocks: S3-B.

## S3-B — Physical BeagleBone acceptance (5 h)

**DoD**
- [ ] Boot actual Rev C board, record board model, ARM architecture, image/OS and IP.
- [ ] Confirm Ethernet access and genuine PC-to-board TCP status response.
- [ ] Confirm target log records and bounds, service enabled/active, and active after reboot.
- [ ] Record actual hardware test results, including service restart.

Blocked by: S1-C, S1-D and S3-A. Blocks: S3-C.

## S3-C — Record final demo and reconcile documentation (2 h)

**DoD**
- [ ] Record genuine hardware demo showing board, image, service, remote query and logs.
- [ ] Publish accessible video URL and target acceptance evidence.
- [ ] Update Project Overview/Schedule, reconcile blocker links and close only verified issues.

Blocked by: S3-B. Blocks: none.

## Previous sprint

Use Sprint-1-Issues.md for S1-A–D. If no prior issues exist, create them as pending based on actual progress; close only after verifying their DoD. If partial, narrow the verified portion and link follow-on work per the course instructions. Reference static checks cannot establish completed BitBake or physical hardware tests.
