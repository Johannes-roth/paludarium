---
type: topic
status: current
description: Next order after E271, the pluggable terminals X2, X34, X35 (all plugged in from the side), the output socket of the circulation pump X17 the small parts still open from the first order (27 kΩ, 33 Ω) and the fuses used up while building the power supply (T2A, T3.15A), why these Phoenix variants, what is already on hand and what the first order list says differently now.
decisions: [E131, E271]
---
# Order: connections of the boards (E271)

A new order, separate from the [order list Prio 1–4](order_list.md): that list shows what was ordered and stays as it was, only its section “Later, not in this order” is kept up to date for the later priorities (U19, C19, C20 for Prio 6 are there). The reference designators refer to the [connection table](../connection_table.md), the reasons are in [E271](../../project/decisions.md). Before ordering, go through “So that nothing is missing” in the order list as for every order.

**Pluggable terminal** (Phoenix Contact COMBICON): a header is soldered onto the board, the wires are screwed into a plug, and the plug is pulled off as a whole.

**Why these variants:** Phoenix names its parts after a scheme, each part of the name is one choice.

| Choice | Options | Taken | Why |
|---|---|---|---|
| Series (size) | MC 1,5 (3.81 mm, 8 A), **MSTB 2,5** (5.08 mm, 12 A, up to 2.5 mm²), PC 4 (7.62 mm, 20 A), **PC 5** (7.62 mm, plug 41 A, header 32 A, up to 6 mm²) | MSTB 2,5 for X34, X35, PC 5 for X2 | 5.08 mm and 7.62 mm are exactly two and three holes of the perfboard. 12 A per pole is enough behind the fuses (at most 6.5 A, the power ground on two poles). X2 must carry 20 A: PC 4 has exactly 20 A and no reserve, PC 5 has |
| Direction of plugging | without “V”: **from the side**, plug parallel to the board, the header has angled pins. With “V” (MSTBV, PCV): from the top | **from the side** (MSTB …-GF, PC 5/…-GF) | wish of the user (15.12.2026): the cable leaves flat to the side, the screws of the plug face up and stay reachable |
| Locking | -ST plain, **-STF** plug with two flange screws, the header then **-GF** with the threads for them | STF with GF | the flange screws hold the plug, a loose plug at 6.5 A gets hot (MA11). For PC 5 the plug is called STF1, the datasheet of the header names the pair |
| Wire connection | **screw**, or FKC/FKCS with a push-in spring | screw | same as every terminal of the device, ferrules (MA11) |
| Not needed | DFK (feed-through through a panel), I… (inverted: pins in the plug), EX, colors | – | |

## To order

| Ref. | What | Type | Qty | Prio | Note |
|---|---|---|---|---|---|
| X2 | Power input, plug and header 2-pin, 7.62 mm | Phoenix Contact PC 5/2-STF1-7,62 (1777833, 41 A) and PC 5/2-GF-7,62 (1720796, 32 A) | 1 each | 1 | Replaces the screw terminal MKDS 3/2-5,08 of the order list (not soldered in, user, 15.12.2026). Up to 6 mm² per pole, the 2.5 mm² of W1 fit |
| X34 | Power to the plate of the loads, plug and header 8-pin, 5.08 mm | Phoenix Contact MSTB 2,5/8-STF-5,08 and MSTB 2,5/8-GF-5,08 | 1 each | 2 | 12 A per pole, up to 2.5 mm² |
| X35 | Power board ↔ board G, plug and header 3-pin, 5.08 mm | Phoenix Contact MSTB 2,5/3-STF-5,08 and MSTB 2,5/3-GF-5,08 | 2 each | 4 | One header on each board, one plug at each end of the cable |
| X17 | Output socket circulation pump | Panel-mount socket barrel connector, plastic, as X15 (Switchcraft 721A, 5.5 × 2.1 mm) | 1 | 3 | Label “PUMP 5 V” (E80) |
| R63, R65 | Divider resistor, top | 27 kΩ, 0.25 W, metal film 1 % | 4 | 2 | Two needed, two spare. Open since the first order: not in the assortment, the workshop was not checked (order list, “Already on hand”). Until they arrive: 22 kΩ + 4.7 kΩ in series (order list) |
| – | Series resistor matrix, only if needed | 33 Ω, 0.25 W, metal film 1 % | 2 | 1 | For image errors of the matrix (D12), not in the assortment. Cheap, so it comes along |
| – | Barrel plug for the pump cable | Barrel plug 5.5 × 2.1 mm to solder, matching X17 | 1 | 3 | After the USB plug is cut off (G18) |
| F6 | Fuse 2 A **time-delay**, 5 × 20 mm, 250 V | Littelfuse **0213002.MXP** (DigiKey F3085-ND) | 2 | 1 | One of the two ordered was used up while building the power supply (user, 15.12.2026): the one left is in F6, no spare |
| F1, F3, F5 | Fuse 3.15 A **time-delay**, 5 × 20 mm, 250 V | Littelfuse **02133.15MXP** (DigiKey F3086-ND) | 2 | 1 | One of the four ordered was used up (user, 15.12.2026): the three left are in F1, F5 and, from Prio 6 on, F3 (E270), no spare. The two spares for F3 in the later priorities of the order list stay |

Fuses again of the Littelfuse series 213, as the first order: fuses of other makers blow somewhat faster or slower, another maker also works as long as it is time-delay (T), 5 × 20 mm and 250 V. Order numbers and ratings of the plug–header pairs: check in the cart against the datasheet of Phoenix Contact (the angled header, not the one with “V”), also that each part is available at two retailers (E131, e.g. DigiKey and RS).

## Already on hand or from the workshop

- **Crimping tool for JST-XH:** on hand (user, 15.12.2026).
- **JST-XH** for X36 (5-pin), X37 (4-pin) and X32, X33 (now on board C): from the JTAREA set ([order list](order_list.md)).
- **Socket header for U12** on board G, as U1 on the power board: from the pin header set. Check that a socket header of the right length is in it.
- **Ferrules** for every stranded wire in a terminal (MA11): on hand (order list, “External cables and mating connectors”). Check that there are enough for 0.5 mm² up to 2.5 mm².

## What the order list says differently now

Not needed any more: the **10 µF capacitor** for the Arduino Uno as programmer, dropped with the Leonardo (E239).

The order of the order list stays unchanged, these points of it no longer apply since E271:

- **X17** is no JST-XH plug any more (rows “Crimping tool for JST-XH” and “External cables and mating connectors”), but the barrel socket above.
- **X22** (in “External cables and mating connectors”) is dropped: the Peltier cable goes directly into the terminals of M5 or M6.
- **X2** as MKDS 3/2-5,08: replaced by the pluggable terminal above.
