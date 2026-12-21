---
type: topic
status: current
description: Order for Prio 5 and 6 (conductivity, main switch Q1 for good, relay breakout, X34/X35, fuses, heat-sink sensor), placed on 19.12.2026 at DigiKey and sensorsandprobes.com, cooler and heater placed on 20.12.2026 at Amazon.co.jp, with prices and delivery dates, what is on hand, and what comes later (fan, wire 1.5 mm², thermal paste and clamp, 12 V supply for the reference measurement of the cooler).
decisions: [E49, E69, E78, E179, E270, E271, E272, E273, E274, E275, E277, E278, E279]
---
# Order Prio 5 and 6

A new order, separate from the [order list Prio 1–4](order_list.md) and the [order for the connections of the boards](order_board_connections.md) (issue [#462](https://github.com/Johannes-roth/paludarium/issues/462)). The reference designators refer to the [connection table](../connection_table.md).

**Ordered by the user**, on 19.12.2026 at DigiKey and at sensorsandprobes.com, on 20.12.2026 at Amazon.co.jp (cooler and heater). Nothing has arrived yet: the parts count as on hand only once the user has checked them.

## DigiKey

**13 rows, €249.74 plus VAT = €297.19, free shipping.** The cart is [`octopart/digikey_cart_prio5_6.csv`](octopart/digikey_cart_prio5_6.csv). It comes in two separate deliveries, two rows later than the rest:

| Expected | What |
|---|---|
| 04.01.2027 | 3× screw terminal of the relay breakout (WM7853-ND) |
| 26.02.2027 | 1× plug 8-pin of X34 (WM7823-ND) |

**Until the plug of X34 arrives,** the Phoenix pair ordered as a spare at Reichelt ([order for the connections](order_board_connections.md#ordered-at-reichelt)) can be used for X34: 5.08 mm as well, 12 A per pole. Always plug **and** header of Phoenix, so do not solder in the Molex header before that. Whoever wants Molex from the start waits with X34.

All prices in the table are **without VAT**, approx. from the search before the order.

| Ref. | Part | Type | Qty | approx., without VAT | DigiKey no. |
|---|---|---|---|---|---|
| U10 | Conductivity circuit (E69) | Atlas Scientific **EZO-EC** | 1 | €67.45 | 5016-EZO-EC-ND |
| U10 | Mini conductivity probe K 1.0, approx. 1 m cable | Atlas Scientific **ENV-20-EC-K1.0** | 1 | €128.93 | 5016-ENV-20-EC-K1.0-ND |
| Q1 | Main switch, P-channel MOSFET (2 spares, E275) | Goford **G040P04T** | 3 | €6.80 | 3141-G040P04T-ND |
| K1 | Polarity relay Peltier (E273), also at RS (1 spare) | Omron **G2RL-2 DC12** | 2 | €7.20 | Z2926-ND |
| – | Screw terminals of the relay breakout, 2-pin, 5.08 mm, black | Molex **39544-3002** | 3 | €3.60 | WM7853-ND |
| X34 | Plug 8-pin (E274) | Molex **39530-0008** | 1 | €6.00 | WM7823-ND |
| X34 | Header 8-pin, angled | Molex **39532-1008** | 1 | €2.70 | 23-0395321008-ND |
| X35 | Plug 3-pin, one at each end of the cable | Molex **39530-0003** | 2 | €5.30 | WM7820-ND |
| X35 | Header 3-pin, angled, one on each board | Molex **39532-1003** | 2 | €1.50 | WM7846-ND |
| F2 | Fuse 10 A **time-delay**, ceramic (1 spare) | Littelfuse **0215010.MXP** | 2 | €2.00 | F1699-ND |
| F3 | Fuse 3.15 A **time-delay**, spares (E270) | Littelfuse **02133.15MXP** | 2 | €3.10 | F3086-ND |
| X23 | Fan header 4-pin with guide (1 spare) | Molex **47053-1000** | 2 | €0.60 | WM4330-ND |
| F09 | Heat-sink sensor, DS18B20 in a stainless sleeve with cable | DFRobot **DFR0198** | 1 | €5.90 | 1738-1311-ND |
| | **Total** | | | **€249.74** as ordered, €297.19 with VAT | |

**The Atlas kit is not available as a kit** (user, 19.12.2026): its parts come singly, EZO-EC and probe from DigiKey, the carrier board from sensorsandprobes.com (below). The 3 m SMA extension of the kit is not among the single parts and is not ordered (user, 19.12.2026): the probe cable (1 m, datasheet V2.5) reaches from the tank into the enclosure right behind it (E78). Older datasheets name 45 cm: measure it when unpacking (issue [#204](https://github.com/Johannes-roth/paludarium/issues/204)).

**When unpacking:** X34 and X35, plugs and headers, must all be of the maker **Molex** (E274). The numbers 39530-0008 and 39530-0003 also exist as listings of the maker WECO.

**Replacement types of F2,** if one is needed later: **Schurter 0001.2514** (series SPT, 10 A T, ceramic, 5 × 20 mm, 486-1772-ND) or **Eaton Bussmann S505-10-R** (283-S505-10-R-ND). Not the Schurter 0001.2514.PT: it has wire leads. Whether they carry the UL mark that F2 asks for (“10 A T per UL”, [power_supply](../power_supply.md)) is not checked.

## sensorsandprobes.com

The shop is in the Netherlands. **Total €77.68** with shipping and taxes.

| What | Ref. | Qty | Price | Note |
|---|---|---|---|---|
| **Electrically Isolated EZO Carrier Board** (Atlas Scientific, Gen 2: 56.2 × 32 mm, SMA socket for the probe) | U10 | 1 | €32.95 | E69, [conductivity](../sensors/conductivity.md). Not the older isolated carrier L-ISCCB |
| **Calibration set K 0.1** (Atlas Scientific, 84 and 1,413 µS/cm) | – | 1 | €21.95 | For the calibration of the conductivity with two points ([conductivity](../sensors/conductivity.md)). Sold for the K 0.1 probe, both values also lie in the range of our K 1.0 |

## Amazon.co.jp

| What | Qty | Where | approx. | Note |
|---|---|---|---|---|
| **Cooler DYT AQ-75C** (Peltier element, heat sink and original fan inside) | 1 | **Ordered** (user, 20.12.2026) as the Zensui KAKErU at Amazon.co.jp, with the heater, paid in yen; delivery announced for 31.12.2026 | €178.63 on 20.12.2026, plus its share of shipping and import charges | [cooling](../actuators/cooling.md). Amazon collects shipping and import charges at the order, nothing more is due at the door. Checked before (20.12.2026): Shopee and Lazada deliver only within their country, East Ocean (Singapore) and the shops in Taiwan only domestically; only Shrimpba (shrimpba.com, $144.93) ships abroad, on request by SF Express, with import VAT at the door. The supplied adapter takes AC 100 V only and is not used |
| **Heater Nissō Super Mini 20 W** (no spare, E277) | 1 | **Ordered** (user, 20.12.2026) at Amazon.co.jp, with the cooler | €21.05 on 20.12.2026, plus its share of shipping and import charges | [heating](../actuators/heating.md). The spare is the test heater of stage 1 (E277). Measure the size of the plug after delivery (X20, issue [#215](https://github.com/Johannes-roth/paludarium/issues/215)) |

## On hand or from spares

- **M4, M5:** D4184 from the pack of 8 (order list, Amazon).
- **Q13, Q14:** BC547B, 20 ordered, 7 used. **Q14 is soldered in only in stage 4** (E273 (5)).
- **D5:** 1N4007, 5 ordered, 1 used (D4).
- **C15:** 100 nF, 10 ordered, 7 used.
- **R55, R56, R58, R60, R62** (10 kΩ), **R61** (100 kΩ), **R75, R76** (1 kΩ, R76 since E279): from the assortment (order list, “Already on hand”). **Count the 100 kΩ on hand:** the plan now needs 11 (R4, R10, R13, R15, R28, R42, R46, R48, R52, R54, R61); 13 were counted on 11.11.2026. With E279 the plan needs 8× 1 kΩ and 29× 10 kΩ in all, both covered by the assortment (probably 20 per value) and the starter kit (5 and 20).
- **F3:** one of the 3.15 A T from F1/F5 (E270), plus the two spares from Reichelt ([order for the connections](order_board_connections.md)).
- **Fuse holder of F2:** among the eight from RS (order list). For F2 the check of issue [#202](https://github.com/Johannes-roth/paludarium/issues/202) applies.
- **X11, X37:** JST-XH headers, housings and contacts from the JTAREA set, crimping tool on hand.
- **X20:** socket for the heater, not ordered yet, only once the heater has arrived: the size of the plug of the Nissō is open ([heating](../actuators/heating.md)). Measure it after delivery. X20 is a socket with a **plastic** body ([connection table](../connection_table.md), group G): the Goobay 11135 (zinc body) and the Switchcraft 721A (metal sleeve and nut) on hand only once the open question “Enclosure material and DC barrel sockets” ([open_questions](../../project/open_questions.md)) is answered, else a plastic one is ordered then.
- **Calibration solution 1413 µS/cm** of the user's Milwaukee EC handheld meter: on hand (user, 19.12.2026, order list). The set ordered above brings both values, this one stays the spare for the high point.
- **Perfboard** for the relay breakout: on hand. Its **spacers** come with the enclosure and mounting (order list, “Later”).
- **Drill bit approx. 1.5 mm** for the pins of K1 and the headers of X34, X35: from the workshop (order list, “Not ordered, from the workshop”).

## Later, not in this order

Still to order, all for Prio 6:

| What | Qty | Where | approx. | Note |
|---|---|---|---|---|
| **Stranded wire 1.5 mm²**, red and black | 1 set | Amazon, like the 2.5 mm² of the first order | approx. €10 | Peltier branch G38, G43–G45, X35 cable, the 6.5 A on the copper side of the relay breakout (E273) |
| **Thermal paste** and a **clamp** for the heat-sink sensor F09 | 1 each | Amazon, together with the wire or the fan | | For the sleeve (6 × 35 mm) on the base of the heat sink ([connection table](../connection_table.md), F09). The shape of the clamp only once the heat sink is visible, after opening the AQ-75C. The paste also for the Peltier element, if it has to be taken off ([cooling](../actuators/cooling.md)) |
| **12 V power supply** for the reference measurement of the cooler | 1 | Amazon.de | approx. €20–30 | At least 7 A, barrel plug center plus, CE. Only after delivery, once the socket of the cooler is measured. Or the GST220A12 on hand with an adapter cable from its 4-pin DIN plug ([cooling](../actuators/cooling.md#plan), step 1) |
| **Fan Noctua NF-A12x25 PWM** | 1 | Amazon or Noctua shop | approx. €30 | Only **after the AQ-75C has arrived** and the size of its fan is measured (“approx. 120 mm” in [cooling](../actuators/cooling.md)) |
