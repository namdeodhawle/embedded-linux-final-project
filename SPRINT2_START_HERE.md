> Historical sprint material. For the final configuration and acceptance, use [SPRINT3_START_HERE.md](SPRINT3_START_HERE.md). The final image does not enable remote SSH; it uses authenticated serial-console administration and a separate Ethernet client.

# Sprint 2 — submission guide

## Review of the assignment instructions

| Coursera requirement | Package / action |
|---|---|
| Code committed, builds and runs | Source + fresh successful reference host build/test output; push to personal Classroom repo |
| Project Overview Wiki updated with edit message | docs/Project-Overview.md has Sprint 2 update and suggested edit message |
| Schedule Wiki current, blockers and next Sprint | docs/Schedule.md has all 10 planned tasks, status, hours, dependencies and DoD; replace labels with actual issue links |
| At least one completed issue assigned solely to student | S2-A, S2-B and S2-C issue/closure templates; verify locally and close after push |
| Closed issue comments link code and test evidence | docs/Sprint-2-Issues.md |
| Upcoming Sprint 3 issues assigned with DoD | S3-A, S3-B, S3-C in same issue file |
| Individual repository URL linked to overview | README.md links to the known personal repo's wiki; confirm Classroom URL before submission |

The reference host tests pass. The public issue list observed during preparation was empty and GitHub was signed out. This package has not modified the live repository, wiki, issue tracker or course submission. Real hardware evidence and full target build remain pending.

## 1. Merge into existing Git repository

Unzip into a temporary directory. In Ubuntu, navigate to the existing cloned repository. Confirm the origin is the correct **official individual Classroom repository** (the known personal repo is shown below). Copy the package source and documentation into that working tree, not into a nested directory. Review differences before overwriting any personal changes. Do not copy a .git directory, built binaries, build output, passwords or temporary logs.

    git remote -v
    git status
    git pull --ff-only
    # Copy files from extracted package; preserve existing .git and wiki history.
    git status
    git diff

Ensure the README's wiki URL and the source organization links use the real repository. Make scripts executable where needed:

    chmod +x bootstrap.sh build.sh scripts/*.sh

## 2. Verify on your Ubuntu 20.04 PC

    sudo apt update
    sudo apt install build-essential python3 git
    mkdir -p local-evidence
    set -o pipefail
    ./scripts/sprint2-verify.sh | tee local-evidence/sprint2-verification.txt

This compiles and starts a temporary loopback server, checks metrics, protocol, logs and shutdown, and checks the Yocto configuration statically. It is not a hardware test. Review the transcript for errors before proceeding. If successful, copy the actual sanitized evidence into a tracked docs/evidence/student-sprint2-verification.txt file, separate from reference output.

    cp local-evidence/sprint2-verification.txt docs/evidence/student-sprint2-verification.txt
    git status
    git add README.md SPRINT2_START_HERE.md src include client tests scripts docs
    git diff --cached --stat
    git commit -m "Sprint 2: Verify monitoring metrics, TCP service and bounded logs"
    git push origin HEAD
    git rev-parse HEAD

Confirm the commit appears on GitHub. If adding package files modified any unrelated files, stage only reviewed changes. Use the actual commit URL and evidence links in issues. Respect the course's Honor Code; review, understand, adapt and document your own contribution and reference assistance.

## 3. Update the Wiki

In GitHub Wiki open the existing **Project Overview**. Keep personal design content, paste/update the Sprint 2 section from docs/Project-Overview.md, and save with its suggested edit message. Use the overview link from README. Then open **Schedule** and update the table from docs/Schedule.md, preserving actual Sprint 1 accomplishments, real dates, assignee, board URL and actual issue links. Use the suggested edit message. Do not create duplicate wiki pages.

## 4. Create/update and close issues

Open the repository Issues tab. If empty, create S2-A, S2-B and S2-C from docs/Sprint-2-Issues.md. Also create S3-A, S3-B and S3-C and any genuinely unresolved Sprint 1 prerequisites using docs/Sprint-1-Issues.md. Assign each solely to your account, add sprint milestones/labels, and link actual issue numbers in Blocked by/Blocks. If an existing issue covers the same task, update it rather than creating a duplicate.

Optional: if GitHub CLI is already installed and authenticated, scripts/sprint2-issue-drafts.py can create the six new Sprint 2/3 issues and connect their mutual blockers. Run it without --apply to preview all titles (no edits), then run it with --apply only in the correct account and repository. If S1 prerequisite issues are missing, use the manual method or add --include-sprint1. It does not close issues, modify wiki, or overwrite unrelated issue descriptions.

    python3 scripts/sprint2-issue-drafts.py --repo namdeodhawle/embedded-linux-final-project
    python3 scripts/sprint2-issue-drafts.py --repo namdeodhawle/embedded-linux-final-project --include-sprint1 --apply

Once your actual PC build/test succeeds and code is pushed, update the completed Sprint 2 issue DoD, tick verified boxes, add the closure comment with real commit/evidence, resolve actual blockers and then close. Move any unverified scope into linked new issues. Leave full target tasks open. Update Schedule with URLs, status and blockers. Add these issues to the actual public project board if required; schedule and board must agree.

## 5. Peer submission

Title suggestion: BeagleBone Black Embedded Linux Health Monitoring System — Sprint 2

Enter the official individual final-project repository URL (not a ZIP or the Wiki URL). If the previously identified repository is indeed your accepted Classroom repo:
https://github.com/namdeodhawle/embedded-linux-final-project

Before submitting confirm reviewers can open the repo, README, overview, schedule, at least one closed assigned issue with verified DoD/comment, new Sprint 3 issues and actual code commit. No target boot/demo result is claimed by this package. The supplied host-demo transcript is explicitly a native reference demonstration.
