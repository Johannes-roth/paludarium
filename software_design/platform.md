---
type: topic
status: current
description: "Platform of backend and web app: what it must be able to do, backend candidates, alive-signal monitor, app or web app, phased plan and costs."
decisions: [E23, E24, E25, E26, E50, E55, E159, E170, E205]
---
# Platform

## What the platform must be able to do

In daily use the web app is the **control center** (E50). Everything that can be triggered in Apple Home or with the shortcuts on the iPhone also works here (E209). From the device, everything that makes sense without standing in front of it is possible here. **Only on the device** is what you have to see on site: clearing the watchdog lockout (E53) and the component test ([device_use](../ux_design/device_use.md), [WA-O08](requirements/web_app.md#wa-o08)).

What the platform must do is in the requirements, one row each with its values:

- **[Backend](requirements/backend.md):** store the measured values and the log of the device, import the values recorded before the device takes over, thin out old data, and calculate on-time, stock and CO2 content (section D), the reminders (R), the alive-signal monitor (M), the push notifications (P), passing commands and settings to the device (C) and the access (A).
- **[Web app](requirements/web_app.md):** operating and triggering (O), the guided calibrations (C), the settings that go to the device (S), the entries in the event log (E), the views of state, history, messages and evaluations (V), and the app on iPhone and iPad (A).

The **event log** is the reason for a platform of our own: one timeline with the events of the device and what you enter yourself (weekly pH measurement, KH test, water change, reservoir refilled, CO2 cartridge changed …). No stand-alone solution can do exactly that. The entries also reset reminders and counters, e.g. the stock after “reservoir refilled” (E55). Clever functions of the platform only propose (E159, [BE-C02](requirements/backend.md#be-c02)).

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
- **Data volume:** Ten measured values per minute ≈ just over 5 million rows per year, which fills 500 MB in about a year. **Solution: thin out old data**, e.g. 15-minute or hourly averages after a few weeks ([BE-D03](requirements/backend.md#be-d03)).

## The alive-signal monitor

| Variant | Advantage | Disadvantage |
|---|---|---|
| **Internal (default):** scheduled function in our own backend checks “last seen” | No additional service | Alive-signal monitor and backend can fail together (bug, pausing, outage) |
| **External (ideal state):** service like Healthchecks.io, the device additionally pings it | Independent of our own backend; power outage alarm also works with backend problems | Another account, another dependency |

Trade-off: How many accounts and subscriptions is the additional independence worth? Start with internal, external as an optional extension (E26). When it warns is [BE-M01](requirements/backend.md#be-m01) (E170).

## App or web app?

| | Web app (PWA) on the home screen | Native iOS app |
|---|---|---|
| Platforms | One codebase for iPhone, iPad, any browser | iPhone and iPad |
| Distribution | No App Store, no fee | Apple developer membership approx. €99/year (otherwise self-installed apps expire after days and there is no push) |
| Push | Yes, but **only if added to the home screen** | Yes |
| Action buttons in the notification (Seen, Done) | According to current overviews **no** in Safari, only in the app | Yes |
| Time-sensitive notifications | No | Yes |
| Widgets, Live Activity (e.g. maintenance countdown) | No | Yes |
| Shortcuts integration | Limited: a shortcut can call the backend, also for the wake-up automation ([BE-C03](requirements/backend.md#be-c03), E209), but the app offers no actions of its own | Yes |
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
