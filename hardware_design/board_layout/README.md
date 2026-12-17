---
type: topic
status: current
description: Interactive soldering plan per perfboard (EPLZON full size) with the real dimensions of the parts, the cuts, the wires and ticks per item, checked against the nets of the connection table, so far a draft of board C that passes the check.
decisions: [E229, E271]
---
# Board layout

A soldering plan per perfboard (issue [#452](https://github.com/Johannes-roth/paludarium/issues/452)): where every part sits on the hole grid of the EPLZON board, where the copper is cut, which wires join what, and a list to tick off while soldering. Unlike the [assembly plan](../assembly_plan/README.md), which shows *what* is connected, this plan shows *where* it is soldered.

`build.py` checks the layout against the nets of the board: every pin of a net is connected to the others over strips, rails and wires, no two nets touch, no hole is used twice, no two parts sit on top of each other, at least three mounting holes stay reachable (a hole under the ESP32 or the RTC counts: they are pulled off their headers), and the parts are the ones the section “Boards” of the [connection table](../connection_table.md#boards-and-board-connectors-e229) puts on this board.

## Files

| File | What | Edit by hand? |
|---|---|---|
| [`board_c.html`](board_c.html) | The plan of board C. One file, works offline in the browser | no, generated |
| [`board_c.json`](board_c.json) | Board C: the parts with their footprint, the nets (each with its rows of the connection table) and the layout: placement, cuts, wires | yes |
| [`footprints.json`](footprints.json) | The perfboard (holes, strips, rails, mounting holes) and the dimensions of every part type, with the source and what is still measured on the part | yes |
| [`build.py`](build.py) | Checks every `board_*.json` and writes its page | yes |
| [`autolayout.py`](autolayout.py) | Draft help for board C: places the connectors along the edges, the grooves, the small parts and the wires (section “How the layout was made”). Writes into `board_c.json` | yes |
| [`template.html`](template.html) | Look and controls of the page | yes |

## How to use the page

The page works like the [assembly plan](../assembly_plan/README.md): tap something on the board, the panel on the right (at the bottom on a phone) shows what it joins, and there it is ticked off.

- **Top · parts:** the board from the side of the parts, only the parts. A colored ring marks a hole with a wire on the bottom.
- **Bottom · wires:** the board turned over (mirrored, as it lies in the hand): the copper strips, the cuts in red, the wires as straight lines colored by net (GND gray, 5 V amber, 3.3 V blue, signals green, the 12 V option purple). A dashed wire ends under a module and is soldered before the module is plugged in.
- **Panel of a part:** every pin with its hole, its net and how it is joined (“strip, then W12 → …”), the parts it leads to (tap to jump), what is measured before soldering, and the box “Soldered?”. “next open →” (or the arrow key) goes to the next open item in the order of soldering: cuts, wires under a module, lying parts, standing parts, sockets and headers, JST headers, solder points, wires. Space ticks, Esc closes.
- **Panel of a wire or a net:** both ends, the net with its rows of the connection table, the current and the smallest cross-section (E229).
- **Without a selection:** progress per kind of item, notes of the draft, errors of the check, what is measured, the assumptions, the mounting holes and the sources of the dimensions.
- **Prio, Modules, Option 12 V:** show only what a priority needs, hide ESP32 and RTC to see what is under them, hide the parts of the 12 V option. The ticks stay in the browser (local storage).

## How the layout is written (board_*.json)

- **Holes** are named by row and column as printed on the board: `J42`, `A5`. The rails are `W` (outer top), `X` (inner top), `Y` (inner bottom), `Z` (outer bottom).
- **Placement:** a part with many pins gets `at` (the hole of pin 1) and `rot` (0, 90, 180, 270, clockwise). A JST header also gets `style`: `side` (right angle) or `top` (straight). Two-lead parts get `pins`, e.g. `{"1": "A45", "2": "Z45"}`: lying when the holes are 3 or more apart, standing when they are neighbors. A diode names `A` and `K`.
- **Cuts:** `{"between": ["B", "C"], "cols": [3, 14]}` cuts the copper between rows B and C in columns 3 to 14 (one straight groove).
- **Wires:** `{"id": "W5", "a": "C45", "b": "B33"}`, one hole of its own at each end, on the bottom unless `side: "top"`. Optional `note`.
- **Made by `autolayout.py`:** `rails` names the net of each rail, `seed` and `auto_order` repeat the run that made the layout. After a change by hand, run `build.py` again: it checks the change.

## How the layout was made

- **Fixed parts:** the ESP32 on rows H and A (columns 42–63, USB at the right edge), the MCP23017 in its socket on F and E (columns 10–23), the RTC on row C (columns 29–36), X28 on the copper of port A, X31 on the power jumper pads at the left edge (rail X GND, rail Y +5V).
- **Connectors:** the other JST headers lie along the two long edges (pins on J or A), placed by simulated annealing so that each pin is as close as possible to the pins it is joined with.
- **Grooves:** where a connector pin and a pin of an IC or module meet in one column with different nets, a groove cuts the copper between H and I (top half) or B and C (bottom half). Where they carry the same net, the copper alone joins them.
- **Small parts and wires:** placed one by one where they need the fewest and shortest wires, many orders tried; every piece of a net keeps a free hole for its wire. Then the auto-wirer joins the pieces of every net.

## State

**Board C is a draft that passes the check, not yet checked by hand.** The notes on the page say what is still open: measuring the parts, pin 1 of the JST headers, and the long wires between the MCP23017 and the ESP32.

## Limits

- The dimensions come from datasheets; what the page marks “measure before soldering” is measured on the part before soldering.
- **Pin 1 of the JST headers** follows the KiCad footprints of JST (right angle: pin 1 at the right end when the opening faces up). Before soldering the first header, plug in a cable dry: the wire at the triangle of the plug must lie on the hole marked 1.
- The page draws wires as straight lines between their two holes. Where they run is up to the person soldering.
