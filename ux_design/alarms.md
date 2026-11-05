---
type: topic
status: current
description: Alarm levels, escalation across all channels, acknowledging and false alarms, alarm channels at a glance, worked-through cases and test alarm.
decisions: [E14, E15, E16, E27, E52, E124]
---
# Alarms

## Alarm levels

| Level | Examples | Local | Phone |
|---|---|---|---|
| **Info** | Dosing finished | On request only | In the log only |
| **Reminder** | Water change due, weekly pH measurement due | Optional notice on the matrix | Push |
| **Warning** | Tank is getting too warm, stock is running low, entered pH value outside the usual range | Status pixels yellow | Push, then escalation |
| **Alarm** | Temperature critical, leak | Status pixels red | Push, fast escalation up to the piezo (the sounder in the device, [sound_design](sound_design.md)) |

**Limits** are set per measured value in the web app: the levels upward and downward, what counts as “worse” and the reminder times. They are freely adjustable, without fixed bounds in the firmware (E52). The device stores a copy because the escalation runs locally. The concrete values are open ([open_questions](../project/open_questions.md)).

## Escalation: first quiet and personal, then loud and for everyone

Example “Tank is getting too warm”:

1. **Push notification** to the phone, status pixels yellow.
2. **No reaction after X minutes:** the matrix shows the notice more clearly.
3. **Still no reaction:** the piezo starts quietly.
4. **After that:** louder and more often.

**What counts as a reaction:** “Seen” in the web app or “Seen” on the alarm page on the device (E63).

**The escalation runs on the device and waits for a confirmation.** The device does not know whether a push notification arrived, only whether a reaction came back. The same logic thus covers both cases:
- You overlooked the message.
- It never arrived (internet down, backend failed).

In both cases the device itself speaks up at some point.

### Tuning knobs

- **The severity sets the pace.** 23.5 °C escalates slowly, possibly over hours and never up to the piezo. 28 °C escalates in minutes.
- **The rate of change matters.** A fast rise is more serious than a slow drift.
- **Quiet hours slow it down.** Non-urgent warnings wait until wake-up. Only real emergencies may escalate up to the piezo at night.

### Acknowledging means “known, as long as it does not get worse” (E16)

Some conditions cannot be fixed right away, e.g. in high summer the tank is 2 °C too warm for a day. Then the alarm should not come back every half hour. Therefore:

- Acknowledging confirms: “I have seen it.” After that the alarm is quiet **until the situation gets worse** or the value is normal again. The cause is of course not fixed by this, and the alarm page stays up for that long (E63).
- **“Worse” has a fixed definition**, otherwise the alarm would go off again at every tenth of a degree: The next level is reached (warning becomes alarm), or the value moves further away by a fixed amount, e.g. 1 °C. Then a new escalation starts immediately, which can be acknowledged again.
- **Reminders only rarely and depending on severity:** For a warning at most one reminder the next morning, if it is still the case then. For an alarm after a few hours.
- An alarm ends only when the measured value is safely back in the normal range (with hysteresis).
- **There is no separate mute** (V34). Whoever takes care of a problem stands at the tank and turns maintenance mode on. It suppresses the matching alarms, with an expiry time. A leak and faults of the device come through anyway (E124).

Example high summer: The tank is at 26 °C, a push notification arrives, you acknowledge. After that it is quiet. If it reaches 27 °C, a new message arrives. Only in the really dangerous range does it escalate up to the piezo.

### Avoiding false alarms

Every false alarm makes the next real alarm less credible:
- Alarms get the same **hysteresis** as the control.
- **Confirmation time:** A single outlier is not an alarm, five minutes above the limit is.

## Alarm channels at a glance

| Channel | Works when | Used for |
|---|---|---|
| Device local (matrix, piezo) | Device is alive | Always, last escalation step |
| Push via the backend (web app) | Internet + backend are running | Reminders, warnings, first escalation step |
| Alive-signal monitor (alive signal) | Backend is running (or an external service) | Power outage, device dead, connection lost |
| Apple Home notification (optional) | Internet + Apple TV are running | Additional way independent of your own backend, e.g. for leaks |

## Worked through: Who learns what when?

| Situation | What happens |
|---|---|
| Critical value, all online | Push; with no reaction, escalation up to the piezo |
| Critical value, internet down | Push does not arrive → no reaction → local escalation. The device reports afterwards what happened |
| Power outage in the house | Device silent, the alive-signal monitor notices the silence and sends a push notification |
| Device hangs | The watchdog restarts it. If that does not work, the alive-signal monitor notices the silence |
| Backend failed | No push notifications, local escalation takes effect |
| You are asleep, someone else is at home | Piezo for real emergencies |

## Test alarm (E27)

A button in the web app sends a test alarm through all channels: push, matrix, piezo. You acknowledge it, and the web app shows which channel worked. **There is no automatic test** that starts by itself (V33), and none on the device.

That an alarm path silently breaks is already partly covered in another way: The alive-signal monitor notices when the device goes silent, and every real push notification shows that the path works.
