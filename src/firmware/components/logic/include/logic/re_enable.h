// "Re-enable" (FW-S12, E269): the pattern on GPB7 that clears a lockout of
// the watchdog (WD-08), triggered only on the device, and the page that
// offers it until the operation on the device (M6) exists.
//
// E269: while the alarm "Watchdog does not enable" (FW-S11) or a lock of
// FW-S57 stands, the matrix shows one page with the cause and the button
// "Re-enable" as its only station. A short press of the encoder (falling
// edge, E59, logic/encoder.h) triggers it; turning does nothing on this page,
// there is no long press and no way from the web app or the serial console.
//
// The control loop writes GPB7 in every cycle from gpb7(). If GPB3 does not
// show the enable after the pattern, the alarm of FW-S11 stays and nothing
// else is raised (E266): this file raises no alarm.
//
// This file is part of the logic: it uses no ESP-IDF header and builds on the
// computer (E225).
#pragma once

#include <cstdint>

#include "logic/matrix_frame.h"

namespace logic::re_enable {

// FW-S12, WD-08: High on GPB7 for a time in the middle of the window of
// 2.5-5 s, then Low. The control loop writes GPB7 once per cycle (approx.
// 250 ms, FW-S06), so the High lasts this time up to one cycle more:
// 3.75-4.0 s.
inline constexpr std::uint64_t kPatternHighUs = 3'750'000;

// Where a press comes from. FW-S12: only the device produces the pattern.
enum class Source : std::uint8_t {
  kDevice,  // the encoder on the page of E269
  kWebApp,  // the way of WA-O05 for some locks of FW-S57, never the pattern
};

// What one press did.
struct Pressed {
  // FW-S12: the pattern on GPB7 starts in this cycle.
  bool pattern = false;
  // FW-S12, FW-S57: the same press lifts every lock at once
  // (logic/locks.h, in ControlLoop::press_re_enable()).
  bool lift_locks = false;
};

// E269 (1): the page is shown while the alarm of FW-S11 or a lock of FW-S57
// stands.
inline bool page_shown(bool no_enable_alarm, bool any_lock) { return no_enable_alarm || any_lock; }

// E269 (1): which cause the one page names. One "Re-enable" lifts all of
// them (FW-S12, FW-S57), so the page names one: the alarm of FW-S11 first,
// then a lock after "CO2 energized" (FW-S29, it locks both), then the lock
// of the main switch, then that of the CO2 valve (failed starts, FW-S19).
enum class Page : std::uint8_t {
  kNone,
  kWatchdog,         // FW-S11: "Watchdog does not enable"
  kMainSwitchLocked, // FW-S57
  kCo2ValveLocked,   // FW-S57
  kCo2Energized,     // FW-S29, FW-S57: "CO2 energized"
};
Page page_of(bool no_enable_alarm, bool co2_energized, bool main_switch_locked,
             bool co2_valve_locked);

class ReEnable {
 public:
  // E269 (2), FW-S12: a short press while the page is shown starts the
  // pattern with the next call of gpb7(), unless it runs already. A press
  // from the web app, or while the page is not shown, does nothing.
  Pressed press(Source source, bool page_is_shown);

  // FW-S12: the level of GPB7 for the outputs of the cycle at `now_us`:
  // High from the first call after the press for kPatternHighUs, then Low.
  bool gpb7(std::uint64_t now_us);

  // The pattern is about to start or runs.
  bool running() const { return pending_ || high_; }

 private:
  bool pending_ = false;
  bool high_ = false;
  std::uint64_t since_us_ = 0;
};

// E269 (1): draws the page: the cause in red ("Watchdog does not enable",
// or the locked element with "locked", FW-S57: the details are on the
// console and later in the web app) and the button "Re-enable" in white
// with the focus frame around it, its only station. The look follows the
// template "text" of the click prototype (title, text, buttons,
// src/hmi_prototype/js/layout.js) in its smallest form; the pages of M6 take
// it over (E269 (4)). kNone draws black.
void draw_page(Page page, logic::matrix::Frame& frame);

}  // namespace logic::re_enable
