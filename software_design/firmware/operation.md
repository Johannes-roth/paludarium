---
type: topic
status: current
description: Daily rhythm from waking up, the modes quiet hours, maintenance, component test and action with their rules, and regular maintenance.
decisions: [E9, E17, E18, E19, E39, E50, E55, E56, E57, E124]
---
# Operation

## Daily rhythm

The day of the tank begins when you get up (E18).

- **A single event from outside:** “The day starts now”. It comes from the iPhone wake-up trigger via Apple Home or is triggered by hand, in the web app or additionally in Apple Home (E50).
- **The device calculates everything else itself:** light on, light off after e.g. 8 hours, CO2 times, fog window.
- **Fixed day duration**, only the starting point shifts.
- **No time window** for the start (V37). Instead the **day start can be reset**, in the web app and additionally in Apple Home. Example: The day was started by mistake at 5 a.m. After the reset the device waits again for the wake-up signal or the fallback time.
- **Fallback:** If no signal arrives by the fallback time (you are away, iPhone off, Wi-Fi broken), the device starts with the **default from the platform**. Runs completely offline thanks to the RTC.

Rationale: A shift of a few hours is unproblematic for most inhabitants of a paludarium. The fewer signals from outside are needed, the less can go wrong.

**CO2** starts with the day start without lead time and ends approx. 1 h before light off (E39).

## Modes

| Mode | What it does | End |
|---|---|---|
| **Quiet hours** | No fog, no refilling (ATO), matrix off, interaction sounds off, non-urgent warnings wait until wake-up | Day start |
| **Maintenance** | Stops all pumps **including the circulation pump** (E58), heating and fogger, e.g. for a water change. It suppresses **only the matching alarms**, that is those of the functions it stops or that you deliberately disturb during it. A leak and faults of the device itself always come through, also in the component test (E124). The Mistflow must be unpowered before you take it out of the water ([fogger](../../hardware_design/actuators/fogger.md)). Also starts automatically with a calibration from the web app (E54). The matrix stays on, the running maintenance is visible on every page (E64) | **Automatically after e.g. 30 minutes**, so that you cannot forget it. Advance warning 2 minutes before, extend or end on the maintenance page (E56, operation in [interaction_concept](../../ux_design/interaction_concept.md)). Survives a restart: the end is stored, without a valid time maintenance starts again with its normal duration (E154) |
| **Component test** | Single parts raw on and off, only within maintenance mode and only on the device (E50, E51). One page per part, at most the part of the visible page runs (E65) | Part off as soon as you leave its page. At the latest together with maintenance mode |
| **Action** (e.g. fog for a few minutes, refill now, fertilize now) | Overrides automatic operation, with the same protection rules as the automatic operation (run-time limits, sensors) | **Limited in time or by amount**, then back to automatic. Can be stopped early (E57) |

**Rules:**
- Everything manual has an expiry time.
- **Stop instead of waiting:** A running action can be stopped early, and so can a running automatic fog session. This one session is dropped, the next one comes as usual. Heating, cooling, ATO and CO2 cannot be stopped this way, for that there is maintenance mode. Aborted amounts are not made up (E9, E57).
- Every local change is reported immediately to Apple Home and the platform. All touchpoints always show the same state.
- **Events end up in the log:** When maintenance mode ends, a push notification arrives, and in the web app you enter what was done (water change, sensors cleaned, reservoir refilled etc.). The entries reset the matching reminders and counters. You enter a reservoir change without maintenance mode in the web app. The device does not detect it (E55).

## Regular maintenance

| Interval | Task |
|---|---|
| Weekly | Measure pH with the external meter and enter it on the platform |
| Monthly (at one of the pH measurements) | Briefly wipe the prism tips of the level sensors |
| Regularly | Rinse the top filter sponge in chamber 2 (coarse filter) in tank water; clean the cascade spillway with a brush before the flow suffers ([paludarium](../../industrial_design/paludarium.md)) |
| Every 3–4 months | Replace the vibration plate of the Mistflow (in maintenance mode) |
| Every few months (when refilling the reservoirs) | Clean the strainer of the reservoir base, fertilizer crystallizes easily (see [reservoirs](../../industrial_design/reservoirs.md)) |
| Yearly | Visually inspect the BPT hose in the head of the ATO pump, replace it if flattened. Lift off the reservoir beforehand |
| As needed | Calibrate peristaltic pumps (ml/min with a graduated cylinder) and calibrate conductivity probe, both guided in the web app (E54). Calibrate handheld pH meter (enter calibration values) |

The device can remind you of these tasks via the platform. What is done, you enter on the phone (E55). A test alarm exists only on a button press in the web app (E27).

## Open points

Open values and questions about operation are in [open_questions](../../project/open_questions.md) under “Firmware and operation”: fallback time, light duration and fog window, duration of maintenance and actions, which actions go into the menu.
