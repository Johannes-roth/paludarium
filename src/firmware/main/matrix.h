// Output layer of the LED matrix (FW-H05, E228): hands a frame to the
// library ESP32-HUB75-MatrixPanel-DMA (components/hub75_dma), keeps the
// matrix dark at start and caps its current.
//
// Only one task may call start() and show().
#pragma once

#include "logic/matrix_frame.h"
#include "logic/matrix_power.h"

namespace matrix {

struct Status {
  bool running = false;
  int requested_oe_clocks = 0;
  int oe_clocks = 0;  // after the current limit
  double load = 0.0;
  double current_a = 0.0;  // estimated
  int transition_bit = -1;
  int depth_bits = 0;
  int latch_blanking = 0;
  int max_oe_clocks = 0;  // the longest OE window at this latch blanking
};

// FW-H05: starts the DMA output with a black image and OE held High by the
// GPIO, and hands OE to the DMA output only after several whole images have
// run. The matrix stays dark until the first show(). Returns false when the
// library could not start: OE then stays High and the matrix dark.
// `depth_bits` is E228's 4 bits; only the display test asks for 6 or 8 to
// compare (#269). Any other value starts with 4 bits. `latch_blanking` is
// 1 clock (E232, kLatchBlanking); only the display test asks for 2 or 4 to
// compare (#263), any other value starts with 1.
bool start(int depth_bits = logic::matrix::kColorDepthBits,
           int latch_blanking = logic::matrix::kLatchBlanking);

// Shows a frame with an OE window of `oe_clocks` of 32 per row (1 to 30, at a
// longer latch blanking in the display test 1 to Status::max_oe_clocks),
// after the white balance and within the current limit (FW-H05). Does
// nothing before a successful start().
void show(const logic::matrix::Frame& frame, int oe_clocks,
          logic::matrix::WhiteBalance balance = logic::matrix::kWhiteBalance);

Status status();

// FW-S60 (E233): drives OE High (dark) by the registers of the GPIO. Safe in
// the panic handler: in IRAM, no driver, no lock. Called only from there.
void hold_oe_high_on_panic();

}  // namespace matrix
