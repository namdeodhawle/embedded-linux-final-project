> Historical sprint material. For the final configuration and acceptance, use [SPRINT3_START_HERE.md](../SPRINT3_START_HERE.md). The final image does not enable remote SSH; it uses authenticated serial-console administration and a separate Ethernet client.

# Sprint 1 status — build and hardware preparation

## Scope

| Task | Planned hours | Current evidence |
|---|---:|---|
| S1-A Prepare Yocto host and pinned source | 3 | Host/setup scripts available, static checks passed; Ubuntu package setup and clone pending |
| S1-B Configure BSP and image | 4 | Machine/layer/recipe paths validated statically; BitBake parse/build and .wic pending |
| S1-C Boot on BeagleBone Black Rev C | 2 | Board validation script ready; physical test pending |
| S1-D Ethernet and remote access | 2 | SSH verification script ready; physical network test pending |
| Total | 11 | Planned effort, not a claim of hours worked |

## Verified reference checks

- [Actual reference validation output](evidence/reference-validation.txt)
- [Actual reference host readiness output](evidence/reference-host-readiness.txt)

Native GCC compilation, CPU/memory/uptime and JSON unit tests, TCP requests, client, fragmentation, malformed input, disconnect recovery, concurrent queued requests, log rotation, timeout, graceful shutdown, and CLI tests passed. Shell syntax, recipe file references, license checksum and configured machine/tag/image also passed static inspection.

The x86-64 reference environment has Debian 13, approximately 19 GB available storage, no Poky checkout and missing build dependencies. It is not the student's Ubuntu 20.04 host. Full BitBake, ARM execution, board boot and SSH were NOT tested here.

## Student evidence record

Add actual GitHub commit URL and dates; record your own host and hardware results as you execute SPRINT1_START_HERE.md. Record the actual .wic artifact name and checksum, actual boot output and actual remote command output. If any check fails, update blocker and create a follow-on issue. Do not substitute reference test logs for your own hardware results.

## Sprint 2

Create and assign S2-A, S2-B and S2-C. They retain the planned 11-hour scope. Existing starter/reference code must be reviewed and adapted; verify each planned feature in your own environment. Use the issue drafts and link actual issue numbers from Schedule.
