# Reference implementation verification

The reference code was compiled and tested in an x86-64 Linux development environment. These results describe the reference environment, not the student's Ubuntu PC or BeagleBone Black.

| Check | Result |
| --- | --- |
| GCC native compile with strict warnings and -Werror | PASS |
| CPU counter delta, malformed counters and reset handling | PASS |
| Memory parsing and invalid values | PASS |
| Uptime parser and non-finite values | PASS |
| Bounded JSON formatting | PASS |
| Live metric TCP request/response | PASS |
| Compiled C client | PASS |
| Fragmented request | PASS |
| Invalid/oversized requests | PASS |
| Disconnect recovery and queued clients | PASS |
| Log content and two-file rotation | PASS |
| Idle client timeout | PASS |
| Graceful SIGTERM | PASS |
| CLI invalid port | PASS |
| Full target BitBake build | NOT RUN |
| ARM cross-compilation and image boot | NOT RUN |
| BeagleBone Black Rev C TCP, SSH and auto-start | NOT RUN |
| Official course grading | NOT RUN |

Actual reference host output: [host-demo-output.txt](host-demo-output.txt). Run `make test` in your own environment and record your verified results. The target metadata was authored for Kirkstone, but has not been validated by BitBake in this environment (no Poky/BitBake toolchain or physical target).
