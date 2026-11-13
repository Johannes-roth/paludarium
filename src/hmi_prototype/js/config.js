// Values of the real hardware that the emulator imitates.
// Sources: hardware_design/display_and_controls/led_matrix.md and encoder.md.
// FPS and GRAY_BITS are starting values until the test of the matrix with DMA
// (Prio 1 in project/project_plan.md) gives the real ones.
"use strict";

window.HMI = window.HMI || {};

HMI.config = {
  WIDTH: 64,            // pixels per row (led_matrix: 64 x 32)
  HEIGHT: 32,           // rows
  PITCH_MM: 1.25,       // distance between two LEDs, P1.25 -> 80 x 40 mm
  DETENTS_PER_TURN: 32, // Elma E33 with 32 detents (E120)

  // Adjustable in the right column of the tool, these are the defaults:
  FPS: 60,              // frames per second the emulator draws
  GRAY_BITS: 8,         // brightness levels per color = 2^GRAY_BITS (product page: 8 bit)
  BRIGHTNESS: 1.0,      // global brightness 0..1, applied before the gray levels
};
