---
type: topic
status: current
description: "Diagnostics following the pattern “action → expected effect → time window”, short-term on the device and long-term in the cloud."
decisions: [E10, E11, E32, E33, E55, E101, E102, E109, E110, E115]
---
# Diagnostics (virtual sensing)

**Pattern:** action → expected effect → time window → diagnosis if the effect fails to appear.

The device does not just measure, it understands what its measurements mean. That is the strongest difference from stand-alone solutions.

## Short-term, on the device

| Observation | Possible diagnosis | Note |
|---|---|---|
| ATO runs, target-level sensor does not get wet again | A) Stock empty · B) Sensor, pump or hose faulty | Stop after the run-time limit. Combine with the estimated remaining amount: If the counter says “400 ml left”, more likely the sensor, pump or hose |
| Overfill sensor gets wet | Target-level sensor faulty or pump runs despite being switched off | Pump hard off, alarm |
| Not a single refill operation for X days | Biofilm on the prism tip fakes “wet” | With an open tank and fogger, zero evaporation is impossible → warning, clean sensor |
| Heating runs, temperature does not rise | Heater faulty or no longer in the water · built-in heater thermostat has switched off (target temperature too close to 23.5 °C) · heating power is not enough (room very cold) | |
| Peltier cools for a long time without reaching the target | Room too hot for the cooling capacity, heat sink dusty | |
| Fan speed does not match the PWM | Old bearing, something blocked | On failure: switch off the Peltier |
| Temperature rises during every fog session | Normal: The Mistflow gives off heat to the water | Not a fault, but factor it into the cooling capacity in summer ([fogger](../../hardware_design/actuators/fogger.md)) |
| Light should be on, light sensor sees dark | Outlet or Apple Home automation did not switch | |
| Measured value changes impossibly fast | Sensor fault | Plausibility check |
| Feedback does not match the target state (main switch, CO2 switch) | Switch shorted or interrupted, valve cable detached | Main switch: alarm, operation continues (E101, E110). CO2 switch: alarm, CO2 stays off, main switch off, during the CO2 time only at its end (E102, E110) |
| Current of fogger or circulation pump does not match (U13, U14) | Load stopped (fuse, converter, cable, appliance), motor blocked, switch stuck | Alarm (E109). Overcurrent at the fogger for longer than approx. 5 s: fogger off (E115) |

**CO2:** Without a pH sensor in the device there is no short-term diagnosis for CO2 (“cylinder empty”, “valve leaking”). A replacement is open, see [open_questions](../../project/open_questions.md). The pH diagnostics of the discarded pH concept are in the [archive](../../archive/09_ph_konzept_alt.md).

The time windows of the diagnostics and after how many days without refilling a warning is issued are open ([open_questions](../../project/open_questions.md), “Time windows of the diagnoses” and “ATO limits”).

## Long-term, in the cloud

| Observation | Possible diagnosis | Note |
|---|---|---|
| Water level drops significantly more often than normal | Intake pipe clogged (pump sucks the filter chamber empty) **or leak** | Needs a learned “normal” evaporation per day, varies with the season. Leak is the more dangerous explanation → warn instead of silently continuing to refill |
| Peristaltic pump counter | Stock (RO water, fertilizer) is running low | Notice before it is empty. Hoses wear out → calibrate occasionally. The ATO pump (DC motor) counts only by time, so less accurate. If the refilling was not entered, the notice comes too early (E55). Optionally more accurate with a load cell under the reservoir |
| Conductivity rises slowly over weeks | Water change due | Reminder as needed instead of a fixed calendar |
| Weekly manual pH measurement deviates from the usual range | CO2 cylinder empty, CO2 amount changed or KH changed | Slow indicator from manual entries. With a KH drop test the CO2 content can be calculated |
| Calibration values of the handheld pH meter get worse | Replace the electrode of the handheld meter soon | Only if slope and offset are entered (see [ph](../../hardware_design/sensors/ph.md)) |
