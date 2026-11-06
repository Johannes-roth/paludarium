---
type: topic
status: current
description: Project plan with the agile approach, the path to the order, the plan for the restructuring of the repo, priorities for hardware and software, and the stage plan for the temperature.
decisions: [E72, E97, E107, E114, E117, E125, E132, E134, E135, E136, E137, E139]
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

**Steps 1 to 4 are done:** the technical review in four steps, with gaps (report in the [archive](../archive/15_review_protokoll.md), what it did not check or only roughly checked in [open_questions](open_questions.md), “Review”), and the order of Prio 1–4 on 31.10.2026 ([order list](../hardware_design/procurement/order_list.md)).

| Step | What | Status |
|---|---|---|
| 5 | Breadboard following the priorities below | **next**, as soon as the parts are here. Before that, the sections “Beim Auspacken prüfen” and “Nicht bestellt, aus der Werkstatt” of the order list. Hardware tests may already run before part D (E135) |
| 6 | **Restructuring of the repo**, part A to C ([below](#restructuring-of-the-repo-e107)) | **Part A, part B, C1, C2a, C2b, C2c, C2d, C2e, C2f, C2g, C3a and C3b done.** Open: the rest of part C (translation into English, E125) |
| 7 | **Decide the open proposals from the second look**, before the first code that switches loads (which ones are open: [open_questions](open_questions.md), “Review”). Then update the [failure analysis](../hardware_design/failure_analysis.md) | open, can run in parallel with the restructuring |
| 8 | **Preparation for the code**, part D of the restructuring ([below](#part-d-preparation-for-the-code)) | open |

- **Orders are made from the connection table.** It is the current state of the hardware. Outdated sentences in other files change nothing about the order.

## Restructuring of the repo (E107)

After the order, before the first code. The repo has grown organically and serves many purposes at the same time. It should stay understandable for humans and be efficient for Claude Code, without everything being read every time.

Four parts: A the findings from the technical review, B the new structure, C the translation into English (E125), D the preparation for the code. **Each part runs in several small PRs one after the other.** A completed step is deleted here, its PR number goes into the line “Done”. What it changed is in [log.md](../log.md). Decisions that a step needs are in [open_questions](open_questions.md) (E134).

**Done:** part A, findings from the technical review (PR #33 to #36), part B, new structure and documentation review (PR #39 to #65), from part C the step C1, glossary, connection table and assembly plan (PR #66), the preparation for the rest of part C: check scripts, procedure and templates (PR #67, #68), the step C2a, frontmatter values (PR #69), the step C2b, `ux_design/` and `industrial_design/` (PR #71), the step C2c, `software_design/` (PR #73), and the step C2d, `hardware_design/`, part 1 (PR #75), and the step C2e, `hardware_design/`, part 2 (PR #76), and the step C2f, `project/`, part 1 (PR #77), and the step C2g, open_questions (PR #78), and the step C3a, decisions E1–E100 (PR #79), and the follow-up of the findings that were named only in the PRs of C2b to C3a (PR #80), and the step C3b, decisions E101–E138 (PR #81).

### Part C: Translation into English (E125)

The current state is translated, the archive stays German, except the values of `type` and `status` in the frontmatter (E136). From part C on, the files are maintained in English. The terms are in the [glossary](glossary.md), spelling and language of `log.md` in E136. Translation is line by line, so that GitHub shows German and English side by side in the “Split” view. Every commit that only translates goes into `.git-blame-ignore-revs` in the root folder, so that `git blame` skips it.
Each step is its own PR and runs according to the procedure in [translation_steps](translation_steps.md). For C4a and C4c a review in a fresh chat comes before the merge (E139). The user starts both with a line from [working_with_claude](working_with_claude.md#templates-for-part-c-translation). The check scripts are in [`tools/`](../tools/README.md) (E137). Every further step runs with Opus (E139). The steps without a review use `check_safety_words.py` instead, which `check_all.py` runs.
- **C3 · Decisions** ([decisions](decisions.md), Opus). E and V numbers stay the same. In three PRs, C3a and C3b are done, still open: **C3c** the V numbers (approx. 7,000 words). With C3c, the quoted notes in [doc_rules](doc_rules.md) (“Three kinds of content” and the checklist) and in [review](review.md) (“Replaced parts”) switch to the English ones from the [glossary](glossary.md) (Replaced by, Changed by, Changes, Instead).
- **C4 · Rest and entry points.**
  - **C4a · [Failure analysis](../hardware_design/failure_analysis.md)** (Opus, review, approx. 8,000 words).
  - **C4b · [`procurement/`](../hardware_design/procurement/)** (Opus, approx. 7,000 words): order list, price matrix, plus texts and columns in `octopart/` as far as `check_exports.py` does not read them.
  - **C4c · Entry points** (Opus, review): [README](../README.md), [`CLAUDE.md`](../CLAUDE.md), [`hardware_design/CLAUDE.md`](../hardware_design/CLAUDE.md), heading and introduction of [`log.md`](../log.md) (E136). CLAUDE.md gets the language rule from E125. The CLAUDE.md steers every session, hence Opus and an especially careful review.
- **C5 · Identifiers** (Opus, user, 04.11.2026, E136). Whatever still carries German words or abbreviations is adapted to the glossary: the keys in `connections.json` and `layout.json`, the names in `build.py`, `template.html` and `route.py` (e.g. `leitungen`, `extern`, `STECKBRETT_A`), the abbreviations of the parts in the layout (`UWP`, `HEIZ`, `DUENG`) and the net names (`+24V_NEB`, `NEB_GND`, `HEIZ−`, `UWP−`). The net names are also in [decisions](decisions.md), hence after C3. Plus the labels on the sockets (“NEBEL 24 V”, “HEIZER”, E80), they become English (E138).
- **Documentation review** after C5, before part D (E139): the open findings in [open_questions](open_questions.md), “Findings for the documentation review”, and the checklist in [doc_rules](doc_rules.md). D1 collects the requirements from all files, so outdated content has to be gone before that.

Part C does not have to be completely finished before part D begins.

### Part D: Preparation for the code

Everything that is newly created here is in English right away (E125).
- **D1 · Collect requirements,** one file per component: firmware, watchdog, backend, web app, Apple Home. Where they go is open ([open_questions](open_questions.md), “Location of the requirements”). So far the requirements are scattered: in [platform](../software_design/platform.md) (“What the platform must be able to do”), [firmware](../software_design/firmware/), [ux_design](../ux_design/), in the E numbers, in “Firmware implications” of the connection table and in the AA proposals. Every requirement gets:
  - an ID
  - a “must” sentence
  - a link to the E number
  - a checkable criterion “counts as met when …”
  - a stage from this plan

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

## Priorities

### Hardware

| Prio | Task | Note |
|---|---|---|
| 1 | Test the display | The delivery from China has arrived. Checklist in [led_matrix](../hardware_design/display_and_controls/led_matrix.md) |
| 2 | Rotary encoder → simple operation on the device (MVP)<br>CO2 control | Encoder: the Elma E33 on its breakout board right away, also on the breadboard (E117, [encoder](../hardware_design/display_and_controls/encoder.md))<br>CO2: solenoid valve via D4184 ([co2](../hardware_design/actuators/co2.md)). **The valve is the first load that can harm the animals:** main switch, watchdog, MCP23017, RTC and the fuse holders therefore already belong to Prio 2 |
| 3 | Integrate existing hardware: circulation pump and fogger | [circulation_pump](../hardware_design/actuators/circulation_pump.md), [fogger](../hardware_design/actuators/fogger.md) |
| 4 | Water level and dosing system (ATO, fertilizer)<br>Measure the temperature | Water level and dosing: [water_level](../hardware_design/sensors/water_level.md), [dosing_pumps](../hardware_design/actuators/dosing_pumps.md), [reservoirs](../industrial_design/reservoirs.md)<br>Temperature: 2× DS18B20 ([temperature](../hardware_design/sensors/temperature.md)), only measure and display, no control yet |
| 5 | Measure conductivity | Atlas EZO-EC ([conductivity](../hardware_design/sensors/conductivity.md)) |
| 6 | Control the temperature | Following the stage plan below |

### Software

| Prio | Task | Note |
|---|---|---|
| 1 | Get the hardware running, settings directly in the code | e.g. the CO2 duration as fixed values in the code for now. **First** heartbeat to the watchdog and OTA update over Wi-Fi (E114). Until then, before every flashing over USB, take the ATtiny out of its socket so that it has no power ([watchdog_main_switch](../hardware_design/watchdog_main_switch.md)) |
| 2 | Operation on the device (HMI) | Interaction concept in [interaction_concept](../ux_design/interaction_concept.md) |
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
