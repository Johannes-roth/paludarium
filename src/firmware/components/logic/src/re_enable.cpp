#include "logic/re_enable.h"

#include <string_view>

#include "logic/matrix_test_images.h"
#include "logic/matrix_text_fonts.h"

namespace logic::re_enable {

Pressed ReEnable::press(Source source, bool page_is_shown) {
  Pressed out;
  // FW-S12: only on the device, never from the web app. E269 (2): only while
  // the page with "Re-enable" is shown.
  if (source != Source::kDevice || !page_is_shown) return out;
  out.lift_locks = true;
  // WD-08: a second press while the pattern runs would not make it longer
  // or shorter; it is not started again.
  if (running()) return out;
  pending_ = true;
  out.pattern = true;
  return out;
}

bool ReEnable::gpb7(std::uint64_t now_us) {
  // FW-S12, WD-08: High for kPatternHighUs from the first cycle that writes
  // it, then Low.
  if (pending_) {
    pending_ = false;
    high_ = true;
    since_us_ = now_us;
  }
  if (high_ && now_us - since_us_ >= kPatternHighUs) high_ = false;
  return high_;
}

namespace {

namespace lm = logic::matrix;

// The font fixed_4x6 of the click prototype (logic/matrix_text_fonts.h): 4
// pixels per character, 6 rows, so "does not enable" fits the 64 columns.
constexpr int kFont = 1;
constexpr int kCharWidth = 4;
// Red for the cause of an alarm, white for what has the focus
// (src/hmi_prototype/js/blocks.js, device_sim.js: the lockout is red).
constexpr lm::Rgb kRed{255, 0, 0};
constexpr lm::Rgb kWhite{255, 255, 255};
constexpr lm::Rgb kBlack{0, 0, 0};

constexpr std::string_view kButton = "Re-enable";

int centered(std::string_view text) {
  return (lm::kWidth - static_cast<int>(text.size()) * kCharWidth) / 2;
}

}  // namespace

Page page_of(bool no_enable_alarm, bool co2_energized, bool main_switch_locked,
             bool co2_valve_locked) {
  if (no_enable_alarm) return Page::kWatchdog;
  if (co2_energized) return Page::kCo2Energized;
  if (main_switch_locked) return Page::kMainSwitchLocked;
  if (co2_valve_locked) return Page::kCo2ValveLocked;
  return Page::kNone;
}

void draw_page(Page page, lm::Frame& frame) {
  frame.fill(kBlack);
  std::string_view title;
  std::string_view text;
  switch (page) {
    case Page::kWatchdog: title = "Watchdog"; text = "does not enable"; break;
    case Page::kMainSwitchLocked: title = "Main switch"; text = "locked"; break;
    case Page::kCo2ValveLocked: title = "CO2 valve"; text = "locked"; break;
    case Page::kCo2Energized: title = "CO2"; text = "energized"; break;
    case Page::kNone: return;
  }
  lm::draw_text(kFont, title, centered(title), 1, kRed, frame);
  lm::draw_text(kFont, text, centered(text), 9, kRed, frame);
  // The button with the focus frame, one pixel of space around the text.
  const int x = centered(kButton);
  const int y = 21;
  lm::draw_text(kFont, kButton, x, y, kWhite, frame);
  const int fx = x - 2;
  const int fy = y - 2;
  const int fw = static_cast<int>(kButton.size()) * kCharWidth + 3;
  const int fh = lm::kTextFonts[kFont].height + 3;
  frame.rect(fx, fy, fw, 1, kWhite);
  frame.rect(fx, fy + fh - 1, fw, 1, kWhite);
  frame.rect(fx, fy, 1, fh, kWhite);
  frame.rect(fx + fw - 1, fy, 1, fh, kWhite);
}

}  // namespace logic::re_enable
