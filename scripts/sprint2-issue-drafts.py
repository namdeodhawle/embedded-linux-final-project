#!/usr/bin/env python3
"""Preview or create scoped sprint issues via an already authenticated gh CLI."""
import argparse
import json
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[1]
DEPS = {
    "S1-A": [], "S1-B": ["S1-A"], "S1-C": ["S1-B"], "S1-D": ["S1-C"],
    "S2-A": [], "S2-B": ["S2-A"], "S2-C": ["S2-A"],
    "S3-A": ["S1-A", "S1-B", "S2-B", "S2-C"],
    "S3-B": ["S1-C", "S1-D", "S3-A"], "S3-C": ["S3-B"],
}

def sections(path, level):
    pattern = re.compile(r"^" + level + r" (S[123]-[A-D]) — (.+)$", re.M)
    text = path.read_text()
    result = {}
    for m in pattern.finditer(text):
        tail = text[m.end():]
        body = re.split(r"^#{1,3} ", tail, maxsplit=1, flags=re.M)[0].strip()
        body = re.split(r"^\*\*Closure comment", body, maxsplit=1, flags=re.M)[0].strip()
        body = re.sub(r"(?s)\n\*\*Blocked by:\*\*.*$", "", body)
        body = re.sub(r"(?s)\nBlocked by:.*$", "", body)
        result[m.group(1)] = (m.group(1) + " — " + m.group(2), body)
    return result

def gh(*args):
    return subprocess.check_output(["gh", *args], text=True).strip()

def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--repo", required=True, help="owner/repository")
    ap.add_argument("--include-sprint1", action="store_true")
    ap.add_argument("--apply", action="store_true", help="create issues in the given repo")
    args = ap.parse_args()
    if not re.fullmatch(r"[\w.-]+/[\w.-]+", args.repo):
        ap.error("Use owner/repository")
    drafts = sections(ROOT / "docs/Sprint-2-Issues.md", "##")
    if args.include_sprint1:
        drafts.update({k:v for k,v in sections(ROOT / "docs/Sprint-1-Issues.md", "###").items() if k.startswith("S1-")})
    for key in sorted(drafts):
        print(drafts[key][0])
    if not args.apply:
        print("Preview only; no GitHub changes.")
        return
    login = gh("api", "user", "--jq", ".login")
    print("Creating missing issues in", args.repo, "assigned to", login, flush=True)
    existing = json.loads(gh("issue", "list", "--repo", args.repo, "--state", "all",
                             "--limit", "1000", "--json", "number,title,url"))
    links, new = {}, {}
    for issue in existing:
        match = re.match(r"^(S[123]-[A-D])\b", issue["title"])
        if match:
            key = match.group(1)
            if key in links:
                raise SystemExit("Multiple issues for " + key + "; reconcile manually before creating anything.")
            links[key] = issue
    for key in sorted(drafts):
        if key in links:
            print("Existing:", key, links[key]["url"], "(not modified)")
            continue
        title, body = drafts[key]
        url = gh("issue", "create", "--repo", args.repo, "--title", title,
                 "--body", body + "\n\nDependency links will be added below.",
                 "--assignee", login)
        number = int(url.rsplit("/", 1)[-1])
        links[key] = new[key] = {"number": number, "url": url}
        print("Created:", key, url, flush=True)
    def link(key):
        return f"#{links[key]['number']}" if key in links else key + " (link actual issue manually)"
    for key in sorted(new):
        title, body = drafts[key]
        blocks = [k for k, deps in DEPS.items() if key in deps]
        body += "\n\n**Blocked by:** " + (", ".join(map(link, DEPS[key])) or "None")
        body += "\n\n**Blocks:** " + (", ".join(map(link, blocks)) or "None")
        gh("issue", "edit", str(new[key]["number"]), "--repo", args.repo, "--body", body)
    print("\nActual issue links for Schedule Wiki:")
    for key, issue in sorted(links.items()):
        print(f"{key}: {issue['url']}")
    print("No issues closed. Update existing descriptions, project board and Wiki manually; close only after DoD verification.")

if __name__ == "__main__":
    main()
