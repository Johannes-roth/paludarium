---
type: topic
status: current
description: "Connection to Apple Home over Matter: role of Apple Home, modes instead of parts, waking up and light, setup."
decisions: [E18, E19, E20, E21, E22, E50, E180, E181, E184]
---
# Apple Home and Matter

## Role of Apple Home

**In daily use the web app is the control center, Apple Home only an extra (E50).**

- Apple Home provides only what the web app cannot do: **signals from the Apple ecosystem** (sleep rhythm, waking up) and the **connection to the Matter outlet** of the lamp.
- Convenient things like “Start day” may exist in Apple Home **in addition**, but never only there. Everything that works in Apple Home also always works in the web app.
- Measured values and operation belong on our own platform ([platform](platform.md)). What is additionally visible in Apple Home is nice-to-have.
- **Setup** via Apple Home is fine (see below).

**Hub:** An Apple TV 4K (3rd generation, Wi-Fi, 64 GB) serves as the home hub (E184). Automations run on it locally, even without internet, as long as Wi-Fi and Apple TV are running.

## What Apple Home understands

Apple Home knows only a fixed list of standard device types (lamps, outlets, switches, thermostats, various sensors). Custom device types do not exist, and even official Matter types are not always accepted (known example: Matter water valve is rejected).

→ The device appears as a **collection of standard building blocks**. pH, conductivity, water levels and diagnostics cannot be displayed and belong on the platform.

## Modes instead of parts

**Intentions** are exposed to the outside, not actuators:

| In Apple Home | Purpose |
|---|---|
| Switch “Day starts” | Receives the wake-up trigger from the iPhone. Switch on by hand = start the day, switch off = reset the day start (E18). Also in the web app |
| Sensor “Light should be on” | Controls the light outlet via an automation |
| Switch “Day ends” | Ends the day early: light off, CO2 off and the quiet hours from now on until the next start of the day (E180). Also in the web app |
| Switch “Fog allowed” | Optional (Nice-to-have) |
| Switch “Maintenance” | Optional |
| Temperature sensor | Optional (Nice-to-have) |

**CO2 valve, ATO pump and heating do not appear in Apple Home.** Fits the principle “the device has the last word”.

**Optional, not part of the device: leak sensor under the tank.** A separate Apple Home sensor as additional safety, independent of the ESP32 and the backend (V58). Candidate: **IKEA KLIPPBOK** (Matter over Thread, no IKEA hub needed, its own signal tone even without a connection, approx. €7, two AAA batteries). Needs a home hub with Thread or another Thread border router (a device that connects Thread to the home network). Our Apple TV has no Thread (E184), so the sensor would need e.g. a HomePod mini. One test reports occasional dropped connections after pairing.

**Device types (E181):** The switches are *On/Off Plug-in Units*, “Light should be on” is a *Contact Sensor*, the temperature a *Temperature Sensor*. All three are on the list of the types that Apple Home supports ([Sources](#sources)). A *Generic Switch* would only know short presses. The test on the prototype confirms the choice ([open_questions](../project/open_questions.md), “Test early on the prototype”).

Passing on the alarms of the device via Apple Home is an idea for later ([open_questions](../project/open_questions.md), “Ideas for later”, V94).

## Sequence: waking up and light

**The device is the brain, Apple Home is only the relay.**

```
iPhone: sleep mode ends / alarm clock
   │  Shortcuts automation “Waking Up”
   ▼
Apple Home: sets switch “Day starts” on the device
   ▼
Device: calculates the day (light, CO2, fog)
   │  sets sensor “Light should be on” = active
   ▼
Apple Home: automation “Sensor active → outlet on”
   ▼
Matter outlet: tank lamp on
   │  … after the light duration: sensor inactive → outlet off
   ▼
Device: ambient light sensor checks whether it is really bright
```

- All the logic is on the device (and the settings on the platform). Apple Home runs only two very simple automations.
- If no wake-up signal arrives, the device starts at the fallback time with the default (see [operation](firmware/operation.md), light duration and fallback time in [FW-O01](requirements/firmware.md#fw-o01) and [FW-O02](requirements/firmware.md#fw-o02)).
- Starting and resetting also always work in the web app (E50).
- “Waking Up” is a **personal automation in the Shortcuts app** and runs on the iPhone, not on the Apple TV.

**Weak point:** If the Apple TV fails, the light does not switch. No danger for a few hours. The device notices it through the diagnosis “Light should be on, but dark” and warns.

## Setup

Applies to a device that has only one user. There are no functions for it on the device itself (V36).

- **Pairing:** A Matter device that is not yet paired opens pairing by itself after start-up. You scan the code with the Home app. In doing so, Apple Home also hands over the Wi-Fi credentials via Bluetooth. The code is on a sticker under the device and in a `.env` file that does not go into the repo because of `.gitignore`. It is not in the repo itself, not even as long as it is private.
- **Access to the backend:** Is entered permanently into the firmware when flashing. The key comes from the `.env` file in the process, not from the code in the repo. This way the device automatically belongs to our own account, a linking code is not needed.
- **Changing Wi-Fi** (new router, new password): Apple Home does not change the Wi-Fi data afterwards. Therefore erase the memory of the ESP32 over USB on the laptop and pair again. Happens every few years.
- **Factory reset:** the same way, over USB on the laptop.

## Technical constraints

- **Matter over Wi-Fi**, not Thread. The device needs Wi-Fi anyway for the cloud.
- **The firmware itself must be a Matter device** (e.g. via the Matter SDK from Espressif). ESPHome is ruled out, because there is no Home Assistant.
- **Apple TV without Thread** (E184): The Wi-Fi model with 64 GB has neither Ethernet nor Thread, only the model with Ethernet and 128 GB has both. For the paludarium it does not matter: the device uses Matter over Wi-Fi, and both models are a home hub for Matter ([Sources](#sources)).
- **Certification:** Not needed for personal use, Apple Home then only shows the warning “not certified”. Only becomes relevant when the device is to be sold (cost of official Matter certification).

## Test early on the prototype

Apple ecosystems like to hold surprises at such points. The points to check (sensor as trigger, “Waking Up” with sleep mode ended manually, switch “Day starts” as reset, re-pairing after USB reset) are collected in [open_questions](../project/open_questions.md).

## Sources

- [Matter Development and Testing with/on Apple Devices](https://project-chip.github.io/connectedhomeip-doc/_sources/guides/darwin.md) (Matter SDK documentation, as of 10.11.2026): table of the device types supported in Apple Home, among them On/Off Plug-In Unit (0x010A), Contact Sensor (0x0015), Temperature Sensor (0x0302), Generic Switch (0x000F) only as a momentary switch. The list says itself that it is not exhaustive and may be out of date. Basis for E181.
- [Apple TV 4K (3rd generation) – Tech Specs](https://support.apple.com/en-mk/111839) (Apple, as of 10.11.2026): Thread and Gigabit Ethernet only in the Wi-Fi + Ethernet model with 128 GB, the Wi-Fi model has 64 GB. Thread accessories need a Thread-enabled home hub, e.g. Apple TV 4K or HomePod mini, or a third-party Thread border router. Matter is supported by both models according to retailer pages ([Costco](https://www.costco.com/p/-/apple-tv-4k-64gb-wi-fi/4000094162)). Basis for E184.
