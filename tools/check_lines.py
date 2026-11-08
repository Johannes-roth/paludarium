#!/usr/bin/env python3
"""Line-by-line check of a translation against the German original.

Usage (from anywhere in the repository):
  python3 tools/check_lines.py --base origin/main FILE [FILE=OLDPATH ...]

For every file, the German version at the base ref is compared with the file in
the working tree, line by line. Every line must keep:
  - its kind: blank, heading of the same level, table row with the same number
    of cells, list item with the same indent and marker, code, text
  - all numbers (3,3 → 3.3 is fine), dates, designators (R12, GPIO15, E125),
    `code` spans, link targets (the part before #) and the number of ** (bold)
Frontmatter: keys stay, `decisions` and `updated` stay, `description` keeps its
numbers. The values of `type` and `status` are not checked (in the German originals
they were German until C2a).
Changed anchors (the part after #) are only listed, check_links.py checks them.

Exit code 1 if anything does not match.
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import (code_spans, die, frontmatter_range, git_show, identifiers, line_kind,  # noqa: E402
                    link_targets, numbers, parse_file_args, read, report)


def compare(de_text, en_text):
    findings, notes = [], []
    de, en = de_text.split("\n"), en_text.split("\n")
    if len(de) != len(en):
        findings.append(f"line count differs: German {len(de)}, English {len(en)} "
                        f"(first difference in structure shown below)")
    fm_de, fm_en = frontmatter_range(de), frontmatter_range(en)
    fm_end = fm_de[1] if fm_de else -1
    if (fm_de is None) != (fm_en is None) or (fm_de and fm_de != fm_en):
        findings.append("frontmatter differs in size or is missing")
    fence_de = fence_en = False
    for i, (a, b) in enumerate(zip(de, en), 1):
        ka, kb = line_kind(a, fence_de), line_kind(b, fence_en)
        if ka == "fence":
            fence_de = not fence_de
        if kb == "fence":
            fence_en = not fence_en
        if i - 1 <= fm_end:
            ka_key, kb_key = a.partition(":")[0], b.partition(":")[0]
            if ka_key != kb_key:
                findings.append(f"{i}: frontmatter key {ka_key!r} → {kb_key!r}")
            elif ka_key in ("decisions", "updated") and a != b:
                findings.append(f"{i}: frontmatter {ka_key} changed: {a!r} → {b!r}")
            elif ka_key == "description" and numbers(a, "de") != numbers(b, "en"):
                findings.append(f"{i}: description: numbers {numbers(a, 'de')} → {numbers(b, 'en')}")
            continue
        if a == b:
            continue
        if ka != kb:
            findings.append(f"{i}: kind of line {ka} → {kb}\n      DE: {a[:120]}\n      EN: {b[:120]}")
            if len(de) != len(en):
                break  # lines are shifted, everything after this would be noise
            continue
        checks = [
            ("numbers", numbers(a, "de"), numbers(b, "en")),
            ("designators", identifiers(a), identifiers(b)),
            ("code", code_spans(a), code_spans(b)),
            ("link targets", link_targets(a)[0], link_targets(b)[0]),
            ("bold markers", a.count("**"), b.count("**")),
        ]
        for name, x, y in checks:
            if x != y:
                if isinstance(x, list):
                    gone = [t for t in x if t not in y or x.count(t) > y.count(t)]
                    new = [t for t in y if t not in x or y.count(t) > x.count(t)]
                    findings.append(f"{i}: {name}: missing {sorted(set(gone))}, new {sorted(set(new))}\n"
                                    f"      DE: {a[:160]}\n      EN: {b[:160]}")
                else:
                    findings.append(f"{i}: {name}: {x} → {y}\n      DE: {a[:160]}\n      EN: {b[:160]}")
        fa, fb = link_targets(a)[1], link_targets(b)[1]
        if fa != fb:
            notes.append(f"{i}: anchors {[f for f in fa if f]} → {[f for f in fb if f]}")
    return findings, notes


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", default="origin/main", help="git ref with the German original (default origin/main)")
    ap.add_argument("files", nargs="+", help="FILE or FILE=OLDPATH")
    args = ap.parse_args()
    code = 0
    for new, old in parse_file_args(args.files):
        de = git_show(args.base, old)
        if de is None:
            die(f"{old} does not exist at {args.base}")
        findings, notes = compare(de, read(new))
        code |= report(findings, f"check_lines {new}")
        for n in notes:
            print(f"  (info) {n}")
    sys.exit(code)


if __name__ == "__main__":
    main()
