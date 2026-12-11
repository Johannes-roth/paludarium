---
type: topic
status: current
description: Every part with its failure modes, consequences, detection and protection (simplified FMEA), plus common causes and measures.
decisions: [E101, E159, E109, E110, E140, E141, E142, E146, E147, E149, E229, E230, E233, E242, E247]
---
# Failure analysis

It is based on the [connection table](connection_table.md), reference designators such as Q1 or R20 refer to it.

Here every part is gone through: How can it fail, what happens then in the tank, who notices it, and what protects? This is a simplified **FMEA** (*Failure Mode and Effects Analysis*, a standard method in engineering). Failure modes that are checked for every part: stays off · stays on · gives wrong values · hangs · loses its supply · cable disconnected or loose contact · short circuit. Listed are the failures that have a consequence.

**The rule from [review](../project/review.md):** If **nobody** stands under “Who notices?” for a dangerous consequence, a gap has been found.

**Rule for measures:** E159 in [decisions](../project/decisions.md). The plants count like the animals: without fog they die within half a day to a whole day (E104).

**Rating:** **ok** = detected and protected · **accepted** = harmless or deliberately accepted ([safety](../software_design/firmware/safety.md), “Deliberately accepted residual risk”) · **Gap → MA…** = measure below · **Proposal AA-…, open** = finding from the second look at this file (31.10.2026, [15_review_protokoll](../archive/15_review_protokoll.md)) that waits for a test on the breadboard ([open_questions](../project/open_questions.md), “Review”). The other findings are decided (E122, E123, E140–E150). Reference designators such as M1–M6, on the other hand, are parts (the D4184 modules of the connection table).

The scenarios for the whole system (power outage, Wi-Fi gone, water change) are in [safety](../software_design/firmware/safety.md), “Failure scenarios”. This file goes one level deeper, part by part.

---

## Result at a glance

Gaps found where, without a measure, nobody would have noticed a dangerous fault:

| Gap | Why dangerous | Measure |
|---|---|---|
| **I²C bus of the MCP23017 hangs** (user's note of 28.10.2026) | The outputs of the MCP23017 freeze: an open CO2 valve stays open. Water level and leak are unreadable. This is caught only if the firmware does it right | MA1 procedure for the firmware, MA2 second I²C bus (E100, fixed since E108) |
| **Main switch shorted** (Q1, Q2, Q3 or R1) | The fault is silent. After it, every load has only one switch left, without anyone knowing. The second fault would then no longer be protected against | MA3 feedback and self-test (E101) |
| **CO2 switch shorted** (M1) | The valve is open all the time, also at night. Without a pH probe the device does not notice, only the needle valve remains | MA4 feedback of the CO2 switch (E102) |
| **Output of the MCP23017 stuck** | Like a shorted switch, but for every load on the expander | MA6 read back the outputs (firmware) |
| **Wet cable at a 5 V outgoing external connection** (circulation pump, matrix, sensors) | A short circuit in the cable brings down the whole 5 V circuit, including ESP32 and alarm. The 12 V branches have their own fuses, the 5 V outgoing connections do not | MA5 own fuses and resistors (E103) |
| **Wrong time of day** (coin cell empty, crystal stopped) | The day starts at the wrong time via the fallback time, CO2 can run at night | MA7 no day start via an invalid time (firmware) |
| **Watchdog hangs with the enable on** (ATtiny) | Like a shorted main switch: silent until the ESP32 hangs once | MA17 own watchdog timer of the ATtiny (E242) |
| **Heater or fogger switch shorted** | The water gets warmer until the built-in heater thermostat steps in (in the worst case 28.5 °C), or, with the fogger switch, without limit | MA8 upper limit (E105) |
| **Peltier switch shorted** (from stage 3) | The water cools all the time, in winter possibly below room temperature | MA12 heat-sink sensor (E106) |
| **Fogger or circulation pump stopped** (fuse, converter, cable, switch, the device itself; since E104 the plants count) | Without fog the plants die within half a day to a whole day, without circulation animals and filter suffer | MA10 current measurement (E109) |
| **Overload at the fogger** (approx. 3.2 to 5 A, or the output of the boost converter collapses) | F4 takes long to blow or does not blow at all, the shunt of U13 gets hot | MA13 switch off the fogger (E115) |
| **Load current through the control core of a D4184** (power ground loose) | The thin core gets hot, the load keeps running, nobody notices | MA14 control line single-core (E122) |

A less dangerous gap that stays open: A leak sensor without supply stays silent (component test, E79, E178).

**The proposals from the second look** (31.10.2026, [15_review_protokoll](../archive/15_review_protokoll.md)) are decided (E140–E150): Q1 half on (E140), failed starts in a row (E141), self-test after a software restart and reset via Q4 (E142, E143), feedback as a diagnosis (E144), heartbeat from interference (E145), fast crash loops (E146), second bus (E147), level sensor without supply (E148), water as a conductor (E149), debouncing the leak (E150). **Still open, each waiting for a test:** AA-01 (do the small fuses blow before the power supply?), AA-16 (heat in the enclosure) and the conformal coating from AA-17. None of them endangers animals or plants without anyone noticing, none needs new parts ([open_questions](../project/open_questions.md), “Review”). The rows below name them.

---

## Common causes

Faults that hit several safety layers at once ([review](../project/review.md), “Independence of the safety layers”).

### I²C buses (two since E108)

**What is connected:** On the **first bus** (GPIO8/9) there is only the MCP23017. Connected to it are the gates of CO2 valve, fogger and Peltier, the cut-off of the circulation pump, the switches of the dosing pumps, both level sensors, the leak sensor, the watchdog lines and the feedback of the main switch and the CO2 switch. On the **second bus** (GPIO4/5) are the RTC, the light sensor (on a cable approx. 40 cm long in the bridge above the water), the EZO-EC and the current sensors U13, U14 (E108).

**How a bus can hang:** A chip holds the data line (typically after a restart of the ESP32 in the middle of a transfer), a short circuit in the cable to the light sensor (condensation in the bridge, since E108 only on the second bus), a faulty chip.

**What happens if the first bus hangs:**
- The outputs of the MCP23017 stay at their last value. An open CO2 valve stays open, a running fogger keeps running.
- The device is blind to water level and leak. Since E108 the switches of the dosing pumps freeze as well. Even so, a pump can run only if the ESP32 sends its servo signal.
- The ESP32 cannot reset the MCP23017 directly: its reset is connected to EN, and only the watchdog pulls EN.
- The watchdog notices nothing as long as the ESP32 sends heartbeats.

**Who notices:** only the firmware. **Gap → MA1** (MA2 is implemented with E108).

**MA1, procedure for the firmware** ([FW-S25](../software_design/requirements/firmware.md#fw-s25)): On a confirmed I²C error at the MCP23017 the main switch goes off at once (GPIO15 is connected directly to the ESP32). With that CO2, fogger and Peltier are unpowered, no matter what the expander outputs, and with them heater and dosing pumps. ATO and fertilizer are disabled. Then the firmware frees the bus and sets the MCP23017 up again. If that does not work, it resets the MCP23017 via the watchdog by deliberately sending no more heartbeats: the ESP32 cannot reset the expander directly, its reset is connected to EN, and only the watchdog pulls EN. This counts as an intervention, if it repeats, the watchdog locks out (E45).

**If the bus is still dead after the restart:** The main switch stays off, the alarm stays until someone checks. After the reset all pins of the MCP23017 are high-impedance: CO2, fogger and Peltier are off through their pull-downs, the circulation pump runs (E95). The heater stays off too, the water slowly cools down to room temperature (in winter approx. 18 °C, the livestock survives that for a few days). The fogger stops as well, its gate is connected to the MCP23017. **No degraded mode** (E104, E110, V68 reassessed: even a degraded mode could not switch the fogger, but the failure raises an alarm immediately): A faulty MCP23017 could hold an output that would get power again with the main switch.

**Heartbeats only from a complete loop cycle** ([FW-S06](../software_design/requirements/firmware.md#fw-s06)): In the state of a dead bus the MCP23017 is no longer part of it, otherwise the watchdog would restart again and again. This way even a firmware that overlooks the fault leads, via the watchdog, to a reset of the expander.

**MA2, second I²C bus (E100, fixed since E108):** The MCP23017 has the first bus to itself. RTC, light sensor (with the long cable), EZO-EC and the current sensors are on the second bus on GPIO4/5. The ESP32-S3 has two I²C controllers. A short circuit in the cable to the light sensor no longer affects the safety signals.

**What happens if the second bus hangs** (condensation on the cable to the light sensor, crosstalk from the HUB75 cable, a faulty module): RTC, light sensor, EZO-EC, U13 and U14 are unreadable at the same time. The loads keep running, only the measurements are missing. **Who notices:** the firmware (no answer, E109), warning (E197). The fogger is then protected only by F4, the overcurrent rule (E115) and the watch for Q1 half on (E140) do not take effect. **Since E147** the firmware frees the second bus too and counts its errors, but without main switch off and without a reset via the watchdog: no output that switches a load hangs on it. I²C cables not in a bundle with the HUB75 cable, cores twisted (build note).

### Supply

| Cause | What fails | Consequence | Rating |
|---|---|---|---|
| Power supply off | everything | No control, circulation pump stops. The water buffers the temperature for hours. The alive-signal monitor in the cloud notices that the device has gone silent | accepted ([safety](../software_design/firmware/safety.md)) |
| 5 V buck converter U1 off or F1 blown | ESP32, watchdog, matrix, sensors, circulation pump | Main switch off (no signal from ESP32 and watchdog), all loads off. Circulation pump stops. Alive-signal monitor | accepted |
| 5 V buck converter U1 passes 12 V through | everything on the 5 V circuit gets 12 V | ESP32 board, level shifter, matrix, level sensors and circulation pump are probably destroyed. The watchdog survives (regulator up to 13.2 V, V54), without heartbeats the main switch stays off. Rare | accepted (E104, a protection diode would hardly help) |
| 3.3 V regulator of the DevKitC off | ESP32, MCP23017, all 3.3 V sensors | Main switch off, MCP outputs high-impedance. **The circulation pump keeps running** (pull-up to 5 V, E95). Watchdog counts interventions and locks out. Alive-signal monitor. **The matrix can light one row brightly all the time** (without 3.3 V, R20 no longer holds OE high, FD05), the device itself stays silent about it | ok for animals and plants. Matrix accepted with an operating note (E116) |
| Signal ground A07 loose | ESP32 and sensors lose their reference | Currents find their way over signal lines, behavior undefined. During assembly check the solder joints of the ground | accepted (build note) |

### Main switch as a shared second layer of protection

Every load behind the main switch has two switches in series (E6). If one of them fails silently, that is harmless at first. It becomes dangerous only with the second fault, and until then nobody knows that the reserve is missing. At the main switch this affects all loads at once: Q1 shorted, Q2 or Q3 shorted, R1 open (then the gate stays charged after switching off). **Gap → MA3.**

**MA3, feedback and self-test (E101):** A voltage divider from `+12V_SW` to a free input of the MCP23017 (GPB6) shows whether there is voltage behind the main switch. At start the firmware tests every stage on its own before it switches on loads:

| Step | ESP32 enable | Watchdog enable | expected at `+12V_SW` | If not, faulty is |
|---|---|---|---|---|
| 1 | off | off (no heartbeats yet) | off | Q1 shorted, or Q2 and Q3 both |
| 2 | on | off | off | Q3 shorted or the watchdog enables too early |
| 3 | off | on | off | Q2 shorted |
| 4 | on | on | on, after approx. 3 ms | Q1 open, R2 open, chain broken |
| 5 | off (check the removal) | on | off after at most approx. 10 s | R1 open, Q1 stuck |

Precondition: The watchdog enables only when it receives heartbeats, after a few valid pulses in a row (program of the ATtiny, [WD-04](../software_design/requirements/watchdog.md#wd-04)). Step 5 takes time, because the capacitors behind Q1 first have to discharge through the voltage divider. If step 1, 2, 3 or 5 fails: warning, **operation continues** (E110, E197). If step 4 fails, the main switch does not turn on: alarm. A missing layer of protection alone is no danger, a disabled heater and fogger would be.

**After a software restart (E142):** Steps 1 and 2 need a watchdog that does not enable yet. After a software restart (OTA update, brownout) the heartbeats are missing only briefly, and the enable stays on (E111, [WD-02](../software_design/requirements/watchdog.md#wd-02)). The firmware then runs steps 1 and 2 only if GPB3 shows that the watchdog does not enable, otherwise it skips them and writes the log entry “Self-test incomplete”. **Full self-test (E143):** In the component test the firmware writes a note in the NVS and holds back the heartbeats for longer than 30 s. The watchdog removes the enable and resets the ESP32 via Q4. If the note is still there after the restart, the reset works, then all five steps run. This counts as one intervention (E45).

**Only at start (E101, E104).** During operation the watchdog enables, and it can be switched off only by the ESP32 sending no more heartbeats. Every such failure counts toward the lockout (E45, E111), so a test in every maintenance would be an intervention every time. Instead the full test is started by hand in the component test (E143). A switch that fails between two starts stays unnoticed until the next start. This is accepted: Only a second fault becomes dangerous.

### Firmware

The firmware controls all loads and reads all sensors. The watchdog only checks whether it is alive, not whether it controls correctly. This is deliberately accepted ([safety](../software_design/firmware/safety.md), “Deliberately accepted residual risk”). The measures of this analysis, however, move some faults from “nobody notices” to “the firmware can check it”: feedback (MA3, MA4), reading back (MA6) and current measurement (MA10).

### Wet external cables

Cables that leave the enclosure or lie in the bridge above the water: circulation pump (in the water), level sensors and temperature probes (in the water), leak sensor (backpack bottom), matrix, light sensor, encoder (bridge). The 12 V loads have one fuse each (E48). The 5 V and 3.3 V outgoing external connections had none: A wet cable would have brought down the whole 5 V circuit, including ESP32, watchdog and alarm. **Gap → MA5.**

**MA5, fusing the outgoing connections (E103):** Circulation pump and matrix each get their own fuse in the same holder as F1–F6, **fast-acting** (F7 1 A F, F8 2.5 A F). Fast-acting, because the 5 V converter itself limits a short circuit to a few amperes: with so little overcurrent a time-delay fuse would need seconds to minutes. It is possible that the device restarts once in the process, after that it keeps running without the affected part (test in issue [#163](https://github.com/Johannes-roth/paludarium/issues/163)). **It is not established whether F7 and F8 blow at all** (S4-02 in [15_review_protokoll](../archive/15_review_protokoll.md)): If the 5 V converter goes into hiccup mode with little average current on a short circuit, the 5 V circuit may collapse again and again, and nobody in the device notices, only the alive-signal monitor. Test before installing it at the tank, plan B only after that (E104). The sensors get 47 Ω each in their supply, that limits a short circuit to approx. 0.1 A. The resistors are rated so strongly (0.6 W, at the 5 V level sensors 1 W) that they withstand a short circuit even for days. The encoder needs nothing of its own: the piezo supply in the same cable X6 is limited by R29, the pull-ups sit on board C.

### Water as a conductor (AA-15)

Through the tank water all parts in the water are conductively connected: temperature probes, level sensors, circulation pump, Mistflow (water sensor and vibration plate), heater, later the EC probe. If one of them has a connection to GND, it bridges switched negatives (e.g. that of the circulation pump), and direct current through the water dissolves metal from sleeves and contacts over time. Shrimp react sensitively to this. The fault is silent.

**What protects:** the rule in the nets of the [connection table](connection_table.md) and the measurement part by part before installation (issue [#155](https://github.com/Johannes-roth/paludarium/issues/155)). **Since E149:** With the fogger switched off, `FOG_GND` sits at approx. 12 V. If current flows through the water to GND, it runs through U13. A threshold of a few mA for “current with the load switched off” (E109) detects such a leakage path at the Mistflow, for the circulation pump in maintenance via U14. The value comes from the measurement of the quiescent current (issue [#200](https://github.com/Johannes-roth/paludarium/issues/200)), only a warning ([FW-S41](../software_design/requirements/firmware.md#fw-s41), E197).

### Heat and moisture in the enclosure (AA-16, AA-17)

- **Heat:** Up to Prio 6 there is no fan. CO2 coil (approx. 5 W over the CO2 time), boost converter (approx. 3 W in fog sessions), U1, Q1, the shunt of U13 and the ESP32 bring roughly 8–12 W into the enclosure during the day. Part of it can go through the rear wall into the tank and in summer brings the upper limit of 27 °C (E105) closer. Measure enclosure air and humidity over a CO2 day with fog, lid closed (issue [#201](https://github.com/Johannes-roth/paludarium/issues/201)). Proposal AA-16, open, waits for this measurement: above approx. 45 °C ventilation slots.
- **Moisture on the boards:** High-impedance inputs (leak at GPB2, GPB3, the inputs of the ATtiny) are sensitive to *leakage currents* through a film of moisture. A film to GND hides a real leak, one to 3.3 V reports one. Neighboring terminals with 12 V difference at the D4184 can be bridged over time. The leak signal counts only after a few seconds of a stable signal (E150, [FW-S44](../software_design/requirements/firmware.md#fw-s44)). Proposal AA-17 (conformal coating), open, waits for the measurement of enclosure air and humidity (E104).


### Connectors between the boards (E229)

Every assembly group has a board of its own, JST-XH cables connect them ([connection table](connection_table.md#boards-and-board-connectors-e229)). A pulled connector gives the safe state by design: the pull-downs and pull-ups of a line sit on the board that receives it. What each connector does when pulled is in the column “Plug pulled” there: loads off, circulation pump on, main switch off. Every connector is labeled with its X number on both boards, a swapped plug is not considered (user, 04.12.2026). **Who notices:** the firmware for X25 (main switch and watchdog feedback, MA3), X28 (CO2 feedback reads Low, G48), X29 (no tach pulses once the fan is fitted, before that the refill fails, FW-S46) and X10, X11, X30 (I²C error on bus 2, E197); the alive-signal monitor (cloud) and a person for X31 (panel dim red like FD07), a person for X26, X27 (matrix) and X6 (encoder does nothing, piezo silent like FE04). A **loose contact** acts like a flickering signal: the enable like FB19, I²C errors (MA1), display glitches. Before two boards are connected for the first time, every board connector is checked pin by pin (connection table, “Checks during assembly”).

**Accepted (user, 02.12.2026, E229):** the level shifters without supply while the matrix has power (FD07). A loose connector between the boards means bigger problems anyway, the fix is to plug it in again.
---

## A · Supply and fusing

| No. | Part | Failure | Consequence in the tank | Who notices? | What protects? | Rating |
|---|---|---|---|---|---|---|
| FA01 | Power supply | delivers nothing | like a power outage | alive-signal monitor (cloud) | water buffers, power supply replaceable without tools | accepted |
| FA02 | Power supply | hiccup on a short circuit (Peltier branch, hard short circuit behind U13, possibly also the small branches, see AA-01) | Device restarts again and again. After a few failed starts in a row ([FW-S19](../software_design/requirements/firmware.md#fw-s19)) only what was switched on last stays locked out until someone clears it at the device: the load of the branch (e.g. the CO2 valve), the main switch only if the short circuit comes with its enable | firmware (note “enable in progress”, E48, E141) | main switch off at restart, lockout of what was switched on last after 3 failed starts (E141) | ok. Whether F3–F6 blow before the power supply is not established (time-delay fuses need approx. 20 ms to 3 s at 4 to 10 times the rated current, [power_supply](power_supply.md#sources)): Proposal AA-01, open, waits for the test “Power supply alone against a fuse” (issue [#190](https://github.com/Johannes-roth/paludarium/issues/190)), then F5/F6 fast-acting or accept deliberately |
| FA03 | Power supply | voltage too high | Heater heats harder (power rises with the square), fan spins faster. The converters tolerate it | nobody | built-in heater thermostat, temperature control | accepted. Checked ([connection table](connection_table.md), A01): The power supply switches off between 12.6 and 16.2 V, Q1 and the other 12 V parts tolerate that |
| FA04 | X1, plug | loose contact | restarts | firmware (counting restarts, [safety](../software_design/firmware/safety.md)) | locking plug (E81) | ok |
| FA05 | X2 and other screw terminals in the 20 A path | loose screw, contact resistance | Terminal gets hot, in the worst case the insulation melts | nobody | terminal for 24 A, stranded wire with ferrules, tighten firmly during assembly and retighten after a few days | accepted (build note MA11) |
| FA06 | C1 bulk capacitor | aged (less capacitance) | Switching on the main switch makes the power supply shut down briefly | firmware (like FA02) | lockout of the main switch after failed starts in a row (E141, [FW-S19](../software_design/requirements/firmware.md#fw-s19)) | ok |
| FA07 | C1 bulk capacitor | short circuit | power supply in hiccup, device dead | alive-signal monitor | – | accepted (rare) |
| FA08 | F2–F6 | blows | a load branch is missing | firmware, depending on the branch: Peltier (fan tach stopped, does not cool), heater (“Heating has no effect”), pumps (ATO timeout), fogger (U13 measures no current, E109), CO2 (the feedback shows “energized”, MA4, G48) | The rest keeps running. With F6 the CO2 feedback switches the main switch off at night, and with it fogger and heater (E102, deliberately accepted) | ok. Whether the fuse blows before the power supply: FA02 |
| FA09 | Fuses | wrong value fitted (too large) | fire protection of the branch is missing | nobody | write the value next to every holder (MA11) | accepted (build note) |
| FA10 | U1 5 V buck converter | off, passes 12 V through | see “Common causes” | | | accepted |
| FA11 | Power paths as wire | solder joint breaks | branch fails or loose contact | like FA08 | | ok |
| FA12 | C2 (electrolytic capacitor of the 5 V circuit) | open or short circuit | open: more interference on 5 V. Short circuit: 5 V circuit collapses like FA10 | open: firmware (restarts, display glitches). Short circuit: alive-signal monitor | – | accepted (rare) |

## B · Main switch and watchdog

| No. | Part | Failure | Consequence in the tank | Who notices? | What protects? | Rating |
|---|---|---|---|---|---|---|
| FB01 | Q1 main switch | shorted | at first nothing, the second layer of protection is silently missing | so far nobody, with MA3 the firmware at start (not in every maintenance, MA9) | switch of every load | Gap → MA3 |
| FB02 | Q1 | does not conduct | heater, CO2, fogger, pumps, Peltier off | firmware (feedback MA3, diagnoses) | – | ok |
| FB03 | Q1 | metal tab touches GND | short circuit behind Q1 at every enable | firmware (FA02) | lockout of the main switch after failed starts in a row (E141, [FW-S19](../software_design/requirements/firmware.md#fw-s19)) | ok. Q1 switches on into a short circuit every time. Whether that stays within the safe operating area is only estimated (AA-04), therefore only a few attempts (E141), test in issue [#193](https://github.com/Johannes-roth/paludarium/issues/193) |
| FB04 | Q2 (ESP32 side) | shorted | The ESP32 **itself can no longer** switch off the main switch, e.g. on an I²C error (MA1) | so far nobody, with MA3 the firmware | watchdog | Gap → MA3 |
| FB05 | Q3 (watchdog side) | shorted | Watchdog can no longer switch off | so far nobody, with MA3 the firmware at a start at which the watchdog does not enable yet. After a software restart the log entry “Self-test incomplete” (E142), then the full self-test in the component test (E143) | ESP32 | Gap → MA3 (E142, E143) |
| FB06 | Q2, Q3 | open | Main switch never turns on | firmware (MA3) | – | ok |
| FB07 | R1 pull-up at the gate | open (e.g. cold solder joint) | After switching off the gate stays charged, Q1 stays on | so far nobody, with MA3 step 5 the firmware | switch of every load | Gap → MA3 |
| FB08 | C3 (gate–drain) | open | no soft start, like FA06 | firmware | bulk capacitor C1 | ok |
| FB09 | C3 | short circuit | Gate connected to the drain: Q1 settles at a drain-source voltage near the threshold, is half on and gets hot (FB19). It can no longer be switched off via GPIO15 | firmware: bus voltage of U13 between approx. 1 and 10.5 V, as soon as a load draws current (E140, from Prio 3). GPB6 shows “on”, the self-test sees nothing | every load switch off individually, without load current Q1 does not heat (E140) | ok with E140. Film capacitor, more likely fails open. Until Prio 3 only the CO2 valve hangs behind Q1 (at most approx. 1.4 W) |
| FB10 | C4 (gate–source) | short circuit | Q1 never turns on | firmware (MA3) | – | ok |
| FB11 | ATtiny | unpowered, missing, regulator U3 off | main switch off | firmware (feedback GPB3, E75) | pull-down R6, also against GPB3 (E210), BOD (E74) | ok |
| FB12 | ATtiny | hangs with the enable on, its output is stuck High, or its program runs on but decides wrongly | watchdog protection silently missing | hang: its own watchdog timer within a fraction of a second, then the firmware (GPB3, alarm) (MA17). Otherwise: the self-test at the start finds only that it enables too early, and only if GPB3 does not show the enable yet (MA3, step 2). An output stuck High skips this step at every start, with only the log entry “Self-test incomplete” (E142) | hang: main switch off until the next heartbeats. Otherwise: the ESP32 itself switches off as long as it is alive | hang: ok with MA17 (E242). Otherwise: open (issue [#371](https://github.com/Johannes-roth/paludarium/issues/371)) |
| FB13 | ATtiny | hangs with the enable off | main switch off, with the reset line active also the ESP32 in reset | firmware (GPB3), shows lockout, and its own watchdog timer resets the ATtiny (MA17) | – | ok |
| FB14 | Heartbeat line (R12) | disconnected | Watchdog resets again and again, then lockout | firmware, alarm | lockout (E45) | ok |
| FB15 | Feedback (R7) | disconnected | Device wrongly shows lockout | a person | – | accepted (safe) |
| FB16 | Q4 (reset) | shorted | ESP32 permanently in reset: loads off, but no display, no alarm from the device | alive-signal monitor | main switch off | accepted |
| FB17 | Q4 | open | Watchdog cannot restart the ESP32, but does switch off | alive-signal monitor (device hangs), the full self-test in the component test (E143) | main switch off | ok with E143 (by hand), in between accepted (MA9) |
| FB18 | U3 (MCP1702) | passes 5 V through | ATtiny keeps running at 5 V and tolerates it, but its High threshold rises to 3.0 V (0.6 × VCC), and the heartbeat arrives at PB2 with approx. 3.0 V: it probably no longer counts it and does not enable, main switch off | firmware (GPB3), shows lockout | – | accepted (safe direction) |
| FB19 | Q1 | **half on** (*linear mode*: acts like a resistor). Causes: enable flickers (e.g. worn ATtiny socket, E114), PWM on GPIO15 through a firmware error, assembly error (BC547 turned around, R2 wrong), C3 shorted (FB09), R1 open | at 2–5 A 5–14 W in Q1, without a heat sink above 150 °C within seconds to minutes | firmware: bus voltage of U13 between approx. 1 and 10.5 V with the main switch enabled, or GPB3 flickers (E140, from Prio 3). GPB6 still shows “on” | GPIO15 off, every load switch off individually, alarm “Main switch faulty” for the voltage at U13, “Watchdog does not enable” for a flickering GPB3 (E195). GPIO15 only as a simple output, never PWM (E140) | ok with E140 |
| FB20 | Feedback divider R63/R64, C16 (GPB6) | R63 open or C16 shorted | GPB6 always reads Low, the self-test reports “Main switch does not turn on” | firmware (MA3), alarm, from HW 3 a warning (E197) | – | ok. GPB6 is only a diagnosis, not a condition for switching on. If GPB6 reads Low while U13 shows voltage, warning “Feedback faulty”, the loads keep running (E144, E197) |
| FB21 | Heartbeat (B10, PB2) | interference creates edges although the CPU hangs: DMA of the matrix and PWM of the piezo (GPIO17, next to GPIO16) keep running, crosstalk on the perfboard. Or GPIO15/16 oscillate, because the firmware sets the RTC clock to “external crystal” | The watchdog takes a hanging ESP32 for alive | nobody | ATtiny counts only pulses with plausible length and spacing, RTC clock internal, GPIO16 not parallel to matrix and piezo lines (E145) | ok with E145 |
| FB22 | C4 (gate–source) | open | When the power supply is plugged in while already running, Q1 conducts for a few milliseconds, the loads twitch briefly. With C4 intact, Q1 stays off or conducts only weakly ([soft start](watchdog_main_switch.md#soft-start)) | nobody | switch of every load, all off at that moment | accepted (harmless) |
| FB23 | ATtiny | inserted the wrong way round (it is replugged before every flashing over USB, E114) | Supply reversed, the ATtiny is probably destroyed, its pins do something undefined: the watchdog never enables (main switch off), it enables without heartbeats (watchdog protection missing), or it holds the ESP32 in reset (loads off, no display) | firmware: lockout shown (GPB3) or step 2 of the self-test at the start (MA3), not if GPB3 shows the enable from the start on (FB12). In reset a person: the device does not start, right after the replugging | pin 1 marked next to the socket, check the notch before switching on (E158, MA11) | accepted (build note) |
| FB24 | MCP23017 GPB3 (feedback) | set wrongly by a firmware error (output High or internal pull-up on) while the ATtiny does not hold PB3 Low: pulled for flashing (E114), unpowered (FB11), in reset or inserted the wrong way round (FB23) | Q3 stays off, R6 holds its base below approx. 0.3 V (E210). With the pull-up on, GPB3 lies between the thresholds (approx. 1.0–1.8 V) and can read “enabled” although the watchdog is missing, then the self-test would skip steps 1 and 2 ([FW-S13](../software_design/requirements/firmware.md#fw-s13)) | firmware: configuration check ([FW-S27](../software_design/requirements/firmware.md#fw-s27), MA6) | values of R5 to R8 (E210) | ok with E210 |

## C · ESP32 and MCP23017

| No. | Part | Failure | Consequence in the tank | Who notices? | What protects? | Rating |
|---|---|---|---|---|---|---|
| FC01 | ESP32 | firmware hangs | Outputs freeze, the PWM hardware keeps running (a dosing pump with a servo signal would keep running) | watchdog: enable gone at once, restart later ([WD-02](../software_design/requirements/watchdog.md#wd-02), [WD-03](../software_design/requirements/watchdog.md#wd-03)) | main switch off, then restart (E43, E45, E111) | ok |
| FC02 | ESP32 | crashes again and again when a load is switched on | loop | watchdog: on a *panic* the ESP32 halts instead of restarting at once ([FW-S18](../software_design/requirements/firmware.md#fw-s18)), the watchdog removes the enable, restarts later and counts (E146) | lockout after N interventions (E45) | ok with E146 |
| FC03 | ESP32 | restarts itself quickly (software restart, shorter than the waiting time of the watchdog) | loads go off briefly at every start | firmware: every unplanned restart is a notice, failed starts in a row lock out what was switched on last (E141), flickering power locks nothing out (E153) | pins high-impedance after the restart | ok ([safety](../software_design/firmware/safety.md), “Flickering power”) |
| FC04 | ESP32 | pin stuck at High (e.g. heater GPIO21) | heater heats all the time | firmware (upper limit, MA8) | main switch, built-in heater thermostat | ok with MA8 |
| FC05 | ESP32 | Wi-Fi load makes the supply dip (*brownout*) | restart | A fast restart after a brownout may not even take 3 s, then the watchdog does not see it. The firmware sees it via the reset reason: an Info, three within 24 h a warning ([FW-S22](../software_design/requirements/firmware.md#fw-s22), E204), a failed start only within the approx. 2 s after a switch-on ([FW-S20](../software_design/requirements/firmware.md#fw-s20), E202). A lockout would not stop the loop | own regulator of the watchdog (E74) | ok with E141 |
| FC06 | MCP23017 | first I²C bus hangs | see “Common causes” | firmware | MA1, MA2 | Gap → MA1 (MA2 implemented) |
| FC07 | MCP23017 | output stuck (driver faulty) | load on the expander cannot be switched off (e.g. CO2) | so far nobody, with MA6 the firmware | main switch | Gap → MA6 |
| FC08 | MCP23017 | resets itself unnoticed (interference on EN) | loads on the expander off, circulation pump on | firmware (reading back the configuration, MA6) | pull-downs | ok with MA6 |
| FC09 | MCP23017 | software restart of the ESP32 | outputs still at the old value | – | firmware sets everything again ([FW-S05](../software_design/requirements/firmware.md#fw-s05)) | ok |
| FC10 | INTA line | dropped since E108 | – | – | The firmware polls the MCP23017 in every loop cycle (MA6) | – |
| FC11 | Board clone (E118) | differs from the original: solder jumper between USB and 5 V pin closed, other 3.3 V regulator (AMS1117 on the delivered board), antenna set to “external” without an antenna, possibly a 32 kHz crystal at GPIO15/16 (FB21) | depending on the difference: power supply feeds into the PC, regulator gets hot, weak Wi-Fi | check items when unpacking ([connection table](connection_table.md), group C) | do not fit it if pins or solder jumper do not match (E118) | ok with check items. Feel the temperature of the 3.3 V regulator after 1 h of Wi-Fi in the enclosure (AA-10, issue [#195](https://github.com/Johannes-roth/paludarium/issues/195)) |
| FC12 | second I²C bus | hangs | RTC, light sensor, EZO-EC, U13 and U14 unreadable, the loads keep running | firmware, warning (E197) | MCP23017 unaffected (MA2), freeing the bus and error counter (E147) | ok (noticed, see “Common causes”) |
| FC13 | Sockets (ATtiny, MCP23017, 74HCT245) and socket headers (DevKitC, modules) | loose contact | depending on the pin: restarts, flickering enable (FB19), I²C errors (MA1), display glitches | firmware via the diagnosis in question | machined-pin socket for the ATtiny (E114, order list), replug while unpowered | accepted |
| FC14 | MCP23017 | a bit of the polarity register IPOL flips (interference) | an input is read inverted, a wet leak or level sensor reads “dry” | firmware (checking the configuration in every loop cycle, MA6) | main switch off, set up again ([FW-S25](../software_design/requirements/firmware.md#fw-s25)) | ok with MA6 (E247) |

## D · Matrix

| No. | Part | Failure | Consequence in the tank | Who notices? | What protects? | Rating |
|---|---|---|---|---|---|---|
| FD01 | Matrix, cable, 74HCT245 | dark | no local display | nobody (the device does not notice) | push and piezo remain | accepted ([device_use](../ux_design/device_use.md)) |
| FD02 | Matrix | row stays on during a crash | 64 times the brightness on one row | watchdog: enable gone at once, restart only later ([WD-02](../software_design/requirements/watchdog.md#wd-02), [WD-03](../software_design/requirements/watchdog.md#wd-03)). On a crash the ESP32 halts (E146), the task watchdog of ESP-IDF turns a hang into a panic | pull-up at OE (E90); on every panic the firmware drives OE High first (E233, [FW-S60](../software_design/requirements/firmware.md#fw-s60)). Open: a stream that stops without a panic ([open_questions](../project/open_questions.md#firmware-and-operation)) | ok |
| FD03 | Power cable of the matrix | short circuit (condensation in the bridge) | so far: whole 5 V circuit collapses, ESP32, watchdog and circulation pump off | so far the alive-signal monitor | with MA5: F8 disconnects only the matrix | Gap → MA5 |
| FD04 | HUB75 pin 8 is GND | level shifter drives against ground | – | – | Measured on 28.10.2026: pin 8 is GND. The address line E and JP1 are dropped since E108, pin 8 is also connected to GND on board D (D15) | ok |
| FD05 | Matrix without 3.3 V (3.3 V regulator off, or DevKitC pulled while powered) | R20 no longer holds OE high, the level shifters keep running at 5 V | One row lights brightly all the time, up to approx. 2 A. Light in the bedroom, the panel can be damaged if it lights for longer | a person. Silent in the device (the piezo is connected to the ESP32) | Operating note: disconnect the device from power briefly, unplug X5, plug it back in, the circulation pump keeps running (E116). Plug and unplug the DevKitC only when unpowered (D14) | accepted (E116) |
| FD06 | Ribbon cable W2, plug X4 | disconnected or loose contact | OE pulled High by the pull-up on the panel (5.1 V measured), panel dark `[breadboard]` | a person | – | accepted (not dangerous for the animals). Checked on the breadboard (AA-12, issue [#197](https://github.com/Johannes-roth/paludarium/issues/197), 02.12.2026): with the cable pulled out of the IN connector of the panel it stays dark. Not tested: plug X4 pulled on board D (cable hanging open at the panel) and a loose contact; dark there too is plausible, because the pull-up sits on the panel |
| FD07 | Plug X27 (supply of the level shifters) | pulled or loose while the matrix has power over X5 | The unpowered 74HCT245 pull OE Low through their protection diodes: the panel lights dim red/orange, no extra current `[breadboard]` | a person | – | accepted (user, 02.12.2026, E229): plug it in again. Seen on the breadboard on 02.12.2026 when the supply of the level shifters was switched off first ([#138](https://github.com/Johannes-roth/paludarium/issues/138)) |

## E · HMI

| No. | Part | Failure | Consequence in the tank | Who notices? | What protects? | Rating |
|---|---|---|---|---|---|---|
| FE01 | Encoder | bounces, reports turns without being operated | focus jumps | a person | A press triggers only the labeled button that has the focus (E61), risky functions only in maintenance (E51) | accepted |
| FE02 | Encoder push button | stuck pressed | a single press is detected (edge) | a person | | accepted |
| FE03 | Encoder cable (X6, board C ↔ E) | short circuit | signal line reports pressed or turned. A short to pin 2 (piezo supply) holds encoder A High, while the encoder contact closes up to approx. 50 mA flow through it | a person | R29 limits the piezo supply, 10 kΩ before the ESP32 (R24) | accepted |
| FE04 | Piezo | silent | no local alarm | nobody | push, matrix. Test alarm in the web app (E27) shows it | accepted |
| FE05 | Cable X6 to the bridge, piezo supply | short circuit | Piezo silent like FE04. R29 limits the current to approx. 50 mA, with the 12 V option to approx. 60 mA, the 5 V circuit stays unaffected | nobody | R29 in the positive line, on board C before X6 (E229, [connection table](connection_table.md), E06–E09) | accepted (like FE04) |

## F · Sensors

| No. | Part | Failure | Consequence in the tank | Who notices? | What protects? | Rating |
|---|---|---|---|---|---|---|
| FF01 | DS18B20 (one) | wrong value, 85 °C, −127 °C, cable disconnected | – | firmware (disagreement, invalid values, E70), warning ([FW-D01](../software_design/requirements/firmware.md#fw-d01)) | heating disabled | ok |
| FF02 | DS18B20 (both) | slip out of the water together | Probes measure air (room colder than water), heater heats up to its thermostat (up to 28.5 °C) | nobody | separate mounting (E70), built-in heater thermostat | accepted ([safety](../software_design/firmware/safety.md)) |
| FF03 | DS18B20 | short circuit in the cable | bus of the probe dead, with MA5 only this probe | firmware (FF01) | own pin per probe (E70), 47 Ω in the supply (MA5) | ok |
| FF04 | Heat-sink sensor | fails | fan control blind | firmware (invalid value) | Peltier off | ok |
| FF05 | Level sensor 1 | reports wet all the time (biofilm, broken wire, IR LED faulty) | no refilling, level falls | firmware (no refilling for too long, [FW-S50](../software_design/requirements/firmware.md#fw-s50), E32) | Mistflow switches itself off when running dry | ok |
| FF06 | Level sensor 1 | reports dry all the time (electronics faulty) | pump runs | firmware (overfill sensor, plausibility, timeout) | run-time limit, reservoir volume (E7) | ok |
| FF07 | Level sensor 2 | reports dry all the time | overfill protection silently missing | nobody | target-level sensor, run-time limit, reservoir volume | accepted (second fault needed) |
| FF08 | Level sensor | short circuit in the cable | so far the 5 V circuit collapsed, with MA5 only this sensor (then reads dry or wet) | firmware (plausibility) | 47 Ω in the supply (MA5) | ok with MA5 |
| FF09 | Leak sensor | reports wet without a leak (condensation) | ATO and fertilizer stop. Since E110 the fogger keeps running, the alarm page offers “Stop fogger” in case the water does come from the fog | firmware, alarm | – | accepted (E79, E110) |
| FF10 | Leak sensor | without supply, silent | leak is not reported | nobody | slots in the backpack bottom, component test with a wet finger (E178) | accepted (E79, E178) |
| FF11 | RTC | coin cell empty, crystal stopped | after a restart wrong time, day start via the fallback time at the wrong time, CO2 possible at night | so far nobody | with MA7: flag for an oscillator stop in the DS3231 (E119), time only with a valid flag or time from the network, a set flag gives the reminder to replace the coin cell (E217) | Gap → MA7 |
| FF12 | EZO-EC | wrong value (e.g. fouled probe) | water change reminder wrong, false warning or alarm, the alarm also at night with the piezo | plausibility | not safety-critical (E35) | accepted (E217 (2)) |
| FF13 | Light sensor | wrong value, cable shorted | Matrix dimmed wrongly. On a short circuit of the data lines only the second I²C bus hangs (FC12, E108) | firmware | MA2, 47 Ω in the supply (MA5) | ok (FC12) |
| FF14 | Level sensor | only the supply is missing (47 Ω open, VCC core disconnected) | What the output does then is unclear. If sensor 2 reads “dry”, the overfill protection is silently missing | nobody | target-level sensor, run-time limit, reservoir volume, internal pull-ups at GPB0/GPB1 as a reserve to R36/R37 (E148) | accepted (second fault needed, like FF07, E148). Test: disconnect only VCC and read GPB0/GPB1 (issue [#198](https://github.com/Johannes-roth/paludarium/issues/198)) |
| FF15 | Leak sensor | does not detect a drop: when wet, the output may not get above 2.64 V, the switching threshold of the MCP23017 (S4-09) | a small leak stays unnoticed | nobody | measuring criteria in F12 (dry below 0.66 V, wet above 2.64 V at GPB2), drop test (issue [#142](https://github.com/Johannes-roth/paludarium/issues/142)) | open, measurement. What happens if this is not met, decide after the measurement (E104) |

## G · Loads

| No. | Part | Failure | Consequence in the tank | Who notices? | What protects? | Rating |
|---|---|---|---|---|---|---|
| FG01 | M1 (CO2 switch) | shorted | valve open all the time, also at night: **CO2 overdose** | so far nobody (no pH probe, E33), with MA4 the firmware | conservative needle valve (E7), with MA4 main switch off | Gap → MA4 |
| FG02 | CO2 valve | stuck open mechanically | like FG01 | nobody (electrically everything looks right) | needle valve | accepted ([safety](../software_design/firmware/safety.md)) |
| FG03 | CO2 valve, cable | cable disconnected, coil open | No CO2. Because the feedback then shows “energized”, it switches the main switch off at night, and with it fogger and heater (G48) | with MA4 the firmware (CO2− is then at Low) | – | ok with MA4, shutdown at night deliberately accepted (E102, E104) |
| FG04 | CO2 valve | coil shorted | F6 blows, the feedback then shows “energized”, at night main switch off (G48) | firmware (MA4) | F6 | ok, shutdown at night deliberately accepted (E102). Whether F6 blows before the power supply: FA02 |
| FG05 | D4 flyback diode | fitted with reversed polarity | short circuit through D4 when opening, F6 blows | firmware (MA4, like FG04), a person (CO2 never runs) | F6 | ok (build note) |
| FG06 | M2 (fogger switch) | shorted | Fogger runs all the time: heat into the water (it draws up to 24 W and cools itself through the tank water, [fogger](actuators/fogger.md)), fog at the electronics, more evaporation | firmware: U13 measures current although the fogger should be off (E109), upper limit (MA8: recurring alarm). A person (fog runs all the time) | main switch, as long as no cooling is running (MA8), dry-run protection of the Mistflow. If the cooler runs, it works against it | ok with MA8 and MA10 |
| FG07 | Boost converter U11, fogger, cable | off or faulty, cable disconnected | No fog. Since E104 the plants count: Without fog they die within half a day to a whole day | firmware: U13 measures no current or too little (E109), alarm | – | ok with MA10 |
| FG08 | M3 (circulation pump) | shorted | Pump cannot be switched off in maintenance, may run dry during a water change | a person (stands in front of it), firmware (U14 measures current in maintenance, E109) | – | accepted |
| FG09 | Circulation pump, M3, cable | pump stopped (motor faulty, cable disconnected, M3 open, F7 blown) | no circulation: less oxygen, filter bacteria suffer, cascade and fog stop, heat from the heater spreads badly | firmware: U14 measures no current or too little (E109), alarm | – | ok with MA10 |
| FG10 | Circulation pump, cable | short circuit in the cable (in the water) | so far the 5 V circuit collapsed, with MA5 only the pump off | firmware (U14, like FG09) | F7 (MA5), whether it blows: MA5 | ok with MA5 and MA10 |
| FG11 | Dosing pump, driver | runs by itself (faulty) | runs only as long as its own switch is on, that is in its dosing window | ATO: water level. Fertilizer: nobody, but limited | own switch per pump (E96, V67) | ok |
| FG12 | Q9 / Q11 (pump switch) | shorted | Pump is powered all the time, but runs only with a servo signal | nobody | servo signal, main switch | accepted (second fault needed) |
| FG13 | Dosing pump | servo signal fails or stays High | pump stops (probably, check on the part) | – | switch off when the time is up | ok, check item in issue [#170](https://github.com/Johannes-roth/paludarium/issues/170) |
| FG14 | ATO pump | runs longer than intended (firmware error, sensor) | overfilling | overfill sensor, run-time limit | reservoir volume (E7) | ok |
| FG15 | Hose | slips off | liquid in the backpack | leak sensor (E79) | pumps stop, slots in the bottom | ok |
| FG16 | U12 (pump buck converter) | passes 12 V through | pump driver probably faulty, pump possibly too fast | ATO: water level. Fertilizer: nobody | switch per pump, servo signal | accepted (rare) |
| FG17 | M4 (heater switch) | shorted | heater heats all the time | firmware (upper limit, MA8: recurring alarm) | main switch, as long as no cooling is running (MA8), built-in heater thermostat (up to 28.5 °C) | ok with MA8 |
| FG18 | Heater | without water (only in an almost empty tank, it lies at the bottom) or without flow (circulation pump stopped) | without water: may overheat. Without flow: heats only the still water around it | without flow: firmware (U14, FW-S40). Without water: nobody | heating only while the circulation pump runs ([FW-S32](../software_design/requirements/firmware.md#fw-s32)), built-in heater thermostat | ok, without water accepted (E216) |
| FG19 | Heater, cable | short circuit, wet | F3 blows | firmware (“Heating has no effect”) | F3 | ok |
| FG20 | M5 / H-bridge (Peltier) | shorted, cooling | water cools all the time, in winter possibly below room temperature | firmware (heat sink hot although Peltier and fan off, MA12) | main switch | ok with MA12 |
| FG21 | H-bridge (stage 4) | stuck at heating | heats without its own thermostat | firmware (upper limit MA8, since no cooling is running; heat sink cold although Peltier off, MA12) | main switch only | accepted ([project_plan](../project/project_plan.md), Stage 4) |
| FG22 | Fan | stopped | hot side of the Peltier overheats | firmware (tach, heat-sink sensor) | Peltier off | ok |
| FG23 | Q13 (fan PWM) | shorted | PWM Low all the time, fan stopped | firmware (tach) | Peltier off | ok |
| FG24 | F7 | wears out from the inrush currents of the circulation pump and blows at some point when switching on (S4-11) | pump stops until the fuse is replaced | firmware (U14, E109) | check item in G14: switch 50 times on the breadboard | ok (noticed) |
| FG25 | Fogger (Mistflow) or boost converter | overload between approx. 3.2 and 5 A, or the output of the boost converter collapses below 12 V (then the current flows past its 5 A limit) | F4 takes long to blow or does not blow at all, the shunt of U13 (0.1 Ω, 2 W) gets hot | firmware: U13 above approx. 3 A for longer than approx. 5 s, or a value at the top end of the measuring range (E115) | fogger off (GPA1 Low), alarm, on again only via the alarm page (MA13) | ok with MA13 |
| FG26 | Fogger branch behind U13 | hard short circuit | power supply in hiccup, the device restarts, Q1 stays off | firmware (FA02) | lockout of the fogger after failed starts in a row (E48, E141, [FW-S19](../software_design/requirements/firmware.md#fw-s19)). The shunt sees only short current pulses and if need be acts like a second fuse | accepted (E115) |
| FG27 | U13, U14 (INA219) | module does not answer | load keeps running, only the measurement is missing | firmware: warning for U13 (E197), alarm for U14, because then nothing watches the circulation pump (E206) | – | ok |
| FG28 | U13, U14 | shunt broken | load stops | firmware (no current, voltage missing), alarm | – | ok |
| FG29 | U13, U14 | shows wrong values | false alarm or overlooked standstill | firmware: value does not change when switching on and off, current with the load switched off. Component test | – | ok |
| FG30 | U13, U14 | holds the second I²C bus | RTC, light sensor, EZO-EC and both measurements unreadable | firmware, warning (FC12) | MCP23017 and loads unaffected (E108) | ok |
| FG31 | U13, U14 | short circuit on the module (moisture) | F4 or F7 blows, the load stops | firmware (no answer or no current), alarm | F4, F7 | ok |
| FG32 | U13, U14, connector | solder bridge between the pad VIN− and SDA (next to each other in the 2.54 mm pitch), or the XH pin header soldered in offset by one hole (pin 4 on VIN−) or turned. The JST-XH plug itself cannot be offset by one pin, VIN−, VIN+ have no pin (E230). A check at the module alone does not find the offset header: there VIN− and SDA stay unconnected | 12 V (U13) or 5 V (U14) on the second I²C bus: ESP32, RTC, light sensor and U14 can die | – | Pin 1 of the header in the hole VCC. Before switching on for the first time, measure through the plugged-in cable from X32/X33 on board G, the load current runs through the screw terminal (E230, MA15) | accepted with build note (E230) |
| FG33 | D4184 (M1–M5), power ground | VIN− of the module or the run A18 loose | With a single-core control line (E122) the load simply stays off. With a second core to signal ground, the whole load current (fogger 2.2 A, later Peltier 6.5 A) would flow through the thin control core: The load would keep running, the core would get hot | firmware: U13 (fogger), CO2 feedback (MA4), diagnosis of the load (heater, Peltier) | control line only TRIG, the GND terminal of the control input not connected to signal ground (MA14) | ok with MA14. Measuring in issue [#191](https://github.com/Johannes-roth/paludarium/issues/191) |
| FG34 | Feedback divider R65/R66, C17 (GPA6) | R65 open or C17 shorted | GPA6 always reads Low, that is “energized” | firmware (MA4): The check runs in both directions, alarm | – | ok. At night the fault switches off the main switch (like G48, deliberately accepted) |
| FG35 | C14 (electrolytic capacitor of the pumps) | open or short circuit | open: voltage dip at start-up, pump stutters. Short circuit: U12 delivers nothing, pumps stop | ATO: timeout. Fertilizer: nobody | – | accepted |
| FG36 | D4 flyback diode | open | voltage spike when the valve closes, M1 can become shorted over time (FG01) | firmware (MA4), as soon as M1 is faulty | – | ok with MA4 |
| FG37 | Q8, R40, R42 (cut-off of the circulation pump) | Q8 shorted, R40 open or R42 open | Q8 shorted or R42 open (base floats): pump off. R40 open: TRIG without pull-up, pump probably off. Q8 open: pump cannot be switched off in maintenance (like FG08) | firmware (U14, E109) | – | ok (noticed) |
| FG38 | X15, X16 (DC barrel connectors CO2 and fogger) | plugged in swapped (same connector 5.5 × 2.1 mm) | The CO2 valve would get 24 V in fog sessions and would get hot, the Mistflow would get 12 V in the CO2 time. CO2 flows at the wrong time | a person (CO2 bubbles while fogging, no fog) | labeling of cables and sockets (E80) | accepted (build note) |
| FG39 | X18, X19 (pump connectors ATO and fertilizer) | plugged in swapped (same 3-pin connector, same pump type) | A refill operation pumps fertilizer instead of RO water, up to 150 ml ([FW-S46](../software_design/requirements/firmware.md#fw-s46)) into approx. 12 L, probably deadly for the shrimp. The fertilizer pump doses RO water | nobody: the level rises as expected | labeling of connectors, cables and pumps (E211) | accepted (build note MA11) |
| FG40 | Hoses of the two dosing pumps | swapped at the base or at the pump (same hose, same pump) | as FG39 | nobody | labeling of the hoses (E211) | accepted (build note MA11) |
| FG41 | Cable of a dosing pump (X18, X19, `+6V_P`) | short circuit in the cable or at the pump (moisture in the backpack bottom) | Only while Q9 or Q11 is on: U12 limits the current (short-circuit protection without figures from Pololu), F5 in front of U12 does not blow. Q9 or Q11, the JST-XH socket (3 A) and the thin cable carry what U12 delivers. Refilling or fertilizing stops | firmware: for the ATO pump the level does not rise (ATO error, [FW-S46](../software_design/requirements/firmware.md#fw-s46)), for the fertilizer pump nobody | – | open: test “Short circuit at an outgoing external connection” (issue [#163](https://github.com/Johannes-roth/paludarium/issues/163)) and N1 in [open_questions](../project/open_questions.md) |
| FG42 | Reservoirs for RO water and fertilizer | put on the wrong base when refilling (inserted blind) | as FG39 | nobody | each reservoir fits only on its own base (E216, [reservoirs](../industrial_design/reservoirs.md)) | ok |

---

## Measures

| | Measure | Kind | Where |
|---|---|---|---|
| **MA1** | Procedure on I²C errors: main switch off, disable ATO and fertilizer, free the bus, if need be reset via the watchdog. If the bus stays dead: main switch off and alarm, no degraded mode | Firmware | [FW-S25](../software_design/requirements/firmware.md#fw-s25) |
| **MA2** | Second I²C bus for RTC, light sensor, EZO-EC and the current sensors, fixed on GPIO4/5. On the first bus only the MCP23017 | Hardware, implemented | E100, E108 |
| **MA3** | Feedback of the main switch (divider to GPB6) and self-test in five steps at every start, by hand in the component test. If step 1, 2, 3 or 5 fails: warning, operation continues, if step 4 fails: alarm (E110, E197). After a software restart steps 1 and 2 only if the watchdog does not enable yet, otherwise the log entry “Self-test incomplete” (E142). Full test with reset via Q4 by hand in the component test (E143) | Hardware + firmware | E101, E110, E142, E143, connection table B20, [FW-S13](../software_design/requirements/firmware.md#fw-s13), [FW-S15](../software_design/requirements/firmware.md#fw-s15) |
| **MA4** | Feedback of the CO2 switch (divider from `CO2−` to GPA6): it shows whether the valve is energized. **The check always runs**, also with the CO2 function switched off and in maintenance, the valve cable stays plugged in during a cylinder change (E102). If it does not match, CO2 stays off until the user re-enables it: alarm, a warning if it shows “unpowered” although the valve should be open (E197). If it shows “energized” although the valve should be closed: main switch off, during the time in which CO2 is supposed to run anyway only at the end of that time (E110) | Hardware + firmware | E102, E110, connection table G48, [FW-S29](../software_design/requirements/firmware.md#fw-s29) |
| **MA5** | Own fast-acting fuses for circulation pump (F7) and matrix (F8), 47 Ω in the supply of every sensor with an external cable | Hardware | E103 |
| **MA6** | Read back the outputs of the MCP23017 (pin state against target value) and check its configuration, in every loop cycle. Deviation: main switch off, alarm | Firmware | [FW-S27](../software_design/requirements/firmware.md#fw-s27) |
| **MA7** | The time of day is valid only with a valid flag in the DS3231 (oscillator kept running, E119) or with time from the network. Without a valid time of day the day starts only on a real signal, never via the fallback time. A set flag gives the reminder to replace the coin cell (E217) | Firmware | [FW-S28](../software_design/requirements/firmware.md#fw-s28) |
| **MA8** | Upper limit of the water temperature: heater and CO2 disabled, alarm, main switch off **unless cooling is running at that moment**. If the room is the cause, the main switch goes on again, so that refilling and fogger keep running. **The fogger is never disabled.** Covers a shorted heater or fogger switch (recurring alarm), without a false alarm when the water gets warmer with the room in summer (E105) | Firmware | [FW-S33](../software_design/requirements/firmware.md#fw-s33) |
| **MA9** | Check the watchdog only at start (MA3), by hand in the component test. A failure between two starts is accepted, except a hang of its program (MA17) | decided | E101, E242 |
| **MA10** | Detect a standstill of fogger and circulation pump: current sensors U13 (fogger, behind F4) and U14 (circulation pump, behind F7) on the second I²C bus. The firmware learns the usual current and reports too little, too much and current with the load switched off | Hardware + firmware, implemented | E109, connection table G07, G14, [FW-S40](../software_design/requirements/firmware.md#fw-s40) |
| **MA11** | Build notes: stranded wire in screw terminals with ferrules, retighten the terminals in the 20 A path after a few days, write the fuse value next to every holder, check the polarity of the electrolytic capacitors and of the flyback diode. Mark pin 1 next to the ATtiny socket, check the notch of every IC in its socket (E158). Label X18, X19, the pump cables, the pumps and their hoses “ATO” and “FERT” (E211). GPIO16 → R12 not parallel to matrix and piezo lines (E145), I²C cables not in a bundle with the HUB75 cable (E147) | Assembly | connection table, groups A and B |
| **MA12** | Stuck Peltier: If it is off, the fan also stops after the run-on. If the heat sink still gets hot, it runs unintentionally: main switch off, alarm. In heating mode (stage 4) correspondingly, if it gets clearly colder than the room (E106) | Firmware, from stage 3 | [FW-S37](../software_design/requirements/firmware.md#fw-s37) |
| **MA13** | Overcurrent at the fogger: If U13 measures too much current for a few seconds, or a value at the top end of the measuring range, fogger off and alarm, locked until “Re-enable” on the device or in the web app | Firmware | E115, E192, [FW-S42](../software_design/requirements/firmware.md#fw-s42) |
| **MA14** | Control line of the D4184 single-core (only TRIG), do not connect the GND terminal of the control input to signal ground | Assembly | E122, connection table group G |
| **MA15** | INA219 modules: JST-XH 4-pin in VCC, GND, SCL, SDA with pin 1 in the hole VCC, holes VIN−, VIN+ empty, watch out for solder bridges. Before switching on for the first time, with the cable plugged in, measure continuity from X32 (U13) and X33 (U14) on board G to the holes of the module: pin 1 to VCC, 2 to GND, 3 to SCL, 4 to SDA, and none of the four to VIN− or VIN+. This finds a solder bridge, an offset or turned header and a wrong cable | Assembly | E230 |
| **MA16** | Matrix without 3.3 V: operating note (disconnect the device briefly, unplug X5, plug it back in, the circulation pump keeps running), plug in the DevKitC only when unpowered | accepted, operating note | E116, connection table D14 |
| **MA17** | The ATtiny resets itself when its own program hangs: internal watchdog timer, always on through a fuse | Program of the watchdog | E242, [WD-13](../software_design/requirements/watchdog.md#wd-13), [WD-09](../software_design/requirements/watchdog.md#wd-09) |

After the measures, no dangerous consequence is left with “nobody”, except for the deliberately accepted cases: both temperature probes out of the water at the same time (FF02), CO2 valve mechanically open (FG02), watchdog fails between two starts (MA9), 5 V converter passes 12 V through (FA10), dosing pumps swapped at the connector or the hoses despite the labeling (FG39, FG40), heater without water in an almost empty tank (FG18, E216). The circulation pump (FG09) has been monitored since E109.

**Open, waiting for a decision:** an output of the ATtiny stuck High, or a program that runs on but decides wrongly, stays unnoticed beyond the next start too (FB12, issue [#371](https://github.com/Johannes-roth/paludarium/issues/371)).

**Still open, each waiting for a test or a measurement** (none of them “high”, [15_review_protokoll](../archive/15_review_protokoll.md)): small fuses and hiccup (FA02, AA-01), heat in the enclosure (AA-16), conformal coating (AA-17), leak sensor does not detect a drop (FF15, S4-09). The other proposals from the second look are decided (E140–E150).

## Next steps

Step 3 (Checklist by error classes) and Step 4 (Second look from outside) are done, the second look at this file on 31.10.2026 as well ([15_review_protokoll](../archive/15_review_protokoll.md)). Its proposals were decided on 09.11.2026 (E140–E150). AA-01, AA-16 and the conformal coating from AA-17 wait for tests on the breadboard ([open_questions](../project/open_questions.md), “Review”), then update this file accordingly. If a part is added or replaced: “When steps are repeated” in [review](../project/review.md).
