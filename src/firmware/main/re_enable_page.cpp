#include "re_enable_page.h"

#include <cstdint>
#include <cstdio>

#include "control_loop.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "logic/matrix_frame.h"
#include "logic/re_enable.h"
#include "matrix.h"

namespace re_enable_page {

namespace {

// How often the task looks whether the page is to be shown. The press is
// taken by the loop, not here: the page only has to appear soon.
constexpr std::uint32_t kPollMs = 100;
// FW-H05, E228: the OE window of the page, 12 of 30 clocks, the brightness
// at which the white balance was set. Provisional until the brightness of
// the pages comes with M6 (E269 (4)).
constexpr int kOeClocks = 12;

logic::matrix::Frame frame;

const char* cause_text(logic::re_enable::Page page) {
  switch (page) {
    case logic::re_enable::Page::kNone: return "-";
    case logic::re_enable::Page::kWatchdog: return "no_enable";
    case logic::re_enable::Page::kMainSwitchLocked: return "main_switch_locked";
    case logic::re_enable::Page::kCo2ValveLocked: return "co2_valve_locked";
    case logic::re_enable::Page::kCo2Energized: return "co2_energized";
  }
  return "-";
}

void page_task(void*) {
  using logic::re_enable::Page;
  Page shown = Page::kNone;
  for (;;) {
    const Page now = control_loop::re_enable_page();
    if (now != shown) {
      shown = now;
      // kNone draws black.
      logic::re_enable::draw_page(shown, frame);
      matrix::show(frame, kOeClocks);
      logic::ConsoleLine line(static_cast<std::uint64_t>(esp_timer_get_time() / 1000), "page",
                              "re_enable");
      line.add("shown", static_cast<std::int64_t>(shown != Page::kNone));
      if (shown != Page::kNone) line.add("cause", cause_text(shown));
      std::printf("%s\n", line.c_str());
    }
    vTaskDelay(pdMS_TO_TICKS(kPollMs));
  }
}

}  // namespace

void start() {
  // Priority 1 as the encoder: the page can wait a tick, nothing that
  // protects the animals waits for it. The stack as for the encoder task.
  xTaskCreate(page_task, "re_enable_page", 4096, nullptr, 1, nullptr);
}

}  // namespace re_enable_page
