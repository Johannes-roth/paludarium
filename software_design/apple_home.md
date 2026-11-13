---
type: topic
status: current
description: "Connection to Apple Home over Matter and the shortcuts on the iPhone: role of Apple Home, the sensor for the light, the shortcuts for the day, waking up and light, setup, technical constraints. The rules are in the Apple Home and backend requirements."
decisions: [E18, E21, E22, E50, E180, E181, E184, E207, E208, E209]
---
# Apple Home, shortcuts and Matter

What the firmware must do toward Apple Home is in the [Apple Home requirements](requirements/apple_home.md), what the backend does for the shortcuts in the [backend requirements](requirements/backend.md#be-c03). Those are the one place of their rules. This file explains the role of Apple Home and the shortcuts and how the parts work together.

## Role of Apple Home

**In daily use the web app is the control center, Apple Home and the shortcuts are only extras (E50).**

- Apple Home provides only what the web app cannot do: the **connection to the Matter outlet** of the lamp.
- The **signals from the Apple ecosystem** (waking up) and the convenient buttons such as “Start day” come from **shortcuts** in the Shortcuts app on the iPhone (E209, [below](#shortcuts-for-the-day)). They never exist only there: everything they do also works in the web app.
- Measured values and operation belong on our own platform ([platform](platform.md)). Apple Home shows no measured values (E208).
- **Setup** via Apple Home is fine (see below).

**Hub:** An Apple TV 4K (3rd generation, Wi-Fi, 64 GB) serves as the home hub (E184). Automations run on it locally, even without internet, as long as Wi-Fi and Apple TV are running.

## What Apple Home understands

Apple Home knows only a fixed list of standard device types (lamps, outlets, switches, thermostats, various sensors). Custom device types do not exist, and even official Matter types are not always accepted (known example: Matter water valve is rejected). A switch shows only on or off and cannot say what it has done.

→ The device appears in Apple Home only as **one sensor** for the light. pH, conductivity, water levels and diagnostics cannot be displayed and belong on the platform.

## Modes instead of parts

**Intentions** are exposed to the outside, not actuators:

| In Apple Home | Purpose |
|---|---|
| Sensor “Light should be on” | Controls the light outlet via two automations ([AH-E02](requirements/apple_home.md#ah-e02)) |

**Nothing else appears in Apple Home** (E208, E209): no part such as the CO2 valve, the ATO pump or the heating, which fits the principle “the device has the last word”, no switches for the day (V100), for fog or maintenance (V99) and no measured values. Apple Home therefore sends the device no commands.

**Optional, not part of the device: leak sensor under the tank.** A separate Apple Home sensor as additional safety, independent of the ESP32 and the backend (V58). Candidate: **IKEA KLIPPBOK** (Matter over Thread, no IKEA hub needed, its own signal tone even without a connection, approx. €7, two AAA batteries). Needs a home hub with Thread or another Thread border router (a device that connects Thread to the home network). Our Apple TV has no Thread (E184), so the sensor would need e.g. a HomePod mini. One test reports occasional dropped connections after pairing.

**Device type (E181):** the sensor is a *Contact Sensor* ([AH-E01](requirements/apple_home.md#ah-e01)), on the list of the types that Apple Home supports ([Sources](#sources)). A sensor cannot be switched by mistake. The test on the prototype is part of the criterion of AH-E01.

Passing on the alarms of the device via Apple Home is an idea for later ([open_questions](../project/open_questions.md), “Ideas for later”, V94).

## Shortcuts for the day

A **shortcut** is a button of your own in Apple's Shortcuts app. It can be put into the Control Center, on the home screen, on the Action button or be started with Siri, and it can show its answer ([Sources](#sources)). Four shortcuts cover the day (E209):

| Shortcut | What the device does |
|---|---|
| “Start day” | Starts the day ([FW-O01](requirements/firmware.md#fw-o01)), also from the automation “Waking Up”, but from it only at home (below). While the day runs it changes nothing |
| “Sleep in” | Resets the day start ([FW-O03](requirements/firmware.md#fw-o03)): light and CO2 off, quiet hours again, the next wake-up or the fallback time starts the day |
| “End day” | Ends the day early: light off, CO2 off and the quiet hours until the next day start ([FW-O04](requirements/firmware.md#fw-o04), E180) |
| “Resume day” | Switches “End day” off again before the next day start, the plan of the day goes on ([FW-O04](requirements/firmware.md#fw-o04)) |

- Each shortcut sends the same command as the button in the web app to the backend, over the internet ([BE-C03](requirements/backend.md#be-c03)). The backend passes it on and answers with one sentence about what the device did, e.g. “Day already running since 07:00, light until 15:00.” The shortcut shows it.
- The shortcuts log in with a key of their own, which allows only these four commands ([BE-A02](requirements/backend.md#be-a02)).
- **Waking up counts only at home** (E209): the automation “Waking Up” runs “Start day” only while the iPhone is in the home Wi-Fi. On holiday, also in another time zone, waking up starts nothing at home, the day there starts at the fallback time. Tapped by hand, the shortcuts work from anywhere.
- Every button has its own name and its own effect. That is the reason for the shortcuts: a switch in Apple Home would show only on or off, and the same tap would do different things depending on the time (V100).

## Sequence: waking up and light

**The device is the brain, Apple Home is only the relay to the lamp.**

```
iPhone: sleep mode ends / alarm clock
   │  Shortcuts automation “Waking Up” runs “Start day”, only in the home Wi-Fi
   ▼
Backend: passes the command on
   ▼
Device: calculates the day (light, CO2, fog)
   │  sets sensor “Light should be on” = closed
   ▼
Apple Home: automation “Sensor closes → outlet on”
   ▼
Matter outlet: tank lamp on
   │  … after the light duration: sensor opens → outlet off
   ▼
Device: ambient light sensor checks whether it is really bright
```

- All the logic is on the device (and the settings on the platform). Apple Home runs only two very simple automations, one for “closes” and one for “opens”. “Closed” means “Light should be on”, so that a device that has just started and has not set the sensor yet reports “open” and does not switch the lamp on (E207, [AH-E02](requirements/apple_home.md#ah-e02)).
- If no wake-up signal arrives, the device starts at the fallback time with the default (see [operation](firmware/operation.md), light duration and fallback time in [FW-O01](requirements/firmware.md#fw-o01) and [FW-O02](requirements/firmware.md#fw-o02)).
- Starting, resetting and ending the day also always work in the web app (E50).
- “Waking Up” is a **personal automation in the Shortcuts app** and runs on the iPhone, not on the Apple TV.

**Weak points:**
- **Without internet** (or with the device offline) the shortcuts do nothing and say so. The day then starts at the fallback time, the lamp can still be switched in the Home app (accepted, E209).
- **If the Apple TV, the Wi-Fi or the outlet fails,** the light does not switch. No danger for a few hours. If it stays off, the device notices it through the diagnosis “Light should be on, but dark” ([FW-D03](requirements/firmware.md#fw-d03)) and warns. If it stays on, at worst through the night, there is no warning: the light sensor also sees the room light, so a check the other way round would warn every evening. One sees the lamp in the bedroom and switches it off in the Home app or at the plug, a night of light harms neither animals nor plants (accepted, E208).

## Setup

Applies to a device that has only one user. There are no functions for it on the device itself (V36).

- **Pairing:** A Matter device that is not yet paired opens pairing by itself after start-up ([AH-S01](requirements/apple_home.md#ah-s01)). You scan the code with the Home app, which also hands over the Wi-Fi credentials via Bluetooth. The code is on a sticker under the device, for building it comes from the `.env` file, which `.gitignore` keeps out of the repo. If the Home app does not find the device, restart it by pulling the plug, then it opens pairing again.
- **In the Home app after pairing:**
  - name the sensor “Light should be on” (English, E138)
  - two automations for the light outlet: “Light should be on” closes → outlet on, opens → outlet off
- **Shortcuts on the iPhone:**
  - in the web app create the key for the shortcuts ([WA-A02](requirements/web_app.md#wa-a02)), it is shown only once
  - in the Shortcuts app create the four shortcuts of the table above: each calls the address of its command with the key and shows the answer ([BE-C03](requirements/backend.md#be-c03))
  - put them where they are handy: Control Center, home screen, Action button
  - the personal automation “Waking Up” → if the iPhone is in the home Wi-Fi (its name), run “Start day”, otherwise nothing. Set to run without asking ([sequence](#sequence-waking-up-and-light))
- **Access to the backend:** The key of the device is built into the firmware when flashing, from the `.env` file ([BE-A01](requirements/backend.md#be-a01)). This way the device automatically belongs to our own account, a linking code is not needed.
- **Changing Wi-Fi** (new router, new password): Apple Home does not change the Wi-Fi data afterwards. Therefore erase only the Matter and Wi-Fi data of the ESP32 over USB on the laptop and pair again ([AH-S02](requirements/apple_home.md#ah-s02)). Settings, calibrations, locks and the log stay, the log of the time without Wi-Fi goes up afterwards. For the Home app it is a new device: remove the old one and set up the two automations above again. The shortcuts stay as they are, only the automation “Waking Up” gets the name of the new Wi-Fi. Happens every few years.
- **Factory reset:** over USB on the laptop, erase the whole flash and flash the firmware again ([AH-S02](requirements/apple_home.md#ah-s02)). That also deletes every lock until “Re-enable” (E192), unlike a change of Wi-Fi.

## Technical constraints

- **Matter over Wi-Fi**, not Thread ([AH-E01](requirements/apple_home.md#ah-e01)). The device needs Wi-Fi anyway for the cloud.
- **The firmware itself is a Matter device** ([AH-E01](requirements/apple_home.md#ah-e01)), with esp-matter, the Matter SDK from Espressif, on ESP-IDF (E221). ESPHome is ruled out, because there is no Home Assistant.
- **Apple TV without Thread** (E184): The Wi-Fi model with 64 GB has neither Ethernet nor Thread, only the model with Ethernet and 128 GB has both. For the paludarium it does not matter: the device uses Matter over Wi-Fi, and both models are a home hub for Matter ([Sources](#sources)).
- **Certification:** Not needed for personal use, Apple Home then only shows the warning “not certified”. Only becomes relevant when the device is to be sold (cost of official Matter certification).

## Test early on the prototype

Apple ecosystems like to hold surprises at such points. What the firmware must show on the prototype (device type, the sensor after a restart, pairing again after erasing over USB) is in the criteria of the [Apple Home requirements](requirements/apple_home.md). What only concerns Apple (the sensor as a reliable trigger, how the Home app shows the open sensor, “Waking Up” with sleep mode ended manually and running “Start day” without asking, the speed of the chain) is in the issues [#143](https://github.com/Johannes-roth/paludarium/issues/143), [#146](https://github.com/Johannes-roth/paludarium/issues/146), [#144](https://github.com/Johannes-roth/paludarium/issues/144) and [#145](https://github.com/Johannes-roth/paludarium/issues/145).

## Sources

- [Matter Development and Testing with/on Apple Devices](https://project-chip.github.io/connectedhomeip-doc/_sources/guides/darwin.md) (Matter SDK documentation, as of 10.11.2026): table of the device types supported in Apple Home, among them On/Off Plug-In Unit (0x010A), Contact Sensor (0x0015), Temperature Sensor (0x0302), Generic Switch (0x000F) only as a momentary switch. The list says itself that it is not exhaustive and may be out of date. Basis for E181.
- [Apple TV 4K (3rd generation) – Tech Specs](https://support.apple.com/en-mk/111839) (Apple, as of 10.11.2026): Thread and Gigabit Ethernet only in the Wi-Fi + Ethernet model with 128 GB, the Wi-Fi model has 64 GB. Thread accessories need a Thread-enabled home hub, e.g. Apple TV 4K or HomePod mini, or a third-party Thread border router. Matter is supported by both models according to retailer pages ([Costco](https://www.costco.com/p/-/apple-tv-4k-64gb-wi-fi/4000094162)). Basis for E184.
- [BooleanStateBehavior.State](https://matter-js.github.io/docs/interfaces/_matter_node.behaviors.BooleanStateBehavior.State-1.html) (matter.js documentation, quoting the Matter specification 1.3, cluster § 1.7.4.1, as of 11.11.2026): in a Contact Sensor, StateValue false means open or no contact, true closed or contact. [Matter Contact Sensor](https://docs.espressif.com/projects/arduino-esp32/en/latest/matter/ep_contact_sensor.html) (Espressif, Arduino-ESP32, as of 11.11.2026): StateValue starts as false, open, until the program sets the real value. Basis for E207 (1).
- [Use Control Center to run shortcuts](https://support.apple.com/guide/shortcuts/apd06a9201d4/ios) and [What’s new in Shortcuts for iOS 18](https://support.apple.com/121131) (Apple, as of 11.11.2026): from iOS 18 a shortcut can be put into the Control Center, it also runs from Siri, the Action button, the home screen and widgets. Basis for E209.
