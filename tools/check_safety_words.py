#!/usr/bin/env python3
"""Counts the words of safety statements line by line, German against English.

Usage (from the root of the repository):
  python3 tools/check_safety_words.py --base REF [--head REF] FILE [FILE=OLDPATH ...]

--base is the German original, --head the translation (default: the working
tree). For every line it counts in German and in English:
  must        muss, müssen, ...          must
  never       nie, niemals               never
  only        nur                        only
  immediately sofort                     immediately
  at most     höchstens                  at most
  at least    mindestens                 at least
  negation    nicht, kein…, nie, ohne,   not, no, never, without, nothing,
              nichts, niemand            none, nobody, n't, cannot
A line is reported if a count differs. That is a hint, not proof: "nur" can
become "just", "erst wenn" becomes "only when". Read the reported lines
German against English. Lines that are the same in both are skipped.

Exit code 1 if lines are reported. Translation steps that run without a
review use it instead of the review (E139).
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import git_show, parse_file_args, read  # noqa: E402

GROUPS = [
    ("must", r"\b(muss|musst|müssen|müsste|müssten|muß)\b", r"\bmust\b"),
    ("never", r"\b(nie|niemals)\b", r"\bnever\b"),
    ("only", r"\bnur\b", r"\bonly\b"),
    ("immediately", r"\bsofort\b", r"\bimmediately\b"),
    ("at most", r"\bhöchstens\b", r"\bat most\b"),
    ("at least", r"\bmindestens\b", r"\bat least\b"),
    ("negation",
     r"\b(nicht|nichts|kein|keine|keinen|keinem|keiner|keines|nie|niemals|ohne|niemand)\b",
     r"\b(not|no|never|without|nothing|none|nobody|cannot)\b|n't\b"),
]
CODE = re.compile(r"`[^`]*`")
LINK = re.compile(r"\]\([^)]*\)")


def counts(text, lang):
    text = LINK.sub("]", CODE.sub(" ", text))
    return [len(re.findall(de if lang == "de" else en, text, re.I)) for _, de, en in GROUPS]


def show(ref, path):
    if ref is None:
        return read(path)
    return git_show(ref, path)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", default="origin/main")
    ap.add_argument("--head", default=None, help="git ref with the translation (default: working tree)")
    ap.add_argument("files", nargs="+")
    args = ap.parse_args()
    total = 0
    for new, old in parse_file_args(args.files):
        de = show(args.base, old).split("\n")
        en = show(args.head, new).split("\n")
        found = []
        for i in range(min(len(de), len(en))):
            if de[i] == en[i]:
                continue
            a, b = counts(de[i], "de"), counts(en[i], "en")
            diff = [f"{g[0]} {x}→{y}" for g, x, y in zip(GROUPS, a, b) if x != y]
            if diff:
                found.append(f"  {i + 1}: {', '.join(diff)}\n      DE: {de[i][:200]}\n      EN: {en[i][:200]}")
        total += len(found)
        print(f"check_safety_words {new}: {'OK' if not found else f'{len(found)} line(s)'}")
        for f in found:
            print(f)
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main())
