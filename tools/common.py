"""Shared helpers for the check scripts in tools/ (see tools/README.md)."""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def git_show(ref, path):
    """Text of `path` at git ref `ref`, or None if it does not exist there."""
    r = subprocess.run(["git", "-C", ROOT, "show", f"{ref}:{path}"], capture_output=True)
    if r.returncode != 0:
        return None
    return r.stdout.decode("utf-8")


def read(path):
    with open(os.path.join(ROOT, path), encoding="utf-8") as f:
        return f.read()


def rel(path):
    """Path relative to the repository root, with forward slashes."""
    return os.path.relpath(os.path.abspath(path), ROOT).replace(os.sep, "/")


def parse_file_args(args):
    """FILE or FILE=OLDPATH (OLDPATH = name of the file at the base ref, if renamed)."""
    out = []
    for a in args:
        new, _, old = a.partition("=")
        new = rel(new)
        out.append((new, rel(old) if old else new))
    return out


def md_files(include_archive=False):
    for dp, dn, fn in os.walk(ROOT):
        dn[:] = [d for d in dn if d != ".git" and (include_archive or rel(os.path.join(dp, d)) != "archive")]
        for f in fn:
            if f.endswith(".md"):
                yield rel(os.path.join(dp, f))


# --- structure of a Markdown line -----------------------------------------

def table_cells(line):
    """Number of cells in a table row, ignoring | inside `code`."""
    s = re.sub(r"`[^`]*`", "", line.strip())
    s = s.replace(r"\|", "")
    return s.strip("|").count("|") + 1


def line_kind(line, in_fence):
    s = line.rstrip("\n")
    if s.lstrip().startswith("```"):
        return "fence"
    if in_fence:
        return "code"
    if not s.strip():
        return "blank"
    m = re.match(r"(#{1,6})\s", s)
    if m:
        return f"heading{len(m.group(1))}"
    if s.lstrip().startswith("|"):
        if re.fullmatch(r"\s*\|[\s:|-]+\|\s*", s):
            return f"table-sep/{table_cells(s)}"
        return f"table/{table_cells(s)}"
    m = re.match(r"(\s*)([-*+]|\d+\.)\s", s)
    if m:
        marker = "num" if m.group(2)[0].isdigit() else "bullet"
        box = " [ ]" if re.match(r"\s*[-*+]\s\[[ x]\]", s) else ""
        return f"list/{len(m.group(1))}/{marker}{box}"
    if s.startswith(">"):
        return "quote"
    return "text"


def frontmatter_range(lines):
    """(start, end) line indexes of the frontmatter including the --- lines, or None."""
    if lines and lines[0].strip() == "---":
        for i in range(1, len(lines)):
            if lines[i].strip() == "---":
                return 0, i
    return None


# --- what must survive a translation ---------------------------------------

LINK = re.compile(r"\]\(([^)\s]+)(?:\s+\"[^\"]*\")?\)")
CODE = re.compile(r"`[^`]*`")
DATE = re.compile(r"(?<![\d.])(\d{1,2})\.(\d{1,2})\.(\d{4})(?!\d)")
ISO = re.compile(r"(?<!\d)(\d{4})-(\d{2})-(\d{2})(?!\d)")


def numbers(text, lang):
    """Sorted list of the numbers in a line, normalized (3,3 and 3.3 → 3.3, 1.000 and 1,000 → 1000).
    Dates (DD.MM.YYYY and YYYY-MM-DD) become d/m/y."""
    out = []
    text = CODE.sub(" ", LINK.sub(" ", text))
    for rx in (DATE,):
        for m in rx.finditer(text):
            out.append(f"date:{int(m.group(1))}/{int(m.group(2))}/{m.group(3)}")
        text = rx.sub(" ", text)
    for m in ISO.finditer(text):
        out.append(f"date:{int(m.group(3))}/{int(m.group(2))}/{m.group(1)}")
    text = ISO.sub(" ", text)
    if lang == "de":
        thousands, dec = ".", ","
    else:
        thousands, dec = ",", "."
    pat = re.compile(
        r"\d{1,3}(?:" + re.escape(thousands) + r"\d{3})+(?![\d" + re.escape(dec) + r"])"
        r"|\d+" + re.escape(dec) + r"\d+"
        r"|\d+[.,]\d+"
        r"|\d+")
    for m in pat.finditer(text):
        t = m.group(0)
        if re.fullmatch(r"\d{1,3}(?:" + re.escape(thousands) + r"\d{3})+", t):
            t = t.replace(thousands, "")
        elif dec in t and re.fullmatch(r"\d+" + re.escape(dec) + r"\d+", t):
            t = t.replace(dec, ".")
        out.append(t)
    return sorted(out)


def identifiers(text):
    """Designators and other words that mix letters and digits: R12, GPIO15, E125, 74HCT245."""
    text = CODE.sub(" ", LINK.sub(" ", text))
    atoms = re.findall(r"[A-Za-z0-9_]+", text)
    return sorted(a for a in atoms if re.search(r"\d", a) and re.search(r"[A-Za-z]", a))


def code_spans(text):
    return sorted(CODE.findall(text))


def link_targets(text):
    """(paths, fragments) of the relative and absolute link targets."""
    t = CODE.sub(" ", text)
    paths, frags = [], []
    for u in LINK.findall(t):
        p, _, f = u.partition("#")
        paths.append(p)
        frags.append(f)
    return sorted(paths), sorted(frags)


def report(findings, title):
    """Print findings, return exit code."""
    if findings:
        print(f"{title}: {len(findings)} finding(s)")
        for f in findings:
            print("  " + f)
        return 1
    print(f"{title}: OK")
    return 0


def die(msg):
    print(msg, file=sys.stderr)
    sys.exit(2)
