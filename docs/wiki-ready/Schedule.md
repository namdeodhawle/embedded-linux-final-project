# Schedule — Sprint 3 delivery checkpoint

[Project Overview](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Project%E2%80%90Overview) · [Issues](https://github.com/namdeodhawle/embedded-linux-final-project/issues)

Student: namdeodhawle (individual). Estimated effort, not actual time spent: 11 hours per sprint (33 total). Add the real public Project-Schedule board URL if the course requires it; no board URL has been verified.

| Sprint | Objective | Est. hours | Status at review |
|---|---|---:|---|
| 1 | Host, BSP/image, board and network | 11 | Three closed issues; board evidence incomplete; Ethernet issue missing |
| 2 | Monitoring, TCP and logs | 11 | Reference implementation passes; two overlapping closed issues, logging issue open; source not yet visibly published |
| 3 | Image integration, target acceptance and final demo | 11 | Code/docs prepared locally; target build and tests pending; Wiki update issue open |

## Actual issue mapping and planned work

| Task | Issue | Hours | Blocked by | Actual review status / action |
|---|---|---:|---|---|
| S1-A Host | [#1](https://github.com/namdeodhawle/embedded-linux-final-project/issues/1) | 3 | None | Closed; verify real readiness evidence |
| S1-B BSP build | [#2](https://github.com/namdeodhawle/embedded-linux-final-project/issues/2) | 4 | #1 | Closed; confirm successful image build evidence |
| S1-C Board boot | [#3](https://github.com/namdeodhawle/embedded-linux-final-project/issues/3) | 2 | #2 | Closed; incomplete DoD; keep verified scope or reopen/link follow-on |
| S1-D Ethernet | Create | 2 | #3, S3-A | Missing; include physical LAN and remote client checks |
| S2-A Metrics | [#4](https://github.com/namdeodhawle/embedded-linux-final-project/issues/4), [#5](https://github.com/namdeodhawle/embedded-linux-final-project/issues/5) | 4 | None | Both closed; duplicate scope; designate canonical #4 and link #5 |
| S2-B TCP | Create | 5 | #4 | Host tests pass; publish code, rerun and link evidence |
| S2-C Logging | [#6](https://github.com/namdeodhawle/embedded-linux-final-project/issues/6) | 2 | #4 | Open; host rotation tests pass; close verified scope after student verification |
| S3-H Host integration / native verification | Create | — | #4, #6, S2-B | Reference tests pass; publish and personally verify |
| S3-A Image | Create | 4 | #1, #2, S2-B, #6, S3-H | Final build scripts prepared; successful image and manifest required |
| S3-B Hardware acceptance | Create | 5 | #3, S1-D, S3-A | Pending target execution |
| S3-C Demo and publication | [#7](https://github.com/namdeodhawle/embedded-linux-final-project/issues/7) + demo issue if separate | 2 | S3-B for final completion | Wiki issue open, demo recording pending |

Assign each issue solely to namdeodhawle. Replace "Create" with real issue URLs after creation; remove duplicate effort and keep task dependencies explicit. Only close work after the actual definition of done and evidence are recorded. For partial tasks, close only verified scope and create a linked follow-on issue for unfinished work.

[Full issue descriptions and closure guidance](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/Sprint-3-Issues.md)

**Wiki edit reason:** Reconcile real issue IDs, Sprint 2 tests and Sprint 3 remaining image/board/demo dependencies.


[Sprint 2](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Sprint-2) · [Sprint 3](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Sprint-3) — verify these URLs after creating the pages.

## Final follow-on work

The supplied Sprint 3 rubric requests the individual repository link, code, updated Wiki/Schedule and issue traceability. After the actual Wiki and source verification, close their verified issue scopes and reference open final image/board acceptance issues. Update all IDs and statuses after creating/closing the real issues. See [final issue drafts](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/FINAL_ISSUE_COPY_PASTE.md).
