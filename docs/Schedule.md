# Project Schedule — 33 planned hours

This worksheet describes planned work, not completed sprint evidence. Create real GitHub issues in the official Classroom repo, assign them to yourself, link each dependency in both directions and update status from actual work. Replace placeholder IDs with real links; add the public Project-Schedule board URL.

| Sprint | Planned scope | Effort |
| --- | --- | ---: |
| 1 | Yocto environment, board configuration, image, boot and Ethernet | 11 h |
| 2 | Monitoring service, client and diagnostic logs | 11 h |
| 3 | Integration, hardware acceptance, demo | 11 h |
| **Total** | | **33 h** |

## Issue templates and definitions of done

| ID | Sprint | Title | Hours | Depends on | Blocks | Definition of Done |
| --- | --- | --- | ---: | --- | --- | --- |
| S1-A | 1 | Prepare Yocto build environment | 3 | None | S1-B | Record host OS, pinned revision and successful environment setup. Commit setup scripts. |
| S1-B | 1 | Configure BSP and build baseline image | 4 | S1-A | S1-C | Commit target configuration/layer; record successful BitBake result and image artifact. |
| S1-C | 1 | Boot custom image on physical board | 2 | S1-B | S1-D | Confirm model, ARM architecture and custom Linux image on the board. Record boot evidence. |
| S1-D | 1 | Verify network and remote access | 2 | S1-C | S3-B | Verify Ethernet addressing and PC communication; document SSH/console and output. |
| S2-A | 2 | Implement CPU, memory and uptime metrics | 4 | None | S2-B | Commit monitor module; verify CPU delta math, memory calculations, uptime parsing and host unit tests. |
| S2-B | 2 | Implement TCP server and client | 5 | S2-A | S3-A | Commit service/client; verify valid reply, malformed input, timeout, queued clients, disconnect recovery and graceful shutdown. |
| S2-C | 2 | Implement bounded log and host tests | 2 | S2-A | S3-A | Commit logger/tests; verify timestamped JSON records and rotation size limits. |
| S3-A | 3 | Integrate service into Yocto and auto-start | 4 | S2-B, S2-C, S1-B | S3-B | Build target image; verify installed executables and service enabled. |
| S3-B | 3 | Verify service on physical BeagleBone | 5 | S1-D, S3-A | S3-C | Record board reboot, autostart, remote TCP response, log tail and restart behavior. |
| S3-C | 3 | Record demo and publish test results | 2 | S3-B | None | Publish actual demo URL and verified sprint results; reconcile schedule and issues. |

## Issue status and schedule updates

All issue status, assignees, dates, blockers and URLs must reflect your real project. The ID labels above are planning identifiers, not GitHub issue numbers. The reference package has host-test results, not student hardware results.

For each resolved issue, edit the issue description to match the work actually completed. Verify its DoD, add a comment with the relevant commit and tests, and close it only when verified. If partial, redefine the completed portion accurately and link a new follow-on issue for the unfinished part. Assign the next sprint's issues to yourself.

## Sprint 1 checkpoint

Status below reflects the **reference package**, not verified student-host or target execution. Review and rerun before closing issues. Replace IDs with actual GitHub links and add the actual dates.

| Task | Reference status | Open dependency / blocker |
|---|---|---|
| S1-A | Setup helper and readiness script prepared; shell syntax verified | Actual Ubuntu dependency installation and pinned checkout pending |
| S1-B | Configuration and local-file static checks passed | S1-A and full BitBake build/artifact pending |
| S1-C | Hardware identity script prepared | S1-B; physical microSD boot pending |
| S1-D | Network verification script prepared | S1-C; real Ethernet/SSH test pending |
| S2-A | Upcoming | Review existing reference code and verify on student host |
| S2-B | Upcoming | S2-A |
| S2-C | Upcoming | S2-A |

If the planned original DoD can't be completed, split verified configuration/static-test work from outstanding build and hardware tasks, link the new follow-on issue and update its blockers. Use [Sprint 1 report](Sprint-1) if a corresponding Wiki page is created; otherwise link to the committed docs/Sprint-1.md in the actual repository.

The public Classroom repo, board/project URL, actual dates, assignees, commit URLs and issue links must be filled by the student. No issue is represented as closed solely because the reference package exists.
