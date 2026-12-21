---
type: topic
status: current
description: "Diagnostics following the pattern “action → expected effect → time window”, short-term on the device and long-term in the cloud."
decisions: [E10, E11, E33, E70, E101, E102, E109, E110, E161, E168]
---
# Diagnostics (virtual sensing)

**Pattern:** action → expected effect → time window → diagnosis if the effect fails to appear.

The device does not just measure, it understands what its measurements mean. That is the strongest difference from stand-alone solutions.

## Short-term, on the device

The diagnoses on the device and their time windows are requirements, those that switch something off in section S, the others in section D of the [firmware requirements](../requirements/firmware.md#d--diagnostics). The table explains what an observation can mean.

| Observation | Possible diagnosis | Note |
|---|---|---|
| ATO runs, target-level sensor does not get wet again | A) Stock empty · B) Sensor, pump or hose faulty | Stop after the limit per operation ([FW-S46](../requirements/firmware.md#fw-s46), E161). Combine with the estimated remaining amount: If the counter says “400 ml left”, more likely the sensor, pump or hose |
| Overfill sensor gets wet | Target-level sensor faulty or pump runs despite being switched off | Pump hard off, ATO error ([FW-S45](../requirements/firmware.md#fw-s45)) |
| No refill operation for a long time ([FW-S50](../requirements/firmware.md#fw-s50)) | Biofilm on the prism tip fakes “wet” | With an open tank and fogger, zero evaporation is impossible → warning, clean sensor |
| Heating runs for a long time, temperature hardly rises ([FW-D02](../requirements/firmware.md#fw-d02), E168) | Heater faulty or no longer in the water · **both water probes out of the water** (they measure the air, the water really gets too warm, FF02): look here first · built-in heater thermostat has switched off (target temperature too close to 23.5 °C) · heating power is not enough (room very cold) | |
| Peltier cools for a long time without reaching the target | Room too hot for the cooling capacity, heat sink dusty | No window of its own: the temperature warning informs, the run time is only logged (E162) |
| Fan speed does not match the PWM ([FW-S38](../requirements/firmware.md#fw-s38)) | Old bearing, something blocked | Switch off the Peltier |
| Temperature rises during every fog session | Normal: The Mistflow gives off heat to the water | Not a fault, but factor it into the cooling capacity in summer ([fogger](../../hardware_design/actuators/fogger.md)) |
| Light should be on, light sensor sees dark ([FW-D03](../requirements/firmware.md#fw-d03), E168) | Outlet or Apple Home automation did not switch | |
| Water probes disagree or one fails ([FW-D01](../requirements/firmware.md#fw-d01)) | Probe faulty or drifted, cable, common supply (E70) | Heating disabled ([FW-S31](../requirements/firmware.md#fw-s31)) |
| Measured value changes impossibly fast, e.g. the water temperature ([FW-S30](../requirements/firmware.md#fw-s30)) | Sensor fault | Plausibility check: the value counts as invalid |
| Feedback does not match the target state (main switch, CO2 switch) | Switch shorted or interrupted, valve cable detached | Main switch: self-test and watching during operation ([FW-S13](../requirements/firmware.md#fw-s13), [FW-S16](../requirements/firmware.md#fw-s16)). CO2 switch: [FW-S29](../requirements/firmware.md#fw-s29) |
| Current of fogger or circulation pump does not match (U13, U14) | Load stopped (fuse, converter, cable, appliance), motor blocked, switch stuck, leakage path through the water | [FW-S40](../requirements/firmware.md#fw-s40), [FW-S41](../requirements/firmware.md#fw-s41). Overcurrent at the fogger: fogger off ([FW-S42](../requirements/firmware.md#fw-s42)) |

**CO2:** Without a pH sensor in the device there is no short-term diagnosis for CO2 (“cylinder empty”, “valve leaking”). That is accepted: the platform reminds to check the cartridge ([BE-R04](../requirements/backend.md#be-r04)), and at the weekly pH measurement one looks at the bubble counter (E172, V90). The pH diagnostics of the discarded pH concept are in the [archive](../../archive/09_ph_konzept_alt.md).

The time windows are starting values (E168), checked on the breadboard and in operation.

## Long-term, in the cloud

| Observation | Possible diagnosis | Note |
|---|---|---|
| More RO water pumped per day than usual ([WA-V04](../requirements/web_app.md#wa-v04)) | Intake pipe clogged (pump sucks the filter chamber empty) **or leak** | Only a chart, no warning (E206): the limits per refill operation and per day cap what goes into a leak and end in the ATO error ([FW-S46](../requirements/firmware.md#fw-s46), [FW-S47](../requirements/firmware.md#fw-s47)). A learned “normal” evaporation per season is an idea for later ([open_questions](../../project/open_questions.md#ideas-for-later)) |
| Peristaltic pump counter ([FW-L05](../requirements/firmware.md#fw-l05)) | Stock (RO water, fertilizer) is running low | Reminder before it is empty ([BE-R02](../requirements/backend.md#be-r02)). Hoses wear out → calibrate occasionally. Both pumps (DFR0523, E42) count only by time, with the calibrated flow (E54). If the refilling was not entered, the reminder comes too early (E55). A load cell under the reservoir is an idea for later ([open_questions](../../project/open_questions.md#ideas-for-later)) |
| Conductivity rises slowly over weeks | Water change due | The reminder of the device at its limit ([FW-A02](../requirements/firmware.md#fw-a02), E166). A forecast from the trend is an idea for later (E206) |
| Weekly manual pH measurement deviates from the usual range ([WA-E04](../requirements/web_app.md#wa-e04), E166) | CO2 cylinder empty, CO2 amount changed or KH changed | Slow indicator from manual entries, shown in the web app right when entering. With the monthly KH drop test the CO2 content can be calculated ([BE-D06](../requirements/backend.md#be-d06), E173) |
| Calibration values of the handheld pH meter get worse | Replace the electrode of the handheld meter soon | A chart if slope and offset are entered ([WA-V04](../requirements/web_app.md#wa-v04)), no notice (E206, see [ph](../../hardware_design/sensors/ph.md)) |
