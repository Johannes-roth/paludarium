#!/usr/bin/env python3
"""Checks all relative links in the Markdown files of the repository.

Usage:
  python3 .github/tools/check_links.py [--archive]

Every link target must exist, and an anchor (#…) must match a heading of the
target file, using GitHub's rules: lower case, spaces → -, punctuation removed,
a repeated heading gets -1, -2, … Also checks the `docs` paths in
hardware_design/assembly_plan/layout.json. Links inside `code` and code blocks
are skipped. archive/ is skipped unless --archive is given.

Exit code 1 if a link is dead.
"""
import argparse
import collections
import json
import os
import re
import sys
import urllib.parse

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LINK = re.compile(r"\]\(([^)\s]+)(?:\s+\"[^\"]*\")?\)")
CODE = re.compile(r"`[^`]*`")


def read(path):
    with open(os.path.join(ROOT, path), encoding="utf-8") as f:
        return f.read()


def rel(path):
    """Path relative to the repository root, with forward slashes."""
    return os.path.relpath(os.path.abspath(path), ROOT).replace(os.sep, "/")


def md_files(include_archive=False):
    for dp, dn, fn in os.walk(ROOT):
        dn[:] = [d for d in dn if d != ".git" and (include_archive or rel(os.path.join(dp, d)) != "archive")]
        for f in fn:
            if f.endswith(".md"):
                yield rel(os.path.join(dp, f))


def report(findings, title):
    """Print findings, return exit code."""
    if findings:
        print(f"{title}: {len(findings)} finding(s)")
        for f in findings:
            print("  " + f)
        return 1
    print(f"{title}: OK")
    return 0

_anchors = {}


def slug(heading):
    h = re.sub(r"<[^>]+>", "", heading).strip().lower()
    h = re.sub(r"\[([^\]]*)\]\([^)]*\)", r"\1", h)
    h = re.sub(r"[`*_~]", "", h)
    h = re.sub(r"[^\w\- ]", "", h)
    return h.replace(" ", "-")


def anchors(path):
    if path not in _anchors:
        found, count, fence = set(), collections.Counter(), False
        for line in read(path).split("\n"):
            if line.lstrip().startswith("```"):
                fence = not fence
            if fence:
                continue
            m = re.match(r"#{1,6}\s+(.*?)\s*#*\s*$", line)
            if m:
                s = slug(m.group(1))
                found.add(s if count[s] == 0 else f"{s}-{count[s]}")
                count[s] += 1
            found.update(re.findall(r'<a (?:name|id)="([^"]+)"', line))
        _anchors[path] = found
    return _anchors[path]


def check_target(src, target):
    path, _, frag = target.partition("#")
    if path:
        full = os.path.normpath(os.path.join(ROOT, os.path.dirname(src), urllib.parse.unquote(path)))
    else:
        full = os.path.join(ROOT, src)
    if not os.path.exists(full):
        return "target missing"
    if frag and full.endswith(".md"):
        if urllib.parse.unquote(frag).lower() not in anchors(os.path.relpath(full, ROOT)):
            return "anchor missing"
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--archive", action="store_true", help="also check the files in archive/")
    args = ap.parse_args()
    bad, n = [], 0
    for src in sorted(md_files(args.archive)):
        fence = False
        for i, line in enumerate(read(src).split("\n"), 1):
            if line.lstrip().startswith("```"):
                fence = not fence
            if fence:
                continue
            for t in LINK.findall(CODE.sub("", line)):
                if re.match(r"(https?|mailto):", t):
                    continue
                n += 1
                err = check_target(src, t)
                if err:
                    bad.append(f"{src}:{i}: {err}: {t}")
    layout = "hardware_design/assembly_plan/layout.json"
    if os.path.exists(os.path.join(ROOT, layout)):
        def walk(x):
            if isinstance(x, dict):
                for k, v in x.items():
                    if k == "docs" and isinstance(v, str):
                        yield v
                    else:
                        yield from walk(v)
            elif isinstance(x, list):
                for v in x:
                    yield from walk(v)
        for d in walk(json.loads(read(layout))):
            n += 1
            if not os.path.exists(os.path.join(ROOT, d.partition("#")[0])):
                bad.append(f"{layout}: docs path missing: {d}")
    code = report(bad, f"check_links ({n} links)")
    sys.exit(code)


if __name__ == "__main__":
    main()
