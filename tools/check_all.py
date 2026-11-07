#!/usr/bin/env python3
"""Runs all checks for a translation step and prints a summary.

Usage (from the root of the repository):
  python3 tools/check_all.py --base origin/main FILE [FILE=OLDPATH ...]

FILE are the translated files. Runs:
  1. check_lines.py     line by line against the German original
  2. check_glossary.py  glossary terms
  3. check_german.py    German left over (not for project/glossary.md)
  4. check_links.py     all links and anchors in the repository
  5. build.py --check   assembly plan: no warnings, generated files up to date
  6. check_netlist.py   connections.json against the base ref
  7. check_safety_words.py  must, never, only, negations line by line (E139)

Step 5 generates the plan again. If only the date "generated" changes, the old
files are put back. If more changes, the new files stay: commit them.

Exit code 1 if any check has findings. Copy the summary into the PR.
"""
import argparse
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import ROOT, parse_file_args  # noqa: E402

TOOLS = os.path.dirname(os.path.abspath(__file__))
PLAN = "hardware_design/assembly_plan"
GENERATED = [f"{PLAN}/connections.json", f"{PLAN}/assembly_plan.html"]
DATE = re.compile(r'"generated": "\d{4}-\d{2}-\d{2}"')


def run(cmd):
    print(f"$ {' '.join(cmd)}", flush=True)
    r = subprocess.run(cmd, cwd=ROOT, capture_output=True, text=True)
    out = (r.stdout + r.stderr).rstrip()
    if out:
        print(out)
    print(flush=True)
    return r.returncode, out


def plan_check():
    saved = {}
    for f in GENERATED:
        with open(os.path.join(ROOT, f), encoding="utf-8") as fh:
            saved[f] = fh.read()
    code, out = run([sys.executable, f"{PLAN}/build.py", "--check"])
    changed = []
    for f in GENERATED:
        with open(os.path.join(ROOT, f), encoding="utf-8") as fh:
            new = fh.read()
        if DATE.sub("", new) == DATE.sub("", saved[f]):
            with open(os.path.join(ROOT, f), "w", encoding="utf-8") as fh:
                fh.write(saved[f])
        else:
            changed.append(f)
    if changed:
        print(f"generated files were not up to date and are now generated again, commit them: {changed}\n")
    return 1 if code or changed else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", default="origin/main")
    ap.add_argument("files", nargs="+")
    args = ap.parse_args()
    files = [f"{n}={o}" if n != o else n for n, o in parse_file_args(args.files)]
    prose = [f for f in files if not f.startswith("project/glossary.md")]
    py = [sys.executable]
    results = [
        ("check_lines", run(py + [f"{TOOLS}/check_lines.py", "--base", args.base] + files)[0]),
        ("check_glossary", run(py + [f"{TOOLS}/check_glossary.py", "--base", args.base] + files)[0]),
        ("check_german", run(py + [f"{TOOLS}/check_german.py"] + prose)[0] if prose else 0),
        ("check_links", run(py + [f"{TOOLS}/check_links.py"])[0]),
        ("build.py --check", plan_check()),
        ("check_netlist", run(py + [f"{TOOLS}/check_netlist.py", "--base", args.base])[0]),
        ("check_safety_words", run(py + [f"{TOOLS}/check_safety_words.py", "--base", args.base] + files)[0]),
    ]
    print("Summary")
    for name, code in results:
        print(f"  {'OK      ' if code == 0 else 'FINDINGS'}  {name}")
    sys.exit(1 if any(c for _, c in results) else 0)


if __name__ == "__main__":
    main()
