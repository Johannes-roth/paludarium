---
type: topic
status: current
description: Alarm levels, escalation across all channels, acknowledging and false alarms, alarm channels at a glance, worked-through cases and test alarm.
decisions: [E14, E15, E16, E27, E52, E124, E166, E167, E174, E217, E218, E219, E226]
---
# Alarms

How the firmware raises, escalates and ends its messages is a requirement in section A of the [firmware requirements](../software_design/requirements/firmware.md#a--alarms). This file explains the idea, the two tables below hold the starting values the requirements link to.

## Alarm levels

| Level | Examples | Local | Phone |
|---|---|---|---|
| **Info** | Dosing finished, restart of the device | On request only | In the log only |
| **Reminder** | Water change due, weekly pH measurement due, stock is running low, replace the coin cell of the clock | Optional notice on the matrix | Push at the day start |
| **Warning** | Tank is getting too warm, conductivity outside the range, no refilling for a long time ([FW-S50](../software_design/requirements/firmware.md#fw-s50)), no connection ([FW-L08](../software_design/requirements/firmware.md#fw-l08)) | Status pixels yellow | Push, then escalation |
| **Alarm** | Temperature critical, leak | Status pixels red | Push, fast escalation up to the piezo (the sounder in the device, [sound_design](sound_design.md)) |

**Limits** are set per measured value in the web app: the levels upward and downward and what counts as “worse”. They are freely adjustable, without fixed bounds in the firmware (E52, [FW-A02](../software_design/requirements/firmware.md#fw-a02)). The times of the escalation, also the reminder after “Seen”, apply per level (E167, [Times per level, day and night](#times-per-level-day-and-night)). The device stores a copy because the escalation runs locally ([FW-L04](../software_design/requirements/firmware.md#fw-l04)).

**Starting values of the limits** (E166):

| Measured value | Reminder | Warning | Alarm |
|---|---|---|---|
| Water temperature | – | below 20 °C or above 24 °C | below 18 °C or above 26 °C |
| Conductivity | above 280 µS/cm (“Water change due”) | below 120 µS/cm or above 330 µS/cm | below 100 µS/cm or above 400 µS/cm |
| RO water stock | lasts approx. 2 more days | – | empty is the ATO error (E161) |
| Fertilizer stock | lasts approx. 7 more days | – | – |

- **Conductivity:** fixed values for Caridina, for which 200 ± 50 µS/cm is recommended ([Sources](#sources)). It usually changes slowly, but a fault such as a fertilizer pump that does not stop can change it fast, also at night, so it has a level Alarm too (E217).
- **Entered pH value:** If it is far from the last measurements, the web app shows a notice right when entering ([WA-E04](../software_design/requirements/web_app.md#wa-e04)). No push and no escalation, the web app is open anyway.
- **Faults of the device** (main switch, sensor, watchdog …): their level is in their row of the [firmware requirements](../software_design/requirements/firmware.md), sections S and D (E197), the alarm catalog explains each of them (E113).

## Escalation: first quiet and personal, then loud and for everyone

Example “Tank is getting too warm”:

1. **Push notification** to the phone, status pixels yellow.
2. **No reaction after a few minutes:** the matrix shows the notice more clearly.
3. **Still no reaction:** the piezo starts quietly.
4. **After that:** louder and more often.

When each step comes, by day and at night, is in [Times per level, day and night](#times-per-level-day-and-night) below.

**Repeated notices:** The notice of a restart, whatever its reason, and of a watchdog intervention is an Info. If it comes again and again, it becomes a warning ([FW-S22](../software_design/requirements/firmware.md#fw-s22), E167, E196, E204).

**What counts as a reaction:** “Seen” in the web app or “Seen” on the alarm page on the device (E63, [FW-A04](../software_design/requirements/firmware.md#fw-a04)).

**The escalation runs on the device and waits for a confirmation.** The device does not know whether a push notification arrived, only whether a reaction came back. The same logic thus covers both cases:
- You overlooked the message.
- It never arrived (internet down, backend failed).

In both cases the device itself speaks up at some point.

### Times per level, day and night

What each channel does, by day and at night side by side (starting values, adjustable per level, E167, [FW-A03](../software_design/requirements/firmware.md#fw-a03)). “Night” means the quiet hours ([FW-O06](../software_design/requirements/firmware.md#fw-o06)), they begin at a fixed time and end with the day start. “*(open)*” marks what the HMI work package or a test still settles, the item in [open_questions](../project/open_questions.md) is named in quotation marks, a test by its issue.

A channel that does nothing in a situation has no row there. The status pixels are the breathing pixels of the matrix ([device_use](device_use.md#status-pixels-dark-must-not-be-ambiguous)).

| Situation | Channel | Day | Night |
|---|---|---|---|
| **Normal operation** | Status pixels | breathe neutral, brightness follows the light sensor (E186) | same |
| | Matrix | dark, a turn of the encoder wakes it (E62). Which page comes *(open: “Display on and off”)* | same |
| | Piezo | interaction sounds while operating (E66, E218) | same |
| **Info** | Matrix | info page on request | same |
| | Push | none, in the log, the web app and on the info page (E204) | same |
| **Reminder** (device and platform) | Matrix | whether a notice appears, and when *(open: “Reminder on the matrix”)* | dark |
| | Push | one push at the next day start ([BE-R01](../software_design/requirements/backend.md#be-r01), E217), again after 3 days if still due | waits for the day start |
| **Warning** | Status pixels | yellow at once | same (E218) |
| | Matrix | turns on by itself after 30 min. How it shows the warning and whether it stays on *(open: “Display on and off”)* | dark, the 30 min count from the day start |
| | Piezo | quietly after 2 h, never louder | silent |
| | Push | at once | at the day start |
| **Alarm** | Status pixels | red at once | same |
| | Matrix | turns on by itself after 5 min and stays on. How it shows the alarm *(open: “Display on and off”)* | same |
| | Piezo | quietly after 10 min, from 20 min louder every 5 min | same. Whether it wakes one at 5 V *(open: issue [#211](https://github.com/Johannes-roth/paludarium/issues/211))* |
| | Push | at once, again every 30 min until “Seen” | same. Arrives only if the web app is allowed in the sleep focus (E206) |
| **Test alarm** | All | at once: red status pixels, matrix on, alarm sound, push | same |
| **Device does not report**, an alarm of the backend ([BE-M01](../software_design/requirements/backend.md#be-m01)) | Push | at once, repeats like an alarm until “Seen” or until the device reports again, then the push “Device reports again”. After “Seen” again after 4 h while the device stays silent | same (E206, E219) |
| | Push, while the backend is paused | “Backend paused” instead, once and again every 24 h ([BE-K02](../software_design/requirements/backend.md#be-k02), E226) | same |
| | Status pixels, matrix, piezo | if the device is alive, its own warning “No connection” ([FW-L08](../software_design/requirements/firmware.md#fw-l08)), see Warning | see Warning |
| **Maintenance** | Status pixels | a leak and faults of the device stay recognizable (E124). Form *(open: “Make maintenance visible everywhere”)* | same |
| | Matrix | the maintenance page stays on (E64) | same |
| | Piezo | advance-warning tone before the end (E56) | same |
| | Push | at the end ([BE-R03](../software_design/requirements/backend.md#be-r03)), at once | at once, after a time without connection at the day start |

**For all channels:**
- **After “Seen”** a warning reports again at the next day start, an alarm after 4 h, also at night ([FW-A04](../software_design/requirements/firmware.md#fw-a04)).
- **If it gets worse after “Seen”** ([FW-A04](../software_design/requirements/firmware.md#fw-a04), after the confirmation time), a new escalation starts, for a warning in the quiet hours at the day start (see [Acknowledging](#acknowledging-means-known-as-long-as-it-does-not-get-worse-e16)).

### Tuning knobs

- **The severity sets the pace.** A warning (e.g. 24.5 °C) escalates slowly, over hours, and at most to a quiet piezo by day. An alarm (e.g. 26.5 °C) escalates in minutes.
- **Quiet hours slow it down.** Reminders and warnings wait until wake-up, only the status pixels show a warning at once (E218). Only alarms may escalate up to the piezo at night ([FW-A03](../software_design/requirements/firmware.md#fw-a03)).

### Acknowledging means “known, as long as it does not get worse” (E16)

Some conditions cannot be fixed right away, e.g. in high summer the tank is 2 °C too warm for a day. Then the alarm should not come back every half hour. Therefore:

- Acknowledging confirms: “I have seen it.” After that the alarm is quiet **until the situation gets worse** or the value is normal again. The cause is of course not fixed by this, and the alarm page stays up for that long (E63).
- **“Worse” has a fixed definition**, otherwise the alarm would go off again at every tenth of a degree: The next level is reached (warning becomes alarm), or the water temperature moves a fixed amount further away than at the moment of “Seen” ([FW-A04](../software_design/requirements/firmware.md#fw-a04), E174). For all other measured values only the next level counts. Then a new escalation starts immediately, which can be acknowledged again.
- **Reminders only rarely and depending on severity:** For a warning at most one reminder the next morning, if it is still the case then. For an alarm after 4 h (E167).
- An alarm ends only when the measured value is safely back in the normal range, with hysteresis ([FW-A02](../software_design/requirements/firmware.md#fw-a02)).
- **There is no separate mute** (V34). Whoever takes care of a problem stands at the tank and turns maintenance mode on. It suppresses the matching alarms, with an expiry time. A leak and faults of the device come through anyway (E124).

Example high summer: The tank is at 26 °C, a push notification arrives, you acknowledge. After that it is quiet. If it reaches 27 °C, a new message arrives. Only in the really dangerous range does it escalate up to the piezo.

### Avoiding false alarms

Every false alarm makes the next real alarm less credible:
- Alarms get a **hysteresis**, like the control.
- **Confirmation time:** A single outlier is not an alarm, a few minutes above the limit is.

Both values are in [FW-A02](../software_design/requirements/firmware.md#fw-a02).

## Alarm channels at a glance

| Channel | Works when | Used for |
|---|---|---|
| Device local (matrix, piezo) | Device is alive | Always, last escalation step |
| Push via the backend (web app) | Internet + backend are running | Reminders, warnings, first escalation step |
| Alive-signal monitor (alive signal) | Backend is running (or an external service) | Power outage, device dead, connection lost: an alarm as push after a time of silence, repeated until “Seen”, after “Seen” again after 4 h, another push when it reports again ([BE-M01](../software_design/requirements/backend.md#be-m01), E170, E219) |
| Apple Home notification (idea for later) | Internet + Apple TV are running | Additional way independent of your own backend. If it comes, it hands on what the device has interpreted, not single sensors ([open_questions](../project/open_questions.md), “Ideas for later”, V94) |

## Worked through: Who learns what when?

| Situation | What happens |
|---|---|
| Critical value, all online | Push; with no reaction, escalation up to the piezo |
| Critical value, internet down | Push does not arrive → no reaction → local escalation. The device reports afterwards what happened |
| Power outage in the house | Device silent, the alive-signal monitor notices the silence and raises the alarm “Device does not report” as push ([BE-M01](../software_design/requirements/backend.md#be-m01)) |
| Device hangs | The watchdog restarts it. If that does not work, the alive-signal monitor notices the silence |
| Backend failed | No push notifications, local escalation takes effect |
| You are asleep, someone else is at home | Piezo for real emergencies |

## Test alarm (E27)

A button in the web app sends a test alarm through all channels: push, matrix, piezo ([FW-A06](../software_design/requirements/firmware.md#fw-a06)). You acknowledge it, and the web app shows whether the push arrived and whether the device drove matrix and piezo, whether they light up and sound you see and hear at the device ([WA-O06](../software_design/requirements/web_app.md#wa-o06)). **There is no automatic test** that starts by itself (V33), and none on the device.

That an alarm path silently breaks is already partly covered in another way: The alive-signal monitor notices when the device goes silent, every real push notification shows that the path works, and the web app shows when no registered device can receive pushes any more ([BE-P01](../software_design/requirements/backend.md#be-p01)).

## Sources

- [Greenscaping Osmo Royal Caridina at Garnelio](https://www.garnelio.de/en/osmo-royal-caridina-hardening-salt-for-caridina-shrimp-greenscaping): optimal target values for Caridina 1 °dKH, 5 °dGH and 200 ± 50 µS/cm (manufacturer of a hardening salt, as of 09.11.2026). Basis for the conductivity limits (E166).
