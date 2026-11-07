#!/usr/bin/env python3
"""Compares the netlist connections.json with the version at a base ref.

Usage:
  python3 tools/check_netlist.py [--base origin/main]

Walks both files field by field. Must stay the same:
  - the structure: keys, length of lists
  - every number, true/false and null
  - in every text: the numbers (3,3 → 3.3 is fine), dates, designators and
    `code` spans
Allowed and only listed: changed words in texts, the date "generated", and the
routes of links in the drawing ("route", "route_badges"), as long as start and end
of each "route" stay the same ("route_badges" ends at the label, which may move).

Compares the keys as they are: against a ref before C5b, whose keys are still
German, it reports every renamed key.

Exit code 1 if anything else changed.
"""
import argparse
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from common import code_spans, die, git_show, identifiers, numbers, read, report  # noqa: E402

NETLIST = "hardware_design/assembly_plan/connections.json"
ROUTES = ("route", "route_badges")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--base", default="origin/main")
    args = ap.parse_args()
    old = git_show(args.base, NETLIST)
    if old is None:
        die(f"{NETLIST} does not exist at {args.base}")
    a, b = json.loads(old), json.loads(read(NETLIST))
    errors, info = [], {"texts": 0, "routes": 0}

    def walk(x, y, path):
        key = path.rsplit(".", 1)[-1].split("[")[0]
        if key in ROUTES:
            if x != y:
                info["routes"] += 1
                if key == "route" and not (x and y and x[0] == y[0] and x[-1] == y[-1]):
                    errors.append(f"{path}: route changed its start or end")
            return
        if key == "generated":
            return
        if type(x) is not type(y):
            errors.append(f"{path}: type {type(x).__name__} → {type(y).__name__}")
        elif isinstance(x, dict):
            if x.keys() != y.keys():
                errors.append(f"{path}: keys {sorted(set(x) ^ set(y))}")
            for k in x.keys() & y.keys():
                walk(x[k], y[k], f"{path}.{k}")
        elif isinstance(x, list):
            if len(x) != len(y):
                errors.append(f"{path}: length {len(x)} → {len(y)}")
            for i, (u, v) in enumerate(zip(x, y)):
                walk(u, v, f"{path}[{i}]")
        elif isinstance(x, str):
            if x != y:
                info["texts"] += 1
                for name, f in (("numbers", lambda s, lang: numbers(s, lang)),
                                ("designators", lambda s, lang: identifiers(s)),
                                ("code", lambda s, lang: code_spans(s))):
                    if f(x, "de") != f(y, "en"):
                        errors.append(f"{path}: {name} {f(x, 'de')} → {f(y, 'en')}\n"
                                      f"      old: {x[:140]}\n      new: {y[:140]}")
        elif x != y:
            errors.append(f"{path}: {x!r} → {y!r}")

    walk(a, b, "")
    code = report(errors, f"check_netlist against {args.base}")
    print(f"  (info) {info['texts']} texts changed, {info['routes']} routes in the drawing changed")
    sys.exit(code)


if __name__ == "__main__":
    main()
