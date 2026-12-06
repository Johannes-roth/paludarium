// Values of the real hardware that the emulator imitates.
// Sources: hardware_design/display_and_controls/led_matrix.md and encoder.md.
// FPS is a starting value. The color depth and the brightness are those of the
// firmware (E228, E235, panel_light.js).
"use strict";

window.HMI = window.HMI || {};

HMI.config = {
  WIDTH: 64,            // pixels per row (led_matrix: 64 x 32)
  HEIGHT: 32,           // rows
  PITCH_MM: 1.25,       // distance between two LEDs, P1.25 -> 80 x 40 mm
  DETENTS_PER_TURN: 32, // Elma E33 with 32 detents (E120)

  // Adjustable in the right column of the tool, these are the defaults:
  FPS: 60,              // frames per second the emulator draws
  COLOR_DEPTH_BITS: 8,  // bits per color as in the firmware (E235): 256 values, 4 and 6 to compare
  OE_CLOCKS: 30,        // global brightness: OE clocks per row, 1 (night) to 30 (day, E232)
};
