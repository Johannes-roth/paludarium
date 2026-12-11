// Detents and push button of the encoder (FW-H04, E59), see encoder.h.
#include "logic/encoder.h"

namespace logic::encoder {

int Detents::update(std::int32_t edges) {
  if (!started_) {
    started_ = true;
    last_edges_ = edges;
    return 0;
  }
  // The difference modulo 2^32, so that a count that runs over gives the
  // right difference (unsigned arithmetic does not overflow in C++).
  const auto delta = static_cast<std::int32_t>(static_cast<std::uint32_t>(edges) -
                                               static_cast<std::uint32_t>(last_edges_));
  last_edges_ = edges;
  // FW-H04: a step per whole detent, the rest waits for the next call.
  // since_step_ stays below one detent, delta is the edges of one poll: no
  // overflow at any speed a hand can turn.
  since_step_ += delta;
  const int steps = since_step_ / kEdgesPerDetent;  // rounds toward 0
  since_step_ -= steps * kEdgesPerDetent;
  return steps;
}

bool PushButton::update(bool pressed, std::uint32_t now_ms) {
  switch (state_) {
    case State::kStart:
      // A button down at the start first has to be released (encoder.h).
      if (pressed) {
        state_ = State::kDown;
      } else {
        state_ = State::kReleased;
      }
      return false;
    case State::kReleased:
      if (pressed) {
        state_ = State::kGoingDown;
        since_ms_ = now_ms;
      }
      return false;
    case State::kGoingDown:
      if (!pressed) {
        // A disturbance or a bounce shorter than kPressMs: no press.
        state_ = State::kReleased;
        return false;
      }
      if (now_ms - since_ms_ >= kPressMs) {
        state_ = State::kDown;
        return true;  // E59: on the way down
      }
      return false;
    case State::kDown:
      if (!pressed) {
        state_ = State::kGoingUp;
        since_ms_ = now_ms;
      }
      return false;
    case State::kGoingUp:
      if (pressed) {
        // Bounce on release: still the same press.
        state_ = State::kDown;
      } else if (now_ms - since_ms_ >= kReleaseMs) {
        state_ = State::kReleased;
      }
      return false;
  }
  return false;
}

}  // namespace logic::encoder
