# Publish the final source, Wiki pages and issues

No GitHub changes were made by the review. You must use your authenticated account. Public repository: https://github.com/namdeodhawle/embedded-linux-final-project. Check whether Coursera assigned a separate Classroom repository; apply changes to the correct repo.

## 1. Review and publish source

Extract the ZIP outside your Git clone. On Ubuntu (modify path to ZIP if needed). Install unzip and rsync from the official package repository if missing:

```sh
mkdir -p ~/bbb-final-package
unzip -q ~/Downloads/BeagleBone_Final_Submission_Pack.zip -d ~/bbb-final-package
git clone https://github.com/namdeodhawle/embedded-linux-final-project.git ~/embedded-linux-final-project
cd ~/embedded-linux-final-project
git status -sb
git pull --ff-only
# Preview before copying; no deletion of existing files:
rsync -avn --exclude='.git' ~/bbb-final-package/embedded-linux-final-project/ ./
# After reviewing the preview:
rsync -av --exclude='.git' ~/bbb-final-package/embedded-linux-final-project/ ./
git status --short
git diff --stat
git diff
./scripts/sprint3-verify.sh
```

If you already have a checkout, use it instead of cloning. If there are local uncommitted changes, back them up and reconcile them before overlaying. Review all new and changed source, docs, tests and AI assistance attribution. Do not stage build directories, Wic, credential hashes or private evidence. 

```sh
git add README.md SPRINT1_START_HERE.md SPRINT2_START_HERE.md SPRINT3_START_HERE.md SUBMIT_TODAY.md
git add .github .gitignore LICENSE Makefile bootstrap.sh build.sh client docs include meta-health-monitor scripts src tests
git diff --cached --stat
git diff --cached
git commit -m "Sprint 2 and 3: integrate monitoring tests and final Yocto acceptance workflow"
git push origin main
git rev-parse HEAD
```

Use the actual branch name if not main. Git may require your own configured authentication; do not paste a token in chat or a command that stores credentials in the repository. Open the repo on GitHub, verify the commit, file tree, and Actions run. CI configuration is present, but CI was not run remotely during this review.

## 2. Update Wiki (existing pages; do not create duplicate Overview)

Visit [existing Project‐Overview](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Project%E2%80%90Overview). The URL uses U+2010, not the ordinary ASCII hyphen. Click Edit; replace body with the contents of `docs/wiki-ready/Project-Overview.md`. Keep the existing page title. Enter an edit summary as written at the bottom of the draft and save. This fixes the malformed machine text, nonexistent src/main.c reference and broken links.

Visit [Schedule](https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Schedule); edit using `docs/wiki-ready/Schedule.md`. First replace missing issue links with actual IDs and add a real project board URL if required.

Create pages **Sprint-2** and **Sprint-3** (ASCII hyphens) using `docs/wiki-ready/Sprint-2.md` and `docs/wiki-ready/Sprint-3.md`. Verify resulting URLs; then add the two links to Overview/Schedule (if the generated URLs differ, edit the links):
- https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Sprint-2
- https://github.com/namdeodhawle/embedded-linux-final-project/wiki/Sprint-3

Retain existing Wiki pages for Sprint 1 history. Edit inaccurate statements, do not manufacture evidence. Update Sprint 3 status again after actual image and board execution.

## 3. Issues

Open [GitHub Issues](https://github.com/namdeodhawle/embedded-linux-final-project/issues), follow `docs/Sprint-3-Issues.md`, create missing issue descriptions and assign solely to your own account. Add actual blocker references and real test/commit evidence. Reconcile #4 and #5 and the incomplete #3. Close #6 only after the verified scope is committed and personally rerun. Close #7 after actual Wiki update is verified; track remaining build/test/demo separately.

## 4. Final verification

- Repo main source matches the tested commit; GitHub Actions passes or failures are documented.
- Public Wiki links correct, Overview and separate Schedule crosslink.
- Actual issue IDs appear in schedule and definitions of done/ blockers reflect real completed work.
- Project-board URL, if required, is real and accessible. No placeholder.
- Publish redacted target evidence and actual video after executing. Include the actual URLs in Sprint 3 Wiki and evidence worksheet.
- Test submission link from logged out/private window to confirm peer graders can view it. Submit the individual repository URL required by Coursera, not just the Wiki URL, unless the rubric explicitly requires otherwise.
