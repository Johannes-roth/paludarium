---
type: topic
status: current
description: Next order after E271, the pluggable terminals X2, X34, X35, the output socket of the circulation pump X17 and the regulator U19, with what is already on hand and what the first order list says differently now.
decisions: [E131, E271]
---
# Order: connections of the boards (E271)

A new order, separate from the [order list Prio 1–4](order_list.md): that list shows what was ordered and stays as it was. The reference designators refer to the [connection table](../connection_table.md), the reasons are in [E271](../../project/decisions.md). Before ordering, go through “So that nothing is missing” in the order list as for every order.

**Pluggable terminal** (Phoenix Contact COMBICON): a header is soldered onto the board, the wires are screwed into a plug, and the plug is pulled off as a whole. The **screw flange** (“STF” at the plug, “GF” at the header) holds the plug with two small screws, so that it cannot work loose.

## To order

| Ref. | What | Type | Qty | Prio | Note |
|---|---|---|---|---|---|
| X2 | Power input, plug and header 2-pin, 7.62 mm | Phoenix Contact PC 5/2-STF1-7,62 (1777833, 41 A) and PC 5/2-GF-7,62 (1720796, 32 A) | 1 each | 1 | Replaces the screw terminal MKDS 3/2-5,08 of the order list. If that one is already soldered in, it is desoldered. Up to 6 mm² per pole, the 2.5 mm² of W1 fit |
| X34 | Power to the plate of the loads, plug and header 8-pin, 5.08 mm | Phoenix Contact MSTB 2,5/8-STF-5,08 and MSTB 2,5/8-GF-5,08 | 1 each | 2 | 12 A per pole, up to 2.5 mm² |
| X35 | Power board ↔ board G, plug and header 3-pin, 5.08 mm | Phoenix Contact MSTB 2,5/3-STF-5,08 and MSTB 2,5/3-GF-5,08 | 2 each | 4 | One header on each board, one plug at each end of the cable |
| X17 | Output socket circulation pump | Panel-mount socket barrel connector, plastic, as X15 (Switchcraft 721A, 5.5 × 2.1 mm) | 1 | 3 | Label “PUMP 5 V” (E80) |
| – | Barrel plug for the pump cable | Barrel plug 5.5 × 2.1 mm to solder, matching X17 | 1 | 3 | After the USB plug is cut off (G18) |
| U19 | Regulator logic H-bridge | ST L78L33ACZ and L78L05ACZ (TO-92) | 1 each | 6 | Which one is fitted decides the test in issue [#205](https://github.com/Johannes-roth/paludarium/issues/205), the other is the spare. Together with the order of Prio 6 |
| C19, C20 | Capacitors U19 | 330 nF and 100 nF / 50 V, ceramic | 1 each | 6 | With U19 |

Order numbers and ratings of the plug–header pairs: check in the cart against the datasheet of Phoenix Contact, also that each part is available at two retailers (E131, e.g. DigiKey and RS).

## Already on hand or from the workshop

- **JST-XH** for X36 (5-pin), X37 (4-pin) and X32, X33 (now on board C): from the JTAREA set ([order list](order_list.md)).
- **Socket header for U12** on board G, as U1 on the power board: from the pin header set. Check that a socket header of the right length is in it.
- **Ferrules** for every stranded wire in a terminal (MA11): on hand (order list, “External cables and mating connectors”). Check that there are enough for 0.5 mm² up to 2.5 mm².

## What the order list says differently now

The order list stays unchanged, these points of it no longer apply since E271:

- **X17** is no JST-XH plug any more (rows “Crimping tool for JST-XH” and “External cables and mating connectors”), but the barrel socket above.
- **X22** (Prio 6 under “Later, not in this order” and in “External cables and mating connectors”) is dropped: the Peltier cable goes directly into the terminals of M5 or M6.
- **The cable gland for the pump cable** (“Enclosure and mounting”) is dropped.
- **X2** as MKDS 3/2-5,08: replaced by the pluggable terminal above.
