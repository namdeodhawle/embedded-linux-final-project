# Issue updates and new issue drafts

All issues below are intended for the existing [personal repo](https://github.com/namdeodhawle/embedded-linux-final-project/issues); assign solely to **namdeodhawle**. Do not create duplicates if the actual classroom repo already has matching issues. Replace placeholders with real references after creation.

## Existing issues

| Issue | Action |
|---|---|
| #1 — S1-A | Add actual readiness log, pinned Poky commit and host requirements. If not verified, reopen or create linked follow-on. |
| #2 — S1-B | Link actual successful build and manifest/image checksum. If missing, distinguish Sprint 1 BSP scope from final S3-A build. |
| #3 — S1-C | Closed but evidence checklist incomplete. Record actual model/architecture/custom OS and boot output; if incomplete, update DoD for the verified portion and create/link the target evidence follow-on S3-B, or reopen. |
| #4 and #5 | Both closed with overlapping metrics scope. Use #4 as canonical if appropriate; add a note to #5 referencing #4, and avoid claiming duplicate independent work. Link reviewed code, source commit and actual test run. |
| #6 — S2-2 | Open. Use scoped host logging DoD below; close after reviewed code is pushed and personal host test passes. Link physical rotation to S3-B. |
| #7 — S3 Wiki | Open. Update Overview and Schedule, add Sprint 2/Sprint 3 pages and link evidence. Close Wiki scope only when public changes verified; track video and target work separately. |

### #6 update: Timestamped logging and rotation

Definition of Done:
- [ ] Review and commit timestamped UTC JSON log implementation.
- [ ] Test logging at fixed limit: rotation, two files, exact boundary, oversized records and error cases.
- [ ] Run native suite on own machine and link test output plus source commit.
- [ ] Reference physical rotation follow-on S3-B; do not claim physical test until verified.

Blocked by #4. Blocks S3-A. Reference package passed; student's run/publication not yet verified.

### #7 update: Sprint 3 Wiki page updates

Definition of Done:
- [ ] Correct Project Overview machine string, source paths and links.
- [ ] Update actual Schedule issue IDs, definitions, blockers, statuses, next tasks.
- [ ] Add/edit Sprint 2 and Sprint 3 summary pages and link them from Overview.
- [ ] Include accurate verified evidence and pending work; note final repo commit.
- [ ] Verify all public links. No false target/demo evidence.

Blocked by publication and issue creation; final evidence update also depends on S3-B/S3-C.

## New issue: S1-D — Verify BeagleBone Ethernet and remote monitoring access

- [ ] Boot correct image and identify actual private DHCP IPv4 on physical board.
- [ ] Confirm PC and board are on isolated lab LAN.
- [ ] Query TCP status from PC and validate two live responses; capture console/PC outputs.
- [ ] Record actual commit and evidence link.
Blocked by #3 and S3-A. Blocks S3-B.

## New issue: S2-B — Implement and verify TCP server and client

- [ ] Commit server/client; newline STATUS protocol, JSON response, bounded connection attempts, synchronized snapshot.
- [ ] Host integration tests for framing, invalid requests, timeout, queued clients and graceful shutdown pass.
- [ ] Run on student host; link commit and test transcript. Hardware LAN acceptance separately tracked.
Blocked by #4. Blocks S3-A.

## New issue: S3-A — Build final Yocto image with monitoring service

- [ ] Verify host readiness and pinned Poky; commit clean source.
- [ ] BitBake health-monitor-image completes successfully for beaglebone-yocto.
- [ ] Verify Wic and manifest; health-monitor package present; record SHA-256 and source/Poky commits.
- [ ] Document private artifacts and redacted reproducible evidence.
Blocked by #1, #2, S2-B and #6. Blocks S1-D and S3-B.

## New issue: S3-B — Physical board integration and acceptance

- [ ] Flash correct verified Wic to removable SD, boot board, verify model/ARM/OS/root filesystem.
- [ ] Verify service enabled/active and valid local and remote JSON.
- [ ] Capture log bounds and isolated forced rotation.
- [ ] Restart service, repeat checks; verify same boot ID and process restart.
- [ ] Reboot/power-cycle to microSD, verify new boot ID and service auto-start without manual start, repeat remote query.
- [ ] Save genuine serial and PC evidence with image/source commit.
Blocked by S3-A, #3 and S1-D. Blocks S3-C.

## New issue: S3-C — Record final demo and submit auditable project

- [ ] Record authentic physical board, actual image build and live status demonstration.
- [ ] Explain monitor, networking, rotation and restart/reboot results.
- [ ] Fill FINAL_EVIDENCE and record failures/limitations.
- [ ] Public URLs for source, Overview, Schedule, and demo verified; confirm classroom repo and rubric.
Blocked by S3-B. Final project acceptance.

## Closure comment template (only replace fields with actual facts)

```text
Completed the verified scope described above.
Commit: <actual URL>
Tests performed on <actual host or board>: <commands>
Observed result: <actual PASS/FAIL and evidence link>
Remaining work: <linked open follow-on issue or none>
Assignee: @namdeodhawle
```

If partially done: narrow the issue description to verified scope, explicitly list omitted work, create a linked follow-on before closure. Never use this template as a claim of work not performed.
