"""Orthogonal routing for the assembly plan.

A simple path finder (A*) on an 8 px grid:
- Links run only horizontally and vertically.
- Parts and their labels are obstacles, links go around them.
- Two links must not lie on the same track (high cost),
  unless they belong to the same net (e.g. the same pin or the same 5 V distribution).
- Crossing is allowed but costs something, and so do bends.

The geometry (sizes, pin positions) is defined here and passed on to the page,
so that drawing and routing match.
"""
import heapq
import math

G = 8                # grid pitch in px
DIP_TOP, PITCH = 24, 16
DEVKIT_TOP = 56

SIZES = {
    "psu": (160, 64), "jack": (56, 48), "terminal": (88, 48), "fuse": (120, 32), "pololu": (120, 72),
    "to220": (64, 96), "to92": (56, 64), "boxheader": (88, 40), "panel": (128, 72), "knob": (80, 80),
    "piezo": (72, 72), "module": (128, 56), "d4184": (144, 64), "bts7960": (152, 72), "gnd": (168, 56),
}
BCONN_PITCH = 16    # pitch of the pins of a board connector half in the picture
BCONN_DEPTH = 24    # its depth
LABEL_BELOW = {"psu", "jack", "terminal", "fuse", "pololu", "to220", "to92", "header", "jst", "boxheader",
               "panel", "knob", "piezo", "module", "d4184", "bts7960"}
LABEL_ABOVE = {"dip", "devkit"}


def up8(v):
    return int(math.ceil(v / G) * G)


def part_size(n):
    t = n["type"]
    if t == "dip":
        return (96 if n["pins"] >= 20 else 80, n["pins"] // 2 * PITCH + 32)
    if t == "devkit":
        return (208, DEVKIT_TOP + 21 * PITCH + 24)
    if t in ("header", "jst"):
        length = up8(n["poles"] * 12 + 30)
        return (32, length) if n.get("side") in ("L", "R") else (length, 32)   # standing at a left or right edge
    if t == "terminal" and n.get("poles", 2) > 2:   # pluggable terminal with more poles (X34, E271)
        return (up8(n["poles"] * 22 + 12), 48)
    if t == "bconn":
        length = n["pins"] * BCONN_PITCH + BCONN_PITCH
        return (length, BCONN_DEPTH) if n["side"] in "TB" else (BCONN_DEPTH, length)
    return SIZES.get(t, (144, 56))


# Board connector half: the cable leaves at "side" (T, B, L, R), the pins face the opposite side.
OPPOSITE = {"T": 1, "B": 3, "L": 0, "R": 2}   # side of the cable -> direction of the pins (DIRS)
CABLE_DIR = {"T": 3, "B": 1, "L": 2, "R": 0}  # side of the cable -> direction of the cable


def pin_pos(n, pin):
    """Anchor point of a pin at the edge of the package and the direction outwards (index in DIRS)."""
    if not pin:
        return None
    if n["type"] == "devkit":
        if not (pin.startswith("J1-") or pin.startswith("J3-")):
            return None
        i, left = int(pin[3:]), pin.startswith("J1")
        return (n["x"] if left else n["x"] + n["w"], n["y"] + DEVKIT_TOP + (i - 1) * PITCH, 2 if left else 0)
    if n["type"] == "dip":
        k, half = int(pin), n["pins"] // 2
        if k <= half:
            return (n["x"], n["y"] + DIP_TOP + (k - 1) * PITCH, 2)
        return (n["x"] + n["w"], n["y"] + DIP_TOP + (n["pins"] - k) * PITCH, 0)
    if n["type"] == "bconn":
        if not pin.isdigit():
            return None
        off = int(pin) * BCONN_PITCH
        d = OPPOSITE[n["side"]]
        if n["side"] in "TB":
            return (n["x"] + off, n["y"] + (n["h"] if d == 1 else 0), d)
        return (n["x"] + (n["w"] if d == 0 else 0), n["y"] + off, d)
    return None


def cable_pos(n):
    """Where the cable leaves a board connector half: middle of its cable side."""
    d = CABLE_DIR[n["side"]]
    x = n["x"] + (n["w"] if d == 0 else 0 if d == 2 else n["w"] // 2)
    y = n["y"] + (n["h"] if d == 1 else 0 if d == 3 else n["h"] // 2)
    return (up8(x) if d in (1, 3) else x, up8(y) if d in (0, 2) else y, d)


def obstacles(n):
    """Rectangles (x0, y0, x1, y1) that no link may cross."""
    x, y, w, h = n["x"], n["y"], n["w"], n["h"]
    side = 20 if n["type"] == "dip" else 6 if n["type"] == "devkit" else 0
    rects = [(x - side, y, x + w + side, y + h)]
    if n["type"] == "bconn":
        # label beside the body: right of a lying half, below a standing one
        rects.append((x + w, y, x + w + 72, y + h) if n["side"] in "TB" else (x, y + h, x + 72, y + h + 34))
    if n["type"] in LABEL_BELOW:
        rects.append((x, y + h, x + w + 40, y + h + 34))
    if n["type"] in LABEL_ABOVE:
        rects.append((x, y - 34, x + max(w, 184), y))
    return rects


def part_box(n):
    """Space a part takes in the picture, relative to its corner: body, label, badges above."""
    m = dict(n, x=0, y=0)
    rs = obstacles(m)
    x0, y0 = min(r[0] for r in rs), min(r[1] for r in rs)
    x1, y1 = max(r[2] for r in rs), max(r[3] for r in rs)
    if n["type"] not in LABEL_ABOVE and n["type"] != "bconn":
        y0 = min(y0, -20)  # badges (ground, 5 V) sit above the part
    if n["type"] in LABEL_ABOVE:
        y1 = max(y1, n["h"] + 20)  # badges sit below
    return (x0, y0, x1, y1)


DIRS = [(1, 0), (0, 1), (-1, 0), (0, -1)]  # right, down, left, up


class Router:
    def __init__(self, parts, canvas_w, canvas_h, extra=()):
        self.parts = parts
        self.W, self.H = canvas_w // G + 1, canvas_h // G + 1
        self.blocked = bytearray(self.W * self.H)
        self.owner = {}  # cell -> part the obstacle belongs to
        rects = [r for n in parts.values() for r in obstacles(n)] + list(extra)
        for (x0, y0, x1, y1) in rects:
            for gx in range(max(0, (x0 - 4) // G), min(self.W, (x1 + 4) // G + 1)):
                for gy in range(max(0, (y0 - 4) // G), min(self.H, (y1 + 4) // G + 1)):
                    px, py = gx * G, gy * G
                    if x0 - 4 <= px <= x1 + 4 and y0 - 4 <= py <= y1 + 4:
                        self.blocked[gy * self.W + gx] = 1
        self.used = {}  # cell -> list (axis, net)

    # ---- End points ----
    def ends(self, pid, pin, other):
        """Possible start cells: [(cell, direction, anchor point)]."""
        n = self.parts[pid]
        pp = pin_pos(n, pin)
        if not pp and n["type"] == "bconn":
            pp = cable_pos(n)
        if pp:
            px, py, d = pp
            dx, dy = DIRS[d]
            reach = 26 if n["type"] == "dip" else 12
            ox, oy = px + dx * reach, py + dy * reach
            gx = -(-ox // G) if dx > 0 else ox // G
            gy = -(-oy // G) if dy > 0 else oy // G
            return [((gx, gy), d, (px, py))]
        x, y, w, h = n["x"], n["y"], n["w"], n["h"]
        t = n["type"]
        sides = "LRT" if t in LABEL_BELOW else "LRB" if t in LABEL_ABOVE else "LRTB"
        out = []
        left, right = (x - 5) // G, -(-(x + w + 5) // G)
        top, bot = (y - 5) // G, -(-(y + h + 5) // G)
        rows = range(-(-(y + 6) // G), (y + h - 6) // G + 1)
        cols = range(-(-(x + 6) // G), (x + w - 6) // G + 1)
        if "L" in sides:
            out += [((left, r), 2, (x, r * G)) for r in rows]
        if "R" in sides:
            out += [((right, r), 0, (x + w, r * G)) for r in rows]
        if "T" in sides:
            out += [((c, top), 3, (c * G, y)) for c in cols]
        if "B" in sides:
            out += [((c, bot), 1, (c * G, y + h)) for c in cols]
        return [o for o in out if 0 <= o[0][0] < self.W and 0 <= o[0][1] < self.H]

    # ---- Search ----
    def route(self, a, from_pin, b, to_pin, net, inside=None, foreign=()):
        """inside: zone (x, y, w, h) of the board both ends sit on; leaving it costs extra.
        foreign: zones of boards neither end sits on; running over them costs extra."""
        sa, sb = self.ends(a, from_pin, b), self.ends(b, to_pin, a)
        if not sa or not sb:
            return None
        targets = {c: (d, anchor) for c, d, anchor in sb}
        tx0 = min(c[0] for c in targets); tx1 = max(c[0] for c in targets)
        ty0 = min(c[1] for c in targets); ty1 = max(c[1] for c in targets)
        W = self.W
        blocked, used = self.blocked, self.used
        endcells = {c for c, _, _ in sa} | set(targets)
        far = [(z[0] // G, z[1] // G, (z[0] + z[2]) // G, (z[1] + z[3]) // G) for z in foreign]
        if inside:
            zx0, zy0 = inside[0] // G, inside[1] // G
            zx1, zy1 = (inside[0] + inside[2]) // G, (inside[1] + inside[3]) // G

        def h(x, y):
            return (max(tx0 - x, 0, x - tx1) + max(ty0 - y, 0, y - ty1))

        best = {}
        came = {}
        heap = []
        for c, d, anchor in sa:
            # links that do not start at a pin prefer the side facing the target
            st = (c[0], c[1], d)
            best[st] = 0
            came[st] = ("start", anchor)
            heapq.heappush(heap, (h(*c), 0, st))
        goal = None
        while heap:
            f, g, st = heapq.heappop(heap)
            if best.get(st, 1e18) < g:
                continue
            x, y, d = st
            if (x, y) in targets:
                goal = st
                break
            for nd, (dx, dy) in enumerate(DIRS):
                if nd == (d + 2) % 4:
                    continue
                nx, ny = x + dx, y + dy
                if not (0 <= nx < W and 0 <= ny < self.H):
                    continue
                cell = (nx, ny)
                if blocked[ny * W + nx] and cell not in endcells:
                    continue
                cost = 1 + (6 if nd != d else 0)
                if inside and not (zx0 <= nx <= zx1 and zy0 <= ny <= zy1):
                    cost += 8   # a link inside one board stays on it
                if any(x0 <= nx <= x1 and y0 <= ny <= y1 for x0, y0, x1, y1 in far):
                    cost += 20  # a cable between two boards runs around the others, in the gap between them
                axis = nd % 2
                for (ax, other) in used.get(cell, ()):
                    if other & net:
                        continue
                    cost += 60 if ax == axis or ax == 2 else 4
                ng = g + cost
                ns = (nx, ny, nd)
                if ng < best.get(ns, 1e18):
                    best[ns] = ng
                    came[ns] = st
                    heapq.heappush(heap, (ng + h(nx, ny), ng, ns))
        if goal is None:
            return None
        cells = []
        st = goal
        while True:
            prev = came[st]
            cells.append(st)
            if prev[0] == "start":
                start_anchor = prev[1]
                break
            st = prev
        cells.reverse()
        end_anchor = targets[(goal[0], goal[1])][1]
        # record the use (axis 0 = horizontal, 1 = vertical, 2 = bend)
        for i, (x, y, d) in enumerate(cells):
            nxt = cells[i + 1][2] if i + 1 < len(cells) else d
            axis = d % 2 if nxt % 2 == d % 2 else 2
            used.setdefault((x, y), []).append((axis, net))
        pts = [start_anchor] + [(x * G, y * G) for x, y, _ in cells] + [end_anchor]
        return simplify(pts)


def simplify(pts):
    out = []
    for p in pts:
        p = (int(p[0]), int(p[1]))
        if out and out[-1] == p:
            continue
        if len(out) >= 2:
            (x0, y0), (x1, y1) = out[-2], out[-1]
            if (x0 == x1 == p[0]) or (y0 == y1 == p[1]):
                out[-1] = p
                continue
        out.append(p)
    return out


def route_all(parts, links, canvas, skip, zones=None):
    """Routes all links except those in skip. Returns {id: points}."""
    labels = [(z["x"] + 8, z["y"] + 6, z["x"] + 16 + len(z["label"]) * 10, z["y"] + 28) for z in (zones or {}).values()]
    r = Router(parts, canvas["w"], canvas["h"], labels)
    ids = {}
    netbits = {}

    def bit(key):
        if key not in netbits:
            netbits[key] = 1 << len(netbits)
        return netbits[key]

    order = []
    for e in links:
        if e["id"] in skip:
            continue
        a, b = parts[e["from"]], parts[e["to"]]
        dist = abs(a["x"] - b["x"]) + abs(a["y"] - b["y"])
        order.append((e["kind"] == "gnd", dist, e))
    # ground last: so all other links lie the same, whether ground is shown or not
    order.sort(key=lambda t: (t[0], t[1]))
    for _, _, e in order:
        net = bit("GND") if e["kind"] == "gnd" else 0
        for part, pin in ((e["from"], e.get("from_pin")), (e["to"], e.get("to_pin"))):
            if pin:
                net |= bit((part, pin))
            elif e["kind"] in ("power", "cable"):
                net |= bit((part, e["kind"], e.get("volts")))
        if net == 0:
            net = bit(("solo", e["id"]))
        ba, bb = parts[e["from"]].get("board"), parts[e["to"]].get("board")
        z = (zones or {}).get(ba) if ba == bb else None
        far = [(f["x"], f["y"], f["w"], f["h"]) for g, f in (zones or {}).items() if g not in (ba, bb)]
        pts = r.route(e["from"], e.get("from_pin"), e["to"], e.get("to_pin"), net,
                      (z["x"], z["y"], z["w"], z["h"]) if z else None, far)
        if pts:
            ids[e["id"]] = pts
    return ids
