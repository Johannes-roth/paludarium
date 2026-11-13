---
type: topic
status: current
description: "Platform of backend and web app: what it must be able to do, the backend on Firebase and what to watch out for, alive-signal monitor, app or web app, phased plan, costs, and the pause switch and steps when they run high."
decisions: [E23, E24, E25, E26, E50, E55, E159, E170, E205, E223, E224, E226]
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
- **No cap for Firestore:** Blaze has no hard cap for the whole project. A spend cap, which pauses a service when its budget is used up, exists only for a few services, of ours only for Cloud Functions ([Sources](#sources)). A bug in Firestore therefore costs until someone stops it (accepted, E223).
- **The budget only reports late:** its emails come about once per day, and only when a threshold is crossed, so after the last one nothing more comes ([Sources](#sources)). Hence the fast warning from Cloud Monitoring, which reports within minutes, the thresholds up to 1000 % and the pause switch (E226, [below](#when-the-costs-run-high)).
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
| Limit | budget alert at €5 per month for the project, spend cap at €5 per month for Cloud Functions only ([BE-K04](requirements/backend.md#be-k04)) |
| Fast warning (Cloud Monitoring, [BE-K03](requirements/backend.md#be-k03)) | approx. $0.25 per month: $0.10 per condition and month, two conditions, plus the evaluations |
| Apple TV | One-time (hardware) |
| Native app (later) | approx. €99/year |

**Realistic: €0 to €1 per month.** More would come only from a bug in our own code, e.g. a query that reads in a loop: the access rules let only the user's login through ([BE-A01](requirements/backend.md#be-a01)). Rough estimate: a device that writes in a loop costs a few euros per day, a web app that reloads a week chart in a loop in a browser tab left open some tens of euros per day. Hence the pause switch and the fast warning (E226).

## When the costs run high

None of the following steps puts the animals at risk: everything vital runs locally ([overview](../project/overview.md#the-guiding-principles)). Without the backend the web app, the pushes and the alive-signal monitor are missing, the device shows the warning “No connection” ([FW-L08](requirements/firmware.md#fw-l08)) and keeps its values and its log for 14 days until the backend takes them again ([FW-L02](requirements/firmware.md#fw-l02)). What a pause costs: as long as it lasts, nobody watches whether the device is alive, and its alarms come only on the device itself, not as a push (accepted, E226). So pausing is always allowed, kept as short as possible, and the order is: notice, pause, fix, resume.

1. **Notice.** The fast warning ([BE-K03](requirements/backend.md#be-k03)) comes within minutes as an email and in the Google Cloud app, the budget emails ([BE-K04](requirements/backend.md#be-k04)) about once per day. After every deploy of functions or the web app (a *deploy* uploads a new version), also look at the usage of each service in the Firebase console under *Usage and billing* the next day.
2. **Pause.** In the Firebase console, open the document `control/pause` in Firestore and set the field `paused` to `true` ([BE-K01](requirements/backend.md#be-k01)), this also works on the phone. From then on the web app, the device, the shortcuts and the functions stop. Nothing is deleted. What it still costs: at most one read per rejected request. The backend sends the push “Backend paused”, again every 24 h ([BE-K02](requirements/backend.md#be-k02)), so that the pause is not forgotten. If the functions run in a loop, their cap may already have paused them.
3. **Fix.** Find which service and since when in *Usage and billing*. Either go back to the version before (the web app with *Rollback* in the release history of Firebase Hosting, the functions by deploying the previous commit) or reproduce the bug in the Firebase Emulator Suite, write a test that catches it (E225) and deploy the fix.
4. **Resume.** Set `paused` back to `false`, lift the cap of the functions if it acted. The device sends what it kept, and the alive-signal monitor counts again from now. After a long pause that is up to 14 days of values: they must arrive bundled, or the catching up itself sets off the fast warning ([open_questions](../project/open_questions.md), “Data model”). Look at the usage again an hour later.
5. **Last resort, only if the pause does not help and the costs keep rising** (e.g. the bug is in the pause itself, or a loop of many small requests, each of which still costs one read when rejected): switch the project back to the free plan Spark (*Usage and billing*), which removes the billing account. Then nothing can cost any more, but Google warns that resources of a project without billing can be deleted, so the stored data is at risk ([Sources](#sources)). An automatic switch for this was rejected (V110).
6. **Afterwards:** a bill caused by a bug can be put to the Cloud Billing support. Whether it is waived is up to Google.

## Sources

Values as of 12.11.2026.

- [Firestore pricing](https://firebase.google.com/docs/firestore/pricing) (Firebase): free per day 50,000 document reads, 20,000 writes, 20,000 deletes, 1 GiB stored; beyond that approx. $0.03 to $0.06 per 100,000 reads and $0.09 to $0.18 per 100,000 writes, depending on the location. The free amounts reset daily. A query costs at least one read, and reading a document in the access rules costs one read even if the request is rejected. Basis for E223 and BE-K01.
- [Avoid surprise bills](https://firebase.google.com/docs/projects/billing/avoid-surprise-bills) and [Spend caps](https://firebase.google.com/docs/projects/billing/spend-caps) (Firebase): a budget alert only sends emails and pauses nothing. Spend cap budgets exist only for Firebase AI Logic, App Hosting, Cloud Functions and Extensions, they act after a delay of several minutes, pause the service until the end of the month by default, and lifting one can take up to an hour.
- [Advanced billing alerts](https://firebase.google.com/docs/projects/billing/advanced-billing-alerts-logic) (Firebase): budget alert emails are typically sent once per day, alerts from Cloud Monitoring usually faster. [Budgets](https://docs.cloud.google.com/billing/docs/reference/budget/rest/v1/billingAccounts.budgets) (Google Cloud): an email goes out when spend crosses a threshold, thresholds can lie above 100 %. Basis for E226.
- [Monitor usage](https://docs.cloud.google.com/firestore/docs/monitor-usage) (Google Cloud): Cloud Monitoring counts the documents Firestore reads and writes and can raise alerts on them. [Notification channels](https://docs.cloud.google.com/monitoring/support/notification-options) (Google Cloud): among them email and the Google Cloud console mobile app. [Observability pricing](https://cloud.google.com/monitoring/pricing) (Google Cloud): from 01.05.2026 (effective date in the price list) an alerting policy costs $0.10 per condition and month plus $0.35 per million evaluated time series. Basis for BE-K03.
- [Disable billing usage with notifications](https://docs.cloud.google.com/billing/docs/how-to/disable-billing-with-notifications) (Google Cloud): budget notifications arrive with a delay; without billing all services of the project stop, and resources can be deleted. Basis for V110.
- [Cloud Scheduler pricing](https://cloud.google.com/scheduler/pricing) (Google Cloud): 3 jobs per month free per billing account, each further job $0.10 per month. A scheduled function is one job.
