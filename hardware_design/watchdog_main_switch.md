---
type: topic
status: current
description: Safety cut-off with main switch (high side) and external watchdog (ATtiny85), who switches off when and what happens after a restart.
decisions: [E43, E45, E74, E101, E111, E112, E140, E141, E143, E151, E169, E216, E239, E241, E242, E249, E250, E272, E273, E275]
---
# Watchdog and main switch

## What for

The firmware can hang, crash or be faulty, and a MOSFET can fail shorted (conduct permanently). For both cases there is a barrier outside the firmware (guiding principle 3):

- The **main switch** sits in front of all critical loads. If it opens, everything dangerous is without power at once.
- The **watchdog** is a dead man's switch. If the heartbeat of the ESP32 stops coming, it opens the main switch and restarts the ESP32.

## Structure

```
     ESP32 ──── Heartbeat (pulse) ─────────────────────────►┐
     ESP32 ◄─── Reset (EN), via BC547 ──────────────────────┤
  MCP23017 ──── Clear the lockout (fixed pattern) ─────────►├── Watchdog ATtiny85
  MCP23017 ◄─── Feedback: does the watchdog enable? ────────┤   (own 3.3 V regulator)
     │                                                      │
     │ Enable (GPIO of the ESP32)                    Enable │
     ▼                                                      ▼
[BC547 no. 1] ──────────── in series ─────────── [BC547 no. 2]
                                       │ pull the gate low = ON
                                       ▼
12 V rail (20 A) ──► Main switch G040P04T (P-channel, high side, pull-up at the gate = OFF)
                                       │
                                       ├─► F2 10 A → D4184 → polarity relay (E273) → Peltier
                                       ├─► F6 2 A  → D4184 → CO2 valve
                                       ├─► F5 3 A  → pump buck → P-MOSFET → ATO / fertilizer
                                       ├─► F3 3 A  → D4184 → heater
                                       └─► F4 4 A  → U13 (current measurement) → D4184 → boost 24 V → fogger

NOT behind the main switch: F1 3 A → 5 V buck → ESP32, watchdog, sensors, matrix (always on),
                                                circulation pump via F7, U14 (current measurement) and D4184 (default state on, off in maintenance, E58)
```

Every critical load thus has **two switches in series**: the common main switch and its own (a D4184, for the dosing pumps a P-MOSFET, E96). It runs only if both are switched on. A shorted switch can thus still be switched off.

The branch fuses F2–F6 sit **behind** the main switch, F1 in front of it (E48). There is no main fuse (E49). Values, form factor and reasons: section “Fusing” in [power_supply](power_supply.md).

## Main switch: P-channel MOSFET on the positive side

### Why high side

A switch can sit on the positive side in front of the load (**high side**) or on the ground side after the load (**low side**). The D4184 of the individual loads are low side, and that stays so. The exception are the dosing pumps: for the same reason as below they have their own high-side switches (E96).

For the main switch, low side does not work: it would cut off the ground of pump buck and pumps. These parts have signal lines to the ESP32 (servo signal of the DFR0523). The current would then look for a return path via these signal lines, and that of all times in an emergency. High side disconnects the positive line, the common ground is kept (“All grounds are connected”, [hardware_design/overview](overview.md)).

### Parts

| Part | Choice | Notes |
|---|---|---|
| Switch | **Goford G040P04T** (P-channel MOSFET, TO-220, through-hole, 40 V, max. 3.7 mΩ at −10 V and 5 mΩ at −4.5 V at the gate, gate ±20 V, junction at most 150 °C) (E275). On the breadboard the Vishay SUP53P06-20-E3 (E112) | Without a heat sink up to 11.2 A: approx. 0.7 W, approx. 35 K above the enclosure air. Soldered in for good when the power board is built. Leads on the 2.54 mm pitch: 1 gate, 2 drain (tab), 3 source, confirm on the part. When switched on, approx. −10 V are at the gate, at the overvoltage limit of the power supply up to approx. −13 V, ±20 V are allowed |
| Cooling | **No heat sink up to Prio 4** (E112) | Up to approx. 5 A approx. 0.7 W loss, approx. 40 K above the air in the enclosure. From Prio 6 (heater, Peltier, up to approx. 11 A) it would be over 3 W, which only works with a heat sink or another type: decide again before Prio 6 ([open_questions](../project/open_questions.md)). The metal tab with the hole belongs to the package of the part and is at the switched 12 V output: it must not touch anything conductive |
| Fail-safe | Pull-up resistor from gate to source (+12 V), 10 kΩ (E87) | Without an active signal the switch is **off** |
| AND logic | **2× BC547** (NPN bipolar transistor, TO-92) in series between gate and ground, via 2.2 kΩ at the gate, each with base resistor and pull-down at the base, values in the [connection table](connection_table.md), group B (E82, E87, E210) | One controlled by the ESP32, one by the watchdog. Only if both conduct is the gate pulled low and the switch **on**. With the divider of 10 kΩ and 2.2 kΩ there are then approx. −9.8 V between gate and source, where roughly the datasheet value at −10 V applies (19.5 mΩ). A bipolar transistor switches via a small current into the base and conducts from approx. 0.7 V, so reliably at 3.3 V. A 2N7000 would be too marginal for this (V61) |
| Soft start | 220 nF between gate and drain, 3.3 µF between gate and source (E87) | See below |

**Short-circuit protection:** On a hard short circuit behind the main switch the power supply goes into hiccup before the branch fuse blows, the lockout after failed starts ends it (E141, E272). The branch fuses protect against an overload below the hiccup. The stretch between the input socket and the branch fuses, so also the main switch itself, has no fuse of its own (E49). It is protected by the current limiting of the power supply (hiccup mode, at most approx. 16–20 A) and is therefore rated for **20 A**. In the hiccup mode of the power supply the current flows only in bursts anyway. Whether the G040P04T stays within its safe operating area here and when switching on into a short circuit is only estimated, not checked against the diagram in the datasheet (AA-04 in [15_review_protokoll](../archive/15_review_protokoll.md), test in issue [#193](https://github.com/Johannes-roth/paludarium/issues/193)). That is why the firmware locks out after only a few failed starts in a row ([FW-S19](../software_design/requirements/firmware.md#fw-s19), E141). Make the terminals of the main switch accordingly too: soldered or screw terminal, no pin header ([power_supply](power_supply.md)).

**Current:** Up to Prio 4 at most approx. 5 A. From Prio 6 in summer usually approx. 7–9 A (Peltier and heater never run at the same time), in the worst case approx. 11.2 A (current demand in [power_supply](power_supply.md)). **Do not route over socket headers** (they are usually rated for only 3 A), but solder or use screw terminals.

### Soft start

Behind the main switch hang the input capacitors of pump buck and boost. If the main switch turns on abruptly, they charge with a strong current surge. The power supply could take that for a short circuit and switch off briefly, then the whole device restarts. That is why the switch-on edge is slowed down (E87):

- **Capacitor between gate and drain (220 nF).** The actual switching happens while the gate stays at a fixed voltage (Miller plateau), and without help takes only microseconds. A capacitor only between gate and source would change nothing about that. The capacitor to the drain slows down exactly this step: the output voltage rises at approx. 16 V per ms, the capacitors behind it charge in just under 1 ms.
- **Capacitor between gate and source (3.3 µF).** If the running power supply is plugged in, the source jumps to 12 V. Without this capacitor, the first one would hold the gate where it is, and the main switch would conduct for a few milliseconds. With it, approx. 0.75 V remain between gate and source (12 V × 0.22 / 3.52), with tolerances up to approx. 1.1 V. The threshold of Q1 is at least 1 V, so the switch stays off or, in the worst case, conducts weakly for a few milliseconds. That is harmless, because at that moment every load switch is off (FB22 in the [failure analysis](failure_analysis.md)). Checked on the breadboard on 16.12.2026 (issue [#164](https://github.com/Johannes-roth/paludarium/issues/164)): the running power supply plugged in with some wiggling, a test LED behind Q1 stayed dark, at most 0.015 V at the drain (multimeter with MIN MAX, which catches only pulses from approx. 100 ms, without C1).
- **Consequences:** Switching on approx. 3 ms after the enable, switching off approx. 45 ms after the enable is removed. Neither matters for the purpose. When switching off, the MOSFET is in transition for approx. 8 ms, the heat from that is small.
- **Bulk capacitor (1000 µF / 25 V)** on the 12 V rail **in front of** the main switch. It supplies the charging current, the power supply hardly sees it.

Values and connections in the [connection table](connection_table.md), group B. Whether the power supply stays calm when switching on with all loads is checked on the prototype (issue [#189](https://github.com/Johannes-roth/paludarium/issues/189)).

### Feedback and self-test (E101)

If one of the switches fails silently (Q1 or a BC547 shorted, the pull-up at the gate open), at first nobody notices. Every load then has only one switch left, and only the second fault would be dangerous. That is why a voltage divider reports to the MCP23017 whether there is voltage behind the main switch. At every start the firmware checks each switching stage individually before it switches on loads ([FW-S13](../software_design/requirements/firmware.md#fw-s13)). After a software restart the watchdog may still enable, then steps 1 and 2 are skipped with the log entry “Self-test incomplete” (E142). After power-on it cannot enable yet, there the firmware warns if GPB3 shows the enable before the first heartbeat (E249). The **full self-test** is started by hand in the component test: the firmware writes a note in the NVS and holds back the heartbeats until the watchdog removes the enable and resets the ESP32 via Q4. Approx. 5 s into the pause it reads GPB3: the enable must be off by then, otherwise it warns, after the restart or when the reset does not come (E250). If the note is still there after the restart, the reset works, then all five steps run ([FW-S15](../software_design/requirements/firmware.md#fw-s15), E143). If GPB3 shows the enable already, that is a fault, step 2 is left out (E249). A regular test during operation would not work without a restart, because the watchdog can only be switched off by the ESP32 no longer sending heartbeats. The five steps are in the [failure analysis](failure_analysis.md) (MA3). Precondition: the watchdog enables only once it receives heartbeats.

### Watching the main switch during operation (E140, E144)

From Prio 3 on, U13 (INA219 at the fogger) also measures the bus voltage at VIN− against GND, that is `+12V_SW` behind F4, even with the fogger switched off. The firmware uses it as a second, real voltage measurement behind the main switch ([FW-S16](../software_design/requirements/firmware.md#fw-s16)):

| Main switch on ([FW-S14](../software_design/requirements/firmware.md#fw-s14)), U13 shows | GPB6 | Meaning | Reaction |
|---|---|---|---|
| above approx. 10.5 V | High | normal | – |
| above approx. 10.5 V | Low | divider R63/R64 or C16 faulty | warning “Feedback faulty”, the loads keep running (E144, E197) |
| between approx. 1 and 10.5 V | any | Q1 half on (*linear mode*), it gets hot | GPIO15 off, every load switch behind the main switch off individually (the circulation pump keeps running), alarm “Main switch faulty”, locked until “Re-enable” (E140, [FW-S57](../software_design/requirements/firmware.md#fw-s57)) |
| below approx. 1 V | High | F4 blown or U13 faulty | reported via the fogger (no current, E109) |
| below approx. 1 V | Low | the main switch does not turn on (FB02) | report “Main switch does not turn on” (MA3) |

A flickering enable (e.g. from a worn socket) is caught by GPB3: “not enabled” although heartbeats run gets its own reaction, every load switch off individually and the page “Watchdog does not enable” ([FW-S11](../software_design/requirements/firmware.md#fw-s11), E195). GPIO15 is only ever a simple output, never PWM ([FW-S09](../software_design/requirements/firmware.md#fw-s09)). Every load switch goes off individually, because a shorted C3 keeps Q1 half on even without GPIO15: without load current it does not heat. GPB6 is only a diagnosis ([FW-S14](../software_design/requirements/firmware.md#fw-s14)). The thresholds are starting values (issue [#200](https://github.com/Johannes-roth/paludarium/issues/200), measurement of U13 in normal operation).

**Limit:** The threshold of 10.5 V catches only a clear half on, from approx. 1–2 V across Q1 depending on the voltage of the power supply. A slightly underdriven Q1 (e.g. a wrong value of R2) makes 2–3 W already at 1 V and 2–3 A, without a heat sink far above 150 °C. That is why the voltage across Q1 is measured under load when building it (issue [#188](https://github.com/Johannes-roth/paludarium/issues/188)).

## Watchdog: ATtiny85

A small microcontroller (DIP-8, in an **IC socket**) that has only one task: watching.

| Task | Implementation |
|---|---|
| Check the heartbeat | Count only **changes** at the input, and only pulses with a plausible length and a plausible spacing ([WD-01](../software_design/requirements/watchdog.md#wd-01), E145). The firmware sends them in a fixed rhythm ([FW-S06](../software_design/requirements/firmware.md#fw-s06)). A stuck pin or interference from neighboring lines does not count as “alive” |
| After the start | It gives the enable only once heartbeats arrive, after a few valid pulses in a row ([WD-04](../software_design/requirements/watchdog.md#wd-04)). After **every** restart the third valid heartbeat in a row must be there within a few seconds, otherwise the restart counts toward the lockout ([WD-05](../software_design/requirements/watchdog.md#wd-05)). Control loop and heartbeat therefore start before Wi-Fi and Matter ([FW-S07](../software_design/requirements/firmware.md#fw-s07)) |
| When it stops coming | It removes the enable for the main switch **immediately** ([WD-02](../software_design/requirements/watchdog.md#wd-02)). It restarts the ESP32 via **EN** only when the heartbeat stays away much longer ([WD-03](../software_design/requirements/watchdog.md#wd-03)). If the heartbeats come back before that, it enables again, without a restart. Every outage counts toward the lockout (E111). Only a row of heartbeats keeps the enable and holds off the restart, single valid pulses do not ([WD-05](../software_design/requirements/watchdog.md#wd-05), E241) |
| In normal operation | The heartbeat **never** pauses, every pause is a fault. The firmware writes the memory in small pieces, memory and Wi-Fi do not block the control ([FW-S08](../software_design/requirements/firmware.md#fw-s08)) |
| Prevent a restart loop | Count the interventions itself. After too many within a day the main switch stays locked out ([WD-06](../software_design/requirements/watchdog.md#wd-06), see below). The lockout survives a power outage ([WD-07](../software_design/requirements/watchdog.md#wd-07)) |
| Level | Runs at 3.3 V from its own regulator (E74) and understands the ESP32 directly. At 3.3 V the ATtiny85-20PU is specified up to 10 MHz, the internal 8 MHz oscillator fits (datasheet, [connection table](connection_table.md#sources)) |

### Supply (E74)

The ATtiny gets its **own small 3.3 V regulator**: **MCP1702-3302E/TO** (TO-92, through-hole, 250 mA, input 2.7–13.2 V), with one capacitor each at input and output. It is fed from the always-running 5 V circuit. The ATtiny itself needs only a few milliamperes.

**Why not the 3.3 V regulator on the DevKitC** that the ESP32 hangs on: if the ESP32 makes its own supply dip (e.g. a brownout loop when Wi-Fi starts), the ATtiny would restart along with it every time and forget its intervention counter. Exactly the loop that E45 is meant to prevent would never be counted. With its own regulator it keeps running, sees the missing heartbeat and locks out after N interventions. The input limit of 13.2 V is a buffer in case a defective 5 V buck passes the 12 V through (V54).

### If its supply fails, the main switch is off

That does not depend on the regulator, but on four details of the circuit (E74):

| Detail | What for |
|---|---|
| **Pull-down at the base of BC547 no. 2** | An unpowered ATtiny outputs nothing, its pin is open. The pull-down (resistor to ground) pulls the base to 0 V, the BC547 turns off, the pull-up at the main switch switches it off. It is as strong as the base resistor, so that the MCP23017 cannot switch on the BC547 through the feedback line either, while the ATtiny does not hold its pin Low (E210) |
| **Resistor in every line to the ATtiny** (10 kΩ, in the feedback 47 kΩ) | Every input has internal protection diodes to the supply. Without a resistor, a High level from the ESP32 or MCP23017 could half power the unpowered ATtiny through them (“back-feeding”), and it would start up uncontrolled |
| **Reset of the ESP32 (EN) via a BC547** (E82) | With it, the ATtiny can only actively pull EN low. Connected directly, an unpowered ATtiny would pull EN to approx. 0.6 V via its protection diode, and the ESP32 would hang in reset permanently: loads off, but also no alarm and no display |
| **Brown-out detection (BOD) at 2.7 V** | A setting in the ATtiny (fuse BODLEVEL 101), set once during programming, no code. If the voltage falls below 2.7 V (datasheet 2.5–2.9 V, the reset comes before the ATtiny stops working correctly), it holds itself in reset. In reset all pins are open, and the pull-down takes effect. Also covers “supply is shaky”, not just “gone completely” |

### If its own program hangs (E242)

The program of the ATtiny can hang too, e.g. because interference has changed its memory. Its pins then keep their last level: with the enable on, the main switch would stay on although nobody watches the ESP32 any more. With the reset line active, the ESP32 would never start again. That is why the ATtiny has a dead man's switch of its own, its internal **watchdog timer (WDT)**: a counter with its own oscillator that the program has to set back (“feed”) again and again. If it runs out, it resets the ATtiny ([WD-13](../software_design/requirements/watchdog.md#wd-13)).

- **After the reset** everything is as after power-on: all pins are open and the pull-downs switch the main switch off, the program starts and needs a few heartbeats before it enables ([WD-04](../software_design/requirements/watchdog.md#wd-04)). A stored lockout stays, the counter of interventions is lost.
- **What the ESP32 does:** It sees at GPB3 that the enable is missing although its heartbeats run, switches the loads off and raises the alarm “Watchdog does not enable” ([FW-S11](../software_design/requirements/firmware.md#fw-s11)). It switches them on again by itself only after a while and only a few times a day, so an ATtiny that hangs again and again does not switch the loads on and off endlessly, although its own counter starts at zero each time.
- **Always on:** The fuse WDTON switches the timer on in hardware, from every start on, and no program can switch it off, only change its time or put an interrupt before the reset, which WD-13 forbids ([WD-09](../software_design/requirements/watchdog.md#wd-09)). It starts with its shortest time, approx. 16 ms, until the program sets its own. That is the same after every kind of reset, so the start after a hang is the one that runs at every power-on.
- **Where it is fed:** only in the main loop, after a tick of its time base has gone through the logic and the outputs are written. An interrupt can run on while the main loop hangs, and the main loop can run on while its time base has stopped. At this place both must work. Writing the EEPROM takes approx. 3.4 ms per byte, far less than the time of the timer.
- **What it does not find:** a program that runs on but decides wrongly, and an ATtiny whose output is defective. An output stuck High shows the enable already before the first heartbeat, the firmware warns about it at the next power-on (E249). A program that later does not remove the enable is found by the full self-test by hand, which reads GPB3 approx. 5 s into the pause of the heartbeats (E250, FB12 in the [failure analysis](failure_analysis.md)); between two full self-tests it stays unnoticed, whether to accept that is open (issue [#382](https://github.com/Johannes-roth/paludarium/issues/382)).

### Connections to the ESP32 (E74, E75)

| Direction | Line | What happens |
|---|---|---|
| ESP32 → watchdog | **Heartbeat** (GPIO of the ESP32) | Pulses from the control loop, see above |
| Watchdog → ESP32 | **Reset (EN)** via BC547 | Restart of the ESP32 after an intervention |
| Watchdog → ESP32 | **Feedback:** The enable line of the ATtiny is also read via an input at the MCP23017, tapped **before** the base resistor of BC547 no. 2 (at the base itself there are only approx. 0.7 V when switched on, E82). Its resistor is much larger than base resistor and pull-down, so the MCP23017 cannot switch on BC547 no. 2 through it, not even as an output (E210) | If the ESP32 is running, has been sending heartbeats for a while, and the watchdog still does not enable, it is **locked out** or **unpowered or missing** ([FW-S11](../software_design/requirements/firmware.md#fw-s11)). The device shows both as a lockout (lockout page, web app, E53). In both cases someone has to take a look |
| ESP32 → watchdog | **Clear the lockout:** output at the MCP23017 to an input at the ATtiny, with pull-down | The ATtiny clears the lockout only on a **fixed pattern** of a few seconds High, then Low ([WD-08](../software_design/requirements/watchdog.md#wd-08)). The pattern also sets its counter of interventions to zero, with or without a lockout (E245). A crashing ESP32 or an MCP23017 in reset (all pins open) does not produce it. Triggered by the button “Re-enable” at the encoder (E53). If the watchdog still does not enable after that, the alarm “Watchdog does not enable” of [FW-S11](../software_design/requirements/firmware.md#fw-s11) stays, its text names the causes (E266) |

This uses 4 of the 5 free pins of the ATtiny. The sixth pin stays reset, otherwise it could no longer be programmed by ISP on the Leonardo. **RESET has 10 kΩ to `+3V3_WD` and 100 nF to GND** (C18, E216): an interference pulse at RESET would otherwise reset the ATtiny, switch the main switch off briefly and clear its counter of interventions. Microchip recommends the capacitor as extra protection, it only gets in the way of debugWIRE and of programming in the circuit ([Sources](#sources)). **Assignment (E88):** PB3 enable, PB4 reset of the ESP32, PB2 heartbeat, PB0 clear the lockout, PB1 free. The two outputs are on pins that the ISP does not use. Every input of the ATtiny has a pull-down (100 kΩ), so that an ESP32 in reset cleanly delivers Low and no interference counts as a heartbeat.

**Lockout stored permanently ([WD-07](../software_design/requirements/watchdog.md#wd-07), E75):** The ATtiny stores the lockout in **EEPROM**, a small memory that is kept without power. A power outage does not clear it, only “Re-enable” on the device, or programming the ATtiny again, which erases its EEPROM too (E244). That a power loss in the few ms of storing can lose it is accepted (E246). It writes only when locking out and when clearing, which spares the memory. The counter of interventions may be lost in a power outage.

**Programming:** With the **Arduino Leonardo** on hand as the programmer (“Arduino as ISP”, E85, E239): sketch “ArduinoISP”, MOSI, MISO and SCK at its ICSP header, RESET of the ATtiny at D10, VCC (pin 8) and GND (pin 4) of the ATtiny at 5V and GND of the Leonardo, no capacitor needed. The Leonardo works at 5 V, which is why the ATtiny is **taken out of the socket** for this and programmed on a breadboard, not in the circuit. The power board has no ISP header (E216, E229). In operation no programmer is connected.

**Flashing the ESP32 over USB (E114):** Before that, pull the ATtiny out of the socket with the power off and plug it back in afterwards with the power off. Otherwise it resets the ESP32 because the heartbeats stay away ([WD-03](../software_design/requirements/watchdog.md#wd-03)), the flashing aborts, and every attempt counts toward the lockout. Without the ATtiny the device is safe, the main switch stays off. Order in the [connection table](connection_table.md), group B. OTA updates over Wi-Fi are not affected, which is why heartbeat and OTA update come early in the firmware ([project_plan](../project/project_plan.md)).

**Principle: the watchdog cannot be programmed from the ESP32.** Otherwise a fault in the ESP32 could also change the watchdog. In addition, the ESP32 could hold the reset pin of the ATtiny while booting and put the watchdog out of action exactly when it is needed.

**Difference from V7** (second microcontroller as supervisor, rejected): The ATtiny has no sensors of its own and no limits of its own. It only checks whether the ESP32 is alive. Its program is a few dozen lines long and practically never changes.

## Who switches off

| Who | When does it open the main switch? |
|---|---|
| **ESP32** | Only if the own switch of a load can no longer be trusted or the outputs of the MCP23017 are frozen ([FW-S17](../software_design/requirements/firmware.md#fw-s17), E151): I²C error at the MCP23017 (MA1 in the [failure analysis](failure_analysis.md)), reading back the outputs deviates (MA6), CO2 feedback “energized” outside the CO2 time (E102, E110), the water is above the upper limit while no cooling is running (E105), the Peltier runs unintentionally (E106), Q1 half on (E140) or the watchdog does not enable although heartbeats run (E195), failed starts in a row at the enable of the main switch (E141, as a lockout). The ESP32 stays awake, keeps measuring and raises an alarm. It can reset the MCP23017 only via the watchdog, by deliberately no longer sending heartbeats |
| **Watchdog** | When the ESP32 no longer works at all (crashed, hangs), as soon as the heartbeat stays away ([WD-02](../software_design/requirements/watchdog.md#wd-02)) |
| **Power supply** (indirectly) | On a short circuit that the branch fuse does not disconnect fast enough (above all the Peltier branch): the power supply switches off briefly, the ESP32 restarts, the main switch is off meanwhile |

One of the two is enough to switch off. To switch on, ESP32 and watchdog must agree.

**Not via the main switch** (E151), because it takes fogger and heater along (E110): If the temperature probes disagree, only the heating is disabled. If the water level is implausible, only the ATO. A leak stops ATO and fertilizer (E79, E110), an overcurrent the fogger (E115). Failed starts in a row at the switch-on of a load lock out only this load (E141). If the self-test fails, there is only a warning, or an alarm if the main switch does not turn on (E110, E197).

## Behavior after a restart (E45)

1. The ESP32 hangs, the heartbeat stops coming.
2. The watchdog removes the enable at once, everything critical is off. The outage counts ([WD-02](../software_design/requirements/watchdog.md#wd-02)).
3. If the heartbeats come back soon, it enables again, without a restart. Otherwise it restarts the ESP32 via EN, and with it the MCP23017 ([WD-03](../software_design/requirements/watchdog.md#wd-03), [WD-04](../software_design/requirements/watchdog.md#wd-04)).
4. The ESP32 boots, sends heartbeats within a few seconds ([FW-S07](../software_design/requirements/firmware.md#fw-s07)), reads the sensors, checks them (self-test, [FW-S13](../software_design/requirements/firmware.md#fw-s13)) and only then enables the main switch.

**A crash halts** ([FW-S18](../software_design/requirements/firmware.md#fw-s18), E146): On a *panic* the firmware does not restart by itself but halts, and a hang that the task watchdog of ESP-IDF catches becomes a panic too. This way every crash goes through steps 2 and 3 and is counted by the ATtiny, which does not crash along with it. The price: after a crash the loads stay on until the watchdog removes the enable. The core dump goes into the flash. A brownout does not halt, the chip is reset after it (ESP-IDF documentation, [connection table](connection_table.md#sources)). While developing without the ATtiny (E114) a crashed ESP32 stays halted until someone presses its reset button.

**Recognizing the restart** (E152): A reset via EN looks to the ESP32 like switching on (reset reason `ESP_RST_POWERON`, according to the Espressif forum, confirmed on the breadboard). Only a core dump in the flash tells a crash apart from a power outage, the texts of the notices are in [FW-S21](../software_design/requirements/firmware.md#fw-s21). Interventions without a restart the ESP32 sees at GPB3.

The late restart goes well with the rollback after updates: a new firmware is discarded only when it really hangs (E111).

**Rule:** After an intervention the enable is given again automatically, but only a limited number of times. After too many interventions within a day the main switch stays locked out until a person clears the lockout, also across a power outage ([WD-06](../software_design/requirements/watchdog.md#wd-06), [WD-07](../software_design/requirements/watchdog.md#wd-07)).

**Escalation:**
- Every watchdog intervention, also without a restart, is a **notice** in the log, level Info ([FW-S10](../software_design/requirements/firmware.md#fw-s10), [FW-A01](../software_design/requirements/firmware.md#fw-a01)). So is every other unplanned restart ([FW-S21](../software_design/requirements/firmware.md#fw-s21)).
- If one of these notices comes again and again, it becomes a **warning**, the restarts count together whatever their reason ([FW-S22](../software_design/requirements/firmware.md#fw-s22)).
- After too many interventions: lockout ([WD-06](../software_design/requirements/watchdog.md#wd-06)) and alarm ([FW-S11](../software_design/requirements/firmware.md#fw-s11)).

**Why not always automatic?** A fault that makes the ESP32 crash e.g. every time the heating switches on would otherwise create a loop: every few minutes heating on, crash, off, restart.
**Why not never automatic?** A single slip during a vacation would otherwise leave the tank without heating for days.

### Special case: restart caused by a short circuit

If a short circuit behind the main switch persists (in the Peltier branch or a small branch F3–F6, whose fuses do not blow before the power supply cuts out, E272), a similar loop arises: switch on, short circuit, power supply switches off, ESP32 restarts, switch on again. The watchdog does not count this, because it did not trigger the restart. The ESP32 has to detect it itself (E48, E141):

- Before the enable of the main switch and before the first switch-on of each load after a start, the firmware writes a short note in the NVS (flash of the ESP32) with the name of this element. These first switch-ons run one after the other, so that the note names only one element.
- A start at which the note is still there counts as **failed** for this element. After a few failed starts in a row exactly this element stays locked out, with an alarm that names it: a load stays disabled, the main switch stays locked out only if the note names it. Cleared only on the device (E53). Rule and values: [FW-S19](../software_design/requirements/firmware.md#fw-s19).
- **A brownout is a failed start only if the note is still there**, that is shortly after a switch-on, otherwise a notice ([FW-S19](../software_design/requirements/firmware.md#fw-s19)). A brownout loop at the start of Wi-Fi (FC05) would not stop through a lockout either.

This way a wet CO2 cable locks out only the CO2 valve, fogger and heater keep running. **Flickering power** locks nothing out, there is no degraded mode of its own (E153). After every start the Peltier switches on only after its dead time ([FW-S36](../software_design/requirements/firmware.md#fw-s36)).

## Open questions and tests

The type of the main switch for Prio 6 is decided (E275). The tests are GitHub issues with the label [`breadboard-test`](https://github.com/Johannes-roth/paludarium/issues?q=label%3Abreadboard-test) (among them the second look at the failure analysis).

## Rejected parts

Rejected are ready-made watchdog ICs in a DIP package such as DS1232, MAX813L and MAX6303 (V29), a D4184 or an “intelligent” high-side switch as the main switch (V30), the IRF4905 with heat sink (V56), the discontinued IPP120P04P4L-03 and other types checked (E112, V71), and programming the ATtiny from the ESP32 (V31). The reasons are in [decisions](../project/decisions.md).

## Sources

- Capacitor at RESET: Microchip, [Connection of RESET Pin on AVR Devices](https://onlinedocs.microchip.com/pr/GUID-F626284A-58F0-4C25-A6F3-0EA5054F3E2B-en-US-6/GUID-B80B25FF-E9D7-4766-B562-DA197B8B938C.html) (from AVR042 “AVR Hardware Design Considerations”): pull-up to VCC, capacitor to GND as extra protection against noise, not with debugWIRE or PDI.
- Watchdog timer of the ATtiny85: Microchip, [ATtiny25/45/85 datasheet](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-2586-AVR-8-bit-Microcontroller-ATtiny25-ATtiny45-ATtiny85_Datasheet.pdf) (2586Q): own oscillator with nominally 128 kHz, times from 16 ms to 8 s in steps of two, the register starts at 16 ms after every reset (8.4, 8.5). With WDTON programmed always on, the time changes only with a timed sequence (table 8-1). WDTON is bit 4 of the high fuse byte, programmed = 0 (table 20-4). Port pins are open as soon as a reset is active (10.2.1). An EEPROM byte takes 3.4 ms, a write in progress is completed even if a reset comes (chapter 5). The typical curves show 0.110–0.126 MHz (figures 22-38 and 22-39), so the 250 ms are really approx. 260–300 ms; the datasheet gives no limits.
