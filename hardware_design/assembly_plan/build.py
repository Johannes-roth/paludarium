#!/usr/bin/env python3
"""Generates the assembly plan from the connection table.

Reads:
  hardware_design/connection_table.md        connections, parts, pinouts (the only source)
  project/project_plan.md                    names of the hardware priorities
  hardware_design/assembly_plan/layout.json  display only (position, look)

Writes:
  hardware_design/assembly_plan/connections.json    machine-readable netlist
  hardware_design/assembly_plan/assembly_plan.html  interactive plan (one file, works offline)

Run from the root of the repository:  python3 hardware_design/assembly_plan/build.py
With --check the script exits with error code 1 if there are warnings.
"""
import json
import time
import re
import sys
from datetime import date
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import route  # noqa: E402

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
TABLE = ROOT / "hardware_design" / "connection_table.md"
PLAN = ROOT / "project" / "project_plan.md"
LAYOUT = HERE / "layout.json"
TEMPLATE = HERE / "template.html"
OUT_JSON = HERE / "connections.json"
OUT_HTML = HERE / "assembly_plan.html"

# Designators that appear as a part of their own in the plan (modules, ICs, switches, connectors)
PART_REF = re.compile(r"\b(U|Q|M|K|F|X|LS|JP)([1-9]\d*)\b")
# All designators (also resistors, capacitors, diodes)
ANY_REF = re.compile(r"\b(R|C|D|U|Q|M|K|F|X|LS|JP|W)([1-9]\d*)\b")
RANGE = re.compile(r"\b([A-Z]{1,2})(\d+)\s*–\s*(?:\1)?(\d+)\b")


def cells(line):
    pieces = line.strip().strip("|").split("|")
    return [p.strip() for p in pieces]


def expand_ranges(text):
    """'F2–F6' -> 'F2, F3, F4, F5, F6' (en dash only, so that 'J1-3' stays as it is)."""
    def rep(m):
        p, a, b = m.group(1), int(m.group(2)), int(m.group(3))
        if b <= a or b - a > 30 or p not in ("R", "C", "D", "F", "Q", "U", "M", "X"):
            return m.group(0)
        return ", ".join(f"{p}{i}" for i in range(a, b + 1))
    return RANGE.sub(rep, text)


def split_refs(text):
    text = expand_ranges(text)
    return [k.strip() for k in re.split(r",\s*", text) if re.fullmatch(r"[A-Z]{1,2}\d+", k.strip())]


def parse_prio(text):
    """Smallest number, otherwise Option/Spare."""
    nums = [int(n) for n in re.findall(r"\b([1-6])\b", text)]
    if nums:
        return str(min(nums))
    if "Option" in text:
        return "Option"
    if "Spare" in text:
        return "Spare"
    return ""


def prio_per_ref(refs, text):
    """'R38, R39, R55, R56' with prio '2, 3, 6, 6': each designator gets its own value.
    If the counts do not match, the smallest number applies to all (parse_prio)."""
    vals = [v.strip() for v in text.split(",")]
    if len(refs) > 1 and len(vals) == len(refs) and all(parse_prio(v) for v in vals):
        return {r: parse_prio(v) for r, v in zip(refs, vals)}
    return {r: parse_prio(text) for r in refs}


# From this current on, a connection runs as wire, not over a copper trace of a perfboard or a
# board connector (E86, E229). The plan shows the target state, not the breadboard of the tests.
WIRE_A = 3.0
CURRENT = re.compile(r"(\d+(?:\.\d+)?)\s?(mA|A)\b")


def max_current(text):
    """Highest current in a text in amperes ('up to 1.8 A (peak 2.5 A)' -> 2.5), otherwise None."""
    vals = [float(n) / (1000 if u == "mA" else 1) for n, u in CURRENT.findall(text)]
    return max(vals) if vals else None


def parse_table_md(md):
    """Returns all tables with section, heading and rows."""
    tables = []
    section = None  # (letter, name)
    sub = None
    lines = md.splitlines()
    i = 0
    while i < len(lines):
        ln = lines[i]
        m = re.match(r"^## ([A-G]) · (.+)$", ln)
        if m:
            section, sub = (m.group(1), m.group(2).strip()), None
        elif ln.startswith("## "):
            section, sub = (None, ln[3:].strip()), None
        elif ln.startswith("### "):
            sub = ln[4:].strip()
        elif ln.startswith("**") and ":**" in ln:
            sub = ln[2:ln.index(":**")].strip()
        if ln.startswith("|") and i + 1 < len(lines) and re.match(r"^\|[-|\s]+\|$", lines[i + 1].strip()):
            header = cells(ln)
            rows = []
            j = i + 2
            while j < len(lines) and lines[j].startswith("|"):
                rows.append(cells(lines[j]))
                j += 1
            tables.append({"section": section, "sub": sub, "header": header, "rows": rows})
            i = j
            continue
        i += 1
    return tables


def snap(v):
    return int(round(v / route.G) * route.G)


def place(parts, layout, neighbors, warnings, extra=None):
    """Places zones and parts with fixed distances (issue #274): every board has the same margin
    “pad” inside, the parts of a board sit in a grid with equal gaps, the boards keep “zone_gap”
    between each other. The boards are arranged in bands from top to bottom like in the enclosure,
    the walls of the enclosure frame them, outside are the devices, each next to what it hangs on.
    extra: more gap on a board, so that its small parts fit into their lines (issue #282).
    Returns zones, enclosure and canvas."""
    extra = extra or {}
    sp = layout["spacing"]
    pad, gap, zg, title = sp["pad"], sp["gap"], sp["zone_gap"], sp["title"]
    box = {pid: route.part_box(n) for pid, n in parts.items()}
    bw = lambda pid: box[pid][2] - box[pid][0]
    bh = lambda pid: box[pid][3] - box[pid][1]
    ch = lambda c, g: sum(bh(q) for q in c) + g * max(len(c) - 1, 0)   # height of a cell with parts on top of each other

    grids, natural = {}, {}
    for z, rows in layout["zones"].items():
        for pid in (q for r in rows for c in r for q in (c if isinstance(c, list) else [c]) if q):
            if pid not in parts:
                warnings.append(f"Zone {z} in the layout names {pid}, which is no part of the plan")
        rows = [[[q for q in (c if isinstance(c, list) else [c]) if q in parts] for c in r] for r in rows]
        gz = gap + extra.get(z, 0)
        cw = lambda c: max((bw(q) for q in c), default=0)
        ncols = max(len(r) for r in rows)
        colw = [max((cw(r[j]) for r in rows if j < len(r)), default=0) for j in range(ncols)]
        rowh = [max((ch(c, gz) for c in r), default=0) for r in rows]
        grids[z] = (rows, colw, rowh, gz)
        natural[z] = (sum(colw) + gz * (ncols - 1) + 2 * pad + gz - gap, sum(rowh) + gz * (len(rows) - 1) + pad + title + gz - gap)

    # bands from top to bottom, an item is a board or a stack of boards on top of each other
    zones = {}
    y = 0
    band_items = []
    for band in layout["arrangement"]:
        items = [it if isinstance(it, list) else [it] for it in band]
        sizes = [(max(natural[z][0] for z in it), sum(natural[z][1] for z in it) + zg * (len(it) - 1)) for it in items]
        band_h = max(h for _, h in sizes)
        x = 0
        for it, (w, h) in zip(items, sizes):
            yy = y
            for i, z in enumerate(it):
                zh = natural[z][1] + (band_h - h if i == len(it) - 1 else 0)   # the last one fills the band
                zones[z] = {"x": x, "y": yy, "w": w, "h": zh}
                yy += zh + zg
            x += w + zg
        band_items.append((items, x - zg))
        y += band_h + zg
    width = max(w for _, w in band_items)
    for items, w in band_items:   # every band as wide as the widest: its boards share the rest equally
        extra, shift = (width - w) / len(items), 0
        for it in items:
            for z in it:
                zones[z]["x"] += shift
                zones[z]["w"] += extra
            shift += extra
    for z in layout["zones"]:
        if z not in zones:
            warnings.append(f"Zone {z} is missing from “arrangement” in the layout")

    # parts in their grid: margin “pad” to the frame, equal gaps in between
    for z, (rows, colw, rowh, gz) in grids.items():
        if z not in zones:
            continue
        zz = zones[z]
        # a board with more gap also keeps more margin to its frame, so that lines leave its parts with room
        inner_w, inner_h = zz["w"] - 2 * pad - (gz - gap), zz["h"] - pad - title - (gz - gap)
        gx = (inner_w - sum(colw)) / (len(colw) - 1) if len(colw) > 1 else 0
        gy = (inner_h - sum(rowh)) / (len(rowh) - 1) if len(rowh) > 1 else 0
        x0 = zz["x"] + pad + (gz - gap) / 2 + (0 if len(colw) > 1 else (inner_w - colw[0]) / 2)
        y0 = zz["y"] + title + (gz - gap) / 2 + (0 if len(rowh) > 1 else (inner_h - rowh[0]) / 2)
        cy = y0
        for r, h in zip(rows, rowh):
            cx = x0
            for j, w in enumerate(colw):
                cell = r[j] if j < len(r) else []
                qy = cy + (h - ch(cell, gz)) / 2
                for pid in cell:
                    n = parts[pid]
                    n["x"] = snap(cx + (w - bw(pid)) / 2 - box[pid][0])
                    n["y"] = snap(qy - box[pid][1])
                    qy += bh(pid) + gz
                cx += w + gx
            cy += h + gy

    # enclosure: its walls run at “zone_gap” around the boards
    enc = {"x": -zg, "y": -zg, "w": width + 2 * zg, "h": y - zg + 2 * zg}
    center = lambda q: (parts[q]["x"] + parts[q]["w"] / 2, parts[q]["y"] + parts[q]["h"] / 2)

    def along(ids, side, line, outward):
        """Parts on one side in a row, each as close as possible to what it hangs on, in that order."""
        horizontal = side in ("top", "bottom")
        want = []
        for pid in ids:
            if pid not in parts:
                warnings.append(f"“{side}” in the layout names {pid}, which is no part of the plan")
                continue
            ns = [q for q in neighbors.get(pid, ()) if q in parts and "x" in parts[q]]
            c = [center(q)[0 if horizontal else 1] for q in ns]
            want.append((sum(c) / len(c) if c else 0, pid))
        want.sort()
        pos = None
        for c, pid in want:
            n, b = parts[pid], box[pid]
            size = (b[2] - b[0]) if horizontal else (b[3] - b[1])
            start = c - size / 2
            if pos is not None:
                start = max(start, pos)
            pos = start + size + gap
            depth0, depth1 = (b[1], b[3]) if horizontal else (b[0], b[2])
            # across the side: centered on the wall (outward None) or beyond it
            if outward is None:
                across = line - (n["h"] if horizontal else n["w"]) / 2
            elif outward > 0:
                across = line - depth0
            else:
                across = line - depth1
            if horizontal:
                n["x"], n["y"] = snap(start - b[0]), snap(across)
            else:
                n["x"], n["y"] = snap(across), snap(start - b[1])

    lines = {"top": enc["y"], "bottom": enc["y"] + enc["h"], "left": enc["x"], "right": enc["x"] + enc["w"]}
    sign = {"top": -1, "bottom": 1, "left": -1, "right": 1}
    reach = {}
    for side, ids in layout["wall"].items():
        along(ids, side, lines[side], None)
        ok = [q for q in ids if q in parts]
        if ok:   # how far the wall parts with their labels reach outward
            horizontal = side in ("top", "bottom")
            reach[side] = max(abs((parts[q]["y"] + (box[q][3] if sign[side] > 0 else box[q][1])) - lines[side]) if horizontal else
                              abs((parts[q]["x"] + (box[q][2] if sign[side] > 0 else box[q][0])) - lines[side]) for q in ok)
    for side, ids in layout["outside"].items():
        along(ids, side, lines[side] + sign[side] * (reach.get(side, 0) + zg), sign[side])
    for pid, n in parts.items():
        if "x" not in n:
            warnings.append(f"{pid} ({n.get('label', pid)}) has no place in the layout (zones, “wall” or “outside”)")
            n["x"], n["y"] = 0, 0

    # canvas: everything shifted so that it starts at the margin
    margin = 2 * zg
    x0 = min(min(n["x"] + box[p_][0] for p_, n in parts.items()), enc["x"]) - margin
    y0 = min(min(n["y"] + box[p_][1] for p_, n in parts.items()), enc["y"]) - margin
    x1 = max(max(n["x"] + box[p_][2] for p_, n in parts.items()), enc["x"] + enc["w"]) + margin
    y1 = max(max(n["y"] + box[p_][3] for p_, n in parts.items()), enc["y"] + enc["h"]) + margin
    dx, dy = -snap(x0 - route.G / 2), -snap(y0 - route.G / 2)
    for n in parts.values():
        n["x"] += dx
        n["y"] += dy
    for zz in list(zones.values()) + [enc]:
        zz["x"] = snap(zz["x"] + dx)
        zz["y"] = snap(zz["y"] + dy)
        zz["w"], zz["h"] = snap(zz["w"]), snap(zz["h"])
    return zones, enc, {"w": snap(x1 + dx + route.G), "h": snap(y1 + dy + route.G)}


# ---- Room for the small parts on their lines (issue #282) ----
ROUNDS = 5          # at most this many rounds of placing and routing
SMALL_SLACK = 8     # px of room beyond what the labels need, for the rounded bends in the picture


def small_fit(small_items, links, routes):
    """Which boards have a line too short for the labels of its small parts, with the missing length.

    The same walk as renderSmall() in template.html: from each end F px in, then per item the width of its
    label on a horizontal stretch or 28 px on a vertical one, never within 13 px of a bend. Returns {board: px}."""
    F, STEP_V, BEND = 24, 28, 13
    label_w = lambda it: (len(it["ref"]) + 1 + len(it["value"])) * 4.9 + 14
    by_link = {}
    for it in small_items.values():
        if it.get("link") and not it.get("emitter_of"):
            by_link.setdefault(it["link"], []).append(it)
    short = {}
    for e in links:
        its, pts = by_link.get(e["id"]), routes.get(e["id"])
        if not its or not pts or e["kind"] == "gnd":
            continue
        segs, acc = [], 0.0
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            n = abs(x1 - x0) + abs(y1 - y0)
            segs.append((acc, acc + n, abs(x1 - x0) >= abs(y1 - y0)))
            acc += n
        bends = [b for _, b, _ in segs[:-1]]
        L = acc - 2.5 * len(bends)
        horizontal = lambda s: next((h for a, b, h in segs if a <= s <= b), segs[-1][2])
        near_bend = lambda s: any(abs(b - s) < BEND for b in bends)

        def walk(lst, sign):
            s, last = F, None
            for it in lst:
                for _ in range(8):
                    if not near_bend(s if sign > 0 else L - s):
                        break
                    s += 4
                last = s if sign > 0 else L - s
                s += label_w(it) if horizontal(last) else STEP_V
            return last

        from_its = sorted([it for it in its if it["end"] == e["from"]], key=lambda it: it["dist"])
        to_its = sorted([it for it in its if it["end"] != e["from"]], key=lambda it: it["dist"])
        last1, last2 = walk(from_its, 1), walk(to_its, -1)
        last1 = 0 if last1 is None else last1
        last2 = L if last2 is None else last2
        missing = max(last1 + 20 + SMALL_SLACK - last2, last1 - (L - 12) + SMALL_SLACK, 12 + SMALL_SLACK - last2)
        if missing > 0:
            b = its[0].get("board") or "?"
            short[b] = max(short.get(b, 0), missing)
    return short


# ---- Small parts in their lines (issue #271) ----
SMALL = re.compile(r"[RCD][1-9]\d*")
TARGET = r"(?:GND|[Pp]ower ground|[Ss]ignal ground|`[^`]+`)"
STOP = {"at", "the", "directly", "on", "board", "from", "to", "in", "stage", "pin", "each", "both", "of", "later"}


def strip_parens(s):
    """Text in parentheses replaced by spaces, so that positions stay the same."""
    out, depth = [], 0
    for ch in s:
        if ch == "(":
            depth += 1
            out.append(" ")
        elif ch == ")" and depth:
            depth -= 1
            out.append(" ")
        else:
            out.append(" " if depth else ch)
    return "".join(out)


def short_value(v):
    """'100 nF / 50 V, ceramic' -> '100 nF', 'BC547 (B or C)' -> 'BC547'."""
    return re.split(r"\s*[/,(]", v or "")[0].strip()


def place_small_parts(connections, links, parts, parts_list, part_board, board_connectors, owners, find_parts, warnings):
    """Where every resistor, capacitor, diode and small transistor sits in its line (view “Small parts”).

    How the table says it (README, “How the script reads the table”):
    - in series: in the line of “From” → “To” (`X29 → R47 (1 kΩ) → X18 Pin D`, `Q2 base via R3`), or
      “via R72” in the remarks,
    - as a branch: `R4 (100 kΩ) base → GND`, `R43 (10 kΩ) Q9 gate–source` in the remarks; a part at the
      end of the line (`X2 plus → C1 plus`) goes to the reference of the row (column “Relative to”),
    - a small transistor (`owners` in the layout) sits in the line to the part it switches.
    Returns {ref: item}. An item lies on a link (link, end, dist: its order counted from that end) or,
    where no link of its board is drawn, next to a part (at)."""
    carried = {k for n in parts.values() for k in n.get("on_breakout", [])}

    def is_small(k):
        # a small part that a breakout carries (“on_breakout” in the layout, E273) is drawn on its part, not in a line
        if k in parts or k in board_connectors or k not in parts_list or k in carried:
            return False
        return SMALL.fullmatch(k) is not None or (k.startswith("Q") and k in owners)

    board = lambda k: part_board.get(k) or (parts[owners[k]]["board"] if owners.get(k) in parts else None)
    owned_q = lambda tok: any(t in owners and t.startswith("Q") for t in tok.split())
    link_by_id = {e["id"]: e for e in links}

    def chain_of(conn):
        """The line of a connection in order: [(kind, id, segment, position)], kind 'part' (part of the plan or
        board connector), 'small' (R, C, D) or 'q' (small transistor). 'Q2 base via R3' puts R3 before Q2."""
        text = expand_ranges(conn["from"]) + " → " + expand_ranges(conn["to"])
        out = []
        for seg in text.split("→"):
            bare = strip_parens(seg)
            toks = []
            for m in ANY_REF.finditer(bare):
                k = m.group(0)
                if is_small(k):
                    via = re.search(r"\bvia\s*$", bare[:m.start()], re.I) is not None
                    toks.append((-1 if via else m.start(), m.start(), "q" if k[0] == "Q" else "small", k))
                elif k in board_connectors:
                    toks.append((m.start(), m.start(), "part", k))
            for s, _, pid, tok in find_parts(bare):
                if not owned_q(tok):
                    toks.append((s, s, "part", pid))
            toks.sort(key=lambda t: t[0])
            for _, pos, kind, k in toks:
                if not (out and out[-1][1] == k):
                    out.append((kind, k, seg, pos))
        return out

    def label(tok):
        """'X18 Pin D', '`+12V_F1`', 'Q2' for a token of a line."""
        kind, k, seg, _ = tok
        if kind != "part" or k in board_connectors:
            return k
        return re.sub(r"\s+", " ", strip_parens(seg).split(" via ")[0]).strip(" ,;")

    def matches(pid, tok):
        """Does the end pid of a link stand for the token tok (the part, its board connector, its transistors)?"""
        n = parts[pid]
        if n.get("type") == "bconn":
            return n["ref"] == tok
        return pid == tok or owners.get(tok) == pid

    def nearest(ch, i, pid):
        """Index of the token of the line nearest to i that the link end pid stands for."""
        js = [j for j, t in enumerate(ch) if t[0] != "small" and matches(pid, t[1])]
        return min(js, key=lambda j: (abs(j - i), j < i)) if js else None

    ends_on = lambda e, b: [x for x in (e["from"], e["to"]) if parts[x]["board"] == b]
    pieces = {c["no"]: [e for e in links if c["no"] in e["connections"] and e["kind"] != "gnd"] for c in connections}
    chains = {c["no"]: chain_of(c) for c in connections}
    items = {}

    def dist_of(ch, e, end, j_end, i):
        """Order of token i on link e counted from its end: behind a transistor drawn there (B07: R3 behind Q2)."""
        t = ch[j_end]
        p = items.get(t[1]) if t[0] == "q" else None
        if p and p.get("link") == e["id"] and p.get("end") == end:
            return p["dist"] + abs(i - j_end)
        return abs(i - j_end)

    # 1. small transistors: in the line to the part they switch, from the row that drives their base
    small_q = sorted((k for k in parts_list if is_small(k) and k.startswith("Q")), key=lambda k: int(k[1:]))
    for q in small_q:
        o, b, best = owners[q], board(q), None
        for conn in connections:
            ch = chains[conn["no"]]
            jq = next((j for j, t in enumerate(ch) if t[1] == q), None)
            if jq is None:
                continue
            base = re.match(r"\s*base\b", ch[jq][2][ch[jq][3] + len(q):]) is not None
            for e in pieces[conn["no"]]:
                if o not in (e["from"], e["to"]):
                    continue
                other = e["to"] if e["from"] == o else e["from"]
                if parts[o]["board"] == b:
                    # parts between the switched part and the transistor come first (G22: Q10 → R44 → Q9 gate)
                    m = 0
                    for c in chains.values():
                        jo = [j for j, t in enumerate(c) if t[1] == o]
                        jj = [j for j, t in enumerate(c) if t[1] == q]
                        if jo and jj:
                            lo, hi = sorted((jo[0], jj[0]))
                            m = max(m, sum(1 for t in c[lo + 1:hi] if t[0] == "small"))
                    cand = (not base, conn["no"], e["id"], o, m + 1)
                elif parts[other]["board"] == b and nearest(ch, jq, other) is not None:
                    cand = (not base, conn["no"], e["id"], other, abs(jq - nearest(ch, jq, other)))
                else:
                    continue
                if best is None or cand < best:
                    best = cand
        if best:
            _, no, lid, end, dist = best
            items[q] = {"link": lid, "end": end, "dist": dist, "row": no, "role": "q"}
    for q in small_q:   # behind another transistor (a transistor that drives another one through a resistor)
        for conn in connections:
            ch = chains[conn["no"]]
            jq = next((j for j, t in enumerate(ch) if t[1] == q), None)
            if q in items or jq is None:
                continue
            for j, t in enumerate(ch):
                p = items.get(t[1])
                if t[0] == "q" and p and "link" in p:
                    items[q] = dict(p, dist=p["dist"] + abs(jq - j), row=conn["no"])
                    break
        if q not in items and owners[q] in parts:
            items[q] = {"at": owners[q], "row": "", "role": "q"}

    def pin_after(tok):
        """Pin word right after a small transistor in its line: 'base', 'emitter', 'collector' or ''."""
        m = re.match(r"\s*(base|emitter|collector)\b", tok[2][tok[3] + len(tok[1]):])
        return m.group(1) if m else ""

    # On which side of a small transistor its base lies: base_end, if toward the end of its link (B12: Q4 base via
    # R9 from the ATtiny, the link ends at U2). Read from the row that drives the base: the part before the base.
    for q in small_q:
        p = items.get(q)
        if not p or "link" not in p:
            continue
        p["base_end"] = False
        for conn in connections:
            ch = chains[conn["no"]]
            jq = next((j for j, t in enumerate(ch) if t[1] == q and pin_after(t) == "base"), None)
            nb = next((t for t in ch[:jq][::-1] if t[0] != "small"), None) if jq is not None else None
            if nb is None:
                continue
            o = items.get(nb[1])
            if nb[0] == "q" and o and o.get("link") == p["link"] and o.get("end") == p["end"]:
                p["base_end"] = o["dist"] < p["dist"]   # the driving transistor sits nearer to its source
            else:
                p["base_end"] = matches(p["end"], nb[1])
            break

    # 2. resistors, capacitors, diodes
    def side_of(p, at_base):
        """Half a step from a small transistor p: toward its base, or toward collector and emitter."""
        toward_end = p.get("base_end", False) == at_base
        return -0.5 if toward_end else 0.5

    def near_q(conn, i):
        """In the line of a small transistor drawn nearby (rows without a link of their own: G22, B12)."""
        ch = chains[conn["no"]]
        qs = [(abs(i - j), j) for j, t in enumerate(ch) if t[0] == "q" and "link" in items.get(t[1], {})]
        if not qs:
            return None
        jq = min(qs)[1]
        q = ch[jq][1]
        p = items[q]
        if pieces[conn["no"]] and p["link"] not in {e["id"] for e in pieces[conn["no"]]}:
            # a part of another line at the transistor (e.g. a resistor from the emitter to a supply): branch there,
            # on the side of the base or of collector and emitter, as the pin in the line says
            step = 1 if i > jq else -1
            far = next((ch[j] for j in range(i + step, len(ch) if step > 0 else -1, step) if ch[j][0] == "part"), None)
            target = label(far) if far else ""
            pin = pin_after(ch[jq])
            item = {"link": p["link"], "end": p["end"], "dist": p["dist"] + side_of(p, pin == "base"),
                    "role": "branch", "target": target, "desc": f"from {q} {pin} to {target}".replace("  ", " ")}
            if pin == "emitter":
                item["emitter_of"] = q   # on a stub of its own from the emitter, not on the line
            return item
        jo = [j for j, t in enumerate(ch) if t[1] == p["end"]]
        if jo and p["end"] == owners[q]:   # between the switched part and the transistor
            return {"link": p["link"], "end": p["end"], "dist": abs(i - min(jo, key=lambda j: abs(j - i)))}
        return {"link": p["link"], "end": p["end"], "dist": p["dist"] + abs(i - jq)}

    def series(ref, conn, i):
        ch, b, best = chains[conn["no"]], board(ref), None
        for e in pieces[conn["no"]]:
            for x in ends_on(e, b):
                j = nearest(ch, i, x)
                if j is not None:
                    cand = (abs(i - j), j < i, e["id"], x, j)
                    if best is None or cand < best:
                        best = cand
        if best:
            _, _, lid, x, j = best
            return {"link": lid, "end": x, "dist": dist_of(ch, link_by_id[lid], x, j, i)}
        return near_q(conn, i)

    def anchor_of(where, ch):
        """Part or small transistor at which a branch sits: named in the text, or by a pin word of the line."""
        bare = strip_parens(where)
        for m in ANY_REF.finditer(bare):
            k = m.group(0)
            if (is_small(k) and k[0] == "Q") or k in board_connectors:
                return k
        hits = [h for h in find_parts(bare) if not owned_q(h[3])]
        if hits:
            return hits[0][2]
        for w in re.findall(r"[A-Za-z][\w-]*", bare):
            if w.lower() in STOP:
                continue
            for kind, k, seg, pos in ch:
                mw = re.search(rf"\b{re.escape(w)}\b", seg)
                if mw:
                    before = [t for t in ch if t[2] is seg and t[0] != "small" and t[3] <= mw.start()]
                    if before:
                        return before[-1][1]
        return None

    def branch(ref, conn, a, where=""):
        """Item of a branch at a (part, board connector or small transistor)."""
        ch, b = chains[conn["no"]], board(ref)
        p = items.get(a)
        if p and "link" in p:   # at a small transistor: at its base (R4 base → GND), else at collector/emitter
            at_base = re.search(r"\bbase\b", where) is not None or not re.search(r"\b(emitter|collector)\b", where)
            item = {"link": p["link"], "end": p["end"], "dist": p["dist"] + side_of(p, at_base)}
            if re.search(r"\bemitter\b", where) and not at_base:
                item["emitter_of"] = a
            return item
        if a:
            ja = next((j for j, t in enumerate(ch) if t[1] == a), None)
            for e in pieces[conn["no"]]:
                for x in ends_on(e, b):
                    if matches(x, a):
                        j = ja if ja is not None else nearest(ch, 0, x)
                        return {"link": e["id"], "end": x, "dist": (dist_of(ch, e, x, j, j) if j is not None else 0) + 0.5}
            for t in ch:   # the line of a transistor that switches a (G22: R43 at Q9 next to R44, Q10)
                p = items.get(t[1])
                if t[0] == "q" and p and "link" in p and p["end"] == a:
                    return {"link": p["link"], "end": a, "dist": 0.5}
            # a link of another row at a, the one with the voltage of the row first (A08: C2 at the 5 V of U1),
            # or from a to the board of the part (G20: C14 on board G at the other end)
            for e in sorted(links, key=lambda e: e["volts"] != conn["volts"]):
                if e["kind"] == "gnd":
                    continue
                xs = [x for x in ends_on(e, b) if matches(x, a)] or \
                     ([x for x in ends_on(e, b)] if any(matches(x, a) for x in (e["from"], e["to"])) else [])
                if xs:
                    return {"link": e["id"], "end": xs[0], "dist": 0.5}
            at = a if a in parts else owners.get(a)
            if at in parts:
                return {"at": at}
            if a in board_connectors:
                return {"at": f"{a}@{b}"} if f"{a}@{b}" in parts else None
            return None
        cand = [e for e in pieces[conn["no"]] if len(ends_on(e, b)) == 2]
        if len(cand) == 1:
            return {"link": cand[0]["id"], "end": cand[0]["to"], "dist": 0.5}
        return None

    order = lambda k: (k[0], int(k[1:]))
    for conn in connections:
        ch = chains[conn["no"]]
        for ref in conn["small_parts"]:
            if ref in items or not is_small(ref) or ref[0] == "Q":
                continue
            item = None
            i = next((j for j, t in enumerate(ch) if t[1] == ref), None)
            prev = [t for t in ch[:i] if t[0] != "small"] if i is not None else []
            nxt = [t for t in ch[i + 1:] if t[0] != "small"] if i is not None else []
            via = re.search(rf"\bvia {ref}\b", conn["remarks"], re.I)
            frag = None
            for m in re.finditer(rf"\b{ref}\b(?:\s*\([^)]*\))?([^.;:]*)", conn["remarks"]):
                rest = m.group(1).split(",")[0]
                m1 = re.match(rf"(?P<w>.*?)→\s*(?P<t>{TARGET})", rest)
                m2 = re.match(r"(?P<w>.*?)\b(?P<a>\w+)–(?P<b>\w+)\b", rest)
                if m1:
                    frag = (re.sub(r"^at ", "", m1["w"].strip()), m1["t"])
                elif m2:
                    w = m2["w"].strip()
                    if "GND" in (m2["a"], m2["b"]):
                        frag = ((w + " " + (m2["b"] if m2["a"] == "GND" else m2["a"])).strip(), "GND")
                    else:
                        frag = ((w + " " + m2["a"]).strip(), (w + " " + m2["b"]).strip())
                if frag:
                    break
            if i is not None and prev and nxt:
                item = series(ref, conn, i)
                if item and "role" not in item:
                    item.update(role="series", desc=f"in series between {label(prev[-1])} and {label(nxt[0])}")
                    if ref[0] == "D":   # cathode toward N, unless the table says otherwise
                        mc = re.search(rf"\b{ref}\b[^→]*?cathode toward ([\w-]+)", conn["from"] + " → " + conn["to"])
                        jc = i + 1
                        if mc and prev[-1][1] == mc.group(1):
                            jc = i - 1
                        j_end = nearest(ch, i, item["end"])
                        item["cathode"] = "end" if j_end is not None and (jc - i) * (j_end - i) > 0 else "away"
                if item is None:
                    at = next((t[1] for t in prev[::-1] + nxt if t[1] in parts), None)
                    item = {"at": at, "role": "series", "desc": f"in series between {label(prev[-1])} and {label(nxt[0])}"} if at else None
            elif via:
                sent = next(s for s in re.split(r"(?<=\.)\s", conn["remarks"]) if via.group(0) in s)
                bare, pos = strip_parens(sent), sent.index(via.group(0))
                named = [(abs(m.start() - pos), m.group(0)) for m in ANY_REF.finditer(bare) if m.group(0) in board_connectors]
                named += [(abs(s - pos), pid) for s, _, pid, tok in find_parts(bare) if not owned_q(tok)]
                for _, a in sorted(named):
                    hit = [(e, x) for e in pieces[conn["no"]] for x in ends_on(e, board(ref)) if matches(x, a)]
                    if hit:
                        item = {"link": hit[0][0]["id"], "end": hit[0][1], "dist": 1}
                        break
                if item is None:
                    cand = [e for e in pieces[conn["no"]] if len(ends_on(e, board(ref))) == 2]
                    if cand:
                        e = cand[0]
                        end = e["from"] if parts[e["to"]].get("type") == "bconn" else e["to"]
                        item = {"link": e["id"], "end": end, "dist": 1}
                if item:
                    item.update(role="series", desc=f"in series in the line to {item['end'].split('@')[0]}")
            elif frag:
                where, target = frag
                a = anchor_of(where, ch)
                line = strip_parens(conn["from"] + " → " + conn["to"])
                if a in parts and where and target in line and where not in line:
                    where, target = target, where   # the line of the row is the other pin (E07: R30 at LS1 minus to LS1 plus)
                item = branch(ref, conn, a, where)
                if item:
                    item.update(role="branch", target=target, desc=f"from {where or 'the line'} to {target}")
                    if ref[0] == "D":   # cathode toward the stub end or toward the line (G06: D4 cathode to X15 center)
                        mc = re.search(rf"\b{ref}\b[^.;]*?cathode to ([^,.;]+)", conn["from"] + ". " + conn["to"] + ". " + conn["remarks"])
                        if mc:
                            item["cathode"] = "end" if strip_parens(mc.group(1)).strip() == target else "away"
                        else:
                            warnings.append(f"{ref} ({conn['no']}): the row does not say where its cathode goes (“{ref} cathode to …”)")
            elif i is not None and (prev or nxt):
                a = (prev or nxt)[-1 if prev else 0]
                item = branch(ref, conn, a[1])
                rel = conn["relative_to"] if conn["relative_to"] not in ("", "–") else "GND"
                if item:
                    item.update(role="branch", target=rel, desc=f"from {label(a)} to {rel}")
            if item:
                item["row"] = conn["no"]
                items[ref] = item

    # 3. the item as the plan needs it
    out = {}
    for ref in sorted(k for k in parts_list if is_small(k)):
        p, item = parts_list[ref], items.get(ref)
        if not item or not (item.get("link") or item.get("at")):
            warnings.append(f"{ref} ({p['part']}): the table does not say where it sits in its line (in series: "
                            f"“→ {ref} (value) →” or “via {ref}”, as a branch: “{ref} (value) pin → GND”)")
            continue
        rows = [c["no"] for c in connections if ref in c["small_parts"]]
        e = {"ref": ref, "kind": ref[0], "value": short_value(p["value"]), "part": p["part"], "board": board(ref),
             "prio": p["prio"], "rows": rows, "row": item.get("row", ""), "role": item.get("role", "series"),
             "desc": item.get("desc", ""), "target": item.get("target", "")}
        for k in ("link", "end", "dist", "at", "cathode", "base_end", "emitter_of"):
            if k in item:
                e[k] = item[k]
        if ref[0] == "C" and "µF" in p["value"] and not re.search(r"ceramic|film", p["value"], re.I):
            e["polar"] = True   # electrolytic (C1, C2, C14): plus toward the line, minus toward ground
        if ref[0] == "Q":
            e["pnp"] = re.match(r"BC55[6-9]|2N3906", p["value"]) is not None
            # emitter of one transistor to the collector of another (B05: Q2 emitter → Q3 collector = AND)
            for c in connections:
                mf = re.fullmatch(r"(Q\d+) emitter", c["from"].strip())
                mt = re.fullmatch(r"(Q\d+) collector", c["to"].strip())
                if mf and mt and mf.group(1) == ref:
                    e["emitter_to"] = f"{mt.group(1)} collector"
                if mf and mt and mt.group(1) == ref:
                    e["collector_to"] = f"{mf.group(1)} emitter"
            o = owners[ref]
            e["desc"] = f"{o} ({parts[o]['label']})" if o in parts and parts[o]["label"] != o else o
            txt = " ".join(c["from"] + " → " + c["to"] + " " + c["remarks"] for c in connections if ref in c["small_parts"])
            alone = [c for c in connections if ref in c["small_parts"] and
                     [k for k in c["small_parts"] if k.startswith("Q") and is_small(k)] == [ref]]
            e["emitter_gnd"] = bool(re.search(rf"\b{ref}\b emitter (?:to|→) GND", txt) or
                                    any(re.search(r"\bEmitter to GND", c["remarks"]) for c in alone))
        where = e["end"] if "link" in e else e["at"]
        if e["board"] and parts[where]["board"] != e["board"]:
            warnings.append(f"{ref} sits on board {e['board']}, but the plan draws it at {where} on board {parts[where]['board']}")
        out[ref] = e
    return dict(sorted(out.items(), key=lambda kv: order(kv[0])))


def main():
    check = "--check" in sys.argv
    md = TABLE.read_text(encoding="utf-8")
    layout = json.loads(LAYOUT.read_text(encoding="utf-8"))
    warnings = []

    # Date of the table from `updated` in the frontmatter, shown as DD.MM.YYYY (E136)
    fm = re.match(r"^---\n(.*?)\n---\n", md, re.S)
    upd = re.search(r"^updated:\s*(\d{4})-(\d{2})-(\d{2})\s*$", fm.group(1), re.M) if fm else None
    if upd:
        y, m, d = (int(x) for x in upd.groups())
        as_of = f"{d:02d}.{m:02d}.{y}"
    else:
        as_of = ""
        warnings.append("Connection table: no date in `updated` in the frontmatter, the plan shows no date")

    tables = parse_table_md(md)
    groups = {}
    connections = []
    parts_list = {}
    esp_pins, mcp_pins, tiny_pins = {}, {}, {}
    esp_pin_rows, mcp_pin_rows, tiny_pin_rows = [], [], []
    nets = []
    connectors = {}  # section “Connectors”: connector -> row
    boards = {}  # section “Boards” (E229): board -> name
    part_board = {}  # designator -> board
    board_connectors = {}  # connector between two boards -> row
    bconn_pins = {}  # connector between two boards -> [{pin, signal, nos}]
    socket_pins = {}  # socket of a module on a plate (X32, X33, E230) -> [{pin, signal, nos}]

    for t in tables:
        h = t["header"]
        sec = t["section"]
        if sec and sec[0]:
            groups[sec[0]] = sec[1]
        if h[0] == "No.":
            for r in t["rows"]:
                if len(r) < 9:
                    warnings.append(f"Row with too few columns: {r[0]}")
                    continue
                connections.append({
                    "no": r[0], "group": sec[0] if sec else "",
                    "from": r[1], "to": r[2], "signal": r[3], "voltage": r[4],
                    "relative_to": r[5], "wiring": r[6], "prio": parse_prio(r[7]),
                    "prio_text": r[7], "remarks": r[8],
                })
        elif h[0] == "Ref.":
            for r in t["rows"]:
                refs = split_refs(r[0])
                entry = {"ref_text": r[0], "part": r[1], "value": r[2], "form_factor": r[3],
                         "prio": parse_prio(r[4]), "prio_text": r[4], "note": r[5] if len(r) > 5 else "",
                         "group": sec[0] if sec else ""}
                if not refs:
                    parts_list.setdefault("_none", []).append(entry)
                prios = prio_per_ref(refs, r[4])
                for k in refs:
                    if k in parts_list:
                        warnings.append(f"Designator {k} appears twice in the parts lists")
                    parts_list[k] = dict(entry, ref=k, prio=prios[k])
        elif h[:4] == ["Pin", "Name", "Function", "No."]:
            for r in t["rows"]:
                esp_pin_rows.append({"pin": r[0], "name": r[1], "function": r[2], "no": r[3], "prio": r[4]})
                for g in re.findall(r"GPIO(\d+)", r[1]):
                    esp_pins[f"GPIO{g}"] = r[0].split(",")[0].strip()
        elif h[:3] == ["Pin", "Name", "Direction"]:
            for r in t["rows"]:
                mcp_pin_rows.append({"pin": r[0], "name": r[1], "direction": r[2], "function": r[3],
                                     "without_signal": r[4], "no": r[5], "prio": r[6]})
                mcp_pins[r[1]] = r[0]
        elif h[:3] == ["Pin", "Name", "ISP function"]:
            for r in t["rows"]:
                tiny_pin_rows.append({"pin": r[0], "name": r[1], "isp": r[2], "function": r[3], "direction": r[4]})
                for pb in re.findall(r"PB\d", r[1]):
                    tiny_pins[pb] = r[0]
        elif h[0] == "Net":
            for r in t["rows"]:
                nets.append({"net": r[0], "what": r[1], "source": r[2], "fuse": r[3]})
        elif h[:3] == ["Connector", "Poles", "To"]:
            for r in t["rows"]:
                for k in split_refs(r[0]):
                    connectors[k] = {"poles": r[1], "to": r[2], "initial_assembly": r[3], "final_assembly": r[4]}
        elif h[:4] == ["Board", "Name", "What sits on it", "Parts"]:
            for r in t["rows"]:
                boards[r[0]] = r[1]
                for m in ANY_REF.finditer(expand_ranges(r[3])):
                    k = m.group(0)
                    if k in part_board and part_board[k] != r[0]:
                        warnings.append(f"{k} is on two boards in the section “Boards” ({part_board[k]}, {r[0]})")
                    part_board[k] = r[0]
        elif h[:2] == ["Pin", "Signal"] and t["sub"] and re.match(r"X\d+(, X\d+)* · ", t["sub"]):
            ks = split_refs(t["sub"].split(" ·")[0])
            rows = [{"pin": r[0], "signal": r[1], "nos": re.findall(r"\b[A-G]\d{2}\b", r[-1]),
                     "text": " ".join(r[2:-1])} for r in t["rows"]]
            for k in ks:
                (bconn_pins if len(ks) == 1 else socket_pins)[k] = rows
        elif h[:3] == ["Connector", "Pins", "Between"]:
            for r in t["rows"]:
                ends = [b.strip() for b in r[2].split("↔")]
                for k in split_refs(r[0]):
                    board_connectors[k] = {"pins": r[1], "between": ends, "carries": r[3], "pulled": r[4]}

    # Priorities from the project plan
    prio_names = {}
    try:
        plan = PLAN.read_text(encoding="utf-8")
        hw = plan.split("### Hardware", 1)[1].split("###", 1)[0]
        for m in re.finditer(r"^\| (\d) \| (.+?) \|", hw, re.M):
            prio_names[m.group(1)] = re.sub(r"<br>", " · ", m.group(2))
    except (IndexError, FileNotFoundError):
        warnings.append("Priorities not found in the project plan")

    # ---- Boards (E229): every designator on exactly one board or a connector between two ----
    if not boards:
        warnings.append("No table of boards found in the section “Boards” of the connection table")
    for k, p in parts_list.items():
        if k == "_none" or k.startswith("W"):
            continue
        if k not in part_board and k not in board_connectors:
            warnings.append(f"{k} ({p['part']}) is on no board in the section “Boards”")
        if k in part_board and k in board_connectors:
            warnings.append(f"{k} is both on a board and a board connector")
    for k, b in part_board.items():
        if k not in parts_list:
            warnings.append(f"{k} is on board {b} in the section “Boards” but in no parts list")
    for k, c in board_connectors.items():
        if k not in parts_list:
            warnings.append(f"Board connector {k} is in no parts list")
        if k not in bconn_pins:
            warnings.append(f"Board connector {k} has no pin table in the section “Boards”")
        elif len(bconn_pins[k]) != int(c["pins"]):
            warnings.append(f"Board connector {k}: {c['pins']} pins, but its pin table has {len(bconn_pins[k])} rows")
        for b in c["between"]:
            if b not in boards:
                warnings.append(f"Board connector {k}: unknown board {b}")

    # ---- Parts of the plan ----
    OUT = "Out"
    parts = {}
    for pid, n in layout["parts"].items():
        p = parts_list.get(pid)
        part = dict(n, id=pid)
        is_ref = PART_REF.fullmatch(pid) is not None
        if p:
            part.setdefault("label", p["part"])
            part["ref"] = pid
            part["part"] = p["part"]
            part["value"] = p["value"]
            part["form_factor"] = p["form_factor"]
            part["note"] = p["note"]
            part["prio"] = p["prio"]
            part["group"] = p["group"]
        elif is_ref:
            warnings.append(f"{pid} is in the layout but missing from the parts lists")
        if pid in part_board:
            part["board"] = part_board[pid]
        elif pid in board_connectors:
            part["board"] = board_connectors[pid]["between"][0]
        elif not is_ref and n.get("board"):
            part["board"] = n["board"]
        elif not is_ref and (n.get("external") or n.get("on_cable")):
            part["board"] = OUT
        else:
            warnings.append(f"{pid} ({n.get('label', pid)}) has no board: section “Boards” or “board” in the layout")
            part["board"] = OUT
        part.setdefault("group", "")
        part.setdefault("label", pid)
        part["w"], part["h"] = route.part_size(part)
        parts[pid] = part
    # Board connectors (E229): one half on each of the two boards, the cable between them
    for k, c in board_connectors.items():
        p = parts_list.get(k, {})
        for b in c["between"]:
            hid = f"{k}@{b}"
            other = [x for x in c["between"] if x != b][0]
            side = layout["connector_sides"].get(hid)
            if side not in ("T", "B", "L", "R"):
                warnings.append(f"Board connector half {hid}: no side (T, B, L, R) in “connector_sides” of the layout")
                side = "R"
            n = {"id": hid, "type": "bconn", "ref": k, "pins": int(c["pins"]), "side": side, "board": b,
                 "other_board": other, "label": f"{k} to board {other}", "sub": p.get("part", ""),
                 "part": p.get("part", ""), "value": p.get("value", ""), "form_factor": p.get("form_factor", ""),
                 "note": p.get("note", ""), "prio": p.get("prio", ""), "group": "",
                 "carries": c["carries"], "pulled": c["pulled"], "pin_table": bconn_pins.get(k, []),
                 "pluggable": "pluggable terminal" in p.get("value", "").lower()}   # X35: drawn as a terminal (E271)
            n["w"], n["h"] = route.part_size(n)
            parts[hid] = n
    for hid in layout["connector_sides"]:
        if hid not in parts:
            warnings.append(f"“connector_sides” in the layout names {hid}, which is no half of a board connector")
    if any(n["board"] == OUT for n in parts.values()):
        boards[OUT] = "Outside the enclosure"

    for g in layout["zones"]:
        if g not in boards:
            warnings.append(f"Zone {g} in the layout is no board of the section “Boards”")

    owners = layout["owners"]
    alias_res = [(re.compile(a), target) for a, target in layout["aliases"]]

    def resolve_ref(ref):
        ref = owners.get(ref, ref)
        return ref if ref in parts else None

    def find_parts(seg):
        """All parts in a text segment, with their position."""
        hits = []
        for m in PART_REF.finditer(seg):
            pid = resolve_ref(m.group(0))
            if pid:
                hits.append((m.start(), m.end(), pid, m.group(0)))
            elif m.group(0) not in parts_list:
                warnings.append(f"Unknown designator {m.group(0)}")
        for rx, target in alias_res:
            for m in rx.finditer(seg):
                pid = m.expand(target) if "\\" in target else target
                if pid in parts:
                    hits.append((m.start(), m.end(), pid, m.group(0)))
        hits.sort(key=lambda h: (h[0], -(h[1] - h[0])))
        out = []
        for h in hits:
            if out and h[0] < out[-1][1]:
                continue  # overlaps
            out.append(h)
        # merge the same part directly in a row ("ATtiny PB3")
        merged = []
        for h in out:
            if merged and merged[-1][2] == h[2] and not seg[merged[-1][1]:h[0]].strip(" ,;"):
                merged[-1] = (merged[-1][0], h[1], h[2], merged[-1][3] + " " + h[3])
            else:
                merged.append(h)
        return merged

    def pin_for(pid, token, tail):
        """Pin of a part from the text right after it."""
        if pid == "U4":
            m = re.search(r"GPIO\d+|J[13]-\d+", token + " " + tail)
            if m:
                return esp_pins.get(m.group(0), m.group(0) if m.group(0).startswith("J") else None)
            for net, (pn, pin) in layout["net_pins"].items():
                if pn == pid and net in token:
                    return pin
        if pid == "U5":
            m = re.search(r"GP[AB]\d", token + " " + tail)
            if m:
                return mcp_pins.get(m.group(0))
            m = re.search(r"\bPin (\d+)", tail)
            if m:
                return m.group(1)
        if pid == "U2":
            m = re.search(r"\bPin (\d+)", tail)
            if m:
                return m.group(1)
            m = re.search(r"PB\d", token + " " + tail)
            if m:
                return tiny_pins.get(m.group(0))
        if pid in ("U6", "U7"):
            m = re.search(r"\((?:Pin )?(\d+)\)", tail)
            if m:
                return m.group(1)
        return None

    by_no = {conn["no"]: conn for conn in connections}

    def kind_of(conn):
        sig, wiring, voltage_text, rel = conn["signal"], conn["wiring"], conn["voltage"], conn["relative_to"]
        for _ in range(3):  # resolve "same as F07"
            m = re.match(r"same as ([A-G]\d{2})", sig)
            if m and m.group(1) in by_no:
                sig = by_no[m.group(1)]["signal"]
            m = re.match(r"same as ([A-G]\d{2})", wiring)
            if m and m.group(1) in by_no:
                wiring = by_no[m.group(1)]["wiring"] + wiring[m.end():]
        # whole words only, so that e.g. "leading" or "supplying" in a remark do not count
        is_power = bool(re.search(r"mm²|\bwires?\b|\bscrew terminals?\b|\bleads?\b", wiring, re.I)) or bool(
            re.search(r"^`\+|\bsupply\b|\bbuffer\b|\breturn\b|\blogic\b|\bcurrents?\b(?! on)|\d+(\.\d+)?\s?A\b", sig, re.I))
        if re.search(r"\bfeedback\b|\benable\b|\binterrupt\b|\bheartbeat\b|\bgate drive\b|\b1-Wire\b", sig, re.I):
            is_power = False
        volts = None
        m = re.search(r"(\d+(?:\.\d+)?) V", voltage_text)
        if m:
            volts = float(m.group(1))
        mm = re.search(r"(\d+(?:\.\d+)?) mm²", wiring)
        cross_section_mm2 = float(mm.group(1)) if mm else None
        switched = "switched" in rel
        current = max_current(sig)
        return {
            "kind": ("switched" if switched else "power") if is_power or switched else "signal",
            "volts": volts,
            "cross_section_mm2": cross_section_mm2,
            "current": current,
            "high_current": current is not None and current >= WIRE_A,
            "wiring_resolved": wiring,
        }

    # ---- Links between two boards run over a board connector (E229) ----
    pin_rows = [(k, r) for k, rows in bconn_pins.items() if k in board_connectors for r in rows]

    def via_connector(a, ap, b, bp, conn, used=()):
        """Splits a link a–b between two boards at the board connector that carries it:
        a → half on the board of a, half on the other board → b. Returns [(a, ap, b, bp)].
        The connector is the one whose pin table lists the connection (its No.) and joins the two
        boards, or joins one of them and names the part on the other side (U13 on the plate of the
        loads over X32 from board C) or is the only one that lists the connection. Without a No. a net in backticks (`+5V`) in the column “Signal”
        of the pin table counts, only between exactly these two boards."""
        ba, bb = parts[a]["board"], parts[b]["board"]
        if ba == bb or conn["prio"] == "Option" or a == socket_of.get(b) or b == socket_of.get(a):  # cable of a socket (E230)
            return [(a, ap, b, bp)]
        # a module with its socket on the board of the other end (U13 with X32 on board C, E271): no board
        # connector, via_socket puts the socket in between
        if any(socket_of.get(q) and parts[socket_of[q]]["board"] == other for q, other in ((b, ba), (a, bb))):
            return [(a, ap, b, bp)]
        nets = set(re.findall(r"`[^`]+`", conn["from"] + " " + conn["to"]))
        best, tied = None, []
        for k, r in pin_rows:
            ends = board_connectors[k]["between"]
            if k in used or (ba not in ends and bb not in ends):
                continue
            exact = set(ends) == {ba, bb}
            by_no = conn["no"] in r["nos"]
            by_net = any(net in r["signal"] for net in nets)
            names = any(re.search(rf"\b{q}\b", r["text"]) for q in (a, b) if PART_REF.fullmatch(q))
            only = len({k2 for k2, r2 in pin_rows if conn["no"] in r2["nos"]}) == 1
            if not ((by_no and (exact or names or only)) or (by_net and exact)):
                continue
            score = (exact, names, by_no, by_net)
            if best is None or score > best[0]:
                best = (score, k, r["pin"])
                tied = []
            elif score == best[0]:
                tied.append(f"{k} pin {r['pin']}")
        if best is None:
            return [(a, ap, b, bp)]
        if tied:  # two pins fit equally well: the first one would win silently
            warnings.append(f"{conn['no']} ({a} – {b}) fits {best[1]} pin {best[2]} and {', '.join(tied)} "
                            f"equally well: name the connection in the column “No.” of one pin only")
        _, k, pin = best
        ends = board_connectors[k]["between"]
        used = set(used) | {k}
        if ba in ends:
            far = [x for x in ends if x != ba][0]
            return [(a, ap, f"{k}@{ba}", pin)] + via_connector(f"{k}@{far}", pin, b, bp, conn, used)
        far = [x for x in ends if x != bb][0]
        return via_connector(a, ap, f"{k}@{far}", pin, conn, used) + [(f"{k}@{bb}", pin, b, bp)]

    linked_boards = {frozenset(c["between"]) for c in board_connectors.values()}

    pin_names = {("U4", p.strip()): r["name"] for r in esp_pin_rows for p in r["pin"].split(",")}
    pin_names.update({("U5", r["pin"]): r["name"] for r in mcp_pin_rows})
    pin_names.update({("U2", r["pin"]): r["name"] for r in tiny_pin_rows})
    gnd_pin = lambda pid, pin: pin_names.get((pid, pin), "") in ("G", "GND", "VSS")

    def via_ground(a, ap, b, bp, conn, wiring):
        """Signal ground of a part on another board than the star point runs over the GND pins of
        the board connectors, board by board (E86, E229). Power ground (wire, mm²) stays a wire."""
        if re.search(r"\bwires?\b|mm²", wiring, re.I):
            return [(a, ap, b, bp)]
        star, other = (a, b) if parts[a]["board"] == parts["GND"]["board"] else (b, a)
        if star != "GND" and other != "GND":
            return [(a, ap, b, bp)]
        goal = parts["GND"]["board"]
        cur, cur_pin = other, (bp if other == b else ap)
        if parts[cur]["type"] in ("devkit", "dip") and cur_pin and not gnd_pin(cur, cur_pin):
            cur_pin = None   # the ground of a chip, not the pin of the supply in the same row

        def way(start):
            """Shortest way over the boards to the star point, only over connectors with a GND pin."""
            prev, todo = {start: None}, [start]
            while todo and goal not in prev:
                nxt = []
                for bd in todo:
                    for k, c in board_connectors.items():
                        if bd in c["between"] and any(r["signal"] == "GND" for r in bconn_pins.get(k, [])):
                            o = [x for x in c["between"] if x != bd][0]
                            if o not in prev:
                                prev[o] = (bd, k)
                                nxt.append(o)
                todo = nxt
            return prev if goal in prev else None

        prev = way(parts[cur]["board"])
        pieces = []
        if prev is None:
            # a part on a plate without a connector (U13 on the plate of the loads): over the
            # connector whose GND pin lists the connection, from its half farther from the star point
            listed = [(k, r["pin"]) for k, rows in bconn_pins.items() if k in board_connectors
                      for r in rows if r["signal"] == "GND" and conn["no"] in r["nos"]]
            if len(listed) != 1:
                return [(a, ap, b, bp)]
            k, pin = listed[0]
            ends = board_connectors[k]["between"]
            def dist(e):
                w, n, bd = way(e), 0, goal
                if w is None:
                    return 99
                while w[bd]:
                    bd, n = w[bd][0], n + 1
                return n
            dist = {e: dist(e) for e in ends}
            far, near = sorted(ends, key=lambda e: -dist[e])
            pieces.append((cur, cur_pin, f"{k}@{far}", pin))
            cur, cur_pin = f"{k}@{near}", pin
            prev = way(near)
            if prev is None:
                return [(a, ap, b, bp)]

        def pick(b1, b2):
            """Connector and GND pin for one step: listed by the connection, else the one that also
            carries a supply (X31, X27, X10), else the first."""
            best = None
            for k, c in board_connectors.items():
                if set(c["between"]) != {b1, b2}:
                    continue
                for r in bconn_pins.get(k, []):
                    if r["signal"] != "GND":
                        continue
                    score = (conn["no"] in r["nos"], "`+" in c["carries"] or "+5V" in c["carries"], -int(c["pins"]))
                    if best is None or score > best[0]:
                        best = (score, k, r["pin"])
            return best[1], best[2]

        steps, bd = [], goal
        while prev[bd]:
            b1, _ = prev[bd]
            steps.append((b1, bd))
            bd = b1
        steps.reverse()   # from the board of the part to the star point
        for b1, b2 in steps:
            k, pin = pick(b1, b2)
            pieces.append((cur, cur_pin, f"{k}@{b1}", pin))
            cur, cur_pin = f"{k}@{b2}", pin
        pieces.append((cur, cur_pin, "GND", None))
        return pieces

    # ---- Sockets of modules on a plate (E230) ----
    # A row with “X32 → U13” (a JST connector, then a module on another board or plate) makes X32 the
    # socket of U13: every link from the board of X32 to U13 runs over X32 and its cable, also in rows
    # that name only U13 (C07: I²C bus over X32 to U13).
    socket_of = {}
    for conn in connections:
        segs = (expand_ranges(conn["from"]) + " → " + expand_ranges(conn["to"])).split("→")
        for s1, s2 in zip(segs, segs[1:]):
            h1, h2 = find_parts(s1), find_parts(s2)
            if not h1 or not h2:
                continue
            x, p = h1[-1][2], h2[0][2]
            if parts[x].get("type") == "jst" and x not in board_connectors and parts[p]["board"] not in (OUT, parts[x]["board"]):
                socket_of[p] = x

    def socket_pin(x, conn, kind):
        """Pin of the socket x from its pin table (X32, X33): the row that lists the connection,
        for a connection with supply and ground (G49) the GND row for ground, else the other."""
        rows = [r for r in socket_pins.get(x, []) if conn["no"] in r["nos"]]
        if len(rows) > 1:
            rows = [r for r in rows if (r["signal"] == "GND") == (kind == "gnd")]
        if len(rows) != 1:
            if x in socket_pins:
                warnings.append(f"{conn['no']}: no pin of the socket {x} in its pin table")
            return None
        return rows[0]["pin"]

    def via_socket(pieces, conn, kind):
        out = []
        for pa, ap, pb, bp in pieces:
            xa, xb = socket_of.get(pa), socket_of.get(pb)
            if xb and pa != xb and parts[pa]["board"] == parts[xb]["board"]:
                xp = socket_pin(xb, conn, kind)
                out += [(pa, ap, xb, xp), (xb, xp, pb, bp)]
            elif xa and pb != xa and parts[pb]["board"] == parts[xa]["board"]:
                xp = socket_pin(xa, conn, kind)
                out += [(pa, ap, xa, xp), (xa, xp, pb, bp)]
            else:
                out.append((pa, ap, pb, bp))
        # a row that names the socket itself (G49: X32 → U13)
        return [(pa, ap or (socket_pin(pa, conn, kind) if pa in socket_pins else None),
                 pb, bp or (socket_pin(pb, conn, kind) if pb in socket_pins else None)) for pa, ap, pb, bp in out]

    # ---- Resolve the connections ----
    links = {}
    for conn in connections:
        text = expand_ranges(conn["from"]) + " → " + expand_ranges(conn["to"])
        segs = [s for s in text.split("→")]
        resolved = []  # list of segments: [(pid, pin)]
        last = None
        for seg in segs:
            hits = find_parts(seg)
            if not hits:
                # output pin of a part in the segment before ("→ B1 (Pin 18)")
                m = re.search(r"\((?:Pin )?(\d+)\)", seg)
                if m and last and last[0] in ("U6", "U7"):
                    last[2] = m.group(1)
                continue
            seg_parts = []
            for k, (s, e, pid, token) in enumerate(hits):
                tail = seg[e: hits[k + 1][0] if k + 1 < len(hits) else len(seg)]
                pin = pin_for(pid, token, tail)
                same = [x for x in seg_parts if x[0] == pid]
                if same:
                    same[0][1] = same[0][1] or pin
                    continue
                seg_parts.append([pid, pin, None])  # id, input pin, output pin
            resolved.append(seg_parts)
            last = seg_parts[-1]
        conn["parts"] = sorted({e[0] for seg in resolved for e in seg})
        conn["small_parts"] = sorted({m.group(0) for m in ANY_REF.finditer(conn["from"] + " " + conn["to"] + " " + conn["remarks"])
                                   if m.group(0) in parts_list and m.group(0) not in parts and m.group(0) not in board_connectors},
                                  key=lambda k: (k[0], int(re.sub(r"\D", "", k) or 0)))
        conn.update(kind_of(conn))
        wiring_resolved = conn.pop("wiring_resolved")
        wiring_of = lambda c: wiring_resolved
        conn["links"] = []
        for a_seg, b_seg in zip(resolved, resolved[1:]):
            for a in a_seg:
                for b in b_seg:
                    if a[0] == b[0]:
                        continue
                    kind = "gnd" if "GND" in (a[0], b[0]) else conn["kind"]
                    volts = None if kind == "gnd" else conn["volts"]
                    # ground is drawn to the star point directly (sign on the part or “Ground as link”)
                    pieces = via_ground(a[0], a[2] or a[1], b[0], b[1], conn, wiring_resolved) if kind == "gnd" else \
                        via_connector(a[0], a[2] or a[1], b[0], b[1], conn)
                    pieces = via_socket(pieces, conn, kind)
                    for (pa, from_pin, pb, to_pin) in pieces:
                        if pa == pb:
                            continue
                        boards_ab = frozenset((parts[pa]["board"], parts[pb]["board"]))
                        if kind != "gnd" and len(boards_ab) == 2 and boards_ab in linked_boards and conn["prio"] != "Option" \
                                and not re.search(r"\bwires?\b", wiring_of(conn), re.I):
                            warnings.append(f"{conn['no']}: link {pa}–{pb} runs from board {parts[pa]['board']} to board "
                                            f"{parts[pb]['board']} without a board connector (pin table in the section “Boards”)")
                        key = (pa, from_pin, pb, to_pin, kind, volts)
                        rkey = (pb, to_pin, pa, from_pin, kind, volts)
                        if rkey in links:
                            key = rkey
                        e = links.setdefault(key, {"from": key[0], "from_pin": key[1], "to": key[2], "to_pin": key[3],
                                                   "kind": kind, "volts": volts, "cross_section_mm2": conn["cross_section_mm2"], "connections": [],
                                                   "current": None, "high_current": False})
                        if conn["cross_section_mm2"] and (not e["cross_section_mm2"] or conn["cross_section_mm2"] > e["cross_section_mm2"]):
                            e["cross_section_mm2"] = conn["cross_section_mm2"]
                        if conn["current"] is not None and (e["current"] is None or conn["current"] > e["current"]):
                            e["current"] = conn["current"]
                            e["high_current"] = conn["high_current"]
                        if conn["no"] not in e["connections"]:
                            e["connections"].append(conn["no"])
                        conn["links"].append(f"{pa}–{pb}")
                        for q in (pa, pb):
                            if q not in conn["parts"]:
                                conn["parts"].append(q)
        if not conn["parts"]:
            warnings.append(f"{conn['no']}: no part recognized ({conn['from']} → {conn['to']})")
        if conn["kind"] != "signal" and re.search(r"\bwires?\b|mm²", wiring_resolved, re.I) and conn["current"] is None:
            warnings.append(f"{conn['no']}: power connection without a current in “Signal / current” "
                            f"(needed for the mark “as wire”)")

    # ---- External cables ----
    # 1. Derived: every link from a connector X… to a part outside the boards
    #    ("external" or "on_cable" in the layout).
    # 2. From the layout: cables that have no connection of their own in the table (e.g. X4 → matrix),
    #    and labels.
    link_list = []
    for i, e in enumerate(links.values()):
        e["id"] = f"e{i}"
        link_list.append(e)
    pairs = {frozenset((e["from"], e["to"])) for e in link_list}
    outside = {pid for pid, n in parts.items() if n.get("external") or n.get("on_cable")}
    is_conn = lambda pid: re.fullmatch(r"X\d+", pid) is not None
    connections_of = {}
    for e in link_list:
        a, b = e["from"], e["to"]
        if (is_conn(a) and b in outside) or (is_conn(b) and a in outside):
            x, other = (a, b) if is_conn(a) else (b, a)
            connections_of.setdefault((x, other), set()).update(e["connections"])
    from_layout = {frozenset((c["from"], c["to"])): c for c in layout["cables"]}
    cables = []
    k = 0
    for c in layout["cables"]:
        duplicate = frozenset((c["from"], c["to"])) in pairs
        cab = dict(c, kind="cable", duplicate=duplicate, source="layout")
        if not duplicate:
            cab["id"] = f"c{k}"
            k += 1
        cables.append(cab)
    for (x, other), nos in sorted(connections_of.items(), key=lambda kv: (int(kv[0][0][1:]), kv[0][1])):
        if frozenset((x, other)) in from_layout:
            continue
        nos = sorted(nos)
        connector = connectors.get(x)
        direct = any(re.search(rf"\b{x}\b", by_no[n]["from"] + " " + by_no[n]["to"]) for n in nos)
        if connector and direct:
            label = f"{connector['to']}, {connector['poles']}-pin: {connector['final_assembly']}"  # target state, the initial assembly is not drawn
        else:
            label = by_no[nos[0]]["wiring"]
        ps = [by_no[n]["prio"] for n in nos if by_no[n]["prio"].isdigit()]
        # a cable is needed once both of its ends are there (X32 → U13 in Prio 3, although C07 is Prio 2)
        ends = [str(parts.get(q, {}).get("prio", "")) for q in (x, other)]
        prio = max([min(ps)] + [q for q in ends if q.isdigit()]) if ps else ""
        cables.append({"from": x, "to": other, "label": label, "prio": prio,
                       "kind": "cable", "duplicate": True, "source": "table", "connections": nos})
    # current of a cable: highest current at its connector X…
    for c in cables:
        x = c["from"] if is_conn(c["from"]) else c["to"]
        ss = [e["current"] for e in link_list if x in (e["from"], e["to"]) and e["current"] is not None]
        c["current"] = max(ss) if ss else None
        c["high_current"] = c["current"] is not None and c["current"] >= WIRE_A
    have = {c["from"] for c in cables} | {c["to"] for c in cables}
    for x in connectors:
        if x not in have:
            warnings.append(f"{x} is in the section “Connectors” but has no external cable in the plan")

    # cables between the two halves of a board connector
    board_cables = []
    for k, c in board_connectors.items():
        a, b = (f"{k}@{x}" for x in c["between"])
        board_cables.append({"id": f"b{len(board_cables)}", "from": a, "to": b, "connector": k, "pins": int(c["pins"]),
                             "label": f"{k}, {c['pins']}-pin: {c['carries']}", "prio": parts_list.get(k, {}).get("prio", "")})

    # ---- Place the parts (fixed distances) ----
    neighbors = {}
    for e in link_list + cables + board_cables:
        if e.get("kind") == "gnd":
            continue
        neighbors.setdefault(e["from"], set()).add(e["to"])
        neighbors.setdefault(e["to"], set()).add(e["from"])

    # ---- Orthogonal routing ----
    def is_supply(e):
        if e["kind"] != "power":
            return False
        for n_, p_ in ((e["from"], e["from_pin"]), (e["to"], e["to_pin"])):
            if n_ == "U1" and e["volts"] == 5.0:
                return True
            if n_ == "U4" and p_ == "J1-1":
                return True
        return False

    routable = list(link_list) + \
               [{"from": c["from"], "from_pin": None, "to": c["to"], "to_pin": None, "kind": "cable", "volts": None, "id": c["id"]}
                for c in cables if not c["duplicate"]] + \
               [{"from": c["from"], "from_pin": None, "to": c["to"], "to_pin": None, "kind": "bcable", "volts": None, "id": c["id"]}
                for c in board_cables]
    for e in link_list:
        e["supply"] = is_supply(e)
    t0 = time.time()
    # the small parts are known before the routing: where a line is too short for their labels, its board
    # gets more gap and is routed again (issue #282), up to ROUNDS times
    small_items = place_small_parts(connections, link_list, parts, parts_list, part_board, board_connectors,
                                    owners, find_parts, warnings)
    extra, rounds = {}, 0
    while True:
        w_round = []
        for n in parts.values():   # every round places from scratch
            n.pop("x", None)
            n.pop("y", None)
        zones, enclosure, canvas = place(parts, layout, neighbors, w_round, extra)
        for g, z in zones.items():
            z["label"] = f"{g} · {boards.get(g, '')}"
        r_all = route.route_all(parts, routable, canvas, skip=set(), zones=zones)
        short = small_fit(small_items, link_list, r_all)
        rounds += 1
        if not short or rounds >= ROUNDS:
            break
        for b, d in short.items():
            extra[b] = extra.get(b, 0) + max(route.G, int(-(-d // route.G) * route.G))
    r_flag = route.route_all(parts, routable, canvas, skip={e["id"] for e in link_list if e["supply"]}, zones=zones)
    short_flag = small_fit(small_items, [e for e in link_list if not e["supply"]], r_flag)
    warnings += w_round
    for b in sorted(set(short) | set(short_flag)):
        warnings.append(f"Board {b}: a line is too short for the labels of its small parts, even with "
                        f"{extra.get(b, 0)} px more gap (view “Small parts”)")
    if extra:
        print("More gap for the small parts: " + ", ".join(f"{b} +{v} px" for b, v in sorted(extra.items())) + f" ({rounds} rounds)")

    def inside(n, z):
        return z["x"] <= n["x"] and z["y"] <= n["y"] and n["x"] + n["w"] <= z["x"] + z["w"] and n["y"] + n["h"] <= z["y"] + z["h"]

    def overlaps(n, z):
        return n["x"] < z["x"] + z["w"] and z["x"] < n["x"] + n["w"] and n["y"] < z["y"] + z["h"] and z["y"] < n["y"] + n["h"]

    for pid, n in parts.items():
        z = zones.get(n["board"])
        if z and not inside(n, z):
            warnings.append(f"{pid} is on board {n['board']} but lies outside its zone in the layout")
        for g, zz in zones.items():
            if g != n["board"] and overlaps(n, zz):
                warnings.append(f"{pid} (board {n['board']}) lies in the zone of board {g} in the layout")

    for e in link_list:
        e["route"] = r_all.get(e["id"])
        e["route_badges"] = r_flag.get(e["id"])
    for c in cables:
        if not c["duplicate"]:
            c["route"] = r_all.get(c["id"])
            c["route_badges"] = r_flag.get(c["id"])
    for c in board_cables:
        c["route"] = r_all.get(c["id"])
        c["route_badges"] = r_flag.get(c["id"])
    unrouted = [e["id"] for e in routable if e["id"] not in r_all]
    if unrouted:
        warnings.append(f"No orthogonal route found for {len(unrouted)} links (layout too tight?)")
    print(f"Routing: {time.time() - t0:.1f} s")

    # ---- Checks ----
    nos = [conn["no"] for conn in connections]
    for no in {n for n in nos if nos.count(n) > 1}:
        warnings.append(f"Connection {no} appears more than once in the table")
    known_nos = set(nos)
    for r in esp_pin_rows + mcp_pin_rows:
        for no in re.findall(r"\b[A-G]\d{2}\b", r["no"]):
            if no not in known_nos:
                warnings.append(f"Pinout {r['pin']} refers to {no}, but there is no such connection")
    all_text = "\n".join(conn["from"] + " " + conn["to"] + " " + conn["remarks"] + " " + conn["signal"] for conn in connections)
    all_text = expand_ranges(all_text)
    mentioned = {m.group(0) for m in ANY_REF.finditer(all_text)}
    for k, p in parts_list.items():
        if k == "_none" or k.startswith("W"):
            continue
        if k not in mentioned and k not in parts:
            warnings.append(f"{k} ({p['part']}) is in the parts list but in no connection")
    for k in mentioned:
        if k not in parts_list and k not in parts and not k.startswith("W"):
            warnings.append(f"{k} appears in a connection but is missing from the parts lists")
    # pins used twice in the pinouts
    seen = {}
    for r in esp_pin_rows:
        for g in re.findall(r"GPIO\d+", r["name"]):
            if g in seen:
                warnings.append(f"{g} appears twice in the pinout of the ESP32")
            seen[g] = r["pin"]
    # parts in the layout without any link
    connected = {e["from"] for e in links.values()} | {e["to"] for e in links.values()} | \
                {c["from"] for c in cables} | {c["to"] for c in cables}
    for pid in parts:
        if pid not in connected:
            warnings.append(f"{pid} ({parts[pid]['label']}) has no link in the plan")

    # small parts per part
    for pid, n in parts.items():
        n["owned"] = sorted([k for k, o in owners.items() if o == pid])
        n["carried"] = [{"ref": k, "value": short_value(parts_list[k]["value"]), "part": parts_list[k]["part"]}
                        for k in n.get("on_breakout", [])]
        n["connections"] = [conn["no"] for conn in connections if pid in conn["parts"]]
        n["connections"] += [f"Cable {c['from']}–{c['to']}" for c in cables if pid in (c["from"], c["to"])]
        n["high_current"] = [conn["no"] for conn in connections if pid in conn["parts"] and conn["high_current"]]
        if not n.get("prio"):
            ps = [conn["prio"] for conn in connections if pid in conn["parts"] and conn["prio"].isdigit()]
            n["prio"] = min(ps) if ps else ""

    warnings = sorted(set(warnings))
    data = {
        "generated": date.today().isoformat(),
        "source": "hardware_design/connection_table.md",
        "table_as_of": as_of,
        "groups": groups,
        "boards": boards,
        "board_connectors": board_connectors,
        "priorities": prio_names,
        "nets": nets,
        "zones": zones,
        "enclosure": enclosure,
        "grid": route.G,
        "canvas": canvas,
        "parts": parts,
        "small_parts": {k: v for k, v in parts_list.items() if k != "_none" and k not in parts and k not in board_connectors},
        "other_parts": parts_list.get("_none", []),
        "small_items": small_items,
        "connections": connections,
        "links": link_list,
        "cables": cables,
        "board_cables": board_cables,
        "pins": {"U4": esp_pin_rows, "U5": mcp_pin_rows, "U2": tiny_pin_rows},
        "warnings": warnings,
    }
    OUT_JSON.write_text(json.dumps(data, ensure_ascii=False, indent=1), encoding="utf-8")
    html = TEMPLATE.read_text(encoding="utf-8").replace(
        "/*__DATA__*/null", json.dumps(data, ensure_ascii=False).replace("</", "<\\/"))
    OUT_HTML.write_text(html, encoding="utf-8")

    print(f"{len(connections)} connections, {len(parts)} parts in the plan, {len(links)} links, "
          f"{len(parts_list)} designators in the parts lists")
    if warnings:
        print(f"{len(warnings)} warnings:")
        for w in warnings:
            print("  -", w)
    if check and warnings:
        sys.exit(1)


if __name__ == "__main__":
    main()
