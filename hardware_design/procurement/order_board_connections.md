---
type: topic
status: current
description: Next order after E271, all at Reichelt, the pluggable terminals X34, X35 (both plugged in from the side, X2 stays the screw terminal on hand), the output socket of the circulation pump X17 the small parts still open from the first order (27 kΩ, 33 Ω) and the fuses used up while building the power supply (T2A, T3.15A), why these Phoenix variants, what is already on hand and what the first order list says differently now.
decisions: [E131, E271]
---
# Order: connections of the boards (E271)

A new order, separate from the [order list Prio 1–4](order_list.md): that list shows what was ordered and stays as it was, only its section “Later, not in this order” is kept up to date for the later priorities. The reference designators refer to the [connection table](../connection_table.md), the reasons are in [E271](../../project/decisions.md). Before ordering, go through “So that nothing is missing” in the order list as for every order.

**Pluggable terminal** (Phoenix Contact COMBICON): a header is soldered onto the board, the wires are screwed into a plug, and the plug is pulled off as a whole.

**Why these variants:** Phoenix names its parts after a scheme, each part of the name is one choice.

| Choice | Options | Taken | Why |
|---|---|---|---|
| Series (size) | MC 1,5 (3.81 mm, 8 A), **MSTB 2,5** (5.08 mm, 12 A, up to 2.5 mm²), PC 4 (7.62 mm, 20 A), PC 5 (7.62 mm, up to 41 A) | MSTB 2,5 for X34, X35. X2 stays the screw terminal MKDS 3/2-5,08 (24 A), on hand | Only 5.08 mm and 7.62 mm are exactly two and three holes of the perfboard, 3.5 mm and 3.81 mm do not fit the 2.54 mm grid. 12 A per pole is enough behind the fuses (at most 6.5 A, the power ground on two poles). PC 5 and PC 4 are not available at Reichelt, X2 is pulled only when the power board comes out (user, 15.12.2026) |
| Direction of plugging | without “V”: **from the side**, plug parallel to the board, the header (MSTBA) has angled pins. With “V” (MSTBVA): from the top | **from the side** (MSTBA …-G) | wish of the user (15.12.2026): the cable leaves flat to the side, the screws of the plug face up and stay reachable |
| Locking | **-ST** plain, -STF plug with two flange screws, the header then -GF with the threads for them | **ST** with G, no flange | Reichelt has no flange variant (user, 15.12.2026). Instead the plug is pushed in fully and the cable tied down next to it (strain relief, build notes in the connection table) |
| Wire connection | **screw**, or FKC/FKCS/FK-MCP with a push-in spring | screw | Push-in in 5.08 mm is not at Reichelt. Same as every terminal of the device, ferrules (MA11) |
| Not needed | DFK (feed-through through a panel), IC (inverted: pins in the plug, the header has the sockets, does not mate with MSTBA), EX, colors | – | |

## To order

Everything at Reichelt (user, 15.12.2026), article names and prices of Reichelt as of 15.12.2026, incl. VAT, plus shipping.

| Ref. | What | Type | Reichelt | Qty | Prio | Note |
|---|---|---|---|---|---|---|
| X34 | Power to the plate of the loads, plug 8-pin, 5.08 mm | Phoenix Contact MSTB 2,5/8-ST-5,08 (1757077) | MSTB 8-ST 5,08, €5.20 | 1 | 2 | 12 A per pole, up to 2.5 mm² |
| X34 | Header 8-pin, angled | Phoenix Contact MSTBA 2,5/8-G-5,08 (1757307) | MSTBA 8-G 5,08, €1.99 | 1 | 2 | |
| X35 | Power board ↔ board G, plug 3-pin, 5.08 mm | Phoenix Contact MSTB 2,5/3-ST-5,08 (1757022) | MSTB 3-ST 5,08, €1.99 | 2 | 4 | One plug at each end of the cable |
| X35 | Header 3-pin, angled | Phoenix Contact MSTBA 2,5/3-G-5,08 (1757255) | MSTBA 3-G 5,08, €0.92 | 2 | 4 | One header on each board |
| X15, X16, X17 | Output sockets CO2, fogger, circulation pump | Panel-mount socket barrel connector 5.5 × 2.1 mm, Goobay 11135 | GOOBAY 11135, €1.30 | 4 | 2 | One spare. Replaces the Switchcraft 721A of the order list at X15, X16 (user, 15.12.2026), the two 721A stay as spares. Body zinc alloy, insulation ABS, 12 V, 5 A, mounted with a nut, solder lugs, third lug (switch contact) stays free. After delivery measure whether the body is connected to the outer contact (open question “Enclosure material and DC barrel sockets”). Label X17 “PUMP 5 V” (E80) |
| – | Barrel plug for the pump cable | Barrel plug 5.5 × 2.1 mm to solder, with strain relief sleeve | GOOBAY 11114, €0.43 | 1 | 3 | After the USB plug is cut off (G18). 1.0 A, the pump draws up to 0.6 A |
| R63, R65 | Divider resistor, top | 27 kΩ, metal film 1 %, 0207 | METALL 27,0K, €0.07 | 4 | 2 | Two needed, two spare. Open since the first order (order list, “Already on hand”). 0.6 W instead of 0.25 W, same size |
| – | Series resistor matrix, only if needed | 33 Ω, metal film 1 %, 0207 | METALL 33,0, €0.07 | 2 | 1 | For image errors of the matrix (D12), not in the assortment. Cheap, so it comes along |
| F6 | Fuse 2 A **time-delay**, 5 × 20 mm, 250 V, glass | ESKA 522.020 | ESKA 522.020, €0.41 | 2 | 1 | One of the two ordered was used up while building the power supply (user, 15.12.2026): the one left is in F6, no spare |
| F1, F3, F5 | Fuse 3.15 A **time-delay**, 5 × 20 mm, 250 V, glass | Littelfuse 02183.15MXP | LITT 02183.15MXP, €0.68 | 2 | 1 | One of the four ordered was used up (user, 15.12.2026): the three left are in F1, F5 and, from Prio 6 on, F3 (E270), no spare. The two spares for F3 in the later priorities of the order list stay |

Littelfuse 213 (as the first order) is not at Reichelt: fuses of other makers blow somewhat faster or slower, another maker works as long as it is time-delay (T), 5 × 20 mm and 250 V. The Phoenix order numbers of the plug–header pairs come from the product pages at Reichelt (15.12.2026): check in the cart that each one is named there. MSTB 2,5 is a standard series of Phoenix Contact, also at DigiKey and Mouser (E131).

**Before soldering the headers:** the pins of MSTBA are 1 × 1 mm, Phoenix gives a hole of 1.4 mm (datasheet MSTBA 2,5/3-G-5,08): they do not go into the holes of the perfboard. Drill the holes of the headers open to 1.4–1.5 mm (drill bit in the order list, “Tools”). The header is somewhat longer than poles × 5.08 mm, leave room at both ends.

## Already on hand or from the workshop

- **Ferrules 0.34 mm²** for the cores of X36, X37 (AWG 22) in the screw terminals of the modules (MA11) and **heat-shrink tubing** for the joint of R65 and the core of X36 (G48): on hand (user, 15.12.2026). Check that the ferrules for 0.34 mm² (usually turquoise) are among them, else Reichelt CIMCO 187205.
- **Crimping tool for JST-XH:** on hand (user, 15.12.2026).
- **JST-XH** for X36 (5-pin), X37 (2-pin, E273) and X32, X33 (now on board C): from the JTAREA set ([order list](order_list.md)).
- **Socket header for U12** on board G, as U1 on the power board: from the pin header set. Check that a socket header of the right length is in it.
- **Ferrules** for every stranded wire in a terminal (MA11): on hand (order list, “External cables and mating connectors”). Check that there are enough for 0.5 mm² up to 2.5 mm².

## What the order list says differently now

Not needed any more: the **10 µF capacitor** for the Arduino Uno as programmer, dropped with the Leonardo (E239).

The order of the order list stays unchanged, these points of it no longer apply since E271:

- **X15, X16** are Goobay 11135 instead of Switchcraft 721A (above), the 721A stay as spares.
- **X17** is no JST-XH plug any more (rows “Crimping tool for JST-XH” and “External cables and mating connectors”), but the barrel socket above.
- **X22** (in “External cables and mating connectors”) is dropped: the Peltier cable goes directly into the screw terminals of the socket of the polarity relay K1 (E273).
