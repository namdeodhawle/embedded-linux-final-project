# Final issues — copy, adapt, assign and verify

Repository: https://github.com/namdeodhawle/embedded-linux-final-project/issues

Use the actual existing issues when they already cover the work. Assign solely to `namdeodhawle`. Text marked with braces or brackets requires real values; do not paste unresolved placeholders or tick boxes for unfinished work.

## 1. New issue — S3: Source integration and native release verification

**Description (copy into new issue):**

Integrate final monitor, C client, bounded logging, Yocto recipe and release verification scripts in the repository. Validate the native build and document the target-build boundary.

Definition of Done:
- [ ] Reviewed final source and scripts committed to the individual repository.
- [ ] Strict native compilation and the 20 original test groups pass.
- [ ] Seven Sprint 3 evidence-validation tests pass.
- [ ] Static checks confirm recipe source paths, license checksum and shell syntax.
- [ ] README, test transcript link and known limitations are accessible.
- [ ] Full BitBake build and target acceptance are tracked separately.

Blocked by: #4 (metric implementation) and #6 (logging); TCP implementation test scope is included or tracked in the existing TCP issue. Blocks: final image build follow-on. Assign solely to me.

**Closure comment template — only after actual work:**

```text
Definition of Done verified for source integration and native testing.
Source commit: [actual commit URL]
Test command: ./scripts/sprint3-verify.sh
Result on [actual environment]: [actual results]
Evidence: [actual transcript or GitHub Actions link]
Target BitBake image and physical board acceptance remain open in #[actual follow-on number(s)].
```

## 2. Existing #6 — Timestamped logging and rotation

Edit description to cover actual host implementation and host logging tests. See detailed [Sprint-3-Issues.md](Sprint-3-Issues.md). Keep real-board rotation as a follow-on if not verified.

**Closure comment — only after actual host tests pass:**

```text
Definition of Done verified for host-side timestamped bounded logging.
Commit: [actual commit URL]
Testing: [actual native command and result]; [actual evidence URL]
Physical target rotation and reboot persistence remain in #[actual target follow-on number].
```

## 3. Existing #7 — Sprint 3 Wiki page updates

**Updated description:**

Definition of Done:
- [ ] Existing Project Overview updated with Sprint 3 implementation, architecture, limits and real evidence/status; descriptive edit message saved.
- [ ] Separate linked Schedule updated with actual issue IDs, assignees, blockers, closed and follow-on tasks; descriptive edit message saved.
- [ ] Sprint 2 and Sprint 3 summary pages linked from Overview.
- [ ] Repository README links to existing Overview; actual commit and tested source available.
- [ ] All links verified as accessible; no unverified hardware result claimed.

Blocked by: source publication and creation/update of required issues. Does not require finishing the physical demo in this documentation issue; remaining work is tracked in separate open issues.

**Closure comment — only after actual Wiki publication:**

```text
Definition of Done verified for Sprint 3 Wiki documentation.
Project Overview: https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Project%E2%80%90Overview
Schedule: https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Schedule
Source: [actual commit URL]
Verified: [actual list of saved pages and opened links]. Updated issue states, assignees and blockers in Schedule; the image/physical acceptance remains tracked in #[actual numbers].
```

## 4. Open follow-on — S3: Final Yocto image build and checksum

Definition of Done:
- [ ] Verify build host readiness and exact source/Poky commits.
- [ ] Run final BitBake image for beaglebone-yocto.
- [ ] Verify generated Wic and manifest; record SHA-256 and package existence.
- [ ] Publish redacted build evidence.

Blocked by: source integration issue and #6. Blocks physical acceptance. Assign solely to me; keep open until the build is verified.

## 5. Open follow-on — S3: Physical BeagleBone acceptance and project demonstration

Definition of Done:
- [ ] Boot final image on actual BBB Rev C and verify model, ARM and OS.
- [ ] Verify Ethernet IP, enabled/active service, local and remote JSON.
- [ ] Verify bounded timestamped log rotation.
- [ ] Verify restart and automatic service startup after reboot; preserve real console and client evidence.
- [ ] Document any failures or limitations, and record an authentic demo if needed.

Blocked by final image build; #3 board evidence incomplete. Assign solely to me; keep open until verified. If physical Ethernet or demonstration already has separate issues, link them instead of duplicating them.

## 6. Reconcile historical issues #1–#5

Only use verified existing results and commit/evidence references. #3 was observed closed with incomplete evidence; edit to reflect genuinely completed scope and reference the physical acceptance follow-on by its actual issue number, or reopen if scope cannot be verified. #4 and #5 overlap metric monitoring; link the canonical issue. The original audit describes this prior public state; verify what has changed.
