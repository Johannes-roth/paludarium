---
type: topic
status: current
description: Interactive soldering plan per perfboard (EPLZON full size) with the real dimensions of the parts, the cuts, the wires and a checklist, checked against the nets of the connection table, so far a draft of board C.
decisions: [E229, E271]
---
# Board layout

A soldering plan per perfboard (issue [#452](https://github.com/Johannes-roth/paludarium/issues/452)): where every part sits on the hole grid of the EPLZON board, where the copper is cut, which wires join what, and a list to tick off while soldering. Unlike the [assembly plan](../assembly_plan/README.md), which shows *what* is connected, this plan shows *where* it is soldered.

`build.py` checks the layout against the nets of the board: every pin of a net is connected to the others over strips, rails and wires, no two nets touch, no hole is used twice, no two parts sit on top of each other, at least three mounting holes stay free, and the parts are the ones the section “Boards” of the [connection table](../connection_table.md#boards-and-board-connectors-e229) puts on this board.

## Files

| File | What | Edit by hand? |
|---|---|---|
| [`board_c.html`](board_c.html) | The plan of board C. One file, works offline in the browser | no, generated |
| [`board_c.json`](board_c.json) | Board C: the parts with their footprint, the nets (each with its rows of the connection table) and the layout: placement, cuts, wires | yes |
| [`footprints.json`](footprints.json) | The perfboard (holes, strips, rails, mounting holes) and the dimensions of every part type, with the source and what is still measured on the part | yes |
| [`build.py`](build.py) | Checks every `board_*.json` and writes its page | yes |
| [`autolayout.py`](autolayout.py) | Draft help: places the small parts that are not placed by hand and wires what the copper does not join, tries many orders and keeps the one with the fewest wires. Writes into `board_*.json` | yes |
| [`template.html`](template.html) | Look and controls of the page | yes |

## How to use the page

- **Top / Bottom:** the board from the side of the parts, or turned over (mirrored) with the copper strips and the cuts.
- **Modules:** hides ESP32 and RTC, to see what sits under them.
- **Steps:** the order of soldering: cuts, wires under the modules, lying parts, standing parts, sockets, connectors, wires. Each item can be ticked; the ticks stay in the browser (local storage). A tap on an item lights it up on the board. The filter “Prio ≤ n” shows only what a priority needs.
- **Nets:** every net with its rows of the connection table, the highest current, and how it may be made: copper trace or wire with the smallest cross-section (all nets of board C stay below 3 A, so a trace is fine everywhere, E229).
- **Checks:** errors of the check, what is measured on the parts before soldering, the assumptions, and the free mounting holes.

## How the layout is written (board_*.json)

- **Holes** are named by row and column as printed on the board: `J42`, `A5`. The rails are `W` (outer top), `X` (inner top), `Y` (inner bottom), `Z` (outer bottom).
- **Placement:** a part with many pins gets `at` (the hole of pin 1) and `rot` (0, 90, 180, 270, clockwise). A JST header also gets `style`: `side` (right angle) or `top` (straight). Two-lead parts get `pins`, e.g. `{"1": "A45", "2": "Z45"}`: lying when the holes are 3 or more apart, standing when they are neighbors. A diode names `A` and `K`.
- **Cuts:** `{"between": ["B", "C"], "cols": [3, 14]}` cuts the copper between rows B and C in columns 3 to 14 (one straight groove).
- **Wires:** `{"id": "W5", "a": "C45", "b": "B33"}`, one hole of its own at each end. Optional `side: "bottom"` and `note`.
- **Placed by hand:** a placement or wire with `"hand": true` stays when `autolayout.py` runs, everything else is placed again. `rails` names the net each rail carries for the auto-wirer, `auto_order` is the order of the parts it kept.

## State

**Board C is a draft and not ready to solder.** With the parts and connectors of the connection table the full-size board is full: the page lists what does not fit yet, the options are in [open_questions](../../project/open_questions.md) (“Board C does not fit on one EPLZON board”). The small parts and the wires of the draft were placed by a script that tries many orders and keeps the one with the fewest wires; after the decision they are placed again, and checked by hand.

## Limits

- The dimensions come from datasheets; what is marked “measure” in the tab Checks is measured on the part before soldering.
- **Pin 1 of the JST headers** follows the KiCad footprints of JST (right angle: pin 1 at the right end when the opening faces up). Before soldering the first header, plug in a cable dry: the wire at the triangle of the plug must lie on the hole marked 1.
- The page draws wires as arcs between their two holes. Where they run is up to the person soldering.
