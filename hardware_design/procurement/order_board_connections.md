---
type: topic
status: current
description: Next order after E271, at Reichelt, and the pluggable terminals X34, X35 as black Molex Eurostyle at DigiKey (E274, plugged in from the side, X2 stays the screw terminal on hand), the output socket of the circulation pump X17 the small parts still open from the first order (27 kΩ, 33 Ω) and the fuses used up while building the power supply (T2A, T3.15A), why these variants, what is already on hand and what the first order list says differently now.
decisions: [E131, E271, E274]
---
# Order: connections of the boards (E271)

A new order, separate from the [order list Prio 1–4](order_list.md): that list shows what was ordered and stays as it was, only its section “Later, not in this order” is kept up to date for the later priorities. The reference designators refer to the [connection table](../connection_table.md), the reasons are in [E271](../../project/decisions.md). Before ordering, go through “So that nothing is missing” in the order list as for every order.

**Pluggable terminal:** a header is soldered onto the board, the wires are screwed into a plug, and the plug is pulled off as a whole.

**X34 and X35 come from DigiKey** (E274): black Molex Eurostyle, ordered together with Prio 5 and 6 ([order Prio 5 and 6](order_prio5_6.md)). The Phoenix terminals of the Reichelt order below stay as spares. Plug and header always of the same maker, a Molex plug is not plugged onto a Phoenix header.

| Choice | Taken | Why |
|---|---|---|
| Pitch | 5.08 mm | Only 5.08 mm and 7.62 mm are exactly two and three holes of the perfboard |
| Plug | Molex 39530 (screws, the wires leave opposite the mating face) | 15 A per pole, wires up to AWG 12. Enough behind the fuses (at most 6.5 A, the power ground on two poles) |
| Header | Molex 39532, angled: **plugged in from the side** | wish of the user (15.12.2026): the cable leaves flat to the side, the screws of the plug face up and stay reachable |
| Flange | none | Instead the plug is pushed in fully and the cable tied down next to it (strain relief, build notes in the connection table) |
| Color | black | wish of the user (18.12.2026, E274) |
| X2 | stays the screw terminal MKDS 3/2-5,08 (24 A, green), on hand | The 5.08 mm screw terminals of Molex reach only 13.5–17.5 A, X2 needs at least 20 A |

| Ref. | What | Molex | DigiKey | Qty | Prio |
|---|---|---|---|---|---|
| X34 | Plug 8-pin | 39530-0008 | WM7823-ND | 1 | 2 |
| X34 | Header 8-pin, angled | 39532-1008 | 23-0395321008-ND | 1 | 2 |
| X35 | Plug 3-pin, one at each end of the cable | 39530-0003 | WM7820-ND | 2 | 4 |
| X35 | Header 3-pin, angled, one on each board | 39532-1003 | WM7846-ND | 2 | 4 |

DigiKey numbers from the web search (18.12.2026): check in the cart that each one is the Molex number above and black.

## Ordered at Reichelt

Sent (user, 18.12.2026). Article names and prices of Reichelt as of 15.12.2026, incl. VAT, plus shipping. The Phoenix terminals were already in it when X34 and X35 changed to Molex (E274): they stay as spares.

| Ref. | What | Type | Reichelt | Qty | Prio | Note |
|---|---|---|---|---|---|---|
| X34 | Power to the plate of the loads, plug 8-pin, 5.08 mm | Phoenix Contact MSTB 2,5/8-ST-5,08 (1757077) | MSTB 8-ST 5,08, €5.20 | 1 | 2 | 12 A per pole, up to 2.5 mm². **Spare since E274**, X34/X35 are Molex (above) |
| X34 | Header 8-pin, angled | Phoenix Contact MSTBA 2,5/8-G-5,08 (1757307) | MSTBA 8-G 5,08, €1.99 | 1 | 2 | **Spare since E274**, X34/X35 are Molex (above) |
| X35 | Power board ↔ board G, plug 3-pin, 5.08 mm | Phoenix Contact MSTB 2,5/3-ST-5,08 (1757022) | MSTB 3-ST 5,08, €1.99 | 2 | 4 | One plug at each end of the cable. **Spare since E274**, X34/X35 are Molex (above) |
| X35 | Header 3-pin, angled | Phoenix Contact MSTBA 2,5/3-G-5,08 (1757255) | MSTBA 3-G 5,08, €0.92 | 2 | 4 | One header on each board. **Spare since E274**, X34/X35 are Molex (above) |
| X15, X16, X17 | Output sockets CO2, fogger, circulation pump | Panel-mount socket barrel connector 5.5 × 2.1 mm, Goobay 11135 | GOOBAY 11135, €1.30 | 4 | 2 | One spare. Replaces the Switchcraft 721A of the order list at X15, X16 (user, 15.12.2026), the two 721A stay as spares. Body zinc alloy, insulation ABS, 12 V, 5 A, mounted with a nut, solder lugs, third lug (switch contact) stays free. After delivery measure whether the body is connected to the outer contact (open question “Enclosure material and DC barrel sockets”). Label X17 “PUMP 5 V” (E80) |
| – | Barrel plug for the pump cable | Barrel plug 5.5 × 2.1 mm to solder, with strain relief sleeve | GOOBAY 11114, €0.43 | 1 | 3 | After the USB plug is cut off (G18). 1.0 A, the pump draws up to 0.6 A |
| R63, R65 | Divider resistor, top | 27 kΩ, metal film 1 %, 0207 | METALL 27,0K, €0.07 | 4 | 2 | Two needed, two spare. Open since the first order (order list, “Already on hand”). 0.6 W instead of 0.25 W, same size |
| – | Series resistor matrix, only if needed | 33 Ω, metal film 1 %, 0207 | METALL 33,0, €0.07 | 2 | 1 | For image errors of the matrix (D12), not in the assortment. Cheap, so it comes along |
| F6 | Fuse 2 A **time-delay**, 5 × 20 mm, 250 V, glass | ESKA 522.020 | ESKA 522.020, €0.41 | 2 | 1 | One of the two ordered was used up while building the power supply (user, 15.12.2026): the one left is in F6, no spare |
| F1, F3, F5 | Fuse 3.15 A **time-delay**, 5 × 20 mm, 250 V, glass | Littelfuse 02183.15MXP | LITT 02183.15MXP, €0.68 | 2 | 1 | One of the four ordered was used up (user, 15.12.2026): the three left are in F1, F5 and, from Prio 6 on, F3 (E270), no spare. The two spares for F3 in the later priorities of the order list stay |

Littelfuse 213 (as the first order) is not at Reichelt: fuses of other makers blow somewhat faster or slower, another maker works as long as it is time-delay (T), 5 × 20 mm and 250 V.

**Before soldering the headers:** the pins of such headers are often about 1 × 1 mm and do not go into the holes of the perfboard. Try one pin first, if needed drill the holes open to 1.4–1.5 mm (drill bit in the order list, “Tools”). The header is somewhat longer than poles × 5.08 mm, leave room at both ends.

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
- **X22** (in “External cables and mating connectors”) is dropped: the Peltier cable goes directly into the screw terminals A and B of the relay breakout (E273).
