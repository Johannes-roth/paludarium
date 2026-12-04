---
type: topic
status: current
description: Interactive plan with all parts and connections and a machine-readable netlist, both generated automatically from the connection table.
decisions: [E86, E229]
---
# Assembly plan

An interactive plan of the whole device for building it: the parts look roughly like the real ones, every connection from the [connection table](../connection_table.md) is drawn in. It is **generated automatically from the connection table** and holds no information about the circuit of its own. It shows the **target state** of the device: what is built differently for a test (breadboard, supplied cables on pin headers) is not drawn (user, 04.12.2026).

## Files

| File | What | Edit by hand? |
|---|---|---|
| [`assembly_plan.html`](assembly_plan.html) | The plan. One single file, works offline in the browser | no, generated |
| [`connections.json`](connections.json) | Machine-readable netlist: parts, connections, links with pins, check notes. Basis for the later KiCad schematic and the order list | no, generated |
| [`build.py`](build.py) | Reads the connection table and generates the two files above | yes |
| [`layout.json`](layout.json) | Display only: the order of the parts on each board (a grid per board), the order of the boards (“arrangement”), the side on which each half of a board connector sits (“connector_sides”), which parts sit on the wall and which devices outside on which side, what a part looks like, which small parts are drawn with which part, on which board a part without designator sits (“board”), which parts sit outside the enclosure (“external”) or hang on a cable (“on_cable”), cables without a connection of their own in the table (e.g. X4 → matrix). No coordinates: `build.py` computes them | yes |
| [`template.html`](template.html) | Look and controls of the plan | yes |
| [`route.py`](route.py) | Orthogonal routing and size of the parts in the picture | yes |

## How the plan stays current

1. Change connections, pins and part values **only in the connection table**.
2. From the root of the repository: `python3 hardware_design/assembly_plan/build.py`
3. If a new part is added that should appear in the picture (module, IC, connector X…), it gets an entry in “parts” of `layout.json` and a cell in the grid of its board (“zones”), a device outside a place in “outside”. A new board connector gets one side per half in “connector_sides”. Resistors, capacitors and diodes need none: they appear as small parts with the part on whose connection they sit, and in the view “Small parts” in their line. Every new designator also goes into the column “Parts” of its board in the section “Boards” of the table (E229).

The script reports **warnings** when the table is not consistent: connections without a recognized part, designators that appear in a connection but in no parts list (and the other way round), duplicate connection numbers, references in the pinouts to connections that do not exist, ESP32 pins used twice, parts without a link, zones in the layout without a group in the table, power connections (wire) without a current in “Signal / current”, connectors from the section “Connectors” without an external cable, designators on no board or on two boards of the section “Boards”, parts outside the zone of their board, parts in the zone of another board, small parts whose place in the line the table does not say and small parts that would be drawn at a part on another board. The warnings also appear at the top right of the plan. With `--check` the script exits with error code 1 as soon as there are warnings.

## How the plan is laid out (issue #274)

`build.py` computes every position, so that the distances are the same everywhere (“spacing” in `layout.json`):
- **On a board** the parts sit in a grid, with the same margin “pad” to the edge of the board on every side and equal gaps between the columns and between the rows. A cell can hold several parts on top of each other.
- **The boards** are arranged in bands from top to bottom roughly like in the enclosure ([enclosure](../../industrial_design/enclosure.md), “Where the boards go”): at the top the HMI board E (bridge), the matrix board D and the plate of the sensors SP, in the middle the power board AB and the controller board C, at the bottom the plate of the loads LP and board G. The boards of a band have the same height, all bands the same width, between two boards there is always “zone_gap”.
- **The enclosure wall** is a dashed frame around the boards. The sockets on the wall (X1, X15, X16, X20, X21) sit on it, the devices outside sit beyond it: the power supply on the left, the matrix at the top, the sensors on the right, the loads at the bottom. On each side they are sorted so that each sits as close as possible to what it hangs on.
- **Links inside a board** stay on it as far as possible, the path finder pays extra for leaving it.

## How the script reads the table

- **Boards** (E229) from the section “Boards”: the table of boards gives each designator its board, the table of board connectors the two boards of each connector. The zones of the plan are these boards. Devices outside the enclosure get the board “Out”, which has no zone.
- **Parts** it recognizes by their designators (U, Q, M, F, X, LS, JP) and by fixed names from `layout.json` → `aliases`, e.g. “ESP32 GPIO15” → U4, pin J1-8 or “`+5V`” → U1 (the 5 V converter).
- **Nets** such as `+5V` or `+12V_SW` are drawn as a link from the part that generates them (U1, Q1 …). Ground is a node of its own, shown as a ⏚ sign or as a link (see “Views”).
- **Board connectors** (E229) from the section “Boards”: every connector between two boards (X6, X10, X25–X31) appears as two halves, one on each board, the cable between them as a thick gray line with its number of pins. A link from a part on one board to a part on another runs to the pin of the half on its board, over the cable and from the pin of the other half on. Which connector and pin: the pin table of the connector lists the connection under “No.”, the connector joins the two boards, or joins one of them and names the part on the other side in the pin table (U13 on the plate of the loads over X30 to board G), or is the only one that lists the connection. A supply without a No. in the pin table runs over the pin whose “Signal” names its net (`+5V` from U1 over X31 to board C). Signal ground runs from board to board over the GND pins of the connectors to the star point on the power board, preferably over the connector that also carries the supply (X31, X27); power ground (column “Wiring” says wire or mm²) stays a wire. Connections of prio “Option” are not split. If a link runs between two boards that a connector joins, without running over it, the script warns, unless the column “Wiring” says “wire”.
- **Small parts in their lines** (issue #271): how the table writes a part in series or a branch is in “How to read this table” of the [connection table](../connection_table.md#how-to-read-this-table). `build.py` puts every R, C, D and small transistor on the link of its board in its row (`small_items` in `connections.json`), with the end it is close to and its order from there, so that a branch sits next to its pin and a part in series between its neighbors (B07 from Q1: R2, Q2, R4 to GND, R3). A small transistor sits in the line to the part it switches, the parts of rows inside it (G22: Q10 → R44 → Q9 gate) between the two. A part of a row without a link on its board goes next to its part (R1, C3, C4 between pins of Q1), a part of another line at a small transistor becomes a branch there (R31 from Q6 to `+12V_F1`).
- **Small transistors** (BC547 etc.) are assigned to the part they switch (`owners` in `layout.json`), e.g. Q10 → Q9. The connection “MCP23017 GPB4 → Q10” (G21) therefore appears as MCP23017 → ATO switch.
- **Pins** are resolved for ESP32, MCP23017, ATtiny85 and the 74HCT245 and connected to the right leg in the picture.
- **Kind of connection:** supply or signal follows from the columns “Signal / current” and “Wiring”, the color from the voltage, the thickness from the wire cross-section. “switched” in the column “Relative to” is drawn dashed.
- **Current and “as wire”:** The highest current in “Signal / current” applies to the connection (“up to 1.8 A (peak 2.5 A)” → 2.5 A, “same as G26” is resolved). From 3 A (`WIRE_A` in `build.py`) it gets a red border, and so do an external cable with that much current at its connector and the ground sign of a part: such a connection runs as wire in its cross-section, not over a copper trace or a board connector (E86, E229). The limit of approx. 1 A of a breadboard belongs to the tests and is not marked (target state). Connections inside a part (e.g. A08, the main 5 V line at the output of U1) have no line in the picture, the detail panel of the part lists them.
- **Socket of a module on a plate** (E230): a row with “X32 → U13” (a JST connector, then a module on another board or plate) makes X32 the socket of U13. Every link from the board of X32 to U13 then runs over X32 and its cable, also in rows that name only U13 (the I²C bus in C07). The pin at the socket comes from its pin table (“X32, X33 · …” in the section “Connectors”, column “No.”, for a row with supply and ground the GND row for ground), a row without a pin there gives a warning.
- **External cables** (list “cables” in `connections.json`): every link from a connector X… to a part that is “external” (device outside) or “on_cable” (module on a cable, e.g. the light sensor) in the layout, plus the cables from `layout.json`. The label comes from the section “Connectors” of the table or from the column “Wiring”. The order list checks against this list (rule 2).
- **Prio of the small parts:** If a row of the parts list has several designators and the same number of prio values (“R38, R39, R55, R56” with “2, 3, 6, 6”), each gets its own value, otherwise all get the smallest.

## Views

- **Orthogonal** (default): a path finder lays every link horizontally and vertically on an 8 px grid, around parts and labels. Two links never lie on the same track, unless they belong to the same net (same pin, e.g. the I²C bus, or the same distribution, e.g. 5 V from the converter U1). Crossings are allowed but avoided. `build.py` computes the routes (takes about half a minute) and stores them in `connections.json`.
- **Curved:** direct arcs from part to part, more compact but harder to follow.
- **Boards:** the buttons show one board or plate, or several. The first click shows only that board, further clicks add or remove one.
- **Board cables:** the switch shows or hides the cables between the halves of the board connectors. Pin 1 of one half is pin 1 of the other (cables 1:1, [rules for the board connectors](../connection_table.md#boards-and-board-connectors-e229)), the numbers stand on each half at the side of the cable.
- **Way over the connectors:** tapping a link lights it up together with its continuation behind each board connector (same pin on the other half, same connection) and lists the way in the panel, e.g. U4 GPIO42 → X26 pin 2 on board C, cable, X26 pin 2 on board D → U6 pin 8. Tapping a half lights up both halves with their links, its panel has a pin table with what each pin meets on both boards, a GND pin without a link of its own goes to the ground rail.
- **Ground** appears as a ⏚ sign on the part, as usual in schematics. The switch “Ground as link” instead shows every ground wire up to the star point, the signal ground over the GND pins of the board connectors. Ground links are routed last, so all other links lie the same in both cases.
- **“wire from 3 A”:** switches the red border for connections from approx. 3 A on and off (default: on).
- **Small parts:** the switch draws every resistor, capacitor, diode and small transistor in its line, in the order in which it is soldered. In series it lies on the line, a branch leaves on a short stub to ⏚, to a supply or to another pin, on the side with fewer links in the way; a small transistor with its emitter to GND carries a ⏚. A part between two pins of a part stands as a list next to it. Tapping one shows its value, where it sits and its rows. The search finds it by its designator (R47) while the view is on.
- **“5 V / 3.3 V as badge”:** hides the supply links from the 5 V converter and from the 3.3 V pin of the ESP32 and shows a badge on the part instead. For this view the routes are computed separately, so that the other links use the space that is freed.

## Limits

- The plan shows **what is connected to what**, on which board a part sits and over which board connector a link leaves its board. Where a part sits on its board is only roughly right: the grid keeps related parts close, the real placement follows when the board is built.
- The view “Small parts” shows in which line and in which order the small parts sit, not where on the board: on short links the symbols sit close together (zoom in or tap). With “5 V / 3.3 V as badge” the small parts of the hidden links stand as a list next to their part. The schematic in KiCad will show each part with every pin.
- Connections with mixed content (e.g. F04: supply and I²C in one connector) are drawn as one link.
