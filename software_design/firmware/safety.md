---
type: topic
status: current
description: Three safety layers with an external watchdog and deliberately accepted residual risk, plus the failure scenarios for the whole system.
decisions: [E6, E7, E9, E33, E45, E58, E110, E111, E153, E155]
---
# Safety

## Three safety layers

| Safety layer | What | Protects against |
|---|---|---|
| **1 · Software** | Interlocks, plausibility, run-time limits, redundancy | Faulty sensors, wrong values |
| **2 · Independent supervisor** | External watchdog + main switch in series in front of the critical loads | Firmware hangs, boot loop, shorted MOSFET |
| **3 · Passive physics** | Fixed built-in heater thermostat (E71), limited ATO stock, throttled CO2 | Faults that software and electronics together do not catch |

### The external watchdog

Dead man's switch principle (like the pedal of a train driver): The ESP32 regularly gives a small external chip a pulse. If the pulse is missing, the chip at once no longer enables the main switch and restarts the ESP32 a little later ([WD-02](../requirements/watchdog.md#wd-02), [WD-03](../requirements/watchdog.md#wd-03)). In normal operation the pulse never pauses ([FW-S08](../requirements/firmware.md#fw-s08), E111, details in [watchdog_main_switch](../../hardware_design/watchdog_main_switch.md)).

- **Why external?** The internal watchdog sits in the same chip and can be affected as well in a strange state (voltage dip, hanging in boot). In addition it only restarts and does not switch off any loads. The external one keeps the loads off also during restart and boot loop.
- **Important:** Do **not send the pulse blindly by timer**, but only after a clean loop cycle of the main loop (sensors read, plausibility checked, actuators set). Otherwise the firmware is “alive” for the watchdog although the control hangs ([FW-S06](../requirements/firmware.md#fw-s06)).
- **Fail-safe:** If the supervisor itself fails, the loads are off.
- **Lockout:** After too many interventions the main switch stays locked out until you clear it **on the device** (E45, E53), also across a power outage ([WD-06](../requirements/watchdog.md#wd-06), [WD-07](../requirements/watchdog.md#wd-07)). The ESP32 reads along whether the watchdog gives its enable, and shows the lockout (E75, [FW-S11](../requirements/firmware.md#fw-s11)).

### Deliberately accepted residual risk

A firmware that runs, sends heartbeats and still controls wrongly is not caught by safety layer 2. For ATO and CO2 the physics takes effect (safety layer 3). **For overheating via the water there is only one coarse barrier outside the firmware:** the fixed built-in heater thermostat (26 °C ± 2.5 °C, in the worst case takes effect only at 28.5 °C, E71). For Peltier heating there is none, a protection for it is open ([open_questions](../../project/open_questions.md), “Peltier heating: overtemperature protection and flow”). If both water probes fail, the upper limit of the firmware sees nothing: there is an alarm ([FW-D01](../requirements/firmware.md#fw-d01)), but a heater switch that is shorted at the same time is limited only by the built-in thermostat (E204). The same holds above 27 °C with power that flickers with restarts less than 5 min apart: every start restarts the dead time of the Peltier, which counts as running cooling ([FW-S33](../requirements/firmware.md#fw-s33)), so the main switch never opens (V104). The same with water probes that both drop out again and again: after every dropout the dead time starts again (E217 (4)), and while both are invalid the upper limit sees nothing anyway (E204). A bimetal thermal switch was deliberately rejected (V6 in [decisions](../../project/decisions.md)). Both temperature probes are read by the same firmware. Consequence: The heating logic must be clean and well tested. A second microcontroller can be retrofitted later (idea in [open_questions](../../project/open_questions.md#ideas-for-later)).

**CO2 overdose (E33, E155):** The device does not detect it itself, because it has no pH sensor. Electrical faults are caught by the CO2 feedback (E102), a hanging firmware by the main switch (safety layer 2). Against a valve stuck open mechanically only the needle valve protects (safety layer 3). It is therefore set so that even continuous operation, valve open day and night, is harmless, checked on the prototype before CO2 runs unattended (E155).

**Circulation pump after a restart (E58, E154):** If the firmware hangs in the middle of a water change, the watchdog restarts it. Maintenance survives the restart ([FW-S24](../requirements/firmware.md#fw-s24)), but during booting the circulation pump runs for a few seconds, because its safe state is “on”.

**Feedback of the CO2 switch (E102, E267):** If the feedback of the CO2 switch shows “powered” while the valve should be closed, also within the CO2 time, the main switch goes off at once ([FW-S29](../requirements/firmware.md#fw-s29)), and with it fogger, heater and Peltier. This also happens with harmless causes (valve cable off, coil open, F6 blown), the firmware cannot tell them apart from the shorted switch ([connection table](../../hardware_design/connection_table.md), G48).

**Matrix without 3.3 V (E116):** If the 3.3 V regulator of the DevKitC fails or the DevKitC is pulled out while powered, one row of the matrix can light up brightly permanently. Harmless for animals and plants, the circulation pump keeps running. Operating note in [device_use](../../ux_design/device_use.md).

## Failure scenarios

| Scenario | What happens | Protection |
|---|---|---|
| Short power outage | Everything stops. The water buffers the temperature for hours | Clean restart, **nothing is made up** ([FW-S03](../requirements/firmware.md#fw-s03)), the downtime is reported ([FW-S04](../requirements/firmware.md#fw-s04)). The alive-signal monitor in the cloud warns after 15 min (E170) |
| Flickering power | Constant restarts, stress for the Peltier | No degraded mode of its own (E153): flickering power locks nothing out, a brownout without a switch-on shortly before is not a failed start ([FW-S19](../requirements/firmware.md#fw-s19)), watchdog interventions count (E45), every unplanned restart is a notice ([FW-S21](../requirements/firmware.md#fw-s21)), repeated ones a warning ([FW-S22](../requirements/firmware.md#fw-s22)). After every start the Peltier waits for its dead time ([FW-S36](../requirements/firmware.md#fw-s36)) |
| Firmware hangs or crashes | Control stands still | External watchdog: loads off, restart a little later ([WD-02](../requirements/watchdog.md#wd-02), [WD-03](../requirements/watchdog.md#wd-03)); a crash halts so that the watchdog counts it ([FW-S18](../requirements/firmware.md#fw-s18)). The breathing pixels of the matrix stop moving. The circulation pump keeps running (E58) |
| Faulty update | Device no longer starts | Two firmware partitions with automatic rollback ([FW-S23](../requirements/firmware.md#fw-s23)) |
| Heating stays on | Overheating | Main switch, fixed built-in heater thermostat (at the latest at approx. 28.5 °C, E71). For Peltier heating only the main switch |
| **ATO pump stays on** | **Flooding** | Overfill sensor, run-time limit ([FW-S45](../requirements/firmware.md#fw-s45), [FW-S46](../requirements/firmware.md#fw-s46)), main switch, reservoir smaller than the free space in the tank |
| ATO sensor dirty | Pump never refills, water level drops unnoticed | Warning when refilling stays away ([FW-S50](../requirements/firmware.md#fw-s50)), monthly cleaning |
| Water level still drops far | Mistflow switches off (own dry-run protection), after that the circulation pump runs dry and is damaged | ATO diagnostics; a stopped circulation pump also disables the heater ([FW-S32](../requirements/firmware.md#fw-s32)) |
| Water change, water level deliberately low | Circulation pump could run dry | Maintenance mode stops it ([FW-S53](../requirements/firmware.md#fw-s53)), advance warning before the end (E56). Maintenance survives a restart ([FW-S24](../requirements/firmware.md#fw-s24)) |
| Power supply fails | Like a power outage | Power supply external and replaceable without tools; the alive-signal monitor in the cloud warns (E170) |
| **CO2 valve stays open** | **Danger to life for animals** | Throttled flow, main switch. The device does not detect it, because it has no pH sensor (E33, [ph](../../hardware_design/sensors/ph.md)) |
| CO2 cylinder empty | Plants get no CO2, harmless for animals | Accepted: noticed at the weekly pH measurement and at the glance at the bubble counter, the platform reminds to check the cartridge ([BE-R04](../requirements/backend.md#be-r04), E172) |
| Fan fails | Warm side of the Peltier overheats | Monitor the tach, switch off the Peltier ([FW-S38](../requirements/firmware.md#fw-s38)) |
| Sensor faulty or contradictory | Wrong control | Redundancy, plausibility, safe state |
| Water runs out of the tank | Empty tank | Conspicuously frequent refilling ([diagnostics](diagnostics.md)), ATO limited by the size of the reservoir (E7). No wired sensor under the tank (V58), optionally an Apple Home sensor ([apple_home](../apple_home.md)) |
| I²C bus hangs | Outputs of the MCP23017 freeze, water level and leak unreadable | Main switch off, ATO and fertilizer disabled, reset via the watchdog. If the bus stays dead: main switch off and alarm, no degraded mode ([FW-S25](../requirements/firmware.md#fw-s25), V68) ([failure analysis](../../hardware_design/failure_analysis.md), MA1). Only the MCP23017 is on the first bus, RTC, light sensor, EZO-EC and both current sensors are on the second (E100, E108) |
| Water in the device (hose came off, condensation, bridge leaking) | Water on the electronics | Design of the backpack (E78). Leak sensor in the backpack bottom (E79): it stops ATO and fertilizer pump with an alarm, also during maintenance, and they start again only after “Re-enable”. The fogger keeps running, the alarm page offers “Stop fogger” in case the water comes from the fog (E110). Heater, Peltier and circulation pump keep running, the main switch stays untouched ([FW-S44](../requirements/firmware.md#fw-s44), V57) |
| Reservoir leaking (valve, glued joint) | RO water or fertilizer leaks out at the reservoir location | The reservoir holds little (E7). No leak sensor at the reservoir location (V58) |
| Wi-Fi or internet gone | No logging, no push notifications | Device keeps working, buffers, escalates locally |
| Backend down | No logging, no reminders | Device keeps working; escalation for lack of response up to the piezo (sounder in the device, [sound_design](../../ux_design/sound_design.md)) |
| Apple TV down | Light does not switch, no wake-up signal | Day start via the fallback time or by hand in the web app; diagnosis “Light should be on, but dark” |
| Human forgets something | E.g. maintenance mode stays on | Everything manual has an expiry time ([FW-S56](../requirements/firmware.md#fw-s56)) |

Gone through part by part in the [failure analysis](../../hardware_design/failure_analysis.md).

**After every fault:** Defined state, look at the clock, note the downtime and report it, then continue normally. Do not make up missed actions, e.g. not three fertilizer doses at once ([FW-S03](../requirements/firmware.md#fw-s03), [FW-S04](../requirements/firmware.md#fw-s04)).
