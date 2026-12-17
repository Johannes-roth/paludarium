#!/usr/bin/env python3
"""Place the small parts of a board and wire what the copper does not join.

Keeps every placement and wire marked "hand": true in board_<x>.json, removes the
others, then tries many orders of the parts in "layout"/"auto_order" for the given
time and keeps the result with the fewest unplaced parts, open nets and wires.
Greedy: each part goes where its two ends land on strips of its nets (or on free
strips), the wires join the pieces of each net, with free strips as hubs.

Usage (from the root of the repository):
  python3 hardware_design/board_layout/autolayout.py board_c.json [seconds] [seed]
Then check with build.py and look at the result: it is a draft, not a finished layout.
"""
import copy, contextlib, io, itertools, json, math, random, sys, time, importlib.util
from pathlib import Path

HERE = Path(__file__).resolve().parent
_spec = importlib.util.spec_from_file_location("board_build", HERE / "build.py")
B = importlib.util.module_from_spec(_spec); _spec.loader.exec_module(B)
fps = json.loads((HERE / "footprints.json").read_text(encoding="utf-8"))

board = pb = None
RAILS, ROWG, GRID_ROW = {}, {}, {}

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

def candidates(kind, ref):
    """Hole pairs (or triples) a part can sit on."""
    out = []
    if kind == "transistor":
        for h1, (x1, y1) in pb.holes.items():
            r1, c1 = B.parse_hole(h1)
            if r1 in pb.rails: continue
            out.append((h1, 0)); out.append((h1, 180))
        return out
    if kind == "pad":
        return [(h, None) for h in pb.holes if B.parse_hole(h)[0] not in pb.rails]
    for h1, (x1, y1) in pb.holes.items():
        r1, c1 = B.parse_hole(h1); gy1 = ROWG[r1]
        moves = []
        if kind in ("resistor", "diode"):
            moves += [(s, 0) for s in (3, 4, 5)] + [(1, 0)]
            moves += [(0, 3), (0, 4)]          # across a gap (F→E, J→X...)
        else:
            moves += [(1, 0)]
        for dc, dg in moves:
            c2, gy2 = c1 + dc, gy1 + dg
            if gy2 not in GRID_ROW or c2 < 1 or c2 > pb.cols: continue
            h2 = f"{GRID_ROW[gy2]}{c2}"
            if dg and kind not in ("resistor", "diode"): continue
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
            if net in ns: return 0.0
            # free group: distance to the nearest free hole of a group of the net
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
        if net in ns: return 0.0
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
        best = (tot, trial)
    if best is None:
        print("AUTOPLACE: no place for", ref); return
    board["layout"]["place"][ref] = best[1]



def main():
    global board, pb, RAILS, ROWG, GRID_ROW
    name = sys.argv[1] if len(sys.argv) > 1 else "board_c.json"
    seconds = float(sys.argv[2]) if len(sys.argv) > 2 else 120
    rng = random.Random(int(sys.argv[3]) if len(sys.argv) > 3 else 1)
    path = HERE / name
    board = json.loads(path.read_text(encoding="utf-8"))
    pb = B.Perfboard(fps["boards"][board["perfboard"]])
    ROWG = fps["boards"][board["perfboard"]]["rows"]
    GRID_ROW = {v: k for k, v in ROWG.items()}
    RAILS = board["layout"].get("rails", {})
    lay = board["layout"]
    lay["place"] = {r: p for r, p in lay["place"].items() if p.get("hand")}
    fixed = [w for w in lay["wires"] if w.get("hand")]
    lay["wires"] = fixed
    order0 = [r for r in lay.get("auto_order", []) if r not in lay["place"]]
    order0 += [r for r in board["parts"] if r not in lay["place"] and r not in order0]
    base = copy.deepcopy(board)

    def evaluate(order):
        global board
        b = copy.deepcopy(base); board = b
        with contextlib.redirect_stdout(io.StringIO()):
            autoplace(b, order)
            wires, errs = autowire(b)
        unplaced = [r for r in b["parts"] if r not in b["layout"]["place"]]
        length = sum(math.hypot(pb.holes[w["a"]][0] - pb.holes[w["b"]][0], pb.holes[w["a"]][1] - pb.holes[w["b"]][1]) for w in wires)
        return len(unplaced) * 1000 + len(errs) * 500 + len(wires) * 10 + length / 10, b, wires, errs, unplaced

    best = None; t0 = time.time(); n = 0
    while time.time() - t0 < seconds:
        cand = list(order0) if best is None else list(best[5])
        if best is not None:
            for _ in range(rng.randint(1, 4)):
                i, j = rng.randrange(len(cand)), rng.randrange(len(cand)); cand[i], cand[j] = cand[j], cand[i]
            if rng.random() < 0.2: rng.shuffle(cand)
        res = evaluate(cand); n += 1
        if best is None or res[0] < best[0]:
            best = (*res, cand)
            print(f"{n}: {len(res[2])} wires, {len(res[3])} open nets, unplaced {res[4]}", flush=True)
    sc, b, wires, errs, unplaced, cand = best
    for i, w in enumerate(fixed + wires): w["id"] = f"W{i + 1}"
    b["layout"]["wires"] = fixed + [{"id": w["id"], "a": w["a"], "b": w["b"]} for w in wires]
    b["layout"]["auto_order"] = cand
    path.write_text(B.dump_board(b), encoding="utf-8")
    print(f"{n} tries, kept: {len(wires)} wires, open: {errs}, unplaced: {unplaced}")


if __name__ == "__main__":
    main()
