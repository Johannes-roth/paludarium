#!/usr/bin/env python3
"""Check the layout of a perfboard and write its interactive plan.

Reads footprints.json (perfboard and part types), board_<x>.json (parts, nets
and layout of one board) and the connection table, then
  1. places every part on the hole grid,
  2. computes which holes are connected (strips and rails of the perfboard,
     minus the cuts, plus the wires),
  3. checks that exactly the nets of board_<x>.json come out: every pin of a
     net connected to the others, no two nets touching, no hole used twice, no
     two bodies on top of each other, enough free mounting holes,
  4. compares the parts with the section "Boards" of the connection table and
     the nets with the pins it names,
     (a variant of a board is a board_<x>_<name>.json with “extends”),
  5. writes board_<x>.html from template.html (one file with all variants,
     works offline).

Usage (from the root of the repository):
  python3 hardware_design/board_layout/build.py          # all boards
  python3 hardware_design/board_layout/build.py --check  # exit 1 on errors
How it works and how to change a layout: README.md in this folder.
"""
import copy
import json
import math
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent.parent
TABLE = ROOT / "hardware_design" / "connection_table.md"
NETLIST = ROOT / "hardware_design" / "assembly_plan" / "connections.json"

PITCH = 2.54
WIRE_MIN_MM2_SIGNAL = 0.14   # every signal on board C carries a few mA
WIRE_MIN_MM2_SUPPLY = 0.25   # +5V, +3V3 and GND: up to approx. 0.6 A (X31)
FREE_COLUMNS = 2             # between two lying JST headers on the same edge, to get hold of the plug
WIRES_PER_HOLE = 3           # strands of 0.14 mm² that fit into a hole of 1 mm, more only as a note
TOL = 0.05                   # mm, bodies that only touch do not overlap


# ---------------------------------------------------------------- geometry
def rot_pt(x, y, rot):
    """Rotate a point clockwise on the screen (y points down)."""
    r = rot % 360
    if r == 0:
        return x, y
    if r == 90:
        return -y, x
    if r == 180:
        return -x, -y
    if r == 270:
        return y, -x
    a = math.radians(r)
    return x * math.cos(a) - y * math.sin(a), x * math.sin(a) + y * math.cos(a)


def rect_poly(x, y, w, h):
    return [(x, y), (x + w, y), (x + w, y + h), (x, y + h)]


def poly_overlap(p, q):
    """Separating axis test for two convex polygons, True if they overlap by more than TOL."""
    for poly in (p, q):
        n = len(poly)
        for i in range(n):
            x1, y1 = poly[i]
            x2, y2 = poly[(i + 1) % n]
            ax, ay = y1 - y2, x2 - x1
            ln = math.hypot(ax, ay) or 1
            ax, ay = ax / ln, ay / ln
            pa = [px * ax + py * ay for px, py in p]
            qa = [px * ax + py * ay for px, py in q]
            if max(pa) <= min(qa) + TOL or max(qa) <= min(pa) + TOL:
                return False
    return True


def point_in_poly(pt, poly, margin=0.0):
    """True if the point lies inside the convex polygon, at least `margin` from its edges (margin < 0 grows it)."""
    x, y = pt
    n = len(poly)
    sign = 0
    for i in range(n):
        x1, y1 = poly[i]
        x2, y2 = poly[(i + 1) % n]
        cross = (x2 - x1) * (y - y1) - (y2 - y1) * (x - x1)
        ln = math.hypot(x2 - x1, y2 - y1) or 1
        d = cross / ln
        s = 1 if d > 0 else -1
        if sign == 0:
            sign = s
        if d * sign < margin:
            return False
    return True


def dist_pt_poly(pt, poly):
    """Distance from a point to a convex polygon (0 inside)."""
    if point_in_poly(pt, poly):
        return 0.0
    best = 1e9
    n = len(poly)
    for i in range(n):
        (x1, y1), (x2, y2) = poly[i], poly[(i + 1) % n]
        dx, dy = x2 - x1, y2 - y1
        t = max(0, min(1, ((pt[0] - x1) * dx + (pt[1] - y1) * dy) / ((dx * dx + dy * dy) or 1)))
        best = min(best, math.hypot(pt[0] - x1 - t * dx, pt[1] - y1 - t * dy))
    return best


# ---------------------------------------------------------------- perfboard
class Perfboard:
    def __init__(self, spec):
        self.spec = spec
        self.rows = spec["rows"]
        self.cols = spec["columns"]
        self.rails = spec["rails"]
        self.holes = {}
        for r, gy in self.rows.items():
            for c in range(1, self.cols + 1):
                self.holes[f"{r}{c}"] = ((c - 1) * PITCH, gy * PITCH)
        for e in spec.get("extra_holes", []):
            self.holes[e["id"]] = (e["x"], e["y"])
        self.by_xy = {(round(x * 10), round(y * 10)): h for h, (x, y) in self.holes.items()}
        # default connections: pairs of neighboring holes joined by copper
        self.links = set()
        for strip in spec["strips"]:
            for c in range(1, self.cols + 1):
                for a, b in zip(strip, strip[1:]):
                    self.links.add(frozenset((f"{a}{c}", f"{b}{c}")))
        for r in self.rails:
            for c in range(1, self.cols):
                self.links.add(frozenset((f"{r}{c}", f"{r}{c + 1}")))
        for e in spec.get("extra_holes", []):
            if e.get("joins"):
                self.links.add(frozenset((e["id"], e["joins"])))

    def hole_at(self, x, y):
        """The hole at a position in mm (within 0.15 mm), or None."""
        for dx in (-1, 0, 1):
            for dy in (-1, 0, 1):
                h = self.by_xy.get((round(x * 10) + dx, round(y * 10) + dy))
                if h:
                    return h
        return None


def parse_hole(h):
    """Row and column of a grid hole, (None, None) for an extra hole such as a jumper pad."""
    m = re.fullmatch(r"([A-Z])(\d+)", h)
    if not m:
        return None, None
    return m.group(1), int(m.group(2))


# ---------------------------------------------------------------- parts
def two_lead_body(fp, kind, a, b, part):
    """Body of a resistor, diode or capacitor between the holes a and b (mm)."""
    (x1, y1), (x2, y2) = a, b
    dx, dy = x2 - x1, y2 - y1
    ln = math.hypot(dx, dy)
    ux, uy = (dx / ln, dy / ln) if ln else (1, 0)
    nx, ny = -uy, ux
    if kind in ("resistor", "diode") and ln > PITCH * 1.5:
        spec = fp["body_lying"]
        L, D = spec["l"], spec["d"]
        cx, cy = (x1 + x2) / 2, (y1 + y2) / 2
        pts = [(cx + sx * ux * L / 2 + sy * nx * D / 2, cy + sx * uy * L / 2 + sy * ny * D / 2)
               for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
        return {"poly": pts, "h3d": spec["h3d"], "lying": True, "len": L, "d": D}, ln
    if kind in ("resistor", "diode"):
        spec = fp.get("body_standing", {"d": 2.5, "h3d": 10.0})
        d = spec["d"]
        pts = [(x1 - d / 2, y1 - d / 2), (x1 + d / 2, y1 - d / 2), (x1 + d / 2, y1 + d / 2), (x1 - d / 2, y1 + d / 2)]
        return {"poly": pts, "h3d": spec["h3d"], "lying": False, "d": d}, ln
    # capacitor: block between the leads, the long side along them
    body = fp["body"][0]
    L, T = body["w"], body["h"]
    cx, cy = (x1 + x2) / 2, (y1 + y2) / 2
    pts = [(cx + sx * ux * L / 2 + sy * nx * T / 2, cy + sx * uy * L / 2 + sy * ny * T / 2)
           for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    return {"poly": pts, "h3d": body["h3d"], "lying": False}, ln


def holes_under_leads(pins, kind, pb):
    """Holes between the two leads of a lying part: its bare wire runs close above them."""
    if kind not in ("resistor", "diode") or len(pins) != 2:
        return []
    (x1, y1), (x2, y2) = (pb.holes[h] for h in pins.values())
    n = round(math.hypot(x2 - x1, y2 - y1) / PITCH)
    between = (pb.hole_at(x1 + (x2 - x1) * k / n, y1 + (y2 - y1) * k / n) for k in range(1, n))
    return [h for h in between if h]


def build_part(ref, part, place, fps, pb, errors):
    """Pins (name → hole) and bodies (polygons in mm) of one placed part."""
    fp = fps[part["fp"] if part["fp"] != "jst_xh" else ("jst_xh_" + place.get("style", "side"))]
    kind = fp["kind"]
    pins, bodies = {}, []

    if "pins" in place:          # parts with two leads (and the pad): holes given directly
        for name, h in place["pins"].items():
            if h not in pb.holes:
                errors.append(f"{ref}: pin {name} on {h}, which is not a hole")
                continue
            pins[name] = h
        if kind in ("resistor", "diode", "capacitor") and len(pins) == 2:
            a, b = (pb.holes[h] for h in pins.values())
            body, ln = two_lead_body(fp, kind, a, b, part)
            names = list(pins)
            first = pins[names[0]]
            body.update({"z": 0, "role": kind, "label": ref})
            bodies.append(body)
            if kind == "capacitor" and abs(ln - PITCH) > 0.01:
                errors.append(f"{ref}: the leads of this capacitor are 2.5 mm apart, its holes {ln:.2f} mm")
            if kind in ("resistor", "diode") and body["lying"]:
                need = body["len"] + 1.3
                if ln + 0.01 < need:
                    errors.append(f"{ref}: lying over {ln:.2f} mm, the body needs at least {need:.1f} mm")
            if kind in ("resistor", "diode") and not body["lying"] and abs(ln - PITCH) > 0.01:
                errors.append(f"{ref}: standing parts need two neighboring holes ({first})")
        return pins, bodies, kind

    at = place.get("at")
    if at not in pb.holes:
        errors.append(f"{ref}: anchor {at} is not a hole")
        return pins, bodies, kind
    rot = place.get("rot", 0)
    ax, ay = pb.holes[at]

    def put(name, dx, dy):
        rx, ry = rot_pt(dx, dy, rot)
        h = pb.hole_at(ax + rx * PITCH, ay + ry * PITCH)
        if h is None:
            errors.append(f"{ref}: pin {name} lands outside the holes (rot {rot})")
        else:
            pins[name] = h

    def add_body(b):
        pts = [rot_pt(px, py, rot) for px, py in rect_poly(b["x"], b["y"], b["w"], b["h"])]
        out = dict(b)
        out["poly"] = [(ax + px, ay + py) for px, py in pts]
        bodies.append(out)

    fpname = part["fp"]
    if fpname == "devkitc_s3_clone":
        for k in range(1, 23):
            put(f"J3-{k}", k - 1, 0)
            put(f"J1-{k}", k - 1, 10)
        for b in fp["body"]:
            add_body(b)
    elif fpname == "dip28_socket":
        for k in range(1, 15):
            put(str(k), k - 1, 0)
        for k in range(15, 29):
            put(str(k), 28 - k, -3)
        for b in fp["body"]:
            add_body(b)
    elif fpname == "rtc_5188_1x8":
        for k, nm in enumerate(fp["pin_names"]):
            put(nm, k, 0)
        for b in fp["body"]:
            add_body(b)
    elif fpname == "jst_xh":
        n = part["n"]
        side = place.get("style", "side") == "side"
        # Pin 1 sits at the right end when the opening of a right-angle header faces up (−y), as in the
        # KiCad footprint S…B-XH-A turned by 180°. The straight header: pin 1 at the left, the wide side +y.
        sgn = -1 if side else 1
        for k in range(1, n + 1):
            put(str(k), sgn * (k - 1), 0)
        w = (n - 1) * 2.5 + 4.9
        cx = sgn * (n - 1) * PITCH / 2
        if side:
            add_body({"shape": "rect", "x": cx - w / 2, "y": -9.2, "w": w, "h": 11.5, "z": 0, "h3d": 7.0,
                      "role": "jst_side", "label": ref})
        else:
            add_body({"shape": "rect", "x": cx - w / 2, "y": -2.35, "w": w, "h": 5.75, "z": 0, "h3d": 9.8,
                      "role": "jst_top", "label": ref})
    elif fpname == "to92":
        names = fp["pin_names"][part["value"]]
        for k, nm in enumerate(names):
            put(nm, k, 0)
        for b in fp["body"]:
            add_body(b)
    else:
        errors.append(f"{ref}: footprint {fpname} cannot be placed with “at”")
    for b in bodies:
        b.setdefault("label", ref)
    return pins, bodies, kind


# ---------------------------------------------------------------- connection table
def table_parts_of_board(board):
    """Designators in the column “Parts” of the board in the section “Boards” of the connection table."""
    text = TABLE.read_text(encoding="utf-8")
    for line in text.splitlines():
        cells = [c.strip() for c in line.strip().strip("|").split("|")]
        if len(cells) == 4 and cells[0] == board and cells[1] and cells[1][0].isupper():
            refs = set()
            for tok in re.split(r",\s*", cells[3]):
                m = re.fullmatch(r"([A-Z]+)(\d+)[–-]([A-Z]+)?(\d+)", tok)
                if m:
                    for i in range(int(m.group(2)), int(m.group(4)) + 1):
                        refs.add(f"{m.group(1)}{i}")
                elif re.fullmatch(r"[A-Z]+\d+", tok):
                    refs.add(tok)
            return refs
    return None


def compare_with_table(spec, net_json, pin_net):
    """The nets of the board file against the connection table (over connections.json), as far as the table names pins:
    the lines between ESP32, MCP23017 and the board connectors, and the rows in the pin tables of ESP32 and MCP23017, without the GND pins and +3V3 on X27.
    The table gives no pin numbers for the sensor headers, the RTC and the small parts: their nets are written by hand."""
    parts, errors = spec["parts"], []
    through = {}                  # two-lead parts of the board: net → (part, net behind it)
    for ref, part in parts.items():
        if part["fp"].startswith(("r_", "d_")):
            nets = [n for p, n in pin_net.items() if p.split(".")[0] == ref]
            if len(nets) == 2:
                through.setdefault(nets[0], []).append((ref, nets[1]))
                through.setdefault(nets[1], []).append((ref, nets[0]))
    small = {c["no"]: set(c["small_parts"]) for c in net_json["connections"]}

    def on_board(name):
        ref, _, board = name.partition("@")
        return ref if ref in parts and board in ("", spec["board"]) else None

    for line in net_json["links"]:
        r1, r2 = on_board(line["from"]), on_board(line["to"])
        if not (r1 and r2 and line["from_pin"] and line["to_pin"]):
            continue
        p1, p2 = f"{r1}.{line['from_pin']}", f"{r2}.{line['to_pin']}"
        n1, n2 = pin_net.get(p1), pin_net.get(p2)
        allowed = set().union(*(small.get(no, set()) for no in line["connections"]))
        reached, todo = {n1}, [n1]
        while todo and n1:
            for ref, behind in through.get(todo.pop(), []):
                if ref in allowed and behind not in reached:
                    reached.add(behind)
                    todo.append(behind)
        if not n1 or n2 not in reached:
            errors.append(f"connection table, {', '.join(line['connections'])}: {p1} goes to {p2}, here {p1} is in the net {n1}, {p2} in {n2}")
    for ref, table in net_json["pins"].items():
        if ref not in parts:
            continue
        for row in table:
            numbers = set(re.findall(r"[A-Z]\d+", row.get("no") or ""))
            for pin in re.split(r",\s*", row["pin"]):
                net = pin_net.get(f"{ref}.{pin}")
                if net and numbers and not numbers & set(spec["nets"][net].get("rows", [])):
                    errors.append(f"connection table, pins of {ref}: pin {pin} belongs to {', '.join(sorted(numbers))}, here it is in the net {net} ({', '.join(spec['nets'][net].get('rows', []))})")
    return errors


def dump_board(b):
    """Write a board file with one line per part, net, placement, cut and wire."""
    out = ["{"]
    keys = list(b.keys())
    for i, k in enumerate(keys):
        v, comma = b[k], "," if i < len(keys) - 1 else ""
        if k in ("parts", "nets"):
            items = list(v.items())
            out.append(f' "{k}": {{')
            out += [f"  {json.dumps(kk)}: {json.dumps(vv, ensure_ascii=False)}" + ("," if j < len(items) - 1 else "")
                    for j, (kk, vv) in enumerate(items)]
            out.append(" }" + comma)
        elif k == "layout":
            out.append(' "layout": {')
            lk = list(v.keys())
            for li, sk in enumerate(lk):
                sv, lc = v[sk], "," if li < len(lk) - 1 else ""
                if sk == "place":
                    items = list(sv.items())
                    out.append('  "place": {')
                    out += [f"   {json.dumps(kk)}: {json.dumps(vv, ensure_ascii=False)}" + ("," if j < len(items) - 1 else "")
                            for j, (kk, vv) in enumerate(items)]
                    out.append("  }" + lc)
                elif isinstance(sv, list) and sk in ("cuts", "wires"):
                    out.append(f'  "{sk}": [')
                    out += ["   " + json.dumps(c, ensure_ascii=False) + ("," if j < len(sv) - 1 else "") for j, c in enumerate(sv)]
                    out.append("  ]" + lc)
                else:
                    out.append(f"  {json.dumps(sk)}: {json.dumps(sv, ensure_ascii=False)}" + lc)
            out.append(" }" + comma)
        else:
            out.append(f" {json.dumps(k)}: {json.dumps(v, ensure_ascii=False)}" + comma)
    out.append("}")
    return "\n".join(out) + "\n"


def load_board(board_file):
    """A board file. A variant names its board in “extends” and holds only what differs (layout, title, findings)."""
    spec = json.loads(board_file.read_text(encoding="utf-8"))
    if "extends" in spec:
        spec = {**json.loads((HERE / spec["extends"]).read_text(encoding="utf-8")), **spec}
    return spec


# ---------------------------------------------------------------- main
def build(board_file, fps, net_json, check):
    spec = load_board(board_file)
    pb_spec = copy.deepcopy(fps["boards"][spec["perfboard"]])   # gets the mounting holes of this layout
    pb = Perfboard(pb_spec)
    errors, notes = [], []
    parts, layout = spec["parts"], spec["layout"]

    # ---- place the parts
    placed = {}
    used = {}                     # hole → what uses it
    for ref, part in parts.items():
        place = layout["place"].get(ref)
        if place is None:
            errors.append(f"{ref}: not placed")
            continue
        pins, bodies, kind = build_part(ref, part, place, fps["footprints"], pb, errors)
        placed[ref] = {"pins": pins, "bodies": bodies, "kind": kind, "place": place}
        for name, h in pins.items():
            if h in used:
                errors.append(f"{h}: used twice ({used[h]} and {ref}.{name})")
            used[h] = f"{ref}.{name}"

    # ---- cuts
    links = set(pb.links)
    cut_list = []
    for cut in layout.get("cuts", []):
        pairs = []
        if "between" in cut:
            r1, r2 = cut["between"]
            lo, hi = cut["cols"]
            pairs = [(f"{r1}{c}", f"{r2}{c}") for c in range(lo, hi + 1)]
        elif "rail" in cut:
            c = cut["after_col"]
            pairs = [(f"{cut['rail']}{c}", f"{cut['rail']}{c + 1}")]
        for a, b in pairs:
            key = frozenset((a, b))
            if key not in pb.links:
                errors.append(f"cut {a}|{b}: there is no copper between these holes")
            elif key not in links:
                errors.append(f"cut {a}|{b}: cut twice")
            else:
                links.discard(key)
                cut_list.append({"a": a, "b": b, "group": cut.get("id", "")})

    # ---- wires: several may share a hole, the hole of a pin only if it must be
    wires = []
    wire_holes = {}
    for i, w in enumerate(layout.get("wires", [])):
        wid = w.get("id", f"W{i + 1}")
        for end in ("a", "b"):
            h = w[end]
            if h not in pb.holes:
                errors.append(f"{wid}: {h} is not a hole")
                continue
            wire_holes.setdefault(h, []).append(wid)
        if w["a"] in pb.holes and w["b"] in pb.holes:
            links.add(frozenset((w["a"], w["b"])))
            (x1, y1), (x2, y2) = pb.holes[w["a"]], pb.holes[w["b"]]
            wires.append({"side": "bottom", **w, "id": wid, "len_mm": round(math.hypot(x2 - x1, y2 - y1), 1)})
    for h, ids in wire_holes.items():
        if h in used:
            notes.append(f"{h}: {', '.join(ids)} share the hole with the pin {used[h]}")
        elif len(ids) > WIRES_PER_HOLE:
            notes.append(f"{h}: {len(ids)} wires in one hole ({', '.join(ids)})")
        if h not in used:
            used[h] = "wire " + ", ".join(ids)

    # ---- union find
    parent = {h: h for h in pb.holes}

    def find(h):
        while parent[h] != h:
            parent[h] = parent[parent[h]]
            h = parent[h]
        return h

    for key in links:
        a, b = tuple(key)
        ra, rb = find(a), find(b)
        if ra != rb:
            parent[ra] = rb
    groups = {}
    for h in pb.holes:
        groups.setdefault(find(h), []).append(h)

    # ---- nets
    pin_net = {}
    for net, nd in spec["nets"].items():
        for p in nd["pins"]:
            if p in pin_net:
                errors.append(f"{p}: in two nets ({pin_net[p]}, {net})")
            pin_net[p] = net
        for p in nd.get("optional", []):
            pin_net[p] = net
    for p in spec.get("unconnected", []):
        if p in pin_net:
            errors.append(f"{p}: in a net and in “unconnected”")
        pin_net[p] = None
    pin_hole = {}
    for ref, pl in placed.items():
        for name, h in pl["pins"].items():
            pin = f"{ref}.{name}"
            pin_hole[pin] = h
            if pin not in pin_net:
                errors.append(f"{pin}: neither in a net nor in “unconnected”")
    for p in pin_net:
        ref = p.split(".")[0]
        if ref in placed and p not in pin_hole:
            errors.append(f"{p}: in the nets, but the part has no such pin")

    group_pins = {}
    for pin, h in pin_hole.items():
        group_pins.setdefault(find(h), []).append(pin)
    hole_net = {}
    for g, pins_in in group_pins.items():
        nets_in = {pin_net.get(p) for p in pins_in if pin_net.get(p)}
        nc_in = [p for p in pins_in if pin_net.get(p, "?") is None]
        if len(nets_in) > 1:
            errors.append("short: " + " / ".join(f"{n} ({', '.join(sorted(p for p in pins_in if pin_net.get(p) == n))})"
                                                for n in sorted(nets_in)))
        if nc_in and (nets_in or len(pins_in) > 1):
            errors.append(f"unconnected pin {', '.join(nc_in)} touches {', '.join(sorted(set(pins_in) - set(nc_in)))}")
        if len(nets_in) == 1:
            n = next(iter(nets_in))
            for h in groups[g]:
                hole_net[h] = n
    for net, nd in spec["nets"].items():
        gs = {find(pin_hole[p]) for p in nd["pins"] if p in pin_hole}
        if len(gs) > 1:
            parts_of = []
            for g in gs:
                parts_of.append(", ".join(sorted(p for p in group_pins[g] if pin_net.get(p) == net)))
            errors.append(f"open: {net} falls apart into {len(gs)} pieces: " + " | ".join(parts_of))
    for w in wires:
        w["net"] = hole_net.get(w["a"]) or hole_net.get(w["b"])
        if w.get("net") is None:
            notes.append(f"wire {w['id']} ({w['a']}–{w['b']}) joins no net")

    # ---- covered holes and overlaps
    flat = []                     # (ref, body)
    for ref, pl in placed.items():
        for b in pl["bodies"]:
            flat.append((ref, b))
    for h, (x, y) in pb.holes.items():
        if h not in used:
            continue
        who = used[h]
        for ref, b in flat:
            if b.get("z", 0) > 0 or b.get("role") == "socket":
                continue
            if who.startswith(ref + "."):
                continue
            if point_in_poly((x, y), b["poly"], margin=0.0):
                errors.append(f"{h} ({who}) lies under the body of {ref}")
    for ref, pl in placed.items():
        for h in holes_under_leads(pl["pins"], pl["kind"], pb):
            if h in used and not any(point_in_poly(pb.holes[h], b["poly"]) for b in pl["bodies"]):
                errors.append(f"{h} ({used[h]}) lies under the bare lead of {ref}")
    for i in range(len(flat)):
        r1, b1 = flat[i]
        for j in range(i + 1, len(flat)):
            r2, b2 = flat[j]
            if r1 == r2:
                continue
            z1, z2 = b1.get("z", 0), b2.get("z", 0)
            if not poly_overlap(b1["poly"], b2["poly"]):
                continue
            if z1 == 0 and z2 == 0:
                errors.append(f"{r1} and {r2} sit on top of each other")
            else:
                low, high = (b1, b2) if z1 < z2 else (b2, b1)
                lr = r1 if low is b1 else r2
                hr = r2 if low is b1 else r1
                if low.get("h3d", 0) + low.get("z", 0) > high["z"] - 0.5:
                    errors.append(f"{lr} ({low.get('h3d')} mm high) does not fit under {hr} ({high['z']} mm above the board)")
                else:
                    notes.append(f"{lr} sits under {hr}: solder it before {hr} is plugged in")
    under = []
    for w in wires:
        for end in ("a", "b"):
            x, y = pb.holes[w[end]]
            for ref, b in flat:
                if b.get("z", 0) > 0 and b.get("role") == "module" and point_in_poly((x, y), b["poly"]):
                    under.append(w["id"])
                    w.setdefault("under", []).append(ref)
                    break

    # ---- room to get hold of the plugs
    edges = {}
    for ref, pl in placed.items():
        if parts[ref]["fp"] == "jst_xh" and pl["place"].get("style", "side") == "side":
            spots = [parse_hole(h) for h in pl["pins"].values()]
            if spots[0][0]:
                edges.setdefault(spots[0][0], []).append((min(c for _, c in spots), max(c for _, c in spots), ref))
    for row in edges.values():
        row.sort()
        for (_, end, r1), (start, _, r2) in zip(row, row[1:]):
            if start - end - 1 < FREE_COLUMNS:
                errors.append(f"{r1} and {r2}: {start - end - 1} free columns between them, {FREE_COLUMNS} wanted to get hold of the plug")

    # ---- mounting holes
    free_mh = []
    for mh in pb_spec["mounting_holes"]:
        blocked = []
        for ref, b in flat:
            if b.get("z", 0) > 0 and b.get("role") not in ("socket",):
                continue
            if dist_pt_poly((mh["x"], mh["y"]), b["poly"]) < mh["keepout_r"]:
                blocked.append(ref)
        for h, who in used.items():
            x, y = pb.holes[h]
            if math.hypot(x - mh["x"], y - mh["y"]) < mh["keepout_r"] + 0.5:
                blocked.append(who)
        after = sorted({ref for ref, b in flat if b.get("z", 0) > 0 and b.get("role") == "module"
                        and dist_pt_poly((mh["x"], mh["y"]), b["poly"]) < mh["keepout_r"]})
        mh_out = {**mh, "blocked_by": sorted(set(blocked)), "after": after}
        if not blocked:
            free_mh.append(mh["id"])
        mh_out["free"] = not blocked
        mh.update(mh_out)
    if len(free_mh) < spec.get("min_free_mounting_holes", 3):
        errors.append(f"only {len(free_mh)} mounting holes free ({', '.join(free_mh)}), at least 3 wanted")

    # ---- connection table
    table_refs = table_parts_of_board(spec["board"])
    if table_refs is None:
        errors.append(f"board {spec['board']} not found in the section “Boards” of the connection table")
    else:
        conn = {x for x, v in net_json["board_connectors"].items() if spec["board"] in v["between"]}
        mine = set()
        for ref, part in parts.items():
            if part.get("not_in_table"):
                continue
            mine.add(ref)
            mine.update(part.get("alias", []))
        missing = (table_refs | conn) - mine
        extra = mine - table_refs - conn
        if missing:
            errors.append("in the connection table on this board, missing here: " + ", ".join(sorted(missing)))
        if extra:
            errors.append("here, but not on this board in the connection table: " + ", ".join(sorted(extra)))
    rows = {c["no"] for c in net_json["connections"]}
    for net, nd in spec["nets"].items():
        for r in nd.get("rows", []):
            if r not in rows:
                errors.append(f"{net}: row {r} does not exist in the connection table")

    errors += compare_with_table(spec, net_json, pin_net)

    # ---- output data for the page
    nets_out = {}
    for net, nd in spec["nets"].items():
        supply = net in ("GND", "+5V", "+3V3")
        nets_out[net] = {
            "what": nd.get("what", ""), "note": nd.get("note", ""), "rows": nd.get("rows", []), "pins": nd["pins"],
            "optional": nd.get("optional", []),
            "current_a": nd.get("current_a", 0.02),
            "trace_ok": nd.get("current_a", 0.02) <= 3.0,
            "wire_min_mm2": WIRE_MIN_MM2_SUPPLY if supply else WIRE_MIN_MM2_SIGNAL,
        }
    parts_out = {}
    for ref, part in parts.items():
        pl = placed.get(ref)
        if not pl:
            continue
        parts_out[ref] = {
            **part, "kind": pl["kind"], "pins": pl["pins"],
            "bodies": [{k: v for k, v in b.items() if k in ("poly", "z", "h3d", "role", "label", "lying", "notch")}
                       for b in pl["bodies"]],
            "place": pl["place"],
            "pin_nets": {n: pin_net.get(f"{ref}.{n}") for n in pl["pins"]},
        }
    total_wire = round(sum(w["len_mm"] for w in wires))
    data = {
        "board": spec["board"], "variant": spec.get("variant", ""), "title": spec["title"], "assumptions": spec.get("assumptions", []),
        "status": spec.get("status", ""), "findings": spec.get("findings", []),
        "perfboard": {**pb_spec, "holes": pb.holes},
        "default_links": sorted([sorted(k) for k in pb.links]),
        "parts": parts_out, "nets": nets_out, "hole_net": hole_net,
        "cuts": cut_list, "wires": wires, "used": used,
        "errors": errors, "notes": notes,
        "stats": {"wires": len(wires), "joints": len(used), "wire_mm": total_wire, "cuts": len(cut_list),
                  "wires_under_module": len(set(under)), "free_mounting_holes": free_mh,
                  "parts": len(parts_out),
                  "jst_side": sum(1 for p in parts_out.values() if p["fp"] == "jst_xh" and p["place"].get("style", "side") == "side"),
                  "jst_top": sum(1 for p in parts_out.values() if p["fp"] == "jst_xh" and p["place"].get("style") == "top")},
        "footprint_checks": {k: v.get("check", []) for k, v in fps["footprints"].items()},
        "board_checks": pb_spec.get("check", []),
        "sources": {k: v.get("source", "") for k, v in fps["footprints"].items()},
    }
    print(f"{board_file.name}: {len(parts_out)} parts, {len(wires)} wires ({total_wire} mm), {len(used)} solder joints, "
          f"{len(cut_list)} cuts, free mounting holes: {', '.join(free_mh) or 'none'}")
    for n in dict.fromkeys(notes):
        print("  note:", n)
    for e in errors:
        print("  ERROR:", e)
    return errors, data


def main():
    check = "--check" in sys.argv
    fps = json.loads((HERE / "footprints.json").read_text(encoding="utf-8"))
    net_json = json.loads(NETLIST.read_text(encoding="utf-8"))
    errors, pages = [], {}
    # a board first, then its variants: they share one page
    for f in sorted(HERE.glob("board_*.json"), key=lambda f: (len(f.name), f.name)):
        found, data = build(f, fps, net_json, check)
        errors += found
        pages.setdefault(json.loads(f.read_text(encoding="utf-8")).get("extends", f.name), []).append(data)
    tpl = (HERE / "template.html").read_text(encoding="utf-8")
    for name, layouts in pages.items():
        html = tpl.replace("/*__DATA__*/null", json.dumps(layouts, ensure_ascii=False, separators=(",", ":")))
        (HERE / name.replace(".json", ".html")).write_text(html, encoding="utf-8")
    if check and errors:
        sys.exit(1)


if __name__ == "__main__":
    main()
