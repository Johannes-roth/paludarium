---
type: topic
status: current
description: "Diagnostics following the pattern “action → expected effect → time window”, short-term on the device and long-term in the cloud."
decisions: [E10, E11, E33, E101, E102, E109, E110, E161, E168, E172]
---
# Diagnostics (virtual sensing)

**Pattern:** action → expected effect → time window → diagnosis if the effect fails to appear.

The device does not just measure, it understands what its measurements mean. That is the strongest difference from stand-alone solutions.

## Short-term, on the device

| Observation | Possible diagnosis | Note |
|---|---|---|
| ATO runs, target-level sensor does not get wet again | A) Stock empty · B) Sensor, pump or hose faulty | Stop after the limit per operation ([FW-S46](../requirements/firmware.md#fw-s46), E161). Combine with the estimated remaining amount: If the counter says “400 ml left”, more likely the sensor, pump or hose |
| Overfill sensor gets wet | Target-level sensor faulty or pump runs despite being switched off | Pump hard off, alarm |
| Not a single refill operation for 2 days (E161) | Biofilm on the prism tip fakes “wet” | With an open tank and fogger, zero evaporation is impossible → warning, clean sensor |
| Heating runs 60 min, temperature rises less than 0.2 °C (E168) | Heater faulty or no longer in the water · built-in heater thermostat has switched off (target temperature too close to 23.5 °C) · heating power is not enough (room very cold) | |
| Peltier cools for a long time without reaching the target | Room too hot for the cooling capacity, heat sink dusty | No window of its own: the temperature warning informs, the run time is only logged (E162) |
| Fan speed does not match the PWM for 30 s (E168) | Old bearing, something blocked | On failure: switch off the Peltier |
| Temperature rises during every fog session | Normal: The Mistflow gives off heat to the water | Not a fault, but factor it into the cooling capacity in summer ([fogger](../../hardware_design/actuators/fogger.md)) |
| Light should be on, light sensor sees dark for 10 min (E168) | Outlet or Apple Home automation did not switch | |
| Measured value changes impossibly fast, e.g. temperature by more than 1 °C per minute (E168) | Sensor fault | Plausibility check: the value counts as invalid |
| Feedback does not match the target state (main switch, CO2 switch for 2 s, E168) | Switch shorted or interrupted, valve cable detached | Main switch: alarm, operation continues (E101, E110). CO2 switch: alarm, CO2 stays off. If it shows “energized” although the valve should be closed, also main switch off, during the CO2 time only at its end (E102, E110) |
| Current of fogger or circulation pump does not match for 30 s (U13, U14, E168) | Load stopped (fuse, converter, cable, appliance), motor blocked, switch stuck | Alarm (E109). Overcurrent at the fogger for longer than approx. 5 s: fogger off (E115) |

**CO2:** Without a pH sensor in the device there is no short-term diagnosis for CO2 (“cylinder empty”, “valve leaking”). That is accepted: the platform reminds to check the cartridge, and at the weekly pH measurement one looks at the bubble counter (E172, V90). The pH diagnostics of the discarded pH concept are in the [archive](../../archive/09_ph_konzept_alt.md).

The time windows are starting values (E161, E168), checked on the breadboard and in operation. The main switch half on has its own 1 s (E140).

## Long-term, in the cloud

| Observation | Possible diagnosis | Note |
|---|---|---|
| Water level drops significantly more often than normal | Intake pipe clogged (pump sucks the filter chamber empty) **or leak** | Needs a learned “normal” evaporation per day, varies with the season. Leak is the more dangerous explanation → warn instead of silently continuing to refill |
| Peristaltic pump counter | Stock (RO water, fertilizer) is running low | Notice before it is empty. Hoses wear out → calibrate occasionally. Both pumps (DFR0523, E42) count only by time, with the calibrated flow (E54). If the refilling was not entered, the notice comes too early (E55). A load cell under the reservoir is an idea for later ([open_questions](../../project/open_questions.md#ideas-for-later)) |
| Conductivity rises slowly over weeks | Water change due | Reminder as needed instead of a fixed calendar |
| Weekly manual pH measurement deviates from the usual range (more than 0.3 from the mean of the last 4, E166) | CO2 cylinder empty, CO2 amount changed or KH changed | Slow indicator from manual entries, shown in the web app right when entering. With the monthly KH drop test the CO2 content can be calculated, not below 2 °dKH (E173) |
| Calibration values of the handheld pH meter get worse | Replace the electrode of the handheld meter soon | Only if slope and offset are entered (see [ph](../../hardware_design/sensors/ph.md)) |
