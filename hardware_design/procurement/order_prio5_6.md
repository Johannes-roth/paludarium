---
type: topic
status: current
description: Order for Prio 5 and 6 (conductivity, main switch Q1 for good, relay breakout, X34/X35, fuses, heat-sink sensor) with DigiKey cart and approx. prices, the Atlas carrier board from sensorsandprobes.com, what is on hand, cooler and heater ordered at Amazon.co.jp, and what comes later (fan, wire 1.5 mm², 12 V supply for the reference measurement of the cooler).
decisions: [E49, E69, E78, E179, E270, E271, E272, E273, E274, E275, E277]
---
# Order Prio 5 and 6

A new order, separate from the [order list Prio 1–4](order_list.md) and the [order for the connections of the boards](order_board_connections.md) (issue [#462](https://github.com/Johannes-roth/paludarium/issues/462)). The reference designators refer to the [connection table](../connection_table.md). Before ordering, go through “So that nothing is missing” in the order list as for every order.

## DigiKey

Upload [`octopart/digikey_cart_prio5_6.csv`](octopart/digikey_cart_prio5_6.csv) (13 rows: quantity, DigiKey number, reference designator as customer reference). After uploading, count the rows (rule 7 in the order list) and check in the cart that maker and part number match the table.

| Ref. | Part | Type | Qty | approx. | DigiKey no. |
|---|---|---|---|---|---|
| U10 | Conductivity circuit (E69) | Atlas Scientific **EZO-EC** | 1 | €67.45 | 5016-EZO-EC-ND |
| U10 | Mini conductivity probe K 1.0, approx. 1 m cable | Atlas Scientific **ENV-20-EC-K1.0** | 1 | €128.93 | 5016-ENV-20-EC-K1.0-ND |
| Q1 | Main switch, P-channel MOSFET (2 spares, E275) | Goford **G040P04T** | 3 | €6.80 | 3141-G040P04T-ND |
| K1 | Polarity relay Peltier (E273), also at RS | Omron **G2RL-2 DC12** | 1 | €3.60 | Z2926-ND |
| – | Screw terminals of the relay breakout, 2-pin, 5.08 mm, black | Molex **39544-3002** | 3 | €3.60 | WM7853-ND |
| X34 | Plug 8-pin (E274) | Molex **39530-0008** | 1 | €6.00 | WM7823-ND |
| X34 | Header 8-pin, angled | Molex **39532-1008** | 1 | €2.70 | 23-0395321008-ND |
| X35 | Plug 3-pin, one at each end of the cable | Molex **39530-0003** | 2 | €5.30 | WM7820-ND |
| X35 | Header 3-pin, angled, one on each board | Molex **39532-1003** | 2 | €1.50 | WM7846-ND |
| F2 | Fuse 10 A **time-delay**, ceramic (1 spare) | Littelfuse **0215010.MXP** | 2 | €2.00 | F1699-ND |
| F3 | Fuse 3.15 A **time-delay**, spares (E270) | Littelfuse **02133.15MXP** | 2 | €3.10 | F3086-ND |
| X23 | Fan header 4-pin with guide (1 spare) | Molex **47053-1000** | 2 | €0.60 | WM4330-ND |
| F09 | Heat-sink sensor, DS18B20 in a stainless sleeve with cable | DFRobot **DFR0198** | 1 | €5.90 | 1738-1311-ND |
| | **Total** | | | **approx. €237** | |

**Shipping:** free, DigiKey ships free from €50.

**The Atlas kit is not available as a kit** (user, 19.12.2026): its parts come singly, EZO-EC and probe from DigiKey (in stock “Sofort” in the user's cart, not a marketplace item; prices from that cart), the carrier board from sensorsandprobes.com (below). The 3 m SMA extension of the kit is not among the single parts and is not ordered (user, 19.12.2026): the probe cable (approx. 1 m) reaches from the tank into the enclosure right behind it (E78). Older datasheets name 45 cm: before ordering, check the cable length on the DigiKey page of the probe; if it says 45 cm, report it.

**Numbers checked** by web search on 19.12.2026 (the DigiKey pages themselves refused the browser with a bot check): EZO-EC and probe from the user's cart; Q1, K1, the terminals of the breakout, X34 header, X35 header and plug, F2, X23 and F09 are listed with the DigiKey number above. Not found as a page of its own: WM7823-ND (X34 plug) shows up as Molex 39530-0008 and also as a listing of the maker WECO with the same number 0395300008: in the cart choose the one with maker **Molex** (E274: plug and header of the same maker) and check that it is the **8-pin** 39530-0008; if the number leads to another part, search DigiKey for 39530-0008 and take its number. F3086-ND comes from the first order. Prices are approx. from the search results (several regional DigiKey sites), the exact ones are in the cart. **Q1 and K1 were not in stock at DigiKey everywhere** (Goford: lead time approx. 8 weeks on some regional sites; K1: factory stock): if DigiKey shows a delivery date far off, report it before ordering. If a row shows up as “DigiKey Marketplace” (seen for WM7853-ND on digikey.com), it ships separately and may cost shipping of its own: report it too.

**F2 without a long wait:** the 15–19 weeks named for the Littelfuse 0215010.MXP are the maker's standard lead time, which DigiKey shows on every page; in stock were approx. 7,000–10,000 pieces (DigiKey NL, UK, CA, search of 19.12.2026). It stays in the cart, of the same maker as the other fuses (Littelfuse 213, 217). If the cart shows no stock: **Schurter 0001.2514** (series SPT, 10 A T, ceramic, 5 × 20 mm, 486-1772-ND, approx. 16,000 in stock per an aggregator) or **Eaton Bussmann S505-10-R** (283-S505-10-R-ND, stock at DigiKey not confirmed). Not the Schurter 0001.2514.PT (486-3884-ND): it has wire leads. Whether each of them carries the UL mark that F2 asks for (“10 A T per UL”, [power_supply](../power_supply.md)) is not checked: look for UL or cURus in the datasheet linked in the cart. Without it nothing gets dangerous (the wiring holds 20 A, the power supply goes into hiccup mode first, E272), it is only the rating E49 calculates with.

## Not at DigiKey

| What | Ref. | Qty | Where | approx. | Note |
|---|---|---|---|---|---|
| **Electrically Isolated EZO Carrier Board** (Atlas Scientific, Gen 2: 56.2 × 32 mm, SMA socket for the probe) | U10 | 1 | [sensorsandprobes.com](https://www.sensorsandprobes.com) (Netherlands) | €32.95 | E69, [conductivity](../sensors/conductivity.md). In the user's cart there. Not the older isolated carrier L-ISCCB |

## On hand or from spares

- **M4, M5:** D4184 from the pack of 8 (order list, Amazon).
- **Q13, Q14:** BC547B, 20 ordered, 7 used. **Q14 is soldered in only in stage 4** (E273 (5)).
- **D5:** 1N4007, 5 ordered, 1 used (D4).
- **C15:** 100 nF, 10 ordered, 7 used.
- **R55, R56, R58, R60** (10 kΩ), **R61** (100 kΩ), **R62** (4.7 kΩ), **R75** (1 kΩ): from the assortment (order list, “Already on hand”). **Count the 100 kΩ on hand:** the plan now needs 11 (R4, R10, R13, R15, R28, R42, R46, R48, R52, R54, R61); 13 were counted on 11.11.2026.
- **F3:** one of the 3.15 A T from F1/F5 (E270), plus the two spares from Reichelt ([order for the connections](order_board_connections.md)).
- **Fuse holder of F2:** among the eight from RS (order list). For F2 the check of issue [#202](https://github.com/Johannes-roth/paludarium/issues/202) applies.
- **X11, X37:** JST-XH headers, housings and contacts from the JTAREA set, crimping tool on hand.
- **X20:** socket for the heater, not ordered, comes with the heater (below, “Later”): the size of the plug of the Nissō is open ([heating](../actuators/heating.md)). Measure it after delivery. X20 is a socket with a **plastic** body ([connection table](../connection_table.md), group G): the Goobay 11135 (zinc body) and the Switchcraft 721A (metal sleeve and nut) on hand only once the open question “Enclosure material and DC barrel sockets” ([open_questions](../../project/open_questions.md)) is answered, else a plastic one is ordered with the heater.
- **Calibration solution:** on hand (order list), the solution of the user's Milwaukee EC handheld meter, 1413 µS/cm (user, 19.12.2026). The EZO-EC calibrates with any value (`Cal,n`, [conductivity](../sensors/conductivity.md)), but the tank water will be approx. 150–300 µS/cm, far below: a low one in that range comes later (below, “Later”).
- **Perfboard** for the relay breakout: on hand. Its **spacers** come with the enclosure and mounting (order list, “Later”).
- **Drill bit approx. 1.5 mm** for the pins of K1 and the headers of X34, X35: from the workshop (order list, “Not ordered, from the workshop”).

## Later, not in this order

This order is DigiKey and the carrier board only (user, 19.12.2026). Still to order, for Prio 6 and the low calibration solution of Prio 5:

| What | Qty | Where | approx. | Note |
|---|---|---|---|---|
| **Cooler DYT AQ-75C** (Peltier element, heat sink and original fan inside) | 1 | **Ordered** (user, 20.12.2026) as the Zensui KAKErU at Amazon.co.jp, with the heater, paid in yen; delivery announced for 31.12.2026 | €178.63 on 20.12.2026, plus its share of shipping and import charges | [cooling](../actuators/cooling.md). Amazon collects shipping and import charges at the order, nothing more is due at the door. Checked before (20.12.2026): Shopee and Lazada deliver only within their country, East Ocean (Singapore) and the shops in Taiwan only domestically; only Shrimpba (shrimpba.com, $144.93) ships abroad, on request by SF Express, with import VAT at the door. The supplied adapter takes AC 100 V only and is not used |
| **Heater Nissō Super Mini 20 W** (no spare, E277) | 1 | **Ordered** (user, 20.12.2026) at Amazon.co.jp, with the cooler | €21.05 on 20.12.2026, plus its share of shipping and import charges | [heating](../actuators/heating.md). The spare is the test heater of stage 1 (E277). Measure the size of the plug after delivery (X20, issue [#215](https://github.com/Johannes-roth/paludarium/issues/215)) |
| **Stranded wire 1.5 mm²**, red and black | 1 set | Amazon, like the 2.5 mm² of the first order | approx. €10 | Peltier branch G38, G43–G45, X35 cable, the 6.5 A on the copper side of the relay breakout (E273) |
| **Low EC calibration solution** (Prio 5) | 1 | with the next order that fits (e.g. Amazon, aquarium or lab supply) | | In the range of the tank, approx. 150–300 µS/cm, or 84 µS/cm (user, 19.12.2026): the 1413 µS/cm on hand lies far above the water ([conductivity](../sensors/conductivity.md)) |
| **12 V power supply** for the reference measurement of the cooler | 1 | Amazon.de | approx. €20–30 | At least 7 A, barrel plug center plus, CE. Only after delivery, once the socket of the cooler is measured. Or the GST220A12 on hand with an adapter cable from its 4-pin DIN plug ([cooling](../actuators/cooling.md#plan), step 1) |
| **Fan Noctua NF-A12x25 PWM** | 1 | Amazon or Noctua shop | approx. €30 | Only **after the AQ-75C has arrived** and the size of its fan is measured (“approx. 120 mm” in [cooling](../actuators/cooling.md)) |
