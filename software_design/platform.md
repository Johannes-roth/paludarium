---
type: topic
status: current
description: "Platform of backend and web app: what it must be able to do, the backend on Firebase and what to watch out for, alive-signal monitor, app or web app, phased plan and costs."
decisions: [E23, E24, E25, E26, E50, E55, E159, E170, E205, E223, E224]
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

## Backend: Firebase (E223)

The backend runs on **Firebase** in the existing Google account of the user, on the pay-as-you-go plan Blaze, which Cloud Functions need (E223):

| Part | Firebase service |
|---|---|
| Database | Firestore (documents) |
| Logic, reminders, alive-signal monitor | Cloud Functions in TypeScript, the monitor as a scheduled function (E26) |
| Login | Firebase Authentication ([BE-A01](requirements/backend.md#be-a01)) |
| Push | Firebase Cloud Messaging ([BE-P01](requirements/backend.md#be-p01)) |
| Web app | Firebase Hosting (E224) |

Rejected were Supabase (V106) and Postgres inside Firebase with SQL Connect (V107). How the device talks to the backend is still open ([open_questions](../project/open_questions.md), “Communication path device ↔ backend”).

### What to watch out for

- **Every document counts:** Firestore bills written and read documents, free are 20,000 writes and 50,000 reads per day and 1 GiB stored. Ten measured values per minute are about 5 million values per year. One document per minute and value would be too many, so the values of one hour share one document: approx. 1,500 writes per day, a week chart reads 168 documents ([open_questions](../project/open_questions.md), “Data model”). Old values are thinned out ([BE-D03](requirements/backend.md#be-d03)).
- **No queries per hour or per day:** the calculations of the [backend requirements](requirements/backend.md), section D, read the events of a day and calculate in a function.
- **No hard cap on Blaze:** a budget alert at €5 per month and, where Firebase offers it, a spend cap budget of the same amount (E223). A spend cap acts with a delay.

## The alive-signal monitor

| Variant | Advantage | Disadvantage |
|---|---|---|
| **Internal (default):** scheduled function in our own backend checks “last seen” | No additional service | Alive-signal monitor and backend can fail together (bug, outage) |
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

## Costs

Estimate of 12.11.2026 (E223): the device and one user stay inside the free allowances of Firebase.

| Item | Cost |
|---|---|
| Firestore, Cloud Functions, Authentication, Cloud Messaging, Hosting | €0 to approx. €1 per month, within the free allowances |
| Scheduled functions | 3 jobs per billing account free, each further one approx. $0.10 per month |
| Limit | budget alert and spend cap at €5 per month |
| Apple TV | One-time (hardware) |
| Native app (later) | approx. €99/year |

**Realistic: €0 to €1 per month.** More would come only from a bug, e.g. a query that reads in a loop; the budget catches it.
