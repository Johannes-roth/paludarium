# CLAUDE.md for `hardware_design/`

Project context for Claude in `hardware_design/`. Claude Code loads this file when it works here, the [main CLAUDE.md](../.claude/CLAUDE.md) in `.claude/` still applies.

## Where to find what

- **Assembly plan and machine-readable netlist:** [`assembly_plan/`](assembly_plan/README.md), generated from the connection table. After every change to the table run `python3 hardware_design/assembly_plan/build.py`, then `python3 src/firmware/tools/gen_pins.py` (the pin headers of firmware and watchdog), and commit the generated files of both along with it. If the script reports warnings, these are inconsistencies in the table. The CI checks both on every PR that changes the table (#255).
- **Soldering plan per perfboard:** [`board_layout/`](board_layout/README.md): where each part sits on the hole grid, cuts, wires and a checklist, `build.py` checks the layout against the nets in `board_<x>.json`, and these against the pins the connection table names (ESP32, MCP23017, board connectors). The nets of the GND pins, of `+3V3` on X27, of the sensor headers, the RTC and the small parts are written by hand: after a change there, update `board_<x>.json`. The dimensions of the parts are in `footprints.json`. After a change to a board or to the connection table run `python3 hardware_design/board_layout/build.py`.
- **What happens when a part fails:** [`failure_analysis.md`](failure_analysis.md).
- **What is ordered (Prio 1–4):** [`procurement/order_list.md`](procurement/order_list.md), compiled by hand from the parts lists of the connection table. It stays as ordered: a later order gets a file of its own, the next ones are [`procurement/order_board_connections.md`](procurement/order_board_connections.md) (E271) and [`procurement/order_prio5_6.md`](procurement/order_prio5_6.md).
- **Price matrix (modules at every retailer, small parts only at DigiKey since pass 3 (E130), filled in passes):** [`procurement/price_matrix.md`](procurement/price_matrix.md). How it is filled is at the bottom of the file. Check rules for every row, Octopart exports and check script in [`procurement/octopart/`](procurement/octopart/).

## Way of working

- **Orders:** “on hand” or “included” counts only once the user has checked. Before every order go through the section “So that nothing is missing” in the order list. A part comes into the concept only when it is available at at least two retailers for private customers and is not being phased out (E131).
