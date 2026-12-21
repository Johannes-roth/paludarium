---
type: overview
status: current
description: Introduction to the project with its purpose, guiding principles, the system at a glance and the state of the project.
decisions: [E1, E2, E5, E6, E9, E14, E25, E58]
---
# Smart Nano Paludarium – Project Overview

## What this is about

A fully automated nano paludarium (water and land part) in the bedroom. It keeps the water temperature at approx. 22 °C, refills evaporated water (ATO), doses CO2 and fertilizer and makes fog. It should **work reliably on its own** and at the same time be a **connected smart device**: with its own platform for logging, event log and reminders and with a connection to Apple Home.

Motivation: The market only has stand-alone solutions (an ATO here, a dosing pump there) that know nothing about each other. This device knows everything at the same time. It is also a learning project: vibe coding, hardware, 3D printing.

The device is built around an existing tank: **DOOA System Terra 30** (30 × 30 × 40 cm, approx. 12 L of water, filter behind the rear wall) with Mistflow fogger and Sol Stand G lamp. Details in [industrial_design/paludarium.md](../industrial_design/paludarium.md).

## The guiding principles

These principles stand above all individual decisions. If a new question comes up later, the answer should fit them.

1. **The animals depend on nothing but the device.** Everything vital runs locally. Wi-Fi, Apple Home and the cloud only bring convenience (*graceful degradation*).
2. **The device always has the last word.** Apple Home and the platform make requests, the device checks them against its own limits.
3. **Safe states are set in hardware**, not in software. For the most dangerous faults there is a barrier outside the firmware. Safe usually means “off”, but for the circulation pump, as life support, it means “on” (E5, E58).
4. **After a fault, nothing is made up.** Restart into a defined state, then carry on normally.
5. **Calm Tech.** Dark and quiet is the normal state. The system only gets as loud as the situation requires, and escalates step by step.
6. **As few services as possible.** Every account, every subscription and every third-party service is an additional source of error.
7. **Stay reasonable.** Catch the realistic faults, do not build a nuclear power plant.

## The system at a glance

```
┌──────────────────────────────────────────────────────────────┐
│ LAYER 3 · CLOUD PLATFORM (convenience, memory)               │
│ Backend: measurement history, event log, reminders, settings,│
│ alive-signal monitor (alive signal), push notifications      │
│ Web app (PWA) and shortcuts on iPhone & iPad                 │
└───────────────▲──────────────────────────────────────────────┘
                │ Device establishes the connection from inside to outside
┌───────────────┴──────────────────────────────────────────────┐
│ LAYER 2 · HOME NETWORK (coordination, local)                 │
│ Apple TV as home hub · Matter over Wi-Fi                     │
│ Light automations · Matter outlet (tank lamp)                │
└───────────────▲──────────────────────────────────────────────┘
                │ Matter
┌───────────────┴──────────────────────────────────────────────┐
│ LAYER 1 · DEVICE (life, self-sufficient)                     │
│ ESP32 · control · safety rules · diagnostics · RTC           │
│ LED matrix, encoder with press function, piezo               │
│ External watchdog + main switch · built-in heater thermostat │
└───────────────▲──────────────────────────────────────────────┘
                │ 12 V
        External desktop power supply (behind the cabinet)
```

If layer 3 fails, statistics, reminders and the shortcuts for the day are missing, the day starts at the fallback time. If layer 2 fails, you control things on the device itself and the light does not switch automatically. In no case does anything happen to the animals.

The terms in the diagram, briefly explained: The **ESP32** is a small microcontroller with Wi-Fi, the “brain” of the device. The **RTC** (*Real-Time Clock*) is a clock with its own battery, it also keeps running without power and internet. The **watchdog** is a small supervisor chip: If the firmware no longer reports in, it switches the loads off and restarts. The **main switch** is an electronic switch in front of the critical loads, it is only on when the ESP32 and the watchdog agree. The device is operated with an **encoder**, a pressable rotary knob with detents, sounds come from a **piezo**, a small sounder. **Matter** is an open smart-home standard that the device uses to talk to Apple Home. The **home hub**, here an Apple TV, runs the Apple Home automations at home. The **PWA** is a website that behaves like an app on the home screen. With the **alive signal** the device reports to the backend at regular intervals, if the report is missing, the alive-signal monitor warns. For looking things up, these and further terms are in the [glossary](glossary.md).

## Where the project stands

- **Concept:** The hardware components are chosen, the parts for Prio 1–4 are ordered (31.10.2026, [order list](../hardware_design/procurement/order_list.md)) and all here (23.11.2026). The first display tests with the ESP32 are done ([led_matrix](../hardware_design/display_and_controls/led_matrix.md)). The interaction concept on the device is in place (E59–E66) and is revised on drafts in the [HMI work package](../project/project_plan.md#hmi-work-package), with the click prototype in [`src/hmi_prototype/`](../src/hmi_prototype/README.md) (E220). The first code for the device runs on the breadboard (`src/firmware/`, `src/watchdog/`).
- **Tank:** running since 01.11.2026, planted and filled, for now without the device, with timers for light and fogger ([paludarium](../industrial_design/paludarium.md#operation-until-the-device-takes-over)).
- **Approach:** agile, in stages (E72). Everything is prepared in the workshop, then the device moves to the tank once (E282), phases in the [project_plan](../project/project_plan.md#phases-where-the-work-happens).
- **Technical review done, with gaps** ([report in the archive](../archive/15_review_protokoll.md)): [connection table](../hardware_design/connection_table.md), [failure analysis](../hardware_design/failure_analysis.md), checklist by error classes and a second look from outside. What it did not check or only roughly checked is a task each (issues listed at the top of [review](../project/review.md), paragraph “When”), caught up on before the respective step.
- **Restructuring of the repo:** Part A (findings from the technical review), part B (new structure and documentation review) and part C (translation into English with the documentation review after it) are complete, details in [log.md](log.md). The review of the way of working is done (E159, E188, E189). Part D (preparation for the code) is complete except D1e, the requirements of the operation on the device, which follows after the HMI work package: the requirements, the basic decisions, the skeleton with the CI, the safety rules for the code and the review subagent are in place (E227), plan in [project_plan](../project/project_plan.md#restructuring-of-the-repo-e107), “Restructuring of the repo”.
- **Next:** Finish M2 (main switch, watchdog and CO2 output on the breadboard), then milestone M3 of the [project_plan](../project/project_plan.md#phases-where-the-work-happens). Board D is the first one to be soldered ([#480](https://github.com/Johannes-roth/paludarium/issues/480)).
- **Biggest open decision for the implementation:** how the device talks to the backend ([open_questions](../project/open_questions.md), “Platform”). The basic decisions for the code are made: ESP-IDF with esp-matter, the watchdog in plain C, Firebase, React and how testing is done (E221 to E225). All other open questions are in [open_questions](../project/open_questions.md).
