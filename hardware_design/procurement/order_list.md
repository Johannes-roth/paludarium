---
type: topic
status: current
description: What is ordered for Prio 1–4 from which retailer, what is already on hand or comes from the workshop, what to check when unpacking and how to check that nothing is missing.
decisions: [E107, E117, E118, E119, E120, E121, E131, E237, E239, E273, E275]
---
# Order list Prio 1–4

The reference designators (U4, Q1, …) refer to the [connection table](../connection_table.md). Prices: DigiKey gross from the Octopart export of 30.10.2026 (six rows from the web search), Eckstein gross, RS net and Amazon from the user's carts. Prices and stock per retailer are in the [price matrix](price_matrix.md).

## Overview

| Retailer | What | Amount | Shipping | Delivery |
|---|---|---|---|---|
| **DigiKey** | Power supply, sensors and modules, RTC, ICs, all small parts | approx. €322 gross | free (from €50) | arrived (user, 10.11.2026) |
| **Amazon** | Board (clone), D4184 modules, sets, ribbon cable, stranded wire, coin cells, IEC power cord | €58.25 for the five parts with a known price, plus D4184 pack of 8 (reordered), pin header set, CR1220 and stranded wire 0.75 mm². The D4184 pack of 16 (€8.99) goes back | free (Prime) | arrived, also the reordered pack of 8 (user, 10.11.2026) |
| **Eckstein** | three Pololu converters | €121.20 | from €6.50 | arrived (user, 23.11.2026) |
| **RS** | Encoder, fuse holders, covers | €43.61 net without covers | €14.95 net | arrived (user, 10.11.2026) |
| **Total** | | **approx. €620** with shipping (covers and three Amazon parts estimated) | | |

## 1 · DigiKey

Uploaded from [`octopart/digikey_cart.csv`](octopart/digikey_cart.csv) (41 rows: quantity, DigiKey number, reference designator as customer reference). In the user's cart export of 30.10., the row F3086-ND (3.15 A time-delay) was then missing, the user added it by hand. All other rows were in stock, except the Murata piezo: It is replaced by the PUI (E121), the file is adapted.

| Ref. | Part | Type | Quantity | approx. | DigiKey no. |
|---|---|---|---|---|---|
| – | Power supply 12 V, 15 A, plug R7B | Mean Well **GST220A12-R7B** | 1 | €75.65 | 1866-2082-ND |
| U13, U14 | Current sensor INA219 (1 spare) | Adafruit **904** | 3 | €31.20 | 1528-904-ND |
| – | Leak sensor | Adafruit **4965** | 1 | €2.03 | 1528-4965-ND |
| T1, T2 | Temperature probe with adapter | DFRobot **KIT0021** | 2 | €15.68 | 1738-1257-ND |
| L1, L2 | Level sensor | DFRobot **SEN0205** | 2 | €14.42 | 1738-1193-ND |
| – | Dosing pump (ATO, fertilizer) | DFRobot **DFR0523** | 2 | €50.15 | DFR0523-ND |
| U9 | Light sensor | Adafruit **4162** (VEML7700) | 1 | €5.00 | 1528-2891-ND |
| U8 | RTC | Adafruit **5188** (DS3231, STEMMA QT), E119 | 1 | €14.20 | 1528-5188-ND |
| Q1, Q9, Q11 | P-channel MOSFET (1 spare) | Vishay **SUP53P06-20-E3** | 4 | €21.23 | SUP53P06-20-E3-ND |
| U2 | Watchdog (1 spare) | **ATtiny85-20PU** | 2 | €3.47 | ATTINY85-20PU-ND |
| U5 | I/O expander (1 spare) | **MCP23017-E/SP** | 2 | €3.52 | MCP23017-E/SP-ND |
| U6, U7 | Level shifter, **HCT** | TI **SN74HCT245N** | 3 | €3.18 | 296-1612-5-ND |
| U3 | Regulator 3.3 V, watchdog | **MCP1702-3302E/TO** | 2 | €1.36 | MCP1702-3302E/TO-ND |
| Q2–Q5, Q7, Q8, Q10, Q12 | NPN (Q7 is a spare since E276) | **BC547B** | 20 | €1.83 | 4878-BC547BCT-ND |
| Q6 | PNP, spare since E276 (was the 12 V option) | **BC557B** | 5 | €0.77 | 4878-BC557BCT-ND |
| D1 | Schottky, spare since E276 | **1N5819** | 5 | €1.67 | 1801-1N5819CT-ND |
| D2, D3 | Schottky | **BAT85** | 5 | €2.62 | BAT85S-TAPCT-ND |
| D4 | Flyback diode | **1N4007** | 5 | €1.25 | 1N4007-TPMSCT-ND |
| X1 | Panel-mount socket, power supply | Kycon **KPJX-PM-4S** | 1 | €2.56 | 2092-KPJX-PM-4S-ND |
| X2 | Power input terminal 24 A | Phoenix Contact **1711725** (MKDS 3/2-5,08) | 2 | €3.78 | 277-1027-ND |
| X4 | Box header 2 × 8 (one for the breadboard adapter) | Würth **61201621621** | 2 | €1.26 | 732-2095-ND |
| X15, X16 | DC barrel socket 5.5 × 2.1, plastic housing | Switchcraft **721A** | 2 | €10.57 | SC3508-ND |
| LS1 | Piezo, passive (E121) | PUI Audio **AT-2440-TWT-R** | 2 | €4.97 | 668-1103-ND |
| R67–R72 | 47 Ω, 1 W (R69–R72 need 0.6 W) | YAGEO **FMP100JR-52-47R** | 10 | €0.93 | 47WCT-ND |
| R29, R31 | 100 Ω, 1 W (0.6 W needed; R31 is a spare since E276) | YAGEO **FMP100JR-52-100R** | 5 | €0.77 | 100WCT-ND |
| C5, C8–C10, C16–C18 | 100 nF / 50 V, X7R | TDK **FG18X7R1H104KNT06** | 10 | €1.42 | 445-173265-1-ND |
| C11–C13 | 10 nF / 50 V, X7R | KEMET **C320C103K5R5TA** | 5 | €1.55 | 399-9772-ND |
| C6, C7 | 1 µF / 50 V, X7R | TDK **FG14X7R1H105KRT06** | 5 | €2.80 | 445-173135-1-ND |
| C4 | 3.3 µF / 50 V, X7R, pitch 5 | TDK **FG26X7R1H335KRT06** | 3 | €2.96 | 445-173440-1-ND |
| C3 | 220 nF / 100 V, film, pitch 5 | WIMA **MKS2D032201C00KSSD** | 3 | €2.18 | 1928-MKS2D032201C00KSSD-ND |
| C1, C14 | 1000 µF / 25 V, 105 °C, low-ESR, pitch 5 | Nichicon **UHE1E102MHD6** | 3 | €4.11 | 493-1558-ND |
| C2 | 470 µF / 16 V, 105 °C | Nichicon **UHE1C471MPD** | 2 | €1.57 | 493-1522-ND |
| F1, F5 | Fuse 3.15 A **time-delay** | Littelfuse **02133.15MXP** | 4 | €6.24 | F3086-ND |
| F4 | Fuse 4 A **time-delay** | Littelfuse **0213004.MXP** | 2 | €3.21 | F3594-ND |
| F6 | Fuse 2 A **time-delay** | Littelfuse **0213002.MXP** | 2 | €3.12 | F3085-ND |
| F6 | Fuse 1 A **time-delay** (if the measurement at the valve allows it) | Littelfuse **0213001.MXP** | 2 | €3.12 | F3084-ND |
| F7 | Fuse 1 A **fast-acting** | Littelfuse **0217001.MXP** | 2 | €1.29 | F5929-ND |
| F8 | Fuse 2.5 A **fast-acting** | Littelfuse **021702.5MXP** | 2 | €1.43 | F4639-ND |
| U2 | IC socket 8-pin, turned contacts (E114) | Mill-Max **110-43-308-41-001000** | 2 | €4.02 | ED90032-ND |
| U6, U7 | IC socket 20-pin | Mill-Max **110-44-320-41-001000** | 2 | €3.21 | ED90052-ND |
| U5 | IC socket 28-pin narrow | Mill-Max **110-43-328-41-001000** | 1 | €6.10 | ED90038-ND |
| | **Total** | | | **approx. €322** | |

Quantities with spares. Littelfuse 213 is time-delay, 217 fast-acting. The board is not included (E118). Piezo: 2 pieces (confirmed by the user, 31.10.).

## 2 · Amazon

As ordered, everything with “Fulfilled by Amazon” (Prime).

| Ref. | Part, as ordered | Quantity | Price | Note |
|---|---|---|---|---|
| U4 | **ESP32-S3-DevKitC-1 N16R8, clone** (diymore, pack of 2, variant “with antenna”, [Amazon B0FKBPJRQC](https://www.amazon.de/dp/B0FKBPJRQC)), two antennas included | 2 (1 spare) | €18.88 | Clone (E118): None of the shops had an original available (user, 31.10.). The photos in the listing show **two different boards** and a **solder jumper for the antenna** (PCB or socket). What that means and what to check when unpacking: connection table, group C. Without “V”, USB-C |
| M1–M3 | D4184 module, **design with two MOSFETs without optocoupler** (E94): [Amazon B0GXDLXPW4](https://www.amazon.de/dp/B0GXDLXPW4), title “DC 5V-36V 400W FET Trigger Switch Drive Module Board Pack of 8” | pack of 8 (M4, M5 for Prio 6 at the same time, 3 spare) | not noted | **Reordered** (user, 31.10.): the listing checked in PR #29 against the product photos, two chips “D4184” with the logo of Alpha & Omega (AOD4184A), no optocoupler, back side “XY-MOS”. At first a pack of 16 from another listing was in the cart by mistake, it goes back |
| X5, X17, the board connectors X6, X10, X25–X31 (E229), X32, X33 at the current sensors (E230) and in the final assembly X7, X8, X12–X14, X18, X19 (E99) | JST-XH set JTAREA, 600 pieces, 2- to 8-pin: pin headers straight and right-angle, socket housings, **loose crimp contacts** | 1 set | €9.99 | **No pre-crimped cables.** The cable side needs an XH crimping tool or ready-made cables (below, “Not ordered”) |
| X7, X8, X9, X12–X14, X18, X19, U4, U9, HUB75 adapter | **Set of pin headers and socket headers**, 2.54 mm | 1 set | | Single-row straight (HUB75 adapter, already for Prio 1, encoder breakout board 1 × 5), socket headers (2 × 22 for the DevKitC, X9 for the RTC, 1 × 4 for the light sensor and 1 × 5 for the encoder on board E) |
| W2 | **HUB75 ribbon cable** (sourcing map), 16-pin, 2.54 mm, 30 cm, socket–socket, “A Type” | 1 | €7.69 | Not supplied with the matrix (user, 30.10.). When unpacking, check pin 1 at both ends for continuity |
| W1 and power paths | Automotive wire FLRY-B **2.5 mm²** (DCSk), red and black 5 m each | 1 set | €14.90 | |
| all wires with 0.75 or 0.5 mm² | Stranded wire **0.75 mm²**, red and black | 1 set | | Cross-sections in the connection table are minimum values, 0.75 mm² also covers 0.5 mm². 1.5 mm² only from Prio 6 on |
| U8 | Coin cell **CR1220** | 2 | | Not CR1225 or CR1216 |
| – | **IEC power cord** (Amazon Basics), Schuko to C13, **0.9 m** | 1 | €6.79 | Not supplied with the power supply. Three-pin with protective earth, GND is earthed via the power supply. Shorter than planned (1.5–2 m): does it reach the outlet? |

**Why two cross-sections:** 2.5 mm² is electrically allowed everywhere, but does not fit pin headers and perfboard (core with insulation approx. 3 mm, pitch 2.54 mm), not the pins of the Pololu converters, not the small terminals of the INA219 and not the solder lugs of the DC barrel sockets. Hence 2.5 mm² only for the 12 V power path (X1 → X2, X2 → F1 and Q1, the run along the fuse holders, power ground), otherwise 0.75 mm². For the jumper wires in the HUB75 adapter, 0.75 mm² is too thick as well, cut-off Dupont cables are enough for them.

## 3 · Eckstein

| Ref. | Part | Type | Quantity | approx. |
|---|---|---|---|---|
| U1 | Buck 12 → 5 V | Pololu **D36V50F5** (Eckstein PO4091) | 1 | in the cart together €121.20 |
| U11 | Boost 12 → 24 V | Pololu **U3V50F24** (PO2569) | 1 | |
| U12 | Buck 12 → 6 V | Pololu **D36V50F6** (PO4092) | 1 | |

Ordered, types checked in the cart (30.10.). For Prio 1 only U1 is needed, U11 only from Prio 3 on, U12 from Prio 4 on. According to the cart, the 5 V converter was available immediately, the others by 14.11. On 10.11.2026 the delivery had not arrived yet (user). The first display tests therefore ran without U1, with the matrix on a 5 V power supply of its own ([led_matrix](../display_and_controls/led_matrix.md)).

## 4 · RS

| Ref. | Part | Type | Quantity | net |
|---|---|---|---|---|
| – | Encoder | Elma **E33-VT6C2-M45T** (32 detents, 16 PPR, 1.5 Ncm, E120), RS no. **241-2358** | 1 | €36.79 |
| F1–F8 | Fuse holder 5 × 20 mm, PCB mount, **pitch 15 mm, without polarization pin** | Würth **696106003002** (WR-FSH), RS no. **893-0586** (pack of 10) | 10 (8 needed) | €6.82 |
| F1–F8 | **Cover** for it, sold **separately** | Würth **696122003001**, RS no. **893-0596** | 10 (confirmed 31.10.) | price not noted |

Shipping €14.95 net, delivery 04.11. (user's cart).

**Encoder:** Planned was the E33-VT652-M45T with 16 detents (RS 241-2353). The cart contained the VT6C2, the user kept it on purpose (E120): same pins and same circuitry, only twice as many detents. The firmware therefore counts 2 instead of 4 edges per step ([FW-H04](../../software_design/requirements/firmware.md#fw-h04)). RS describes the shaft differently from Farnell. What counts is the manufacturer part number **M45T** (shaft type 45, [encoder](../display_and_controls/encoder.md)). The power supply costs €122.36 at RS instead of €75.65 at DigiKey (user, 30.10.) and therefore stays with DigiKey.

**Fuse holder:** Found by the user, 30.10.2026. Meets E49: 5 × 20 mm, for soldering in, pitch 15 mm, according to Würth 20 A to UL (E49 calculates with the UL rating), with cover. Not the variant **with** polarization pin (696105003002): The pin needs an additional hole at a fixed position, which may not lie on the perfboard grid. To VDE the holder is approved only for 6.3 A. For Prio 1–4 that is enough (largest fuse 4 A), for F2 (Peltier, Prio 6) the check in issue [#202](https://github.com/Johannes-roth/paludarium/issues/202) applies: if the holder gets warm in operation, switch to a holder with 10 A.

Substitute if not available: Wittko ([10 pieces, pitch 15 mm, 10 A, with cover](https://wittko.eu/product-10-stueck-sicherungshalter-5x20mm-fuer-printmontage-rm-15-mm-10-a-250-v)) or type BLX-A (approved in E49, pitch approx. 22.3 mm). Search terms: “Sicherungshalter 5x20 Print”, “PCB fuse holder 5x20mm cover”, plus “RM 15”. What to look for: 5 × 20 mm, for soldering in, two leads 15 mm apart, 10 A, with cover (with brands often separate), leads thin enough for the perfboard.

## Already on hand

Only what the user has checked personally (date in brackets).

- **LED matrix** Houkem P1.25 64 × 32, **three modules**, module 1 with dark pixels in the top left corner, modules 2 and 3 without errors (03.11., [led_matrix](../display_and_controls/led_matrix.md)), with **power cable** (28.10., unterminated wires at the other end).
- **HUB75 ribbon cable** W2 (03.11., measured through, see “Check when unpacking” below).
- **Board** ESP32-S3-DevKitC-1 N16R8, clone, pack of 2 (02.11., pinout checked, the other checks in the connection table, group C).
- **Calibration solution** for the conductivity (30.10.).
- **CO2 set** with 12 V solenoid valve (01.11., [co2](../actuators/co2.md)).
- **Without a date, enter at the next check:** DOOA Mistflow and circulation pump JYC-D1022 ([paludarium](../../industrial_design/paludarium.md)).
- **Arduino Leonardo** (programmer for the ATtiny, E239) **with Micro-USB data cable** (11.12.).
- **Tools and consumables** (30.10.): breadboard, jumpers and jumper cables, **Dupont cables, “loads of them”** (answer to the question about socket–socket with at least 30 cm, for X10 and X14), perfboards, soldering iron and solder, multimeter (Fluke 115, 03.11.), heat-shrink tubing, USB-C data cable, ferrules with crimping tool. A 5 V power supply with 3.1 A for tests (03.11.).
- **Resistors with 0.25 W** (30.10.): metal film assortment Quadrios 201711P002 (20 values, 1 %, probably 20 pieces per value: 1, 10, 47, 100, 150, 220, 330, 470 Ω, 1, 1.5, 2.2, 4.7, 10, 22, 33, 47, 100, 220, 470 kΩ, 1 MΩ, values checked by the user on 11.11.), Arduino starter kit (among others 20 × 220 Ω, 20 × 10 kΩ, 5 × 1 kΩ, 5 × 4.7 kΩ), plus resistors in the workshop:

| Value | Needed | From where |
|---|---|---|
| 220 Ω | 1 | Assortment, starter kit |
| 1 kΩ | 6 | Assortment |
| 2.2 kΩ | 1 | Assortment |
| 4.7 kΩ | 7 | Assortment and starter kit (5) |
| 10 kΩ | 27 | Assortment (20) and starter kit (20) |
| 27 kΩ | 2 | Workshop, **still to check** (not in the assortment) |
| 47 kΩ | 1 | Assortment |
| 100 kΩ | 11 | Assortment, **count again** (13 of probably 20) |
| 470 kΩ | 1 | Assortment |
| 47 Ω (6) and 100 Ω (2) with 0.6 W | 8 | not on hand (the assortment has only 0.25 W), 1 W types ordered at DigiKey |

During assembly, tick off the values of the table once.

## Not ordered, from the workshop

According to the user (31.10.2026), these small items should be in the workshop. Not checked yet, so not “on hand” yet (rule 1 below). Check before the respective assembly step and enter with a date under “Already on hand”, otherwise buy them.

| What | For what | From |
|---|---|---|
| **Crimping tool for JST-XH** (for the contacts from the JTAREA set) **or pre-crimped XH cables AWG 22**, 2- to 8-pin | X5 (matrix power), the board connectors from the first board on (E229), later X17 and the switch to XH (E99). The crimping tool for ferrules does not fit | **Prio 1** |
| Side cutters, wire strippers, slotted screwdriver for the terminals, lighter or hot air for the heat-shrink tubing | Assembly in general (not asked so far, rule 4) | Prio 1 |
| Drill bit approx. 1.5–2 mm or hand reamer | Retaining clips of the E33 in the perfboard ([encoder](../display_and_controls/encoder.md)), if needed also for the solder pins of power input terminal and fuse holders | Prio 1–2 |
| Second breadboard | On a standard breadboard the DevKitC-1 leaves a row of holes free on only one side (from memory, not checked) | Prio 1 |
| Resistor 33 Ω (not in the assortment) | Only for image errors of the matrix (D12) | Prio 1, if needed |
| 27 kΩ (2 pieces, not in the assortment), count 100 kΩ again | Table above | Prio 2–4 |

**If crimping tool and XH cables are missing at the first test:** For the breadboard test, the unterminated wires of the matrix power cable can for now be soldered directly in place of X5, the plug comes later.

**If 27 kΩ is missing:** combine from the assortment, **22 kΩ + 4.7 kΩ in series** (26.7 kΩ: at 12.6 V there are 3.43 V at the input, at 11.4 V 3.11 V, threshold 2.64 V). Not 22 kΩ alone (3.9 V, too much for the MCP23017) and not 33 kΩ alone (at 11.4 V only 2.65 V, too tight).

## Later, not in this order

- **Prio 5 and 6:** in the [order Prio 5 and 6](order_prio5_6.md) (DigiKey cart, other retailers, what is on hand). K1 is the Omron G2RL-2 DC12 from DigiKey, not the sealed G2RL-24 DC12 at Reichelt: its datasheet has no rated contact current. The Goford G040P04T (Q1) go on the breadboard first for the measurements #188, #189, #193.
- **PH2.0 cables 3-pin** (6 pieces and spare) for the final assembly of X7, X8, X12, X13, X18 and X19: PH2.0 at the DFRobot parts, XH at the other end for board C or G (E99, connection table, section “Connectors”). Not needed for the assembly on the breadboard.
- **Reservoirs and hose** ([reservoirs](../../industrial_design/reservoirs.md)) for running ATO and fertilizer. For the pump test on the breadboard, a glass of water is enough.
- **Enclosure and mounting:** enclosure, standoffs, screws, labels on the sockets (E80), space for the antenna of the board (E118). Not planned yet. To clarify with the enclosure: DC barrel sockets in a metal enclosure ([open_questions](../../project/open_questions.md)).
- **Original board** for the finished device, as soon as available ([open_questions](../../project/open_questions.md)).
- **Deliberately not ordered, because only an option:** KY-040 (fallback if the E33 is missing, E117).

## Order (done, reported on 31.10.2026)

- [x] Fuse holders and covers at RS, together with the encoder.
- [x] DigiKey: file uploaded. F3086-ND was missing afterwards and was added by hand, piezo swapped (E121). 41 rows.
- [x] Amazon: as in section 2. The JST-XH set has no pre-crimped cables (section “Not ordered”).
- [x] D4184: At first a pack of 16 from another listing ordered by mistake, then the checked pack of 8 (B0GXDLXPW4) reordered (31.10.).
- [x] Send the D4184 pack of 16 back to Amazon (user, 04.11.2026: goes back today).
- [x] Eckstein: three converters. Partial delivery not noted.
- [x] RS: E33-VT6C2-M45T instead of VT652, wanted like this by the user (E120).

## Check when unpacking

The checks were in issue [#139](https://github.com/Johannes-roth/paludarium/issues/139) (closed 08.12.2026), the results are here.

- [x] **Ribbon cable:** Check pin 1 at both ends for continuity. Result (03.11.2026): measured without power from the socket at the panel end through the cable to the GPIO at the ESP32, pin 1 is the red core, pins 1, 3, 5, 6, 7, 12 and the GND pins 4, 8, 16 are correct.
- [x] **Board clone:** results in the [connection table](../connection_table.md), group C, “What was delivered” (RGB LED on GPIO48, E237).
- [x] **Supplied items** (08.12.2026): Gravity cables with KIT0021, SEN0205 and DFR0523, screw terminal on the INA219 already soldered on with a pin header supplied, leak sensor 4965 with three right-angle pins soldered on. Pin headers for the Pololu and Adafruit modules: enough spares on hand. Nothing to reorder.
- [x] **Fuses** (23.11.2026): markings and counts as ordered, T3.15A ×4, F2.5A ×2, F1A ×2, T4A ×2, T2A ×2, T1A ×2: F7 and F8 fast-acting, all others time-delay.
- [x] **Perfboard** (23.11.2026): the pins of X2 (MKDS 3) and of the fuse holders fit a leftover piece without force, fuse and cover sit firmly, no drilling needed.
- [x] **Level shifter** (23.11.2026): marking SN74HCT245N (HCT).
- [x] **Encoder** (08.12.2026): marking E33-VT6C2-M45T.
- [x] **Piezo** (08.12.2026): marking AT-2440-TWT-R, but no plus marking on the part. Sticker “Remove after washing” over the sound opening: lift it briefly and mark plus on the housing, solder, clean, then take it off for good, at the latest before the piezo goes into the enclosure (it must come off, with it the piezo is much quieter, E276). If it is already off (the piece from the breadboard): keep the sound hole covered with tape while soldering and cleaning. Polarity: issue [#328](https://github.com/Johannes-roth/paludarium/issues/328).
- [x] **RTC** (08.12.2026): pins in the order VIN, GND, SCL, SDA, VBAT, 32K, SQW, RST. F04 uses the first four, the other four stay open (X9 in the connection table).
- [x] **IEC power cord** (08.12.2026): 0.9 m reaches the outlet.
- [ ] **INA219 for U14, solder jumper A0:** at the assembly, issue [#326](https://github.com/Johannes-roth/paludarium/issues/326).
- [x] **Fuse holder and X1** (11.12.2026, issue [#327](https://github.com/Johannes-roth/paludarium/issues/327)): fuse holder 696106003002 with two leads, no polarization pin, cover 696122003001, both as ordered; the values of 20 A to UL and 6.3 A to VDE come from the datasheet of this part number ([power_supply](../power_supply.md#sources)). A core of 2.5 mm² hardly fits a solder cup of X1: split into two halves, one per cup (point 4 of “X1, pins and polarity” in the [connection table](../connection_table.md#a--supply-and-fusing)). X1 soldered, polarity +12.22 V, no short to the tabs.
- [ ] **D4184 modules:** measure and test under load, issues [#157](https://github.com/Johannes-roth/paludarium/issues/157) (done 21.12.2026, all 8 modules) and [#158](https://github.com/Johannes-roth/paludarium/issues/158) (module 8 with a substitute load done 21.12.2026; still open: the real CO2 valve, and the boost with the Mistflow, which moves to M3).

## So that nothing is missing

Arose from the forgotten HUB75 cable ([15_review_protokoll](../../archive/15_review_protokoll.md), “Funde aus der Bestellung”), extended after the final check (“Schlusscheck der Bestellliste”). Go through it before every order and after every change to this list:

1. **“On hand” only after checking.** A part is under “Already on hand” only if the user has seen it, with a date. “Usually included” does not count.
2. **Every connection to the outside has two ends.** For every part outside the boards and every cable in the assembly plan (`assembly_plan/connections.json`, list “cables”), the table below states where cable and mating connector come from. If a connector is added, a row is added too. Since 31.10.2026 `build.py` generates the list “cables” from the connection table (every connection from a connector X… to a part outside) and from `layout.json`. If the cable is missing for a connector from the section “Connectors” of the connection table, the script reports a warning.
3. **Accessories that are not supplied:** For every device with a mains or data connection, clarify what is in the box (power supply: no IEC power cord).
4. **Ask about tools and consumables,** do not leave them as “if not on hand”.
5. **Availability before selection:** Before a part comes into the concept, check life cycle (“End of Life”, “Last Time Buy”) and stock at at least two retailers for private customers (E131).
6. **What the assembly step needs in addition:** breadboard phase: HUB75 adapter (self-built, connection table D), programming the ATtiny with the Arduino Leonardo (“Arduino as ISP”, E239), without a capacitor.
7. **Cart against list:** After uploading, compare the number of rows. Missing rows are often parts that are not available. On 30.10., however, a row that was in stock was missing too (F3086-ND), so always count. Parts that are ordered from another retailer are listed there as a row of their own, never as “here or there”.
8. **Part numbers instead of names** in parts lists (Octopart finds MKDS 3/2-5,08 only as 1711725), check every export with `octopart/check_exports.py`.
9. **Every part with a concrete listing.** If only a generic name is in the list (e.g. “D4184 module”), choose a listing before the order, enter the link and check photos and description against the check rule in [`octopart/type_checks.csv`](octopart/type_checks.csv). Under one generic name, retailers often sell several designs.
10. **Check sets and variants on the photo** before they go into the cart: What is included, which variant? On 30.10. the JST-XH set had no cables, the listing for the board showed two different boards, for the D4184 a listing other than the checked one ended up in the cart (reordered, sent back), and the RS cart contained the encoder variant with 32 detents.

### External cables and mating connectors (as of 31.10.2026)

| Connection | From where |
|---|---|
| Outlet → power supply | IEC power cord 0.9 m (Amazon) |
| Power supply → X1 | Plug R7B on the power supply, panel-mount socket X1 (DigiKey) |
| X1 → X2 and power paths | Stranded wire 2.5 mm² FLRY-B (Amazon), ferrules (on hand) |
| X4 → matrix (HUB75) | Ribbon cable W2 (Amazon). On the breadboard the self-built adapter, jumper wires from Dupont cables (on hand) |
| X5 → matrix (power) | Power cable of the matrix (on hand, unterminated wires). XH housing and contacts from the JTAREA set (Amazon), crimped with an XH crimping tool, or pre-crimped XH cable AWG 22, both from the workshop (not checked yet) |
| Board connectors X6, X10, X25–X31 (E229) | JST-XH headers and housings from the JTAREA set (Amazon), cables crimped or pre-crimped (workshop, above). The encoder on its breakout board with a straight 5-pin header (built, 11.12.2026), plugged directly into the breadboard, in the device into a 5-pin socket header on board E (E248), on the breadboard the piezo with two soldered cores |
| X7, X8 → temperature probe | Gravity cable from KIT0021 (check when unpacking). Final assembly: own cable XH ↔ PH2.0 (later) |
| X9 → RTC | Module plugged into socket header (set) |
| X12, X13 → level sensor | Gravity cable from SEN0205 (check when unpacking). Final assembly: own cable XH ↔ PH2.0 (later) |
| X14 → leak sensor | Dupont cable socket–socket, 3 cores (on hand). Final assembly: own cable, XH on board C, Dupont socket at the sensor (later) |
| X15 → CO2 valve | DC barrel connector on the valve cable (according to [co2](../actuators/co2.md) measured on 27.10., set on hand since 01.11.) |
| X16 → fogger | DC barrel connector on the Mistflow (on hand) |
| X17 → circulation pump | Pump cable (on hand, the USB plug is cut off, E95), JST-XH like X5 |
| X18, X19 → dosing pumps | Adapter cable from DFR0523 (check when unpacking). Final assembly: own cable XH ↔ PH2.0 (later) |
| X11 → EZO-EC (Prio 5), heat-sink sensor at X8 and X20, X22, X23 → heater, Peltier, fan (Prio 6) | later |
| Board → PC | USB-C data cable (on hand) |
| Arduino Leonardo → PC | Micro-USB data cable (on hand) |
| ATtiny → Arduino Leonardo | Breadboard and jumpers (on hand). The ICSP header of the Leonardo has pins: 3 Dupont cables socket–plug for MOSI, MISO and SCK (check whether they are among the Dupont cables on hand, otherwise buy) |
