---
type: topic
status: current
description: Project plan with the agile approach, the path to the order, the plan for the restructuring of the repo, priorities for hardware and software, and the stage plan for the temperature.
decisions: [E72, E97, E107, E114, E117, E125, E132, E134, E135, E137, E139, E159, E188, E189]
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
| 6 | **Restructuring of the repo**, part A to C ([below](#restructuring-of-the-repo-e107)) | **Part A to C done**, with the documentation review after part C (E139). Then the review of the way of working (E159, E188, E189). Next: part D (step 8) |
| 8 | **Preparation for the code**, part D of the restructuring ([below](#part-d-preparation-for-the-code)) | **running:** D0, D1a to D1d and D2 done, next D3a. D1e follows after the [HMI work package](#hmi-work-package) (user, 11.11.2026) |

The [HMI work package](#hmi-work-package) runs alongside, it is not needed for the order.

- **Orders are made from the connection table.** It is the current state of the hardware. Outdated sentences in other files change nothing about the order.

## Restructuring of the repo (E107)

After the order, before the first code. The repo has grown organically and serves many purposes at the same time. It should stay understandable for humans and be efficient for Claude Code, without everything being read every time.

Four parts: A the findings from the technical review, B the new structure, C the translation into English (E125), D the preparation for the code. **Each part runs in several small PRs one after the other.** A completed step is deleted here, its PR number goes into the line “Done”. What it changed is in [log.md](../log.md). Decisions that a step needs are in [open_questions](open_questions.md) (E134).

**Done:** part A, findings from the technical review (PR #33 to #36), part B, new structure and documentation review (PR #39 to #65), part C, translation into English with its check scripts, deleted afterwards (PR #66 to #91, E125, E137, E188), and the documentation review after it (PR #92, #93, #96, #97 and #102, E139), as well as the review of the way of working: the bar for protective measures, the working rules and the token usage (PR #95, #104 and #105, E159, E188, E189), D0 of part D, the way of working slimmed down for the code phase (PR #107, E190), D1a, the safety requirements of firmware and watchdog (PR #108, E191), D1b, the rest of the firmware: control, daily rhythm and modes, diagnostics, alarms, log and data (PR #109, E203), D1c, backend and web app (PR #110, E205, E206), and D1d, Apple Home and the shortcuts (PR #112, E207 to E209), and D2, the basic decisions for firmware, watchdog, backend, web app and testing (PR #122, E221 to E225).

### Part D: Preparation for the code

Everything that is newly created here is in English right away (E125).
- **D1 · Collect requirements,** one file per component in [`software_design/requirements/`](../software_design/requirements/): firmware, watchdog, backend, web app, Apple Home. Every requirement has an ID, a “must” sentence with its values, the E number, a checkable criterion “counts as met when …” and a stage from this plan. The requirement is the one place of its rule and its values, the code names its ID ([doc_rules](doc_rules.md), “Requirements”). Each sub-step moves the rules it collects out of their topic files, which link to the IDs from then on, checks every rule and every reminder, warning and alarm against E159 on the way (merge, simplify, delete, lower level) and puts its proposals to the user in one list. Open values (limits, times) refer to their item in [open_questions](open_questions.md). Sub-steps, one PR each, D1e out of order (D1a, the safety requirements, D1b, the rest of the firmware, D1c, backend and web app, and D1d, Apple Home, are done, see “Done” above):
  - **D1e · Operation on the device,** after the [HMI work package](#hmi-work-package) and before software Prio 2. D3 does not wait for it: it does not need the requirements of the operation on the device, and most of these are still decided in the work package (user, 11.11.2026). Files: [interaction_concept](../ux_design/interaction_concept.md), [device_use](../ux_design/device_use.md), [sound_design](../ux_design/sound_design.md).
- **D3 · Foundation for the code,** three PRs, D3a to D3c (the former steps D3, set up the repo for Claude Code, and D4, scaffolding for checks, merged into one, user, 13.11.2026). **Goal:** Claude builds the code largely on its own and checks its own work automatically, because the user does not review code. Only the minimum, further `CLAUDE.md` files, rules, hooks and skills only when a concrete problem calls for it ([open_questions](open_questions.md), “What the way of working still lacks for code (D3)”). Short instructions, few hard rules: the current models follow every rule closely and work better with a lean context.
  - **D3a · Tasks as GitHub issues** (E134, confirmed by the user instead of a file in the repo, 13.11.2026). Labels for the area (`firmware`, `watchdog`, `backend`, `web`, `shared`, `hardware`, `hmi`, `docs`) and for the kind (`breadboard-test` for what the user does at the hardware, `safety` for code that switches loads). Milestones, each a goal that is done when all its issues are closed and that may run in parallel with others: M0 foundation (this step D3), M1 hardware runs (hardware Prio 1, software Prio 1), M2 first load: CO2 (hardware Prio 2), M3 circulation pump and fogger (hardware Prio 3), M4 water level, dosing, measure the temperature (hardware Prio 4), M5 conductivity (hardware Prio 5), M6 operation on the device (software Prio 2), M7 backend and web app (software Prio 3), M8 Apple Home (software Prio 4), M9 design of the web app (software Prio 5), T1 to T4 the stages of the [temperature stage plan](#temperature-stage-plan), and HMI for the [HMI work package](#hmi-work-package). Technical dependencies go into the issues as “blocked by”, not into the milestones. An issue template “Hardware test” with setup, expectation and result. The tasks from [open_questions](open_questions.md) become issues, as do the checklists of the parts that “Test early on the prototype” refers to there. Results then go into the file of the topic, open_questions keeps only the open decisions. The user sets up a GitHub Project board once (new issues added and closed ones moved to “Done” automatically), Claude writes the steps for it: the board can only be changed via GraphQL, which can be blocked in Claude sessions.
  - **D3b · Skeleton and CI.** The folders `src/firmware/`, `src/watchdog/`, `src/backend/`, `src/web/` and `src/shared/` (E133). `backend/`, `web/` and `shared/` only get a README of two lines with the link to their concept, their code and `CLAUDE.md` come with software Prio 3. Firmware (ESP-IDF, E221) and watchdog (avr-gcc, E222) as a minimal program that builds, with the logic separate from the hardware and unit tests on the computer (E225). CI on GitHub that builds and tests on every PR. A fixed format for the output on the serial console, so that Claude can read it at the breadboard. One short `src/CLAUDE.md`: commands for building, testing and flashing, the link to the concept, the condition for “done” (CI passes). Branch protection for `main`: changes only by PR, CI passing. The message formats in `shared/` as a schema come with the first code that sends a message, not before, so that they are not guessed.
  - **D3c · Safety and way of working for the code.** Path-scoped rules under `.claude/rules/` for `src/firmware/` and `src/watchdog/` (the guiding principles and section S of the requirements). A review subagent without prior knowledge on the basis of part 3 of [review](review.md), for code that switches loads. **Merge rule (user, 13.11.2026):** Claude merges code itself when the CI passes, the user checks the behavior at the hardware or in the browser, not the code. Code that switches loads additionally needs the review subagent without findings left open. The rule for the stops: Claude goes on without asking, except before the steps named there (e.g. flashing while the ATtiny sits in its socket, E114, wiring, costs, protective measures, changes to the safety requirements). The documentation rules slimmed for pure code PRs. Proposals to the user: Claude as the owner of the code in `src/` (it may restructure and clean up the code there), and the models of E189 (2) updated to the current ones.

## HMI work package

The concept for the operation on the device (E59–E66, [interaction_concept](../ux_design/interaction_concept.md), [device_use](../ux_design/device_use.md), [alarms](../ux_design/alarms.md)) is revised on drafts instead of in lists: diagrams, wireframes, screen designs and A/B variants (user, 10.11.2026). The open questions are in [open_questions](open_questions.md), “Operation on the device”. E59–E66 apply until the work package changes them, the user can reopen them (E159, point 3).

- **Starting material:** the analysis of the models for the rotary operation in the [archive](../archive/16_vorbilder_drehbedienung.md). It stays there and is read for this work package (user).
- **Click prototype in the browser** with exactly the resolution of the matrix: 64 × 32 pixels, one LED is one pixel, scaled up sharply without smoothing, optionally in the real size of 80 × 40 mm. Encoder with the arrow keys (one detent per step) and Enter as press, the mouse wheel as an extra (user, 12.11.2026). A diffused look shows the panel behind a translucent white plastic (user, 12.11.2026). A/B variants can be switched. It needs no firmware and therefore does not wait for part D. It lies in [`src/hmi_prototype/`](../src/hmi_prototype/README.md) (E220). How the tool is to be built is in its README, “What the prototype is to become”.
  - **First the tool, then the decisions:** the steps build the tool, the questions of open_questions are decided on it afterwards, not step by step while it is built (user, 13.11.2026).
  - **Order, one PR each:** 1 frame and emulator (done, 12.11.2026) · 2 structure as data and navigation after E59–E66 (done, 12.11.2026) · 3 overview map (done, 13.11.2026) · 4 zones and building blocks (done, 13.11.2026) · 5 transitions (done, 13.11.2026) · 6a scenarios with time lapse (done, 13.11.2026) · 6b tasks and paths (done, 13.11.2026) · 7 type tester, icon editor, sounds. Step 6 is split in two, so that each PR holds one function (E126).
- **Icon language and sound design** belong to the work package, they are planned tasks and not optional (user, 10.11.2026). Fonts and icons are stored as bitmap data the firmware can take over (E220). The icons are drawn in the click prototype, the sounds are checked on the piezo ([sound_design](../ux_design/sound_design.md)).
- **When:** after the documentation review, in parallel with part D. Done before D1e collects the requirements of the operation on the device, D1e in turn comes before software Prio 2. Part D goes on without it with D3.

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
| 3 | Frontend functional, plus the backend | Backend on Firebase (E223), web app with React (E224), see [platform](../software_design/platform.md) |
| 4 | Connection to Apple Home and the shortcuts for the day | [apple_home](../software_design/apple_home.md) |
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
- From here on the interlocks from [control](../software_design/firmware/control.md) apply: heating only while the circulation pump runs, heating disabled when the temperature probes disagree, on-time logged.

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
