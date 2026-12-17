#!/usr/bin/env python3
"""Draft help for board C: places the connectors, the small parts and the wires.

What it does (board C, README.md “How the layout was made”):
  1. The ESP32 (pins on rows H and A), the MCP23017 (rows F and E), the RTC (row C),
     X28 (on the copper of port A) and X31 (power jumper pads) are fixed below (FIXEDP).
  2. The other JST headers are placed along the two long edges by simulated annealing,
     each pin as close as possible to the pins it is joined with.
  3. Grooves H|I and B|C wherever a connector pin and a pin of an IC or module meet in one
     column with different nets (left out where they carry the same net: copper only).
  4. The small parts are placed one by one where they need the fewest wires (many orders
     are tried), every net piece keeps a free hole for its wire.
  5. The auto-wirer joins the pieces of every net (Prim, free strips as hubs).
The result is written into board_c.json (layout only) and checked with build.py.

Usage (from the root of the repository, takes a few minutes):
  python3 hardware_design/board_layout/autolayout.py [seed] [seconds]
"""
import json, math, random, sys, copy, io, contextlib, os, time, importlib.util
from pathlib import Path

BL = Path(__file__).resolve().parent
spec_b = importlib.util.spec_from_file_location("blb", BL / "build.py")
B = importlib.util.module_from_spec(spec_b); spec_b.loader.exec_module(B)
fps = json.loads((BL / "footprints.json").read_text())
BOARD_FILE = BL / "board_c.json"
board = json.loads(BOARD_FILE.read_text())
pb = B.Perfboard(fps["boards"]["eplzon_full"])
RAILS = {"X": "GND", "W": "GND", "Y": "+5V", "Z": "+3V3"}

# ------------------------------------------------------------------ auto-wirer (Prim with free strips as hubs)
def autowire(board):
    placed, used, covered, under, find, group_net, flat, pin_net = state(board)
    gf = group_free(find, used, covered, under)
    claimed = {g: set(ns) for g, ns in group_net.items()}
    wires, errors = [], []
    def gdist(g1, g2):
        best = None
        for (h1, x1, y1, c1) in gf.get(g1, []):
            for (h2, x2, y2, c2) in gf.get(g2, []):
                d = math.hypot(x1 - x2, y1 - y2) + c1 + c2
                if best is None or d < best[0]: best = (d, (h1, x1, y1, c1), (h2, x2, y2, c2))
        return best
    def take(g, f): gf[g].remove(f)
    nets = sorted(board["nets"], key=lambda n: (n in ("GND", "+3V3", "+5V"), n))
    for net in nets:
        terms = [g for g, ns in claimed.items() if net in ns]
        if len(terms) < 2: continue
        # start from the terminal with the most free holes
        terms.sort(key=lambda g: -len(gf.get(g, [])))
        tree = [terms[0]]; rest = set(terms[1:])
        while rest:
            best = None
            for t in rest:
                for g in tree:
                    if not gf.get(g) or not gf.get(t): continue
                    d = gdist(t, g)
                    if d and (best is None or d[0] < best[0]): best = (d[0], t, g, d, None)
            # via a hub: a free strip with at least 3 free holes near t, if t has a hole and no tree group has room nearby
            for t in rest:
                if not gf.get(t): continue
                for hgrp, holes in gf.items():
                    if hgrp in claimed or len(holes) < 3: continue
                    d1 = gdist(t, hgrp)
                    if not d1 or d1[0] > 90: continue
                    for g in tree:
                        if not gf.get(g): continue
                        d2 = gdist(hgrp, g)
                        if not d2: continue
                        tot = d1[0] + d2[0] + 3.0
                        if best is None or tot < best[0]: best = (tot, t, g, d1, (hgrp, d2))
            if best is None:
                errors.append(f"cannot wire {net}: {len(rest)} pieces left"); break
            tot, t, g, d1, hub = best
            if hub is None:
                take(t, d1[1]); take(g, d1[2]); wires.append({"a": d1[1][0], "b": d1[2][0]})
            else:
                hgrp, d2 = hub
                take(t, d1[1]); take(hgrp, d1[2]); wires.append({"a": d1[1][0], "b": d1[2][0]})
                take(hgrp, d2[1]); take(g, d2[2]); wires.append({"a": d2[1][0], "b": d2[2][0]})
                claimed[hgrp] = {net}; tree.append(hgrp)
            tree.append(t); rest.discard(t)
    return wires, errors

# ------------------------------------------------------------------ auto-placement of the small parts
ROWG = fps["boards"]["eplzon_full"]["rows"]
GRID_ROW = {v: k for k, v in ROWG.items()}

def state(board, extra_wires=()):
    errors = []
    placed, used = {}, {}
    for ref, part in board["parts"].items():
        if ref not in board["layout"]["place"]: continue
        pins, bodies, kind = B.build_part(ref, part, board["layout"]["place"][ref], fps["footprints"], pb, errors)
        placed[ref] = (pins, bodies)
        for n, h in pins.items(): used[h] = f"{ref}.{n}"
    links = set(pb.links)
    for cut in board["layout"]["cuts"]:
        r1, r2 = cut["between"]
        for c in range(cut["cols"][0], cut["cols"][1] + 1):
            links.discard(frozenset((f"{r1}{c}", f"{r2}{c}")))
    for w in list(board["layout"]["wires"]) + list(extra_wires):
        links.add(frozenset((w["a"], w["b"]))); used[w["a"]] = "wire"; used[w["b"]] = "wire"
    parent = {h: h for h in pb.holes}
    def find(h):
        while parent[h] != h:
            parent[h] = parent[parent[h]]; h = parent[h]
        return h
    for k in links:
        a, b = tuple(k); ra, rb = find(a), find(b)
        if ra != rb: parent[ra] = rb
    flat = [(r, b) for r, (pins, bodies) in placed.items() for b in bodies]
    covered, under = set(), set()
    for h, (x, y) in pb.holes.items():
        for r, b in flat:
            if b.get("role") == "socket": continue
            if b.get("z", 0) == 0 and B.point_in_poly((x, y), b["poly"], margin=0.0):
                if not (used.get(h, "").startswith(r + ".")): covered.add(h)
            if b.get("z", 0) > 0 and b.get("role") == "module" and B.point_in_poly((x, y), b["poly"]): under.add(h)
    pin_net = {}
    for net, nd in board["nets"].items():
        for p in nd["pins"] + nd.get("optional", []): pin_net[p] = net
    for p in board.get("unconnected", []): pin_net[p] = "__NC__" + p
    group_net = {}
    for ref, (pins, bodies) in placed.items():
        for n, h in pins.items():
            net = pin_net.get(f"{ref}.{n}")
            if net: group_net.setdefault(find(h), set()).add(net)
    for r, n in RAILS.items():
        group_net.setdefault(find(f"{r}1"), set()).add(n)
    return placed, used, covered, under, find, group_net, flat, pin_net

def group_free(find, used, covered, under):
    gf = {}
    for h, (x, y) in pb.holes.items():
        if h in used or h in covered: continue
        gf.setdefault(find(h), []).append((h, x, y, 12.0 if h in under else 0.0))
    return gf


def blocks_wiring(bodies, pin_holes, used, covered, find, gf, group_net, net_groups, pin_nets):
    """True if the new bodies and pins would leave a net piece without a free hole for its wire."""
    newcov = set()
    for b in bodies:
        if b.get("z", 0) > 0: continue
        for h, (x, y) in pb.holes.items():
            if h not in used and h not in covered and B.point_in_poly((x, y), b["poly"], margin=0.0): newcov.add(h)
    taken = newcov | set(pin_holes)
    groups = {find(h) for h in taken}
    for g in groups:
        ns = set(group_net.get(g, set()))
        for h, n in zip(pin_holes, pin_nets):
            if find(h) == g and n: ns.add(n)
        if not ns: continue
        left = [f for f in gf.get(g, []) if f[0] not in taken]
        if left: continue
        for n in ns:
            others = [gg for gg in net_groups.get(n, []) if gg != g]
            if others: return True
    return False

def candidates(kind, ref):
    """Hole pairs (or triples) a part can sit on."""
    out = []
    if kind == "transistor":
        for h1, (x1, y1) in pb.holes.items():
            r1, c1 = B.parse_hole(h1)
            if r1 is None or r1 in pb.rails: continue
            out.append((h1, 0)); out.append((h1, 180))
        return out
    if kind == "pad":
        return [(h, None) for h in pb.holes if B.parse_hole(h)[0] not in pb.rails and B.parse_hole(h)[0] is not None]
    for h1, (x1, y1) in pb.holes.items():
        r1, c1 = B.parse_hole(h1)
        if r1 is None: continue
        gy1 = ROWG[r1]
        moves = []
        if kind in ("resistor", "diode"):
            moves += [(s, 0) for s in (3, 4, 5)] + [(1, 0), (0, 1)]
            moves += [(0, 3), (0, 4)]          # across a gap (F→E, J→X...)
        else:
            moves += [(1, 0), (0, 1)]
        for dc, dg in moves:
            c2, gy2 = c1 + dc, gy1 + dg
            if gy2 not in GRID_ROW or c2 < 1 or c2 > pb.cols: continue
            h2 = f"{GRID_ROW[gy2]}{c2}"
            if dg > 1 and kind not in ("resistor", "diode"): continue
            out.append((h1, h2)); out.append((h2, h1))
    return out

def autoplace(board, order):
    for ref in order:
        if ref in board["layout"]["place"]: continue
        part = board["parts"][ref]
        kind = fps["footprints"][part["fp"]]["kind"]
        if kind in ("transistor", "pad"):
            place_multi(board, ref, part, kind); continue
        names = ("A", "K") if kind == "diode" else ("1", "2")
        placed, used, covered, under, find, group_net, flat, pin_net = state(board)
        gf = group_free(find, used, covered, under)
        nets = [pin_net.get(f"{ref}.{n}") for n in names]
        # where each net already is
        net_groups = {}
        for g, ns in group_net.items():
            for n in ns: net_groups.setdefault(n, []).append(g)
        def cost_end(h, net):
            g = find(h)
            ns = group_net.get(g, set())
            if ns and net not in ns: return None
            if net in ns:
                left = len([f for f in gf.get(g, []) if f[0] != h])
                whole = len(net_groups.get(net, [])) <= 1
                if left == 0 and not whole: return None if True else 60.0
                return 0.0 if left >= 2 else 3.0
            # free group: distance to the nearest free hole of a group of the net
            if not [f for f in gf.get(g, []) if f[0] != h]: return None   # no hole left for the wire
            x, y = pb.holes[h]
            best = 1e9
            for g2 in net_groups.get(net, []):
                for (hh, xx, yy, c) in gf.get(g2, []):
                    d = math.hypot(x - xx, y - yy) + c
                    if d < best: best = d
            return (best if best < 1e9 else 30.0) + 4.0
        best = None
        for h1, h2 in candidates(kind, ref):
            if h1 in used or h2 in used or h1 in covered or h2 in covered: continue
            if find(h1) == find(h2): continue
            c1 = cost_end(h1, nets[0]); c2 = cost_end(h2, nets[1])
            if c1 is None or c2 is None: continue
            pen = (6.0 if (h1 in under or h2 in under) else 0.0)
            (x1, y1), (x2, y2) = pb.holes[h1], pb.holes[h2]
            ln = math.hypot(x2 - x1, y2 - y1)
            if kind in ("resistor", "diode") and ln < 3: pen += 1.5      # standing: a little worse
            if kind in ("resistor", "diode") and (h1 in under or h2 in under) and ln < 3: continue  # tall under a module
            tot = c1 + c2 + pen + ln * 0.05
            if best is not None and tot >= best[0]: continue
            # body check
            trial = {"pins": {names[0]: h1, names[1]: h2}}
            errs = []
            pins, bodies, _ = B.build_part(ref, part, trial, fps["footprints"], pb, errs)
            if errs: continue
            ok = True
            for b in bodies:
                for r, ob in flat:
                    if ob.get("z", 0) > 0:
                        if B.poly_overlap(b["poly"], ob["poly"]) and b["h3d"] > ob["z"] - 0.5: ok = False; break
                        continue
                    if B.poly_overlap(b["poly"], ob["poly"]): ok = False; break
                if not ok: break
                for h, (x, y) in pb.holes.items():
                    if h in used and h not in (h1, h2) and B.point_in_poly((x, y), b["poly"], margin=0.0): ok = False; break
                if not ok: break
            if not ok: continue
            if blocks_wiring(bodies, [h1, h2], used, covered, find, gf, group_net, net_groups, nets): continue
            best = (tot, h1, h2)
        if best is None:
            print("AUTOPLACE: no place for", ref); continue
        board["layout"]["place"][ref] = {"pins": {names[0]: best[1], names[1]: best[2]}}
        print(f"  {ref}: {names[0]}→{best[1]} {names[1]}→{best[2]} cost {best[0]:.1f}")

def place_multi(board, ref, part, kind):
    placed, used, covered, under, find, group_net, flat, pin_net = state(board)
    gf = group_free(find, used, covered, under)
    net_groups = {}
    for g, ns in group_net.items():
        for n in ns: net_groups.setdefault(n, []).append(g)
    def cost_end(h, net):
        g = find(h); ns = group_net.get(g, set())
        if ns and net not in ns: return None
        if net in ns: return 0.0 if [f for f in gf.get(g, []) if f[0] != h] or len(net_groups.get(net, [])) <= 1 else None
        if not [f for f in gf.get(g, []) if f[0] != h]: return None
        x, y = pb.holes[h]; best = 1e9
        for g2 in net_groups.get(net, []):
            for (hh, xx, yy, c) in gf.get(g2, []):
                best = min(best, math.hypot(x - xx, y - yy) + c)
        return (best if best < 1e9 else 30.0) + 4.0
    best = None
    for h, rot in candidates(kind, ref):
        trial = {"at": h, "rot": rot} if kind == "transistor" else {"pins": {"1": h}}
        errs = []
        pins, bodies, _ = B.build_part(ref, part, trial, fps["footprints"], pb, errs)
        if errs: continue
        if any(hh in used or hh in covered for hh in pins.values()): continue
        if len({find(hh) for hh in pins.values()}) < len(pins): continue
        tot = 0; ok = True
        for n, hh in pins.items():
            c = cost_end(hh, pin_net.get(f"{ref}.{n}"))
            if c is None: ok = False; break
            tot += c
            if hh in under and kind == "transistor": ok = False; break
        if not ok: continue
        if best is not None and tot >= best[0]: continue
        for b in bodies:
            for r, ob in flat:
                if ob.get("z", 0) > 0:
                    if B.poly_overlap(b["poly"], ob["poly"]) and b["h3d"] > ob["z"] - 0.5: ok = False; break
                elif B.poly_overlap(b["poly"], ob["poly"]): ok = False; break
            if not ok: break
            for hh, (x, y) in pb.holes.items():
                if hh in used and hh not in pins.values() and B.point_in_poly((x, y), b["poly"], margin=0.0): ok = False; break
        if not ok: continue
        if blocks_wiring(bodies, list(pins.values()), used, covered, find, gf, group_net, net_groups, [pin_net.get(f"{ref}.{n}") for n in pins]): continue
        best = (tot, trial)
    if best is None:
        print("AUTOPLACE: no place for", ref); return
    board["layout"]["place"][ref] = best[1]


EXTRA = [(0, 5), (1, 1), (1, -1), (3, 1), (3, -1), (4, 1), (4, -1), (6, 0), (7, 0)]
_cand2 = candidates
_ap_src = None
def candidates(kind, ref):
    out = _cand2(kind, ref)
    if kind not in ("resistor", "diode"): return out
    for h1 in pb.holes:
        r1, c1 = B.parse_hole(h1)
        if r1 is None: continue
        for dc, dg in EXTRA:
            c2, gy2 = c1 + dc, ROWG[r1] + dg
            if gy2 not in GRID_ROW or c2 < 1 or c2 > pb.cols: continue
            h2 = f"{GRID_ROW[gy2]}{c2}"; out += [(h1, h2), (h2, h1)]
    return out

RAILS = {"X": "GND", "W": "GND", "Y": "+5V", "Z": "+3V3"}
FIXEDP = {
    "U4": {"at": "H42", "rot": 0},
    "U5": {"at": "F23", "rot": 180},
    "U8": {"at": "C29", "rot": 0},
    "X28": {"at": "A15", "rot": 180, "style": "side"},
    "X31": {"at": "JPL1", "rot": 270, "style": "side"},
}
JSTS = ["X6", "X7", "X8", "X10", "X11", "X12", "X13", "X14", "X25", "X26", "X27", "X29", "X32", "X33"]
TOPENTRY_OK = {"X26", "X27"}
pin_net = {}
for net, nd in board["nets"].items():
    for p in nd["pins"] + nd.get("optional", []): pin_net[p] = net
npins = {r: len([p for p in pin_net if p.split(".")[0] == r]) for r in JSTS}

def pins_of(ref, place):
    errs = []
    pins, bodies, _ = B.build_part(ref, board["parts"][ref], place, fps["footprints"], pb, errs)
    return pins, bodies, errs

anchors = {}
for ref, pl in FIXEDP.items():
    pins, _, errs = pins_of(ref, pl)
    assert not errs, errs
    for n, h in pins.items():
        net = pin_net.get(f"{ref}.{n}")
        if net: anchors.setdefault(net, []).append(h)
XY = lambda h: pb.holes[h]
PAIRS = {"LVL1_OUT": "LVL1", "LVL2_OUT": "LVL2", "ENC_A_X": "ENC_A", "ENC_B_X": "ENC_B", "ENC_S_X": "ENC_S",
         "PIEZO_SUP": "PIEZO_D1"}
TO_RAIL = {"LVL1_V": "+5V", "LVL2_V": "+5V", "LEAK_V": "+3V3", "OW1_V": "+3V3", "OW2_V": "+3V3", "LS_3V3": "+3V3"}
POWER = {"GND", "+5V", "+3V3"}
RAIL_Y = {"GND": [pb.holes["W1"][1], pb.holes["X1"][1]], "+5V": [pb.holes["Y1"][1]], "+3V3": [pb.holes["Z1"][1]]}

def power_cost(h, net):
    x, y = XY(h)
    best = min(abs(y - ry) for ry in RAIL_Y[net])
    for a in anchors.get(net, []):
        ax, ay = XY(a); best = min(best, abs(x - ax) + abs(y - ay))
    return best

def jst_pins(ref, st):
    kind, c, d = st
    n = npins[ref]
    if kind == "top": cols = [c - k for k in range(n)]; row = "J"
    elif kind == "bot": cols = [c + k for k in range(n)]; row = "A"
    else: cols = [c + d * k for k in range(n)]; row = "J"
    return [f"{row}{cc}" for cc in cols], cols

def valid(ref, st):
    hs, cols = jst_pins(ref, st)
    if min(cols) < 1 or max(cols) > 63: return False
    if st[0] == "bot" and (max(cols) > 40 or not (max(cols) < 14 or min(cols) > 23)): return False
    return True

def interval(ref, st):
    hs, cols = jst_pins(ref, st)
    return ("top" if st[0] != "bot" else "bot", min(cols) - 0.97, max(cols) + 0.97)

def cost(S):
    iv = [interval(r, st) for r, st in S.items()]
    pen = 0
    for i in range(len(iv)):
        for j in range(i + 1, len(iv)):
            a, b = iv[i], iv[j]
            if a[0] == b[0] and a[1] < b[2] and b[1] < a[2]: pen += 1000
    pts = {k: list(v) for k, v in anchors.items()}
    total = 0
    for r, st in S.items():
        hs, _ = jst_pins(r, st)
        for k, h in enumerate(hs):
            net = pin_net.get(f"{r}.{k + 1}")
            if net in POWER: total += power_cost(h, net) * 0.6
            elif net in TO_RAIL: total += power_cost(h, TO_RAIL[net]) * 0.6 + 3
            elif net: pts.setdefault(net, []).append(h)
    for a, b in PAIRS.items():
        if a in pts:
            pts.setdefault(b, []).extend(pts.pop(a)); total += 5
    for net, hs in pts.items():
        if len(hs) < 2: continue
        # MST (Prim), Manhattan, zero inside one column half
        def d(h1, h2):
            (x1, y1), (x2, y2) = XY(h1), XY(h2)
            if abs(x1 - x2) < .1 and (y1 < 23) == (y2 < 23): return 0.0
            return abs(x1 - x2) + abs(y1 - y2)
        inside, rest = [hs[0]], hs[1:]
        dist = {h: d(hs[0], h) for h in rest}
        while rest:
            h = min(rest, key=lambda q: dist[q]); total += dist[h]; rest.remove(h); inside.append(h)
            for q in rest: dist[q] = min(dist[q], d(h, q))
    return total + pen

def rand_state(ref, rng):
    while True:
        kind = rng.choice(["top", "bot"] + (["tope"] if ref in TOPENTRY_OK else []))
        st = (kind, rng.randint(1, 63), -1 if kind == "tope" else 0)
        if valid(ref, st): return st

def anneal(seed, iters=40000):
    rng = random.Random(seed)
    S = {r: rand_state(r, rng) for r in JSTS}
    c = cost(S); best = (c, dict(S)); T = 200.0
    for i in range(iters):
        T = 200.0 * (0.02 / 200.0) ** (i / iters)
        r = rng.choice(JSTS); old = S[r]
        if rng.random() < 0.5:
            k, cc, d = old; st = (k, cc + rng.choice([-2, -1, 1, 2]), d)
            if not valid(r, st): continue
        else: st = rand_state(r, rng)
        S[r] = st; c2 = cost(S)
        if c2 <= c or rng.random() < math.exp((c - c2) / T): c = c2
        else: S[r] = old
        if c < best[0]: best = (c, dict(S))
    return best

def jst_place(ref, st):
    kind, c, d = st
    hs, cols = jst_pins(ref, st)
    if kind == "top": return {"at": hs[0], "rot": 0, "style": "side"}
    if kind == "bot": return {"at": hs[0], "rot": 180, "style": "side"}
    return {"at": hs[0], "rot": 0 if d == 1 else 180, "style": "top"}

def grooves(P):
    """H|I and B|C over the whole board, left out where a pin on J (A) and a pin on F..H (C..E) share a net."""
    top_pin, bot_pin = {}, {}
    for ref, pl in P.items():
        pins, _, _ = pins_of(ref, pl)
        for n, h in pins.items():
            r, c = B.parse_hole(h)
            if r is None: continue
            net = pin_net.get(f"{ref}.{n}", "nc:" + ref)
            if r in "J": top_pin.setdefault(c, {})["out"] = net
            if r in "HGF": top_pin.setdefault(c, {})["in"] = net
            if r in "A": bot_pin.setdefault(c, {})["out"] = net
            if r in "CDE": bot_pin.setdefault(c, {})["in"] = net
    def need(d):
        return bool(d.get("out")) and bool(d.get("in")) and d["out"] != d["in"]
    mode = os.environ.get("GROOVES", "all")
    if mode == "need":
        cut_top = [c for c in range(1, 64) if need(top_pin.get(c, {}))]
        cut_bot = [c for c in range(1, 64) if need(bot_pin.get(c, {}))]
    else:
        same = lambda d: bool(d.get("out")) and d.get("out") == d.get("in")
        cut_top = [c for c in range(1, 64) if not same(top_pin.get(c, {})) and not (c >= 42 and not top_pin.get(c, {}).get("out"))]
        cut_bot = [c for c in range(1, 42) if not same(bot_pin.get(c, {}))]
    cuts = []
    for name, rows, cs in (("H|I", ["H", "I"], cut_top), ("B|C", ["B", "C"], cut_bot)):
        run = []
        for c in cs + [999]:
            if run and c != run[-1] + 1:
                cuts.append({"id": f"{name} {run[0]}–{run[-1]}" if len(run) > 1 else f"{name} {run[0]}", "between": rows, "cols": [run[0], run[-1]]}); run = []
            if c != 999: run.append(c)
    return cuts

FIXED3 = [{"a": "B42", "b": "Z42"}, {"a": "B62", "b": "Y62"}]

def make_board(S):
    b = copy.deepcopy(board)
    P = {r: dict(v) for r, v in FIXEDP.items()}
    for r, st in S.items(): P[r] = jst_place(r, st)
    b["layout"] = {"place": P, "cuts": grooves(P), "wires": list(FIXED3)}
    return b



def evaluate(base, order):
    b = copy.deepcopy(base)
    with contextlib.redirect_stdout(io.StringIO()):
        autoplace(b, order)
        wires, errs = autowire(b)
    unplaced = [r for r in b["parts"] if r not in b["layout"]["place"]]
    length = sum(math.dist(pb.holes[w["a"]], pb.holes[w["b"]]) for w in wires)
    score = len(unplaced) * 1000 + len(errs) * 500 + len(wires) * 10 + length / 4
    return score, b, wires, errs, unplaced


def main():
    seed = int(sys.argv[1]) if len(sys.argv) > 1 else 4
    limit = float(sys.argv[2]) if len(sys.argv) > 2 else 540
    out = Path(os.environ.get("OUT", BOARD_FILE))
    _, S = anneal(seed, 150000)
    base = make_board(S)
    small = [r for r in base["parts"] if r not in base["layout"]["place"]]
    order = [r for r in board["layout"].get("auto_order", []) if r in small]
    order += [r for r in small if r not in order]
    rng = random.Random(seed * 7 + 1)
    best, t0 = None, time.time()
    while time.time() - t0 < limit:
        cand = list(order if best is None else best[5])
        if best is not None:
            for _ in range(rng.randint(1, 3)):
                i, j = rng.randrange(len(cand)), rng.randrange(len(cand)); cand[i], cand[j] = cand[j], cand[i]
        sc, b, wires, errs, unplaced = evaluate(base, cand)
        if best is None or sc < best[0]:
            best = (sc, b, wires, errs, unplaced, cand)
            print(f"score {sc:.0f}: {len(wires)} wires, errors {errs}, not placed {unplaced}", flush=True)
    sc, b, wires, errs, unplaced, cand = best
    allw = FIXED3 + wires
    b["layout"]["wires"] = [{"id": f"W{i + 1}", "a": w["a"], "b": w["b"]} for i, w in enumerate(allw)]
    b["layout"]["auto_order"] = cand
    b["layout"]["seed"] = seed
    out.write_text(B.dump_board(b) if hasattr(B, "dump_board") else json.dumps(b, ensure_ascii=False, indent=1))
    print("written", out)


if __name__ == "__main__":
    main()
