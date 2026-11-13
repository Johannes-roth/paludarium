---
type: topic
status: current
description: "Click prototype of the operation on the device in the browser: how to operate it with the keys, what each file does, the looks of the matrix including the diffused one, and where the prototype chooses because the concept is silent."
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
| Mouse wheel | Extra, two modes in the panel under “Input”: **Mouse** counts every wheel event as one detent, **Trackpad** sums up the small events. The status line shows the size of the last wheel event |

The keys work even when a select in the panel was used last: the panel gives the focus back after every change. Only a slider that has the focus keeps the arrow keys for itself.

## Files

| File | Task |
|---|---|
| `index.html` | Page with the matrix and the panel, loads the scripts in order |
| `style.css` | Look of the page (not of the matrix) |
| `js/config.js` | Values of the real hardware: resolution, LED pitch, detents, starting values for frame rate and gray levels |
| `js/matrix.js` | Frame buffer of 64 × 32 RGB pixels and its drawing: LED look, flat or diffused, brightness and gray levels like the panel |
| `js/input.js` | Keys, click and mouse wheel become turn (+1/−1) and press |
| `js/test_scene.js` | Test image: frame, color bars, gray ramp, breathing pixel and a dot moved by the encoder. A view of its own to check the emulator and the hardware limits |
| `js/font_placeholder.js` | Placeholder font 3 × 5 pixels, capitals only, as bitmap data. Until the type tester (step 7) |
| `js/structures/variant_a.js` | **Structure as data:** rows, pages, buttons and their conditions after E59–E66. How it is built is explained at the top of the file. A second variant is a second file `variant_b.js` that registers `HMI.structures.b`, and a `<script>` line in `index.html` |
| `js/device_sim.js` | The simulated device: alarm, lockout, ATO error, maintenance, actions and the component test, with placeholder values. It decides nothing about the device |
| `js/navigator.js` | **Navigation** from the structure file: focus chain, end stop, preselection, waking, timeout and home. No drawing, so it can be tested without a browser |
| `js/prototype_scene.js` | The view “Prototype (navigation)”: draws what the navigator says with a placeholder layout, and the panel “Situation” |
| `js/app.js` | Frame loop at the chosen frame rate, panel, real size with calibration |
| `tests/navigation_test.js` | Tests of the navigation: `node src/hmi_prototype/tests/navigation_test.js` (Node.js, no installation) |

## Settings in the panel

- **View:** what the matrix shows. Every scene in `HMI.scenes` appears here, each keeps its own state: the prototype (opens first) and the test image.
- **Situation** (only for the prototype): the structure variant, the **focus style** (frame around the text, line under it, or only brighter text; inverted text cannot be read on the LEDs, user, 12.11.2026), what the device does by itself (raise an alarm or a warning, watchdog lockout, ATO error, an automatic fog session, maintenance started or ended in the web app) and the timeout. Below, the events of the simulated device. The status line under the matrix shows the display state, the station with the focus and the last interaction sound (E66, the piezo comes in step 7).
- **Look:** LED (round dots with gaps, an LED that is off stays a dark dot), flat (squares, for drawing) or **diffused**: the panel behind a translucent white plastic. Two sliders: **Diffusion** (how far the light of one LED spreads, in mm, starting value 0.5 mm) and **Room light** (how bright the plastic itself looks, 0 % is a dark room). An approximation to compare variants, the real look depends on the plastic and its distance to the LEDs and is checked on a sample.
- **Size:** pixels per LED, or **real size** 80 × 40 mm. For the real size, calibrate once with a bank card against the screen, the browser keeps the value.
- **Hardware limits:** frame rate, gray levels (1–8 bit per color) and brightness. Starting values until the test of the matrix with DMA ([led_matrix](../../hardware_design/display_and_controls/led_matrix.md)) gives the real ones. Brightness is applied before the gray levels, so dimming costs levels as on the panel.

## What the prototype chooses where the concept is silent

The navigation follows E59–E66. Where they leave something open, the prototype has to do something. It does the following, to be decided in the work package with the items of [open_questions](../../project/open_questions.md), “Operation on the device”, named in brackets:

- **“Back”** returns to the station from which the row was opened: the page “Menu”, the entry “Info”, the button “Test” (“Mental model of the navigation”).
- **Menu entries** trigger directly and the focus stays on the entry, its second line shows “running” with the remaining time. The page “Action running” appears on the left of the carousel without pulling away (“Actions”).
- **After “Seen”** the button stays dim and is no longer a station, the focus goes back to the page (“Alarms on the device”).
- **When the focused page vanishes** (stopped, re-enabled, maintenance ended), the page now in its place gets the focus, without a button. When only the focused button vanishes, its page gets the focus.
- **Waking up** shows the first page of the carousel. Dark after 15 s without input (adjustable), the fade-out lasts 0.6 s as a placeholder (“Display on and off”).
- **The component test** has one switch per page whose label says what the next press does: “Turn on” or “Turn off”. When the maintenance ends during the test, the view returns to the carousel.
- **Layout, focus style, pagination and the maintenance pixel** at the top right are placeholders until step 4. With three buttons the frame comes close to the neighboring label (“Pagination”, “Make maintenance visible everywhere”).

The order of the steps is in the [project_plan](../../project/project_plan.md#hmi-work-package). This state is step 2: structure as data and navigation, with the test image as a view of its own, plus the keys as the main input, three focus styles and the diffused look.
