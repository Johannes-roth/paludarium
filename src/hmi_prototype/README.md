---
type: topic
status: current
description: "Click prototype of the operation on the device in the browser: its tabs and columns, how to operate it with the keys, what each file does, the looks of the matrix including the diffused one, the overview map, how the tool is to be built in the next steps, and where the prototype chooses because the concept is silent."
decisions: [E59, E60, E61, E62, E63, E64, E65, E220]
---
# HMI prototype

Click prototype of the [HMI work package](../../project/project_plan.md#hmi-work-package): the matrix with exactly 64 × 32 pixels in the browser, operated like the encoder. It needs no firmware. What is decided with it goes into [`ux_design/`](../../ux_design/) and [decisions](../../project/decisions.md), not here (E220).

## Open it

Double-click `index.html`, it opens in Chrome. No server, no installation, no build step: the files are plain JavaScript, loaded as classic `<script>` tags (E220).

| Input | Effect |
|---|---|
| Arrow keys left/right | One detent each. The main way (user, 12.11.2026) |
| Enter or Space | Press. Holding the key is one press |
| Click on the matrix | Press |
| Mouse wheel | Extra, two modes in the right column under “Input”: **Mouse** counts every wheel event as one detent, **Trackpad** sums up the small events. The status line shows the size of the last wheel event |

The keys work even when a control on the side was used last: every control gives the focus back after a change. Only a slider keeps the arrow keys while it is dragged.

## Files

| File | Task |
|---|---|
| `index.html` | Page with the tabs, the three columns and the matrix, loads the scripts in order |
| `style.css` | Look of the tool (not of the matrix) |
| `js/config.js` | Values of the real hardware: resolution, LED pitch, detents, starting values for frame rate and gray levels |
| `js/ui.js` | Controls of the tool: segmented switch, on/off switch, slider with its value, sections that fold in and out and remember it |
| `js/url_state.js` | Keeps the open tab in the address after “#”, so that a link opens the same view |
| `js/matrix.js` | Frame buffer of 64 × 32 RGB pixels and its drawing: LED look, flat or diffused, brightness and gray levels like the panel |
| `js/input.js` | Keys, click and mouse wheel become turn (+1/−1) and press |
| `js/test_scene.js` | Test image: frame, color bars, gray ramp, breathing pixel and a dot moved by the encoder. A view of its own to check the emulator and the hardware limits |
| `js/font_placeholder.js` | Placeholder font 3 × 5 pixels, capitals only, as bitmap data. Until the type tester (step 7) |
| `js/structures/variant_a.js` | **Structure as data:** rows, pages, buttons and their conditions after E59–E66. How it is built is explained at the top of the file. A second variant is a second file `variant_b.js` that registers `HMI.structures.b`, and a `<script>` line in `index.html` |
| `js/device_sim.js` | The simulated device: alarm, lockout, ATO error, maintenance, actions and the component test, with placeholder values. It decides nothing about the device |
| `js/navigator.js` | **Navigation** from the structure file: focus chain, end stop, preselection, waking, timeout and home. No drawing, so it can be tested without a browser |
| `js/prototype_scene.js` | The tab “Click-through”: draws what the navigator says with a placeholder layout, fills the left column (situation, events) and the section “Variants”. Its drawing of a page (`drawView`) also draws the pictures of the overview map |
| `js/map.js` | The tab **Overview map**: every structure file as a map of rows and pages, a click opens the prototype there |
| `js/app.js` | Tabs, frame loop at the chosen frame rate, settings on the right, status line, real size with calibration |
| `tests/navigation_test.js` | Tests of the navigation: `node src/hmi_prototype/tests/navigation_test.js` (Node.js, no installation) |

## Layout of the tool

**Three tabs** at the top. The open tab is in the address (`index.html#tab=map`), so a link or a second window opens the same view.

| Tab | Shows |
|---|---|
| **Click-through** | The prototype on the matrix, operated with the keys |
| **Overview map** | Every row and page of the structure ([below](#overview-map)). The keys keep operating the prototype here too, the frame on the map shows where the focus goes |
| **Test image** | Frame, color bars, gray ramp, breathing pixel and a dot moved by the encoder, to check the emulator and the hardware limits |

**Three columns,** each column a stack of sections that fold in and out. A closed section shows its current values on the right of its title, the browser remembers which are open. The button “Settings” at the top right hides the right column, e.g. for a wide overview map.

- **Left, the situation:** what the device does by itself. *Alarms and errors* (none, warning “Temp. high” or alarm “Water in device”, watchdog lockout, ATO error), *Device by itself* (an automatic fog session, maintenance started or ended in the web app), *Display* (the timeout) and *Events* of the simulated device. On the tab “Test image” it says what the test image shows.
- **Middle, the matrix** with the **status line** under it: the focus chain of the current row, every page and its buttons in brackets, the station with the focus marked (e.g. “Temp. high → [Seen] → Temperature → Conductivity → Menu”), then what the timeout does next (“dark in 12 s”, “home in 8 s” during maintenance, “stays on: a part of the test is on”), the counted detents and presses, the last interaction sound (E66, the piezo comes in step 7) and the frame rate.
- **Right, how it looks:**
  - **Variants:** the structure file and the **focus style** (frame around the text, line under it, or only brighter text; inverted text cannot be read on the LEDs, user, 12.11.2026). The switches of the building blocks follow in step 4.
  - **Matrix:** the look LED (round dots with gaps, an LED that is off stays a dark dot), flat (squares, for drawing) or **diffused**: the panel behind a translucent white plastic, the light spreads from round LEDs (user, 13.11.2026). Two sliders for diffused: **Diffusion** (how far the light of one LED spreads, in mm, starting value 0.5 mm) and **Room light** (how bright the plastic itself looks, 0 % is a dark room). An approximation to compare variants, the real look depends on the plastic and its distance to the LEDs and is checked on a sample. Then the size in pixels per LED, or **real size** 80 × 40 mm: calibrate once with a bank card against the screen, the browser keeps the value.
  - **Hardware limits:** frame rate, gray levels (1–8 bit per color) and brightness. Starting values until the test of the matrix with DMA ([led_matrix](../../hardware_design/display_and_controls/led_matrix.md)) gives the real ones. Brightness is applied before the gray levels, so dimming costs levels as on the panel.
  - **Input:** the keys at a glance and the mode of the mouse wheel.

Controls: a **segmented switch** (a row of buttons, one pressed) where two to five short options are compared, so that all of them stay visible; an **on/off switch** for states of the device; a slider with its value for numbers; a select only where the list can grow (the structure files).

## Overview map

A tab of its own, made from the same structure file as the prototype, so that map and prototype cannot drift apart:

- **One strip per row,** the levels from top to bottom, every opened row right below the row it is opened from. Every page is a real 64 × 32 picture, drawn with the same function as the prototype at 2, 3 or 4 px per LED (switch “Pictures”; the look LED is shown flat there, round dots are mush at that size). “How to read the map” folds out the legend.
- **Arrows:** ‹ › between neighboring pages is a turn, the bar at both ends the end stop. Under every page its buttons, in the order of the focus chain. A solid arrow goes from the station that opens a row to the entry it starts on, a dashed one from “Back” to where the row was opened.
- **Click** on a page or a button: the tab “Click-through” opens exactly there, with the way back filled as if it had been walked. What the page needs (an alarm, the maintenance, a part of the test switched on, …) is switched on in the simulated device, the events on the left say what.
- **Live:** pages that do not exist in the current situation are dim, the station with the focus is framed.
- **A/B:** every structure file in `HMI.structures` gets its own map, side by side. A click on the map of B switches the prototype to B.

## What the prototype is to become

How the tool is to be built (user and Claude, 12.11.2026). The questions about the concept that it is to decide, with their variants, are only in [open_questions](../../project/open_questions.md), “Operation on the device”. The order of the steps is in the [project_plan](../../project/project_plan.md#hmi-work-package).

### Layout of the tool

Done: see [Layout of the tool](#layout-of-the-tool). Still to come in the columns: the switches of the building blocks under “Variants” (step 4), scenarios with time lapse on the left (step 6) and the protocol of a task on the right (step 6).

### Structure as data and overview map

- The pages, rows and levels are described in a structure file. The prototype and the **overview map** both come from it, so that they cannot drift apart.
- **Overview map** (step 3, done): see [Overview map](#overview-map).
- **A/B for the information architecture** means two structure files, shown side by side as maps and both operable.

### Building blocks, page templates and zones

- **Two levels.** Building blocks: text line, button with focus, large value, icon, countdown, pagination, maintenance indicator, status pixels, possibly a status bar, each with its variants. Page templates: status (icon and value), alarm (text and buttons), action (icon, remaining time, “Stop”), menu entry. A template sets which block sits in which zone.
- **Every A/B switch is “block X: variant A or B”.** A decision on one block then applies on every page, and blocks are decided one by one.
- **The zone grid comes first in step 4,** because it frames every other block (open_questions, “Zones of the screen”).
- **The firmware is built the same way later:** one drawing function per block. The prototype is then nearly its template.

### Variants A/B

- **One switch per open question,** with the variants named there.
- **The chosen variants are in the URL.** Two variants can then be opened side by side in two windows, and a link shows someone else exactly the same variant.

### Transitions and animations (step 5)

- The emulator draws frame by frame. A transition is a function “image A → image B over time”: page change, the bounce at the end stop (E60), the fade-out of the pagination, the breathing status pixels.
- **Transitions are blocks with variants too** (open_questions, “Transitions”).
- Slow motion and single frames for judging. Frame rate and gray levels stay limits, so the browser shows no more than the panel can.

### Scenarios (step 6)

- **Triggered by hand:** alarm, warning, watchdog lockout, ATO error, maintenance with its countdown, a running fog session, quiet hours on or off, and **measured values** (e.g. the temperature) for the status pages. The first part is in the left column since step 2.
- **Time lapse** (×1, ×10, …), so that one need not wait e.g. 30 min for the advance warning before the end of maintenance.

### Tasks and paths (step 6)

Two different things, both for decisions with numbers instead of a feeling only:

- **Task with protocol:** the tool sets a task, e.g. “Acknowledge the alarm”, and records how the person does it: turns, presses and seconds, mistakes included (e.g. “3 turns · 1 press · 4.2 s”). This checks e.g. whether turning and pressing works half asleep (E62).
- **Path:** a fixed sequence, e.g. “woken at night, acknowledge the alarm” or “extend maintenance”, that the tool plays in every variant and counts the steps. Result e.g.: variant B needs one step more to acknowledge, but two fewer to extend.

### Type tester, icons, sounds (step 7)

- **Type tester:** pixel fonts side by side on 64 × 32 with all interface texts from the [glossary](../../project/glossary.md). Texts too long for one line are marked red.
- **Icon editor:** icons are drawn directly at 64 × 32 in the tool.
- **Fonts and icons as bitmap data** the firmware takes over (E220). Since both use them, they may later move to `src/shared/`.
- **Sounds:** square-wave tones in the browser come roughly close to the piezo, enough to compare variants. The real check stays on the piezo ([sound_design](../../ux_design/sound_design.md)).

### Later: link to the real hardware

Over WebSerial (Chrome talks directly to a USB device) to the ESP32: the image from the browser appears on the real LEDs, and the real encoder operates the prototype. Then brightness and readability in the dark are judged on the panel itself. As soon as the encoder (hardware Prio 2) and the matrix run.

## What the prototype chooses where the concept is silent

The navigation follows E59–E66. Where they leave something open, the prototype has to do something. It does the following, to be decided in the work package with the items of [open_questions](../../project/open_questions.md), “Operation on the device”, named in brackets:

- **“Back”** returns to the station from which the row was opened: the page “Menu”, the entry “Info”, the button “Test” (“Mental model of the navigation”).
- **Menu entries** trigger directly and the focus stays on the entry, its second line shows “running” with the remaining time. The page “Action running” appears on the left of the carousel without pulling away (“Actions”).
- **After “Seen”** the button stays dim and is no longer a station, the focus goes back to the page (“Alarms on the device”).
- **When the focused page vanishes** (stopped, re-enabled, maintenance ended), the page now in its place gets the focus, without a button. When only the focused button vanishes, its page gets the focus.
- **Waking up** shows the first page of the carousel. Dark after 15 s without input (adjustable), the fade-out lasts 0.6 s as a placeholder (“Display on and off”).
- **The component test** has one switch per page whose label says what the next press does: “Turn on” or “Turn off”. When the maintenance ends during the test, the view returns to the carousel.
- **The pictures of the overview map** show an example state in which every page exists: alarm with a second button, lockout, ATO error, maintenance and a fog session at once. The device never runs an action during the maintenance (FW-O09), so this state is only for the map. A click on the page “Action running” therefore ends a running maintenance first.
- **Layout, focus style, pagination and the maintenance pixel** at the top right are placeholders until step 4. With three buttons the frame comes close to the neighboring label (“Pagination”, “Make maintenance visible everywhere”).

The order of the steps is in the [project_plan](../../project/project_plan.md#hmi-work-package). This state is step 3, the overview map, with the tool laid out in tabs and columns that fold, on top of step 2 (structure as data and navigation, the test image, the keys as the main input, three focus styles and the diffused look).
