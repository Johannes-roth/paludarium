---
type: topic
status: current
description: Every connection of the device in the target design with the pin assignment of ESP32, MCP23017 and ATtiny, all part values and the parts lists per group, plus connectors, current budget, firmware implications and checks during assembly.
updated: 2026-11-10
decisions: [E86, E87, E90, E99, E103, E108, E109, E112, E118, E122]
---
# Connection table

This table lists **every connection of the device** in the target design: from where, to where, what it carries, which ground it refers to and how it is made. Connections that are needed only in a later stage are already included. This reserves pins, fuse positions and connections, so nothing has to be rewired later ([project_plan](../project/project_plan.md)). The table is the step before the schematic in KiCad and the basis for the order list.

**This file is the only place for the pin assignment and the part values.** The concept explains the why ([hardware_design/overview](overview.md), [watchdog_main_switch](watchdog_main_switch.md)) and links here. Open checks on the prototype are in [open_questions](../project/open_questions.md).

## How to read this table

| Column | Meaning |
|---|---|
| No. | ID of the connection, e.g. A03. The letter is the group |
| From, To | Part and terminal. Designators such as R3 or Q1 are in the parts list under each group |
| Signal / current | What the connection carries, for loads the highest continuous current |
| Voltage | Highest voltage present in operation |
| Relative to | Which ground the voltage refers to. Almost always GND. For loads behind a D4184 the negative terminal is **switched** (see Nets) |
| Wiring | Pin header (signals, below approx. 3 A), screw terminal 5.08 mm (power), wire (soldered) or connector (E49). “Breadboard” appears only where the first build looks different from the main board. For cables that leave the main board, the pin header applies to the initial assembly, the final assembly uses JST-XH (E99, “Connectors” below). **Cross-sections are minimum values**, thicker is allowed if it fits the terminal. Which cross-sections are bought, the user decides later (29.10.2026) |
| Prio | Hardware priority from the [project_plan](../project/project_plan.md) in which the connection is needed (1–6). “Option”: prepared, fitted only if needed. “Spare”: kept free |
| Remarks | Pull-up, pull-down, safe state, special points |

**Terms:** *Pull-up* and *pull-down* are resistors that pull a line to High (supply) or Low (ground) when no active signal drives it. This defines every input, also during boot or when a cable falls off. *Strapping pins* are pins of the ESP32 whose level at start selects the boot mode. *High side* switches the positive line, *low side* the ground line.

## Nets

A *net* is everything that is electrically connected and therefore gets one common name.

| Net | What | Source | Fuse |
|---|---|---|---|
| `+12V_IN` | 12 V before the main switch, rated for 20 A (E49) | power supply via X1, X2 | none (the power supply limits, E49) |
| `+12V_F1` | 12 V for the 5 V buck and the piezo option | behind F1 | F1 |
| `+12V_SW` | 12 V behind the main switch, rated for 20 A | Q1 drain | none, branch fuses behind it |
| `+12V_F2` … `+12V_F6` | one load branch each | behind F2 … F6 | F2 … F6 |
| `+5V` | 5 V circuit, always on | U1 (D36V50F5) | F1. Circulation pump and matrix additionally F7, F8 (E103) |
| `+3V3` | 3.3 V for ESP32, MCP23017 and sensors | regulator on the DevKitC | F1 |
| `+3V3_WD` | 3.3 V only for the watchdog (E74) | U3 (MCP1702) | F1 |
| `+6V_P` | 6 V for the two dosing pumps | U12 (D36V50F6) | F5 |
| `+24V_FOG` | 24 V for the fogger | U11 (U3V50F24) | F4 |
| `GND` | common ground. **Connected to protective earth via the power supply**, so the whole device is earthed ([power_supply](power_supply.md)) | X2 minus | – |
| `CO2−`, `FOG_GND`, `HEATER−`, `PELT−`, `CIRC−` | **switched negatives** behind a D4184 (CO2 valve, boost with fogger, heater, Peltier in stage 3, circulation pump). When off they sit at approx. +12 V or +5 V relative to GND | OUT− of the D4184 | – |

**Rule for switched negatives:** They must never touch GND, not even through a metal enclosure, a jack, a mounting screw or the shield of a cable. Otherwise the D4184 is bypassed and the load always runs ([hardware_design/overview](overview.md)). Hence panel-mount sockets made of plastic. **This also applies through the tank water:** fogger, heater and circulation pump sit in the water and, when off, are at approx. +12 V or +5 V relative to GND. Their original power supplies were floating, now everything shares one ground. No part in the water may therefore have a conductive connection to GND (e.g. the stainless-steel sleeve of a temperature probe), otherwise direct current flows through the water. It would not only bypass switches but over time also dissolve metal from sleeves and contacts, and shrimp react sensitively to that. Measure on the prototype ([open_questions](../project/open_questions.md)).

**Star ground (E86):** The minus terminal of X2 is the star point. The power ground (load branches, D4184, converters) and the signal ground (ESP32, MCP23017, sensors via the 5 V buck) run separately to this point. So the current of the Peltier does not flow through the ground wire of the sensors.

---

## A · Supply and fusing

From the power supply to the fuses. Everything before the branch fuses F2–F6 is rated for 20 A (E49). Order and values of the fuses: “Fusing” in [power_supply](power_supply.md) (E48).

**Power paths as wire (E86):** The copper traces of the EPLZON boards are meant for signals, no current rating is given. Every connection above approx. 1 A therefore runs as wire with the cross-section of the connection, soldered directly from solder pad to solder pad (at the terminal, fuse holder, main switch), not over the traces.

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| A01 | Power supply GST220A12-R7B | X1 panel-mount socket KPJX-PM-4S | 12 V, up to 15 A (fault case 20 A) | 12 V (11.4–12.6 V) | GND | Power DIN plug, locking (E81) | 1 | Pins 1 and 4 plus, pins 2 and 3 minus. Minus = protective earth. Overvoltage protection of the power supply at 105–135 %, i.e. 12.6–16.2 V (datasheet). All parts here tolerate this, the gate of Q1 then sees at most approx. −13 V |
| A02 | X1 Pin 1 + 4 | X2 plus | `+12V_IN`, 20 A | 12 V | GND | Wire 2.5 mm² (W1), soldered at X1, screwed at X2 | 1 | Connect both plus contacts of X1 at the socket, then one core |
| A03 | X1 Pin 2 + 3 | X2 minus (star point) | `GND`, 20 A | – | – | Wire 2.5 mm² (W1) | 1 | same as A02 |
| A04 | X2 plus | C1 plus | Buffer | 12 V | GND | Leads directly on X2 | 2 | Bulk capacitor **before** the main switch (E48, E87). Absorbs the charging current of the capacitors behind Q1. Not needed for the display test (Prio 1) |
| A05 | X2 plus | F1 input | `+12V_IN`, up to 1.5 A | 12 V | GND | Wire 2.5 mm², short | 1 | Sits **before** F1 and is therefore not fused: cross-section for 20 A (E49) |
| A06 | F1 output | U1 VIN | `+12V_F1`, up to 1.5 A | 12 V | GND | Wire 0.75 mm² onto the pin header of the Pololu | 1 | D36V50F5: header pin 3 A, current on the 12 V side at most approx. 1.5 A |
| A07 | U1 GND | X2 minus | Signal ground, up to approx. 3.2 A | – | – | Wire 0.75 mm², use **both GND pins of U1** (3 A each) | 1 | own core to the star point. The return currents of the 5 V circuit also arrive at U1 GND (matrix via X5, circulation pump via M3), together up to approx. 3.2 A (step 4) |
| A08 | U1 VOUT (both pins) | `+5V` distribution, C2 | 5 V, up to 3.2 A | 5 V | GND | Wire 0.75 mm², use both VOUT pins (3 A each) | 1 | Leave EN open: internally 100 kΩ to VIN, converter always on. PG unused |
| A09 | `+5V` distribution | ESP32 Pin J1-21 (5V) | 5 V, up to 0.45 A | 5 V | GND | Pin header (socket header for the DevKitC) | 1 | The DevKitC has Schottky diodes between USB and 5V (check on the clone, group C): the USB cable may stay plugged in while the device runs. **Not the other way round:** without the power supply, a plugged-in USB cable powers the whole 5 V circuit through these diodes (1 A), including circulation pump and matrix. So program only with the power supply plugged in, and on the breadboard switch on the 5 V supply first |
| A10 | ESP32 Pin J1-1, J1-2 (3V3) | `+3V3` distribution | 3.3 V, extra load approx. 0.1 A | 3.3 V | GND | Pin header | 1 | Regulator on the DevKitC (SGM2212). Supplies MCP23017, RTC, light sensor, EZO-EC, DS18B20, leak sensor, pull-ups |
| A11 | X2 plus | Q1 source (Pin 3) | `+12V_IN`, up to 11.2 A (20 A fault) | 12 V | GND | Wire 2.5 mm², soldered to the lead | 2 | Main switch see group B |
| A12 | Q1 drain (Pin 2, metal tab) | Distribution to F2–F6 | `+12V_SW`, up to 11.2 A (20 A fault) | 12 V | GND | Wire 2.5 mm², one run along all five holders | 2 | The tab is at `+12V_SW` and must not touch anything (E77) |
| A13 | `+12V_SW` | F2 input | Peltier and fan, up to approx. 6.7 A | 12 V | GND | Wire 2.5 mm² | 6 | Solder in the holder with Prio 2, fuse 10 A T (UL, ceramic) only with the Peltier (stage 3) |
| A14 | `+12V_SW` | F3 input | Heater, together up to 3.3 A | 12 V | GND | Wire 2.5 mm² | 6 | Holder Prio 2, fuse 5 A T with stage 2 |
| A15 | `+12V_SW` | F4 input | Fogger, up to 2.2 A | 12 V | GND | Wire 2.5 mm² | 3 | Holder Prio 2, fuse 4 A T |
| A16 | `+12V_SW` | F5 input | Pump buck, up to 2 A | 12 V | GND | Wire 2.5 mm² | 4 | Holder Prio 2, fuse 3.15 A T |
| A17 | `+12V_SW` | F6 input | CO2 valve, approx. 0.45 A | 12 V | GND | Wire 2.5 mm² | 2 | Fuse 2 A T |
| A18 | X2 minus | Power ground (run along the load terminals) | `GND`, up to 11.2 A | – | – | Wire 2.5 mm² | 2 | Return of all load branches. Separate from the signal ground A07 up to the star point |
| A19 | `+5V` distribution | C2 | Buffer 5 V circuit | 5 V | GND | Leads | 1 | against dips caused by matrix, Wi-Fi and circulation pump |

**Build notes (failure analysis, MA11):** Always use ferrules on stranded wire in screw terminals. Retighten the terminals in the 20 A path after a few days of operation, a loose terminal gets hot without anyone noticing. Write the value of each fuse next to its holder. Check the polarity of the electrolytic capacitors and of the flyback diode before switching on for the first time.

**X2 is the distribution point:** The cable from X1 is screwed in at the top, the wires to C1, F1 and Q1 (A04, A05, A11) are soldered to the solder pins of X2 at the bottom. The same at the minus side: signal ground (A07) and power ground (A18) leave the solder pin separately.

The outputs of the fuses F2–F6 and the loads behind them are in group G.

**For the first display test (Prio 1)** a bench power supply or a 5 V power supply with at least 3 A directly at `+5V` will do instead of power supply and buck. The DevKitC is then also connected to USB, which its diodes allow (A09). Do not run the matrix current over the rails of the breadboard (usually meant for only approx. 1 A), but directly from the power supply to the panel.

### Parts A

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| X1 | Power supply panel-mount socket | Kycon KPJX-PM-4S | Enclosure wall | 1 | E81 |
| W1 | Stranded wire | 2.5 mm², red and black, approx. 20 cm each | – | 1 | E81 |
| X2 | Power input terminal | Screw terminal 2-pin, 5.08 mm, **at least 20 A**, e.g. Phoenix Contact MKDS 3/2-5,08 (24 A, up to 2.5 mm²) | THT | 1 | E86. Cheap terminals (often 8–16 A) are not enough here |
| C1 | Bulk capacitor | 1000 µF / 25 V, 105 °C, low ESR, pitch 5 mm | radial | 2 | E87 |
| F1 | Fuse | 3.15 A T (5 × 20 mm; 3 A T also works) | in holder | 1 | E48 |
| F2 | Fuse | 10 A T per UL, ceramic | in holder | 6 | E49, only with the Peltier |
| F3 | Fuse | 5 A T | in holder | 6 | |
| F4 | Fuse | 4 A T | in holder | 3 | |
| F5 | Fuse | 3.15 A T | in holder | 4 | |
| F6 | Fuse | 2 A T (after measuring possibly 1 A T) | in holder | 2 | |
| F7 | Fuse circulation pump (5 V side) | 1 A F (fast-acting) | in holder | 3 | E103 |
| F8 | Fuse matrix (5 V side) | 2.5 A F (fast-acting) | in holder | 1 | E103 |
| – | Fuse holder (8×) | 5 × 20 PCB mount, pitch 15 mm, with cover: Würth WR-FSH 696106003002, cover 696122003001 (according to Würth 20 A per UL, 6.3 A per VDE, for F2 the check in [open_questions](../project/open_questions.md)) | THT | 1 (F1, F8), 2 (F2–F7) | E49, E103. Solder in all positions at the latest with Prio 2. F7 and F8 fast-acting, all others time-delay: the 5 V converter limits a short circuit itself to a few amperes, a time-delay fuse would take too long for that |
| U1 | Buck 12 → 5 V | Pololu D36V50F5 (5.5 A) | Module, pin header | 1 | |
| C2 | Electrolytic capacitor 5 V circuit | 470 µF / 16 V, 105 °C | radial | 1 | E86 |
| – | Stranded wire | 0.75 mm², red and black | – | 1 | Bought with the first order, also for all connections with 0.5 mm² (cross-sections are minimum values). 2.5 mm² see W1 |
| – | Stranded wire | 1.5 mm² | – | 6 | Only the Peltier branch (G38, G43–G45), not bought yet |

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
| B07 | ESP32 GPIO15 | Q2 base via R3 (10 kΩ) | Enable ESP32, High = on | 3.3 V | GND | Pin header | 2 | R4 (100 kΩ) base → GND. GPIO15 has no pull-up and no High pulse at start, only, like GPIO1–17, a Low pulse of approx. 60 µs: harmless, Low means off (E89, datasheet table 2-2, step 4) |
| B08 | ATtiny PB3 (Pin 2) | Q3 base via R5 (10 kΩ) | Enable watchdog, High = on | 3.3 V | GND | soldered | 2 | R6 (100 kΩ) base → GND: unpowered ATtiny = off (E74) |
| B09 | ATtiny PB3 (Pin 2) | MCP23017 GPB3 via R7 (10 kΩ) | Feedback: does the watchdog enable? | 3.3 V | GND | soldered | 2 | Tap **before** R5 (E82). R8 (100 kΩ) at GPB3 → GND, internal pull-up of the MCP **off**: it would back-feed an unpowered ATtiny through R7. High at the MCP: 3.0 V (threshold 2.64 V) |
| B10 | ESP32 GPIO16 | ATtiny PB2 (Pin 7) via R12 (10 kΩ) | Heartbeat (pulses) | 3.3 V | GND | Pin header | 2 | R13 (100 kΩ) at PB2 → GND: an ESP32 in reset delivers a clean Low instead of noise that could count as transitions. PB2 = INT0 for counting. Do not run the line parallel to the lines of matrix and piezo (E145) |
| B11 | MCP23017 GPB7 | ATtiny PB0 (Pin 5) via R14 (10 kΩ) | Clear the lockout (fixed pattern, E75) | 3.3 V | GND | soldered | 2 | R15 (100 kΩ) at PB0 → GND. GPB7 can only be an output (E89) |
| B12 | ATtiny PB4 (Pin 3) | Q4 base via R9 (10 kΩ) | Reset of the ESP32 | 3.3 V | GND | soldered | 2 | R10 (100 kΩ) base → GND |
| B13 | Q4 collector | via R11 (220 Ω) to ESP32 J1-3 (RST/EN) and MCP23017 RESET (Pin 18) | pulls EN Low | 3.3 V | GND | Pin header | 2 | Only pulls down (E74). R11 limits the discharge current of the capacitor at EN. Emitter to GND |
| B14 | ATtiny RESET (Pin 1) | `+3V3_WD` via R16 (10 kΩ) | Reset inactive | 3.3 V | GND | soldered | 2 | No capacitor, so that ISP stays possible |
| B15 | `+5V` | U3 VIN (Pin 2) | Supply watchdog, a few mA | 5 V | GND | soldered | 2 | C6 (1 µF) VIN → GND |
| B16 | U3 VOUT (Pin 3) | ATtiny VCC (Pin 8) | `+3V3_WD` | 3.3 V | GND | soldered | 2 | C7 (1 µF) VOUT → GND, C5 (100 nF) directly at pin 8/pin 4 |
| B17 | U3 GND (Pin 1), ATtiny GND (Pin 4) | GND | | – | – | soldered | 2 | |
| B18 | ATtiny PB1 (Pin 6) | – | free | – | – | – | Spare | MISO of the ISP header. Set as output Low in the firmware |
| B20 | `+12V_SW` | R63 (27 kΩ) → MCP23017 GPB6 | Feedback: voltage behind the main switch, High = on | 12 V → 3.3 V | GND | soldered | 2 | E101. R64 (10 kΩ) GPB6 → GND, C16 (100 nF) GPB6 → GND. At 12.6 V the input sees 3.4 V, at 11.4 V still 3.1 V (threshold 2.64 V). Self-test in 5 steps ([failure analysis](failure_analysis.md), MA3). The divider discharges the capacitors behind Q1 within a few seconds after switch-off |
| B19 | X3 ISP header 2 × 3 | ATtiny Pins 1, 5, 6, 7, 8, 4 | Programming in the circuit | 3.3 V | GND | Pin header 2 × 3 | Option | Not fitted (E85): the ATtiny is programmed outside on the Arduino Uno. **Never connect the Uno (5 V) in the circuit** |

**ATtiny85, pinout (E88):**

| Pin | Name | ISP function | Function | Direction |
|---|---|---|---|---|
| 1 | PB5 / RESET | RESET | Reset, stays reset (otherwise no ISP) | – |
| 2 | PB3 | – | **Enable** main switch (B08) and feedback (B09) | Output |
| 3 | PB4 | – | **Reset of the ESP32** (B12) | Output |
| 4 | GND | GND | GND | – |
| 5 | PB0 | MOSI | Clear the lockout (B11) | Input |
| 6 | PB1 | MISO | free (B18) | – |
| 7 | PB2 | SCK | Heartbeat (B10) | Input |
| 8 | VCC | VCC | `+3V3_WD` | – |

The two outputs are on pins the ISP does not use. If the ATtiny were programmed in the circuit after all, the programmer moves only inputs that are decoupled through 10 kΩ. Enable and reset do not twitch. Clock: internal oscillator, so PB3 and PB4 are free. Fuses: BOD 2.7 V (E74).

**Build note flashing (E114):** Before every flashing or debugging of the ESP32 over USB, take the ATtiny out of its socket and put it back in afterwards. The same as long as the firmware does not send heartbeats yet. **Pull and insert the ATtiny only without power**, like the DevKitC (D14): under power the leads make contact in random order, and inserted the wrong way round, plus and minus are swapped. Flashing itself is done with the power supply plugged in (A09). Order: power supply off, pull the ATtiny, power supply on, flash, power supply off, insert the ATtiny (mind the notch, pin 1 is marked next to the socket on the main board, E158), power supply on. Without the ATtiny the main switch stays off (R6) and there is no reset (R10). Loads can be tested only with the ATtiny inserted. OTA updates over Wi-Fi do not need this.

### Parts B

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| Q1 | Main switch | Vishay SUP53P06-20-E3 (P-channel, 60 V, 19.5 mΩ at −10 V, gate ±20 V) | TO-220 | 2 | E112. Pin 1 gate, 2 drain (tab), 3 source. **Without heat sink up to approx. 5 A**, enough up to Prio 4 (at most approx. 4.7 A, approx. 40 K above the enclosure air). Decide again before Prio 6 (up to 11.2 A) ([open_questions](../project/open_questions.md)) |
| R1 | Pull-up gate | 10 kΩ | 0.25 W, through-hole | 2 | |
| R2 | Gate resistor | 2.2 kΩ | 0.25 W | 2 | |
| C3 | Gate–drain | 220 nF / 100 V, film, pitch 5 mm | radial | 2 | E87 |
| C4 | Gate–source | 3.3 µF / 50 V, ceramic X7R, pitch 5.08 mm | radial | 2 | E87 |
| Q2, Q3, Q4 | Small-signal transistor | BC547 (B or C) | TO-92 | 2 | E82. Check the pinout C-B-E |
| R3, R5, R9 | Base resistor | 10 kΩ | 0.25 W | 2 | |
| R4, R6, R10 | Base pull-down | 100 kΩ | 0.25 W | 2 | |
| R7, R12, R14 | Protection resistor watchdog line | 10 kΩ | 0.25 W | 2 | against back-feeding (E74) |
| R8, R13, R15 | Pull-down | 100 kΩ | 0.25 W | 2 | |
| R11 | Collector resistor EN | 220 Ω | 0.25 W | 2 | |
| R16 | Reset pull-up | 10 kΩ | 0.25 W | 2 | |
| U2 | Watchdog | ATtiny85-20PU | DIP-8 in socket | 2 | E44 |
| – | IC socket | 8-pin, **with turned contacts** (machined-pin socket) | DIP | 2 | The ATtiny is moved before every flashing over USB (E114), a machined-pin socket copes better with that |
| U3 | Regulator watchdog | MCP1702-3302E/TO | TO-92 | 2 | E74. Pin 1 GND, 2 VIN, 3 VOUT |
| C5 | Decoupling capacitor | 100 nF / 50 V, ceramic | radial | 2 | |
| C6, C7 | Regulator capacitors | 1 µF / 50 V, ceramic X7R | radial | 2 | at least 1 µF at the output according to the datasheet |
| X3 | ISP header | Pin header 2 × 3, 2.54 mm | THT | Option | E85 |
| R63 | Divider feedback, top | 27 kΩ | 0.25 W | 2 | E101 |
| R64 | Divider feedback, bottom | 10 kΩ | 0.25 W | 2 | |
| C16 | Filter feedback | 100 nF / 50 V, ceramic | radial | 2 | |

---

## C · ESP32 and MCP23017

### Rules for choosing pins (E89)

From the datasheet of the ESP32-S3 (table 2-1: state of the pins at reset, table 2-2: short pulses at power-up) and the schematic of the DevKitC-1 v1.1:

- **Not usable:** GPIO19/20 (USB for programming), **GPIO38** (RGB LED on the board, on v1.0 of the board it is GPIO48, E182) and **GPIO44** (receive line of UART0, actively driven by the USB-UART converter on the board). **Also GPIO35–37 (E108):** the modules N8R8 and N16R8 have octal PSRAM, which uses these three pins internally. That leaves **29 pins**.
- **Strapping pins** GPIO0, 3, 45, 46, plus **GPIO43** (prints text at boot) and **GPIO18** (short High pulse at power-up): only for the color data of the matrix. They go into high-impedance inputs of the 74HCT245 and draw nothing. As long as OE keeps the matrix dark, their twitching is invisible. Since E182 the matrix needs only three color lines, GPIO3, 18 and 46 are spare and keep this rule.
- **Loads, main switch, heartbeat:** only pins without pull-up at reset and without High pulse. GPIO1–17 (including GPIO15 and 16, in the datasheet XTAL_32K_P/N) have a Low pulse of approx. 60 µs at power-up. That is harmless for a load with pull-down, Low means off anyway.
- **GPIO39** has a weak pull-up after reset. It therefore gets an input that has a pull-up anyway (fan tach).
- **Inputs with pull-up** never on GPIO0, 45, 46: a hanging bus or a pressed push button could change the boot mode.

The ESP32 is programmed and read **only over the USB port “USB”** (GPIO19/20, native USB), not over the port “UART”: GPIO43 is taken by the matrix.

### ESP32-S3-DevKitC-1, pinout

**Check when unpacking:** variant (N16R8, none with “V” such as N32R16V, there GPIO47/48 work at 1.8 V) and revision of the board. On v1.0 the RGB LED sits on GPIO48: then GPIO38 and GPIO48 swap roles (matrix B on GPIO38).

**In addition for the clone (E118),** before plugging it in for the first time: (1) **44 pins**, labeled in exactly the order of the table below (J1-1 3V3 to J1-22 G, J3-1 G to J3-22 G). Some clones have 42 pins or a different order, then do not build them in and decide again. (2) **RGB LED:** which GPIO it is connected to (38 or 48), then as above. If there is a solder jumper “RGB”, open it. (3) **Solder jumper between USB and the 5 V pin** (often labeled “IN-OUT” or “USB-OTG”): it must be open so that the 5 V pin is separated from USB by a diode as on the original (A09). If it is closed, the power supply feeds into the PC when a USB cable is plugged in. Check with the multimeter: there may be continuity between VBUS of the USB socket and J1-21 only in the forward direction of a diode. (4) **Antenna:** the variant bought has an antenna connector (addendum to E118). According to the listing photo, a 0 Ω resistor next to the connector selects between PCB antenna and connector. Look at how it is set: on “external”, screw on the supplied antenna before Wi-Fi runs for the first time. On “internal”, do not resolder anything. (5) **Flash and PSRAM:** at the first connection read with `esptool.py flash_id` or in the Arduino IDE (below): 16 MB flash and 8 MB built-in PSRAM. The pin assignment (GPIO35–37 taken, E108) assumes the octal PSRAM of the N16R8.

**What was delivered** (user, photo of the board and first connection, 02.11.2026): (1) is checked, the pinout matches the table below. The listing had shown two different boards (one with 44 pins and the USB-serial converter CH343P, one with 42 pins in a different order and the regulator AMS1117). Delivered was a mix: **44 pins in the order of the original, with the 3.3 V regulator AMS1117**. The USB-serial converter was not read off. The module is labeled “ESP32-S3-N16R8”, “WiFi+BT Module”, without “WROOM”, so it is probably not a module from Espressif but a clone module with the ESP32-S3 chip. On the board: a PCB antenna and a small antenna connector (u.FL/IPEX) on the module, two USB-C sockets (which one is “USB” and which “UART” was not visible in the photo), the buttons RST and BOOT, an RGB LED (probably WS2812, labeled “RGB”), three small LEDs (the red one lights as soon as there is power), and the solder jumpers “RGB” next to the RGB LED and “IN-OUT” at the left pin row, probably between USB and the 5 V pin. Still open: (2) to (5), plus (6) **which USB-C socket is which** (the label is probably on the back) and (7) **does a port appear without the download mode** once our own firmware runs (below).

**First connection** (clone, Arduino IDE on the Mac, 02.11.2026): At first no port appeared at either USB-C socket. The download mode helped: hold BOOT, plug in the USB cable, release BOOT. Then upload, then press RST, only then the program starts. The port is called `/dev/cu.usbmodem…`, so it is the native USB of the ESP32 (GPIO19/20). Probably the preinstalled firmware had not enabled native USB, hence (7). Settings: board “ESP32S3 Dev Module”, USB CDC On Boot “Enabled”, flash size 16 MB. The serial monitor runs over the same socket. For (5) the output of the Arduino IDE when uploading shows the flash, the PSRAM a small program with “PSRAM: OPI PSRAM” that prints `ESP.getPsramSize()`.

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
| J3-10 | GPIO38 | **RGB LED of the board**, not used (E182) | – | – |
| J3-11 | GPIO37 | **not usable** (octal PSRAM, E108) | – | – |
| J3-12 | GPIO36 | **not usable** (octal PSRAM) | – | – |
| J3-13 | GPIO35 | **not usable** (octal PSRAM) | – | – |
| J3-14 | GPIO0 | Matrix G1 | D02 | 1 |
| J3-15 | GPIO45 | Matrix B1 (red on this panel) | D03 | 1 |
| J3-16 | GPIO48 | Matrix B (rows off) | D08 | 1 |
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

For a second heater gate (E97) no suitable pin is free, the spare pins do not suit a load. If more inputs or outputs are needed later: a second MCP23017 on the first bus (address 0x21).

### MCP23017, pinout

Address 0x20 (A0–A2 to GND). After a reset all pins are inputs and high-impedance, the internal pull-ups off. **According to the current datasheet, GPA7 and GPB7 can only be outputs**, so they get only outputs.

| Pin | Name | Direction | Function | Without signal | No. | Prio |
|---|---|---|---|---|---|---|
| 21 | GPA0 | Output | CO2 valve, gate (M1) | R38 → off | G03 | 2 |
| 22 | GPA1 | Output | Fogger, gate (M2) | R39 → off | G09 | 3 |
| 23 | GPA2 | Output | Circulation pump **off** (Q8), High = pump off | R42 → pump **on** | G15 | 3 |
| 24 | GPA3 | Output | Peltier: stage 3 gate (M5), stage 4 RPWM “cool” | R56 → off | G37 | 6 |
| 25 | GPA4 | Output | H-bridge LPWM “heat” (stage 4) | R58 → off | G39 | 6 |
| 26 | GPA5 | Output | H-bridge R_EN + L_EN (stage 4) | R59 → off | G40 | 6 |
| 27 | GPA6 | Input | Feedback CO2 switch: `CO2−` via divider, High = valve unpowered | R66 → Low | G48 | 2 |
| 28 | GPA7 | Output only | Piezo 12 V stage (Q7) | R35 → 5 V stage | E11 | Option |
| 1 | GPB0 | Input | Level sensor 1 (target level), High = wet | Pull-up → “wet” | F10 | 4 |
| 2 | GPB1 | Input | Level sensor 2 (overfill protection), High = wet | Pull-up → “wet” | F11 | 4 |
| 3 | GPB2 | Input | Leak sensor, High = wet | internal pull-up → “wet” | F12 | 4 |
| 4 | GPB3 | Input | Watchdog feedback, High = enables | R8 → “not enabled” | B09 | 2 |
| 5 | GPB4 | Output | ATO pump, switch (Q10), High = on | R46 → off | G21 | 4 |
| 6 | GPB5 | Output | Fertilizer pump, switch (Q12), High = on | R52 → off | G27 | 4 |
| 7 | GPB6 | Input | Feedback main switch: `+12V_SW` via divider, High = on | R64 → Low | B20 | 2 |
| 8 | GPB7 | Output only | Clear the lockout → ATtiny PB0 | R15 → nothing | B11 | 2 |

**Pin budget:** 15 of 16 used, 16 with the piezo option. The pump switches are on GPB4 and GPB5 (E108), the feedback inputs from the failure analysis on GPA6 and GPB6 (E101, E102). No pin is free for physical buttons (E59). If physical buttons come after all: a second MCP23017 on the same bus (0x21). Port B therefore also has outputs (GPB4, GPB5, GPB7).

### Connections C

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| C01 | `+3V3` | U5 VDD (Pin 9) | Supply MCP23017 | 3.3 V | GND | soldered | 2 | E83. C8 (100 nF) directly at pin 9/10. VSS (pin 10) to GND |
| C02 | ESP32 GPIO8 | I²C-1 SDA: U5 Pin 13 | Data, 100 kHz | 3.3 V | GND | Pin header, soldered | 2 | R18 (4.7 kΩ) → `+3V3`. Only the MCP23017 is on the first bus (E100, E108) |
| C03 | ESP32 GPIO9 | I²C-1 SCL: U5 Pin 12 | Clock, 100 kHz | 3.3 V | GND | Pin header, soldered | 2 | R19 (4.7 kΩ) → `+3V3` |
| C04 | U5 A0, A1, A2 (Pins 15–17) | GND | Address 0x20 | – | – | soldered | 2 | First bus: MCP23017 0x20. Second bus: VEML7700 0x10, INA219 0x40 and 0x41, EZO-EC 0x64, DS3231 0x68 |
| C05 | U5 INTA (Pin 20) | – | free | – | – | – | Spare | E108: unused, the ESP32 polls the MCP23017. Leave INTA and INTB (pin 19) open, they are outputs |
| C06 | U5 RESET (Pin 18) | ESP32 EN (J1-3) | Reset together with the ESP32 | 3.3 V | GND | soldered | 2 | Resets the MCP when EN is Low (power-up, watchdog). **A software restart of the ESP32 does not reset it**, see “Firmware implications” |
| C07 | ESP32 GPIO4 | I²C-2 SDA: RTC, light sensor, EZO-EC, U13, U14 | Data, 100 kHz | 3.3 V | GND | Pin header, soldered | 2 | R73 (4.7 kΩ) → `+3V3`. Second bus (E100, E108). GPIO4 has only a short Low pulse at start, harmless. With the pull-ups of the modules approx. 1.2 kΩ in the worst case, just under 3 mA. **Solder in R73, R74 only after measuring:** all modules plugged in, unpowered, measure the resistance SDA → `+3V3`. Below approx. 2 kΩ, R73 and R74 stay out |
| C08 | ESP32 GPIO5 | I²C-2 SCL: RTC, light sensor, EZO-EC, U13, U14 | Clock, 100 kHz | 3.3 V | GND | Pin header, soldered | 2 | R74 (4.7 kΩ) → `+3V3`, after measuring as in C07 |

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

**Wiring (E90):** On the breadboard a **home-made adapter**: the second box header 2 × 8 on a piece of perfboard, each of its rows connected via jumper wires to its own pin header 1 × 8, the two pin headers so far apart that they sit on either side of the center channel. Cut Dupont cables are enough for the jumper wires, 0.75 mm² is too thick for them. On the main board a **box header 2 × 8** (straight, 2.54 mm, e.g. WSL 16G). The key of the box header makes sure the cable fits only the right way round. Ribbon cable 16-pin with two IDC sockets, pin 1 on the panel is marked “MARK”. **On the panel into the connector IN** (right, [led_matrix](display_and_controls/led_matrix.md)), not into OUT: there are outputs of the panel, and the level shifters would drive against them (step 4). Keep the cable as short as possible (below approx. 50 cm).

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| D01 | ESP32 GPIO43 | U6 A1 (Pin 2) → B1 (Pin 18) → HUB75 Pin 1 | R1 (blue on this panel, whole row) | 3.3 V → 5 V | GND | Pin header, soldered, ribbon cable | 1 | UART0 TX: twitches at boot, harmless with OE off |
| D02 | ESP32 GPIO0 | U6 A2 (3) → B2 (17) → HUB75 Pin 2 | G1 (green, whole row) | 3.3 V → 5 V | GND | same as D01 | 1 | Strapping pin, boot button of the board. No pull-down on this line |
| D03 | ESP32 GPIO45 | U6 A3 (4) → B3 (16) → HUB75 Pin 3 | B1 (red on this panel, whole row) | 3.3 V → 5 V | GND | same as D01 | 1 | Strapping pin, must be Low at start: **no pull-up** |
| D04 | GND | U6 A4 (Pin 5) → B4 (Pin 15) → HUB75 Pin 5 | R2, held Low (no effect on this panel) | 0 V | GND | same as D01 | 1 | E182: input on GND, so the panel input is not open. GPIO3 is spare |
| D05 | GND | U6 A5 (6) → B5 (14) → HUB75 Pin 6 | G2, held Low | 0 V | GND | same as D01 | 1 | E182. GPIO46 is spare |
| D06 | GND | U6 A6 (7) → B6 (13) → HUB75 Pin 7 | B2, held Low | 0 V | GND | same as D01 | 1 | E182. GPIO18 is spare |
| D07 | ESP32 GPIO47 | U7 A1 (2) → B1 (18) → HUB75 Pin 9 | A (row clock) | 3.3 V → 5 V | GND | same as D01 | 1 | E108. No pulse at start |
| D08 | ESP32 GPIO48 | U7 A2 (3) → B2 (17) → HUB75 Pin 10 | B (rows off, 1 = dark) | 3.3 V → 5 V | GND | same as D01 | 1 | E108. No pulse at start |
| D09 | ESP32 GPIO2 | U7 A3 (4) → B3 (16) → HUB75 Pin 11 | C (row data) | 3.3 V → 5 V | GND | same as D01 | 1 | E108. Short Low pulse at start, harmless with a dark matrix |
| D10 | GND | U7 A4 (5) → B4 (15) → HUB75 Pin 12 | D, held Low (no function on this panel) | 0 V | GND | same as D01 | 1 | E182. GPIO38 stays with the RGB LED of the board, nothing is taped over |
| D11 | U7 A5 (Pin 6) | GND | unused input | – | – | soldered | 1 | E is dropped: HUB75 pin 8 is GND (E90). Output B5 stays free |
| D12 | ESP32 GPIO42 | U6 A7 (8) → B7 (12) → HUB75 Pin 13 | CLK (clock) | 3.3 V → 5 V | GND | same as D01 | 1 | Fastest line. If the image shows errors, add 33 Ω in series at the output |
| D13 | ESP32 GPIO41 | U6 A8 (9) → B8 (11) → HUB75 Pin 14 | LAT (latch) | 3.3 V → 5 V | GND | same as D01 | 1 | |
| D14 | ESP32 GPIO40 | U7 A6 (7) → B6 (13) → HUB75 Pin 15 | OE (Low = matrix lit) | 3.3 V → 5 V | GND | same as D01 | 1 | R20 (10 kΩ) from U7 pin 7 to `+3V3`: dark without signal. **Build note:** plug in or pull the DevKitC only without power. If the 3.3 V are missing while the 5 V are present, R20 no longer holds OE High, and a row can light statically with the last loaded data. The same if the 3.3 V regulator of the DevKitC fails: R20 then hangs on a line near 0 V and even pulls OE down. Harmless for animals and plants, the panel can be damaged by lighting for a long time (1/64 scan). Accepted on purpose (E116). **Operating note:** if a row stays bright and nothing moves, briefly disconnect the device from power, open the enclosure, unplug X5, plug the device back in. This keeps the circulation pump running (E95), the matrix stays dark until it is repaired |
| D15 | HUB75 Pin 4, 8, 16 | GND | Ground of the signals | – | – | Ribbon cable, box header | 1 | Pin 8 is GND on the panel (measured 28.10.2026, E90) and is tied to GND on the main board as on the breadboard adapter |
| D16 | U7 A7, A8 (Pins 8, 9) | GND | unused inputs | – | – | soldered | 1 | Never leave CMOS inputs open. The corresponding outputs stay free |
| D17 | `+5V` | U6, U7 VCC (Pin 20) | Supply level shifters | 5 V | GND | soldered | 1 | GND to pin 10. C9, C10 (100 nF) each directly at pin 20/10 |
| D18 | `+5V` / GND | U6, U7 DIR (Pin 1) to `+5V`, OE̅ (Pin 19) to GND | Direction A → B, always on | 5 V | GND | soldered | 1 | |
| D19 | `+5V` distribution | F8 (2.5 A F) → X5 → matrix POWER1 (VCC, GND) | Matrix, up to 2 A (firmware caps at 1 A) | 5 V | GND | JST-XH 2-pin (E99). Panel cable: POWER1 plug on the panel, unterminated wires at the other end, a pre-crimped XH cable (AWG 22) soldered on there, heat-shrink tubing. From X5 to the `+5V` distribution wire 0.75 mm². **Minus of X5 as its own wire 0.75 mm² directly to U1 GND**, not over the traces of the main board (E86, step 4) | 1 | F8: a short circuit in the cable in the bridge disconnects only the matrix (E103). Directly from the buck, not via the DevKitC ([led_matrix](display_and_controls/led_matrix.md)). Identify the mating connector of POWER1 on the panel, a power cable is usually included |

### Parts D

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| U6, U7 | Level shifter | 74HCT245 (HCT, not HC) | DIP-20 in socket | 1 | E38 |
| – | IC socket | 20-pin | DIP | 1 | |
| C9, C10 | Decoupling capacitor | 100 nF / 50 V, ceramic | radial | 1 | |
| R20 | Pull-up OE | 10 kΩ | 0.25 W | 1 | |
| X4 | HUB75 connector | Breadboard: home-made adapter with the second box header. Main board: box header 2 × 8, straight, 2.54 mm (Würth 61201621621) | THT | 1 | E90 |
| W2 | Ribbon cable | 16-pin, two IDC sockets 2 × 8 | – | 1 | **Not** included with the panel (user, 30.10.2026), is ordered. For building in, make a new one of the right length if needed |
| X5 | Matrix power | JST-XH pin header 2-pin, straight, with mating connector | THT | 1 | E99. Cable with AWG 22 |

---

## E · HMI

**Encoder (E91, [encoder](display_and_controls/encoder.md)):** Values as in [encoder](display_and_controls/encoder.md). Pull-up 10 kΩ close to the cable entry, then 10 kΩ in series and 10 nF to GND directly at the ESP32 (time constant 0.1 ms). The E33 on its breakout board is used on the breadboard right away too (E117). Ordered is the variant VT6C2 with 32 detents at 16 PPR (E120): same pins and same circuit, only one detent is half a signal cycle (firmware implications). Only as a fallback, if it is not available, a KY-040 module (+ to `+3V3`, not to 5 V, E05): it has its own 10 kΩ pull-ups on CLK and DT, in parallel with R21/R22 this gives 5 kΩ, which does no harm.

**Piezo (E91, E85):** Q5 switches the piezo to ground. Because a piezo is electrically a capacitor, R30 discharges it in every pause, otherwise it would stay charged and get quiet. R29 sits **in the positive line to the piezo** (step 3 of the review): it limits the charging current at turn-on and at the same time the current to approx. 50 mA if the piezo cable has a short to GND. On the negative side such a short would bypass R29 and bring down the 5 V circuit via D1. D1 always sits in the 5 V path. In the 5 V variant it costs only 0.3 V, for the 12 V option it is then already there. The **12 V option** adds the 12 V **behind F1** via Q6 (before the main switch, so loud even with the main switch open). R31 and R29 together limit the current in case of a short in the piezo cable to approx. 60 mA, so that F1 and with it the whole 5 V circuit are not affected. Both therefore with 0.6 W. The ordered piezo PUI Audio AT-2440-TWT-R (E121) has 21 nF ± 30 %: R29 charges it in at most approx. 3 µs, R30 discharges it within half a period at 4 kHz (125 µs) to over 98 %.

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| E01 | X6 GND | GND | Ground encoder (C and one S) | – | – | Pin header 4-pin (GND, A, B, SW), cable to the breakout board | 2 | |
| E02 | Encoder A | X6 → GPIO10 via R24 (10 kΩ) | Quadrature A, active Low | 3.3 V | GND | Pin header | 2 | R21 (10 kΩ) at X6 → `+3V3`, C11 (10 nF) at GPIO10 → GND. Evaluation via PCNT |
| E03 | Encoder B | X6 → GPIO11 via R25 (10 kΩ) | Quadrature B, active Low | 3.3 V | GND | Pin header | 2 | R22, C12 as in E02 |
| E04 | Encoder push button | X6 → GPIO12 via R26 (10 kΩ) | Press, active Low | 3.3 V | GND | Pin header | 2 | R23, C13 as in E02. Trigger on the falling edge (E59) |
| E05 | `+3V3` | KY-040 “+” | fallback on the breadboard only | 3.3 V | GND | Breadboard | Option | Only if a KY-040 is used instead of the E33 (E117). The Elma E33 is passive and needs no supply (E68) |
| E06 | `+5V` | D1 anode, D1 cathode → R29 (100 Ω) → LS1 plus | Supply piezo, peaks up to approx. 50 mA | 5 V | GND | soldered, X24 pin header 2-pin to the piezo | 2 | R29 in the positive line, before X24: also limits a short in the piezo cable |
| E07 | LS1 minus | Q5 collector | Piezo current, peaks up to approx. 50 mA | 5 V | GND | soldered, X24 | 2 | R30 (1 kΩ) directly in parallel with the piezo (plus–minus), behind R29 |
| E08 | ESP32 GPIO17 | Q5 base via R27 (4.7 kΩ) | PWM, volume via the duty cycle | 3.3 V | GND | Pin header | 2 | R28 (100 kΩ) base → GND. Q5 emitter to GND |
| E09 | `+12V_F1` | R31 (100 Ω) → Q6 emitter, Q6 collector → R29 → LS1 plus | 12 V stage for alarms | 12 V | GND | soldered | Option | Q6 collector to D1 cathode, i.e. before R29. R33 (10 kΩ) Q6 base–emitter: off without signal. D1 blocks the way back into the 5 V circuit |
| E10 | Q7 collector | R32 (10 kΩ) → Q6 base | Drive for Q6 | 12 V | GND | soldered | Option | Q7 emitter to GND |
| E11 | MCP23017 GPA7 | Q7 base via R34 (10 kΩ) | 12 V stage on | 3.3 V | GND | soldered | Option | R35 (100 kΩ) base → GND |

### Parts E

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| – | Encoder fallback | KY-040 module (EC11) | Module | Option | Do not order, only if the E33 is not available (E117, [encoder](display_and_controls/encoder.md)) |
| – | Encoder | Elma E33-VT6C2-M45T (32 detents, 16 PPR, 1.5 Ncm) on a perfboard breakout board approx. 2 × 2 cm, pin header 4-pin right-angled | THT | 2 | E68, E120, also on the breadboard (E117) |
| X6 | Encoder connector | Pin header 1 × 4, 2.54 mm | THT | 2 | |
| R21–R26 | Pull-ups, series resistors | 10 kΩ | 0.25 W | 2 | |
| C11–C13 | Filter | 10 nF / 50 V, ceramic | radial | 2 | |
| LS1 | Piezo | PUI Audio AT-2440-TWT-R (passive, Ø 24 mm, 4 kHz, 21 nF) | THT | 2 | E12, E121. Plus marking on the housing to R29 |
| X24 | Piezo connector | Pin header 1 × 2 | THT | 2 | |
| Q5 | Piezo driver | BC547 | TO-92 | 2 | E85 |
| R27 | Base resistor | 4.7 kΩ | 0.25 W | 2 | |
| R28 | Base pull-down | 100 kΩ | 0.25 W | 2 | |
| R29 | Charging and short-circuit current | 100 Ω | 0.6 W | 2 | In the positive line (step 3, [15_review_protokoll](../archive/15_review_protokoll.md)) |
| R30 | Discharge resistor | 1 kΩ | 0.25 W | 2 | |
| D1 | Schottky diode | 1N5819 | DO-41 | 2 | E85 |
| Q6 | 12 V switch | BC557 | TO-92 | Option | E85, order with the rest |
| Q7 | Drive for Q6 | BC547 | TO-92 | Option | |
| R31 | Current limiting 12 V | 100 Ω | 0.6 W | Option | |
| R32, R33, R34 | | 10 kΩ | 0.25 W | Option | |
| R35 | Base pull-down | 100 kΩ | 0.25 W | Option | |

---

## F · Sensors

All sensors except the level sensors run on `+3V3`, so that their levels match the ESP32 and MCP23017 (E83). The level sensors need 5 V ([water_level](sensors/water_level.md)).

**Water level (E92):** The SEN0205 outputs High in water (above 4.6 V), Low in air (below 0.1 V), and can drive 12 mA. Instead of a voltage divider, a Schottky diode sits between sensor and input, the input has a pull-up to 3.3 V. Sensor Low pulls the input down to approx. 0.3 V via the diode (threshold 0.66 V), sensor High blocks the diode, then the pull-up supplies 3.3 V. **If the cable falls off, the device reads “wet”:** the ATO then does not pump, and the overfill protection trips. With a voltage divider it would have been the other way round: a target-level sensor that fell off would have reported “dry”, and the pump would have run (V62).

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| F01 | ESP32 GPIO13 | X7 → adapter DS18B20 no. 1 (D) | 1-Wire bus 1 | 3.3 V | GND | Pin header 3-pin (D, +, −), Gravity cable | 4 | Pull-up 4.7 kΩ sits on the adapter of the KIT0021, so the adapter goes to `+3V3` (not 5 V). Own pin per probe (E70) |
| F02 | ESP32 GPIO14 | X8 → adapter DS18B20 no. 2 (D) | 1-Wire bus 2 | 3.3 V | GND | same as F01 | 4 | The heat-sink sensor (F09) hangs on this bus in parallel ([hardware_design/overview](overview.md)) |
| F03 | `+3V3`, GND | X7, X8 (+, −) | Supply probes | 3.3 V | GND | same as F01 | 4 | 47 Ω in each supply (R69, R70): a wet probe cable then draws at most approx. 70 mA instead of overloading the 3.3 V regulator (E103) |
| F04 | `+3V3`, GND, SCL, SDA | X9 → RTC Adafruit 5188 (VIN, GND, SCL, SDA) | I²C, address 0x68 | 3.3 V | GND | Socket header, module plugged in | 2 | E119 (changes E84). On the second I²C bus (C07, C08, E108). Insert the CR1220. Leave the other pins of the module (32K, SQW, RST, BAT) open. The pull-ups of the module are on VIN, i.e. on 3.3 V (E83), their value is included when measuring for R73/R74 (C07). Read the pin order on the part, wire X9 accordingly. The STEMMA QT sockets stay free. The ON LED of the module lights as long as 3.3 V are present (invisible in the enclosure) |
| F05 | `+3V3`, GND, SCL, SDA | X10 → cable to the bridge → light sensor (VIN, GND, SCL, SDA) | I²C, address 0x10 | 3.3 V | GND | Pin header 4-pin (GND, `+3V3`, SDA, SCL as X11), cable approx. 40 cm | 2 | E93: Adafruit VEML7700 (4162). Pin 3Vo open. VIN via R72 (47 Ω, E103). Behind the enclosure wall, optically separated from the matrix ([hardware_design/overview](overview.md)). Longest I²C cable, therefore on the second bus (C07, C08, E100, E108): a short in the cable does not take down the MCP23017. Not in a bundle with the HUB75 cable, SDA twisted with GND and SCL with `+3V3`, never SDA with SCL (E147) |
| F06 | `+3V3`, GND, SDA, SCL | X11 → EZO-EC on isolated carrier board (VCC, GND, SDA/TX, SCL/RX) | I²C, address 0x64 | 3.3 V | GND | Pin header 4-pin (GND, `+3V3`, SDA, SCL as X10) | 5 | E69. On the second I²C bus (E108). The EZO comes in **UART mode** and must be switched to I²C once (command or jumper at power-up, instructions from Atlas). **Connect it to the bus only after switching:** in UART mode it transmits on the SDA line and disturbs the bus. Probe side galvanically isolated |
| F07 | `+5V`, GND | X12 → level sensor 1 (VCC, GND) | Supply, approx. 15–25 mA | 5 V | GND | Pin header 3-pin (OUT, VCC, GND), Gravity cable | 4 | Adapter board of the SEN0205 close to the main board, sensor cable 45 cm. VCC via R67 (47 Ω, 1 W): a short in the sensor cable gives at most approx. 0.1 A (E103). According to the manufacturer the sensor also works on 3.3 V, the voltage drop does no harm |
| F08 | `+5V`, GND | X13 → level sensor 2 (VCC, GND) | same as F07 | 5 V | GND | same as F07 | 4 | VCC via R68 (47 Ω) |
| F09 | Heat-sink sensor DS18B20 | Bus 2 (F02), parallel to no. 2 | 1-Wire | 3.3 V | GND | to the screw terminals of the adapter of F02 | 6 | Stage 3. Form factor open (TO-92 glued on or sleeve) |
| F10 | X12 OUT | D2 (BAT85, cathode to the sensor) → MCP23017 GPB0 | Level sensor 1, High = wet | 5 V → 3.3 V | GND | Pin header, soldered | 4 | R36 (10 kΩ) GPB0 → `+3V3`. Broken wire = wet (safe) |
| F11 | X13 OUT | D3 (BAT85) → MCP23017 GPB1 | Level sensor 2, High = wet | 5 V → 3.3 V | GND | same as F10 | 4 | R37 (10 kΩ) → `+3V3`. Broken wire = wet = alarm |
| F12 | X14 S | MCP23017 GPB2 | Leak, High = wet | 3.3 V | GND | Pin header 3-pin (S, +, −), cable to the backpack bottom | 4 | Internal pull-up of the MCP on (E79): broken wire = leak alarm. Precondition: the sensor pulls firmly to GND when dry. No schematic of the module could be found, so measure on the part ([open_questions](../project/open_questions.md)). **Criteria at GPB2 with the pull-up on:** dry below 0.66 V, wet (also with a single drop) above 2.64 V. According to Adafruit a “slightly biased transistor” drives the output, the voltage varies with the amount of water. If it is an emitter follower, it delivers at most approx. 2.6 V on 3.3 V, i.e. exactly at the limit (step 4) |
| F13 | `+3V3`, GND | X14 (+, −) | Supply leak sensor | 3.3 V | GND | same as F12 | 4 | Via R71 (47 Ω, E103), the sensor sits at the wettest spot. If only the supply drops out, it stays silent (E79), test with a wet finger |

### Parts F

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| – | Temperature probe (2×) | DFRobot KIT0021 (DS18B20 with adapter) | Kit | 4 | E70 |
| – | Heat-sink sensor | DS18B20 | TO-92 or sleeve | 6 | |
| X7, X8 | Probe connector | Pin header 1 × 3 | THT | 4 | |
| U8 | RTC | Adafruit DS3231 Precision RTC, STEMMA QT (5188), with CR1220 | Module | 2 | E119. Replacement: Adafruit 3013 (same chip, same pins) |
| X9 | RTC slot | Socket header matching the module | THT | 2 | |
| U9 | Light sensor | Adafruit VEML7700 Lux Sensor (4162) | Module | 2 | E93 |
| X10 | Light sensor connector | Pin header 1 × 4 and 4-core cable approx. 40 cm | THT | 2 | |
| U10 | Conductivity | Atlas Mini Conductivity K 1.0 Kit | Kit | 5 | E69 |
| X11 | EZO connector | Pin header 1 × 4 | THT | 5 | |
| – | Level sensor (2×) | DFRobot SEN0205 | Kit | 4 | |
| X12, X13 | Level sensor connector | Pin header 1 × 3 | THT | 4 | |
| D2, D3 | Schottky diode | BAT85 (replacement BAT43) | DO-35 | 4 | E92 |
| R36, R37 | Pull-up level sensor | 10 kΩ | 0.25 W | 4 | |
| – | Leak sensor | Adafruit Simple Water Detection Sensor (4965). According to Adafruit the sensor has a 3-pin pin header 2.54 mm (−, +, S), no JST PH. Plus a female–female cable 3-pin (step 4, check when unpacking) | Module | 4 | E79 |
| X14 | Leak connector | Pin header 1 × 3 | THT | 4 | |
| R67, R68 | Current limiting level sensor | 47 Ω | 1 W, metal film | 4 | E103. Withstands a short in the cable permanently (0.53 W) |
| R69, R70 | Current limiting temperature probe | 47 Ω | 0.6 W | 4 | E103. 0.6 W instead of 0.25 W: a short dissipates 0.23 W |
| R71 | Current limiting leak sensor | 47 Ω | 0.6 W | 4 | E103 |
| R72 | Current limiting light sensor | 47 Ω | 0.6 W | 2 | E103 |

---

## G · Loads

Every load behind the main switch has **two switches in series**: Q1 and its own (E6). The connections from the fuses to the loads have the cross-section that matches the fuse ([power_supply](power_supply.md)): up to 5 A 0.5–0.75 mm², 10 A 1.5 mm².

**D4184 modules (E94):** Two designs are sold under this name: one with two MOSFETs in parallel that are driven directly from the input (for 3.3–20 V input, the one meant in the concept), and one with an optocoupler that generates the gate voltage from the load voltage and works only from approx. 6 V load voltage. **The first one is meant.** Whether it has a pull-down on the gate could not be clarified for certain before ordering. **According to the product photo of the ordered listing** ([order list](procurement/order_list.md), section 2, [15_review_protokoll](../archive/15_review_protokoll.md), “Funde aus der Bestellung”) the module carries a 10 kΩ resistor (R1, marking 103, probably the pull-down on the gate) and a status LED with 1.2 kΩ (R2, marking 122, probably at the input). With the LED every input draws up to approx. 2 mA (allowed at the MCP23017: 25 mA), at M3 (without its own pull-down, pull-up R40, E95) TRIG then sees approx. 3.4–3.8 V instead of 5 V, above the 3 V limit from [open_questions](../project/open_questions.md). Measure on the part ([open_questions](../project/open_questions.md): resistance TRIG–GND, voltage at TRIG). Every module except M3 still gets its own **10 kΩ pull-down directly at its input terminal** (TRIG–GND). It keeps the input Low even if the control cable falls off. If the module already has one, the second does no harm. Connection of the modules: VIN+/VIN− to the supply, OUT+/OUT− to the load. **Single-core control line (E122):** Only TRIG (the control input, often labeled “PWM”) gets a core from the MCP23017 or ESP32. The GND terminal of the control input carries only the pull-down (at M3 it stays free) and is **not** connected to the signal ground: GND of the input and VIN− are connected on the module, a second core would be a second return path for the load current (AA-02 in [15_review_protokoll](../archive/15_review_protokoll.md)). The signal refers to the signal ground via the star point. For a test outside the device connect VIN− to GND of the ESP32.

**Circulation pump (E95):** Here the safe state is “on” (E58). A pull-up of 1 kΩ to **5 V** keeps the input of the D4184 High, Q8 pulls it down to switch off. The MCP23017 controls Q8: High = pump off. Without a signal (start, reset of the MCP, control cable fallen off, **failed 3.3 V regulator**) the pump runs as long as 5 V is present. With a pull-up to 3.3 V it would stop if the 3.3 V regulator failed (V63). The 5 V also provide enough gate voltage, even if the module has its own pull-down. No additional pull-down on this module.

**Dosing pumps high side (E96):** The DFR0523 have a signal line to the ESP32 and ground on the same connector. A D4184 on the ground side would have cut off their ground, then the current looks for a way over the servo line into the ESP32 (the same problem as with the main switch, [watchdog_main_switch](watchdog_main_switch.md), V64). So each pump is switched by a P-channel MOSFET in the positive line, the same type as the main switch. Ground always stays connected. Q10 or Q12 pulls the gate down via 1 kΩ, the gate is then at approx. −5.5 V (the datasheet value applies from −4.5 V). Without a signal, R43 or R49 holds the gate at source: off. The servo line has 1 kΩ in series (limits the current in case it is High while the pump is off) and 100 kΩ to GND (G23). **One switch per pump**, not a common one via the EN input of the pump buck: otherwise a faulty fertilizer pump would run along with every refill (V67). EN of U12 stays open, the converter runs as long as the main switch is on.

| No. | From | To | Signal / current | Voltage | Relative to | Wiring | Prio | Remarks |
|---|---|---|---|---|---|---|---|---|
| G01 | F6 output | M1 VIN+ | `+12V_F6`, approx. 0.45 A | 12 V | GND | Wire 0.5 mm², screw terminal of the module | 2 | |
| G02 | M1 OUT+ | X15 center (plus) | CO2 valve plus, approx. 0.45 A | 12 V | GND | Wire 0.5 mm² | 2 | Center = plus as on the original power supply (measure the polarity when unpacking, [co2](actuators/co2.md)) |
| G03 | MCP23017 GPA0 | M1 TRIG | CO2 open, High = open | 3.3 V | GND | Pin header, **one core** to the module (E122) | 2 | R38 (10 kΩ) TRIG–GND at the module terminal. Safe state: closed |
| G04 | X15 sleeve (minus) | M1 OUT− | `CO2−`, switched, approx. 0.45 A | 12 V | switched | Wire 0.5 mm² | 2 | X15 made of plastic, sleeve nowhere at GND. Label “CO2” (E80) |
| G05 | M1 VIN− | Power ground | Return, approx. 0.45 A | – | – | Wire 0.5 mm² | 2 | |
| G06 | D4 cathode to X15 center, anode to X15 sleeve | | Flyback | 12 V | – | soldered directly to the socket | 2 | 1N4007, cathode to plus (E84) |
| G07 | F4 output → U13 VIN+, U13 VIN− | M2 VIN+ | `+12V_F4`, up to 2.2 A | 12 V | GND | Wire 0.75 mm², screw terminals of the module | 3 | U13 measures the current of the fogger (E109) |
| G08 | M2 OUT+ | U11 VIN | Boost input, up to 2.2 A | 12 V | `FOG_GND` | Wire 0.75 mm² | 3 | The input is switched, ENABLE stays open (E73) |
| G09 | MCP23017 GPA1 | M2 TRIG | Fogger on, High = on | 3.3 V | GND | Pin header, one core (E122) | 3 | R39 (10 kΩ) TRIG–GND at the module terminal. Behind the main switch (E46) |
| G10 | U11 GND | M2 OUT− | `FOG_GND`, switched, up to 2.2 A | 12 V | switched | Wire 0.75 mm² | 3 | Input and output ground of the boost are the same: the whole boost and the Mistflow hang on the switched ground. Mount the boost insulated |
| G11 | M2 VIN− | Power ground | Return, up to 2.2 A | – | – | Wire 0.75 mm² | 3 | |
| G12 | U11 VOUT | X16 center (plus) | `+24V_FOG`, up to 1 A | 24 V | `FOG_GND` | Wire 0.5 mm² | 3 | Mistflow center plus ([fogger](actuators/fogger.md)) |
| G13 | X16 sleeve | U11 GND | `FOG_GND`, up to 1 A | – | switched | Wire 0.5 mm² | 3 | X16 made of plastic. Label “FOG 24 V” (E80) |
| G14 | `+5V` | F7 (1 A F) → U14 VIN+, U14 VIN− → M3 VIN+ | Circulation pump, up to 0.6 A | 5 V | GND | Wire 0.5 mm², screw terminals of the module | 3 | U14 measures the current of the pump (E109). Before the main switch (E58). F7: a short in the pump cable (in the water) disconnects only the pump. The device may restart once, after that ESP32 and alarm keep running without the pump (E103). **Check on the breadboard:** switch the pump on and off approx. 50 times with F7 inserted. Nobody knows the inrush current of the circulation pump ([circulation_pump](actuators/circulation_pump.md)), and repeated current surges can make a fast-acting fuse blow over time (step 4). U14 would report that |
| G15 | MCP23017 GPA2 | Q8 base via R41 (10 kΩ) | Pump **off**, High = off | 3.3 V | GND | Pin header | 3 | R42 (100 kΩ) base → GND: without signal the pump runs. Q8 emitter to GND |
| G16 | Q8 collector | M3 TRIG | Gate drive | 5 V | GND | one core to the module (E122) | 3 | R40 (1 kΩ) TRIG → `+5V` at the module terminal. **No** pull-down on this module |
| G17 | M3 OUT+ | X17 plus | Pump plus, up to 0.6 A | 5 V | GND | Wire 0.5 mm² | 3 | |
| G18 | X17 minus | M3 OUT− | `CIRC−`, switched, up to 0.6 A | 5 V | switched | Wire 0.5 mm² | 3 | E95: cut off the USB plug of the pump, run the cable through the cable gland, then solder on a JST-XH plug (pre-crimped cable, E99). Measure and mark the polarity first. The plastic plug cannot bypass the switch, a metal housing could have |
| G19 | M3 VIN− | GND at the 5 V buck | Return, up to 0.6 A | – | – | Wire 0.5 mm² | 3 | |
| G20 | F5 output | U12 VIN; U12 GND to power ground; U12 VOUT to `+6V_P` | Pump buck, 12 V side up to 2 A | 12 V → 6 V | GND | Wire 0.75 mm², both VOUT pins | 4 | C14 (1000 µF / 16 V) at `+6V_P` against dips at start-up ([dosing_pumps](actuators/dosing_pumps.md)). Ground permanently connected |
| G21 | MCP23017 GPB4 | Q10 base via R45 (10 kΩ) | ATO pump power on, High = on | 3.3 V | GND | soldered | 4 | E108. R46 (100 kΩ) base → GND: off after a reset of the MCP23017. Q10 emitter to GND |
| G22 | Q10 collector | R44 (1 kΩ) → Q9 gate | Gate drive | 6 V | `+6V_P` | soldered | 4 | R43 (10 kΩ) Q9 gate–source: off without signal |
| G23 | ESP32 GPIO6 | R47 (1 kΩ) → X18 Pin D | Servo signal ATO | 3.3 V | GND | Pin header 3-pin (D, +, −), adapter cable of the pump | 4 | R48 (100 kΩ) X18-D → GND. 100 instead of 10 kΩ: together with R47 this gives 3.27 V instead of 3.0 V. Does the pump reliably detect 3.3 V? Check ([open_questions](../project/open_questions.md)) |
| G24 | `+6V_P` | Q9 source (Pin 3) | Supply ATO pump, up to 1.8 A (peak 2.5 A) | 6 V | GND | Wire 0.5 mm² | 4 | |
| G25 | Q9 drain (Pin 2) | X18 Pin + | ATO pump, up to 1.8 A (peak 2.5 A) | 6 V | GND | Wire 0.5 mm² | 4 | The tab of Q9 is at drain, do not let it touch anything |
| G26 | X18 Pin − | U12 GND (power ground) | Ground of the pump, **permanent**, return current up to 1.8 A (start-up 2.5 A) | – | – | Wire 0.75 mm² from the solder pad of the pin header X18 directly to U12 GND | 4 | Not over the signal ground of the main board: the motor current is pulsed and would disturb I²C and probes (E86, step 4). The servo line refers to the same ground |
| G27 | MCP23017 GPB5 | Q12 base via R51 (10 kΩ) | Fertilizer pump power on, High = on | 3.3 V | GND | soldered | 4 | E108. R52 (100 kΩ) base → GND |
| G28 | Q12 collector | R50 (1 kΩ) → Q11 gate | Gate drive | 6 V | `+6V_P` | soldered | 4 | R49 (10 kΩ) Q11 gate–source |
| G29 | ESP32 GPIO7 | R53 (1 kΩ) → X19 Pin D | Servo signal fertilizer | 3.3 V | GND | same as G23 | 4 | R54 (100 kΩ) X19-D → GND |
| G30 | `+6V_P` | Q11 source | Supply fertilizer pump, up to 1.8 A | 6 V | GND | Wire 0.5 mm² | 4 | |
| G31 | Q11 drain | X19 Pin + | Fertilizer pump, up to 1.8 A | 6 V | GND | Wire 0.5 mm² | 4 | |
| G32 | X19 Pin − | U12 GND (power ground) | Ground, permanent, return current up to 1.8 A | – | – | same as G26 | 4 | same as G26 |
| G33 | ESP32 GPIO21 | M4 TRIG | Heater on, High = on | 3.3 V | GND | Pin header, one core (E122) | 6 | R55 (10 kΩ) TRIG–GND at the module terminal. One gate for both heaters (E97) |
| G34 | F3 output → M4 VIN+, M4 OUT+ | X20 center, X21 center | Heater plus, together up to 3.3 A | 12 V | GND | Wire 0.75 mm² | 6 | Stage 2 |
| G35 | X20 sleeve, X21 sleeve | M4 OUT− | `HEATER−`, switched, together up to 3.3 A | 12 V | switched | Wire 0.75 mm² | 6 | X20, X21 made of plastic, size matching the plug of the Nissō (still open, [heating](actuators/heating.md)). Label “HEATER” (E80) |
| G36 | M4 VIN− | Power ground | Return, up to 3.3 A | – | – | Wire 0.75 mm² | 6 | |
| G37 | MCP23017 GPA3 | M5 TRIG (stage 3), later M6 RPWM (stage 4) | Peltier cool, High = on | 3.3 V | GND | Pin header, one core to M5 (E122) | 6 | R56 (10 kΩ) at M5, in stage 4 R57 (10 kΩ) at M6. Whether 3.3 V at the gate are enough for 6.5 A is open ([open_questions](../project/open_questions.md)) |
| G38 | F2 output → M5 VIN+, M5 OUT+ | X22 plus → Peltier | `+12V_F2`, 6.5 A | 12 V | GND | Wire 1.5 mm², screw terminal 2-pin 5.08 mm | 6 | Stage 3. A thermal switch of the original stays in series ([cooling](actuators/cooling.md)) |
| G39 | MCP23017 GPA4 | M6 LPWM | Peltier heat (stage 4) | 3.3 V | GND | Pin header, cable | 6 | R58 (10 kΩ) at M6 → GND |
| G40 | MCP23017 GPA5 | M6 R_EN and L_EN (bridged) | Enable H-bridge (stage 4) | 3.3 V | GND | Pin header, cable | 6 | R59 (10 kΩ) at M6 → GND. M6 needs 5 V signals, adaptation open (E83, [open_questions](../project/open_questions.md)) |
| G41 | ESP32 GPIO1 | Q13 base via R60 (10 kΩ); Q13 collector → X23 Pin 4 | Fan PWM, 25 kHz, **inverted** | 3.3 V | GND | Pin header, fan connector | 6 | E98. R61 (100 kΩ) base → GND. The fan pulls pin 4 internally to 3.3 or 5 V, Q13 only pulls it down (open collector) |
| G42 | X23 Pin 3 | ESP32 GPIO39 | Tach, 2 pulses per revolution | 3.3 V | GND | Fan connector | 6 | R62 (4.7 kΩ) → `+3V3`, C15 (100 nF) → GND. Open collector in the fan, at most 5 mA |
| G43 | X22 minus | M5 OUT− | `PELT−`, switched, 6.5 A | 12 V | switched | Wire 1.5 mm² | 6 | Stage 3 |
| G44 | M5 VIN− | Power ground | Return, 6.5 A | – | – | Wire 1.5 mm² | 6 | |
| G45 | `+12V_F2`, power ground | M6 B+, B−; M6 M+/M− → X22 | H-bridge replaces M5 (stage 4), 6.5 A | 12 V | GND | Wire 1.5 mm², screw terminals | 6 | The Peltier then sits between M+ and M−, no switched negative any more. R_IS, L_IS open |
| G46 | `+5V`, GND | M6 VCC, GND | Logic of the H-bridge | 5 V | GND | Pin header | 6 | Stage 4 |
| G47 | `+12V_F2`, power ground | X23 Pin 2 (+12 V), Pin 1 (GND) | Fan, approx. 0.15 A | 12 V | GND | Wire 0.5 mm², fan connector 4-pin | 6 | E98: **Ground permanently to GND, never to `PELT−`**: otherwise the current of the fan would flow over PWM and tach line into the ESP32 when the Peltier is off. Does not run at 0 % PWM ([Noctua](https://www.noctua.at/en/support/faqs/microcontroller-guide-pwm-setup-and-rpm-monitoring)) |
| G48 | `CO2−` (X15 sleeve) | R65 (27 kΩ) → MCP23017 GPA6 | Feedback CO2 switch: High = valve unpowered | 12 V → 3.3 V | GND | soldered | 2 | E102. R66 (10 kΩ) GPA6 → GND, C17 (100 nF) GPA6 → GND. With the main switch on: valve closed → High, valve open → Low. Low although it should be closed: M1 shorted, valve cable off or coil open, F6 blown. The firmware cannot tell the three cases apart → alarm, main switch off (during the CO2 period only at its end, E110). The check always runs, also with the CO2 function switched off (E102). With the main switch off always Low. The divider connects `CO2−` to GND via 37 kΩ, that is 0.3 mA, the valve stays closed |
| G49 | `+3V3`, GND | U13 VCC, GND; U14 VCC, GND | Supply current sensors | 3.3 V | GND | Pin header | 3 | E109. SDA and SCL on the second I²C bus (C07, C08). U13 address 0x40, U14 0x41 (solder jumper A0). No 47 Ω needed, both modules sit inside the enclosure |

### Parts G

| Ref. | Part | Value / type | Form factor | Prio | Note |
|---|---|---|---|---|---|
| M1 | Switch CO2 | D4184 module (two MOSFETs, no optocoupler) | Module | 2 | E94 |
| M2 | Switch fogger | D4184 module | Module | 3 | |
| M3 | Switch circulation pump | D4184 module | Module | 3 | E95 |
| M4 | Switch heater | D4184 module | Module | 6 | E97 |
| M5 | Switch Peltier (stage 3) | D4184 module | Module | 6 | E97 |
| M6 | H-bridge (stage 4) | BTS7960 module | Module | 6 | replaces M5 |
| R38, R39, R55, R56 | Pull-down at the module terminal | 10 kΩ | 0.25 W | 2, 3, 6, 6 | E94 |
| R57, R58, R59 | Pull-down H-bridge | 10 kΩ | 0.25 W | 6 | |
| R40 | Pull-up circulation pump | 1 kΩ | 0.25 W | 3 | E95 |
| Q8 | Cut-off circulation pump | BC547 | TO-92 | 3 | |
| R41 | Base resistor | 10 kΩ | 0.25 W | 3 | |
| R42 | Base pull-down | 100 kΩ | 0.25 W | 3 | |
| D4 | Flyback diode | 1N4007 | DO-41 | 2 | E84 |
| X15, X16 | Output socket CO2, fogger | Panel-mount socket barrel connector 5.5 × 2.1 mm, plastic: Switchcraft 721A | Enclosure wall | 2, 3 | E80 |
| X20, X21 | Output socket heater | Panel-mount socket barrel connector, plastic, size per the Nissō | Enclosure wall | 6 | |
| U11 | Boost 12 → 24 V | Pololu U3V50F24 | Module | 3 | E73 |
| X17 | Circulation pump | JST-XH pin header 2-pin, straight, with mating connector | THT | 3 | E95, E99 |
| U12 | Buck 12 → 6 V | Pololu D36V50F6 | Module | 4 | |
| C14 | Electrolytic capacitor pumps | 1000 µF / 16 V, 105 °C | radial | 4 | |
| Q9, Q11 | Pump switch | Vishay SUP53P06-20-E3 (25 mΩ at −4.5 V) | TO-220 | 4 | E96, E112, same type as Q1. At 1.8 A a few mW |
| Q10, Q12 | Driver | BC547 | TO-92 | 4 | |
| R43, R49 | Gate–source | 10 kΩ | 0.25 W | 4 | |
| R44, R50 | Gate resistor | 1 kΩ | 0.25 W | 4 | |
| R45, R51 | Base resistor | 10 kΩ | 0.25 W | 4 | |
| R46, R52 | Base pull-down | 100 kΩ | 0.25 W | 4 | |
| R47, R53 | Series resistor servo | 1 kΩ | 0.25 W | 4 | |
| R48, R54 | Pull-down servo | 100 kΩ | 0.25 W | 4 | Step 3 of the review, value explained in G23 |
| X18, X19 | Pump connector | Pin header 1 × 3 | THT | 4 | for the supplied adapter cable |
| X22 | Peltier | Screw terminal 2-pin, 5.08 mm | THT | 6 | 1.5 mm² |
| X23 | Fan | Fan pin header 4-pin with guide (PC standard, 2.54 mm) | THT | 6 | E98 |
| Q13 | Fan PWM | BC547 | TO-92 | 6 | |
| R60 | Base resistor | 10 kΩ | 0.25 W | 6 | |
| R61 | Base pull-down | 100 kΩ | 0.25 W | 6 | |
| R62 | Pull-up tach | 4.7 kΩ | 0.25 W | 6 | |
| C15 | Filter tach | 100 nF / 50 V, ceramic | radial | 6 | |
| R65 | Divider CO2 feedback, top | 27 kΩ | 0.25 W | 2 | E102 |
| R66 | Divider CO2 feedback, bottom | 10 kΩ | 0.25 W | 2 | |
| C17 | Filter CO2 feedback | 100 nF / 50 V, ceramic | radial | 2 | |
| U13, U14 | Current sensor fogger, circulation pump | Adafruit INA219 (904), shunt 0.1 Ω, up to 3.2 A and 26 V, I²C | Module | 3 | E109, E115 (overcurrent at the fogger switches off, protects the shunt). In the positive line behind F4 or F7. Also measures the bus voltage at VIN− against GND (datasheet): U13 sees `+12V_SW` behind F4, also with the fogger switched off. U14 with address 0x41 (close the solder jumper A0). **Pin header (E123):** VIN+ and VIN− are also on the pin header, directly next to SDA (order VCC, GND, SCL, SDA, VIN−, VIN+, read off on the board by the user, 09.11.2026). Watch for solder bridges when soldering it in, before switching on for the first time measure continuity of VIN+/VIN− against SDA, SCL and VCC. Load current only over the screw terminal |

---

## Connectors (E99)

First build and test with the supplied cables (Dupont sockets on pin headers), then convert the cables that permanently leave the main board to **JST-XH**. Nothing is cut off bought parts: parts with their own socket get their own cable, the original stays. The conversion is listed as a task in [open_questions](../project/open_questions.md).

| Connector | Poles | To | Initial assembly | Final assembly |
|---|---|---|---|---|
| X5 | 2 | Matrix power | JST-XH | JST-XH (cable AWG 22) |
| X17 | 2 | Circulation pump | JST-XH | JST-XH |
| X24 | 2 | Piezo | Pin header | JST-XH |
| X7, X8 | 3 | Temperature probe (adapter KIT0021) | Gravity cable on pin header | own cable PH2.0 → XH |
| X12, X13 | 3 | Level sensor (adapter SEN0205) | Gravity cable on pin header | own cable PH2.0 → XH |
| X18, X19 | 3 | Dosing pumps DFR0523 | Gravity cable on pin header | own cable PH2.0 → XH |
| X14 | 3 | Leak sensor Adafruit 4965 | Female–female cable (Dupont) on both pin headers | own cable: Dupont socket at the sensor, XH at the main board |
| X6 | 4 | Encoder (breakout board) | Pin header | JST-XH, also at the breakout board |
| X10 | 4 | Light sensor | Pin header | JST-XH |
| X11 | 4 | EZO-EC | Pin header | JST-XH, if the carrier board is connected via a cable |

**Pin order, so that a swapped plug breaks nothing** (step 3 of the review): In the initial assembly loose Dupont sockets are plugged in, which can be twisted or put on the wrong connector.

- **3-pin:** always signal, plus, minus as on the Gravity cables, i.e. plus in the middle. Plugged in twisted, only signal and GND are swapped, never the supply and GND.
- **4-pin:** GND on pin 1. X10 and X11 with the same pin order (GND, `+3V3`, SDA, SCL): both are on the second I²C bus, swapping them does no harm.
- **2-pin JST-XH (X5, X17, X24):** XH cannot be plugged in with reversed polarity, but the three connectors can be mixed up with each other. Label them on the main board. The pump cable (X17) comes through the cable gland and is routed separately from the other cables.

For the order list: XH pin headers and pre-crimped XH cables (2-, 3- and 4-pin, black if possible), plus pre-crimped PH2.0 cables 3-pin for the DFRobot parts. The Adafruit 4965 has a pin header, there a 3-pin Dupont socket for the final assembly (step 4). XH (2.50 mm) fits up to 4 poles into the 2.54 mm perfboard without further ado. Not affected: power over screw terminals (E49), barrel connectors on the enclosure (E80), power supply (E81), HUB75 (E90), fan (E98) and modules that plug directly onto the main board.

## Current budget

The currents of the branches and the scenarios are in [power_supply](power_supply.md) (section “Current demand”). In short: in the worst case approx. 12.7 A at the power supply (15 A), of which at most approx. 11.2 A through the main switch.

## Firmware implications

What the circuit requires from the firmware. The rules from [control](../software_design/firmware/control.md) apply in addition.

- **Set up the MCP23017 again after every start.** A software restart of the ESP32 (update, brownout) does not reset the MCP23017 (C06), its outputs then still hold the old value. So at start, first write the output values (all loads off, circulation pump on), then the directions. Outputs: GPA0–GPA5, GPA7, GPB4, GPB5, GPB7, start value Low (GPA2 Low = circulation pump on). INTA is not used (C05), IOCON stays at its default. Internal pull-up on GPB2 (leak), also on GPB0 and GPB1, always, also once the level sensors with R36/R37 are built (reserve, E148): without the sensors they read “wet”, and the ATO does not pump. **No internal pull-up on GPB3** (B09), GPB6 (B20) and GPA6 (G48), there are dividers or pull-downs there.
- **Switch off missing hardware:** In the configuration, switch off functions whose parts are not built yet (e.g. leak and level before Prio 4). Otherwise the pull-up constantly reports “wet” or a leak.
- **Inverted logic:** GPA2 High = circulation pump **off** (G15). Output the fan PWM inverted, 25 kHz (G41).
- **Dosing pumps:** Send the servo signal only while the pump switch is on (GPB4 or GPB5 High, E108), and only in the forward and stop range (≤ 1600 µs, [control](../software_design/firmware/control.md)).
- **Order (E114):** Heartbeat to the watchdog (GPIO16) and OTA update over Wi-Fi with rollback (E111) are among the first functions of the firmware. Until then flashing is done over USB, and for that the ATtiny has to come out of its socket every time. After that, updates run only over Wi-Fi, the enclosure stays closed. After **every** restart, not only after an update, the firmware must send heartbeats again within approx. 3 s (E111), otherwise the restart counts towards the lockout (E45). So start the control loop and the heartbeat before Wi-Fi and Matter.
- **Console over USB:** GPIO43 is matrix R1. The output of the firmware runs over native USB (in ESP-IDF “USB Serial/JTAG”), not over UART0. Only the bootloader still writes briefly to GPIO43 at start, which is harmless.
- **Encoder (E120):** 32 detents at 16 PPR, one detent is half a signal cycle: one step is **2 counted edges**. At rest, A and B alternate between both open and both closed.
- **Matrix:** Enable OE only when the DMA stream is running. Cap the brightness sum at approx. 1 A. The drive as determined on the module (32 clocks per row via R1, G1, B1, red and blue swapped, rows via the shift register on A, B, C, clear it at start) is in [led_matrix](display_and_controls/led_matrix.md#as-determined-on-the-module).
- **Main switch:** After the enable, Q1 needs approx. 3 ms until “on”, after the enable is removed approx. 45 ms until “off” (B, E87). After the enable, switch on loads only once Q1 is on. GPIO15 only as a simple output, never PWM. From Prio 3 on, watch the bus voltage of U13 (`+12V_SW` behind F4): Q1 half on, feedback faulty or F4 blown, table and reactions in [watchdog_main_switch](watchdog_main_switch.md#watching-the-main-switch-during-operation-e140-e144) (E140, E144). GPB6 is only a diagnosis, never a condition for switching on. The ESP32 opens the main switch itself only in the cases of E151.
- **Self-test of the main switch** at every start, in five steps via the feedback at GPB6 ([failure analysis](failure_analysis.md), MA3, E101). Steps 1 and 2 only if GPB3 shows that the watchdog does not enable yet, otherwise skip them and write the log entry “Self-test incomplete”, without a notice in the app (E142). The full self-test in the component test writes a note in the NVS, holds back the heartbeats for longer than 30 s and checks after the restart whether the note is still there (reset via Q4, E143). If a step fails: alarm, **operation continues** (E110). A missing layer of protection is not yet a danger, disabled loads would be (fogger, heater). If the main switch does not turn on at all, the loads do not run anyway.
- **I²C error at the MCP23017** ([failure analysis](failure_analysis.md), MA1): Repeat a read error once immediately. If it is confirmed: main switch off, disable ATO and fertilizer, alarm. Then free the bus (nine clocks on SCL) and initialize again. If that fails, or the bus fails more often than three times per hour: note the reason in flash and deliberately stop sending heartbeats, so that the watchdog resets ESP32 and MCP23017 (after approx. 30 s, E111). If the bus stays dead after that: the main switch stays off, alarm, no degraded mode (V68, E104). Send heartbeats only from a loop cycle that has completed its mandatory readings.
- **I²C error on the second bus** (E147): free it the same way (nine clocks on SCL, initialize again) and count the errors, alarm (E109). No main switch off and no reset via the watchdog: no output that switches a load hangs on it.
- **Read back the outputs of the MCP23017** (MA6): In every loop cycle compare the pin state (register GPIO) with the target value (OLAT) and check the configuration (IODIR, IOCON). Deviation: main switch off, alarm, set up the MCP again.
- **CO2 feedback** (MA4, E102, E110): With the main switch on, GPA6 must be High while the valve should be closed, and Low while it is open. **The check always runs**, no matter whether the CO2 function is on or off or maintenance is running (the valve cable stays plugged in when changing the cylinder, E102). If it does not match: alarm, CO2 stays off until the user clears it, the check keeps running. If the feedback shows “energized” although the valve should be closed, the main switch goes off immediately (open CO2 at night is dangerous). Exception: during the period in which CO2 should run anyway, it stays on so that fogger and heater keep running, and goes off at its end if the feedback still shows “energized” then (E110). Low has three causes the firmware cannot tell apart (G48).
- **Fan off after its run-on** (E106, from stage 3): If the Peltier is off, the fan does not keep running after its run-on, even if the heat sink is warm. If the heat sink then gets hotter than approx. 50 °C, the Peltier is running unintentionally: main switch off, alarm.
- **Valid time** (MA7): The time of the DS3231 is valid only if its oscillator-stop flag is not set, or if the time comes from the network. Without a valid time the day only starts on a real signal, never via the fallback time.
- **Switching pumps off:** first the servo to stop, then the switch off.
- **Leak** (E79, E110): The signal at GPB2 counts only after approx. 3 s of a stable signal (E150). It stops the ATO and fertilizer pump, alarm. They start again only after “Re-enable” on the device or in the web app, not by themselves when the sensor is dry (E157). The fogger keeps running: it pumps no water, and a false alarm would otherwise dry out the plants. The alarm page offers “Stop fogger” in case the water comes from the fog (E110). After that the fogger stays off until the user switches it on again on the alarm page or in the web app, the alarm stays open (E156).
- **Current measurement fogger and circulation pump** (U13, U14, E109): Read the current in every loop cycle. The firmware learns the usual current in the first days. Alarm if clearly too little flows with the load on (load stopped, fuse, cable off, converter) or clearly too much (motor blocked), and if current flows with the load off (switch stuck, or a leakage path through the water: threshold a few mA at U13, at U14 in maintenance, E149). The fogger has current only while the main switch is on. If an INA219 does not answer, that is an alarm in itself. The measurement switches nothing off, it only reports. **Exception (E115):** If U13 shows more than approx. 3 A for longer than approx. 5 s, fogger off (GPA1 Low) and alarm, back on only via the alarm page. Above approx. 3.2 A the INA219 shows only its maximum value or sets the overflow bit: **a reading at full scale counts as overcurrent**, not as a nonsense value of a defective module. Exactly then the current is highest, because if the output voltage of U11 drops below 12 V, it flows past its 5 A limit (E115).
- **Watchdog** (E111): Missing means approx. **3 s** without heartbeat (start value). **In normal operation this must never happen:** write and erase memory in small pieces, Wi-Fi and memory do not block the control. If the heartbeat stops, the watchdog removes the enable **immediately**, but resets the ESP32 via EN only after **approx. 30 s** without heartbeat. If the heartbeats return before that, it enables again, without a restart. Every outage counts towards the lockout after 5 interventions within 24 h (E45, E169). The heartbeat is a pulse of approx. 5 ms every approx. 250 ms, the ATtiny counts only pulses of 2–20 ms with at least 100 ms spacing (E169). The firmware must therefore expect that the main switch was off in between: read the feedback at GPB6, switch loads back on only after the new enable, report the incident. The RTC clock stays internal (`CONFIG_RTC_CLK_SRC_INT_RC`, the default), so GPIO15/16 never oscillate as crystal pins (E145).
- **Crash and failed starts** (E146, E141): On a panic halt instead of restarting (`CONFIG_ESP_SYSTEM_PANIC_PRINT_HALT`), the task watchdog triggers a panic (`CONFIG_ESP_TASK_WDT_PANIC`), core dump into the flash (`CONFIG_ESP_COREDUMP_ENABLE_TO_FLASH`), so that the ATtiny counts every crash. A brownout does not halt, the chip is reset after it (ESP-IDF documentation). Without the ATtiny (flashing over USB, E114) a crashed ESP32 stays halted until its reset button is pressed. Before the enable of the main switch and before the first switch-on of each load after a start, note “enable in progress” with the name of this element in the NVS, delete it after approx. 2 s. Switch these first loads on one after the other. A start with the note still present is a failed start of this element; after 3 in a row for the same element exactly this one stays locked out with an alarm that names it, the main switch only if the note names it (E141, E53). A start with the reset reason brownout (`ESP_RST_BROWNOUT`) is not a failed start, but a notice, repeated without a reaction a warning (E167). After a restart a core dump means “Restart by the watchdog after a crash”, otherwise “Restart (power outage or watchdog)” (E152). Every unplanned restart is a notice (E153).
- **Maintenance survives a restart** (E154): Store the end of the maintenance in the NVS. After a restart continue the maintenance until then if the time is valid (MA7), otherwise start it again with its normal duration.
- **Firmware update** (E111): Mark the new firmware as valid (ESP-IDF, app rollback) only when a loop cycle with all mandatory readings has run and the watchdog enables. If it hangs before that, the watchdog resets it after approx. 30 s, and the bootloader starts the old firmware again.

## Checks during assembly

The checks for this table are in [open_questions](../project/open_questions.md), section “Test early on the prototype”, those for the matrix in [led_matrix](display_and_controls/led_matrix.md). The most important ones before switching on for the first time: variant, pinout and revision of the DevKitC (N16R8 without “V”, on the clone 44 pins in the right order, position of the RGB LED, solder jumper USB–5 V open, see group C), resistance TRIG–GND on every D4184 module, pinout of every BC547 (C-B-E), notch of every IC in its socket (ATtiny, MCP23017, 74HCT245, E158), address of the two INA219 (resolder U14 to 0x41), EZO-EC switched to I²C (F06). To program over USB, plug in the power supply (A09).

## Sources

- ESP32-S3 datasheet (Espressif), table 2-1 (pin state at reset) and 2-2 (pulses at power-up): [documentation.espressif.com](https://documentation.espressif.com/esp32-s3_datasheet_en.pdf)
- ESP32-S3-DevKitC-1 v1.1, user guide and schematic: [User guide](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html), [Schematic](https://dl.espressif.com/dl/schematics/SCH_ESP32-S3-DevKitC-1_V1.1_20221130.pdf)
- Vishay SUP53P06-20 datasheet (Q1, Q9, Q11, E112): [vishay.com](https://www.vishay.com/docs/68633/sup53p06-20.pdf)
- Infineon IPP120P04P4L-03 datasheet (discontinued, candidate for Q1 before Prio 6, E112): [infineon.com](https://www.infineon.com/dgdl/Infineon-IPP_B_I120P04P4L_03-DataSheet-v01_02-EN.pdf)
- ESP32-S3-WROOM-1 datasheet (octal PSRAM takes GPIO35–37, variants): [espressif.com](https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf)
- Adafruit INA219 (shunt 0.1 Ω, measuring range, addresses): [adafruit.com](https://learn.adafruit.com/adafruit-ina219-current-sensor-breakout)
- TI INA219 datasheet (bus voltage at VIN− against GND, 0–26 V, 4 mV per step, shunt 10 µV per step, offset at most ±100 µV): [ti.com](https://www.ti.com/product/INA219)
- ATtiny25/45/85 datasheet (ATtiny85-20PU 2.7–5.5 V, up to 10 MHz at 2.7–5.5 V, brown-out BODLEVEL 101 at 2.5–2.9 V): [usc.edu](https://ece-classes.usc.edu/ee459/library/documents/Atmel-2586-AVR-8-bit-Microcontroller-ATtiny25-ATtiny45-ATtiny85_Datasheet.pdf)
- onsemi BC547 datasheet (pinout C-B-E, VBE(on) 0.58–0.70 V at 2 mA, hFE 110–800, VCE(sat) at most 0.25 V at 10 mA): [lcsc.com](https://wmsc.lcsc.com/wmsc/upload/file/pdf/v2/lcsc/2309151158_onsemi-BC547TF_C3201731.pdf)
- MCP23017 datasheet (GPA7/GPB7 output only, levels): [farnell.com](https://www.farnell.com/datasheets/4797368.pdf)
- MCP1702 datasheet (pinout TO-92): [reichelt.de](https://cdn-reichelt.de/documents/datenblatt/A200/MCP1702_MIC.pdf)
- Pololu D36V50F5 (EN, header pins): [pololu.com](https://www.pololu.com/product/4091)
- DFRobot SEN0205 (level in water): [DFRobot wiki](https://github.com/jimaobian/DFRobotWiki/wiki/Liquid_Level_Sensor-FS-IR02_SKU__SEN0205)
- DFRobot DFR0523 (current, signal): [DFRobot wiki](https://wiki.dfrobot.com/Gravity__Digital_Peristaltic_Pump_SKU__DFR0523)
- Noctua PWM specification (pull-up in the fan, tach): [noctua.at](https://www.noctua.at/en/support/faqs/microcontroller-guide-pwm-setup-and-rpm-monitoring)
- D4184 modules, two designs: [ProtoSupplies](https://protosupplies.com/product/d4184-mosfet-control-module/) (with optocoupler), [Codrey](https://www.codrey.com/electronics/dual-mosfet-switch-module/) (two MOSFETs in parallel)
- Elma E33, datasheet 05|21, order code digit 5 (“C” = 32 detents, 16 PPR, 1.5 Ncm, E120): [onlinecomponents.com](https://onlinecomponents.com/upload/globalresourcefiles/elma%20-%20e33.pdf)
- PUI Audio AT-2440-TWT-R datasheet (21 nF, 1–30 Vp-p, E121): [puiaudio.com](https://api.puiaudio.com/filename/AT-2440-TWT-R.pdf)
- Adafruit DS3231 Precision RTC (pins, ON LED): [learn.adafruit.com](https://learn.adafruit.com/adafruit-ds3231-precision-rtc-breakout/pinouts)
- Meanwell GST220A datasheet (tolerance, rise time, −V at FG): [meanwellaustralia.com.au](https://meanwellaustralia.com.au/sites/default/files/2024-12/MEAN%20WELL%20GST220A%20DATA%20SHEET.pdf)
- ESP-IDF, “Fatal Errors” for the ESP32-S3 (`CONFIG_ESP_SYSTEM_PANIC_PRINT_HALT` halts, external reset needed; on a brownout the chip is reset after the message, E146): [docs.espressif.com](https://docs.espressif.com/projects/esp-idf/en/stable/esp32s3/api-guides/fatal-errors.html)
- Espressif forum, reset reason after EN (lowering and raising EN cannot be told apart from switching off and on, reset reason POWERON, E152): [esp32.com](https://esp32.com/viewtopic.php?p=121972)
- I²C wiring (do not twist SDA and SCL with each other or run them side by side, after the I²C specification of Philips/NXP, E147): [i2cchip.com](https://i2cchip.com/i2c_connector.html)
