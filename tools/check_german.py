#!/usr/bin/env python3
"""Finds German left over in translated files.

Usage:
  python3 tools/check_german.py FILE [FILE ...] [--allow WORD ...]

A line counts as German if it has an umlaut or ß, or a common German function
word (und, oder, nicht, der, die, das, mit, für, ...), outside `code`, link
targets and URLs. Names with umlauts can be allowed (Würth, Nissō are allowed
by default, more with --allow).

German text in quotes („…“ or “…”) is listed separately as info: such quotes stay German
on purpose (texts on the device, references to sections of files that are still
German) and must be named in the PR. The values of `type` and `status` in the
frontmatter are skipped (in the German originals they were German until C2a).

Not meant for project/glossary.md, which is German on purpose.

Exit code 1 if German is found outside quotes.
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import CODE, LINK, frontmatter_range, parse_file_args, read, report  # noqa: E402

ALLOW = {"Würth", "Nissō", "Nisso", "Zensui", "ゼンスイ株式会社", "Marukan"}
WORDS = ("und oder nicht der die das den dem des ein eine einen einem einer ist sind wird werden "
         "mit für bei auf aus nach von vom zum zur über unter auch noch nur wenn dann weil dass "
         "sich wie im als bis ohne kein keine siehe oben unten hier dort beim ab zuerst danach erst sonst "
         "immer wieder schon jede jeder jedes alle allen beide kann muss soll darf wurde bzw").split()
GERMAN = re.compile(r"[äöüÄÖÜß]|(?<![\w-])(" + "|".join(WORDS) + r")(?![\w-])")
QUOTE = re.compile(r"„[^“]*“|“[^”]*”")
URL = re.compile(r"https?://\S+")


def scan(text, allow):
    found, quoted = [], []
    lines = text.split("\n")
    fm = frontmatter_range(lines)
    for i, line in enumerate(lines):
        if fm and fm[0] <= i <= fm[1] and re.match(r"(type|status):", line):
            continue
        t = URL.sub(" ", CODE.sub(" ", LINK.sub("] ", line)))
        for w in allow:
            t = t.replace(w, " ")
        for q in QUOTE.findall(t):
            if GERMAN.search(q):
                quoted.append(f"{i + 1}: {q}")
        t = QUOTE.sub(" ", t)
        m = GERMAN.search(t)
        if m:
            s = max(0, m.start() - 50)
            found.append(f"{i + 1}: …{t[s:m.end() + 50].strip()}…")
    return found, quoted


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("files", nargs="+")
    ap.add_argument("--allow", nargs="*", default=[], help="more names that may contain umlauts")
    args = ap.parse_args()
    code = 0
    for new, _ in parse_file_args(args.files):
        found, quoted = scan(read(new), ALLOW | set(args.allow))
        code |= report(found, f"check_german {new}")
        for q in quoted:
            print(f"  (info, German in quotes) {q}")
    sys.exit(code)


if __name__ == "__main__":
    main()
