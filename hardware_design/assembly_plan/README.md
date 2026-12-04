---
type: topic
status: current
description: Interactive plan with all parts and connections and a machine-readable netlist, both generated automatically from the connection table.
decisions: [E86, E229]
---
# Assembly plan

An interactive plan of the whole device for building it: the parts look roughly like the real ones, every connection from the [connection table](../connection_table.md) is drawn in. It is **generated automatically from the connection table** and holds no information about the circuit of its own.

## Files

| File | What | Edit by hand? |
|---|---|---|
| [`assembly_plan.html`](assembly_plan.html) | The plan. One single file, works offline in the browser | no, generated |
| [`connections.json`](connections.json) | Machine-readable netlist: parts, connections, links with pins, check notes. Basis for the later KiCad schematic and the order list | no, generated |
| [`build.py`](build.py) | Reads the connection table and generates the two files above | yes |
| [`layout.json`](layout.json) | Display only: the zone of each board, where a part sits in the picture, what it looks like, which small parts are drawn with which part, on which board a part without designator sits (“board”), which parts sit outside the enclosure (“external”) or hang on a cable (“on_cable”), cables without a connection of their own in the table (e.g. X4 → matrix) | yes |
| [`template.html`](template.html) | Look and controls of the plan | yes |
| [`route.py`](route.py) | Orthogonal routing and size of the parts in the picture | yes |

## How the plan stays current

1. Change connections, pins and part values **only in the connection table**.
2. From the root of the repository: `python3 hardware_design/assembly_plan/build.py`
3. If a new part is added that should appear in the picture (module, IC, connector X…), it gets a place in `layout.json`, inside the zone of its board. Resistors, capacitors and diodes need none: they appear as small parts with the part on whose connection they sit. Every new designator also goes into the column “Parts” of its board in the section “Boards” of the table (E229).

The script reports **warnings** when the table is not consistent: connections without a recognized part, designators that appear in a connection but in no parts list (and the other way round), duplicate connection numbers, references in the pinouts to connections that do not exist, ESP32 pins used twice, parts without a link, zones in the layout without a group in the table, power connections (wire) without a current in “Signal / current”, connectors from the section “Connectors” without an external cable, designators on no board or on two boards of the section “Boards”, parts outside the zone of their board and parts in the zone of another board. The warnings also appear at the top right of the plan. With `--check` the script exits with error code 1 as soon as there are warnings.

## How the script reads the table

- **Boards** (E229) from the section “Boards”: the table of boards gives each designator its board, the table of board connectors the two boards of each connector. The zones of the plan are these boards. Devices outside the enclosure get the board “Out”, which has no zone.
- **Parts** it recognizes by their designators (U, Q, M, F, X, LS, JP) and by fixed names from `layout.json` → `aliases`, e.g. “ESP32 GPIO15” → U4, pin J1-8 or “`+5V`” → U1 (the 5 V converter).
- **Nets** such as `+5V` or `+12V_SW` are drawn as a link from the part that generates them (U1, Q1 …). Ground is a node of its own, shown as a ⏚ sign or as a link (see “Views”).
- **Small transistors** (BC547 etc.) are assigned to the part they switch (`owners` in `layout.json`), e.g. Q10 → Q9. The connection “MCP23017 GPB4 → Q10” (G21) therefore appears as MCP23017 → ATO switch.
- **Pins** are resolved for ESP32, MCP23017, ATtiny85 and the 74HCT245 and connected to the right leg in the picture.
- **Kind of connection:** supply or signal follows from the columns “Signal / current” and “Wiring”, the color from the voltage, the thickness from the wire cross-section. “switched” in the column “Relative to” is drawn dashed.
- **Current and “not via the breadboard”:** The highest current in “Signal / current” applies to the connection (“up to 1.8 A (peak 2.5 A)” → 2.5 A, “same as G26” is resolved). From 1 A (`BREADBOARD_A` in `build.py`) it gets an orange border, and so do an external cable with that much current at its connector and the ground sign of a part. The contacts and jumpers of a breadboard usually carry only approx. 1 A, such connections are wired directly on the breadboard too (E86). Connections inside a part (e.g. A08, the main 5 V line at the output of U1) have no line in the picture, the detail panel of the part lists them.
- **External cables** (list “cables” in `connections.json`): every link from a connector X… to a part that is “external” (device outside) or “on_cable” (module on a cable, e.g. the light sensor) in the layout, plus the cables from `layout.json`. The label comes from the section “Connectors” of the table or from the column “Wiring”. The order list checks against this list (rule 2).
- **Prio of the small parts:** If a row of the parts list has several designators and the same number of prio values (“R38, R39, R55, R56” with “2, 3, 6, 6”), each gets its own value, otherwise all get the smallest.

## Views

- **Orthogonal** (default): a path finder lays every link horizontally and vertically on an 8 px grid, around parts and labels. Two links never lie on the same track, unless they belong to the same net (same pin, e.g. the I²C bus, or the same distribution, e.g. 5 V from the converter U1). Crossings are allowed but avoided. `build.py` computes the routes (takes about half a minute) and stores them in `connections.json`.
- **Curved:** direct arcs from part to part, more compact but harder to follow.
- **Boards:** the buttons show one board or plate, or several. The first click shows only that board, further clicks add or remove one.
- **Ground** appears as a ⏚ sign on the part, as usual in schematics. The switch “Ground as link” instead shows every ground wire up to the star point. Ground links are routed last, so all other links lie the same in both cases.
- **“mark from 1 A”:** switches the orange border for connections from approx. 1 A on and off (default: on).
- **“5 V / 3.3 V as badge”:** hides the supply links from the 5 V converter and from the 3.3 V pin of the ESP32 and shows a badge on the part instead. For this view the routes are computed separately, so that the other links use the space that is freed.

## Limits

- The plan shows **what is connected to what** and on which board a part sits, not where it sits on its board. The board connectors (X6, X10, X25 …) are not drawn: a link that leaves a zone runs over one of them, its row in the table names it in “To” and “Wiring”, the pins are in the section “Boards”.
- Pull-ups, pull-downs and capacitors are not drawn one by one. They are in the detail panel of the part under “Small parts here” and in the remarks of the connection. For this level the schematic in KiCad will come.
- Connections with mixed content (e.g. F04: supply and I²C in one connector) are drawn as one link.
