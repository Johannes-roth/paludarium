---
type: topic
status: current
description: Project plan with the agile approach, the path to the order, the plan for the restructuring of the repo, priorities for hardware and software, and the stage plan for the temperature.
decisions: [E72, E97, E107, E114, E117, E125, E132, E134, E135, E136, E137, E139, E159]
---
# Project plan

## Approach

The project is carried out in an **agile** way (E72): not starting with the perfect final state, but building something that runs early and extending it step by step.

- **The concept ([project](./), [hardware_design](../hardware_design/), [software_design](../software_design/), [ux_design](../ux_design/) and [industrial_design](../industrial_design/)) describes the target design.** This document only sets the **order**.
- **What is cheap is designed for the final assembly right away:** power supply, fuse slots and wiring ([power_supply](../hardware_design/power_supply.md)). That way nothing has to be rewired later.
- **The guiding principles apply in every stage** ([overview](overview.md)). As soon as the device switches a load that can harm the animals, the safe states and interlocks from [control](../software_design/firmware/control.md) and [safety](../software_design/firmware/safety.md) apply to it, even if the settings are still in the code.
- **Expensive imports come late:** The Peltier cooler (Taiwan or Singapore) and the heater (Japan or USA) are expensive to import. Heating and cooling therefore come last, with their own stage plan (see below).
- Open questions about the plan are, like all open questions, in [open_questions](open_questions.md).
- **Which connection belongs to which priority** is shown by the column “Prio” of the [connection table](../hardware_design/connection_table.md). The order list is made from it.

## Path to the order

Goal: finish the hardware check and order parts, without detours (E107).

**Steps 1 to 4 and 7 are done:** the technical review in four steps, with gaps (report in the [archive](../archive/15_review_protokoll.md), what it did not check or only roughly checked in [open_questions](open_questions.md), “Review”), the order of Prio 1–4 on 31.10.2026 ([order list](../hardware_design/procurement/order_list.md)), and the decision on the proposals from the second look before the first code that switches loads (E140–E150, PR #93). AA-01, AA-16 and the conformal coating from AA-17 wait for tests on the breadboard ([open_questions](open_questions.md), “Review”).

| Step | What | Status |
|---|---|---|
| 5 | Breadboard following the priorities below | **running:** all parts of Prio 1–4 are here except the Pololu converters from Eckstein (user, 10.11.2026), the first display tests are done (Prio 1 below). Before the further assembly, the sections “Check when unpacking” and “Not ordered, from the workshop” of the order list. Hardware tests may already run before part D (E135) |
| 6 | **Restructuring of the repo**, part A to C ([below](#restructuring-of-the-repo-e107)) | **Part A, part B, C1, C2a, C2b, C2c, C2d, C2e, C2f, C2g, C3a, C3b, C3c, C4a, C4b, C4c, C5a, C5b, C5c and C5d done.** Open: the documentation review after C5 (E139), in three steps ([below](#part-c-translation-into-english-e125)), and topics 2 and 3 of the review of the way of working ([below](#review-of-the-way-of-working)) |
| 8 | **Preparation for the code**, part D of the restructuring ([below](#part-d-preparation-for-the-code)) | open |

The [HMI work package](#hmi-work-package) runs alongside, it is not needed for the order.

- **Orders are made from the connection table.** It is the current state of the hardware. Outdated sentences in other files change nothing about the order.

## Restructuring of the repo (E107)

After the order, before the first code. The repo has grown organically and serves many purposes at the same time. It should stay understandable for humans and be efficient for Claude Code, without everything being read every time.

Four parts: A the findings from the technical review, B the new structure, C the translation into English (E125), D the preparation for the code. Between C and D comes the review of the way of working. **Each part runs in several small PRs one after the other.** A completed step is deleted here, its PR number goes into the line “Done”. What it changed is in [log.md](../log.md). Decisions that a step needs are in [open_questions](open_questions.md) (E134).

**Done:** part A, findings from the technical review (PR #33 to #36), part B, new structure and documentation review (PR #39 to #65), from part C the step C1, glossary, connection table and assembly plan (PR #66), the preparation for the rest of part C: check scripts, procedure and templates (PR #67, #68), the step C2a, frontmatter values (PR #69), the step C2b, `ux_design/` and `industrial_design/` (PR #71), the step C2c, `software_design/` (PR #73), and the step C2d, `hardware_design/`, part 1 (PR #75), and the step C2e, `hardware_design/`, part 2 (PR #76), and the step C2f, `project/`, part 1 (PR #77), and the step C2g, open_questions (PR #78), and the step C3a, decisions E1–E100 (PR #79), and the follow-up of the findings that were named only in the PRs of C2b to C3a (PR #80), and the step C3b, decisions E101–E138 (PR #81), and the step C3c, decisions V1–V87 (PR #82), and the step C4a, failure analysis (PR #84), and the step C4b, `procurement/` (PR #86), and the step C4c, entry points (PR #87), and the step C5a, visible names: net names, abbreviations of the parts in the layout and labels on the sockets (PR #88), and the step C5b, keys and names in the code of the assembly plan (PR #89), and the step C5c, names and columns in `octopart/` (PR #90), and the step C5d, the names in the code of the assembly plan as in the glossary (PR #91).

### Part C: Translation into English (E125)

The current state is translated, the archive stays German, except the values of `type` and `status` in the frontmatter (E136). From part C on, the files are maintained in English. The terms are in the [glossary](glossary.md), spelling and language of `log.md` in E136. Translation is line by line, so that GitHub shows German and English side by side in the “Split” view. Every commit that only translates goes into `.git-blame-ignore-revs` in the root folder, so that `git blame` skips it.
Each step is its own PR and runs according to the procedure in [translation_steps](translation_steps.md). The user starts it with a line from [working_with_claude](working_with_claude.md#templates-for-part-c-translation). The check scripts are in [`tools/`](../tools/README.md) (E137). Every further step runs with Opus (E139). The steps without a review use `check_safety_words.py` instead, which `check_all.py` runs.
- **Documentation review** after C5, before part D (E139). D1 collects the requirements from all files, so outdated content has to be gone before that. Since restructuring B7 the content has hardly changed, almost all was translation checked by the scripts, so the review does not go through the whole checklist in [doc_rules](doc_rules.md). It solves what can be solved now instead of carrying it on (user, 08.11.2026), in three steps:
  1. The collected findings in [open_questions](open_questions.md), “Findings for the documentation review”, plus the checklist items change log and file names.
  2. Sort [open_questions](open_questions.md) and work it off: Claude solves what needs no decision (done items, duplicates, statements from memory checked against the datasheet), proposes a decision for everything that can be decided now, and the user decides in rounds, in two or three PRs by topic (safety and the proposals of step 7, firmware values, operation on the device). What waits for hardware, a test or a later stage stays, with what it waits for. **Round 1 is done** (safety and the proposals of step 7, E140–E158, PR #93), **round 2 as well** (firmware values and rules, E160–E174, PR #96), **and round 3** (operation on the device, decided against the bar for new measures, E159: E175–E181). The questions about screens and navigation from round 3 go into the [HMI work package](#hmi-work-package).
  3. A reading pass in a fresh chat for contradictions and outdated statements in the files that D1 draws on (`software_design/`, `ux_design/`, “Firmware implications” in the [connection table](../hardware_design/connection_table.md)), and the statements about the repo that are outdated with the end of part C.


### Review of the way of working

Before the code, the rules by which Claude and the user work are checked and made clearer, so that the same questions are not discussed again and again and no loops arise in which two chats want different things (user, 09.11.2026). Three topics, each its own PR. The open decisions are in [open_questions](open_questions.md), “Way of working”.

1. **Done (PR #95, E159):** the bar for protective measures and who decides what.
2. **The `CLAUDE.md` files and the working rules** ([`CLAUDE.md`](../CLAUDE.md), [`hardware_design/CLAUDE.md`](../hardware_design/CLAUDE.md), [doc_rules](doc_rules.md), [working_with_claude](working_with_claude.md), [translation_steps](translation_steps.md), [review](review.md)): what contradicts itself, what was only needed for part C, what is missing, what can go. After the documentation review, before D3, which builds the new `CLAUDE.md` files, rules and skills on them.
3. **Token usage**, together with topic 2, because the `CLAUDE.md` files are loaded in every session: what every session loads anyway, which large files are read often, which model for which task (E139), and what makes it leaner.

### Part D: Preparation for the code

Everything that is newly created here is in English right away (E125).
- **D1 · Collect requirements,** one file per component: firmware, watchdog, backend, web app, Apple Home. Where they go is open ([open_questions](open_questions.md), “Location of the requirements”). So far the requirements are scattered: in [platform](../software_design/platform.md) (“What the platform must be able to do”), [firmware](../software_design/firmware/), [ux_design](../ux_design/), in the E numbers, in “Firmware implications” of the connection table and in the AA proposals. Every requirement gets:
  - an ID
  - a “must” sentence
  - a link to the E number
  - a checkable criterion “counts as met when …”
  - a stage from this plan

  Every firmware rule is checked against E159 on the way (merge, simplify, delete), the proposals go to the user in one list ([open_questions](open_questions.md), “Firmware and operation”).

  The safety requirements come first, derived from the guiding principles and the failure analysis. Open values (limits, times) refer to their item in [open_questions](open_questions.md).
- **D2 · Basic decisions** as a proposal with an E number in [decisions](decisions.md): framework and build tool for firmware and watchdog, backend service, web framework, how testing is done. The questions are in [open_questions](open_questions.md) under “Preparation for the code”, the backend service under “Platform”.
- **D3 · Set up the repo for Claude Code:**
  - the top-level folder `src/` for the code (E133), in it `firmware/`, `watchdog/`, `backend/`, `web/`, `shared/`, each with its own `CLAUDE.md` (commands for building, testing, flashing, link to the concept under `software_design/`)
  - path-scoped rules under `.claude/rules/`, e.g. the safety rules for everything under `src/firmware/` and `src/watchdog/`
  - a hook that runs `build.py` after every change to the connection table
  - a few skills of our own, e.g. “Record a decision” and “Safety check against the guiding principles”
  - a review subagent without prior knowledge that makes the “second look from outside” a routine
  - **Tasks as GitHub issues** (E134): create labels for the areas and milestones for the priorities and stages. The tasks from [open_questions](open_questions.md) become issues, as do the checklists of the parts that “Test early on the prototype” refers to there. Results then go into the file of the topic, open_questions keeps the open decisions.
- **D4 · Scaffolding for checks:**
  - logic (control, alarm levels, state machines) separate from the hardware, with unit tests on the computer
  - a fixed format for the output on the serial console, so that Claude can read it at the breadboard
  - CI on GitHub that builds and tests on every PR
  - the message formats in `shared/` as a schema, before device, backend and web app invent them each on their own

## HMI work package

The concept for the operation on the device (E59–E66, [interaction_concept](../ux_design/interaction_concept.md), [device_use](../ux_design/device_use.md), [alarms](../ux_design/alarms.md)) is revised on drafts instead of in lists: diagrams, wireframes, screen designs and A/B variants (user, 10.11.2026). The open questions are in [open_questions](open_questions.md), “Operation on the device”. E59–E66 apply until the work package changes them, the user can reopen them (E159, point 3).

- **Starting material:** the analysis of the models for the rotary operation in the [archive](../archive/16_vorbilder_drehbedienung.md). It stays there and is read for this work package (user).
- **Click prototype in the browser** with exactly the resolution of the matrix: 64 × 32 pixels, one LED is one pixel, scaled up sharply without smoothing, optionally in the real size of 80 × 40 mm. Encoder with the mouse wheel (one detent per step) and a click as press. A/B variants can be switched. It needs no firmware and therefore does not wait for part D.
- **Type tester:** pixel fonts side by side on 64 × 32 with all interface texts from the [glossary](glossary.md).
- **Icon language and sound design** belong to the work package, they are planned tasks and not optional (user, 10.11.2026). The icons are drawn in the click prototype, the sounds are checked on the piezo ([sound_design](../ux_design/sound_design.md)).
- **When:** after the documentation review, in parallel with part D. Done before D1 collects the requirements of the operation on the device and before software Prio 2. D1 begins with the safety requirements anyway.

## Priorities

### Hardware

| Prio | Task | Note |
|---|---|---|
| 1 | Test the display | First tests with the ESP32 done (02. and 03.11.2026, slow output without level shifters): drive, pixel order and orientation are known. Open: the fast output with DMA and grayscale on the final pins with level shifters, current draw. Checklist in [led_matrix](../hardware_design/display_and_controls/led_matrix.md) |
| 2 | Rotary encoder → simple operation on the device (MVP)<br>CO2 control | Encoder: the Elma E33 on its breakout board right away, also on the breadboard (E117, [encoder](../hardware_design/display_and_controls/encoder.md))<br>CO2: solenoid valve via D4184 ([co2](../hardware_design/actuators/co2.md)). **The valve is the first load that can harm the animals:** main switch, watchdog, MCP23017, RTC and the fuse holders therefore already belong to Prio 2 |
| 3 | Integrate existing hardware: circulation pump and fogger | [circulation_pump](../hardware_design/actuators/circulation_pump.md), [fogger](../hardware_design/actuators/fogger.md) |
| 4 | Water level and dosing system (ATO, fertilizer)<br>Measure the temperature | Water level and dosing: [water_level](../hardware_design/sensors/water_level.md), [dosing_pumps](../hardware_design/actuators/dosing_pumps.md), [reservoirs](../industrial_design/reservoirs.md)<br>Temperature: 2× DS18B20 ([temperature](../hardware_design/sensors/temperature.md)), only measure and display, no control yet |
| 5 | Measure conductivity | Atlas EZO-EC ([conductivity](../hardware_design/sensors/conductivity.md)) |
| 6 | Control the temperature | Following the stage plan below |

### Software

| Prio | Task | Note |
|---|---|---|
| 1 | Get the hardware running, settings directly in the code | e.g. the CO2 duration as fixed values in the code for now. **First** heartbeat to the watchdog and OTA update over Wi-Fi (E114). Until then, before every flashing over USB, take the ATtiny out of its socket so that it has no power ([watchdog_main_switch](../hardware_design/watchdog_main_switch.md)) |
| 2 | Operation on the device (HMI) | Interaction concept in [interaction_concept](../ux_design/interaction_concept.md), after the [HMI work package](#hmi-work-package) |
| 3 | Frontend functional, plus the backend | Backend service still open ([platform](../software_design/platform.md)) |
| 4 | Connection to Apple Home | [apple_home](../software_design/apple_home.md) |
| 5 | Design of the frontend | |

## Temperature stage plan

| Stage | Cooling | Heating | What it clarifies |
|---|---|---|---|
| **1** | none | a normal, low-cost 20 W heater (230 V, approx. €10), independent of the device | Are 20 W enough? |
| **2** | none | 1 or 2 Nissō Super Mini 20 W, switched by the device (E71) | Heating in the target design |
| **3** | Peltier cooler (AQ-75C), converted, cooling only | Nissō, alternating with the cooler | Cooling in summer |
| **4** | Peltier with H-bridge | Peltier heating by reversing the polarity, to be tested | Does Peltier heating replace the Nissō? |

### Stage 1: Test with a low-cost heater

- A normal 230 V aquarium heater with approx. 20 W, adjustable if possible. It is **not** connected to the device, but controls itself.
- It sits where the Nissō will sit later (passage between K1 and K2), if it fits in.
- **Measure:** the water temperature with a thermometer, from hardware Prio 4 on also with the DS18B20 of the device. A plug-in energy meter helps: consumption per day divided by 24 hours gives the mean heat demand in watts.
- **Result:** If it holds the tank even on cold days and after a water change in a reasonable time, **one** Nissō is enough. Otherwise it will be two. The estimate in [heating](../hardware_design/actuators/heating.md) expects a demand of approx. 10–13 W in continuous operation.

### Stage 2: Install the Nissō

- 1 or 2 Nissō Super Mini 20 W (or the identical MINEHO), depending on the result of stage 1. Best order two, otherwise the second one is the spare.
- **Requires “Control the temperature” (hardware Prio 6):** Without the device, the Nissō would heat to its fixed 26 °C, which is too warm for the Caridina (the shrimp in the tank). The device therefore switches it via D4184 and controls to approx. 22 °C.
- From here on the interlocks from [control](../software_design/firmware/control.md) apply: heating only at water level “OK”, heating disabled when the temperature probes disagree, on-time logged.

### Stage 3: Convert and install the cooler

- Convert the AQ-75C following the conversion plan in [cooling](../hardware_design/actuators/cooling.md#plan): before that, run it once in its original state as a reference, original controller out, Noctua fan in, cold block and heat sink into our own enclosure.
- **Still without H-bridge, so cooling only.** The Peltier is switched on and off in one direction, via a D4184 on F2 (E97). Whether 3.3 V at the gate is enough is open ([open_questions](open_questions.md)).
- The cooler cools in summer, the Nissō heat in winter. Both work alternately and never at the same time.
- Fan control, heat-sink sensor and tach monitoring already belong to this stage ([cooling](../hardware_design/actuators/cooling.md), “Electrics”).

### Stage 4: Heating by reversing the polarity (optional)

- Install the H-bridge (BTS7960) and test heating by reversing the polarity ([cooling](../hardware_design/actuators/cooling.md#heating-by-reversing-the-polarity)).
- **If the heating power is enough, the Nissō can come out again.** Then there is one part less in the tank.
- **Probably the riskiest topic in the project:**
  - There is no manufacturer approval for heating mode.
  - Condensation can form on the heat sink, right next to the electronics.
  - Above all: **The Peltier has no thermostat of its own.** If it gets stuck in heating mode, it brings more heat into the water than the 75 W it draws, and only the firmware and the main switch stop it (V6). With the Nissō, their fixed thermostat also takes effect (E71).
  - If the Nissō go, this second limit therefore goes too. Weigh this up in the decision after stage 4.
  - DYT names two conditions for a conversion of one's own with heating: robust overtemperature protection and enough flow at the pipes ([cooling](../hardware_design/actuators/cooling.md#heating-by-reversing-the-polarity)). Open points on this are in [open_questions](open_questions.md).
