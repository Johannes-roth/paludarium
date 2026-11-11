---
type: topic
status: current
description: Layer model (device, home network, cloud), communication from the inside out, where the data lives and where diagnostics and alarms run.
decisions: [E1, E2, E3, E11]
---
# Architecture

## Three layers of decreasing importance

| Layer | Task | May depend on |
|---|---|---|
| **1 · Device** | Control (temperature, ATO, CO2, fertilizer, fog), safety rules, short-term diagnostics, local operation, local alarm, daily rhythm | **Nothing.** No Wi-Fi, no internet, no time from the network |
| **2 · Home network** | Apple TV as home hub, Matter communication, automations (light) | Wi-Fi, Apple TV. No internet needed, Matter runs locally |
| **3 · Cloud platform** | Long-term history, event log, manual entries, reminders, long-term diagnostics, push, alive-signal monitor, access on the go, the shortcuts for the day and the wake-up (E209) | Internet, backend service |

**Guiding idea:** Each layer adds convenience, none is vital to survival.

## The device has the last word

Commands from Apple Home or the platform (“fog on”, “target temperature 23 °C”) are **requests**. The device checks them against its own limits and safety rules. No remote command can, for example, switch the heating on at a low water level. This also protects against bugs in our own backend.

Safety-relevant actuators (CO2 valve, ATO pump, heating) are not exposed individually to the outside at all, but only as **modes and intentions** (see [apple_home.md](apple_home.md)).

## Communication device ↔ cloud: from the inside out

At start-up the device itself sets up a connection to the backend and keeps it open. Both directions run over this connection: measured values up, commands down.

**Why not the other way around (cloud calls the device)?**
- That would need a port forward on the router. Then the device would be reachable from the whole internet and a possible entry point into the home network.
- With many German internet connections (DS-Lite, no public IPv4 address of their own) it is not possible at all.
- For a product, configuring the router at the customer would be unreasonable.

Picture it like this: The router is a doorman who lets everything out from the inside, but turns away anything unsolicited from the outside. A phone call that the device starts itself and does not hang up gets through.

**Side effect:** If the connection breaks and the device does not report back, the cloud knows that something is wrong at home (alive signal).

**Without a separate MQTT broker:** The device talks directly to the backend (principle “few services”). The exact mechanism (HTTPS, WebSocket, realtime function of the backend) is open ([open_questions](../project/open_questions.md), “Communication path device ↔ backend”).

## Where the data lives

| Place | Data |
|---|---|
| **Device** | Control configuration (the settings of [WA-S01](requirements/web_app.md#wa-s01)), current state, buffer of the measured values of the last days, pump counters (amount pumped since refilling, [FW-L05](requirements/firmware.md#fw-l05)) |
| **Cloud** | Entire history, event log (automatic + manual, e.g. the weekly pH measurement), reminders, remaining stock and other long-term analyses ([backend](requirements/backend.md)) |

**Store and forward:** If the connection is lost, the device buffers the measured values and the log locally and uploads them later ([FW-L02](requirements/firmware.md#fw-l02), E171).

**It follows that:** The device needs **its own clock (RTC with battery)**. Without it, offline data would have no timestamp, and schedules like “no refilling at night” would not work without a network.

**Configuration:** Settings are edited on the platform, checked by the device and stored on it. The device always works with its local copy.

## Diagnostics: where which analysis runs

| Kind | Period | Place | Examples |
|---|---|---|---|
| Short-term | Minutes to hours | **Device** (must work offline, often needs an immediate reaction) | ATO timeout, heating has no effect, fan blocked |
| Long-term | Days to weeks | **Cloud** (needs history, no immediate reaction) | Evaporation patterns, conductivity trend, consumption forecasts, course of the manual pH measurements |

Details on diagnostics: [software_design/firmware/diagnostics.md](firmware/diagnostics.md). For the pH value see [hardware_design/sensors/ph.md](../hardware_design/sensors/ph.md).

## Alarming across the layers

**Most important insight:** Every push notification to an iPhone goes through Apple’s servers. Without internet there is in principle no push notification, whether app, web app or Apple Home. It follows that:

- The **local alarm on the device** is the only tier that always works.
- A **power outage in the house** cannot be reported by the device itself, because router and device are dead then. Only an **alive-signal monitor in the cloud** can detect that: if it hears nothing for a while, it sends the push notification “Device does not report” ([BE-M01](requirements/backend.md#be-m01), E170). The absence of data is itself a signal.

Details: [ux_design/alarms.md](../ux_design/alarms.md).
