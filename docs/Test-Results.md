# Sprint 2 verification report

**Reference environment:** Debian GNU/Linux 13, Linux x86_64, GCC 14.2.0, Python 3.12.16. This is not a physical BeagleBone or the student's Ubuntu PC.

| Check | Result |
|---|---|
| Strict C11 compile, warnings as errors | PASS |
| Strict counter parsing, overflow and guest accounting | PASS |
| CPU counter delta, reset and malformed input | PASS |
| Memory negative, duplicate, unit and zero-available fields | PASS |
| Memory calculations and invalid fields | PASS |
| Uptime malformed and negative input | PASS |
| Uptime and non-finite input | PASS |
| JSON serialization and bounded output | PASS |
| JSON finite/range validation | PASS |
| Exact log threshold, repeated rotation and oversized record | PASS |
| Symlink, missing directory and FIFO errors | PASS |
| TCP live JSON metrics | PASS |
| Compiled C client | PASS |
| Fragmented request | PASS |
| CRLF and first-line framing | PASS |
| Invalid and oversized requests | PASS |
| Disconnect recovery and 12 queued requests | PASS |
| Timestamped logs and two-file bounds | PASS |
| Idle client timeout and recovery | PASS |
| Graceful SIGTERM | PASS |
| Server and client port validation | PASS |
| Shell syntax, recipe source paths, license hash, target selection | PASS (static only) |
| Full BitBake build, ARM cross-compilation, .wic image | NOT RUN |
| Physical board boot, Ethernet and auto-start | NOT RUN |

Actual execution: [reference transcript](evidence/sprint2-reference-verification.txt). Rerun scripts/sprint2-verify.sh on your Ubuntu host. Do not describe the reference tests as personally performed or as target tests.
