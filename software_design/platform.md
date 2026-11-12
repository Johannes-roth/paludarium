---
type: topic
status: current
description: "Platform of backend and web app: what it must be able to do, the backend on Firebase and what to watch out for, alive-signal monitor, app or web app, phased plan, costs and what to do when they run high."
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

- **Core:** a single backend that also hosts the web app (E224).
- **No separate MQTT broker:** The device talks directly to the backend.
- **No Pushover** (V13 in [decisions](../project/decisions.md)).
- **Alive-signal monitor:** The default is a scheduled function in our own backend. See below.

## Backend: Firebase (E223)

The backend runs on **Firebase** in the existing Google account of the user, on the pay-as-you-go plan Blaze, which Cloud Functions need (E223):

| Part | Firebase service |
|---|---|
| Database | Firestore, a document database: each entry is a document, a small set of named values much like a form, grouped in collections |
| Logic, reminders, alive-signal monitor | Cloud Functions in TypeScript, the monitor as a scheduled function (E26) |
| Login | Firebase Authentication ([BE-A01](requirements/backend.md#be-a01)) |
| Push | Firebase Cloud Messaging ([BE-P01](requirements/backend.md#be-p01)) |
| Web app | Firebase Hosting (E224) |

Rejected were Supabase (V106) and Postgres inside Firebase with SQL Connect (V107). How the device talks to the backend is still open ([open_questions](../project/open_questions.md), “Communication path device ↔ backend”).

### What to watch out for

- **Every document counts:** Firestore bills written and read documents, free are 20,000 writes and 50,000 reads per day and 1 GiB stored ([Sources](#sources)). Ten measured values per minute are about 5 million values per year. With one document per minute and value, writing would still be free (14,400 per day), but a week chart of all values would read about 100,000 documents, twice the free reads of a day. So the values of one hour share one document: a week chart reads 168 documents, and with noting the last message ([BE-M01](requirements/backend.md#be-m01)) there are approx. 3,000 writes per day ([open_questions](../project/open_questions.md), “Data model”). Old values are thinned out ([BE-D03](requirements/backend.md#be-d03)).
- **Firestore cannot group by hour or day:** it can filter by time, but sums and averages per hour or day are not a query. The calculations of the [backend requirements](requirements/backend.md), section D, read the events of a day and calculate in a function.
- **No cap for Firestore:** Blaze has no hard cap for the whole project. The budget alert at €5 per month only sends an email, and with a delay. A spend cap, which pauses a service when its budget is used up, exists only for a few services, of ours only for Cloud Functions ([Sources](#sources)). A bug in Firestore therefore costs until someone stops it (accepted, E223). What to do then is [below](#when-the-costs-run-high).
- **If the cap of the functions acts,** Firebase pauses all functions until the next month or until the cap is lifted. Then the alive-signal monitor ([BE-M01](requirements/backend.md#be-m01)) and the pushes are silent too. The cap also acts only after a delay of minutes.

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
| Limit | budget alert at €5 per month for the project, spend cap at €5 per month for Cloud Functions only |
| Apple TV | One-time (hardware) |
| Native app (later) | approx. €99/year |

**Realistic: €0 to €1 per month.** More would come only from a bug in our own code, e.g. a query that reads in a loop: the access rules let only the user's login through ([BE-A01](requirements/backend.md#be-a01)). In Firestore such a bug costs roughly a few euros per day until it is stopped, the budget alert only reports it.

## When the costs run high

None of the following steps puts the animals at risk: everything vital runs locally ([overview](../project/overview.md#the-guiding-principles)). Without the backend the web app, the pushes and the alive-signal monitor are missing, the device shows the warning “No connection” ([FW-L08](requirements/firmware.md#fw-l08)) and keeps its values and its log for 14 days until it is connected again ([FW-L02](requirements/firmware.md#fw-l02)). So stopping is always allowed, and the order is: notice, stop, find, fix.

1. **Notice.** The budget alert comes as an email to the Google account, with a delay. The usage of each service per day is in the Firebase console under *Usage and billing*. After every deploy of functions or the web app (a *deploy* uploads a new version), look there the next day: a loop shows up there before the alert.
2. **Stop the cause, the smallest step first.** All of these can be undone:
   - **After a deploy:** go back to the version before. The web app with *Rollback* in the release history of Firebase Hosting, the functions by deploying the previous commit again or by deleting the faulty function (`firebase functions:delete <name>`).
   - **The web app reads in a loop:** close it on every iPhone, iPad and browser, then roll back as above.
   - **The device sends too much:** cut it off from the Internet, e.g. block it in the router. It keeps running locally.
   - **The functions run in a loop:** the cap of the functions pauses them by itself (above). Do not lift it before the fix.
3. **Pull the plug, only if 2 does not help and the costs keep rising:** switch the project back to the free plan Spark (Firebase console, *Usage and billing*), which removes the billing account. Then nothing can cost any more, but all functions stop, including the alive-signal monitor. Google warns that resources of a project without billing can be deleted, so the stored data is at risk ([Sources](#sources)). Switching back to Blaze turns the functions on again. An automatic switch for this was rejected (V110).
4. **Fix.** Reproduce the bug in the Firebase Emulator Suite, write a test that catches it (E225), deploy the fix and lift the cap of the functions if it acted. Look at the usage again the next day.
5. **Afterwards:** a bill caused by a bug can be put to the Cloud Billing support. Whether it is waived is up to Google.

## Sources

Values as of 12.11.2026.

- [Firestore pricing](https://firebase.google.com/docs/firestore/pricing) (Firebase): free per day 50,000 document reads, 20,000 writes, 20,000 deletes, 1 GiB stored; beyond that approx. $0.03 to $0.06 per 100,000 reads and $0.09 to $0.18 per 100,000 writes, depending on the location. The free amounts reset daily. Basis for E223.
- [Avoid surprise bills](https://firebase.google.com/docs/projects/billing/avoid-surprise-bills) and [Spend caps](https://firebase.google.com/docs/projects/billing/spend-caps) (Firebase): a budget alert only sends emails and pauses nothing. Spend cap budgets exist only for Firebase AI Logic, App Hosting, Cloud Functions and Extensions, they act after a delay of several minutes, pause the service until the end of the month by default, and lifting one can take up to an hour.
- [Disable billing usage with notifications](https://docs.cloud.google.com/billing/docs/how-to/disable-billing-with-notifications) (Google Cloud): budget notifications arrive with a delay; without billing all services of the project stop, and resources can be deleted. Basis for V110.
- [Cloud Scheduler pricing](https://cloud.google.com/scheduler/pricing) (Google Cloud): 3 jobs per month free per billing account, each further job $0.10 per month. A scheduled function is one job.
