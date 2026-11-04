#!/usr/bin/env python3
"""Erzeugt den Aufbauplan aus der Verbindungstabelle.

Liest:
  hardware_design/connection_table.md     Leitungen, Bauteile, Pinbelegungen (einzige Quelle)
  project/project_plan.md          Namen der Hardware-Prioritäten
  hardware_design/assembly_plan/layout.json  nur Darstellung (Position, Aussehen)

Schreibt:
  hardware_design/assembly_plan/connections.json    maschinenlesbare Netzliste
  hardware_design/assembly_plan/assembly_plan.html  interaktiver Plan (eine Datei, offline nutzbar)

Aufruf aus dem Repo-Wurzelverzeichnis:  python3 hardware_design/assembly_plan/build.py
Mit --check endet das Skript mit Fehlercode 1, wenn es Hinweise gibt.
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

MONATE = ["Januar", "Februar", "März", "April", "Mai", "Juni", "Juli", "August", "September", "Oktober",
          "November", "Dezember"]

# Kennzeichen, die im Plan als eigenes Bauteil erscheinen (Module, ICs, Schalter, Anschlüsse)
NODE_REF = re.compile(r"\b(U|Q|M|F|X|LS|JP)([1-9]\d*)\b")
# Alle Kennzeichen (auch Widerstände, Kondensatoren, Dioden)
ANY_REF = re.compile(r"\b(R|C|D|U|Q|M|F|X|LS|JP|W)([1-9]\d*)\b")
RANGE = re.compile(r"\b([A-Z]{1,2})(\d+)\s*–\s*(?:\1)?(\d+)\b")


def cells(line):
    parts = line.strip().strip("|").split("|")
    return [p.strip() for p in parts]


def expand_ranges(text):
    """'F2–F6' -> 'F2, F3, F4, F5, F6' (nur Gedankenstrich, damit 'J1-3' unberührt bleibt)."""
    def rep(m):
        p, a, b = m.group(1), int(m.group(2)), int(m.group(3))
        if b <= a or b - a > 30 or p not in ("R", "C", "D", "F", "Q", "U", "M", "X"):
            return m.group(0)
        return ", ".join(f"{p}{i}" for i in range(a, b + 1))
    return RANGE.sub(rep, text)


def split_kennz(text):
    text = expand_ranges(text)
    return [k.strip() for k in re.split(r",\s*", text) if re.fullmatch(r"[A-Z]{1,2}\d+", k.strip())]


def parse_prio(text):
    """Kleinste Zahl, sonst Option/Reserve."""
    nums = [int(n) for n in re.findall(r"\b([1-6])\b", text)]
    if nums:
        return str(min(nums))
    if "Option" in text:
        return "Option"
    if "Reserve" in text:
        return "Reserve"
    return ""


def prio_per_ref(refs, text):
    """'R38, R39, R55, R56' mit Prio '2, 3, 6, 6': jedem Kennzeichen seinen Wert.
    Passt die Anzahl nicht, gilt für alle die kleinste Zahl (parse_prio)."""
    vals = [v.strip() for v in text.split(",")]
    if len(refs) > 1 and len(vals) == len(refs) and all(parse_prio(v) for v in vals):
        return {r: parse_prio(v) for r, v in zip(refs, vals)}
    return {r: parse_prio(text) for r in refs}


# Ab diesem Strom gehört eine Leitung nicht übers Steckbrett: Kontakte und
# Steckbrücken eines Steckbretts vertragen meist nur ca. 1 A (E86, project/open_questions.md).
STECKBRETT_A = 1.0
CURRENT = re.compile(r"(\d+(?:,\d+)?)\s?(mA|A)\b")


def max_current(text):
    """Größter Strom in einem Text in Ampere ('bis 1,8 A (Spitze 2,5 A)' -> 2.5), sonst None."""
    vals = [float(n.replace(",", ".")) / (1000 if u == "mA" else 1) for n, u in CURRENT.findall(text)]
    return max(vals) if vals else None


def parse_table_md(md):
    """Liefert alle Tabellen mit Abschnitt, Überschrift und Zeilen."""
    tables = []
    section = None  # (Buchstabe, Name)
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

    # Stand der Tabelle aus `updated` im Frontmatter, angezeigt wie „1. November 2026“
    fm = re.match(r"^---\n(.*?)\n---\n", md, re.S)
    upd = re.search(r"^updated:\s*(\d{4})-(\d{2})-(\d{2})\s*$", fm.group(1), re.M) if fm else None
    if upd:
        y, m, d = (int(x) for x in upd.groups())
        stand = f"{d}. {MONATE[m - 1]} {y}"
    else:
        stand = ""
        warnings.append("Verbindungstabelle: kein Datum in `updated` im Frontmatter, der Plan zeigt keinen Stand")

    tables = parse_table_md(md)
    groups = {}
    lines_out = []
    parts = {}
    esp_pins, mcp_pins, tiny_pins = {}, {}, {}
    esp_pin_rows, mcp_pin_rows, tiny_pin_rows = [], [], []
    nets = []
    stecker = {}  # Abschnitt „Stecker“: Anschluss -> Zeile

    for t in tables:
        h = t["header"]
        sec = t["section"]
        if sec and sec[0]:
            groups[sec[0]] = sec[1]
        if h[0] == "Nr.":
            for r in t["rows"]:
                if len(r) < 9:
                    warnings.append(f"Zeile mit zu wenigen Spalten: {r[0]}")
                    continue
                lines_out.append({
                    "nr": r[0], "group": sec[0] if sec else "",
                    "von": r[1], "nach": r[2], "signal": r[3], "spannung": r[4],
                    "bezug": r[5], "ausfuehrung": r[6], "prio": parse_prio(r[7]),
                    "prio_text": r[7], "bemerkung": r[8],
                })
        elif h[0] == "Kennz.":
            for r in t["rows"]:
                ks = split_kennz(r[0])
                entry = {"kennz": r[0], "bauteil": r[1], "wert": r[2], "bauform": r[3],
                         "prio": parse_prio(r[4]), "prio_text": r[4], "hinweis": r[5] if len(r) > 5 else "",
                         "group": sec[0] if sec else ""}
                if not ks:
                    parts.setdefault("_ohne", []).append(entry)
                prios = prio_per_ref(ks, r[4])
                for k in ks:
                    if k in parts:
                        warnings.append(f"Kennzeichen {k} steht zweimal in den Bauteillisten")
                    parts[k] = dict(entry, ref=k, prio=prios[k])
        elif h[:4] == ["Pin", "Name", "Belegung", "Nr."]:
            for r in t["rows"]:
                esp_pin_rows.append({"pin": r[0], "name": r[1], "belegung": r[2], "nr": r[3], "prio": r[4]})
                for g in re.findall(r"GPIO(\d+)", r[1]):
                    esp_pins[f"GPIO{g}"] = r[0].split(",")[0].strip()
        elif h[:3] == ["Pin", "Name", "Richtung"]:
            for r in t["rows"]:
                mcp_pin_rows.append({"pin": r[0], "name": r[1], "richtung": r[2], "belegung": r[3],
                                     "ruhe": r[4], "nr": r[5], "prio": r[6]})
                mcp_pins[r[1]] = r[0]
        elif h[:3] == ["Pin", "Name", "ISP-Funktion"]:
            for r in t["rows"]:
                tiny_pin_rows.append({"pin": r[0], "name": r[1], "isp": r[2], "belegung": r[3], "richtung": r[4]})
                for pb in re.findall(r"PB\d", r[1]):
                    tiny_pins[pb] = r[0]
        elif h[0] == "Netz":
            for r in t["rows"]:
                nets.append({"netz": r[0], "was": r[1], "woher": r[2], "sicherung": r[3]})
        elif h[:3] == ["Anschluss", "Pole", "Zu"]:
            for r in t["rows"]:
                for k in split_kennz(r[0]):
                    stecker[k] = {"pole": r[1], "zu": r[2], "erstaufbau": r[3], "endausbau": r[4]}

    # Prioritäten aus dem Projektplan
    prio_names = {}
    try:
        plan = PLAN.read_text(encoding="utf-8")
        hw = plan.split("### Hardware", 1)[1].split("###", 1)[0]
        for m in re.finditer(r"^\| (\d) \| (.+?) \|", hw, re.M):
            prio_names[m.group(1)] = re.sub(r"<br>", " · ", m.group(2))
    except (IndexError, FileNotFoundError):
        warnings.append("Prioritäten im Projektplan nicht gefunden")

    # ---- Bauteile des Plans ----
    nodes = {}
    for nid, n in layout["nodes"].items():
        p = parts.get(nid)
        node = dict(n, id=nid)
        if p:
            node.setdefault("label", p["bauteil"])
            node["kennz"] = nid
            node["bauteil"] = p["bauteil"]
            node["wert"] = p["wert"]
            node["bauform"] = p["bauform"]
            node["hinweis"] = p["hinweis"]
            node["prio"] = p["prio"]
        elif not n.get("extern") and nid != "GND":
            warnings.append(f"{nid} ist im Layout, fehlt aber in den Bauteillisten")
        node.setdefault("label", nid)
        node["w"], node["h"] = route.node_size(node)
        nodes[nid] = node

    owners = layout["owners"]
    alias_res = [(re.compile(a), target) for a, target in layout["aliases"]]

    def resolve_ref(ref):
        ref = owners.get(ref, ref)
        return ref if ref in nodes else None

    def find_nodes(seg):
        """Alle Bauteile in einem Textabschnitt, mit Position."""
        hits = []
        for m in NODE_REF.finditer(seg):
            nid = resolve_ref(m.group(0))
            if nid:
                hits.append((m.start(), m.end(), nid, m.group(0)))
            elif m.group(0) not in parts:
                warnings.append(f"Unbekanntes Kennzeichen {m.group(0)}")
        for rx, target in alias_res:
            for m in rx.finditer(seg):
                nid = m.expand(target) if "\\" in target else target
                if nid in nodes:
                    hits.append((m.start(), m.end(), nid, m.group(0)))
        hits.sort(key=lambda h: (h[0], -(h[1] - h[0])))
        out = []
        for h in hits:
            if out and h[0] < out[-1][1]:
                continue  # überlappt
            out.append(h)
        # gleiche Bauteile direkt hintereinander zusammenfassen ("ATtiny PB3")
        merged = []
        for h in out:
            if merged and merged[-1][2] == h[2] and not seg[merged[-1][1]:h[0]].strip(" ,;"):
                merged[-1] = (merged[-1][0], h[1], h[2], merged[-1][3] + " " + h[3])
            else:
                merged.append(h)
        return merged

    def pin_for(nid, token, tail):
        """Pin eines Bauteils aus dem Text direkt danach."""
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

    by_nr = {l["nr"]: l for l in lines_out}

    def kind_of(line):
        sig, ausf, sp, bez = line["signal"], line["ausfuehrung"], line["spannung"], line["bezug"]
        for _ in range(3):  # "wie F07" auflösen
            m = re.match(r"wie ([A-G]\d{2})", sig)
            if m and m.group(1) in by_nr:
                sig = by_nr[m.group(1)]["signal"]
            m = re.match(r"wie ([A-G]\d{2})", ausf)
            if m and m.group(1) in by_nr:
                ausf = by_nr[m.group(1)]["ausfuehrung"] + ausf[m.end():]
        is_power = bool(re.search(r"mm²|Draht|Schraubklemme|Beinchen", ausf)) or bool(
            re.search(r"^`\+|Versorgung|Puffer|Rückleiter|Logik|Strom(?! an)|\d+(,\d+)?\s?A\b", sig))
        if re.search(r"Rückmeldung|Freigabe|Interrupt|Lebenszeichen|Gate-Steuerung|1-Wire", sig):
            is_power = False
        volt = None
        m = re.search(r"(\d+(?:,\d+)?) V", sp)
        if m:
            volt = float(m.group(1).replace(",", "."))
        mm = re.search(r"(\d+(?:,\d+)?) mm²", ausf)
        wire = float(mm.group(1).replace(",", ".")) if mm else None
        switched = "geschaltet" in bez
        strom = max_current(sig)
        return {
            "kind": ("switched" if switched else "power") if is_power or switched else "signal",
            "volt": volt,
            "wire": wire,
            "strom": strom,
            "hochstrom": strom is not None and strom >= STECKBRETT_A,
            "ausf_aufgeloest": ausf,
        }

    # ---- Leitungen auflösen ----
    edges = {}
    for ln in lines_out:
        text = expand_ranges(ln["von"]) + " → " + expand_ranges(ln["nach"])
        segs = [s for s in text.split("→")]
        resolved = []  # Liste von Abschnitten: [(nid, pin)]
        last = None
        for seg in segs:
            hits = find_nodes(seg)
            if not hits:
                # Ausgangspin eines Bauteils im Abschnitt davor ("→ B1 (Pin 18)")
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
                seg_nodes.append([nid, pin, None])  # id, Eingangspin, Ausgangspin
            resolved.append(seg_nodes)
            last = seg_nodes[-1]
        ln["bauteile"] = sorted({e[0] for seg in resolved for e in seg})
        ln["kleinteile"] = sorted({m.group(0) for m in ANY_REF.finditer(ln["von"] + " " + ln["nach"] + " " + ln["bemerkung"])
                                   if m.group(0) in parts and m.group(0) not in nodes},
                                  key=lambda k: (k[0], int(re.sub(r"\D", "", k) or 0)))
        ln.update(kind_of(ln))
        ausf_aufgeloest = ln.pop("ausf_aufgeloest")
        ln["kanten"] = []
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
                                               "strom": None, "hochstrom": False})
                    if ln["wire"] and (not e["wire"] or ln["wire"] > e["wire"]):
                        e["wire"] = ln["wire"]
                    if ln["strom"] is not None and (e["strom"] is None or ln["strom"] > e["strom"]):
                        e["strom"] = ln["strom"]
                        e["hochstrom"] = ln["hochstrom"]
                    if ln["nr"] not in e["lines"]:
                        e["lines"].append(ln["nr"])
                    ln["kanten"].append(f"{a[0]}–{b[0]}")
        if not ln["bauteile"]:
            warnings.append(f"{ln['nr']}: kein Bauteil erkannt ({ln['von']} → {ln['nach']})")
        if ln["kind"] != "signal" and re.search(r"Draht|mm²", ausf_aufgeloest) and ln["strom"] is None:
            warnings.append(f"{ln['nr']}: Leistungsleitung ohne Strom in „Signal / Strom“ "
                            f"(nötig für die Markierung „nicht übers Steckbrett“)")

    # ---- Kabel nach außen ----
    # 1. Abgeleitet: jede Verbindung von einem Anschluss X… zu einem Teil außerhalb der Platine
    #    (im Layout "extern" oder "am_kabel").
    # 2. Aus dem Layout: Kabel, die in der Tabelle keine eigene Leitung haben (z. B. X4 → Matrix),
    #    und Beschriftungen.
    edge_list = []
    for i, e in enumerate(edges.values()):
        e["id"] = f"e{i}"
        edge_list.append(e)
    pairs = {frozenset((e["a"], e["b"])) for e in edge_list}
    aussen = {nid for nid, n in nodes.items() if n.get("extern") or n.get("am_kabel")}
    is_conn = lambda nid: re.fullmatch(r"X\d+", nid) is not None
    lines_of = {}
    for e in edge_list:
        a, b = e["a"], e["b"]
        if (is_conn(a) and b in aussen) or (is_conn(b) and a in aussen):
            x, other = (a, b) if is_conn(a) else (b, a)
            lines_of.setdefault((x, other), set()).update(e["lines"])
    from_layout = {frozenset((c["from"], c["to"])): c for c in layout["cables"]}
    cables = []
    k = 0
    for c in layout["cables"]:
        doppelt = frozenset((c["from"], c["to"])) in pairs
        cab = dict(c, kind="cable", doppelt=doppelt, quelle="layout")
        if not doppelt:
            cab["id"] = f"c{k}"
            k += 1
        cables.append(cab)
    for (x, other), nrs in sorted(lines_of.items(), key=lambda kv: (int(kv[0][0][1:]), kv[0][1])):
        if frozenset((x, other)) in from_layout:
            continue
        nrs = sorted(nrs)
        st = stecker.get(x)
        direkt = any(re.search(rf"\b{x}\b", by_nr[n]["von"] + " " + by_nr[n]["nach"]) for n in nrs)
        if st and direkt:
            label = f"{st['zu']}, {st['pole']}-polig. Erstaufbau: {st['erstaufbau']}. Endausbau: {st['endausbau']}"
        else:
            label = by_nr[nrs[0]]["ausfuehrung"]
        ps = [by_nr[n]["prio"] for n in nrs if by_nr[n]["prio"].isdigit()]
        cables.append({"from": x, "to": other, "label": label, "prio": min(ps) if ps else "",
                       "kind": "cable", "doppelt": True, "quelle": "tabelle", "leitungen": nrs})
    # Strom eines Kabels: größter Strom an seinem Anschluss X…
    for c in cables:
        x = c["from"] if is_conn(c["from"]) else c["to"]
        ss = [e["strom"] for e in edge_list if x in (e["a"], e["b"]) and e["strom"] is not None]
        c["strom"] = max(ss) if ss else None
        c["hochstrom"] = c["strom"] is not None and c["strom"] >= STECKBRETT_A
    have = {c["from"] for c in cables} | {c["to"] for c in cables}
    for x in stecker:
        if x not in have:
            warnings.append(f"{x} steht im Abschnitt „Stecker“, hat im Plan aber kein Kabel nach außen")

    # ---- Eckige Leitungsführung ----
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
                for c in cables if not c["doppelt"]]
    for e in edge_list:
        e["versorgung"] = is_supply(e)
    t0 = time.time()
    r_all = route.route_all(nodes, routable, layout["canvas"], skip=set(), zones=layout["zones"])
    r_flag = route.route_all(nodes, routable, layout["canvas"], skip={e["id"] for e in edge_list if e["versorgung"]}, zones=layout["zones"])
    for e in edge_list:
        e["weg"] = r_all.get(e["id"])
        e["weg_fahnen"] = r_flag.get(e["id"])
    for c in cables:
        if not c["doppelt"]:
            c["weg"] = r_all.get(c["id"])
            c["weg_fahnen"] = r_flag.get(c["id"])
    unrouted = [e["id"] for e in routable if e["id"] not in r_all]
    if unrouted:
        warnings.append(f"Für {len(unrouted)} Verbindungen fand sich kein eckiger Weg (Layout zu eng?)")
    print(f"Leitungsführung: {time.time() - t0:.1f} s")

    # ---- Prüfungen ----
    nrs = [l["nr"] for l in lines_out]
    for nr in {n for n in nrs if nrs.count(n) > 1}:
        warnings.append(f"Leitung {nr} steht mehrfach in der Tabelle")
    known_nrs = set(nrs)
    for r in esp_pin_rows + mcp_pin_rows:
        for nr in re.findall(r"\b[A-G]\d{2}\b", r["nr"]):
            if nr not in known_nrs:
                warnings.append(f"Pinbelegung {r['pin']} verweist auf {nr}, die Leitung gibt es nicht")
    all_text = "\n".join(l["von"] + " " + l["nach"] + " " + l["bemerkung"] + " " + l["signal"] for l in lines_out)
    all_text = expand_ranges(all_text)
    mentioned = {m.group(0) for m in ANY_REF.finditer(all_text)}
    for k, p in parts.items():
        if k == "_ohne" or k.startswith("W"):
            continue
        if k not in mentioned and k not in nodes:
            warnings.append(f"{k} ({p['bauteil']}) steht in der Bauteilliste, aber in keiner Leitung")
    for k in mentioned:
        if k not in parts and k not in nodes and not k.startswith("W"):
            warnings.append(f"{k} kommt in einer Leitung vor, fehlt aber in den Bauteillisten")
    # doppelt belegte Pins in den Pinlisten
    seen = {}
    for r in esp_pin_rows:
        for g in re.findall(r"GPIO\d+", r["name"]):
            if g in seen:
                warnings.append(f"{g} steht zweimal in der Pinbelegung des ESP32")
            seen[g] = r["pin"]
    # Bauteile im Layout ohne jede Verbindung
    connected = {e["a"] for e in edges.values()} | {e["b"] for e in edges.values()} | \
                {c["from"] for c in cables} | {c["to"] for c in cables}
    for nid in nodes:
        if nid not in connected:
            warnings.append(f"{nid} ({nodes[nid]['label']}) hat im Plan keine Verbindung")

    # Kleinteile pro Bauteil
    for nid, n in nodes.items():
        n["eigene"] = sorted([k for k, o in owners.items() if o == nid])
        n["leitungen"] = [l["nr"] for l in lines_out if nid in l["bauteile"]]
        n["leitungen"] += [f"Kabel {c['from']}–{c['to']}" for c in cables if nid in (c["from"], c["to"])]
        n["hochstrom"] = [l["nr"] for l in lines_out if nid in l["bauteile"] and l["hochstrom"]]
        if not n.get("prio"):
            ps = [l["prio"] for l in lines_out if nid in l["bauteile"] and l["prio"].isdigit()]
            n["prio"] = min(ps) if ps else ""

    warnings = sorted(set(warnings))
    data = {
        "erzeugt": date.today().isoformat(),
        "quelle": "hardware_design/connection_table.md",
        "stand_tabelle": stand,
        "baugruppen": groups,
        "prioritaeten": prio_names,
        "netze": nets,
        "zonen": layout["zones"],
        "raster": route.G,
        "canvas": layout["canvas"],
        "bauteile": nodes,
        "kleinteile": {k: v for k, v in parts.items() if k != "_ohne" and k not in nodes},
        "sonstige_teile": parts.get("_ohne", []),
        "leitungen": lines_out,
        "kanten": edge_list,
        "kabel": cables,
        "pins": {"U4": esp_pin_rows, "U5": mcp_pin_rows, "U2": tiny_pin_rows},
        "hinweise": warnings,
    }
    OUT_JSON.write_text(json.dumps(data, ensure_ascii=False, indent=1), encoding="utf-8")
    html = TEMPLATE.read_text(encoding="utf-8").replace(
        "/*__DATA__*/null", json.dumps(data, ensure_ascii=False).replace("</", "<\\/"))
    OUT_HTML.write_text(html, encoding="utf-8")

    print(f"{len(lines_out)} Leitungen, {len(nodes)} Bauteile im Plan, {len(edges)} Verbindungen, "
          f"{len(parts)} Kennzeichen in den Bauteillisten")
    if warnings:
        print(f"{len(warnings)} Hinweise:")
        for w in warnings:
            print("  -", w)
    if check and warnings:
        sys.exit(1)


if __name__ == "__main__":
    main()
