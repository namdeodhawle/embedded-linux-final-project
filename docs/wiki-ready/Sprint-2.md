# Sprint 2 — Implementation and verification

**Scope:** CPU, RAM and uptime monitoring, POSIX-thread sampling, TCP status service and C client, timestamped bounded logs. Individual project; target BeagleBone Black Rev C, Yocto Kirkstone; planned development host Ubuntu 20.04.

| Task | Implemented changes |
|---|---|
| S2-A | CPU delta with guest fields excluded from double-counting, strict unsigned counters and overflow handling, memory and uptime validation, finite/range-checked JSON. See [monitor.c](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/src/monitor.c). |
| S2-B | Mutex-protected snapshot, newline-framed STATUS protocol, CRLF, first-line processing independent of TCP fragmentation; numeric port and bounded TCP connection attempts. See [server.c](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/src/server.c) and [client.c](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/client/client.c). |
| S2-C | Timestamped bounded JSON log; exact-boundary and repeated-rotation checks, oversized record, symlink, FIFO and missing directory errors. See [tests](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/tests). |

## Verification

The reference run on Debian 13 x86_64 with GCC 14.2 and Python 3.12 passed strict warning-as-error compilation, 10 named C unit-test groups, 10 Python integration-test groups and static shell/recipe checks.

- [Raw verification transcript](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/evidence/sprint2-reference-verification.txt)
- [Test results](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/Test-Results.md)
- [Host demonstration transcript](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/evidence/sprint2-host-demo.txt)
- [Issue descriptions](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/Sprint-2-Issues.md)
- [Schedule](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/Schedule.md)

Run scripts/sprint2-verify.sh on your own Ubuntu system and save the actual result. The reference run is not evidence of execution on your computer or physical board.

## Remaining work and limitations

Full BitBake build, target image boot, Ethernet and serial-console acceptance and service auto-start remain unverified. Sprint 3 will complete actual image/service integration, physical acceptance and final demo. Keep unfinished Sprint 1 prerequisites open. The service handles queued connections sequentially; the client bounds each TCP connection attempt and socket I/O, not DNS lookup. The protocol is unauthenticated and unencrypted, for a trusted isolated LAN only. The log bound is for newly generated logs under a fixed size configuration; start with an empty log when changing limits.

## Live repository audit (31 December 2026)

The live repository showed Sprint 1 source, five closed issues (#1–#5), and two open issues (#6 and #7). Sprint 2 source in the uploaded ZIP is more recent; it must be reviewed, committed and pushed. #4 and #5 cover overlapping metrics work. #6 is logging and remains open. There is no distinct TCP server/client issue. The Wiki lacks a Sprint 2 page and the schedule is stale.

[New reference host verification](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/evidence/2026-12-31-host-verification.txt) reruns all 20 Sprint 2 groups and adds seven Sprint 3 validator tests. The final image changes the administration workflow from earlier SSH-oriented drafts to authenticated serial console. Older documents/evidence remain historical, not final target instructions.

**Wiki edit reason:** Record actual Sprint 2 scope and host tests, note missing publication/issue traceability, and link the final workflow.
