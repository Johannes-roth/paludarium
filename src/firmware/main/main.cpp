// Entry point of the firmware. Only this side touches ESP-IDF and the
// hardware, the logic is in components/logic (E225).
//
// This minimal program writes one line to the serial console and does
// nothing else: it drives no pin, so every load stays off by its hardware
// (guiding principle 3) and the main switch stays off without the heartbeat.

#include <cstdio>

#include "esp_app_desc.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "logic/console_line.h"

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
  print_line(line);
}
