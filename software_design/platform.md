---
type: topic
status: current
description: "Platform of backend and web app: what it must be able to do, backend candidates, alive-signal monitor, app or web app, phased plan and costs."
decisions: [E23, E24, E25, E26, E27, E50, E52, E53, E54, E55, E179, E180]
---
# Platform

## What the platform must be able to do

In daily use the web app is the **control center** (E50). Everything that can be triggered or set in Apple Home also works here. From the device, everything that makes sense without standing in front of it is possible here. **Only on the device** is what you have to see on site: clearing the watchdog lockout (E53) and the component test ([device_use](../ux_design/device_use.md)).

**Data and analysis**
- **Store measured values** and display them over time.
- **Import the measured values since 01.11.2026,** which the user records outside the repo while the tank runs without the device (user, 10.11.2026, [paludarium](../industrial_design/paludarium.md#operation-until-the-device-takes-over)).
- **An event log on a timeline:** automatic events from the device (diagnostics, alarms, failures, maintenance mode) and manual entries (weekly pH measurement, drop tests such as KH, calibration values of the handheld pH meter, fertilizing, water change, reservoir refilled, CO2 cartridge changed, sensors cleaned). No stand-alone solution can do exactly that.
- **Entries after maintenance mode:** When it ends, a push notification arrives, you enter what was done. A reservoir change without maintenance mode is also entered here (E55).
- **Reminders:** partly by calendar (e.g. weekly pH measurement, monthly KH test, checking the CO2 cartridge 30 days after its change, E172, E173), partly as needed (e.g. conductivity trend → water change due soon).
- **Long-term diagnostics** (evaporation, trends, consumption, course of the manual pH measurements, optionally CO2 content from pH and KH).

**Settings that go to the device** (the device stores a copy)
- Fallback time for the day start, light duration, fog and the start of the quiet hours (E164).
- Daily dose of fertilizer in ml, without a starting value (E187).
- Switching points of heater and cooler, checked by the device ([control](firmware/control.md), E163).
- **Limits per measured value:** levels (Reminder, Warning, Alarm) upward and downward and what counts as “worse” (e.g. +1 °C, E174). Freely adjustable, without fixed bounds in the firmware (E16, E52).
- Escalation times per level, also the reminder after “Seen” ([alarms](../ux_design/alarms.md), E167).

**Operating and triggering**
- Trigger and reset the **day start** (E18), **end the day early** (E180).
- **Actions** as on the device (e.g. fog, refill, fertilize) and **stopping a running action**, also an automatic fog session (E57).
- Start, **extend** and end **maintenance mode** (E56).
- **Guided calibration** of pumps, conductivity probe and the offset of the temperature probes, steps in E179. Switches maintenance mode on automatically, the device only carries it out (E54). For conductivity the web app shows the current measured value live. The EZO board stores the calibration itself, the device only sends the calibration commands (E69).
- **Clear an ATO error** (E53).
- **Show the watchdog lockout:** that it is locked out, why, and that it has to be cleared at the encoder (E53).
- **Test alarm** via a button: test alarm through all channels, then showing which channel worked (E27).

**In the background**
- **Alive-signal monitor** (alive signal): warns if the device stops reporting ([below](#the-alive-signal-monitor)).
- **Push notifications** to iPhone and iPad, with a way to react (“Seen”) that goes back to the device.
- Access from **iPhone and iPad**, also on the go.

## Yes, a server is needed

Almost everything above has to happen while the iPhone is in the pocket: accepting data, triggering reminders, monitoring the alive signal, sending push (push always goes from the server through Apple to the end device).

**The app is only the window, the server is the brain.** Therefore: **backend first and done properly**, all logic there, not in the frontend.

You do not have to run the server yourself. A **backend-as-a-service** provides database, login and small functions ready-made, without operating system maintenance, and is well suited to vibe coding.

## Guiding principle: as few services as possible

Every additional account, every subscription, every changed pricing tier is a source of error.

- **Core:** a single backend that, if possible, also hosts the web app.
- **No separate MQTT broker:** The device talks directly to the backend.
- **No Pushover** (V13 in [decisions](../project/decisions.md)).
- **Alive-signal monitor:** The default is a scheduled function in our own backend. See below.

## Backend: candidates (as of October 2026)

| | Supabase | Firebase |
|---|---|---|
| Database | SQL (Postgres), good for measurement series and charts | Document database, billing per read/write operation |
| Free tier | 2 projects, 500 MB database. **Pauses after 7 days of inactivity** | Spark plan with fixed daily limits |
| Paid | Pro from approx. $25/month, without pausing | Blaze, usage-based |
| Web app hosting | Not included → additional host needed | **Included** |
| Other | Open source, migration to your own server possible. Very common with AI coding tools | One provider for database, hosting, functions and push |

**Still open**, the question is in [open_questions](../project/open_questions.md) (“Platform”). Technically, Supabase fits measurement series better. On the principle “few services”, Firebase has an advantage because hosting and push are included. Check prices and limits again before deciding.

### What to watch out for

- **Pausing on inactivity (Supabase Free):** As long as the device sends data, no problem. But in a long power outage during a vacation the backend would go to sleep, and with it the alive-signal monitor.
- **Data volume:** Ten measured values per minute ≈ just over 5 million rows per year, which fills 500 MB in about a year. **Solution: condense old data** (last weeks per minute, after that 15-minute or hourly averages). From which age which resolution applies is open ([open_questions](../project/open_questions.md), “Data compaction”).

## The alive-signal monitor

| Variant | Advantage | Disadvantage |
|---|---|---|
| **Internal (default):** scheduled function in our own backend checks “last seen” | No additional service | Alive-signal monitor and backend can fail together (bug, pausing, outage) |
| **External (ideal state):** service like Healthchecks.io, the device additionally pings it | Independent of our own backend; power outage alarm also works with backend problems | Another account, another dependency |

Trade-off: How many accounts and subscriptions is the additional independence worth? Start with internal, external as an optional extension (E26). After 15 min of silence a push notification “Device does not report” comes, and another one when the device reports again (E170).

## App or web app?

| | Web app (PWA) on the home screen | Native iOS app |
|---|---|---|
| Platforms | One codebase for iPhone, iPad, any browser | iPhone and iPad |
| Distribution | No App Store, no fee | Apple developer membership approx. €99/year (otherwise self-installed apps expire after days and there is no push) |
| Push | Yes, but **only if added to the home screen** | Yes |
| Action buttons in the notification (Seen, Done) | According to current overviews **no** in Safari, only in the app | Yes |
| Time-sensitive notifications | No | Yes |
| Widgets, Live Activity (e.g. maintenance countdown) | No | Yes |
| Shortcuts integration | Limited | Yes (also for the wake-up automation) |
| Critical alerts (break through silent mode/Focus) | No | Only with Apple approval, unrealistic for hobby projects |

## Phased plan

1. **Backend first.** It is the actual product.
2. **Web app as the first window.** Quick to build and change, runs on iPhone and iPad right away.
3. **Native app later**, when it is clear what is really needed in daily use. The backend stays, so no fresh start, only a nicer window.

## Costs (rough initial estimate, as of October 2026)

| Item | Cost |
|---|---|
| Backend (free tier) | €0 |
| Web app hosting | €0 (included with Firebase, otherwise free tier of a host) |
| Apple TV | One-time (hardware) |
| Native app (later) | approx. €99/year |
| Backend Pro (if needed) | approx. $25/month (Supabase) or usage-based (Firebase) |

**Realistic start: €0 per month.** For a single tank this probably stays so for a long time.
