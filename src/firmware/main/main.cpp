// Entry point of the firmware. Only this side touches ESP-IDF and the
// hardware, the logic is in components/logic (E225).
//
// So far the program writes one line to the serial console and starts the
// LED matrix dark (FW-H05). It drives no other pin, so every load stays off
// by its hardware (guiding principle 3) and the main switch stays off
// without the heartbeat. In the display test (CONFIG_PAL_DISPLAY_TEST) it
// then shows test images on keys (README "Display test").

#include <cstdio>

#include "esp_app_desc.h"
#include "esp_system.h"
#include "display_test.h"
#include "sdkconfig.h"
#include "esp_timer.h"
#include "logic/console_line.h"
#include "matrix.h"

namespace {

// The reason of the last reset as a word, nullptr for one this list does not
// know (a newer ESP-IDF).
const char* reset_reason_text(esp_reset_reason_t reason) {
  switch (reason) {
    case ESP_RST_UNKNOWN: return "unknown";
    case ESP_RST_POWERON: return "poweron";
    case ESP_RST_EXT: return "external";
    case ESP_RST_SW: return "software";
    case ESP_RST_PANIC: return "panic";
    case ESP_RST_INT_WDT: return "int_wdt";
    case ESP_RST_TASK_WDT: return "task_wdt";
    case ESP_RST_WDT: return "wdt";
    case ESP_RST_DEEPSLEEP: return "deepsleep";
    case ESP_RST_BROWNOUT: return "brownout";
    case ESP_RST_SDIO: return "sdio";
    case ESP_RST_USB: return "usb";
    case ESP_RST_JTAG: return "jtag";
    case ESP_RST_EFUSE: return "efuse";
    case ESP_RST_PWR_GLITCH: return "pwr_glitch";
    case ESP_RST_CPU_LOCKUP: return "cpu_lockup";
    default: return nullptr;
  }
}

std::uint64_t uptime_ms() {
  return static_cast<std::uint64_t>(esp_timer_get_time() / 1000);
}

// FW-L09: our lines go to the console with printf, one per call.
void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

}  // namespace

extern "C" void app_main(void) {
  logic::ConsoleLine line(uptime_ms(), "boot", "start");
  line.add("fw", esp_app_get_description()->version);
  const esp_reset_reason_t reason = esp_reset_reason();
  const char* reason_text = reset_reason_text(reason);
  if (reason_text != nullptr) {
    line.add("reset", reason_text);
  } else {
    // Nothing is made up (E9): a reason without a word keeps its number.
    line.add("reset", static_cast<std::int64_t>(reason));
  }
  // The display test never returns to the rest of app_main: the line says
  // which firmware runs, so a forgotten sdkconfig.local is seen at once.
#ifdef CONFIG_PAL_DISPLAY_TEST
  line.add("mode", "disptest");
#else
  line.add("mode", "normal");
#endif
  print_line(line);

  // FW-H05: the matrix stays dark until something is shown. The color depth
  // is E228's, the display test may ask for another one (#269), and so for
  // the latch blanking (#263).
  matrix::start(display_test::depth_bits(), display_test::latch_blanking());
  display_test::run();
}
