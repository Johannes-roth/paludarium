// The encoder on the hardware: PCNT for A and B, the push button on GPIO12
// (FW-H04, E59). The logic is in components/logic (logic/encoder.h).
#pragma once

namespace encoder {

// Sets up the PCNT and the input of the push button and starts a task that
// writes every step and every press to the console (README, "Output on the
// serial console"). Writes "encoder start ok=0" and does nothing more if the
// PCNT cannot be set up. What a step or a press does comes with M6.
void start();

}  // namespace encoder
