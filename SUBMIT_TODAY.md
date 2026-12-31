# Final Sprint 3 submission checklist — 31 December 2026

**Course:** Linux Embedded Systems Final Project  
**Project:** BeagleBone Black Embedded Linux Remote Health Monitoring System  
**Student:** individual GitHub account `namdeodhawle`  
**Submission type:** individual repository URL.

## Required artifacts from s3.docx

| Rubric item | Included here | Final action |
|---|---|---|
| All code in project repo, builds and runs, status aligns with issues | Complete C sources, client, Yocto layer, tests, CI config, README | Review, run native tests, commit/push; report target status accurately |
| Project Overview Wiki updated with edit message | `docs/wiki-ready/Project-Overview.md` | Edit existing page and save with edit reason |
| Separate linked Schedule up to date | `docs/wiki-ready/Schedule.md` | Insert actual issue numbers, statuses and blockers; save with edit reason |
| At least one closed issue solely assigned to each individual | Existing #7 (Sprint 3 Wiki) + host integration issue draft | Assign yourself and close only verified work |
| Closed issue has updated DoD, comment, code/test details | `docs/FINAL_ISSUE_COPY_PASTE.md` | Fill truthful commit/test links and actual results |
| Partial work split into referenced follow-on | Follow-on issue drafts in `docs/FINAL_ISSUE_COPY_PASTE.md` | Create/assign follow-on, link actual issue ID, keep open |
| Upcoming work: assignee, defined DoD, blockers | Issue drafts and Schedule | Create/assign issues, add dependencies; actual status only |
| Peer-review submission: individual repo links Overview | README correct Unicode-hyphen Overview link | Open repo signed out and check links; submit exact repository URL |

The supplied rubric does not explicitly require a separate image, demo video, PDF or ZIP upload. A full Yocto build and real board testing are important project outcomes; the supplied reference package cannot establish them. Do not treat host test success as target boot proof.

## Priority 1 — Push current code and test evidence

Follow [Wiki-Publish.md](docs/Wiki-Publish.md). In your existing Ubuntu checkout, back up/reconcile changes first, extract the package outside the clone, then copy the `embedded-linux-final-project` directory contents, preserving hidden files. In that checkout:

```sh
git status -sb
./scripts/sprint3-verify.sh
git status --short
git add README.md SUBMIT_TODAY.md SPRINT1_START_HERE.md SPRINT2_START_HERE.md SPRINT3_START_HERE.md
git add .github .gitignore LICENSE Makefile bootstrap.sh build.sh client docs include meta-health-monitor scripts src tests
git diff --cached --stat
git commit -m "Sprint 3: final source, Yocto integration and verification documentation"
git push origin main
git rev-parse HEAD
```

Use the actual branch and repo if different. Inspect the diff and the evidence before commit; do not stage passwords or raw images. The reference-host transcript is a real run on a Debian x86_64 environment, not your physical board. If the student host run fails, document failure and keep the issue open.

## Priority 2 — Issues and Wiki (all via authenticated GitHub)

1. Use [FINAL_ISSUE_COPY_PASTE.md](docs/FINAL_ISSUE_COPY_PASTE.md) to create the missing host verification issue, final image/board follow-ons, and edit #6/#7. Assign only `namdeodhawle` to each.
2. Save the [Project Overview](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Project%E2%80%90Overview) using `docs/wiki-ready/Project-Overview.md`. Do not create a duplicate with an ASCII hyphen.
3. Save the [Schedule](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Schedule) using `docs/wiki-ready/Schedule.md`, after replacing task labels with actual issue links.
4. Create Sprint-2 and Sprint-3 Wiki pages from the same directory; verify their links.
5. Edit #7 description to match completed Wiki scope; verify saved pages and source commit. Add the truthful closure comment and close #7. If host verification passed, also close the host integration issue with source commit and test evidence. Close #6 only after its logging DoD is satisfied. Reference the open follow-on(s).
6. Update the Schedule again with the real closed/open issue states; add a descriptive Wiki edit summary. Reopen or narrow previously closed cases where evidence is incomplete.

## Priority 3 — Submit (after reviewing actual publication)

**Repository URL:** https://github.com/namdeodhawle/embedded-linux-final-project

Confirm the GitHub Classroom assignment uses this personal repository; if a different course-provisioned repository is required, publish the source and Wiki there and use that URL instead. Verify the reviewer can open the repo and navigate to the Overview and the Schedule in a private browser window.

Do not claim full image generation, hardware acceptance or video completion without actual evidence. If time permits, use [Hardware-Demo.md](docs/Hardware-Demo.md) to generate the image and record authentic board evidence. If not, accurately report the work that remains.
