# Sprint 3 — Image integration, hardware acceptance and demo

## Goal

Build the final Yocto image for BeagleBone Black Rev C, demonstrate the monitoring service over Ethernet, demonstrate bounded logging and automatic startup after reboot, and finish the repository/Wiki/issue evidence.

| Deliverable | Status on 31 December 2026 |
|---|---|
| Source integration and final configuration | Prepared in local package; static checks passed |
| Image build wrapper and manifest/checksum evidence | Implemented; real BitBake execution pending |
| Target acceptance script installed by recipe | Implemented; static source checks passed; target execution pending |
| Host TCP evidence validator | Seven regression groups passed on reference host |
| Sprint 2 native regression | 20 test groups passed on reference host |
| Final image boot and actual board demo | Not verified; student hardware required |
| Wiki, issues and publication | Updated documents prepared; GitHub changes not published |

## Acceptance

Follow [Hardware and Demo](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/Hardware-Demo.md). On the board via authenticated serial console, run `health-target-accept`; on the PC run `./scripts/sprint3-accept.sh BOARD_IPV4 before`. Perform service restart and reboot/power-cycle separately, repeat tests in the corresponding phases, compare the boot ID and service MainPID, and collect real console output. Verify the board clock, network IP, service state and logs; do not infer board operation from a PC-only response.

## Evidence

[Reference host verification](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/evidence/2026-12-31-final-submission-host-verification.txt) (available after publication). Fill out [Final evidence worksheet](https://github.com/namdeodhawle/embedded-linux-final-project/blob/main/docs/FINAL_EVIDENCE.md) only with actual results. Add your final demo URL after recording.

## Limitations

This is not a production security solution. The status protocol is plaintext and unauthenticated, intended for an isolated trusted LAN. The service handles queued clients sequentially. Timestamp accuracy depends on the target clock; the log's two-file size limit assumes a stable configuration and no pre-existing oversized logs. No physical target test or video is claimed yet.

**Wiki edit reason:** Add Sprint 3 implementation, target acceptance criteria, genuine host evidence, pending image and demo work.

## Sprint 3 peer-review submission

The supplied Sprint 3 rubric calls for committed code, an updated Overview and linked Schedule, assigned issues with verified DoDs and blockers, and the individual repository URL. The complete host verification was rerun successfully (20 application groups and 7 validator tests); this does not attest to physical target operation. Image build and target follow-on tasks must reflect actual results.
