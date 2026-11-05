#!/usr/bin/env python3
"""Prints every changed line of a translation with the German original above it.

Usage:
  python3 tools/side_by_side.py --base origin/main FILE [FILE=OLDPATH ...] [--context N]

For reading a translation in a review, line by line: the line number, the
German line from the base ref, the English line from the working tree. Lines
that did not change are skipped. --context N also shows N unchanged lines
before each changed one.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import die, git_show, parse_file_args, read  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", default="origin/main")
    ap.add_argument("--context", type=int, default=0)
    ap.add_argument("files", nargs="+")
    args = ap.parse_args()
    for new, old in parse_file_args(args.files):
        de_text = git_show(args.base, old)
        if de_text is None:
            die(f"{old} does not exist at {args.base}")
        de, en = de_text.split("\n"), read(new).split("\n")
        print(f"=== {new} (German: {old} at {args.base})")
        if len(de) != len(en):
            print(f"!!! line count differs: German {len(de)}, English {len(en)}. Pairs below may be shifted.")
        shown = -1
        for i, (a, b) in enumerate(zip(de, en)):
            if a == b:
                continue
            for j in range(max(shown + 1, i - args.context), i):
                print(f"{j + 1:5}    {de[j]}")
            print(f"{i + 1:5} DE {a}\n{'':5} EN {b}\n")
            shown = i
        for j in range(len(en), len(de)):
            print(f"{j + 1:5} DE {de[j]}\n{'':5} EN (missing)\n")
        for j in range(len(de), len(en)):
            print(f"{j + 1:5} DE (missing)\n{'':5} EN {en[j]}\n")


if __name__ == "__main__":
    main()
