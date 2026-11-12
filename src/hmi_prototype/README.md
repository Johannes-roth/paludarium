---
type: topic
status: current
description: "Click prototype of the operation on the device in the browser: how to open it, what each file does and what step 1 can do."
decisions: [E220]
---
# HMI prototype

Click prototype of the [HMI work package](../../project/project_plan.md#hmi-work-package): the matrix with exactly 64 × 32 pixels in the browser, operated like the encoder. It needs no firmware. What is decided with it goes into [`ux_design/`](../../ux_design/) and [decisions](../../project/decisions.md), not here (E220).

## Open it

Double-click `index.html`, it opens in Chrome. No server, no installation, no build step: the files are plain JavaScript, loaded as classic `<script>` tags (E220).

| Input | Effect |
|---|---|
| Mouse wheel | One notch is one detent. A trackpad works roughly |
| Click on the matrix | Press |
| Arrow keys left/right, Space or Enter | Turn and press without a mouse |

## Files

| File | Task |
|---|---|
| `index.html` | Page with the matrix and the panel, loads the scripts in order |
| `style.css` | Look of the page (not of the matrix) |
| `js/config.js` | Values of the real hardware: resolution, LED pitch, detents, starting values for frame rate and gray levels |
| `js/matrix.js` | Frame buffer of 64 × 32 RGB pixels and its drawing, LED look or flat, brightness and gray levels like the panel |
| `js/input.js` | Mouse wheel, click and keys become turn (+1/−1) and press |
| `js/test_scene.js` | Test image: frame, color bars, gray ramp, breathing pixel and a dot moved by the encoder. A view of its own to check the emulator and the hardware limits |
| `js/app.js` | Frame loop at the chosen frame rate, panel, real size with calibration |

## Settings in the panel

- **View:** what the matrix shows. Every scene in `HMI.scenes` appears here, each keeps its own state. So far only the test image, the prototype joins it in step 2.
- **Look:** LED (round dots with gaps, an LED that is off stays a dark dot) or flat (squares, for drawing).
- **Size:** pixels per LED, or **real size** 80 × 40 mm. For the real size, calibrate once with a bank card against the screen, the browser keeps the value.
- **Hardware limits:** frame rate, gray levels (1–8 bit per color) and brightness. Starting values until the test of the matrix with DMA ([led_matrix](../../hardware_design/display_and_controls/led_matrix.md)) gives the real ones. Brightness is applied before the gray levels, so dimming costs levels as on the panel.

The order of the steps is in the [project_plan](../../project/project_plan.md#hmi-work-package). This state is step 1: frame and emulator with the test image.
