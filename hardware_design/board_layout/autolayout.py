#!/usr/bin/env python3
"""Search for a better layout of board C and write it into its board file.

Starts from the layout in the board file (or from nothing with --fresh), runs the
search of autolayout.cpp several times in parallel with different seeds, takes
the cheapest valid result, assigns every wire to its holes, derives the grooves
and writes the result. Afterwards build.py checks it independently.

Usage (from the root of the repository, needs clang++ or g++):
  python3 hardware_design/board_layout/autolayout.py                # improve the layout, about 5 to 10 min
  python3 hardware_design/board_layout/autolayout.py --small        # only the small parts, the big ones stay
  python3 hardware_design/board_layout/autolayout.py --fresh        # from nothing, better several times
  python3 hardware_design/board_layout/autolayout.py --wires        # no search: only new wires and grooves
Options: --board board_c_grouped.json (the variant with few solder joints and whole groups, default board_c.json: short wires),
--runs 9 (parallel runs), --steps 30e6 (steps per run), --dry (do not write).
What it aims at: README.md, "How the layout was made".
"""
import collections
import json
import math
import subprocess
import sys
import tempfile
from pathlib import Path

import build as B

HERE = Path(__file__).resolve().parent
ROWS = "WXJIHGFEDCBAYZ"
ROW_Y = [0, 1, 4, 5, 6, 7, 8, 11, 12, 13, 14, 15, 18, 19]
Y_ROW = dict(zip(ROW_Y, ROWS))
KIND = {"r_axial": "R", "d_do35": "D", "d_do41": "E", "c_fg18": "C", "c_c320": "K", "to92": "T", "pad": "P",
        "jst_xh": "J", "dip28_socket": "M", "rtc_5188_1x8": "U", "devkitc_s3_clone": "S"}
GROUP = {"AB": 0, "D": 1, "E": 2, "G": 3, "LP": 4, "SP": 5, "leak": 5}   # headers by where their cable goes
TORN_GROUP = 400    # price of a header that stands apart from its group, in the variant “grouped” (a wire costs 40 and up)
STEP = ((1, 0), (0, 1), (-1, 0), (0, -1))


def lead_names(fp):
    return ("A", "K") if fp.startswith("d_") else ("1", "2")


def write_nets(b, path):
    """The parts and the net of each of their pins, in the form autolayout.cpp reads."""
    nets = list(b["nets"])
    pin_net = {p: nets.index(n) for n, d in b["nets"].items() for p in d["pins"]}
    lines = [f"{len(nets)} {' '.join(nets)}", str(len(b["parts"]))]
    for ref, p in b["parts"].items():
        k = "X" if ref == "X31" else KIND[p["fp"]]
        pins = {"T": ["C", "B", "E"], "P": ["1"], "M": [str(i) for i in range(1, 29)],
                "U": ["VIN", "GND", "SCL", "SDA", "BAT", "32K", "SQW", "RST"],
                "S": [f"J3-{i}" for i in range(1, 23)] + [f"J1-{i}" for i in range(1, 23)]}.get(k)
        if pins is None:
            pins = [str(i + 1) for i in range(p["n"])] if k in "JX" else list(lead_names(p["fp"]))
        lines.append(" ".join(map(str, [ref, k, len(pins), GROUP.get(p.get("to", ""), -1)]
                                  + [pin_net.get(f"{ref}.{q}", -1) for q in pins])))
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def write_state(b, path):
    """The layout of the board file as a start for the search: part, row, column, direction, span or style."""
    out = []
    for ref, pl in b["layout"]["place"].items():
        p = b["parts"][ref]
        k = p["fp"]
        if ref == "X31":
            out.append(f"{ref} 0 0 0 0")
            continue
        if "pins" in pl:
            names = list(pl["pins"].values())
            (r, c) = B.parse_hole(names[0])
            if len(names) == 1:
                out.append(f"{ref} {ROWS.index(r)} {c} 0 0")
                continue
            (r2, c2) = B.parse_hole(names[1])
            dy, dx = ROW_Y[ROWS.index(r2)] - ROW_Y[ROWS.index(r)], c2 - c
            span = max(abs(dx), abs(dy))
            out.append(f"{ref} {ROWS.index(r)} {c} {STEP.index((dx // span, dy // span))} {span}")
            continue
        r, c = B.parse_hole(pl["at"])
        turned = pl["rot"] == 180
        row, style = ROWS.index(r), 0
        if k == "dip28_socket":
            row, c = 7, c - 13 if turned else c
        elif k == "rtc_5188_1x8":
            c = c - 7 if turned else c
        elif k == "jst_xh":
            style = 1 if pl["style"] == "top" else 0
            if turned == bool(style):
                c -= p["n"] - 1
        out.append(f"{ref} {row} {c} {2 if turned else 0} {style}")
    nets = list(b["nets"])
    out.append("RAIL " + " ".join(str(nets.index(b["layout"]["rails"][r])) for r in "WXYZ"))
    path.write_text("\n".join(out) + "\n", encoding="utf-8")


def read_state(b, path):
    """Placement and rails from a result of the search."""
    nets, place, rails = list(b["nets"]), {}, {}
    for line in path.read_text(encoding="utf-8").splitlines():
        f = line.split()
        if f[0] == "RAIL":
            rails = {k: nets[int(x)] for k, x in zip("WXYZ", f[1:])}
            continue
        ref, (r, c, d, s) = f[0], map(int, f[1:])
        p, row, y = b["parts"][ref], ROWS[r], ROW_Y[r]
        k, rot = p["fp"], 180 if d == 2 else 0
        if ref == "X31":
            place[ref] = {"at": "JPL1", "rot": 270, "style": "side"}
        elif k == "devkitc_s3_clone":
            place[ref] = {"at": "J42", "rot": 0}
        elif k == "dip28_socket":
            place[ref] = {"at": f"F{c + 13}" if rot else f"E{c}", "rot": rot}
        elif k == "rtc_5188_1x8":
            place[ref] = {"at": f"{row}{c + 7 if rot else c}", "rot": rot}
        elif k == "jst_xh":
            place[ref] = {"at": f"{row}{c + p['n'] - 1 if bool(s) == bool(rot) else c}", "rot": rot,
                          "style": "top" if s else "side"}
        elif k == "to92":
            place[ref] = {"at": f"{row}{c}", "rot": rot}
        elif k == "pad":
            place[ref] = {"pins": {"1": f"{row}{c}"}}
        else:
            dx, dy = STEP[d]
            a, q = lead_names(k)
            place[ref] = {"pins": {a: f"{row}{c}", q: f"{Y_ROW[y + dy * s]}{c + dx * s}"}}
    return place, rails


def wire_up(b, place, rails, wires):
    """Give every wire its two holes and derive the grooves."""
    fps = json.loads((HERE / "footprints.json").read_text(encoding="utf-8"))
    pb, errors = B.Perfboard(fps["boards"][b["perfboard"]]), []
    pin_net = {p: n for n, d in b["nets"].items() for p in d["pins"] + d.get("optional", [])}
    at_pin, covered = {}, set()
    for ref, pl in place.items():
        pins, bodies, _ = B.build_part(ref, b["parts"][ref], pl, fps["footprints"], pb, errors)
        for name, h in pins.items():
            at_pin[h] = pin_net.get(f"{ref}.{name}", f"unconnected {ref}.{name}")
        for body in bodies:
            if body.get("z", 0) == 0 and body.get("role") != "socket":
                covered |= {h for h, xy in pb.holes.items() if h not in pins.values() and B.point_in_poly(xy, body["poly"])}
    if errors:
        sys.exit("\n".join(errors))
    halves = {("H", "I"): ("JI", "HGF"), ("B", "C"): ("BA", "EDC")}
    cut, strip = {k: set() for k in halves}, {}
    for between, (outer, inner) in halves.items():
        for c in range(1, pb.cols + 1):
            o, i = [f"{r}{c}" for r in outer], [f"{r}{c}" for r in inner]
            no, ni = {at_pin[h] for h in o if h in at_pin}, {at_pin[h] for h in i if h in at_pin}
            apart = bool(no and ni and no != ni)
            if apart:
                cut[between].add(c)
            for h in o:
                strip[h] = o if apart else o + i
            for h in i:
                strip[h] = i if apart else o + i

    def options(h):
        if h[0] in "WXYZ":
            return [q for q in (f"{h[0]}{c}" for c in range(1, pb.cols + 1)) if q not in at_pin and q not in covered]
        free = [q for q in strip[h] if q not in at_pin and q not in covered]
        return free or [q for q in strip[h] if q in at_pin]

    def dist(p, q):
        (x, y), (u, v) = pb.holes[p], pb.holes[q]
        return math.hypot(x - u, y - v)

    def across(h):     # prefer the side of the groove on which the pin of the strip sits
        return 0 if h[0] in "WXYZ" or any(q in at_pin and (q[0] in "JIBA") == (h[0] in "JIBA") for q in strip[h]) else 3

    ends = [(options(p), options(q)) for p, q, _ in wires]
    held = collections.Counter()
    chosen = [None] * len(wires)
    for _ in range(9):
        for i, (op, oq) in enumerate(ends):
            if chosen[i]:
                held.subtract(chosen[i])
            chosen[i] = min(((p, q) for p in op for q in oq),
                            key=lambda t: dist(*t) + 4 * held[t[0]] + 4 * held[t[1]] + across(t[0]) + across(t[1]))
            held.update(chosen[i])
    # a groove runs on through columns where nothing crosses it: fewer, longer grooves
    busy, cuts = set(at_pin) | {h for w in chosen for h in w}, []
    for between, (outer, inner) in halves.items():
        cols = cut[between]
        for c in range(min(cols), max(cols)) if cols else ():
            if not (any(f"{r}{c}" in busy for r in outer) and any(f"{r}{c}" in busy for r in inner)):
                cols.add(c)
        run = []
        for c in sorted(cols) + [999]:
            if run and c != run[-1] + 1:
                name = f"{between[0]}|{between[1]} {run[0]}" + (f"–{run[-1]}" if len(run) > 1 else "")
                cuts.append({"id": name, "between": list(between), "cols": [run[0], run[-1]]})
                run = []
            run.append(c)
    order = {n: i for i, n in enumerate(b["nets"])}
    listed = sorted(zip(chosen, wires), key=lambda t: order[t[1][2]])
    return {"place": place, "cuts": cuts,
            "wires": [{"id": f"W{i + 1}", "a": a, "b": q} for i, ((a, q), _) in enumerate(listed)], "rails": rails}


def option(name, default):
    return float(sys.argv[sys.argv.index(name) + 1]) if name in sys.argv else default


def main():
    board = HERE / (sys.argv[sys.argv.index("--board") + 1] if "--board" in sys.argv else "board_c.json")
    own = json.loads(board.read_text(encoding="utf-8"))
    b = B.load_board(board)
    torn = str(TORN_GROUP if b.get("variant") == "grouped" else 0)
    runs, steps = int(option("--runs", 9)), option("--steps", 30e6)
    with tempfile.TemporaryDirectory() as tmp:
        tmp = Path(tmp)
        exe, nets, start = tmp / "autolayout", tmp / "nets.txt", tmp / "start.txt"
        compiler = ["c++", "-O3", "-march=native", "-std=c++17", "-Wno-narrowing"]
        subprocess.run(compiler + ["-o", str(exe), str(HERE / "autolayout.cpp")], check=True)
        write_nets(b, nets)
        write_state(b, start)
        best = start
        if "--wires" not in sys.argv:
            fresh, small = "--fresh" in sys.argv, "--small" in sys.argv
            jobs = []
            for i in range(1, runs + 1):
                heat = 400 if fresh else 20 + 10 * i
                cmd = [str(exe), str(nets), str(i), str(steps), str(tmp / f"{i}.txt"), str(heat)]
                jobs.append(subprocess.Popen(cmd + (["-"] if fresh else [str(start)]) + ["1" if small else "0", torn],
                                             stdout=subprocess.PIPE, universal_newlines=True))
            results = []
            for i, job in enumerate(jobs, 1):
                line = job.communicate()[0].strip()
                print(line)
                f = line.split()
                results.append((float(f[4]) > 0, float(f[2]), i))
            invalid, _, i = min(results)
            if invalid:
                sys.exit("no valid layout found, nothing written: more --steps, or start from the last one without --fresh")
            best = tmp / f"{i}.txt"
        out = subprocess.run([str(exe), str(nets), "1", "0", "-", "1", str(best)], check=True,
                             stdout=subprocess.PIPE, stderr=subprocess.DEVNULL, universal_newlines=True).stdout
        wires = [(f[1], f[2], f[0]) for f in map(str.split, out.splitlines())]
        b["layout"] = wire_up(b, *read_state(b, best), wires)
    if "--dry" not in sys.argv:
        board.write_text(B.dump_board({**own, "layout": b["layout"]}), encoding="utf-8")
    print(f"{len(b['layout']['wires'])} wires, {len(b['layout']['cuts'])} grooves. Now run build.py.")


if __name__ == "__main__":
    main()
