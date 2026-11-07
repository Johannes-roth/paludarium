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
        return (up8(n["poles"] * 12 + 30), 32)
    return SIZES.get(t, (144, 56))


def pin_pos(n, pin):
    """Anchor point of a pin at the edge of the package and the direction outwards."""
    if not pin:
        return None
    if n["type"] == "devkit":
        if not (pin.startswith("J1-") or pin.startswith("J3-")):
            return None
        i, left = int(pin[3:]), pin.startswith("J1")
        return (n["x"] if left else n["x"] + n["w"], n["y"] + DEVKIT_TOP + (i - 1) * PITCH, -1 if left else 1)
    if n["type"] == "dip":
        k, half = int(pin), n["pins"] // 2
        if k <= half:
            return (n["x"], n["y"] + DIP_TOP + (k - 1) * PITCH, -1)
        return (n["x"] + n["w"], n["y"] + DIP_TOP + (n["pins"] - k) * PITCH, 1)
    return None


def obstacles(n):
    """Rectangles (x0, y0, x1, y1) that no link may cross."""
    x, y, w, h = n["x"], n["y"], n["w"], n["h"]
    side = 20 if n["type"] == "dip" else 6 if n["type"] == "devkit" else 0
    rects = [(x - side, y, x + w + side, y + h)]
    if n["type"] in LABEL_BELOW:
        rects.append((x, y + h, x + w + 40, y + h + 34))
    if n["type"] in LABEL_ABOVE:
        rects.append((x, y - 34, x + max(w, 184), y))
    return rects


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
        if pp:
            px, py, d = pp
            out = px + d * (26 if n["type"] == "dip" else 12)
            gx = -(-out // G) if d > 0 else out // G
            return [((gx, py // G), 0 if d > 0 else 2, (px, py))]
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
    def route(self, a, from_pin, b, to_pin, net):
        sa, sb = self.ends(a, from_pin, b), self.ends(b, to_pin, a)
        if not sa or not sb:
            return None
        targets = {c: (d, anchor) for c, d, anchor in sb}
        tx0 = min(c[0] for c in targets); tx1 = max(c[0] for c in targets)
        ty0 = min(c[1] for c in targets); ty1 = max(c[1] for c in targets)
        W = self.W
        blocked, used = self.blocked, self.used
        endcells = {c for c, _, _ in sa} | set(targets)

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
        pts = r.route(e["from"], e.get("from_pin"), e["to"], e.get("to_pin"), net)
        if pts:
            ids[e["id"]] = pts
    return ids
