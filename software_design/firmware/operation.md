---
type: topic
status: current
description: Daily rhythm from waking up, the modes quiet hours, maintenance, component test and action, and regular maintenance (the rules and their values are firmware requirements).
decisions: [E9, E17, E18, E19, E39, E55, E56, E57, E164, E165, E177, E179, E180, E187, E203, E260, E261]
---
# Operation

The rules of the daily rhythm, the modes and the calibration and their values are requirements in section O of the [firmware requirements](../requirements/firmware.md#o--operation), the protection rules of the modes in section S. This file explains how and why.

## Daily rhythm

The day of the tank begins when you get up (E18).

- **A single event from outside:** “The day starts now” ([FW-O01](../requirements/firmware.md#fw-o01)). It comes from the iPhone wake-up trigger, which runs the shortcut “Start day”, or is triggered by hand, in the web app or additionally with the shortcut (E50, E209, [apple_home](../apple_home.md#shortcuts-for-the-day)).
- **The device calculates everything else itself:** light on, light off after the light duration, CO2 times ([FW-O02](../requirements/firmware.md#fw-o02), E164).
- **Fixed light and CO2 duration** (starting values 8 h and 7 h, adjustable in the web app), only the starting point shifts, as long as the day ends before the quiet hours. A day started late ends with the quiet hours and gets less light and CO2 ([FW-O02](../requirements/firmware.md#fw-o02), E260). The quiet hours begin at a fixed clock time, independent of the day start, earlier only after “Day ends” or a reset of the day start ([FW-O06](../requirements/firmware.md#fw-o06), E164).
- **Fog** in short sessions at fixed clock times, around the clock, also in the quiet hours: the plants need it at night too ([FW-O05](../requirements/firmware.md#fw-o05), E164, V91).
- **Fertilizer:** the daily dose once per day at the start of the day, together with the light. You enter it in ml in the web app, the device converts it into a run time with the calibrated flow. Without an entered dose there is no fertilizing, also not as an action or in the component test, only the calibration run of the pump runs ([FW-S52](../requirements/firmware.md#fw-s52), E215). A dose that cannot run then (maintenance, a stop after a leak, a fault) is dropped (E187, [FW-S03](../requirements/firmware.md#fw-s03)).
- **No time window** for the start (V37). Instead the **day start can be reset**, in the web app and additionally with the shortcut “Sleep in” ([FW-O03](../requirements/firmware.md#fw-o03)). Example: The day was started by mistake at 5 a.m. After the reset the quiet hours apply again, and the device waits for the wake-up signal or the fallback time. A reset and “Day ends” survive a restart (E261).
- **End the day early** (E180), e.g. with a migraine: light off, CO2 off and the quiet hours from now on until the next start of the day, in the web app and additionally with the shortcut “End day” ([FW-O04](../requirements/firmware.md#fw-o04)). Switching it off before then (“Resume day”) returns to the normal plan, nothing missed is made up (E9).
- **Fallback:** If no signal arrives by the fallback time (you are away, iPhone off, Wi-Fi broken), the device starts at the **fallback time from the platform** ([FW-O01](../requirements/firmware.md#fw-o01), E164). Runs completely offline thanks to the RTC. Without a valid time the device starts the day only on a signal and runs the rest by its own clock ([FW-O07](../requirements/firmware.md#fw-o07)).

Rationale: A shift of a few hours is unproblematic for most inhabitants of a paludarium. The fewer signals from outside are needed, the less can go wrong.

**CO2** starts with the day start without lead time and runs for its duration, on a normal day it ends approx. 1 h before light off, at the latest with the quiet hours, then without a gap to the light ([FW-O02](../requirements/firmware.md#fw-o02), E39, E260).

## Modes

| Mode | What it does | End |
|---|---|---|
| **Quiet hours** | From a fixed clock time (E164), earlier with “Day ends” (E180) or again after a reset of the day start (E216): no automatic refilling (ATO) until the test of the pump volume allows it, the action “Refill” runs (E204), matrix off except the breathing pixels, which keep the traffic-light color (E186, E218), interaction sounds stay on, reminders and warnings wait until wake-up (E167). The fog keeps running ([FW-O06](../requirements/firmware.md#fw-o06)) | Day start |
| **Maintenance** | Stops all pumps **including the circulation pump** (E58), heating, cooling, CO2 and fogger (E57, [FW-S53](../requirements/firmware.md#fw-s53)), e.g. for a water change or a change of the CO2 cylinder. It suppresses **only the matching alarms**, that is those of the functions it stops or that you deliberately disturb during it. A leak and faults of the device itself always come through, also in the component test ([FW-S54](../requirements/firmware.md#fw-s54), E124). Whoever fills the tank above level sensor 2 during a water change gets an ATO error afterwards, cleared with “Re-enable” ([FW-S45](../requirements/firmware.md#fw-s45)). The Mistflow must be unpowered before you take it out of the water ([fogger](../../hardware_design/actuators/fogger.md)). Also starts automatically with a calibration from the web app (E54). The matrix stays on, the running maintenance is visible on every page (E64) | **Automatically after a fixed time** ([FW-S53](../requirements/firmware.md#fw-s53), E165), so that you cannot forget it. Advance warning shortly before, extend or end on the maintenance page or in the web app ([FW-O08](../requirements/firmware.md#fw-o08), E56, operation in [interaction_concept](../../ux_design/interaction_concept.md)). Survives a restart ([FW-S24](../requirements/firmware.md#fw-s24), E154) |
| **Component test** | Single parts on and off without the control, only within maintenance mode and only on the device (E50, E51). The protective cut-offs stay active ([FW-S55](../requirements/firmware.md#fw-s55), E176). One page per part, at most the part of the visible page runs, at heater and Peltier the circulation pump runs along, the fertilizer pump pumps one daily dose per press (E65, E177). The display stays on as long as a part runs (E176) | Part off as soon as you leave its page. At the latest together with maintenance mode |
| **Action** (fog now: one fog session, refill now: one refill operation, fertilize now: one daily dose, E165, [FW-O09](../requirements/firmware.md#fw-o09)) | Overrides automatic operation, with the same protection rules as the automatic operation (run-time limits, sensors, [FW-S56](../requirements/firmware.md#fw-s56)) | **Limited in time or by amount**, then back to automatic. Can be stopped early (E57) |

**Rules:**
- Everything manual has an expiry time ([FW-S56](../requirements/firmware.md#fw-s56)).
- **Stop instead of waiting:** A running action can be stopped early, and so can a running automatic fog session ([FW-O10](../requirements/firmware.md#fw-o10)). This one session is dropped, the next one comes as usual. Heating, cooling, ATO and CO2 cannot be stopped this way, for that there is maintenance mode. Aborted amounts are not made up (E57, [FW-S03](../requirements/firmware.md#fw-s03)).
- Every local change is reported immediately to the platform, “Light should be on” also to Apple Home ([FW-L03](../requirements/firmware.md#fw-l03)). All touchpoints always show the same state.
- **Events end up in the log** ([FW-L01](../requirements/firmware.md#fw-l01)): When maintenance mode ends, a push notification arrives ([BE-R03](../requirements/backend.md#be-r03)), and in the web app you enter what was done (water change, sensors cleaned, reservoir refilled etc., [WA-E01](../requirements/web_app.md#wa-e01)). The entries reset the matching reminders and counters ([WA-E02](../requirements/web_app.md#wa-e02)). You enter a reservoir change without maintenance mode in the web app. The device does not detect it (E55).

## Regular maintenance

| Interval | Task |
|---|---|
| Weekly | Measure pH with the external meter and enter it on the platform, a glance at the bubble counter of the CO2 (E172) |
| 30 days after the last cartridge change | Check the CO2 cartridge at the pressure gauge, change it if it is empty ([co2](../../hardware_design/actuators/co2.md#cartridges-and-running-time), E172) |
| Monthly (at one of the pH measurements) | KH drop test, dropped if the KH is below 2 °dKH (E173) |
| Monthly | Briefly wipe the prism tips of the level sensors |
| Regularly | Rinse the top filter sponge in chamber 2 (coarse filter) in tank water; clean the cascade spillway with a brush before the flow suffers ([paludarium](../../industrial_design/paludarium.md)) |
| Every 3 months | Replace the vibration plate of the Mistflow (in maintenance mode) |
| Every few months (when refilling the reservoirs) | Clean the strainer of the reservoir base, fertilizer crystallizes easily (see [reservoirs](../../industrial_design/reservoirs.md)) |
| Yearly | Visually inspect the BPT hose in the head of the ATO pump, replace it if flattened. Lift off the reservoir beforehand |
| As needed | Calibrate peristaltic pumps (ml/min with a graduated cylinder) and calibrate conductivity probe, both guided in the web app (E54, E179, [FW-O11](../requirements/firmware.md#fw-o11)). Calibrate handheld pH meter (enter calibration values) |
| After replacing a temperature probe | Offset calibration of both probes in the tank, guided in the web app (E179, [FW-O12](../requirements/firmware.md#fw-o12)) |
| After a real leak | Dry the leak sensor and test it with a wet finger in the component test (E178) |

The platform reminds you of every task with a fixed interval, counted from your last entry of it ([BE-R04](../requirements/backend.md#be-r04), E206). What is done, you enter on the phone (E55). A test alarm exists only on a button press in the web app ([FW-A06](../requirements/firmware.md#fw-a06), E27).

## Open points

Whether a manual action replaces the next planned one or, as so far, comes on top (E165) is open ([open_questions](../../project/open_questions.md), “Operation on the device”, “Actions”).
