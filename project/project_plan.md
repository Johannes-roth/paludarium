---
type: topic
status: current
description: Project plan with the agile approach, the phases from the workshop to the tank, the path to the order, the plan for the restructuring of the repo, priorities for hardware and software, and the stage plan for the temperature.
decisions: [E72, E97, E107, E114, E117, E125, E132, E134, E135, E137, E139, E159, E188, E189, E270, E273, E282]
---
# Project plan

## Approach

The project is carried out in an **agile** way (E72): not starting with the perfect final state, but building something that runs early and extending it step by step.

- **The concept ([project](./), [hardware_design](../hardware_design/), [software_design](../software_design/), [ux_design](../ux_design/) and [industrial_design](../industrial_design/)) describes the target design.** This document only sets the **order**.
- **What is cheap is designed for the final assembly right away:** power supply, fuse slots and wiring ([power_supply](../hardware_design/power_supply.md)). That way nothing has to be rewired later.
- **The guiding principles apply in every stage** ([overview](overview.md)). As soon as the device switches a load that can harm the animals, the safe states and interlocks from [control](../software_design/firmware/control.md) and [safety](../software_design/firmware/safety.md) apply to it, even if the settings are still in the code.
- **The order follows the place of the work** (E282): prepare everything in the workshop, then move to the tank once ([phases](#phases-where-the-work-happens)).
- Open questions about the plan are, like all open questions, in [open_questions](open_questions.md).
- **Which connection belongs to which priority** is shown by the column “Prio” of the [connection table](../hardware_design/connection_table.md). The order list is made from it.
- **The milestones on GitHub follow the phases** (E282): M0 and M1 are done, M2 (CO2 on the breadboard) is finished as it was started, then come M3 to M7, one per phase. The software runs alongside as S2 to S5, after its priorities: S2 operation on the device, S3 backend and web app, S4 Apple Home, S5 design of the web app. **Older texts still use the old names:** M3–M5 were the hardware priorities 3–5 and T1–T4 the temperature stages, both are dissolved into the phases, and M6–M9 were what is now S2–S5. T1 and HMI (the work package) are done. P1 is the polishing before continuous operation: hardening without direct danger, mostly findings from reviews, done or accepted by the user before the device runs continuously at the tank (user, 12.12.2026). The tasks of a milestone are [issues](https://github.com/Johannes-roth/paludarium/milestones) (E134, rule 2 in [doc_rules](doc_rules.md)). From M2 on, each milestone starts with a kickoff that divides it into packages and sets their order; M1 was already running when the rule came (10.12.2026), M2 has it before its remaining tasks ([working_with_claude](working_with_claude.md#start-of-a-milestone-kickoff)).

## Phases: where the work happens

The order of the work since 21.12.2026 (E282). It follows the place, so that the device moves to the tank **once**. What belongs to which part is still in the [priorities](#priorities) and in the [temperature stage plan](#temperature-stage-plan).

| Milestone | Place | What | Done when |
|---|---|---|---|
| **M3 · Settle the circuit** | Workshop, plus a check at home | Every test that can still change a board, each part by itself on a small breadboard that is taken apart afterwards. At home: measure the tank, check plugs, restart and the fogger branch ([#477](https://github.com/Johannes-roth/paludarium/issues/477)), and first of all the setting of the CO2 needle valve ([#167](https://github.com/Johannes-roth/paludarium/issues/167)), because the set already runs on a timer (E155) | No open test can change a board that is about to be soldered |
| **M4 · Solder** | Workshop | One board after the other, each checked at once | Every board has passed its check |
| **M5 · Whole device** | Workshop | All loads on the soldered device at a test tank without animals ([#476](https://github.com/Johannes-roth/paludarium/issues/476)), faults, 24 h run | [#486](https://github.com/Johannes-roth/paludarium/issues/486) passes |
| **M6 · Move** | At home | One load after the other at the real tank. Collect the problems and fix them together, if needed with one trip to the workshop | Every load has run at the tank and the settings are measured |
| **M7 · Continuous operation** | At home | The device takes over. The rest of the software comes by update over Wi-Fi | – |

The names M1 to M5 also stand for the switch modules on the plate of the loads (M4 is the one of the heater), so the texts say “milestone” where it could be mixed up.

- **A part is tested twice in the workshop and once at home.** Example dosing pump: in M3 whether it understands the signal of the ESP32 and stops without it, in M5 pumping between two containers up to the level sensor, in M6 the right amounts.
- **No breadboard leaves the workshop.** Only soldered or screwed parts go home, a breadboard comes loose on the way.
- **M3 and M4 overlap:** a board is soldered as soon as its own circuit is settled and its measuring list exists ([#475](https://github.com/Johannes-roth/paludarium/issues/475)). For AB that includes Q1 under load and the turn-on edge ([#188](https://github.com/Johannes-roth/paludarium/issues/188), [#189](https://github.com/Johannes-roth/paludarium/issues/189)) and the holder of F2 ([#202](https://github.com/Johannes-roth/paludarium/issues/202)), with substitute loads on the breadboard; for D the I²C with the matrix running ([#480](https://github.com/Johannes-roth/paludarium/issues/480)). **Order of the boards:** D (matrix, [#480](https://github.com/Johannes-roth/paludarium/issues/480)) · AB (power, main switch, watchdog, [#481](https://github.com/Johannes-roth/paludarium/issues/481)) · G and E ([#482](https://github.com/Johannes-roth/paludarium/issues/482), [#483](https://github.com/Johannes-roth/paludarium/issues/483)) and the plate of the loads ([#485](https://github.com/Johannes-roth/paludarium/issues/485)) · **C last** ([#484](https://github.com/Johannes-roth/paludarium/issues/484)). Until then board C stays a breadboard to which the soldered boards are connected: that proves its circuit in operation. Its layout is planned again before ([#479](https://github.com/Johannes-roth/paludarium/issues/479)), and before board G as well, because X28 gets a different size on both.
- **Check of every soldered board:** without power and chips by continuity, with power but without chips by voltage, then with chips by function. The measuring list comes from the connection table ([#475](https://github.com/Johannes-roth/paludarium/issues/475)). Boards AB and C repeat the safety tests of the main switch and the watchdog: a soldered board is new hardware.
- **What runs at the tank stays there until M6:** the CO2 set and the Mistflow on their timers. In the workshop a spare circulation pump ([#478](https://github.com/Johannes-roth/paludarium/issues/478)), a fan instead of the CO2 valve and a power resistor instead of the Mistflow take their place.
- **Heater and cooler** are tested in M3 and M5 like every other part (stages 2 and 3 of the temperature stage plan), **heating with the Peltier** (stage 4) in M5. For it the protection against overheating is decided in M3 ([open_questions](open_questions.md), “Peltier heating: overtemperature protection and flow”), because a thermal switch at the pipes would change the wiring. It heats at the real tank only once this protection and the check in the firmware ([#454](https://github.com/Johannes-roth/paludarium/issues/454)) work. **Once Q14 is soldered in, this holds for cooling too:** a stuck K1 or a shorted Q14 would heat instead of cool (FG43), so the Peltier does not run at the real tank before [#454](https://github.com/Johannes-roth/paludarium/issues/454), or Q14 is taken out again. What needs a warm day (run time of the cooler, limit of FW-S37) is measured provisionally and repeated in summer.
- **Before M6** the safety requirements of every load that switches at the tank are met, and what a person needs at the device works: maintenance, alarms, “Re-enable”. The kickoff of M5 sets what that is. Open questions about a load are decided before it runs in M5. **Before M7** the milestone P1 is done, and the device sits in its enclosure. **The enclosure** is planned by the user outside the issues for now (user, 21.12.2026). Until then the covers of the tank keep the fog in, and for a water change the device is put aside. **During M6, whenever nobody is at home, the tank runs without the device as before:** the old circulation pump on its own USB power supply (it keeps its plug until M7), the test heater of stage 1 when it is cold, light, fogger and CO2 on their timers, refilling by hand. Overnight tests with the user at home are fine.

## Path to the order

Goal: finish the hardware check and order parts, without detours (E107).

**Steps 1 to 4 and 7 are done:** the technical review in four steps, with gaps (report in the [archive](../archive/15_review_protokoll.md), what it did not check or only roughly checked as issues listed at the top of [review](review.md), paragraph “When”), the order of Prio 1–4 on 31.10.2026 ([order list](../hardware_design/procurement/order_list.md)), and the decision on the proposals from the second look before the first code that switches loads (E140–E150, PR #93). AA-01, AA-16 and the conformal coating from AA-17 wait for tests on the breadboard ([open_questions](open_questions.md), “Review”).

| Step | What | Status |
|---|---|---|
| 5 | Breadboard following the [phases](#phases-where-the-work-happens) | **running:** all parts of Prio 1–4 are here (user, 23.11.2026, the Pololu converters from Eckstein came last), the first display tests are done (Prio 1 below). Before the further assembly, the sections “Check when unpacking” and “Not ordered, from the workshop” of the order list. Hardware tests may already run before part D (E135) |
| 6 | **Restructuring of the repo**, part A to C ([below](#restructuring-of-the-repo-e107)) | **Part A to C done**, with the documentation review after part C (E139). Then the review of the way of working (E159, E188, E189) |
| 8 | **Preparation for the code**, part D of the restructuring ([below](#part-d-preparation-for-the-code)) | **done except D1e:** D0 to D3 are done. D1e follows after the [HMI work package](#hmi-work-package) (user, 11.11.2026) |

The [HMI work package](#hmi-work-package) runs alongside, it is not needed for the order.

- **Orders are made from the connection table.** It is the current state of the hardware. Outdated sentences in other files change nothing about the order.

## Restructuring of the repo (E107)

After the order, before the first code. The repo has grown organically and serves many purposes at the same time. It should stay understandable for humans and be efficient for Claude Code, without everything being read every time.

Four parts: A the findings from the technical review, B the new structure, C the translation into English (E125), D the preparation for the code. **Each part runs in several small PRs one after the other.** A completed step is deleted here, its PR number goes into the line “Done”. What it changed is in [log.md](log.md). Decisions that a step needs are in [open_questions](open_questions.md) (E134).

**Done:** part A, findings from the technical review (PR #33 to #36), part B, new structure and documentation review (PR #39 to #65), part C, translation into English with its check scripts, deleted afterwards (PR #66 to #91, E125, E137, E188), and the documentation review after it (PR #92, #93, #96, #97 and #102, E139), as well as the review of the way of working: the bar for protective measures, the working rules and the token usage (PR #95, #104 and #105, E159, E188, E189), D0 of part D, the way of working slimmed down for the code phase (PR #107, E190), D1a, the safety requirements of firmware and watchdog (PR #108, E191), D1b, the rest of the firmware: control, daily rhythm and modes, diagnostics, alarms, log and data (PR #109, E203), D1c, backend and web app (PR #110, E205, E206), and D1d, Apple Home and the shortcuts (PR #112, E207 to E209), D2, the basic decisions for firmware, watchdog, backend, web app and testing (PR #122, E221 to E225), D3a, the tasks as GitHub issues with labels and milestones (PR #232, E134), D3b, the skeleton of firmware and watchdog with unit tests and CI and the format of the serial console (PR #235, [FW-L09](../software_design/requirements/firmware.md#fw-l09), [`src/CLAUDE.md`](../src/CLAUDE.md)), and D3c, the safety rules for firmware and watchdog, the review subagent and who merges code (PR #240, E227, [`src/CLAUDE.md`](../src/CLAUDE.md#review-and-merge)).

### Part D: Preparation for the code

Everything that is newly created here is in English right away (E125).
- **D1 · Collect requirements,** one file per component in [`software_design/requirements/`](../software_design/requirements/): firmware, watchdog, backend, web app, Apple Home. Every requirement has an ID, a “must” sentence with its values, the E number, a checkable criterion “counts as met when …” and a stage from this plan. The requirement is the one place of its rule and its values, the code names its ID ([doc_rules](doc_rules.md), “Requirements”). Each sub-step moves the rules it collects out of their topic files, which link to the IDs from then on, checks every rule and every reminder, warning and alarm against E159 on the way (merge, simplify, delete, lower level) and puts its proposals to the user in one list. Open values (limits, times) refer to their item in [open_questions](open_questions.md). Sub-steps, one PR each, D1e out of order (D1a, the safety requirements, D1b, the rest of the firmware, D1c, backend and web app, and D1d, Apple Home, are done, see “Done” above):
  - **D1e · Operation on the device,** after the [HMI work package](#hmi-work-package) and before software Prio 2. D3, the foundation for the code, did not wait for it: it does not need the requirements of the operation on the device, and most of these are still decided in the work package (user, 11.11.2026). Files: [interaction_concept](../ux_design/interaction_concept.md), [device_use](../ux_design/device_use.md), [sound_design](../ux_design/sound_design.md).

## HMI work package

The concept for the operation on the device (E59–E66, [interaction_concept](../ux_design/interaction_concept.md), [device_use](../ux_design/device_use.md), [alarms](../ux_design/alarms.md)) is revised on drafts instead of in lists: diagrams, wireframes, screen designs and A/B variants (user, 10.11.2026). The open questions are in [open_questions](open_questions.md), “Operation on the device”. E59–E66 apply until the work package changes them, the user can reopen them (E159, point 3).

- **Starting material:** the analysis of the models for the rotary operation in the [archive](../archive/16_vorbilder_drehbedienung.md). It stays there and is read for this work package (user).
- **Click prototype in the browser** with exactly the resolution of the matrix: 64 × 32 pixels, one LED is one pixel, scaled up sharply without smoothing, optionally in the real size of 80 × 40 mm. Encoder with the arrow keys (one detent per step) and Enter as press, the mouse wheel as an extra (user, 12.11.2026). A diffused look shows the panel behind a translucent white plastic (user, 12.11.2026). A/B variants can be switched. It needs no firmware and therefore does not wait for part D. It lies in [`src/hmi_prototype/`](../src/hmi_prototype/README.md) (E220). How the tool is to be built is in its README, “What the prototype is to become”.
  - **First the tool, then the decisions:** the steps build the tool, the questions of open_questions are decided on it afterwards, not step by step while it is built (user, 13.11.2026).
  - **Order, one PR each:** 1 frame and emulator (done, 12.11.2026) · 2 structure as data and navigation after E59–E66 (done, 12.11.2026) · 3 overview map (done, 13.11.2026) · 4 zones and building blocks (done, 13.11.2026) · 5 transitions (done, 13.11.2026) · 6a scenarios with time lapse (done, 13.11.2026) · 6b tasks and paths (done, 13.11.2026) · 7a type tester (done, 15.11.2026) · 7b icon editor (done, 15.11.2026) · 7c sounds with an editor and RTTTL import (done, 15.11.2026). Steps 6 and 7 are split, so that each PR holds one function (E126, user, 15.11.2026).
- **Icon language and sound design** belong to the work package, they are planned tasks and not optional (user, 10.11.2026). Fonts and icons are stored as bitmap data the firmware can take over (E220). The icons are drawn in the click prototype, the sounds are checked on the piezo ([sound_design](../ux_design/sound_design.md)).
- **When:** after the documentation review, in parallel with part D. Done before D1e collects the requirements of the operation on the device, D1e in turn comes before software Prio 2. Part D did not wait for it with D3.

## Priorities

The priorities say what belongs together, and the stages of the [requirements](../software_design/requirements/) name them (HW 1–6, SW 1–5). The order of the work is in the [phases](#phases-where-the-work-happens).

### Hardware

| Prio | Task | Note |
|---|---|---|
| 1 | Test the display | First tests with the ESP32 done (02. and 03.11.2026, slow output without level shifters): drive, pixel order and orientation are known. Breadboard test with DMA, grayscale, level shifters and current draw done (02.12.2026). Open: the matrix output in the firmware ([#261](https://github.com/Johannes-roth/paludarium/issues/261)). Checklist in [led_matrix](../hardware_design/display_and_controls/led_matrix.md) |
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
| **1** | none | a normal, low-cost 20 W heater (230 V), independent of the device | Are 20 W enough? **Done:** yes (E270) |
| **2** | none | one Nissō Super Mini 20 W, switched by the device (E71, E270) | Heating in the target design |
| **3** | Peltier cooler (AQ-75C), converted, cooling only | Nissō, alternating with the cooler | Cooling in summer |
| **4** | Peltier with polarity relay | Peltier heating by reversing the polarity, to be tested | Does Peltier heating replace the Nissō? |

### Stage 1: Test with a low-cost heater (done)

- **Done** (user, 15.12.2026, issue [#217](https://github.com/Johannes-roth/paludarium/issues/217)): a 230 V heater with 20 W held the tank at 23 °C in the cool bedroom. **One** Nissō is enough (E270). Heater, measurement and what follows are in [heating](../hardware_design/actuators/heating.md#result-of-stage-1).
- Later the on-time from the log shows the real heat demand ([control](../software_design/firmware/control.md)).

### Stage 2: Install the Nissō

Tested in the test tank in M3 and M5, installed in M6.

- One Nissō Super Mini 20 W (E270), ordered at Amazon.co.jp (user, 20.12.2026). No spare Nissō: the test heater of stage 1 is the spare (E277).
- **Requires “Control the temperature” (hardware Prio 6):** Without the device, the Nissō would heat to its fixed 26 °C, which is too warm for the Caridina (the shrimp in the tank). The device therefore switches it via D4184 and controls to approx. 22 °C.
- From here on the interlocks from [control](../software_design/firmware/control.md) apply: heating only while the circulation pump runs, heating disabled when the temperature probes disagree, on-time logged.

### Stage 3: Convert and install the cooler

Reference run, conversion and tests at the test tank in M3 to M5, installed in M6.

- Convert the AQ-75C following the conversion plan in [cooling](../hardware_design/actuators/cooling.md#plan): before that, run it once in its original state as a reference, original controller out, Noctua fan in, cold block and heat sink into our own enclosure.
- **Cooling only.** The Peltier is switched on and off via a D4184 on F2 (E97), the polarity relay stays unpowered, its Q14 is not soldered in yet (E273). Whether 3.3 V at the gate is enough is open ([open_questions](open_questions.md)).
- The cooler cools in summer, the Nissō heats in winter. Both work alternately and never at the same time.
- Fan control, heat-sink sensor and tach monitoring already belong to this stage ([cooling](../hardware_design/actuators/cooling.md), “Electrics”).

### Stage 4: Heating by reversing the polarity (optional)

Tested at the test tank in M5, after the cooling (stage 3).

- Solder in Q14 and take the polarity relay into use (E273) and test heating by reversing the polarity ([cooling](../hardware_design/actuators/cooling.md#heating-by-reversing-the-polarity)).
- **If the heating power is enough, the Nissō can come out again.** Then there is one part less in the tank.
- **Probably the riskiest topic in the project:**
  - There is no manufacturer approval for heating mode.
  - Condensation can form on the heat sink, right next to the electronics.
  - Above all: **The Peltier has no thermostat of its own.** If it gets stuck in heating mode, it brings more heat into the water than the 75 W it draws, and only the firmware and the main switch stop it (V6). With the Nissō, its fixed thermostat also takes effect (E71).
  - If the Nissō goes, this second limit therefore goes too. Weigh this up in the decision after stage 4.
  - DYT names two conditions for a conversion of one's own with heating: robust overtemperature protection and enough flow at the pipes ([cooling](../hardware_design/actuators/cooling.md#heating-by-reversing-the-polarity)). Open points on this are in [open_questions](open_questions.md).
