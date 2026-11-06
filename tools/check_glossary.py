#!/usr/bin/env python3
"""Checks that a translation uses the terms of the glossary.

Usage:
  python3 tools/check_glossary.py --base origin/main FILE [FILE=OLDPATH ...]

Reads the tables "German | English | Meaning" in project/glossary.md (from the
working tree, so terms added in the same PR count). For every line, if the
German original contains a glossary term (also inflected or as the start of a
compound, e.g. "Hauptschalters"), the English line must contain the English
term of that row (also with a plural or other ending). Several terms in one
cell are matched by position ("Draht, Litze | wire, stranded wire"). If the
cells have a different number of terms, any English term of the row counts.

A term of several words may also appear shortened to one distinctive word
("LED matrix" → "matrix"), see --forms for the list.

Not checked: text in `code`, link targets, and German text in „…“ quotes (it
stays German, e.g. texts on the device). Results are hints: a hint is either
fixed or explained in the PR (e.g. a compound that means something else).

Exit code 1 if there are hints.
"""
import argparse
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import CODE, LINK, die, frontmatter_range, git_show, parse_file_args, read, report  # noqa: E402

GLOSSARY = "project/glossary.md"
W = "A-Za-zÄÖÜäöüß0-9"
# Sections whose tables map values and keywords, not words of the prose
SKIP_SECTIONS = ("Frontmatter", "abbreviations")
# Words too general to stand for a longer term on their own
STOP = {"main", "power", "small", "signal", "high", "side", "safe", "state", "start",
        "line", "time", "point", "board", "value", "check", "page", "type",
        "voltage", "current", "input", "output", "control", "checks", "during", "relative"}


def clean(cell):
    cell = re.sub(r"\([^)]*\)", "", cell)  # remarks in brackets
    cell = cell.replace("*", "").replace("`", "")
    out = []
    for t in cell.split(","):
        q = re.search(r'"([^"]+)"', t)  # 'short "Prio"' → Prio
        t = (q.group(1) if q else t).strip()
        if t:
            out.append(t)
    return out


def load_glossary(text):
    """List of (german term, [english terms]) from all tables with the header German | English | ..."""
    rows, header_ok, skip = [], False, False
    for line in text.split("\n"):
        if line.startswith("## "):
            skip = any(w in line for w in SKIP_SECTIONS)
        if skip or not line.startswith("|"):
            header_ok = False
            continue
        cells = [c.strip() for c in line.strip().strip("|").split("|")]
        if cells[:2] == ["German", "English"]:
            header_ok = True
            continue
        if not header_ok or re.fullmatch(r"[-: ]+", cells[0]) or len(cells) < 2:
            continue
        de, en = clean(cells[0]), clean(cells[1])
        if not de or not en:
            continue
        for i, d in enumerate(de):
            rows.append((d, [en[i]] if len(de) == len(en) else en))
    return rows


def short_forms(rows):
    """For a term of several words, single words that may stand for it ("LED matrix" → "matrix").
    A word counts if it has at least 4 letters, is not a general word, is not itself the English
    term of another row, and is not the last word of another term: "pump" is the last word of
    "circulation pump", "dosing pump", … and so says nothing about which pump is meant."""
    terms = {e for _, es in rows for e in es}
    singles = {e.lower() for e in terms if not re.search(r"[\s-]", e)}
    heads = {}
    for e in terms:
        words = re.split(r"[\s-]+", e.lower())
        if len(words) > 1:
            heads[words[-1]] = heads.get(words[-1], 0) + 1
    forms = {}
    for e in terms:
        words = re.split(r"[\s-]+", e)
        if len(words) > 1:
            forms[e] = [w for w in words if len(w) >= 4 and w.lower() not in STOP
                        and w.lower() not in singles and heads.get(w.lower(), 0) < 2]
    return forms


# Words that start like a glossary term but are a different word, e.g. "Raster"
# (perfboard grid) is not a form of "Raste" (detent of the encoder).
OTHER_WORDS = {"Raste": ("raster",), "Stufe": ("stufenlos",)}


def de_pattern(term):
    t = re.escape(term).replace(r"\ ", r"\s+")
    start = "" if term.startswith("-") else f"(?<![{W}])"
    other = "".join(f"(?!{re.escape(o[len(term):])})" for o in OTHER_WORDS.get(term, ()))
    return re.compile(start + t + other + f"[{W}]*", re.I)


def en_pattern(term):
    t = re.escape(term).replace(r"\ ", r"[\s-]+").replace(r"\-", r"[\s-]")
    start = "" if term.startswith("-") else f"(?<![{W}])"
    return re.compile(start + t, re.I)


def strip(text):
    text = CODE.sub(" ", text)
    text = LINK.sub("] ", text)
    return re.sub(r"„[^“]*“", " ", text)


def check(de_text, en_text, terms):
    hints = []
    de, en = de_text.split("\n"), en_text.split("\n")
    fm = frontmatter_range(de)
    start = fm[1] + 1 if fm else 0
    forms = short_forms(terms)
    pats = sorted(((d, de_pattern(d), [en_pattern(f) for e in es for f in [e] + forms.get(e, [])], es)
                   for d, es in terms), key=lambda x: -len(x[0]))
    for i in range(start, min(len(de), len(en))):
        a, b = strip(de[i]), strip(en[i])
        if a == b:
            continue
        taken = []
        for d, pd, pes, es in pats:
            hit = None
            for m in pd.finditer(a):
                if any(s < m.end() and m.start() < e for s, e in taken):
                    continue
                taken.append((m.start(), m.end()))
                hit = hit or m.group(0)
            if hit and not any(p.search(b) for p in pes):
                hints.append(f"{i + 1}: “{hit}” ({d}) → expected “{' / '.join(es)}”\n"
                             f"      EN: {en[i][:160]}")
    return hints


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", default="origin/main")
    ap.add_argument("--forms", action="store_true", help="only print the accepted short forms")
    ap.add_argument("files", nargs="*")
    args = ap.parse_args()
    terms = load_glossary(read(GLOSSARY))
    if args.forms:
        for e, f in sorted(short_forms(terms).items()):
            print(f"{e}: {', '.join(f) or '(full term only)'}")
        return
    if not args.files:
        die("no files given")
    if not terms:
        die(f"no terms found in {GLOSSARY}")
    code = 0
    for new, old in parse_file_args(args.files):
        de = git_show(args.base, old)
        if de is None:
            die(f"{old} does not exist at {args.base}")
        code |= report(check(de, read(new), terms), f"check_glossary {new} ({len(terms)} terms)")
    sys.exit(code)


if __name__ == "__main__":
    main()
