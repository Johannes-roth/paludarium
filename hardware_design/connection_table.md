---
type: topic
status: current
description: Every connection of the device in the target design with the pin assignment of ESP32, MCP23017 and ATtiny, all part values and the parts lists per group, the boards with their connectors and pins, plus connectors to the outside, current budget, a pointer to the firmware requirements and checks during assembly.
updated: 2026-12-21
decisions: [E86, E87, E90, E99, E103, E108, E109, E112, E118, E122, E229, E230, E231, E234, E237, E248, E270, E271, E273, E274, E275, E276, E279]
---
# Connection table

This table lists **every connection of the device** in the target design: from where, to where, what it carries, which ground it refers to and how it is made. Connections that are needed only in a later stage are already included. This reserves pins, fuse positions and connections, so nothing has to be rewired later ([project_plan](../project/project_plan.md)). The table is the step before the schematic in KiCad and the basis for the order list.

**This file is the only place for the pin assignment and the part values.** The concept explains the why ([hardware_design/overview](overview.md), [watchdog_main_switch](watchdog_main_switch.md)) and links here. Open checks on the prototype are GitHub issues with the label [`breadboard-test`](https://github.com/Johannes-roth/paludarium/issues?q=label%3Abreadboard-test).

## How to read this table

| Column | Meaning |
|---|---|
| No. | ID of the connection, e.g. A03. The letter is the group |
| From, To | Part and terminal. Designators such as R3 or Q1 are in the parts list under each group |
| Signal / current | What the connection carries, for loads the highest continuous current |
| Voltage | Highest voltage present in operation |
| Relative to | Which ground the voltage refers to. Almost always GND. For loads behind a D4184 the negative terminal is **switched** (see Nets) |
| Wiring | Pin header (signals, below approx. 3 A), screw terminal 5.08 mm (power), wire (soldered) or connector (E49). “Breadboard” appears only where the first build looks different from the boards. For cables from a board to a part outside, the column shows the final assembly with JST-XH, the supplied cables of the initial assembly are in “Connectors” below (E99). An X number between two boards (e.g. X25) is a board connector, JST-XH from the start (E229, “Boards” below), with 12 V or above approx. 3 A a pluggable terminal (X34, X35, E271). **Cross-sections are minimum values**, thicker is allowed if it fits the terminal. Which cross-sections are bought, the user decides later (29.10.2026) |
| Prio | Hardware priority from the [project_plan](../project/project_plan.md) in which the connection is needed (1–6). “Option”: prepared, fitted only if needed. “Spare”: kept free |
| Remarks | Pull-up, pull-down, safe state, special points |

**Small parts in their line** (view “Small parts” of the [assembly plan](assembly_plan/README.md#views)): a resistor, capacitor or diode **in series** stands in “From” → “To” at its place in the line (`X29 → R47 (1 kΩ) → X18 Pin D`, `Q2 base via R3 (10 kΩ)`) or as “via R72” in the remarks. A **branch** stands in the remarks as designator, value, the pin where it branches off, arrow and the other end: `R4 (100 kΩ) base → GND`, ``R36 (10 kΩ) GPB0 → `+3V3` ``, between two pins `R43 (10 kΩ) Q9 gate–source`. A part at the end of the line (`X2 plus → C1 plus`) goes to the ground of the column “Relative to”.

**Terms:** *Pull-up* and *pull-down* are resistors that pull a line to High (supply) or Low (ground) when no active signal drives it. This defines every input, also during boot or when a cable falls off. *Strapping pins* are pins of the ESP32 whose level at start selects the boot mode. *High side* switches the positive line, *low side* the ground line.

## Nets

A *net* is everything that is electrically connected and therefore gets one common name.

| Net | What | Source | Fuse |
|---|---|---|---|
| `+12V_IN` | 12 V before the main switch, rated for 20 A (E49) | power supply via X1, X2 | none (the power supply limits, E49) |
| `+12V_F1` | 12 V for the 5 V buck | behind F1 | F1 |
| `+12V_SW` | 12 V behind the main switch, rated for 20 A | Q1 drain | none, branch fuses behind it |
| `+12V_F2` … `+12V_F6` | one load branch each | behind F2 … F6 | F2 … F6 |
| `+5V` | 5 V circuit, always on | U1 (D36V50F5) | F1. Circulation pump and matrix additionally F7, F8 (E103) |
| `+3V3` | 3.3 V for ESP32, MCP23017 and sensors | regulator on the DevKitC | F1 |
| `+3V3_WD` | 3.3 V only for the watchdog (E74) | U3 (MCP1702) | F1 |
| `+6V_P` | 6 V for the two dosing pumps | U12 (D36V50F6) | F5 |
| `+24V_FOG` | 24 V for the fogger | U11 (U3V50F24) | F4 |
| `GND` | common ground. **Connected to protective earth via the power supply**, so the whole device is earthed ([power_supply](power_supply.md)) | X2 minus | – |
| `CO2−`, `FOG_GND`, `HEATER−`, `PELT−`, `CIRC−` | **switched negatives** behind a D4184 (CO2 valve, boost with fogger, heater, Peltier, circulation pump). When off they sit at approx. +12 V or +5 V relative to GND | OUT− of the D4184 | – |

**Rule for switched negatives:** They must never touch GND, not even through a metal enclosure, a jack, a mounting screw or the shield of a cable. Otherwise the D4184 is bypassed and the load always runs ([hardware_design/overview](overview.md)). Hence panel-mount sockets made of plastic. **This also applies through the tank water:** fogger, heater and circulation pump sit in the water and, when off, are at approx. +12 V or +5 V relative to GND. Their original power supplies were floating, now everything shares one ground. No part in the water may therefore have a conductive connection to GND (e.g. the stainless-steel sleeve of a temperature probe), otherwise direct current flows through the water. It would not only bypass switches but over time also dissolve metal from sleeves and contacts, and shrimp react sensitively to that. Measure on the prototype (issue [#155](https://github.com/Johannes-roth/paludarium/issues/155)).

**Star ground (E86):** The minus terminal of X2 is the star point. The power ground (load branches, D4184, converters) and the signal ground (ESP32, MCP23017, sensors via the 5 V buck) run separately to this point. So the current of the Peltier does not flow through the ground wire of the sensors. How the two grounds run across the boards: “Boards” below (E229).

---

## A · Supply and fusing

From the power supply to the fuses. Everything before the branch fuses F2–F6 is rated for 20 A (E49). Order and values of the fuses: “Fusing” in [power_supply](power_supply.md) (E48).

**Power paths as wire (E86, E229):** The copper traces of the EPLZON boards carry up to approx. 3 A (E229). Every connection above that, and every power path from one board to another or to a module, runs as wire with the cross-section of the connection, soldered directly from solder pad to solder pad (at the terminal, fuse holder, main switch), not over the traces. Where it leaves the board, it runs over a pluggable terminal (X34 to the plate of the loads, X35 to board G, E271). Wire stays allowed below 3 A too. At the first test under full load feel the traces above 1 A after approx. 30 min, hand-warm is fine.

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| A01 | Power supply GST220A12-R7B | X1 panel-mount socket KPJX-PM-4S | 12 V, up to 15 A (fault case 20 A) | 12 V (11.4–12.6 V) | GND | Power DIN plug, locking (E81) | 1 | Plug of the power supply (numbers of Meanwell): pins 1 and 4 plus, 2 and 3 minus. **Socket X1 (numbers of Kycon): pins 2 and 4 plus, 1 and 3 minus**, see “X1, pins and polarity” in group A. Minus = protective earth. Overvoltage protection of the power supply at 105–135 %, i.e. 12.6–16.2 V (datasheet). All parts here tolerate this, the gate of Q1 then sees at most approx. −13 V |
| A02 | X1 socket pins 2 + 4 | X2 plus | `+12V_IN`, 20 A | 12 V | GND | Wire 2.5 mm² (W1), soldered at X1, screwed at X2 | 1 | Socket numbers of Kycon, not those of the plug. **Measure the polarity at the four solder cups before soldering** (“X1, pins and polarity” in group A, issue [#327](https://github.com/Johannes-roth/paludarium/issues/327)). Connect both plus contacts of X1 at the socket, then one core: split core, point 4 in “X1, pins and polarity” |
| A03 | X1 socket pins 1 + 3 | X2 minus (star point) | `GND`, 20 A | – | – | Wire 2.5 mm² (W1) | 1 | same as A02 |
| A04 | X2 plus | C1 plus | Buffer | 12 V | GND | Leads directly on X2 | 2 | Bulk capacitor **before** the main switch (E48, E87). Absorbs the charging current of the capacitors behind Q1. Not needed for the display test (Prio 1) |
| A05 | X2 plus | F1 input | `+12V_IN`, up to 1.5 A | 12 V | GND | Wire 2.5 mm², short | 1 | Sits **before** F1 and is therefore not fused: cross-section for 20 A (E49) |
| A06 | F1 output | U1 VIN | `+12V_F1`, up to 1.5 A | 12 V | GND | Wire 0.75 mm² onto the pin header of the Pololu | 1 | D36V50F5: header pin 3 A, current on the 12 V side at most approx. 1.5 A |
| A07 | U1 GND | X2 minus | Signal ground, up to approx. 3.2 A | – | – | Wire 0.75 mm², use **both GND pins of U1** (3 A each) | 1 | own core to the star point. The return currents of the 5 V circuit also arrive at U1 GND (matrix via X5, circulation pump via M3), together up to approx. 3.2 A (step 4) |
| A08 | U1 VOUT (both pins) | `+5V` distribution, C2 | 5 V, up to 3.2 A | 5 V | GND | Wire 0.75 mm², use both VOUT pins (3 A each) | 1 | Leave EN open: internally 100 kΩ to VIN, converter always on. PG unused |
| A09 | `+5V` distribution | X31 → ESP32 Pin J1-21 (5V) | 5 V, up to 0.45 A | 5 V | GND | X31 (board AB ↔ C), socket header for the DevKitC | 1 | The DevKitC has Schottky diodes between USB and 5V (check on the clone, group C): the USB cable may stay plugged in while the device runs. On the original, without the power supply a plugged-in USB cable powers the whole 5 V circuit through these diodes (1 A), including circulation pump and matrix. **On the delivered clone** USB does not reach the 5 V pin (0.4 V, group C (3)): without the power supply USB powers only the board. Feeding back from the power supply into the PC is not measured and accepted (group C (3)) |
| A10 | ESP32 Pin J1-1, J1-2 (3V3) | `+3V3` distribution | 3.3 V, extra load approx. 0.13 A | 3.3 V | GND | Pin header | 1 | Regulator on the DevKitC (SGM2212 on the original, AMS1117 on the delivered clone, see group C). Supplies MCP23017, RTC, light sensor, EZO-EC, DS18B20, leak sensor, pull-ups. **With the EZO-EC (Prio 5)** the extra load is approx. 0.13 A, of which 80–100 mA the EZO-EC with its isolated carrier board (datasheet V1.6, the 15–20 mA of the product page are without the EZO). With the ESP32 (peak 0.35 A) the AMS1117 then dissipates approx. 0.4 W on average and approx. 0.8 W at Wi-Fi peaks: without the EZO-EC it is measured (FC11 in the [failure analysis](failure_analysis.md)), with it check in issue [#352](https://github.com/Johannes-roth/paludarium/issues/352), stays like this until then (E229 (7)) |
| A11 | X2 plus | Q1 source (Pin 3) | `+12V_IN`, up to 11.2 A (20 A fault) | 12 V | GND | Wire 2.5 mm², soldered to the lead | 2 | Main switch see group B |
| A12 | Q1 drain (Pin 2, metal tab) | Distribution to F2–F6 | `+12V_SW`, up to 11.2 A (20 A fault) | 12 V | GND | Wire 2.5 mm², one run along all five holders | 2 | The tab is at `+12V_SW` and must not touch anything (E77) |
| A13 | `+12V_SW` | F2 input | Peltier and fan, up to approx. 6.7 A | 12 V | GND | Wire 2.5 mm² | 6 | Solder in the holder with Prio 2, fuse 10 A T (UL, ceramic) only with the Peltier (stage 3) |
| A14 | `+12V_SW` | F3 input | Heater, up to 1.7 A | 12 V | GND | Wire 2.5 mm² | 6 | Holder Prio 2, fuse 3.15 A T with stage 2 (E270) |
| A15 | `+12V_SW` | F4 input | Fogger, up to 2.2 A | 12 V | GND | Wire 2.5 mm² | 3 | Holder Prio 2, fuse 4 A T |
| A16 | `+12V_SW` | F5 input | Pump buck, up to 2 A | 12 V | GND | Wire 2.5 mm² | 4 | Holder Prio 2, fuse 3.15 A T |
| A17 | `+12V_SW` | F6 input | CO2 valve, approx. 0.45 A | 12 V | GND | Wire 2.5 mm² | 2 | Fuse 2 A T |
| A18 | X2 minus | X34 (two poles) → power ground (run along the load terminals); X35 → power ground of board G | `GND`, up to 11.2 A | – | – | Wire 2.5 mm² from X2 to X34, from X34 on the plate of the loads wire 2.5 mm²; to X35 and in its cable 1.5 mm² | 2 | Return of all load branches. Separate from the signal ground A07 up to the star point. Two poles of X34 in parallel, 12 A each (E271) |
| A19 | `+5V` distribution | C2 | Buffer 5 V circuit | 5 V | GND | Leads | 1 | against dips caused by matrix, Wi-Fi and circulation pump |

**Build notes (failure analysis, MA11):** Always use ferrules on stranded wire in screw terminals. Retighten the terminals in the 20 A path after a few days of operation, a loose terminal gets hot without anyone noticing. The same for the screws of the pluggable terminals X34, X35. Their plugs have no flange (E271): push them in fully and tie the cable down with a cable tie a few centimeters from the plug (strain relief), so that no pull loosens the plug. Write the value of each fuse next to its holder. Check the polarity of the electrolytic capacitors and of the flyback diode before switching on for the first time. X1: measure the polarity before soldering and keep plus away from the ground tabs (“X1, pins and polarity” below, FA13, FA14).

**X1, pins and polarity:** Meanwell (plug) and Kycon (socket) number the four pins differently. On the socket, pins 1 and 4 are diagonal: soldered together by the numbers of the plug they would connect plus to minus. The cups are named here by their position, as on the bench: **plus left, plus right, minus left, minus right, tab**. Position by the drawings (“Sources” in [power_supply](power_supply.md#sources)); the pairs of cups and the tabs were checked by resistance on 11.12.2026 (issue [#327](https://github.com/Johannes-roth/paludarium/issues/327)), the polarity was measured before soldering on 11.12.2026 and matches the table (point 2):

1. **Hold the socket right:** solder side towards you, the two mounting holes at the top and bottom. The four cups stand in two columns: in one the two cups are further apart (4.4 mm centre to centre), in the other closer (3.7 mm, “Recommended PCB Layout” of Kycon). Turn the socket so that the **wider column is on the right**. The keying notch and the printed numbers are not needed. The cups are now:

| Solder side | left (narrow column) | right (wide column) |
|---|---|---|
| top: **plus** | plus left, pin 4 | plus right, pin 2 |
| bottom: **minus** | minus left, pin 3 | minus right, pin 1 |

2. **Measure before soldering** (steps in [#327](https://github.com/Johannes-roth/paludarium/issues/327)): plug in, black probe on minus right, red probe in turn on plus right and plus left (approx. **+12 V** each) and on minus left (approx. 0 V). The sign counts: **−12 V means plus and minus are swapped.** A probe must never touch two cups at once **nor a tab** (point 3): with the plug in, the tab is on minus right next to the plus cups. The measurement counts, not the drawing: if anything differs, do not solder, correct this table first.
3. **Two flat ground tabs:** besides the four cups the socket has two flat metal tabs on the solder side, on the line between the two mounting holes, one at each hole (“Ground” in the drawing). They are one piece and **not connected**. They touch the metal shell of the plug: with the plug in they are on **minus** (measured 11.12.2026: tab to minus right 0.6 Ω, tab to plus right 1.2 MΩ like plus to minus through the power supply; without the plug no tab connects to any cup). The top tab is only a few millimeters (approx. 1.5–2.5 mm by the recommended PCB layout) from plus left and plus right: solder or a single strand touching it is a short circuit of +12 V in front of all fuses. **Plus must never touch a tab:** put heat shrink over both plus cups after soldering, check as in point 5.
4. **Solder one core 2.5 mm² to both cups of a pole** (done 11.12.2026, [#327](https://github.com/Johannes-roth/paludarium/issues/327)): a whole core hardly fits one cup. Split the stripped end (approx. 5 mm) into two halves, twist each half tightly so that no strand sticks out, tin it and solder one half into each cup of the pole, red to plus left and plus right, black to minus left and minus right. Keep the fork where the halves part short and lead the core straight back, away from the top tab. Slide the heat shrink onto the red core before soldering; afterwards it covers both plus cups and the fork. Using only one cup per pole is not allowed: 7.5 A per contact (E81).
5. **Check after soldering:** plug out, continuity plus against minus and plus against each tab: no beep. Plug in, power supply not in the outlet, plus against minus: no continuous beep (a short chirp while the capacitors of the power supply charge is normal; a half on a wrong cup would connect plus and minus through the cable of the plug). Then, with the free ends of the cores apart so that they cannot touch, the power supply in the outlet, black probe on the black core, red on the red core: approx. +12 V (measured 11.12.2026: +12.22 V). Afterwards the power supply out of the outlet again.

**X2 is the distribution point:** The cable from X1 is screwed into the plug of X2, the wires to C1, F1 and Q1 (A04, A05, A11) are soldered to the solder pins of its header at the bottom (E271). The same at the minus side: signal ground (A07) and power ground (A18) leave the solder pin separately.

The outputs of the fuses F2–F6 and the loads behind them are in group G.

**For the first display test (Prio 1)** a bench power supply or a 5 V power supply with at least 3 A directly at `+5V` will do instead of power supply and buck. The DevKitC is then also connected to USB, which its diodes allow (A09). Do not run the matrix current over the rails of the breadboard (usually meant for only approx. 1 A), but directly from the power supply to the panel.

### Parts A

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| X1 | Power supply panel-mount socket | Kycon KPJX-PM-4S | Enclosure wall | 1 | E81 |
| W1 | Stranded wire | 2.5 mm², red and black, approx. 20 cm each | – | 1 | E81 |
| X2 | Power input terminal | Screw terminal 2-pin, 5.08 mm, **at least 20 A**: Phoenix Contact MKDS 3/2-5,08 (1711725, 24 A, up to 2.5 mm²), on hand from the first order | THT | 1 | E86. Stays a screw terminal, not pluggable: the pluggable PC 5 is not available at Reichelt, the terminal is on hand (user, 15.12.2026, E271). Cheap terminals (often 8–16 A) are not enough here |
| X34 | Power to the plate of the loads | Pluggable terminal 8-pin, 5.08 mm, black: Molex Eurostyle plug 39530-0008 with header 39532-1008 (angled: plugged in from the side), 15 A per pole, wires up to AWG 12 | THT | 2 | E271, E274, pin table in “Boards” |
| C1 | Bulk capacitor | 1000 µF / 25 V, 105 °C, low ESR, pitch 5 mm | radial | 2 | E87 |
| F1 | Fuse | 3.15 A T (5 × 20 mm; 3 A T also works) | in holder | 1 | E48 |
| F2 | Fuse | 10 A T per UL, ceramic | in holder | 6 | E49, only with the Peltier |
| F3 | Fuse | 3.15 A T (E270), from the spares of F1 and F5 | in holder | 6 | |
| F4 | Fuse | 4 A T | in holder | 3 | |
| F5 | Fuse | 3.15 A T | in holder | 4 | |
| F6 | Fuse | 2 A T (after measuring possibly 1 A T) | in holder | 2 | |
| F7 | Fuse circulation pump (5 V side) | 1 A F (fast-acting) | in holder | 3 | E103 |
| F8 | Fuse matrix (5 V side) | 2.5 A F (fast-acting) | in holder | 1 | E103 |
| – | Fuse holder (8×) | 5 × 20 PCB mount, pitch 15 mm, with cover: Würth WR-FSH 696106003002, cover 696122003001 (according to Würth 20 A per UL, 6.3 A per VDE, for F2 the check in issue [#202](https://github.com/Johannes-roth/paludarium/issues/202)) | THT | 1 (F1, F8), 2 (F2–F7) | E49, E103. Solder in all positions at the latest with Prio 2. F7 and F8 fast-acting, all others time-delay: how much current the 5 V converter delivers into a short circuit is not stated (“Sources”, test in issue [#163](https://github.com/Johannes-roth/paludarium/issues/163)), and with little overcurrent a time-delay fuse would take too long |
| U1 | Buck 12 → 5 V | Pololu D36V50F5 (5.5 A) | Module, pin header | 1 | |
| C2 | Electrolytic capacitor 5 V circuit | 470 µF / 16 V, 105 °C | radial | 1 | E86 |
| – | Stranded wire | 0.75 mm², red and black | – | 1 | Bought with the first order, also for all connections with 0.5 mm² (cross-sections are minimum values). 2.5 mm² see W1 |
| – | Stranded wire | 1.5 mm² | – | 6 | Only the Peltier branch (G38, G43–G45), not bought yet |
| – | Ferrules | for 0.5–2.5 mm², with crimping tool | – | 1 | MA11, for every stranded wire in a screw terminal or pluggable terminal |

---

## B · Main switch and watchdog

Design and reasoning in [watchdog_main_switch](watchdog_main_switch.md). Here the connections and values (E87, E88).

**How the circuit works:** R1 holds the gate of Q1 at source potential, Q1 is off. Only when Q2 (ESP32) **and** Q3 (watchdog) conduct does the chain pull the gate down through R2. R1 and R2 divide the 12 V: the gate then sits at approx. −9.8 V relative to source (allowed ±20 V, E112), Q1 is fully on.

**Soft start (E87):** C3 between gate and drain slows the rise of the output voltage to approx. 16 V per millisecond, so the capacitors behind Q1 charge in just under 1 ms instead of microseconds. C4 between gate and source makes sure that Q1 does not turn on briefly when the power supply is plugged in (without C4, C3 would drag the gate along at the voltage step). Consequence of C4: Q1 turns on approx. 3 ms after the enable and off approx. 45 ms after the enable is removed. Neither matters for the purpose. At turn-off Q1 passes through the transition between on and off for approx. 8 ms, the heat this produces is small (below 0.2 J at 11 A). The bulk capacitor C1 before Q1 (A04) supplies the charging current, the power supply hardly sees it.

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| B01 | Q1 gate (Pin 1) | Q1 source via R1 (10 kΩ) | Pull-up, off without signal | 12 V | `+12V_IN` | soldered | 2 | Safe state: off (E43) |
| B02 | Q1 gate | Q1 source via C4 (3.3 µF) | holds the gate when plugging in | 12 V | `+12V_IN` | soldered, short at Q1 | 2 | Ceramic X7R, 50 V |
| B03 | Q1 gate | Q1 drain via C3 (220 nF) | soft turn-on slope | 12 V | GND | soldered, short at Q1 | 2 | Film, 100 V |
| B04 | Q1 gate | R2 (2.2 kΩ) → Q2 collector | Gate current, approx. 1 mA | 12 V | GND | soldered | 2 | |
| B05 | Q2 emitter | Q3 collector | Series connection = AND | < 1 V | GND | soldered | 2 | Q2 on top (ESP32), Q3 below (watchdog) |
| B06 | Q3 emitter | GND (signal ground) | | – | – | soldered | 2 | |
| B07 | ESP32 GPIO15 | X25 → Q2 base via R3 (10 kΩ) | Enable ESP32, High = on | 3.3 V | GND | X25 (board AB ↔ C) | 2 | R4 (100 kΩ) base → GND. GPIO15 has no pull-up and no High pulse at start, only, like GPIO1–17, a Low pulse of approx. 60 µs: harmless, Low means off (E89, datasheet table 2-2, step 4) |
| B08 | ATtiny PB3 (Pin 2) | Q3 base via R5 (4.7 kΩ) | Enable watchdog, High = on | 3.3 V | GND | soldered | 2 | R6 (4.7 kΩ) base → GND: unpowered or missing ATtiny = off (E74), also when GPB3 drives High: the base stays below approx. 0.3 V (E210). Base current from the ATtiny approx. 0.38 mA |
| B09 | ATtiny PB3 (Pin 2) | R7 (47 kΩ) → X25 → MCP23017 GPB3 | Feedback: does the watchdog enable? | 3.3 V | GND | X25 | 2 | Tap **before** R5 (E82). R8 (470 kΩ) at GPB3 → GND on board C (a pulled X25 reads “not enabled”), internal pull-up of the MCP **off**: it would back-feed an unpowered ATtiny through R7, and without the ATtiny GPB3 would lie between the thresholds and could read “enabled” ([FW-S27](../software_design/requirements/firmware.md#fw-s27)). R7 is much larger than R5 and R6, so GPB3 cannot switch on Q3, not even as an output High (E210). High at the MCP: approx. 2.9 V (threshold 2.64 V) |
| B10 | ESP32 GPIO16 | X25 → ATtiny PB2 (Pin 7) via R12 (10 kΩ) | Heartbeat (pulses) | 3.3 V | GND | X25 | 2 | R13 (100 kΩ) at PB2 → GND: an ESP32 in reset delivers a clean Low instead of noise that could count as transitions. PB2 = INT0 for counting. Do not run the line parallel to the lines of matrix and piezo (E145) |
| B11 | MCP23017 GPB7 | X25 → ATtiny PB0 (Pin 5) via R14 (10 kΩ) | Clear the lockout (fixed pattern, E75) | 3.3 V | GND | X25 | 2 | R15 (100 kΩ) at PB0 → GND. GPB7 can only be an output (E89) |
| B12 | ATtiny PB4 (Pin 3) | Q4 base via R9 (10 kΩ) | Reset of the ESP32 | 3.3 V | GND | soldered | 2 | R10 (100 kΩ) base → GND |
| B13 | Q4 collector | R11 (220 Ω) → X25 → ESP32 J1-3 (RST/EN) and MCP23017 RESET (Pin 18) | pulls EN Low | 3.3 V | GND | X25 | 2 | Only pulls down (E74). R11 limits the discharge current of the capacitor at EN. Emitter to GND |
| B14 | ATtiny RESET (Pin 1) | `+3V3_WD` via R16 (10 kΩ) | Reset inactive | 3.3 V | GND | soldered | 2 | C18 (100 nF) RESET → GND, directly at pin 1/pin 4: an interference pulse no longer resets the ATtiny and clears its counter of interventions (E216, source in [watchdog_main_switch](watchdog_main_switch.md#sources)). The ATtiny is programmed only outside the circuit (E85) |
| B15 | `+5V` | U3 VIN (Pin 2) | Supply watchdog, a few mA | 5 V | GND | soldered | 2 | C6 (1 µF) VIN → GND |
| B16 | U3 VOUT (Pin 3) | ATtiny VCC (Pin 8) | `+3V3_WD` | 3.3 V | GND | soldered | 2 | C7 (1 µF) VOUT → GND, C5 (100 nF) VCC → GND directly at pin 8/pin 4 |
| B17 | U3 GND (Pin 1), ATtiny GND (Pin 4) | GND | | – | – | soldered | 2 | |
| B18 | ATtiny PB1 (Pin 6) | – | free | – | – | – | Spare | MISO when programming on the Leonardo (E239). Set as output Low in the firmware |
| B20 | `+12V_SW` | R63 (27 kΩ) → X25 → MCP23017 GPB6 | Feedback: voltage behind the main switch, High = on | 12 V → 3.3 V | GND | X25 | 2 | E101. R64 (10 kΩ) GPB6 → GND, C16 (100 nF) GPB6 → GND, both on board C: a pulled X25 reads “off”, and only the 27 kΩ of R63 hang on the connector, never 12 V directly (E229). At 12.6 V the input sees 3.4 V, at 11.4 V still 3.1 V (threshold 2.64 V). Self-test in 5 steps ([failure analysis](failure_analysis.md), MA3). The divider discharges the capacitors behind Q1 within a few seconds after switch-off |

**ATtiny85, pinout (E88):**

| Pin | Name | ISP function | Function | Direction |
|---|---|---|---|---|
| 1 | PB5 / RESET | RESET | Reset, stays reset (otherwise no ISP on the Leonardo) | – |
| 2 | PB3 | – | **Enable** main switch (B08) and feedback (B09) | Output |
| 3 | PB4 | – | **Reset of the ESP32** (B12) | Output |
| 4 | GND | GND | GND | – |
| 5 | PB0 | MOSI | Clear the lockout (B11) | Input |
| 6 | PB1 | MISO | free (B18) | Output (Low) |
| 7 | PB2 | SCK | Heartbeat (B10) | Input |
| 8 | VCC | VCC | `+3V3_WD` | – |

The two outputs are on pins the ISP does not use (E88). The ATtiny is programmed only outside the circuit on the Arduino Leonardo (E239), the power board has no ISP header (E216). **Never connect the Leonardo (5 V) in the circuit.** Clock: internal oscillator, so PB3 and PB4 are free. Fuses: BOD 2.7 V (E74).

**Build note flashing (E114):** Before every flashing or debugging of the ESP32 over USB, take the ATtiny out of its socket and put it back in afterwards. The same as long as the firmware does not send heartbeats yet. **Pull and insert the ATtiny only without power**, like the DevKitC (D14): under power the leads make contact in random order, and inserted the wrong way round, plus and minus are swapped. Flashing itself is done with the power supply plugged in (A09). Order: power supply off, pull the ATtiny, check that the minus line at X1 is firmly connected (A03, otherwise the return current flows unnoticed over the USB cable and the PC, E216), power supply on, flash, power supply off, insert the ATtiny (mind the notch, pin 1 is marked next to the socket on the power board, E158), power supply on. Without the ATtiny the main switch stays off (R6, also if a firmware error drives GPB3 High, E210) and there is no reset (R10). Loads can be tested only with the ATtiny inserted. OTA updates over Wi-Fi do not need this.

### Parts B

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| Q1 | Main switch | Goford G040P04T (P-channel, 40 V, 3.7 mΩ at −10 V, gate ±20 V), on the breadboard the Vishay SUP53P06-20-E3 | TO-220 | 2 | E275. Pin 1 gate, 2 drain (tab), 3 source, as the Vishay. **Without heat sink** up to 11.2 A (Prio 6, worst case): approx. 0.7 W, approx. 35 K above the enclosure air. Soldered in for good when the power board is built, from the DigiKey order of Prio 5 and 6 |
| R1 | Pull-up gate | 10 kΩ | 0.25 W, through-hole | 2 | |
| R2 | Gate resistor | 2.2 kΩ | 0.25 W | 2 | |
| C3 | Gate–drain | 220 nF / 100 V, film, pitch 5 mm | radial | 2 | E87 |
| C4 | Gate–source | 3.3 µF / 50 V, ceramic X7R, pitch 5.08 mm | radial | 2 | E87 |
| Q2, Q3, Q4 | Small-signal transistor | BC547 (B or C) | TO-92 | 2 | E82. Check the pinout C-B-E |
| R3, R9 | Base resistor | 10 kΩ | 0.25 W | 2 | |
| R5 | Base resistor Q3 | 4.7 kΩ | 0.25 W | 2 | E210 |
| R4, R10 | Base pull-down | 100 kΩ | 0.25 W | 2 | |
| R6 | Base pull-down Q3 | 4.7 kΩ | 0.25 W | 2 | E210 |
| R7 | Protection resistor feedback | 47 kΩ | 0.25 W | 2 | against back-feeding (E74) and against switching on Q3 from GPB3 (E210) |
| R12, R14 | Protection resistor watchdog line | 10 kΩ | 0.25 W | 2 | against back-feeding (E74) |
| R8 | Pull-down feedback | 470 kΩ | 0.25 W | 2 | E210 |
| R13, R15 | Pull-down | 100 kΩ | 0.25 W | 2 | |
| R11 | Collector resistor EN | 220 Ω | 0.25 W | 2 | |
| R16 | Reset pull-up | 10 kΩ | 0.25 W | 2 | |
| U2 | Watchdog | ATtiny85-20PU | DIP-8 in socket | 2 | E44 |
| – | IC socket | 8-pin, **with turned contacts** (machined-pin socket) | DIP | 2 | The ATtiny is moved before every flashing over USB (E114), a machined-pin socket copes better with that |
| U3 | Regulator watchdog | MCP1702-3302E/TO | TO-92 | 2 | E74. Pin 1 GND, 2 VIN, 3 VOUT |
| C5 | Decoupling capacitor | 100 nF / 50 V, ceramic | radial | 2 | |
| C18 | Reset filter ATtiny | 100 nF / 50 V, ceramic | radial | 2 | E216, directly at pin 1 and pin 4 |
| C6, C7 | Regulator capacitors | 1 µF / 50 V, ceramic X7R | radial | 2 | at least 1 µF at the output according to the datasheet |
| R63 | Divider feedback, top | 27 kΩ | 0.25 W | 2 | E101 |
| R64 | Divider feedback, bottom | 10 kΩ | 0.25 W | 2 | |
| C16 | Filter feedback | 100 nF / 50 V, ceramic | radial | 2 | |

---

## C · ESP32 and MCP23017

### Rules for choosing pins (E89)

From the datasheet of the ESP32-S3 (table 2-1: state of the pins at reset, table 2-2: short pulses at power-up) and the schematic of the DevKitC-1 v1.1:

- **Not usable:** GPIO19/20 (USB for programming), **GPIO38** (RGB LED on the original board, kept free; on the delivered clones the LED sits on GPIO48 next to matrix B, E182, E237) and **GPIO44** (receive line of UART0, actively driven by the USB-UART converter on the board). **Also GPIO35–37 (E108):** the modules N8R8 and N16R8 have octal PSRAM, which uses these three pins internally. That leaves **29 pins**.
- **Strapping pins** GPIO0, 3, 45, 46, plus **GPIO43** (prints text at boot) and **GPIO18** (short High pulse at power-up): only for the color data of the matrix. They go into high-impedance inputs of the 74HCT245 and draw nothing. As long as OE keeps the matrix dark, their twitching is invisible. Since E182 the matrix needs only three color lines, GPIO3, 18 and 46 are spare and keep this rule.
- **Loads, main switch, heartbeat:** only pins without pull-up at reset and without High pulse. GPIO1–17 (including GPIO15 and 16, in the datasheet XTAL_32K_P/N) have a Low pulse of approx. 60 µs at power-up. That is harmless for a load with pull-down, Low means off anyway. **Checked on the breadboard** (#154, 08.12.2026, second DevKitC without wiring, firmware of `src/firmware/`, green LED with 1 kΩ to GND): at GPIO15, 16, 17, 6, 7, 21 and 1 the LED stays dark at power-on (USB plugged in), after the button RST and while the firmware runs. Counter-check of the wiring: at GPIO42 (matrix CLK, driven by the firmware) the LED glows. So no pin is visibly High. The LED cannot show a weak pull-up (its current is too small to light it), a High pulse below approx. 1 ms or a Low level: for these the datasheet above applies.
- **GPIO39** has a weak pull-up after reset. It therefore gets an input that has a pull-up anyway (fan tach).
- **Inputs with pull-up** never on GPIO0, 45, 46: a hanging bus or a pressed push button could change the boot mode.

The ESP32 is programmed and read **only over the USB port “USB”** (GPIO19/20, native USB), not over the port “UART”: GPIO43 is taken by the matrix.

### ESP32-S3-DevKitC-1, pinout

**Check when unpacking:** variant (N16R8, none with “V” such as N32R16V, there GPIO47/48 work at 1.8 V) and revision of the board. On v1.0 the RGB LED sits on GPIO48. On the delivered clones it does, and matrix B still stays on GPIO48 (E237).

**In addition for the clone (E118),** before plugging it in for the first time: (1) **44 pins**, labeled in exactly the order of the table below (J1-1 3V3 to J1-22 G, J3-1 G to J3-22 G). Some clones have 42 pins or a different order, then do not build them in and decide again. (2) **RGB LED:** which GPIO it is connected to (38 or 48), then as above. If there is a solder jumper “RGB”, open it. (3) **Solder jumper between USB and the 5 V pin** (often labeled “IN-OUT” or “USB-OTG”): it must be open so that the 5 V pin is separated from USB by a diode as on the original (A09). If it is closed, the power supply feeds into the PC when a USB cable is plugged in. Check with the multimeter: there may be continuity between VBUS of the USB socket and J1-21 only in the forward direction of a diode. (4) **Antenna:** the variant bought has an antenna connector (addendum to E118). According to the listing photo, a 0 Ω resistor next to the connector selects between PCB antenna and connector. Look at how it is set: on “external”, screw on the supplied antenna before Wi-Fi runs for the first time. On “internal”, do not resolder anything. (5) **Flash and PSRAM:** at the first connection read with `esptool.py flash_id` or in the Arduino IDE (below): 16 MB flash and 8 MB built-in PSRAM. The pin assignment (GPIO35–37 taken, E108) assumes the octal PSRAM of the N16R8.

**What was delivered** (user, photo of the board and first connection, 02.11.2026): (1) is checked, the pinout matches the table below. The listing had shown two different boards (one with 44 pins and the USB-serial converter CH343P, one with 42 pins in a different order and the regulator AMS1117). Delivered was a mix: **44 pins in the order of the original, with the 3.3 V regulator AMS1117**. The USB-serial converter was not read off. The module is labeled “ESP32-S3-N16R8”, “WiFi+BT Module”, without “WROOM”, so it is probably not a module from Espressif but a clone module with the ESP32-S3 chip. On the board: a PCB antenna and a small antenna connector (u.FL/IPEX) on the module, two USB-C sockets (which one is “USB” and which “UART” was not visible in the photo), the buttons RST and BOOT, an RGB LED (probably WS2812, labeled “RGB”), three small LEDs (the red one lights as soon as there is power), and the solder jumpers “RGB” next to the RGB LED and “IN-OUT” at the left pin row, probably between USB and the 5 V pin. **Results of (2) to (6)** (user, 23.11. to 08.12.2026, issue [#139](https://github.com/Johannes-roth/paludarium/issues/139), both boards labeled N16R8, measured on the spare): (2) the RGB LED sits on **GPIO48** (sketch [`rgb_led_test`](../src/breadboard/rgb_led_test/README.md)); no solder jumper “RGB” is recognizable as a bridge; in all display tests the LED stayed dark, matrix B stays on GPIO48 (E237). (3) IN-OUT is open, so the 5 V pin is not bridged to USB. With USB at the socket “USB” and no power supply, J1-21 shows 0.4 V: USB does not reach the 5 V pin, unlike on the original (A09). Not measured: whether the power supply can feed back from the 5 V pin through USB into the PC. Accepted by the user (08.12.2026): behind a diode at most approx. 4.7 V would arrive against the 5 V of the PC. (4) The 0 Ω resistor stands upright to the left of the antenna connector, by the listing photo “internal”: the PCB antenna is active, nothing is attached. (5) 16 MB flash, 8 MB PSRAM (OPI), chip rev 2. (6) Left socket “USB” (native USB, GPIO19/20), right socket “COM” (CH343P). The three small LEDs: red lights with power; green and blue blink with the factory firmware and in the display test, probably the TX/RX LEDs of the CH343P at UART0 (GPIO43/44, not checked). Still open: (7) **does a port appear without the download mode** once our own firmware runs (below, issue #236).

**First connection** (clone, Arduino IDE on the Mac, 02.11.2026): At first no port appeared at either USB-C socket. The download mode helped: hold BOOT, plug in the USB cable, release BOOT. Then upload, then press RST, only then the program starts. The port is called `/dev/cu.usbmodem…`, so it is the native USB of the ESP32 (GPIO19/20). Probably the preinstalled firmware had not enabled native USB, hence (7). Settings: board “ESP32S3 Dev Module”, USB CDC On Boot “Enabled”, flash size 16 MB, **Flash Mode “QIO 80MHz”** (with “OPI 80MHz”, the default of the board “ESP32S3 Dev Module Octal (WROOM2)”, a sketch uploads without error but does not start: the N16R8 has quad flash, only the PSRAM is octal, #139). The serial monitor runs over the same socket. For (5) the output of the Arduino IDE when uploading shows the flash, the PSRAM a small program with “PSRAM: OPI PSRAM” that prints `ESP.getPsramSize()`.

| Pin | Name | Function | No. | Prio |
|---|---|---|---|---|
| J1-1, J1-2 | 3V3 | `+3V3` distribution | A10 | 1 |
| J1-3 | RST (EN) | Reset from the watchdog (Q4), MCP23017 RESET | B13, C06 | 2 |
| J1-4 | GPIO4 | I²C-2 SDA (RTC, light sensor, EZO-EC, current sensors) | C07 | 2 |
| J1-5 | GPIO5 | I²C-2 SCL | C08 | 2 |
| J1-6 | GPIO6 | ATO pump, servo signal | G23 | 4 |
| J1-7 | GPIO7 | Fertilizer pump, servo signal | G29 | 4 |
| J1-8 | GPIO15 | Main switch enable (Q2) | B07 | 2 |
| J1-9 | GPIO16 | Heartbeat to the watchdog | B10 | 2 |
| J1-10 | GPIO17 | Piezo (Q5) | E08 | 2 |
| J1-11 | GPIO18 | **free** (spare, High pulse at power-up, E182) | – | Spare |
| J1-12 | GPIO8 | I²C-1 SDA (MCP23017 only) | C02 | 2 |
| J1-13 | GPIO3 | **free** (spare, strapping pin, E182) | – | Spare |
| J1-14 | GPIO46 | **free** (spare, strapping pin, no pull-up, E182) | – | Spare |
| J1-15 | GPIO9 | I²C-1 SCL (MCP23017 only) | C03 | 2 |
| J1-16 | GPIO10 | Encoder A | E02 | 2 |
| J1-17 | GPIO11 | Encoder B | E03 | 2 |
| J1-18 | GPIO12 | Encoder push button | E04 | 2 |
| J1-19 | GPIO13 | 1-Wire bus 1: DS18B20 no. 1 | F01 | 4 |
| J1-20 | GPIO14 | 1-Wire bus 2: DS18B20 no. 2, heat-sink sensor | F02 | 4 |
| J1-21 | 5V | `+5V` | A09 | 1 |
| J1-22 | G | GND | – | 1 |
| J3-1 | G | GND | – | 1 |
| J3-2 | TX (GPIO43) | Matrix R1 (blue on this panel) | D01 | 1 |
| J3-3 | RX (GPIO44) | **not used** (USB-UART converter) | – | – |
| J3-4 | GPIO1 | Fan PWM (Q13) | G41 | 6 |
| J3-5 | GPIO2 | Matrix C (row data) | D09 | 1 |
| J3-6 | GPIO42 | Matrix CLK | D12 | 1 |
| J3-7 | GPIO41 | Matrix LAT | D13 | 1 |
| J3-8 | GPIO40 | Matrix OE | D14 | 1 |
| J3-9 | GPIO39 | Fan tach | G42 | 6 |
| J3-10 | GPIO38 | not used (RGB LED on the original board; on the delivered clones it sits on GPIO48, E182, E237) | – | – |
| J3-11 | GPIO37 | **not usable** (octal PSRAM, E108) | – | – |
| J3-12 | GPIO36 | **not usable** (octal PSRAM) | – | – |
| J3-13 | GPIO35 | **not usable** (octal PSRAM) | – | – |
| J3-14 | GPIO0 | Matrix G1 | D02 | 1 |
| J3-15 | GPIO45 | Matrix B1 (red on this panel) | D03 | 1 |
| J3-16 | GPIO48 | Matrix B (rows off); on the delivered clones also the data input of the RGB LED (E237) | D08 | 1 |
| J3-17 | GPIO47 | Matrix A (row clock) | D07 | 1 |
| J3-18 | GPIO21 | Heater gate (M4) | G33 | 6 |
| J3-19 | GPIO20 | USB D+ | – | – |
| J3-20 | GPIO19 | USB D− | – | – |
| J3-21, J3-22 | G | GND | – | 1 |

**Pin budget (E108, E182):** 26 of 29 usable pins used, 9 of them for the matrix (R1, G1, B1, the row lines A, B, C, and CLK, LAT, OE). **3 spare: GPIO3, 18 and 46.** They are strapping pins or twitch High at power-up, so they suit only uses that tolerate this, never a load (rules above, E89). This is how it adds up:
- The address line E is dropped: HUB75 pin 8 is GND (measured 28.10.2026, E90).
- Of A–D the panel uses A (row clock), B (rows off) and C (row data), D has no function (test 03.11.2026, [led_matrix](display_and_controls/led_matrix.md)). They are on **GPIO47, 48 and 2** (all without pull-up and without High pulse at start).
- R2, G2 and B2 have no effect on this panel, one data line per color feeds the whole row (E182).
- The **second I²C bus** (GPIO4/5) is firmly planned (E100, E108): only the MCP23017 is on the first, RTC, light sensor, EZO-EC and the current sensors are on the second.
- The switches of the dosing pumps sit on the MCP23017 (GPB4, GPB5), the servo signals stay on the ESP32.
- The interrupt line of the MCP23017 (INTA) is dropped, the firmware polls it in every loop cycle (MA6).

The spare pins do not suit a load. If more inputs or outputs are needed later: a second MCP23017 on the first bus (address 0x21).

### MCP23017, pinout

Address 0x20 (A0–A2 to GND). After a reset all pins are inputs and high-impedance, the internal pull-ups off. **According to the current datasheet, GPA7 and GPB7 can only be outputs**, so they get only outputs.

| Pin | Name | Direction | Function | Without signal | No. | Prio |
|---|---|---|---|---|---|---|
| 21 | GPA0 | Output | CO2 valve, gate (M1) | R38 → off | G03 | 2 |
| 22 | GPA1 | Output | Fogger, gate (M2) | R39 → off | G09 | 3 |
| 23 | GPA2 | Output | Circulation pump **off** (Q8), High = pump off | R42 → pump **on** | G15 | 3 |
| 24 | GPA3 | Output | Peltier on, gate (M5), both directions (E273) | R56 → off | G37 | 6 |
| 25 | GPA4 | Output | Peltier direction: relay K1 over Q14, High = heat (stage 4, E273) | R58 → cool | G39 | 6 |
| 26 | GPA5 | Output | spare (E273), held Low | nothing hangs on it | G40 | 6 |
| 27 | GPA6 | Input | Feedback CO2 switch: `CO2−` via divider, High = valve unpowered | R66 → Low | G48 | 2 |
| 28 | GPA7 | Output only | spare (E276), held Low | nothing hangs on it | E11 | – |
| 1 | GPB0 | Input | Level sensor 1 (target level), High = wet | Pull-up → “wet” | F10 | 4 |
| 2 | GPB1 | Input | Level sensor 2 (overfill protection), High = wet | Pull-up → “wet” | F11 | 4 |
| 3 | GPB2 | Input | Leak sensor, High = wet | internal pull-up → “wet” | F12 | 4 |
| 4 | GPB3 | Input | Watchdog feedback, High = enables | R8 → “not enabled” | B09 | 2 |
| 5 | GPB4 | Output | ATO pump, switch (Q10), High = on | R46 → off | G21 | 4 |
| 6 | GPB5 | Output | Fertilizer pump, switch (Q12), High = on | R52 → off | G27 | 4 |
| 7 | GPB6 | Input | Feedback main switch: `+12V_SW` via divider, High = on | R64 → Low | B20 | 2 |
| 8 | GPB7 | Output only | Clear the lockout → ATtiny PB0 | R15 → nothing | B11 | 2 |

**Pin budget:** 14 of 16 used. GPA5 is spare since the polarity relay (E273), GPA7 since the piezo runs on 5 V only (E276): both are outputs held Low, nothing hangs on them. The pump switches are on GPB4 and GPB5 (E108), the feedback inputs from the failure analysis on GPA6 and GPB6 (E101, E102). No pin is free for physical buttons (E59). If physical buttons come after all: a second MCP23017 on the same bus (0x21). Port B therefore also has outputs (GPB4, GPB5, GPB7).

### Connections C

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| C01 | `+3V3` | U5 VDD (Pin 9) | Supply MCP23017 | 3.3 V | GND | soldered | 2 | E83. C8 (100 nF) VDD → GND directly at pin 9/10. VSS (pin 10) to GND |
| C02 | ESP32 GPIO8 | I²C-1 SDA: U5 Pin 13 | Data, 100 kHz | 3.3 V | GND | Pin header, soldered | 2 | R18 (4.7 kΩ) GPIO8 → `+3V3`. Only the MCP23017 is on the first bus (E100, E108) |
| C03 | ESP32 GPIO9 | I²C-1 SCL: U5 Pin 12 | Clock, 100 kHz | 3.3 V | GND | Pin header, soldered | 2 | R19 (4.7 kΩ) GPIO9 → `+3V3` |
| C04 | U5 A0, A1, A2 (Pins 15–17) | GND | Address 0x20 | – | – | soldered | 2 | First bus: MCP23017 0x20. Second bus: VEML7700 0x10, INA219 0x40 and 0x41, EZO-EC 0x64, DS3231 0x68 |
| C05 | U5 INTA (Pin 20) | – | free | – | – | – | Spare | E108: unused, the ESP32 polls the MCP23017. Leave INTA and INTB (pin 19) open, they are outputs |
| C06 | U5 RESET (Pin 18) | ESP32 EN (J1-3) | Reset together with the ESP32 | 3.3 V | GND | soldered | 2 | Resets the MCP when EN is Low (power-up, watchdog). **A software restart of the ESP32 does not reset it**, see “Firmware implications” |
| C07 | ESP32 GPIO4 | I²C-2 SDA: RTC, light sensor, EZO-EC, U13, U14 | Data, 100 kHz | 3.3 V | GND | Pin header, soldered | 2 | R73 (4.7 kΩ) GPIO4 → `+3V3`. Second bus (E100, E108). GPIO4 has only a short Low pulse at start, harmless. With the pull-ups of the modules approx. 1.2 kΩ in the worst case, just under 3 mA. **Solder in R73, R74 only after measuring:** all modules plugged in, unpowered, measure the resistance SDA → `+3V3`. Below approx. 2 kΩ, R73 and R74 stay out. Leaves board C over X10 (light sensor), X11 (EZO-EC), X32 (U13) and X33 (U14), E229, E271 |
| C08 | ESP32 GPIO5 | I²C-2 SCL: RTC, light sensor, EZO-EC, U13, U14 | Clock, 100 kHz | 3.3 V | GND | Pin header, soldered | 2 | R74 (4.7 kΩ) GPIO5 → `+3V3`, after measuring as in C07 |

### Parts C

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| U4 | Controller | ESP32-S3-DevKitC-1 **N16R8, clone** (for now, E118, no original available), bought with antenna connector, antenna selected by a 0 Ω resistor | Module | 1 | E118, pin assignment as in E108. No variant with “V”. Checks when unpacking above in group C |
| – | Socket header | 1 × 22, 2.54 mm (2×) | THT | 1 | ESP32 plugged in, replaceable |
| U5 | I/O expander | MCP23017-E/SP | DIP-28 (narrow, 7.62 mm) in socket | 2 | E83 |
| – | IC socket | 28-pin, narrow | DIP | 2 | |
| C8 | Decoupling capacitor | 100 nF / 50 V, ceramic | radial | 2 | |
| R18, R19 | I²C pull-ups, first bus | 4.7 kΩ | 0.25 W | 2 | |
| R73, R74 | I²C pull-ups, second bus | 4.7 kΩ | 0.25 W | 2 | E108. Order with the rest, solder in only after measuring (C07) |

---

## D · Matrix

HUB75 via two level shifters 74HCT245 (E38, [led_matrix](display_and_controls/led_matrix.md)): they reliably read the 3.3 V of the ESP32 as High and output 5 V. Both work permanently in one direction (A → B) and are always enabled. **Tested on the module** (02. and 03.11.2026, [led_matrix](display_and_controls/led_matrix.md)): the panel uses nine lines, R1, G1, B1, A, B, C, CLK, LAT and OE (E182). The address line E is dropped, HUB75 pin 8 is GND (E90). R2, G2, B2 and D have no effect: their level shifter inputs are on GND, so these panel inputs are held Low and are not open (D04–D06, D10). The test ran on other pins without level shifters, the pins here are not tested yet.

**Safe state (E90):** R20 pulls OE before the level shifter High. As long as the ESP32 does not actively drive (start, crash, reset), the matrix stays dark, and no row can stay lit at full load ([led_matrix](display_and_controls/led_matrix.md)). That is why OE is on a normal pin (GPIO40) and not on a strapping pin: GPIO45/46 need Low at start and do not tolerate a pull-up.

**HUB75 pin 8 (E90, E108):** On some panels pin 8 is the address line E, on others GND. On our own panel it is GND (measured 28.10.2026). A level shifter on pin 8 would drive against ground there, so there is no line E: the input U7 A5 is tied to GND (D11), pin 8 is connected to GND like pins 4 and 16 (D15), another return path for the fast clock. On another panel where pin 8 is line E, E would just be fixed Low, nothing breaks.

**Wiring (E90):** On the breadboard a **home-made adapter**: the second box header 2 × 8 on a piece of perfboard, each of its rows connected via jumper wires to its own pin header 1 × 8, the two pin headers so far apart that they sit on either side of the center channel. Cut Dupont cables are enough for the jumper wires, 0.75 mm² is too thick for them. On board D a **box header 2 × 8** (straight, 2.54 mm, e.g. WSL 16G). The key of the box header makes sure the cable fits only the right way round. Ribbon cable 16-pin with two IDC sockets, pin 1 on the panel is marked “MARK”. **On the panel into the connector IN** (right, [led_matrix](display_and_controls/led_matrix.md)), not into OUT: there are outputs of the panel, and the level shifters would drive against them (step 4). Keep the cable as short as possible (below approx. 50 cm).

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| D01 | ESP32 GPIO43 | X26 → U6 A1 (Pin 2) → B1 (Pin 18) → HUB75 Pin 1 | R1 (blue on this panel, whole row) | 3.3 V → 5 V | GND | X26 (board C ↔ D), ribbon cable | 1 | UART0 TX: twitches at boot, harmless with OE off |
| D02 | ESP32 GPIO0 | X27 → U6 A2 (3) → B2 (17) → HUB75 Pin 2 | G1 (green, whole row) | 3.3 V → 5 V | GND | X27 (board C ↔ D), ribbon cable | 1 | Strapping pin, boot button of the board. No pull-down on this line |
| D03 | ESP32 GPIO45 | X27 → U6 A3 (4) → B3 (16) → HUB75 Pin 3 | B1 (red on this panel, whole row) | 3.3 V → 5 V | GND | same as D02 | 1 | Strapping pin, must be Low at start: **no pull-up** |
| D04 | GND | U6 A4 (Pin 5) → B4 (Pin 15) → HUB75 Pin 5 | R2, held Low (no effect on this panel) | 0 V | GND | same as D01 | 1 | E182: input on GND, so the panel input is not open. GPIO3 is spare |
| D05 | GND | U6 A5 (6) → B5 (14) → HUB75 Pin 6 | G2, held Low | 0 V | GND | same as D01 | 1 | E182. GPIO46 is spare |
| D06 | GND | U6 A6 (7) → B6 (13) → HUB75 Pin 7 | B2, held Low | 0 V | GND | same as D01 | 1 | E182. GPIO18 is spare |
| D07 | ESP32 GPIO47 | X26 → U7 A1 (2) → B1 (18) → HUB75 Pin 9 | A (row clock) | 3.3 V → 5 V | GND | same as D01 | 1 | E108. No pulse at start |
| D08 | ESP32 GPIO48 | X26 → U7 A2 (3) → B2 (17) → HUB75 Pin 10 | B (rows off, 1 = dark) | 3.3 V → 5 V | GND | same as D01 | 1 | E108. No pulse at start |
| D09 | ESP32 GPIO2 | X26 → U7 A3 (4) → B3 (16) → HUB75 Pin 11 | C (row data) | 3.3 V → 5 V | GND | same as D01 | 1 | E108. Short Low pulse at start, harmless with a dark matrix |
| D10 | GND | U7 A4 (5) → B4 (15) → HUB75 Pin 12 | D, held Low (no function on this panel) | 0 V | GND | same as D01 | 1 | E182. GPIO38 stays free (E237), nothing is taped over |
| D11 | U7 A5 (Pin 6) | GND | unused input | – | – | soldered | 1 | E is dropped: HUB75 pin 8 is GND (E90). Output B5 stays free |
| D12 | ESP32 GPIO42 | X26 → U6 A7 (8) → B7 (12) → HUB75 Pin 13 | CLK (clock) | 3.3 V → 5 V | GND | same as D01 | 1 | Fastest line. If the image shows errors, add 33 Ω in series at the output |
| D13 | ESP32 GPIO41 | X26 → U6 A8 (9) → B8 (11) → HUB75 Pin 14 | LAT (latch) | 3.3 V → 5 V | GND | same as D01 | 1 |  |
| D14 | ESP32 GPIO40 | X26 → U7 A6 (7) → B6 (13) → HUB75 Pin 15 | OE (Low = matrix lit) | 3.3 V → 5 V | GND | same as D01 | 1 | R20 (10 kΩ) U7 pin 7 → `+3V3` (over X27 from board C): dark without signal, also with X26 pulled. **Build note:** plug in or pull the DevKitC only without power. If the 3.3 V are missing while the 5 V are present, R20 no longer holds OE High, and a row can light statically with the last loaded data. The same if the 3.3 V regulator of the DevKitC fails: R20 then hangs on a line near 0 V and even pulls OE down. Harmless for animals and plants, the panel can be damaged by lighting for a long time (1/64 scan). Accepted on purpose (E116). **Operating note:** if a row stays bright and nothing moves, briefly disconnect the device from power, open the enclosure, unplug X5, plug the device back in. This keeps the circulation pump running (E95), the matrix stays dark until it is repaired |
| D15 | HUB75 Pin 4, 8, 16 | GND | Ground of the signals | – | – | Ribbon cable, box header | 1 | Pin 8 is GND on the panel (measured 28.10.2026, E90) and is tied to GND on board D as on the breadboard adapter |
| D16 | U7 A7, A8 (Pins 8, 9) | GND | unused inputs | – | – | soldered | 1 | Never leave CMOS inputs open. The corresponding outputs stay free |
| D17 | `+5V` | X27 → U6, U7 VCC (Pin 20) | Supply level shifters | 5 V | GND | X27, soldered on board D | 1 | GND to pin 10. C9 (100 nF) U6 VCC → GND, C10 (100 nF) U7 VCC → GND, each directly at pin 20/10 |
| D18 | `+5V` / GND | U6, U7 DIR (Pin 1) to `+5V`, OE̅ (Pin 19) to GND | Direction A → B, always on | 5 V | GND | soldered | 1 | |
| D19 | `+5V` distribution | F8 (2.5 A F) → X5 → matrix POWER1 (VCC, GND) | Matrix, up to 2 A (measured at most 0.89 A at 4 bits, E234) | 5 V | GND | JST-XH 2-pin (E99). Panel cable: POWER1 plug on the panel, unterminated wires at the other end, a pre-crimped XH cable (AWG 22) soldered on there, heat-shrink tubing. X5 on the power board (E229), pin 1 GND, pin 2 `+5V` as X31. From X5 to the `+5V` distribution wire 0.75 mm². **Minus of X5 as its own wire 0.75 mm² directly to U1 GND**, not over the traces of the board (E86, step 4) | 1 | F8: a short circuit in the cable in the bridge disconnects only the matrix (E103). Directly from the buck, not via the DevKitC ([led_matrix](display_and_controls/led_matrix.md)) |

### Parts D

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| U6, U7 | Level shifter | 74HCT245 (HCT, not HC) | DIP-20 in socket | 1 | E38 |
| – | IC socket | 20-pin | DIP | 1 | |
| C9, C10 | Decoupling capacitor | 100 nF / 50 V, ceramic | radial | 1 | |
| R20 | Pull-up OE | 10 kΩ | 0.25 W | 1 | |
| X4 | HUB75 connector | Breadboard: home-made adapter with the second box header. Board D: box header 2 × 8, straight, 2.54 mm (Würth 61201621621) | THT | 1 | E90 |
| W2 | Ribbon cable | 16-pin, two IDC sockets 2 × 8 | – | 1 | **Not** included with the panel (user, 30.10.2026), is ordered. For building in, make a new one of the right length if needed |
| X5 | Matrix power | JST-XH pin header 2-pin, straight, with mating connector | THT | 1 | E99. Cable with AWG 22 |

---

## E · HMI

**Encoder (E91, [encoder](display_and_controls/encoder.md)):** Values as in [encoder](display_and_controls/encoder.md). Pull-up 10 kΩ close to the cable entry, then 10 kΩ in series and 10 nF to GND directly at the ESP32 (time constant 0.1 ms), all on board C at X6. The E33 sits without other parts on its breakout board, on the breadboard and in the device (E117, E248). It passes the five encoder pins through a straight 5-pin header, in the device it plugs into a 5-pin socket header on board E in the bridge, which connects C and one S to GND. Ordered is the variant VT6C2 with 32 detents at 16 PPR (E120): same pins and same circuit, only one detent is half a signal cycle (firmware implications). Only as a fallback, if it is not available, a KY-040 module (+ to `+3V3`, not to 5 V, E05): it has its own 10 kΩ pull-ups on CLK and DT, in parallel with R21/R22 this gives 5 kΩ, which does no harm.

**Piezo (E91, E85):** Q5 switches the piezo to ground. Because a piezo is electrically a capacitor, R30 discharges it in every pause, otherwise it would stay charged and get quiet. R29 sits **in the positive line to the piezo** (step 3 of the review): it limits the charging current at turn-on and at the same time the current to approx. 50 mA if the piezo cable has a short to GND. On the negative side such a short would bypass R29 and bring down the 5 V circuit. The piezo runs on 5 V only (E276): the alarm is loud enough by the user's estimate (listening test on the breadboard without the enclosure, 19.12.2026, [buzzer](display_and_controls/buzzer.md); the test in the enclosure is open, #211). **Boards (E229):** R29 sits on board C at X6, so that it also limits a short in the cable to the bridge. Q5 with R27, R28, R30 and the piezo sit on board E. The ordered piezo PUI Audio AT-2440-TWT-R (E121) has 21 nF ± 30 %: R29 charges it in at most approx. 3 µs, R30 discharges it within half a period at 3 kHz (approx. 170 µs, the loudest frequency measured on the breadboard, E276) to over 99 %.

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| E01 | Encoder C and one S | X6 → GND | Ground encoder (C and one S) | – | – | X6 (board C ↔ E) | 2 |  |
| E02 | Encoder A | X6 → GPIO10 via R24 (10 kΩ) | Quadrature A, active Low | 3.3 V | GND | X6 | 2 | R21 (10 kΩ) at X6 → `+3V3`, C11 (10 nF) at GPIO10 → GND. Evaluation via PCNT |
| E03 | Encoder B | X6 → GPIO11 via R25 (10 kΩ) | Quadrature B, active Low | 3.3 V | GND | X6 | 2 | R22 (10 kΩ) at X6 → `+3V3`, C12 (10 nF) at GPIO11 → GND, as in E02 |
| E04 | Encoder push button | X6 → GPIO12 via R26 (10 kΩ) | Press, active Low | 3.3 V | GND | X6 | 2 | R23 (10 kΩ) at X6 → `+3V3`, C13 (10 nF) at GPIO12 → GND, as in E02. Trigger on the falling edge (E59) |
| E05 | `+3V3` | KY-040 “+” | fallback on the breadboard only | 3.3 V | GND | Breadboard | Option | Only if a KY-040 is used instead of the E33 (E117). The Elma E33 is passive and needs no supply (E68) |
| E06 | `+5V` | R29 (100 Ω) → X6 → LS1 plus | Supply piezo, peaks up to approx. 50 mA | 5 V | GND | R29 soldered on board C, LS1 on board E | 2 | R29 in the positive line, before X6: also limits a short in the cable to the bridge (E103, E229) |
| E07 | LS1 minus | Q5 collector | Piezo current, peaks up to approx. 50 mA | 5 V | GND | soldered on board E | 2 | R30 (1 kΩ) LS1 plus–minus, directly in parallel with the piezo, behind R29 |
| E08 | ESP32 GPIO17 | X6 → Q5 base via R27 (4.7 kΩ) | PWM, volume via the duty cycle | 3.3 V | GND | X6 | 2 | R28 (100 kΩ) base → GND on board E: a pulled X6 keeps the piezo silent. Q5 emitter to GND |
| E11 | MCP23017 GPA7 | – (ends here) | spare (E276) | 3.3 V | GND | – | – | Held Low by the firmware, nothing hangs on it. Until E276 the 12 V stage of the piezo. The number stays because the pin header of the firmware is keyed on it (like G40) |

### Parts E

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| – | Encoder fallback | KY-040 module (EC11) | Module | Option | Do not order, only if the E33 is not available (E117, [encoder](display_and_controls/encoder.md)) |
| – | Encoder | Elma E33-VT6C2-M45T (32 detents, 16 PPR, 1.5 Ncm), on a perfboard breakout board approx. 2 × 2 cm with a straight 5-pin header (E117, E248), in the device plugged into a 5-pin socket header on board E (E248) | THT | 2 | E68, E120 |
| R21–R26 | Pull-ups, series resistors | 10 kΩ | 0.25 W | 2 | |
| C11–C13 | Filter | 10 nF / 50 V, ceramic | radial | 2 | |
| LS1 | Piezo | PUI Audio AT-2440-TWT-R (passive, Ø 24 mm, loudest at approx. 3 kHz, 21 nF) | THT | 2 | E12, E121, on board E. Plus to X6 pin 2 (R29): plus is a black dot on the top (datasheet rev F), under the masking label “Remove after washing”, which must come off for good (it covers the sound hole and makes the piezo much quieter). Order: lift the label briefly and mark plus on the housing, solder, clean, then take the label off, at the latest before the piezo goes into the enclosure. If the label is already off (the piece from the breadboard): keep the sound hole covered while soldering and cleaning, e.g. with tape (checked on the part by the user, 19.12.2026, #328, #457) |
| Q5 | Piezo driver | BC547 | TO-92 | 2 | E85 |
| R27 | Base resistor | 4.7 kΩ | 0.25 W | 2 | |
| R28 | Base pull-down | 100 kΩ | 0.25 W | 2 | |
| R29 | Charging and short-circuit current | 100 Ω | 0.6 W | 2 | In the positive line (step 3, [15_review_protokoll](../archive/15_review_protokoll.md)) |
| R30 | Discharge resistor | 1 kΩ | 0.25 W | 2 | |

---

## F · Sensors

All sensors except the level sensors run on `+3V3`, so that their levels match the ESP32 and MCP23017 (E83). The level sensors need 5 V ([water_level](sensors/water_level.md)).

**Water level (E92):** The SEN0205 outputs High in water (above 4.6 V), Low in air (below 0.1 V), and can drive 12 mA. Instead of a voltage divider, a Schottky diode sits between sensor and input, the input has a pull-up to 3.3 V. Sensor Low pulls the input down to approx. 0.3 V via the diode (threshold 0.66 V), sensor High blocks the diode, then the pull-up supplies 3.3 V. **If the cable falls off, the device reads “wet”:** the ATO then does not pump, and the overfill protection trips. With a voltage divider it would have been the other way round: a target-level sensor that fell off would have reported “dry”, and the pump would have run (V62).

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| F01 | ESP32 GPIO13 | X7 → adapter U15 (D) → DS18B20 no. 1 | 1-Wire bus 1 | 3.3 V | GND | X7 JST-XH 3-pin (D, +, −), cable XH ↔ PH2.0 to the Gravity socket of the adapter | 4 | Pull-up sits on the adapter of the KIT0021 (10 kΩ by the DFRobot schematic, **jumper on pull-up**: signal → + approx. 10 kΩ, signal → − open, [temperature](sensors/temperature.md#sources)), so the adapter goes to `+3V3` (not 5 V). Own pin per probe (E70) |
| F02 | ESP32 GPIO14 | X8 → adapter U16 (D) → DS18B20 no. 2 | 1-Wire bus 2 | 3.3 V | GND | same as F01 | 4 | The heat-sink sensor (F09) hangs on this bus in parallel ([hardware_design/overview](overview.md)), the firmware tells the two apart by the serial number (FW-S61) |
| F03 | `+3V3`, GND | X7, X8 (+, −) | Supply probes | 3.3 V | GND | same as F01 | 4 | `+3V3` to X7 via R69 (47 Ω), to X8 via R70 (47 Ω): a wet probe cable then draws at most approx. 70 mA instead of overloading the 3.3 V regulator (E103) |
| F04 | `+3V3`, GND, SCL, SDA | X9 → RTC Adafruit 5188 (VIN, GND, SCL, SDA) | I²C, address 0x68 | 3.3 V | GND | Socket header, module plugged in | 2 | E119 (changes E84). On the second I²C bus (C07, C08, E108). Insert the CR1220. Leave the other pins of the module (32K, SQW, RST, BAT) open. The pull-ups of the module are on VIN, i.e. on 3.3 V (E83), their value is included when measuring for R73/R74 (C07). Read the pin order on the part, wire X9 accordingly. The STEMMA QT sockets stay free. The ON LED of the module lights as long as 3.3 V are present (invisible in the enclosure) |
| F05 | `+3V3`, GND, SCL, SDA | X10 → cable to the bridge → light sensor (VIN, GND, SCL, SDA) | I²C, address 0x10 | 3.3 V | GND | X10 (board C ↔ E), cable approx. 40 cm, U9 plugged into a socket header on board E | 2 | E93: Adafruit VEML7700 (4162). Pin 3Vo open. VIN via R72 (47 Ω, E103), R72 on board C at X10, so that it also limits a short in the cable (E229). On board E in the bridge, where the matrix is seen, behind the enclosure wall and optically separated from the matrix ([hardware_design/overview](overview.md)). Longest I²C cable, therefore on the second bus (C07, C08, E100, E108): a short in the cable does not take down the MCP23017. Not in a bundle with the HUB75 cable, SDA twisted with GND and SCL with `+3V3`, never SDA with SCL (E147) |
| F06 | `+3V3`, GND, SDA, SCL | X11 → EZO-EC on isolated carrier board (VCC, GND, SDA/TX, SCL/RX) | I²C, address 0x64 | 3.3 V | GND | X11: JST-XH 4-pin on board C (GND, `+3V3`, SDA, SCL as X10), cable with 4 cores to a JST-XH 5-pin soldered into the carrier board (order there RX/SCL, TX/SDA, GND, OFF, VCC). Carrier board on the plate of the sensors (E229) | 5 | E69. On the second I²C bus (E108). The EZO comes in **UART mode** and must be switched to I²C once (command or jumper at power-up, instructions from Atlas). **Connect it to the bus only after switching:** in UART mode it transmits on the SDA line and disturbs the bus. Probe side galvanically isolated. **OFF stays open** (no core): Low would switch carrier board and EZO off (2.6 mA). The carrier board has 4.7 kΩ pull-ups on the non-isolated SDA and SCL to VCC, measured with R73/R74 (C07). Never connect the isolated and the non-isolated ground. With the EZO plugged in the carrier board draws approx. 80–100 mA (A10) |
| F07 | `+5V`, GND | X12 → adapter U17 → level sensor 1 | Supply, approx. 15–25 mA | 5 V | GND | X12 JST-XH 3-pin (OUT, VCC, GND), cable XH ↔ PH2.0 to the Gravity socket of the adapter | 4 | Adapter board of the SEN0205 on the plate of the sensors (E229), sensor cable 45 cm. VCC via R67 (47 Ω, 1 W): a short in the sensor cable gives at most approx. 0.1 A (E103). According to the manufacturer the sensor also works on 3.3 V, the voltage drop does no harm |
| F08 | `+5V`, GND | X13 → adapter U18 → level sensor 2 | same as F07 | 5 V | GND | same as F07 | 4 | VCC via R68 (47 Ω) |
| F09 | Heat-sink sensor DS18B20 | U16 (screw terminals), 1-Wire bus of F02, parallel to probe no. 2 | 1-Wire | 3.3 V | GND | to the screw terminals of the adapter U16 | 6 | Stage 3. DS18B20 in a stainless sleeve with cable (DFRobot DFR0198), with thermal paste and a clamp on the base of the heat sink, not at the tips of the fins; how fast it reacts is checked at the reference measurement of stage 3. **Check the wire colors before connecting:** there are two variants, yellow is data in one (red VCC, black GND, wiki of DFRobot) and GND in the other |
| F10 | X12 OUT | D2 (BAT85, cathode toward X12) → MCP23017 GPB0 | Level sensor 1, High = wet | 5 V → 3.3 V | GND | soldered on board C | 4 | R36 (10 kΩ) GPB0 → `+3V3`. Broken wire = wet (safe) |
| F11 | X13 OUT | D3 (BAT85, cathode toward X13) → MCP23017 GPB1 | Level sensor 2, High = wet | 5 V → 3.3 V | GND | same as F10 | 4 | R37 (10 kΩ) GPB1 → `+3V3`. Broken wire = wet = alarm |
| F12 | X14 S | MCP23017 GPB2 | Leak, High = wet | 3.3 V | GND | X14 JST-XH 3-pin (S, +, −), cable to the backpack bottom, Dupont socket at the sensor (its pin header, E99) | 4 | Internal pull-up of the MCP on (E79): broken wire = leak alarm. Precondition: the sensor pulls firmly to GND when dry. No schematic of the module could be found, so measure on the part (issue [#160](https://github.com/Johannes-roth/paludarium/issues/160)). **Criteria at GPB2 with the pull-up on:** dry below 0.66 V, wet (also with a single drop) above 2.64 V. According to Adafruit a “slightly biased transistor” drives the output, the voltage varies with the amount of water. If it is an emitter follower, it delivers at most approx. 2.6 V on 3.3 V, i.e. exactly at the limit (step 4) |
| F13 | `+3V3`, GND | X14 (+, −) | Supply leak sensor | 3.3 V | GND | same as F12 | 4 | Via R71 (47 Ω, E103), the sensor sits at the wettest spot. If only the supply drops out, it stays silent (E79), test with a wet finger |

### Parts F

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| – | Temperature probe (2×) | DFRobot KIT0021 (DS18B20 with adapter U15, U16) | Kit | 4 | E70 |
| U15, U16 | Adapter temperature probe | Adapter board of the KIT0021 (DFR0055, pull-up 10 kΩ set by a jumper, screw terminals for the probe), part of the kit | Module | 4 | On the plate of the sensors, the probe goes outside on its cable (E229) |
| – | Heat-sink sensor | DS18B20 in a stainless sleeve with cable, DFRobot DFR0198 | Sleeve | 6 | Waterproof against condensation in heating mode ([cooling](actuators/cooling.md)), nothing to solder at the heat sink |
| X7, X8 | Probe connector | JST-XH pin header 3-pin, right-angle or straight as in the soldering plan of board C | THT | 4 | E99. On the breadboard a pin header 1 × 3 for the Gravity cable (section “Connectors”) |
| U8 | RTC | Adafruit DS3231 Precision RTC, STEMMA QT (5188), with CR1220 | Module | 2 | E119. Replacement: Adafruit 3013 (same chip, same pins) |
| X9 | RTC slot | Socket header with 8 poles, matching the module (all pins plugged so that it sits firmly) | THT | 2 | |
| U9 | Light sensor | Adafruit VEML7700 Lux Sensor (4162), plugged into a socket header 1 × 4 on board E | Module | 2 | E93, E229 |
| U10 | Conductivity | Atlas Mini Conductivity K 1.0 Kit, bought singly: EZO-EC on the Electrically Isolated EZO Carrier Board **Gen 2** (56.2 × 32 mm, female SMA, four standoffs 11 mm and screws #4-40, not M3), mini probe ENV-20-EC-K1.0 (approx. 1 m cable, male SMA) | Module | 5 | E69, on the plate of the sensors (E229) |
| X11 | EZO connector | JST-XH pin header 4-pin on board C, JST-XH pin header 5-pin for the carrier board (soldered into its open holes), cable with 4 cores | THT | 5 | E229, F06 |
| – | Level sensor (2×) | DFRobot SEN0205 (sensor with adapter U17, U18) | Kit | 4 | |
| U17, U18 | Adapter level sensor | Adapter board of the SEN0205, part of the kit | Module | 4 | On the plate of the sensors, the sensor goes outside on its cable (E229) |
| X12, X13 | Level sensor connector | JST-XH pin header 3-pin, right-angle or straight as in the soldering plan of board C | THT | 4 | E99. On the breadboard a pin header 1 × 3 for the Gravity cable |
| D2, D3 | Schottky diode | BAT85 (replacement BAT43) | DO-35 | 4 | E92 |
| R36, R37 | Pull-up level sensor | 10 kΩ | 0.25 W | 4 | |
| – | Leak sensor | Adafruit Simple Water Detection Sensor (4965). According to Adafruit the sensor has a 3-pin pin header 2.54 mm (−, +, S), no JST PH. Plus a female–female cable 3-pin (step 4, check when unpacking) | Module | 4 | E79 |
| X14 | Leak connector | JST-XH pin header 3-pin, right-angle or straight as in the soldering plan of board C | THT | 4 | E99. On the breadboard a pin header 1 × 3 for the Dupont cable |
| R67, R68 | Current limiting level sensor | 47 Ω | 1 W, metal film | 4 | E103. Withstands a short in the cable permanently (0.53 W) |
| R69, R70 | Current limiting temperature probe | 47 Ω | 0.6 W | 4 | E103. 0.6 W instead of 0.25 W: a short dissipates 0.23 W |
| R71 | Current limiting leak sensor | 47 Ω | 0.6 W | 4 | E103 |
| R72 | Current limiting light sensor | 47 Ω | 0.6 W | 2 | E103 |

---

## G · Loads

Every load behind the main switch has **two switches in series**: Q1 and its own (E6). The connections from the fuses to the loads have the cross-section that matches the fuse ([power_supply](power_supply.md)): up to 5 A 0.5–0.75 mm², 10 A 1.5 mm².

**D4184 modules (E94):** Two designs are sold under this name: one with two MOSFETs in parallel that are driven directly from the input (for 3.3–20 V input, the one meant in the concept), and one with an optocoupler that generates the gate voltage from the load voltage and works only from approx. 6 V load voltage. **The first one is meant.** **Measured on all 8 modules of the pack** (issue [#157](https://github.com/Johannes-roth/paludarium/issues/157), 21.12.2026): this design, two MOSFETs marked “D4184”, no optocoupler. Resistance TRIG–GND without power 99.3–100.7 kΩ: every module has a pull-down of its own of approx. **100 kΩ**, not the 10 kΩ assumed from the product photo (so R1, marking 103, is probably not at the input). According to the product photo ([order list](procurement/order_list.md), section 2, [15_review_protokoll](../archive/15_review_protokoll.md), “Funde aus der Bestellung”) the module also carries a status LED with 1.2 kΩ (R2, marking 122, probably at the input). With the LED every input draws up to approx. 2 mA (allowed at the MCP23017: 25 mA), at M3 (without its own pull-down, pull-up R40, E95) TRIG then sees approx. 3.4–3.8 V instead of 5 V. That is enough: TRIG at M3 must stay above 3 V while the pump runs (E94, E95), to be measured in issue [#353](https://github.com/Johannes-roth/paludarium/issues/353) (open). **Under load at 3.3 V** (issue [#158](https://github.com/Johannes-roth/paludarium/issues/158), 21.12.2026, module 8, substitute load 0.18 A at 12 V): TRIG 3.32 V from GPA0 of the MCP23017, 0.003 V between OUT− and VIN−, the MOSFETs stay cold, and with the control core pulled off the pull-downs (the 10 kΩ of E94 and the module's own) switch the load off. Still to measure with the real CO2 valve (#158). **The control input (TRIG, GND) has solder holes, not a screw terminal:** two small holes in the 2.54 mm grid and a larger one each. How the cores and the pull-downs are connected there is open (issue [#490](https://github.com/Johannes-roth/paludarium/issues/490)); “terminal” of the control input in this section, in E271 and at X36 and X37 means the control input until then. Every module except M3 still gets its own **10 kΩ pull-down directly at its input terminal** (TRIG–GND). It keeps the input Low even if the control cable falls off. If the module already has one, the second does no harm. Connection of the modules: VIN+/VIN− to the supply, OUT+/OUT− to the load. **Single-core control line (E122):** Only TRIG (the control input, often labeled “PWM”) gets a core from the MCP23017 or ESP32, over X28 or X29 and board G (E229). The GND terminal of the control input carries only the pull-down (at M3 it stays free) and is **not** connected to the signal ground: GND of the input and VIN− are connected on the module, a second core would be a second return path for the load current (AA-02 in [15_review_protokoll](../archive/15_review_protokoll.md)). The signal refers to the signal ground via the star point. For a test outside the device connect VIN− to GND of the ESP32.

**Circulation pump (E95):** Here the safe state is “on” (E58). A pull-up of 1 kΩ to **5 V** keeps the input of the D4184 High, Q8 pulls it down to switch off. The MCP23017 controls Q8: High = pump off. Without a signal (start, reset of the MCP, control cable fallen off, **failed 3.3 V regulator**) the pump runs as long as 5 V is present. With a pull-up to 3.3 V it would stop if the 3.3 V regulator failed (V63). The 5 V also provide enough gate voltage, even if the module has its own pull-down. No additional pull-down on this module.

**Dosing pumps high side (E96):** The DFR0523 have a signal line to the ESP32 and ground on the same connector. A D4184 on the ground side would have cut off their ground, then the current looks for a way over the servo line into the ESP32 (the same problem as with the main switch, [watchdog_main_switch](watchdog_main_switch.md), V64). So each pump is switched by a P-channel MOSFET in the positive line, the same type as the main switch. Ground always stays connected. Q10 or Q12 pulls the gate down via 1 kΩ, the gate is then at approx. −5.5 V (the datasheet value applies from −4.5 V). Without a signal, R43 or R49 holds the gate at source: off. The servo line has 1 kΩ in series (limits the current in case it is High while the pump is off) and 100 kΩ to GND (G23). **One switch per pump**, not a common one via the EN input of the pump buck: otherwise a faulty fertilizer pump would run along with every refill (V67). EN of U12 stays open, the converter runs as long as the main switch is on.

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| G01 | F6 output | X34 → M1 VIN+ | `+12V_F6`, approx. 0.45 A | 12 V | GND | X34 (E271), wire 0.5 mm², screw terminal of the module | 2 | |
| G02 | M1 OUT+ | X15 center (plus) | CO2 valve plus, approx. 0.45 A | 12 V | GND | Wire 0.5 mm² | 2 | Center = plus as on the original power supply (measure the polarity when unpacking, [co2](actuators/co2.md)) |
| G03 | MCP23017 GPA0 | X28 → X36 → M1 TRIG | CO2 open, High = open | 3.3 V | GND | X28 (board C ↔ G), from board G over X36 **one core** to the module (E122, E271) | 2 | R38 (10 kΩ) TRIG–GND at the module terminal. Safe state: closed |
| G04 | X15 sleeve (minus) | M1 OUT− | `CO2−`, switched, approx. 0.45 A | 12 V | switched | Wire 0.5 mm² | 2 | X15 made of plastic, sleeve nowhere at GND. Label “CO2” (E80) |
| G05 | M1 VIN− | Power ground | Return, approx. 0.45 A | – | – | Wire 0.5 mm² | 2 | |
| G06 | D4 cathode to X15 center, anode to X15 sleeve | | Flyback | 12 V | – | soldered directly to the socket | 2 | D4 (1N4007) X15 center–sleeve, cathode to plus (E84) |
| G07 | F4 output → X34 → U13 VIN+, U13 VIN− | M2 VIN+ | `+12V_F4`, up to 2.2 A | 12 V | GND | X34 (E271), wire 0.75 mm², screw terminals of the modules | 3 | U13 measures the current of the fogger (E109) |
| G08 | M2 OUT+ | U11 VIN | Boost input, up to 2.2 A | 12 V | `FOG_GND` | Wire 0.75 mm² | 3 | The input is switched, ENABLE stays open (E73) |
| G09 | MCP23017 GPA1 | X28 → X36 → M2 TRIG | Fogger on, High = on | 3.3 V | GND | X28, X36, one core (E122) | 3 | R39 (10 kΩ) TRIG–GND at the module terminal. Behind the main switch (E46) |
| G10 | U11 GND | M2 OUT− | `FOG_GND`, switched, up to 2.2 A | 12 V | switched | Wire 0.75 mm² | 3 | Input and output ground of the boost are the same: the whole boost and the Mistflow hang on the switched ground. Mount the boost insulated |
| G11 | M2 VIN− | Power ground | Return, up to 2.2 A | – | – | Wire 0.75 mm² | 3 | |
| G12 | U11 VOUT | X16 center (plus) | `+24V_FOG`, up to 1 A | 24 V | `FOG_GND` | Wire 0.5 mm² | 3 | Mistflow center plus ([fogger](actuators/fogger.md)) |
| G13 | X16 sleeve | U11 GND | `FOG_GND`, up to 1 A | – | switched | Wire 0.5 mm² | 3 | X16 made of plastic. Label “FOG 24 V” (E80) |
| G14 | `+5V` | F7 (1 A F) → X34 → U14 VIN+, U14 VIN− → M3 VIN+ | Circulation pump, up to 0.6 A | 5 V | GND | X34 (E271), wire 0.5 mm² from X34 directly to the screw terminal VIN+ of U14, R40 in the same terminal (G16) | 3 | U14 measures the current of the pump (E109). Before the main switch (E58). F7: a short in the pump cable (in the water) disconnects only the pump. The device may restart once, after that ESP32 and alarm keep running without the pump (E103). **Check on the breadboard:** switch the pump on and off approx. 50 times with F7 inserted. Nobody knows the inrush current of the circulation pump ([circulation_pump](actuators/circulation_pump.md)), and repeated current surges can make a fast-acting fuse blow over time (step 4). U14 would report that |
| G15 | MCP23017 GPA2 | X28 → Q8 base via R41 (10 kΩ) | Pump **off**, High = off | 3.3 V | GND | X28 | 3 | R42 (100 kΩ) base → GND: without signal the pump runs. Q8 emitter to GND |
| G16 | Q8 collector | X36 → M3 TRIG | Gate drive | 5 V | GND | X36, one core to the module (E122) | 3 | R40 (1 kΩ) M3 TRIG → `+5V` behind F7 (G14), on the plate of the loads: one lead in the terminal VIN+ of U14, before its shunt, so that U14 does not measure its 5 mA, a short core from the other lead to M3 TRIG (E271). On the side that receives the line: a pulled X28 or X36 keeps the pump running (E229). **No** pull-down on this module |
| G17 | M3 OUT+ | X17 center (plus) | Pump plus, up to 0.6 A | 5 V | GND | Wire 0.5 mm² | 3 | |
| G18 | X17 sleeve | M3 OUT− | `CIRC−`, switched, up to 0.6 A | 5 V | switched | Wire 0.5 mm² | 3 | E95, E271: cut off the USB plug of the pump and solder on a barrel plug matching X17, center plus. Measure and mark the polarity first. X17 made of plastic, sleeve nowhere at GND. Label “PUMP 5 V” (E80) |
| G19 | M3 VIN− | X34 → GND at the 5 V buck | Return, up to 0.6 A | – | – | X34 (E271), wire 0.5 mm² | 3 | On the power board from X34 by wire to U1 GND, not to the power ground |
| G20 | F5 output | X35 → U12 VIN; U12 GND to power ground (X35); U12 VOUT to `+6V_P` | Pump buck, 12 V side up to 2 A | 12 V → 6 V | GND | X35 (board AB ↔ G, E271), on board G wire 0.75 mm², U12 plugged into a socket header, both VOUT pins | 4 | C14 (1000 µF / 16 V) `+6V_P` → power ground, against dips at start-up ([dosing_pumps](actuators/dosing_pumps.md)). Ground permanently connected. U12 and C14 on board G, their ground by wire to the power ground of X35, not to the signal ground of board G (E229) |
| G21 | MCP23017 GPB4 | X29 → Q10 base via R45 (10 kΩ) | ATO pump power on, High = on | 3.3 V | GND | X29 | 4 | E108. R46 (100 kΩ) base → GND: off after a reset of the MCP23017. Q10 emitter to GND |
| G22 | Q10 collector | R44 (1 kΩ) → Q9 gate | Gate drive | 6 V | `+6V_P` | soldered | 4 | R43 (10 kΩ) Q9 gate–source: off without signal |
| G23 | ESP32 GPIO6 | X29 → R47 (1 kΩ) → X18 Pin D | Servo signal ATO | 3.3 V | GND | X29 to board G, there X18 JST-XH 3-pin (D, +, −), cable XH ↔ PH2.0 to the Gravity socket of the pump | 4 | R48 (100 kΩ) X18-D → GND. 100 instead of 10 kΩ: together with R47 this gives 3.27 V instead of 3.0 V. Does the pump reliably detect 3.3 V? Check (issue [#161](https://github.com/Johannes-roth/paludarium/issues/161)). Label “ATO” on board G, on the cable and on the pump (E211) |
| G24 | `+6V_P` | Q9 source (Pin 3) | Supply ATO pump, up to 1.8 A (peak 2.5 A) | 6 V | GND | Wire 0.5 mm² on board G | 4 | Own wire from U12 VOUT, not a common line for both pumps: together up to 3.6 A (E229) |
| G25 | Q9 drain (Pin 2) | X18 Pin + | ATO pump, up to 1.8 A (peak 2.5 A) | 6 V | GND | Wire 0.5 mm² | 4 | The tab of Q9 is at drain, do not let it touch anything |
| G26 | X18 Pin − | U12 GND (power ground) | Ground of the pump, **permanent**, return current up to 1.8 A (start-up 2.5 A) | – | – | Wire 0.75 mm² from the solder pad of X18 pin − directly to U12 GND | 4 | Not over the signal ground of board G: the motor current is pulsed and would disturb I²C and probes (E86, step 4). The servo line refers to the same ground |
| G27 | MCP23017 GPB5 | X29 → Q12 base via R51 (10 kΩ) | Fertilizer pump power on, High = on | 3.3 V | GND | X29 | 4 | E108. R52 (100 kΩ) base → GND. Q12 emitter to GND |
| G28 | Q12 collector | R50 (1 kΩ) → Q11 gate | Gate drive | 6 V | `+6V_P` | soldered | 4 | R49 (10 kΩ) Q11 gate–source |
| G29 | ESP32 GPIO7 | X29 → R53 (1 kΩ) → X19 Pin D | Servo signal fertilizer | 3.3 V | GND | same as G23 | 4 | R54 (100 kΩ) X19-D → GND. Label “FERT” on board G, on the cable and on the pump (E211) |
| G30 | `+6V_P` | Q11 source | Supply fertilizer pump, up to 1.8 A | 6 V | GND | Wire 0.5 mm² | 4 | Own wire from U12 VOUT, as G24 |
| G31 | Q11 drain | X19 Pin + | Fertilizer pump, up to 1.8 A | 6 V | GND | Wire 0.5 mm² | 4 | |
| G32 | X19 Pin − | U12 GND (power ground) | Ground, permanent, return current up to 1.8 A | – | – | same as G26 | 4 | same as G26 |
| G33 | ESP32 GPIO21 | X29 → X36 → M4 TRIG | Heater on, High = on | 3.3 V | GND | X29, X36, one core (E122) | 6 | R55 (10 kΩ) TRIG–GND at the module terminal. One heater (E270) |
| G34 | F3 output → X34 → M4 VIN+, M4 OUT+ | X20 center | Heater plus, up to 1.7 A | 12 V | GND | X34 (E271), wire 0.5 mm² | 6 | Stage 2 |
| G35 | X20 sleeve | M4 OUT− | `HEATER−`, switched, up to 1.7 A | 12 V | switched | Wire 0.5 mm² | 6 | X20 made of plastic, size matching the plug of the Nissō (still open, [heating](actuators/heating.md)). Label “HEATER” (E80) |
| G36 | M4 VIN− | Power ground | Return, up to 1.7 A | – | – | Wire 0.5 mm² | 6 | |
| G37 | MCP23017 GPA3 | X28 → X37 → M5 TRIG | Peltier on, High = on, in both directions (E273) | 3.3 V | GND | X28, X37, one core to M5 (E122) | 6 | R56 (10 kΩ) M5 TRIG → GND. Whether 3.3 V at the gate are enough for 6.5 A is open (issue [#206](https://github.com/Johannes-roth/paludarium/issues/206)) |
| G38 | F2 output → X34 → M5 VIN+, M5 OUT+ | terminal `+12V` of the relay breakout → K1 contacts 12 and 24 | `+12V_F2`, 6.5 A | 12 V | GND | X34 (E271), wire 1.5 mm² from OUT+ of M5 to the relay breakout; on the breakout wire 1.5 mm² on the copper side from the terminal pin to 12 and on to 24, not over the strips | 6 | No socket of its own on the wall (E271). Unpowered, K1 connects 12 to the Peltier: cooling (E273) |
| G39 | MCP23017 GPA4 | X28 → X37 → K1 breakout, terminal DIR → R75 (1 kΩ) → Q14 base | Peltier direction, High = heat (K1 energized) | 3.3 V | GND | X28, X37, one core into the terminal DIR (E122) | 6 | R58 (10 kΩ) base → GND (power ground, on the relay breakout): without a signal K1 stays unpowered and the Peltier cools. The firmware changes it only while the Peltier is off (E273). Used from stage 4, Q14 is soldered in only then (E273 (5)) |
| G40 | MCP23017 GPA5 | X28 pin 7, ends on board G | spare (E273) | 3.3 V | GND | X28 | 6 | Held Low by the firmware, nothing hangs on it. Until E273 the enable of the H-bridge |
| G41 | ESP32 GPIO1 | X29 → Q13 base via R60 (10 kΩ); Q13 collector → X23 Pin 4 | Fan PWM, 25 kHz, **inverted** | 3.3 V | GND | X29, fan connector on board G | 6 | E98. R61 (100 kΩ) base → GND, Q13 emitter to GND. The fan pulls pin 4 internally to 3.3 or 5 V, Q13 only pulls it down (open collector) |
| G42 | X23 Pin 3 | R76 (1 kΩ) → X29 → ESP32 GPIO39 | Tach, 2 pulses per revolution | 3.3 V | GND | Fan connector, R76 on board G directly at X23, X29 | 6 | R62 (10 kΩ) GPIO39 → `+3V3`, C15 (100 nF) GPIO39 → GND, both on board C: a pulled X29 reads a fan without tach pulses (E229). Open collector in the fan, at most 5 mA, here approx. 0.3 mA. R76 limits the current into GPIO39 if 12 V reach pin 3 (E279, FG48) |
| G43 | M5 OUT− | terminal `PELT−` of the relay breakout → K1 contacts 14 and 22 | `PELT−`, switched, 6.5 A | 12 V | switched | Wire 1.5 mm² from OUT− of M5; on the breakout wire 1.5 mm² on the copper side to 14 and on to 22 | 6 | E273 |
| G44 | M5 VIN− | Power ground | Return, 6.5 A | – | – | Wire 1.5 mm² | 6 | |
| G45 | K1 contacts 11 and 21 (the two changeover contacts) → terminals A and B of the relay breakout | Peltier, its two leads | Peltier, 6.5 A: unpowered 11 = plus and 21 = `PELT−` (cool), energized swapped (heat) | 12 V | switched | On the breakout wire 1.5 mm² on the copper side; the Peltier cable directly in the terminals A and B | 6 | E273. A thermal switch of the original, if there is one, stays in series ([cooling](actuators/cooling.md)). Which lead goes to A is set at the reference measurement: the one that cools with K1 unpowered. Label this lead and the terminal “A”. **After every work on the leads a function test:** within a few minutes the pipes get cold and the heat sink warm. Swapped, the cooler heats the water (FG47) |
| G46 | terminal `+12V` of the relay breakout → K1 A1; K1 A2 → Q14 collector | Q14 emitter → terminal GND of the relay breakout → power ground | Relay coil, 33 mA (45 mA at 16.2 V) | 12 V | switched | On the breakout over the strips; wire 0.5 mm² from the terminal GND to the power ground along the module terminals (A18) | 6 | E273. The coil takes 180 % of U<sub>N</sub> at 23 °C, falling to 130 % at 85 °C (Omron). The rail reaches 16.2 V (135 %) only up to the overvoltage cut-off of the power supply (A01) |
| G47 | `+12V_F2`, power ground | X35 → X23 Pin 2 (+12 V), Pin 1 (GND) | Fan, approx. 0.15 A | 12 V | GND | X35 (board AB ↔ G, E271), on board G wire 1.5 mm² from X35 to X23 (behind F2 10 A, rule in group G), fan connector 4-pin on board G | 6 | E98: **Ground permanently to GND, never to `PELT−`**, as a wire to the power ground, not to the signal ground of board G (E229): otherwise the current of the fan would flow over PWM and tach line into the ESP32 when the Peltier is off. Does not run at 0 % PWM ([Noctua](https://www.noctua.at/en/support/faqs/microcontroller-guide-pwm-setup-and-rpm-monitoring)) |
| G48 | `CO2−` (M1 OUT−) | R65 (27 kΩ) → X36 → X28 → MCP23017 GPA6 | Feedback CO2 switch: High = valve unpowered | 12 V → 3.3 V | GND | R65 with one lead in the terminal OUT− of M1 on the plate of the loads (E271), the core of X36 soldered to its other lead, the joint covered with heat-shrink tubing, X36, X28 | 2 | E102. R66 (10 kΩ) GPA6 → GND, C17 (100 nF) GPA6 → GND, both on board C: a pulled X28 or X36 reads Low, i.e. alarm, and only the 27 kΩ of R65 hang on the cable (E229). With the main switch on: valve closed → High, valve open → Low. Low although it should be closed: M1 shorted, valve cable off or coil open, F6 blown. The firmware cannot tell the three cases apart → alarm, main switch off at once (E267). The check always runs, also with the CO2 function switched off (E102). With the main switch off always Low. The divider connects `CO2−` to GND via 37 kΩ, that is 0.3 mA, the valve stays closed |
| G49 | `+3V3`, GND | X32 → U13 VCC, GND | Supply current sensor fogger | 3.3 V | GND | X32 on board C, cable JST-XH 4-pin to U13 (E230, E271) | 3 | E109. SDA and SCL on the second I²C bus (C07, C08), over the same cable. U13 address 0x40. No 47 Ω needed, both modules sit inside the enclosure |
| G50 | `+3V3`, GND | X33 → U14 VCC, GND | Supply current sensor circulation pump | 3.3 V | GND | X33 on board C, cable JST-XH 4-pin to U14 (E230, E271) | 3 | As G49. U14 address 0x41 (solder jumper A0) |
| G51 | D5 cathode to K1 A1, anode to K1 A2 | | Flyback | 12 V | – | on the relay breakout | 6 | D5 (1N4007) K1 A1–A2, cathode to plus (E273) |

### Parts G

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| M1 | Switch CO2 | D4184 module (two MOSFETs, no optocoupler) | Module | 2 | E94 |
| M2 | Switch fogger | D4184 module | Module | 3 | |
| M3 | Switch circulation pump | D4184 module | Module | 3 | E95 |
| M4 | Switch heater | D4184 module | Module | 6 | E97 |
| M5 | Switch Peltier, both directions | D4184 module | Module | 6 | E97, E273 |
| K1 | Polarity relay Peltier | Omron G2RL-2 DC12 (2 changeover contacts, 8 A up to 70 °C, coil 12 V DC, 360 Ω, 0.4 W, 29 × 12.7 × 15.7 mm), replacement Finder 40.62.9.012.0000 (10 A, same pins, approx. 25 mm high) | THT, 5.0 mm pitch, on the relay breakout | 6 | E273. Unpowered = cooling. Pins (bottom view): coil A1 and A2 at the narrow end, then 12/22 (NC) at 15 mm, 11/21 (common) at 20 mm, 14/24 (NO) at 25 mm, rows 7.5 mm apart (pin names as in the KiCad footprint `Relay_DPDT_Omron_G2RL-2`, positions checked against the drawing in the Omron datasheet on 19.12.2026, the same as the Finder 40.52/40.62). Drill the holes open to 1.5 mm: the pins sit on a 5.0 mm grid, the perfboard has 5.08 mm (at most 0.2 mm off from the middle) |
| Q14 | Switch relay coil | BC547 | TO-92 | 6 | E273, on the relay breakout. **Solder it in only in stage 4** (E273 (5)): until then K1 cannot be energized |
| R75 | Base resistor Q14 | 1 kΩ | 0.25 W | 6 | E273, on the relay breakout |
| – | Relay breakout | Piece of perfboard approx. 4 × 3.2 cm with K1, Q14, R75, R58, D5 and a row of six screw terminals `+12V`, `PELT−`, A, B, DIR, GND along one edge: 3× Molex 39544-3002 (2-pin, 5.08 mm, black, 15 A, AWG 22–12), lined up. Not the two-level terminal Phoenix MKKDSN 1,5/3-5,08: at approx. 19–22.6 mm it is taller than K1 (user, 19.12.2026). **Height above the perfboard 15.7 mm** (K1, the tallest part; the Molex terminals approx. 14.4 mm per the Mouser catalog), for choosing the spacers of the board sandwich. Screwed onto the plate of the loads with spacers like a module, no board of its own (user, 18.12.2026) | Breakout board | 6 | E273. Its terminals are module terminals: the cores and wires end there as at the D4184 |
| D5 | Flyback diode K1 | 1N4007 | DO-41 | 6 | E273, on the relay breakout. From the spares of D4 |
| R38, R39, R55, R56 | Pull-down at the module terminal | 10 kΩ | 0.25 W | 2, 3, 6, 6 | E94 |
| R58 | Base pull-down Q14 | 10 kΩ | 0.25 W | 6 | E273, on the relay breakout: on the side that receives the line (E229) |
| R40 | Pull-up circulation pump | 1 kΩ | 0.25 W | 3 | E95, in the terminal VIN+ of U14 (G16, E271) |
| Q8 | Cut-off circulation pump | BC547 | TO-92 | 3 | |
| R41 | Base resistor | 10 kΩ | 0.25 W | 3 | |
| R42 | Base pull-down | 100 kΩ | 0.25 W | 3 | |
| D4 | Flyback diode | 1N4007 | DO-41 | 2 | E84 |
| X15, X16 | Output socket CO2, fogger | Panel-mount socket barrel connector 5.5 × 2.1 mm: Goobay 11135 (body zinc alloy, insulation ABS, 12 V, 5 A, third lug = switch contact stays free) | Enclosure wall | 2, 3 | E80, E271. The two Switchcraft 721A on hand stay as spares. Body of metal: two sockets must not touch each other or metal (open question “Enclosure material and DC barrel sockets”) |
| X17 | Output socket circulation pump | Panel-mount socket barrel connector as X15 (Goobay 11135), with a matching barrel plug for the pump cable | Enclosure wall | 3 | E80, E95, E271. Label “PUMP 5 V” |
| X20 | Output socket heater (X21 dropped, E270) | Panel-mount socket barrel connector, plastic, size per the Nissō | Enclosure wall | 6 | |
| U11 | Boost 12 → 24 V | Pololu U3V50F24 | Module | 3 | E73 |
| U12 | Buck 12 → 6 V | Pololu D36V50F6, pin header, plugged into a socket header on board G | Module, pin header | 4 | E271 |
| C14 | Electrolytic capacitor pumps | 1000 µF / 16 V, 105 °C | radial | 4 | |
| Q9, Q11 | Pump switch | Vishay SUP53P06-20-E3 (25 mΩ at −4.5 V) | TO-220 | 4 | E96, E112, the type of Q1 on the breadboard (E275). At 1.8 A a few mW |
| Q10, Q12 | Driver | BC547 | TO-92 | 4 | |
| R43, R49 | Gate–source | 10 kΩ | 0.25 W | 4 | |
| R44, R50 | Gate resistor | 1 kΩ | 0.25 W | 4 | |
| R45, R51 | Base resistor | 10 kΩ | 0.25 W | 4 | |
| R46, R52 | Base pull-down | 100 kΩ | 0.25 W | 4 | |
| R47, R53 | Series resistor servo | 1 kΩ | 0.25 W | 4 | |
| R48, R54 | Pull-down servo | 100 kΩ | 0.25 W | 4 | Step 3 of the review, value explained in G23 |
| X18, X19 | Pump connector | JST-XH pin header 3-pin, straight | THT | 4 | E99. On the breadboard a pin header 1 × 3 for the supplied adapter cable |
| X32, X33 | Connector current sensor fogger, circulation pump | JST-XH pin header 4-pin, right-angle or straight as in the soldering plan of board C, on board C, cable JST-XH 4-pin to U13, U14 | THT | 3 | E230, E271. Pin order as the holes of the INA219 (VCC, GND, SCL, SDA) |
| X36 | Control lines to the plate of the loads | JST-XH pin header 5-pin on board G, cable with 5 cores, their ends in the screw terminals of the modules | THT | 2 | E271 |
| X37 | Peltier control to the plate of the loads | JST-XH pin header 2-pin on board G, one core each to M5 TRIG and to the terminal DIR of the relay breakout | THT | 6 | E271, E273 |
| X23 | Fan | Fan pin header 4-pin with guide (PC standard, 2.54 mm), Molex 47053-1000 | THT | 6 | E98. If there is a plastic peg on its underside, cut it off or drill a hole for it |
| Q13 | Fan PWM | BC547 | TO-92 | 6 | |
| R60 | Base resistor | 10 kΩ | 0.25 W | 6 | |
| R61 | Base pull-down | 100 kΩ | 0.25 W | 6 | |
| R62 | Pull-up tach | 10 kΩ | 0.25 W | 6 | E279. Not 4.7 kΩ: with R76 in series the Low level would be too high |
| R76 | Series resistor tach | 1 kΩ | 0.25 W | 6 | E279, on board G at X23 pin 3 |
| C15 | Filter tach | 100 nF / 50 V, ceramic | radial | 6 | |
| R65 | Divider CO2 feedback, top | 27 kΩ | 0.25 W | 2 | E102, in the terminal OUT− of M1 (G48, E271) |
| R66 | Divider CO2 feedback, bottom | 10 kΩ | 0.25 W | 2 | |
| C17 | Filter CO2 feedback | 100 nF / 50 V, ceramic | radial | 2 | |
| U13, U14 | Current sensor fogger, circulation pump | Adafruit INA219 (904), shunt 0.1 Ω, up to 3.2 A and 26 V, I²C | Module | 3 | E109, E115 (overcurrent at the fogger switches off, protects the shunt). In the positive line behind F4 or F7. Also measures the bus voltage at VIN− against GND (datasheet): U13 sees `+12V_SW` behind F4, also with the fogger switched off. U14 with address 0x41 (close the solder jumper A0). **Connector (E230):** instead of the supplied pin header a JST-XH pin header 4-pin in the holes VCC, GND, SCL, SDA, it fits next to the parts of the module (checked by the user, 04.12.2026) (order on the board VCC, GND, SCL, SDA, VIN−, VIN+, read off by the user, 09.11.2026). The holes VIN− and VIN+ stay empty, the load current runs only over the screw terminal. Their pads sit directly next to SDA: pin 1 of the header in the hole VCC, watch for solder bridges, before switching on for the first time measure continuity through the cable from X32/X33 (MA15) |

---

## Boards and board connectors (E229)

Instead of one main board every assembly group has a perfboard of its own (EPLZON, 2.54 mm). The modules of the loads and the adapters of the sensors are screwed to two mounting plates. Cables with JST-XH connect the boards, 12 V and power run over pluggable terminals (E271). Where the plates sit in the enclosure stays open until the enclosure is designed ([enclosure](../industrial_design/enclosure.md)), the cable C ↔ D stays under approx. 15 cm. The column “Parts” is the only place that says which part sits where, `build.py` checks that every designator of the parts lists is on exactly one board or is a board connector.

| Board | Name | What sits on it | Parts |
|---|---|---|---|
| AB | Power board | Power input and star point, fuses with holders, 5 V buck, main switch with its enable chain, watchdog, feedback divider (top), matrix power | X2, C1, F1–F8, U1, C2, Q1, R1, R2, C3, C4, Q2, Q3, R3, R4, R5, R6, U2, U3, Q4, R7, R9–R16, C5, C6, C7, C18, R63, X5, X34 |
| C | Controller board | ESP32, MCP23017, RTC (the clock of the ESP32), the sockets of all sensor cables, the parts on the receiving side of the board connectors, the current limits of the lines into the bridge | U4, U5, C8, R18, R19, R73, R74, R8, R64, C16, U8, X9, X7, X8, X11, X12, X13, X14, X32, X33, R36, R37, D2, D3, R67–R71, R72, R21–R26, C11–C13, R29, R62, C15, R66, C17 |
| D | Matrix board | Level shifters, HUB75 | U6, U7, C9, C10, R20, X4 |
| E | HMI board | At the top of the enclosure in the bridge: encoder (on its breakout board, plugged into a socket header 1 × 5, no part number, E248), light sensor where the matrix is seen and optically separated from it, piezo with its transistor | U9, LS1, Q5, R27, R28, R30 |
| G | Small board G | On the plate of the loads, close to the modules, approx. 5 × 7 cm: circulation pump cut-off, pump buck with the pump switches and sockets, fan socket, sockets of the control cables to the modules | Q8, R41, R42, U12, Q9, Q10, Q11, Q12, R43–R54, C14, X18, X19, X23, Q13, R60, R61, R76, X36, X37 |
| LP | Plate of the loads | Screwed, no board of its own. The cables from the boards end in the screw terminals of the modules (E271). The pull-downs, the pull-up R40 and R65 sit with their leads in the screw terminal of a module. The relay of the Peltier sits with its small parts on a screwed breakout board like a module (relay breakout, E273) | M1–M5, U11, U13, U14, R38, R39, R55, R56, R40, R65, K1, Q14, R75, R58, D5 |
| SP | Plate of the sensors | Screwed, separate from the plate of the loads: adapters of the probes (KIT0021, 2×) and of the level sensors (SEN0205, 2×), the conductivity kit on its isolated carrier board. Each adapter gets one cable to its socket on board C, there is no sensor board. The probes and sensors go outside on their cables | U10, U15, U16, U17, U18 |
| Wall | Enclosure wall | Power socket and output sockets, the flyback diode at the CO2 socket | X1, X15, X16, X17, X20, D4 |

**Between the power board, board G and the plate of the loads (E271):** 12 V and power run over pluggable terminals (Molex Eurostyle, black, E274: header soldered on the board, plug with screws for the wires, no flange). **X34** (8 poles) on the power board carries the branches to the plate of the loads and the 5 V of the circulation pump: G01, G07, G14, G19, G34, G38 and the power ground A18 on two poles. **X35** (3 poles) carries `+12V_F5`, `+12V_F2` and power ground from the power board to board G (G20, G47). The cores of a cable stay bundled up to the plate of the loads and split only there into the screw terminals of the modules. From board G the control cores go the same way over X36 and X37 (E122). Different numbers of poles: X34 and X35 cannot be swapped. A plug is pulled only for maintenance, with the power supply out.

**X34 · power board → plate of the loads, 8-pin:** the 12 V branches first, then the power ground on two poles (12 A each), the 5 V at the end next to its own return: a loose strand between two neighbors puts 12 V only on ground (the fuse blows), never on the 5 V of the ESP32.

| Pin | Signal | Power board | Plate of the loads | No. |
|---|---|---|---|---|
| 1 | `+12V_F2` (Peltier) | F2 output | M5 VIN+ | G38 |
| 2 | `+12V_F3` (heater) | F3 output | M4 VIN+ | G34 |
| 3 | `+12V_F4` (fogger) | F4 output | U13 VIN+ | G07 |
| 4 | `+12V_F6` (CO2) | F6 output | M1 VIN+ | G01 |
| 5 | Power ground | X2 minus | power ground along the load terminals | A18 |
| 6 | Power ground | X2 minus | as pin 5 | A18 |
| 7 | Return circulation pump | U1 GND (by wire, signal ground side) | M3 VIN− | G19 |
| 8 | `+5V` behind F7 (circulation pump) | F7 output | U14 VIN+ with R40 | G14 |

**X36 · board G → plate of the loads, 5-pin:** control cores, no GND (E122).

| Pin | Signal | Board G | Plate of the loads | No. |
|---|---|---|---|---|
| 1 | CO2 feedback | X28 pin 8 | R65 → M1 OUT− | G48 |
| 2 | CO2 | X28 pin 2 | M1 TRIG, R38 | G03 |
| 3 | Fogger | X28 pin 3 | M2 TRIG, R39 | G09 |
| 4 | Circulation pump | Q8 collector | M3 TRIG, R40 | G16 |
| 5 | Heater | X29 pin 6 | M4 TRIG, R55 | G33 |

**X37 · board G → plate of the loads, 2-pin:** only the Peltier (E273). Pin 2 is used from stage 4.

| Pin | Signal | Board G | Plate of the loads | No. |
|---|---|---|---|---|
| 1 | Peltier on | X28 pin 5 | M5 TRIG, R56 | G37 |
| 2 | Peltier direction | X28 pin 6 | terminal DIR of the relay breakout, R75, R58 | G39 |

**Rules for the board connectors (E229):**
- **A pulled plug gives the safe state** (column “Plug pulled”). The pull-downs and pull-ups of a line sit on the board that receives it, the current limits of supply lines into the bridge (R29, R72, E103) on the board that sends them.
- **At most 8 pins:** the pitch of JST-XH (2.50 mm) drifts by 0.04 mm per pin against the 2.54 mm grid.
- **Swapped plug:** Every connector is labeled with its X number on both boards. A swapped plug is not considered, the plugs are plugged in by their label (user, 04.12.2026, E229).
- **Ground in every cable:** each board connector between two boards carries its own GND pin next to its signals (not X36, X37: their cores end at the modules, which take the ground from the power ground, E122), even where a supply connector (X31, X27) runs between the same boards. Pulled, a plug takes the signals and their ground away together, and the return current runs next to the signals (short loop, GND next to CLK in X26).
- **Rails of the perfboard:** of the two outer rails of a board one carries the supply that most of its parts use, the other signal ground. A second supply on the same board runs as a trace of its own or on one of the inner rails: on board C the outer rail carries `+3V3` (pull-ups, MCP23017, probes, leak sensor, X10, X11, X27, X32, X33), `+5V` comes in over X31 and runs on an inner rail ([soldering plan](board_layout/README.md)) to X27, X6, X12, X13 and the 5V pin of the DevKitC. The GND pins of all board connectors of the board go to the ground rail. On board G the rail carries only signal ground, the grounds of U12, the pumps, C14 and the fan run as wire to the power ground of X35 (G20, G26, G32, G47).
- **No 12 V and nothing above approx. 3 A** over JST-XH, they run over a pluggable terminal (X34, X35, E271). The JST cables are pre-crimped JST-XH cables (AWG 22).
- **Cables 1:1:** pin 1 of one plug is pin 1 of the other, on every board connector and on the cables of X32, X33. Pre-crimped XH cables also come reversed (pin 1 to pin n), with them X31 would swap `+5V` and GND. Before plugging in a cable for the first time, measure continuity pin k to pin k.

| Connector | Pins | Between | Carries | Plug pulled |
|---|---|---|---|---|
| X31 | 2 | AB ↔ C | `+5V` and signal ground for board C and from there for D, E and the level sensors, up to approx. 0.6 A | Boards C, D, E without power: main switch off (R4, R6), circulation pump keeps running (its 5 V come over F7 and X34, its switch has R42 on board G and R40 at U14). The matrix keeps its power over X5: the panel lights dim red like with X27 pulled (FD07) |
| X25 | 7 | AB ↔ C | Enable, heartbeat, reset, feedbacks of watchdog and main switch, clearing the lockout | R4 holds Q2 off: main switch off. R8 reads “watchdog does not enable”, R64 “main switch off”. R13 and R15 hold the inputs of the ATtiny Low, without heartbeat it removes its enable too |
| X26 | 8 | C ↔ D | CLK, LAT, OE, A, B, C, R1 of the matrix, GND | R20 holds OE High: matrix dark (02.12.2026 on the breadboard) |
| X27 | 5 | C ↔ D | `+5V` for U6, U7, `+3V3` for R20, G1, B1, GND | Level shifters without supply while the matrix has power: the panel lights dim red. Accepted (E229) |
| X6 | 6 | C ↔ E | Encoder A, B, push button, piezo PWM, piezo supply (5 V over R29), GND | R21–R23 hold the encoder inputs High (not operated), R28 holds Q5 off: piezo silent |
| X10 | 4 | C ↔ E | Bus 2 and `+3V3` (over R72) for the light sensor U9 | Light sensor not found, the rest of bus 2 keeps working |
| X28 | 8 | C ↔ G | MCP23017 port A: CO2, fogger, circulation pump off, Peltier on and direction, a spare line (E273), CO2 feedback | Pull-downs at the modules: CO2, fogger, Peltier off, K1 unpowered. R42: circulation pump on. R66 reads the CO2 feedback Low: alarm, main switch off (G48) |
| X29 | 8 | C ↔ G | ATO and fertilizer pump (switch and servo signal each), heater, fan PWM and tach | R46, R52: pumps off. R48, R54: servo lines Low. R55: heater off. R61: Q13 off, the fan runs at full speed while the main switch is on. R62 reads no tach pulses |
| X35 | 3 | AB ↔ G | `+12V_F5` for U12, `+12V_F2` for the fan, power ground (pluggable terminal, E271) | Dosing pumps off (no 6 V), fan stops. The Peltier on M5 does not go off by itself: R62 reads no tach pulses, then the firmware switches it off (FW-S38) |

**To the plate of the loads:** X34, X36 and X37 have a header only on their board, their cores end in the screw terminals of the modules (E271), so they are no board connector of the table above. Pulled, they also give the safe state:

| Plug | Pins | From → to | Carries | Plug pulled |
|---|---|---|---|---|
| X34 | 8 | AB → LP | `+12V_F2` to `+12V_F6` (without F5) to the modules, `+5V` and return of the circulation pump, power ground (pluggable terminal, E271) | All loads on the plate of the loads without power, also the circulation pump: U14 reports no current (E109) |
| X36 | 5 | G → LP | Control cores CO2, fogger, circulation pump, heater, CO2 feedback (E122) | Pull-downs at the modules (R38, R39, R55): CO2, fogger, heater off. R40 at U14: circulation pump on. R66 on board C reads the CO2 feedback Low: alarm, main switch off (G48) |
| X37 | 2 | G → LP | Peltier on, Peltier direction | R56 holds M5 off (Peltier off), R58 on the relay breakout holds Q14 off (K1 unpowered: cooling) |

**X31 · AB ↔ C, 2-pin:**

| Pin | Signal | Power board | Board C | No. |
|---|---|---|---|---|
| 1 | GND | U1 GND (signal ground) | GND of board C | A07 |
| 2 | `+5V` | `+5V` distribution | ESP32 J1-21 (5V) and `+5V` of board C | A09 |

**X25 · AB ↔ C, 7-pin:** The heartbeat on pin 7 is as far as possible from the enable on pin 2 and runs in no cable with the lines of matrix and piezo (E145).

| Pin | Signal | Power board | Board C | No. |
|---|---|---|---|---|
| 1 | GND | signal ground | GND | – |
| 2 | Enable ESP32 | R3 → Q2 base, R4 → GND | GPIO15 | B07 |
| 3 | Watchdog feedback | ATtiny PB3 over R7 | MCP23017 GPB3, R8 → GND | B09 |
| 4 | Main switch feedback | `+12V_SW` over R63 | MCP23017 GPB6, R64 and C16 → GND | B20 |
| 5 | Clear the lockout | R14 → ATtiny PB0, R15 → GND | MCP23017 GPB7 | B11 |
| 6 | Reset | Q4 collector over R11 | ESP32 EN (J1-3), MCP23017 RESET | B13 |
| 7 | Heartbeat | R12 → ATtiny PB2, R13 → GND | GPIO16 | B10 |

**X26 · C ↔ D, 8-pin:** GND directly next to CLK, the short return path of the fastest signal.

| Pin | Signal | Board C | Board D | No. |
|---|---|---|---|---|
| 1 | GND | GND | GND | D15 |
| 2 | CLK | GPIO42 | U6 pin 8 | D12 |
| 3 | LAT | GPIO41 | U6 pin 9 | D13 |
| 4 | OE | GPIO40 | U7 pin 7, R20 | D14 |
| 5 | A | GPIO47 | U7 pin 2 | D07 |
| 6 | B | GPIO48 | U7 pin 3 | D08 |
| 7 | C | GPIO2 | U7 pin 4 | D09 |
| 8 | R1 | GPIO43 | U6 pin 2 | D01 |

**X27 · C ↔ D, 5-pin:** `+5V` and `+3V3` in the same connector: pulled, both are missing at once, the case “5 V without 3.3 V” of D14 does not arise from it. They are not next to each other.

| Pin | Signal | Board C | Board D | No. |
|---|---|---|---|---|
| 1 | `+5V` | `+5V` | U6, U7 pin 20 and pin 1 (DIR) | D17, D18 |
| 2 | GND | GND | GND, U6, U7 pin 10 and pin 19 | D18 |
| 3 | G1 | GPIO0 | U6 pin 3 | D02 |
| 4 | B1 | GPIO45 | U6 pin 4 | D03 |
| 5 | `+3V3` | 3V3 of the ESP32 | only R20 | D14 |

**X6 · C ↔ E, 6-pin:** The piezo supply on pin 2 is limited by R29 (approx. 50 mA into a short). Its neighbor on pin 3 has 10 kΩ in series to the ESP32 (R24).

| Pin | Signal | Board C | Board E | No. |
|---|---|---|---|---|
| 1 | GND | GND | encoder C and one S, Q5 emitter, R28 | E01 |
| 2 | Piezo supply | `+5V` over R29 | LS1 plus, R30 | E06 |
| 3 | Encoder A | R21 → `+3V3`, R24 → GPIO10 | encoder A | E02 |
| 4 | Encoder B | R22 → `+3V3`, R25 → GPIO11 | encoder B | E03 |
| 5 | Push button | R23 → `+3V3`, R26 → GPIO12 | encoder S | E04 |
| 6 | Piezo PWM | GPIO17 | R27 → Q5 base, R28 → GND | E08 |

**X10 · C ↔ E, 4-pin:** Pin order as X11. In the cable SDA twisted with GND, SCL with `+3V3`, never SDA with SCL (E147).

| Pin | Signal | Board C | Board E | No. |
|---|---|---|---|---|
| 1 | GND | GND | U9 GND | F05 |
| 2 | `+3V3` | `+3V3` over R72 | U9 VIN | F05 |
| 3 | SDA | GPIO4 (bus 2) | U9 SDA | C07 |
| 4 | SCL | GPIO5 (bus 2) | U9 SCL | C08 |

**X28 · C ↔ G, 8-pin:** From board G one core each goes to the TRIG terminal of the module (E122). Pin 7 is spare since E273 (the H-bridge needed it): when board C or G is laid out again, X28 can become 7-pin and save one pin width on both boards (user, 18.12.2026). Built as it is, it stays 8-pin, because header and plug are on hand.

| Pin | Signal | Board C | Board G | No. |
|---|---|---|---|---|
| 1 | GND | GND | signal ground of board G | – |
| 2 | CO2 | MCP23017 GPA0 | one core to M1 TRIG | G03 |
| 3 | Fogger | GPA1 | one core to M2 TRIG | G09 |
| 4 | Circulation pump off | GPA2 | R41 → Q8 base, R42 → GND | G15 |
| 5 | Peltier on | GPA3 | one core to M5 TRIG | G37 |
| 6 | Peltier direction | GPA4 | one core to the terminal DIR of the relay breakout (stage 4) | G39 |
| 7 | spare | GPA5 | ends here (E273) | G40 |
| 8 | CO2 feedback | GPA6, R66 and C17 → GND | R65 from `CO2−` | G48 |

**X29 · C ↔ G, 8-pin:**

| Pin | Signal | Board C | Board G | No. |
|---|---|---|---|---|
| 1 | GND | GND | signal ground of board G | – |
| 2 | ATO on | MCP23017 GPB4 | R45 → Q10 base, R46 → GND | G21 |
| 3 | ATO servo | GPIO6 | R47 → X18 D, R48 → GND | G23 |
| 4 | Fertilizer on | GPB5 | R51 → Q12 base, R52 → GND | G27 |
| 5 | Fertilizer servo | GPIO7 | R53 → X19 D, R54 → GND | G29 |
| 6 | Heater | GPIO21 | one core to M4 TRIG | G33 |
| 7 | Fan PWM | GPIO1 | R60 → Q13 base, R61 → GND | G41 |
| 8 | Fan tach | GPIO39, R62 → `+3V3`, C15 → GND | R76 → X23 pin 3 | G42 |

**X35 · AB ↔ G, 3-pin, pluggable terminal (E271):** header and plug as X34 (Molex Eurostyle, E274), a header on each board and a plug at each end of the cable. The ground is the power ground, not the signal ground: on board G it does not touch the ground rail. The ground in the middle: a cable wired mirrored (pin 1 to pin 3) only swaps the two 12 V lines, the ground stays in place. All three cores 1.5 mm², since `+12V_F2` sits behind F2 (10 A, rule in group G). Before plugging in the cable for the first time, measure continuity pin k to pin k.

| Pin | Signal | Power board | Board G | No. |
|---|---|---|---|---|
| 1 | `+12V_F5` | F5 output | U12 VIN | G20 |
| 2 | Power ground | X2 minus | U12 GND, C14 minus, X18, X19 pin −, X23 pin 1 | A18, G26, G32 |
| 3 | `+12V_F2` | F2 output | X23 pin 2 | G47 |

**Ground across the boards (E86, E229):** The star point stays X2 minus on the power board.
- **Signal ground:** from X2 minus as its own wire to U1 GND (A07). From U1 GND to the watchdog on the power board, as a wire to X5 minus (matrix, D19) and over X31 and X25 to board C. Board C passes it on to D (X26, X27), E (X6, X10), G (X28, X29), to U13 and U14 (X32, X33) and over the sensor cables to the plate of the sensors.
- **Power ground:** from X2 minus as wire 2.5 mm² over two poles of X34 to the plate of the loads, along the terminals of the modules, and over X35 to board G (A18). The circulation pump returns over X34 by wire to U1 GND (G19). On board G the grounds of U12, the pumps, C14 and the fan go by wire to the power ground of X35 (G20, G26, G32, G47), never to the signal ground of board G.
- **They meet only at X2 minus.** Board G carries both grounds, they are not connected on it.
- **Above approx. 1 A** only X5 (matrix, measured at most 0.89 A at 4 bits, design value 2 A, E234) and X18, X19 (pumps, up to 1.8 A, at start 2.5 A) carry current over JST-XH, all below 3 A. A board connector carries at most approx. 0.6 A (X31). A share of the matrix current flows back over the GND pins of the HUB75 cable, board D, X26, X27, board C and X31 to U1 instead of over X5 minus: the open question “Matrix current over the signal ground” in [open_questions](../project/open_questions.md).

### Parts of the board connectors

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| X31 | Supply AB ↔ C | JST-XH 2-pin, pin header on both boards, pre-crimped cable AWG 22 | THT | 1 | E229 |
| X25 | Watchdog AB ↔ C | JST-XH 7-pin, as X31 | THT | 2 | E229 |
| X26 | Matrix signals C ↔ D | JST-XH 8-pin, as X31, cable under approx. 15 cm | THT | 1 | E229 |
| X27 | Matrix supply C ↔ D | JST-XH 5-pin, as X26 | THT | 1 | E229 |
| X6 | Encoder and piezo C ↔ E | JST-XH 6-pin, as X31 | THT | 2 | E229 |
| X10 | Light sensor C ↔ E | JST-XH 4-pin, as X31, cable approx. 40 cm | THT | 2 | E229, E147 |
| X28 | MCP23017 port A C ↔ G | JST-XH 8-pin, as X31 | THT | 2 | E229 |
| X29 | Pumps, heater, fan C ↔ G | JST-XH 8-pin, as X31 | THT | 4 | E229 |
| X35 | Power AB ↔ G | Pluggable terminal 3-pin, 5.08 mm, black: Molex Eurostyle plug 39530-0003 with header 39532-1003 (angled: plugged in from the side) on both boards, 15 A per pole, cable 1.5 mm² | THT | 4 | E271, E274 |

## Connectors (E99)

First build and test with the supplied cables (Dupont sockets on pin headers), then convert the cables that permanently leave a board for a part outside to **JST-XH**. The assembly plan and the column “Wiring” show the final assembly. The cables between the boards are JST-XH from the start, 12 V and power over pluggable terminals (“Boards” above, E229, E271). Nothing is cut off bought parts: parts with their own socket get their own cable, the original stays. The conversion is issue [#203](https://github.com/Johannes-roth/paludarium/issues/203).

| Connector | Poles | To | Initial assembly | Final assembly |
|---|---|---|---|---|
| X5 | 2 | Matrix power | JST-XH | JST-XH (cable AWG 22) |
| X7, X8 | 3 | Temperature probe (adapter KIT0021) | Gravity cable on pin header | XH on board C, own cable XH ↔ PH2.0 |
| X12, X13 | 3 | Level sensor (adapter SEN0205) | Gravity cable on pin header | XH on board C, own cable XH ↔ PH2.0 |
| X18, X19 | 3 | Dosing pumps DFR0523 | Gravity cable on pin header | XH on board G, own cable XH ↔ PH2.0 |
| X14 | 3 | Leak sensor Adafruit 4965 | Female–female cable (Dupont) on both pin headers | XH on board C, own cable XH ↔ Dupont socket at the sensor |
| X32, X33 | 4 | Current sensors U13, U14 (plate of the loads) | JST-XH (4-pin on board C and in the module) | JST-XH on both ends, as in the initial assembly (E230, E271) |
| X11 | 4 | EZO-EC (carrier board on the plate of the sensors) | JST-XH (4-pin on board C, 5-pin soldered into the carrier board) | JST-XH on both ends, as in the initial assembly (E229) |

**Dupont in the final assembly only where a part dictates a pin header** (E99, rule 4): at the leak sensor (X14, its pin header is soldered on). The fan keeps its PC fan plug (X23, E98), modules that plug directly onto a board sit in socket headers (DevKitC, RTC at X9, light sensor and the breakout board of the encoder on board E, E248). Everywhere else both ends of a cable are JST-XH, or XH and the PH2.0 socket of a DFRobot part, or XH and the screw terminals of the modules (X36, X37).

**Pin order, so that a swapped plug breaks nothing** (step 3 of the review): In the initial assembly loose Dupont sockets are plugged in, which can be twisted or put on the wrong connector.

- **3-pin:** always signal, plus, minus as on the Gravity cables, i.e. plus in the middle. Plugged in twisted, only signal and GND are swapped, never the supply and GND. X18 (ATO pump) and X19 (fertilizer pump) can be mixed up with each other and nobody would notice it: label both (E211).
- **4-pin:** GND on pin 1. X11 with the same pin order as the board connector X10 (GND, `+3V3`, SDA, SCL): both are on the second I²C bus, swapping them does no harm. Exception X32, X33: their order follows the holes of the INA219 (VCC, GND, SCL, SDA), pin table below. All four sit on board C: the cable of X10 or X11 in X32 or X33 would put `+3V3` on GND and short the 3.3 V (the ESP32 fails), not considered like every swapped plug (E229 (2), E230), plugged in by label.
- **Encoder on board E (E248):** socket header 1 × 5 in the order of the encoder pins, B · S · S · C · A. Board E connects pins 2 (S) and 4 (C) to GND, pin 3 (the other S) is the push button. The layout is mirror-symmetric except for A and B: plugged in turned around, C and one S still sit on GND and the other S on the push button line, only A and B swap, so the direction of rotation is reversed. Nothing is damaged, the header carries no supply; plugged in offset by one pin, the pull-ups R21–R23 (10 kΩ) limit the current.
- **2-pin JST-XH (X5):** XH cannot be plugged in with reversed polarity, but X5 and the board connector X31 on the power board can be mixed up with each other (same order, swapped they only exchange F8 and the 5 V without F8). Label them on their board.

**X32, X33 · board C → U13, U14, 4-pin:** The order follows the holes of the INA219, not X10 and X11 (E230, E271). The cable is 1:1, at the module pin 1 sits in the hole VCC (MA15).

| Pin | Signal | Board C | Module | No. |
|---|---|---|---|---|
| 1 | `+3V3` | `+3V3` | U13, U14 VCC | G49, G50 |
| 2 | GND | GND | U13, U14 GND | G49, G50 |
| 3 | SCL | GPIO5 (bus 2) | U13, U14 SCL | C08 |
| 4 | SDA | GPIO4 (bus 2) | U13, U14 SDA | C07 |

**X11 · board C → carrier board of the EZO-EC, 4-pin to 5-pin:** The cable is not 1:1 (R5-03 in [conductivity](sensors/conductivity.md#review-of-the-connections-229)). At the carrier board pin 1 of the 5-pin JST-XH header sits in the hole RX, its pin 5 in the hole VCC (holes on the board in the order VCC, OFF, GND, TX, RX, datasheet Gen 2 V1.6, page 4). OFF gets no core.

| Board C pin | Signal | Carrier board pin | Hole | No. |
|---|---|---|---|---|
| 1 | GND | 3 | GND | F06 |
| 2 | `+3V3` | 5 | VCC | F06 |
| 3 | SDA | 2 | TX (SDA) | F06, C07 |
| 4 | SCL | 1 | RX (SCL) | F06, C08 |
| – | – | 4 | OFF, open (1 MΩ pull-up on the board) | F06 |

For the order list: XH pin headers and pre-crimped XH cables (2- to 8-pin, black if possible), plus pre-crimped PH2.0 cables 3-pin for the DFRobot parts. The Adafruit 4965 has a pin header, there a 3-pin Dupont socket for the final assembly (step 4). XH (2.50 mm) fits up to 8 poles into the 2.54 mm perfboard (tried by the user, 04.12.2026). Not affected: power over pluggable terminals (E49, E271), barrel connectors on the enclosure (E80), power supply (E81), HUB75 (E90), fan (E98) and modules that plug directly onto a board.

## Current budget

The currents of the branches and the scenarios are in [power_supply](power_supply.md) (section “Current demand”). In short: in the worst case approx. 12.7 A at the power supply (15 A), of which at most approx. 11.2 A through the main switch.

## Firmware implications

What the circuit requires from the firmware is in the [firmware requirements](../software_design/requirements/firmware.md): the safety rules in section S (setting up the MCP23017 at every start, heartbeat, main switch and self-test, I²C errors, reading back, CO2 feedback, valid time, leak, current measurement, restarts and updates), the drive of the parts in section H (inverted logic, console over USB, encoder, matrix, functions switched off while their parts are missing). The program of the ATtiny is in the [watchdog requirements](../software_design/requirements/watchdog.md). The rows of this table name the circuit behind each rule, e.g. C06 (a software restart does not reset the MCP23017) or G48 (the three causes of a Low at GPA6).

## Checks during assembly

The checks for this table are GitHub issues with the label [`breadboard-test`](https://github.com/Johannes-roth/paludarium/issues?q=label%3Abreadboard-test), those for the matrix in [led_matrix](display_and_controls/led_matrix.md). The most important ones before switching on for the first time: variant, pinout and revision of the DevKitC (N16R8 without “V”, on the clone 44 pins in the right order, position of the RGB LED, solder jumper USB–5 V open, see group C), resistance TRIG–GND on every D4184 module, pinout of every BC547 (C-B-E), notch of every IC in its socket (ATtiny, MCP23017, 74HCT245, E158), address of the two INA219 (resolder U14 to 0x41), EZO-EC switched to I²C (F06), the cable X11 pin by pin against F06 (it is not 1:1, R5-03 in [conductivity](sensors/conductivity.md#review-of-the-connections-229)), X23: no continuity between pin 2 (+12 V) and pin 3 (tach), and pin 1 connected to the power ground through the plugged-in X35 (finds a solder bridge or a loose ground before 12 V reach the tach line, FG48). **At the first run of the cooler and after every work on the Peltier leads:** function test, the pipes must get cold and the heat sink warm, otherwise switch off at once (G45, FG47). At the first run also the level and the speed at GPIO39 (issue [#472](https://github.com/Johannes-roth/paludarium/issues/472)). Before soldering the Molex terminals (X34, X35, relay breakout) and K1, try one pin of each in a hole of the perfboard: the thickness of the Molex pins is not checked, if it does not fit, drill open to 1.5 mm. Before two boards are connected for the first time: every board connector pin by pin against its table in “Boards”, no continuity between `+5V`, `+3V3` and GND (E229). At the first test under full load feel the traces above 1 A after approx. 30 min (E229). To program over USB, plug in the power supply (A09).

## Sources

- ESP32-S3 datasheet (Espressif), table 2-1 (pin state at reset) and 2-2 (pulses at power-up): [documentation.espressif.com](https://documentation.espressif.com/esp32-s3_datasheet_en.pdf)
- ESP32-S3-DevKitC-1 v1.1, user guide and schematic: [User guide](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html), [Schematic](https://dl.espressif.com/dl/schematics/SCH_ESP32-S3-DevKitC-1_V1.1_20221130.pdf)
- Vishay SUP53P06-20 datasheet (Q9, Q11, Q1 on the breadboard, E112): [vishay.com](https://www.vishay.com/docs/68633/sup53p06-20.pdf)
- Goford G040P04T datasheet (Q1, E275): [gofordsemi.com](https://www.gofordsemi.com/upload/cn/propdf/G040P04T.pdf)
- Infineon IPP120P04P4L-03 datasheet (discontinued, Q1 is the Goford G040P04T since E275): [infineon.com](https://www.infineon.com/dgdl/Infineon-IPP_B_I120P04P4L_03-DataSheet-v01_02-EN.pdf)
- ESP32-S3-WROOM-1 datasheet (octal PSRAM takes GPIO35–37, variants): [espressif.com](https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf)
- Adafruit INA219 (U13, U14), guide and product page 904 (read on 21.12.2026, issue [#355](https://github.com/Johannes-roth/paludarium/issues/355)): shunt 0.1 Ω, 1 %, 2 W, up to ±3.2 A and 26 V, supply 3–5 V. 10 kΩ pull-up on SDA and on SCL (to which voltage is not stated, the schematic is only an image). Address 0x40, solder jumper A0 closed 0x41, A1 0x44, both 0x45. The module carries an INA219A or an INA219B, whichever Adafruit gets. In stock, not discontinued. [Guide](https://learn.adafruit.com/adafruit-ina219-current-sensor-breakout), [product page](https://www.adafruit.com/product/904)
- TI INA219 datasheet SBOS448G, rev. G of 12/2015 (read on 21.12.2026, issue [#355](https://github.com/Johannes-roth/paludarium/issues/355)):
  - Bus voltage at IN− (VIN−) against GND, 0–26 V, never more than 26 V (the range 32 V is only the scaling of the converter), 4 mV per step, error at most ±0.5 % at 25 °C and ±1 % from −25 to 85 °C. Shunt register 10 µV per step. After power-on the range is ±320 mV (PGA /8, 3.2 A at 0.1 Ω), full scale is a reading of 32000 (whether the reading stops there or goes a little higher is not stated). In this range the 12-bit converter resolves only approx. 80 µV, that is 0.8 mA at 0.1 Ω (Adafruit), the 0.1 mA are true only at PGA /1 (±40 mV, ±400 mA). **Offset at PGA /8 at most ±200 µV (INA219A) or ±100 µV (INA219B), that is ±2 mA or ±1 mA at 0.1 Ω.**
  - Supply 3–5.5 V (absolute 6 V). The inputs take 0–26 V (absolute −0.3 V) also without supply, there is no order for switching on. In operation each input draws approx. 20 µA, IN− also has 320 kΩ to GND, in power-down mode only approx. 0.1 µA (for the state without supply the datasheet gives no value).
  - Address 0x40 with A0 and A1 at GND, 0x41 with A0 at the supply. I²C up to 400 kHz (high-speed mode up to 2.56 MHz, not used). If SCL or SDA stays Low for more than 28 ms, the INA219 resets its interface (SMBus timeout). One conversion at 12 bit takes 532 µs.
  - **For the code:** the registers are lost at every power-on, the calibration register is then 0 and the current register shows 0 until it is written again. The overflow bit (OVF) only says that the calculation of current or power left its range, not that the shunt reading is at its limit. Whoever reads the shunt register (01h) and calculates the current in the firmware needs neither: the top end of the range ([FW-S42](../software_design/requirements/firmware.md#fw-s42)) is then a reading of 32000 (320 mV) or more, checked with ≥, not with =.
  - **Hard short circuit behind the shunt:** the full 12 V across the inputs is allowed (up to 26 V). A very fast rise of the same short circuit can trip the ESD protection of the inputs and destroy them, TI recommends 10 Ω in series with each input. Whether the Adafruit module has them is unchecked (schematic only as an image). A module with destroyed inputs no longer answers or shows nonsensical values, that is reported ([FW-S40](../software_design/requirements/firmware.md#fw-s40), E109). For U14 this is a short circuit in the pump cable in the water (G14): without U14 the heater then heats by temperature alone, the state with alarm that E216 accepts.
  - [ti.com](https://www.ti.com/lit/ds/symlink/ina219.pdf)
- ATtiny25/45/85 datasheet (ATtiny85-20PU 2.7–5.5 V, up to 10 MHz at 2.7–5.5 V, brown-out BODLEVEL 101 at 2.5–2.9 V): [usc.edu](https://ece-classes.usc.edu/ee459/library/documents/Atmel-2586-AVR-8-bit-Microcontroller-ATtiny25-ATtiny45-ATtiny85_Datasheet.pdf)
- onsemi BC547 datasheet (pinout C-B-E, VBE(on) 0.58–0.70 V at 2 mA, hFE 110–800, VCE(sat) at most 0.25 V at 10 mA): [lcsc.com](https://wmsc.lcsc.com/wmsc/upload/file/pdf/v2/lcsc/2309151158_onsemi-BC547TF_C3201731.pdf)
- MCP23017 datasheet (GPA7/GPB7 output only, levels): [farnell.com](https://www.farnell.com/datasheets/4797368.pdf)
- MCP1702 datasheet (pinout TO-92): [reichelt.de](https://cdn-reichelt.de/documents/datenblatt/A200/MCP1702_MIC.pdf)
- Pololu D36V50F5 (U1), product page, there is no separate datasheet (read again on 11.12.2026): EN open = on (100 kΩ to VIN), 3 A per header pin, 5 V ± 4 %, at 12 V input approx. 8 A continuous in still air at room temperature (curve), efficiency there 90–95 % from approx. 0.6 A. **Short-circuit current: not stated, unchecked.** The page only names over-current, short-circuit and undervoltage protection. The efficiency curve runs up to 10 A, so the limit lies above that, well above F7 and F8. Whether the converter keeps delivering that into a short circuit or switches off and retries is open: test in issue [#163](https://github.com/Johannes-roth/paludarium/issues/163) (F7, F8). [pololu.com](https://www.pololu.com/product/4091)
- DFRobot SEN0205 (level in water): [DFRobot wiki](https://github.com/jimaobian/DFRobotWiki/wiki/Liquid_Level_Sensor-FS-IR02_SKU__SEN0205)
- DFRobot DFR0523 (current, signal): [DFRobot wiki](https://wiki.dfrobot.com/Gravity__Digital_Peristaltic_Pump_SKU__DFR0523), what the pages state and what not in [dosing_pumps](actuators/dosing_pumps.md#sources)
- Adafruit 4965, leak sensor (read on 21.12.2026, issue [#356](https://github.com/Johannes-roth/paludarium/issues/356)): [product page](https://www.adafruit.com/product/4965): 3–5 V, pins −, +, S, the transistor sets S high when wet, the voltage “does vary a bit” with the amount of water, 64.7 × 20 × 7.7 mm with header. The [Learn guide](https://learn.adafruit.com/water-detection-with-wippersnapper/add-the-water-sensor) wires − black, + red, S white. The linked [datasheet](https://cdn-shop.adafruit.com/product-files/4965/Datasheet.pdf) is only a dimension drawing of the generic module (HW-038 type, “Water Level Sensor”, analog, detection area 40 × 16 mm, 62 × 20 × 8 mm, “less than 20mA”), without a circuit; probably the same board. Adafruit publishes no schematic. **Unchecked:** output stage, its resistors and how firmly S is pulled to GND when dry: measured on the part (F12, issue [#160](https://github.com/Johannes-roth/paludarium/issues/160)).
- Noctua PWM specification (pull-up in the fan, tach): [noctua.at](https://www.noctua.at/en/support/faqs/microcontroller-guide-pwm-setup-and-rpm-monitoring)
- D4184 modules, two designs (read on 11.12.2026, pages of retailers and hobbyists, there is no datasheet of a manufacturer):
  - With optocoupler, not the one meant: gate at half the load voltage, so from approx. 6 V, signal ground separate from the load ground. [ProtoSupplies](https://protosupplies.com/product/d4184-mosfet-control-module/)
  - Two MOSFETs in parallel, the one meant: input 3.3–20 V, 5–36 V, 15 A, no flyback diode, ground of the input connected to VIN−. At 3.3 V stay below 10 A, at 3.0 V and 10 A the test module got 82 °C warm. [ProtoSupplies](https://protosupplies.com/product/high-power-dual-mosfet-switch-module/)
  - The same design with a schematic drawn from the module: 100 Ω to the gates, 100 kΩ to GND, LED with 1.8 kΩ. The resistors of the ordered modules are different according to the photo (group G), the pull-down is measured in issue [#157](https://github.com/Johannes-roth/paludarium/issues/157): approx. 100 kΩ, as in this schematic. [Codrey](https://www.codrey.com/electronics/dual-mosfet-switch-module/)
  - The listing of the ordered modules ([order list](procurement/order_list.md), section 2) could not be read again, Amazon refuses automatic access: **unchecked**.
- Alpha & Omega AOD4184A, the MOSFET after which the modules are named, rev. 1.0 of 09/2023 (read on 11.12.2026; whether the modules carry the original is unchecked): threshold 1.7–2.6 V, at most 40 V and ±20 V at the gate, at most 9.5 mΩ at 4.5 V. **No on-resistance is stated below 4.5 V.** Typical curve at 25 °C with 5 V across the MOSFET, so not fully on and not a usable switching current: approx. 15–20 A at 3.3 V, only approx. 3 A at 3.0 V. [aosmd.com](https://www.aosmd.com/res/datasheets/AOD4184A.pdf)
- Elma E33, datasheet 05|21, order code digit 5 (“C” = 32 detents, 16 PPR, 1.5 Ncm, E120): [onlinecomponents.com](https://onlinecomponents.com/upload/globalresourcefiles/elma%20-%20e33.pdf)
- PUI Audio AT-2440-TWT-R datasheet (21 nF, 1–30 Vp-p, E121): [puiaudio.com](https://api.puiaudio.com/filename/AT-2440-TWT-R.pdf)
- Adafruit DS3231 Precision RTC (pins, ON LED): [learn.adafruit.com](https://learn.adafruit.com/adafruit-ds3231-precision-rtc-breakout/pinouts)
- Meanwell GST220A datasheet (tolerance, rise time, −V at FG): [meanwellaustralia.com.au](https://meanwellaustralia.com.au/sites/default/files/2024-12/MEAN%20WELL%20GST220A%20DATA%20SHEET.pdf)
- ESP-IDF, “Fatal Errors” for the ESP32-S3 (`CONFIG_ESP_SYSTEM_PANIC_PRINT_HALT` halts, external reset needed; on a brownout the chip is reset after the message, E146): [docs.espressif.com](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-guides/fatal-errors.html)
- Espressif forum, reset reason after EN (lowering and raising EN cannot be told apart from switching off and on, reset reason POWERON, E152): [esp32.com](https://esp32.com/viewtopic.php?p=121972)
- I²C wiring (do not twist SDA and SCL with each other or run them side by side, after the I²C specification of Philips/NXP, E147): [i2cchip.com](https://i2cchip.com/i2c_connector.html)
