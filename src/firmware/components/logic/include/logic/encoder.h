// The encoder: detents from the count of the pulse counter (FW-H04, E120) and
// the push button (E59, connection table E04).
//
// The hardware side (main/encoder.cpp) counts the edges of A and B with the
// PCNT, four-fold, and reads the push button. This file turns them into steps
// and presses. It is part of the logic: it uses no ESP-IDF header and builds
// on the computer (E225). What a step or a press does comes with the
// operation on the device (M6), not here.
#pragma once

#include <cstdint>

namespace logic::encoder {

// FW-H04, E120: 32 detents at 16 PPR, one detent is half a quadrature cycle,
// so 2 of the edges the PCNT counts four-fold.
inline constexpr int kEdgesPerDetent = 2;
// FW-H04: one turn of 32 detents gives 32 steps.
inline constexpr int kDetentsPerTurn = 32;

// FW-H04: turns the edge count of the PCNT into steps. At rest A and B are
// both open or both closed, so a detent sits on every second edge from the
// start. A step is counted only when the count is a whole detent away from
// the last step: a contact that bounces or a knob that wobbles in its detent
// moves the count by one edge and back and gives no step.
// Known limit: the detents are taken from the count at the start and never
// checked again against the rest position (A == B). If an edge is lost, or
// the knob is turned during the start, every step comes one edge early from
// then on, and a wobble in a detent can give a step until the next start.
// Whether edges are lost on the real encoder shows the hardware test #208.
class Detents {
 public:
  // edges is the count of the PCNT, + for A before B (clockwise seen from
  // above, encoder.md). It may run over: only the difference to the last
  // call counts (modulo 2^32). The first call only takes the count as the
  // start. Returns the steps since the last call, + clockwise, - the other
  // way. Which way is "forward" is open (issue #151) and is not decided here.
  int update(std::int32_t edges);

 private:
  bool started_ = false;
  std::int32_t last_edges_ = 0;
  // Edges since the last step, between -(kEdgesPerDetent - 1) and
  // kEdgesPerDetent - 1 after every call.
  std::int32_t since_step_ = 0;
};

// encoder.md, "Electrical data": the contacts bounce for less than 2 ms.
// E59: the press counts when the button goes down, not when it is released.
// A press counts once every reading for kPressMs has been Low, so a single
// disturbance seen in one reading gives no press; it then counts once only
// and the next press needs every reading for kReleaseMs High, longer than
// the bounce on release. The firmware reads every 10 ms (main/encoder.cpp):
// two Low readings 10 ms apart, three High readings over 20 ms. What happens
// between two readings it does not see.
inline constexpr std::uint32_t kPressMs = 5;
inline constexpr std::uint32_t kReleaseMs = 20;

// E59, connection table E04: one event per press of the push button.
class PushButton {
 public:
  // pressed: the input is Low (the button closes to GND, active Low).
  // now_ms: a time in ms that may run over (modulo 2^32). Call it at least
  // every few ms. Returns true exactly once per press. A button that is
  // already down at the first call gives no press until it was released: a
  // line stuck Low must not give a press at every start.
  bool update(bool pressed, std::uint32_t now_ms);

 private:
  enum class State { kStart, kReleased, kGoingDown, kDown, kGoingUp };
  State state_ = State::kStart;
  std::uint32_t since_ms_ = 0;
};

}  // namespace logic::encoder
