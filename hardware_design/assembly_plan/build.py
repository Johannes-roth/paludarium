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
NODE_REF = re.compile(r"\b(U|Q|M|F|X|LS|JP)([1-9]\d*)\b")
# All designators (also resistors, capacitors, diodes)
ANY_REF = re.compile(r"\b(R|C|D|U|Q|M|F|X|LS|JP|W)([1-9]\d*)\b")
RANGE = re.compile(r"\b([A-Z]{1,2})(\d+)\s*–\s*(?:\1)?(\d+)\b")


def cells(line):
    parts = line.strip().strip("|").split("|")
    return [p.strip() for p in parts]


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


# From this current on, a connection does not belong on the breadboard: the contacts and
# jumpers of a breadboard usually carry only approx. 1 A (E86, project/open_questions.md).
BREADBOARD_A = 1.0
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
        elif ln.startswith("**") and ln.rstrip().endswith(":**"):
            sub = ln.strip("*: ")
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
    lines_out = []
    parts = {}
    esp_pins, mcp_pins, tiny_pins = {}, {}, {}
    esp_pin_rows, mcp_pin_rows, tiny_pin_rows = [], [], []
    nets = []
    connectors = {}  # section “Connectors”: connector -> row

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
                lines_out.append({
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
                    parts.setdefault("_none", []).append(entry)
                prios = prio_per_ref(refs, r[4])
                for k in refs:
                    if k in parts:
                        warnings.append(f"Designator {k} appears twice in the parts lists")
                    parts[k] = dict(entry, ref=k, prio=prios[k])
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

    # Priorities from the project plan
    prio_names = {}
    try:
        plan = PLAN.read_text(encoding="utf-8")
        hw = plan.split("### Hardware", 1)[1].split("###", 1)[0]
        for m in re.finditer(r"^\| (\d) \| (.+?) \|", hw, re.M):
            prio_names[m.group(1)] = re.sub(r"<br>", " · ", m.group(2))
    except (IndexError, FileNotFoundError):
        warnings.append("Priorities not found in the project plan")

    # ---- Parts of the plan ----
    nodes = {}
    for nid, n in layout["nodes"].items():
        p = parts.get(nid)
        node = dict(n, id=nid)
        if p:
            node.setdefault("label", p["part"])
            node["ref"] = nid
            node["part"] = p["part"]
            node["value"] = p["value"]
            node["form_factor"] = p["form_factor"]
            node["note"] = p["note"]
            node["prio"] = p["prio"]
        elif not n.get("external") and nid != "GND":
            warnings.append(f"{nid} is in the layout but missing from the parts lists")
        node.setdefault("label", nid)
        node["w"], node["h"] = route.node_size(node)
        nodes[nid] = node

    # Names of the zones from the headings of the connection table, not a second time in the layout
    zones = {}
    for g, z in layout["zones"].items():
        if g not in groups:
            warnings.append(f"Zone {g} in the layout has no group in the connection table")
        zones[g] = dict(z, label=f"{g} · {groups.get(g, '')}")

    owners = layout["owners"]
    alias_res = [(re.compile(a), target) for a, target in layout["aliases"]]

    def resolve_ref(ref):
        ref = owners.get(ref, ref)
        return ref if ref in nodes else None

    def find_nodes(seg):
        """All parts in a text segment, with their position."""
        hits = []
        for m in NODE_REF.finditer(seg):
            nid = resolve_ref(m.group(0))
            if nid:
                hits.append((m.start(), m.end(), nid, m.group(0)))
            elif m.group(0) not in parts:
                warnings.append(f"Unknown designator {m.group(0)}")
        for rx, target in alias_res:
            for m in rx.finditer(seg):
                nid = m.expand(target) if "\\" in target else target
                if nid in nodes:
                    hits.append((m.start(), m.end(), nid, m.group(0)))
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

    def pin_for(nid, token, tail):
        """Pin of a part from the text right after it."""
        if nid == "U4":
            m = re.search(r"GPIO\d+|J[13]-\d+", token + " " + tail)
            if m:
                return esp_pins.get(m.group(0), m.group(0) if m.group(0).startswith("J") else None)
            for net, (pn, pin) in layout["net_pins"].items():
                if pn == nid and net in token:
                    return pin
        if nid == "U5":
            m = re.search(r"GP[AB]\d", token + " " + tail)
            if m:
                return mcp_pins.get(m.group(0))
            m = re.search(r"\bPin (\d+)", tail)
            if m:
                return m.group(1)
        if nid == "U2":
            m = re.search(r"\bPin (\d+)", tail)
            if m:
                return m.group(1)
            m = re.search(r"PB\d", token + " " + tail)
            if m:
                return tiny_pins.get(m.group(0))
        if nid in ("U6", "U7"):
            m = re.search(r"\((?:Pin )?(\d+)\)", tail)
            if m:
                return m.group(1)
        return None

    by_no = {l["no"]: l for l in lines_out}

    def kind_of(line):
        sig, wiring, voltage_text, rel = line["signal"], line["wiring"], line["voltage"], line["relative_to"]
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
        volt = None
        m = re.search(r"(\d+(?:\.\d+)?) V", voltage_text)
        if m:
            volt = float(m.group(1))
        mm = re.search(r"(\d+(?:\.\d+)?) mm²", wiring)
        wire = float(mm.group(1)) if mm else None
        switched = "switched" in rel
        current = max_current(sig)
        return {
            "kind": ("switched" if switched else "power") if is_power or switched else "signal",
            "volt": volt,
            "wire": wire,
            "current": current,
            "high_current": current is not None and current >= BREADBOARD_A,
            "wiring_resolved": wiring,
        }

    # ---- Resolve the connections ----
    edges = {}
    for ln in lines_out:
        text = expand_ranges(ln["from"]) + " → " + expand_ranges(ln["to"])
        segs = [s for s in text.split("→")]
        resolved = []  # list of segments: [(nid, pin)]
        last = None
        for seg in segs:
            hits = find_nodes(seg)
            if not hits:
                # output pin of a part in the segment before ("→ B1 (Pin 18)")
                m = re.search(r"\((?:Pin )?(\d+)\)", seg)
                if m and last and last[0] in ("U6", "U7"):
                    last[2] = m.group(1)
                continue
            seg_nodes = []
            for k, (s, e, nid, token) in enumerate(hits):
                tail = seg[e: hits[k + 1][0] if k + 1 < len(hits) else len(seg)]
                pin = pin_for(nid, token, tail)
                same = [x for x in seg_nodes if x[0] == nid]
                if same:
                    same[0][1] = same[0][1] or pin
                    continue
                seg_nodes.append([nid, pin, None])  # id, input pin, output pin
            resolved.append(seg_nodes)
            last = seg_nodes[-1]
        ln["parts"] = sorted({e[0] for seg in resolved for e in seg})
        ln["small_parts"] = sorted({m.group(0) for m in ANY_REF.finditer(ln["from"] + " " + ln["to"] + " " + ln["remarks"])
                                   if m.group(0) in parts and m.group(0) not in nodes},
                                  key=lambda k: (k[0], int(re.sub(r"\D", "", k) or 0)))
        ln.update(kind_of(ln))
        wiring_resolved = ln.pop("wiring_resolved")
        ln["links"] = []
        for a_seg, b_seg in zip(resolved, resolved[1:]):
            for a in a_seg:
                for b in b_seg:
                    if a[0] == b[0]:
                        continue
                    kind = "gnd" if "GND" in (a[0], b[0]) else ln["kind"]
                    volt = None if kind == "gnd" else ln["volt"]
                    ap = a[2] or a[1]
                    bp = b[1]
                    key = (a[0], ap, b[0], bp, kind, volt)
                    rkey = (b[0], bp, a[0], ap, kind, volt)
                    if rkey in edges:
                        key = rkey
                    e = edges.setdefault(key, {"a": key[0], "ap": key[1], "b": key[2], "bp": key[3],
                                               "kind": kind, "volt": volt, "wire": ln["wire"], "lines": [],
                                               "current": None, "high_current": False})
                    if ln["wire"] and (not e["wire"] or ln["wire"] > e["wire"]):
                        e["wire"] = ln["wire"]
                    if ln["current"] is not None and (e["current"] is None or ln["current"] > e["current"]):
                        e["current"] = ln["current"]
                        e["high_current"] = ln["high_current"]
                    if ln["no"] not in e["lines"]:
                        e["lines"].append(ln["no"])
                    ln["links"].append(f"{a[0]}–{b[0]}")
        if not ln["parts"]:
            warnings.append(f"{ln['no']}: no part recognized ({ln['from']} → {ln['to']})")
        if ln["kind"] != "signal" and re.search(r"\bwires?\b|mm²", wiring_resolved, re.I) and ln["current"] is None:
            warnings.append(f"{ln['no']}: power connection without a current in “Signal / current” "
                            f"(needed for the mark “not via the breadboard”)")

    # ---- External cables ----
    # 1. Derived: every link from a connector X… to a part outside the main board
    #    ("external" or "on_cable" in the layout).
    # 2. From the layout: cables that have no connection of their own in the table (e.g. X4 → matrix),
    #    and labels.
    edge_list = []
    for i, e in enumerate(edges.values()):
        e["id"] = f"e{i}"
        edge_list.append(e)
    pairs = {frozenset((e["a"], e["b"])) for e in edge_list}
    outside = {nid for nid, n in nodes.items() if n.get("external") or n.get("on_cable")}
    is_conn = lambda nid: re.fullmatch(r"X\d+", nid) is not None
    lines_of = {}
    for e in edge_list:
        a, b = e["a"], e["b"]
        if (is_conn(a) and b in outside) or (is_conn(b) and a in outside):
            x, other = (a, b) if is_conn(a) else (b, a)
            lines_of.setdefault((x, other), set()).update(e["lines"])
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
    for (x, other), nos in sorted(lines_of.items(), key=lambda kv: (int(kv[0][0][1:]), kv[0][1])):
        if frozenset((x, other)) in from_layout:
            continue
        nos = sorted(nos)
        conn = connectors.get(x)
        direct = any(re.search(rf"\b{x}\b", by_no[n]["from"] + " " + by_no[n]["to"]) for n in nos)
        if conn and direct:
            label = f"{conn['to']}, {conn['poles']}-pin. Initial assembly: {conn['initial_assembly']}. Final assembly: {conn['final_assembly']}"
        else:
            label = by_no[nos[0]]["wiring"]
        ps = [by_no[n]["prio"] for n in nos if by_no[n]["prio"].isdigit()]
        cables.append({"from": x, "to": other, "label": label, "prio": min(ps) if ps else "",
                       "kind": "cable", "duplicate": True, "source": "table", "connections": nos})
    # current of a cable: highest current at its connector X…
    for c in cables:
        x = c["from"] if is_conn(c["from"]) else c["to"]
        ss = [e["current"] for e in edge_list if x in (e["a"], e["b"]) and e["current"] is not None]
        c["current"] = max(ss) if ss else None
        c["high_current"] = c["current"] is not None and c["current"] >= BREADBOARD_A
    have = {c["from"] for c in cables} | {c["to"] for c in cables}
    for x in connectors:
        if x not in have:
            warnings.append(f"{x} is in the section “Connectors” but has no external cable in the plan")

    # ---- Orthogonal routing ----
    def is_supply(e):
        if e["kind"] != "power":
            return False
        for n_, p_ in ((e["a"], e["ap"]), (e["b"], e["bp"])):
            if n_ == "U1" and e["volt"] == 5.0:
                return True
            if n_ == "U4" and p_ == "J1-1":
                return True
        return False

    routable = list(edge_list) + \
               [dict(a=c["from"], ap=None, b=c["to"], bp=None, kind="cable", volt=None, id=c["id"])
                for c in cables if not c["duplicate"]]
    for e in edge_list:
        e["supply"] = is_supply(e)
    t0 = time.time()
    r_all = route.route_all(nodes, routable, layout["canvas"], skip=set(), zones=zones)
    r_flag = route.route_all(nodes, routable, layout["canvas"], skip={e["id"] for e in edge_list if e["supply"]}, zones=zones)
    for e in edge_list:
        e["route"] = r_all.get(e["id"])
        e["route_badges"] = r_flag.get(e["id"])
    for c in cables:
        if not c["duplicate"]:
            c["route"] = r_all.get(c["id"])
            c["route_badges"] = r_flag.get(c["id"])
    unrouted = [e["id"] for e in routable if e["id"] not in r_all]
    if unrouted:
        warnings.append(f"No orthogonal route found for {len(unrouted)} links (layout too tight?)")
    print(f"Routing: {time.time() - t0:.1f} s")

    # ---- Checks ----
    nos = [l["no"] for l in lines_out]
    for no in {n for n in nos if nos.count(n) > 1}:
        warnings.append(f"Connection {no} appears more than once in the table")
    known_nos = set(nos)
    for r in esp_pin_rows + mcp_pin_rows:
        for no in re.findall(r"\b[A-G]\d{2}\b", r["no"]):
            if no not in known_nos:
                warnings.append(f"Pinout {r['pin']} refers to {no}, but there is no such connection")
    all_text = "\n".join(l["from"] + " " + l["to"] + " " + l["remarks"] + " " + l["signal"] for l in lines_out)
    all_text = expand_ranges(all_text)
    mentioned = {m.group(0) for m in ANY_REF.finditer(all_text)}
    for k, p in parts.items():
        if k == "_none" or k.startswith("W"):
            continue
        if k not in mentioned and k not in nodes:
            warnings.append(f"{k} ({p['part']}) is in the parts list but in no connection")
    for k in mentioned:
        if k not in parts and k not in nodes and not k.startswith("W"):
            warnings.append(f"{k} appears in a connection but is missing from the parts lists")
    # pins used twice in the pinouts
    seen = {}
    for r in esp_pin_rows:
        for g in re.findall(r"GPIO\d+", r["name"]):
            if g in seen:
                warnings.append(f"{g} appears twice in the pinout of the ESP32")
            seen[g] = r["pin"]
    # parts in the layout without any link
    connected = {e["a"] for e in edges.values()} | {e["b"] for e in edges.values()} | \
                {c["from"] for c in cables} | {c["to"] for c in cables}
    for nid in nodes:
        if nid not in connected:
            warnings.append(f"{nid} ({nodes[nid]['label']}) has no link in the plan")

    # small parts per part
    for nid, n in nodes.items():
        n["owned"] = sorted([k for k, o in owners.items() if o == nid])
        n["connections"] = [l["no"] for l in lines_out if nid in l["parts"]]
        n["connections"] += [f"Cable {c['from']}–{c['to']}" for c in cables if nid in (c["from"], c["to"])]
        n["high_current"] = [l["no"] for l in lines_out if nid in l["parts"] and l["high_current"]]
        if not n.get("prio"):
            ps = [l["prio"] for l in lines_out if nid in l["parts"] and l["prio"].isdigit()]
            n["prio"] = min(ps) if ps else ""

    warnings = sorted(set(warnings))
    data = {
        "generated": date.today().isoformat(),
        "source": "hardware_design/connection_table.md",
        "table_as_of": as_of,
        "groups": groups,
        "priorities": prio_names,
        "nets": nets,
        "zones": zones,
        "grid": route.G,
        "canvas": layout["canvas"],
        "parts": nodes,
        "small_parts": {k: v for k, v in parts.items() if k != "_none" and k not in nodes},
        "other_parts": parts.get("_none", []),
        "connections": lines_out,
        "links": edge_list,
        "cables": cables,
        "pins": {"U4": esp_pin_rows, "U5": mcp_pin_rows, "U2": tiny_pin_rows},
        "warnings": warnings,
    }
    OUT_JSON.write_text(json.dumps(data, ensure_ascii=False, indent=1), encoding="utf-8")
    html = TEMPLATE.read_text(encoding="utf-8").replace(
        "/*__DATA__*/null", json.dumps(data, ensure_ascii=False).replace("</", "<\\/"))
    OUT_HTML.write_text(html, encoding="utf-8")

    print(f"{len(lines_out)} connections, {len(nodes)} parts in the plan, {len(edges)} links, "
          f"{len(parts)} designators in the parts lists")
    if warnings:
        print(f"{len(warnings)} warnings:")
        for w in warnings:
            print("  -", w)
    if check and warnings:
        sys.exit(1)


if __name__ == "__main__":
    main()
