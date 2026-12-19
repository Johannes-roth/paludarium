// Entry point of the firmware. Only this side touches ESP-IDF and the
// hardware, the logic is in components/logic (E225).
//
// So far the program sets up the MCP23017 with all loads off (FW-S05), writes
// what it found to the serial console and starts the LED matrix dark (FW-H05).
// Then the control loop runs: in every cycle it reads the MCP23017 (FW-S27),
// sets the outputs and sends the heartbeat on GPIO16 (FW-S06). At the
// start it tests the main switch in the five steps of MA3 and then switches
// GPIO15 on (FW-S13, FW-S14); the console command `full_self_test` starts
// the full self-test with the reset by the watchdog (FW-S15). The CO2 valve opens within the CO2 time of the
// day plan while the main switch is on (FW-O01, FW-O02); no other load is
// switched on yet. GPB3 "not enabled" after the self-test takes the way
// back of FW-S10 and FW-S11 (E266); while the alarm "Watchdog does not
// enable" or a lock stands the matrix shows the page with "Re-enable", and a
// short press of the encoder sends the pattern on GPB7 and lifts every lock
// (FW-S12, FW-S57, E269). Before the first switch-on of the main switch and
// of the CO2 valve the note "enable in progress" goes to the NVS, 3 failed
// starts in a row lock that element (FW-S19). A task writes
// the line of the start again when a computer connects to the USB port
// (#236), another writes every step and press of the encoder (FW-H04, E59),
// it only reads those pins. With a Wi-Fi in sdkconfig.local it connects after
// the first heartbeat and sets the DS3231 with the time from the network
// (FW-O13). After the clock it writes the notice "Restart" with its reason
// and the downtime and stores the time approx. every minute (FW-S21, FW-S04,
// E255). In the display test (CONFIG_PAL_DISPLAY_TEST) it
// then shows test images on keys (README "Display test"), in the MCP23017
// test (CONFIG_PAL_MCP23017_TEST) it switches the output of the CO2 valve on
// and restarts (README "MCP23017 test").

#include <cstdio>
#include <string_view>

#include "driver/usb_serial_jtag.h"
#include "esp_app_desc.h"
#include "esp_system.h"
#include "display_test.h"
#include "encoder.h"
#include "rtc.h"
#include "sdkconfig.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "control_loop.h"
#include "day_plan.h"
#include "full_self_test_note.h"
#include "logic/console_line.h"
#include "matrix.h"
#include "mcp23017.h"
#include "mcp23017_test.h"
#include "net.h"
#include "re_enable_page.h"
#include "restart_note.h"
#include "restart_notice.h"
#include "update.h"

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

// The line of the start (FW-L09): source "boot", event "start" once at the
// start, "repeat" when a computer connects later.
void print_boot_line(std::string_view event) {
  logic::ConsoleLine line(uptime_ms(), "boot", event);
  line.add("fw", esp_app_get_description()->version);
  const esp_reset_reason_t reason = esp_reset_reason();
  const char* reason_text = reset_reason_text(reason);
  if (reason_text != nullptr) {
    line.add("reset", reason_text);
  } else {
    // Nothing is made up (E9): a reason without a word keeps its number.
    line.add("reset", static_cast<std::int64_t>(reason));
  }
  // The tests never return to the rest of app_main: the line says which
  // firmware runs, so a forgotten sdkconfig.local is seen at once.
#ifdef CONFIG_PAL_DISPLAY_TEST
  line.add("mode", "disptest");
#elif defined(CONFIG_PAL_MCP23017_TEST)
  line.add("mode", "mcptest");
#elif defined(CONFIG_PAL_UPDATE_TEST_HANG)
  line.add("mode", "updtest_hang");
#elif defined(CONFIG_PAL_UPDATE_TEST_PULSE_1MS)
  line.add("mode", "updtest_pulse");
#else
  line.add("mode", "normal");
#endif
  print_line(line);
}

// #236: after a reset over EN and at power-on the computer signs the native
// USB port on anew only after "boot start" is written, so the line is lost.
// The firmware does not wait for the computer before the line, that would
// delay the start and with it the first heartbeat (WD-05). Instead this task
// writes the same pairs again as "boot repeat" each time a computer has been
// connected for kRepeatAfterMs, the first time included: "connected" means
// the computer sends its SOF packets, not that a program has opened the port,
// so a computer connected at the start may not have read "boot start" either.
// A second copy of the line costs nothing. kRepeatAfterMs leaves idf.py
// monitor time to open the port again (approx. 1-2 s on the breadboard). It
// drives no pin.
constexpr std::uint32_t kPollMs = 100;
constexpr std::uint64_t kRepeatAfterMs = 4000;

void boot_repeat_task(void*) {
  bool written = false;
  std::uint64_t connected_since_ms = uptime_ms();
  for (;;) {
    if (!usb_serial_jtag_is_connected()) {
      written = false;
      connected_since_ms = uptime_ms();
    } else if (!written && uptime_ms() - connected_since_ms >= kRepeatAfterMs) {
      // The computer may have caught the end of a line cut by the reconnect
      // (seen on the breadboard): the empty line keeps "boot repeat" at the
      // start of its own line, where grep '^PAL ' finds it.
      std::printf("\n");
      print_boot_line("repeat");
      written = true;
    }
    vTaskDelay(pdMS_TO_TICKS(kPollMs));
  }
}

}  // namespace

extern "C" void app_main(void) {
  // FW-S05: before anything else. A software restart does not reset the
  // MCP23017, an output that was on is still on until here.
  const bool mcp23017_ok = mcp23017::start();
  mcp23017_test::pause_after_set_up();

  print_boot_line("start");
  mcp23017::print_set_up(mcp23017_ok);
  mcp23017::print_reading(mcp23017::driver().read_and_compare());

  // FW-S25: the note of a reset that FW-S25 asked for, read once and
  // deleted, before the loop needs it. It counts in `heartbeat first`.
  [[maybe_unused]] const bool i2c_note = restart_note::take();
  // FW-S15: the note of the full self-test, read once and deleted: the
  // start after its reset runs the full test, and the restart is planned
  // (FW-S21, E255 (3)).
  [[maybe_unused]] const full_self_test_note::Found full_test_note = full_self_test_note::take();

  // FW-S23: whether this firmware is new after an update and waits for its
  // check. Before the loop, whose cycles decide it. Read only here: the
  // notice "Restart" below needs the state of the start (E255 (3)).
  [[maybe_unused]] const bool update_pending = update::check_at_start();
#ifdef CONFIG_PAL_UPDATE_TEST_HANG
  // FW-S23, breadboard only (README "Update tests"): hangs before the first
  // loop cycle. The watchdog resets the ESP32, the bootloader starts the old
  // firmware again.
  for (;;) vTaskDelay(portMAX_DELAY);
#endif

  // FW-S07: the loop and its heartbeat before everything that can take time
  // (matrix, later Wi-Fi and Matter). Also in the display test, which uses
  // its load to show FW-S08 (README). Not in the MCP23017 test: it uses the
  // driver itself and restarts on purpose.
#ifndef CONFIG_PAL_MCP23017_TEST
  control_loop::start(i2c_note, esp_reset_reason() == ESP_RST_POWERON, full_test_note.result,
                      full_test_note.deleted);
#endif

  // Lowest priority above idle: the line can wait, nothing else may. The
  // stack is that of the main task (3584) with room to spare.
  xTaskCreate(boot_repeat_task, "boot_repeat", 4096, nullptr, 1, nullptr);

  // FW-H05: the matrix stays dark until something is shown. The display
  // test may ask for another latch blanking (#263).
  matrix::start(display_test::latch_blanking());
  encoder::start();
  // E269: the page with "Re-enable" while the alarm of FW-S11 or a lock of
  // FW-S57 stands. Not in
  // the tests: the display test shows its own images, the MCP23017 test runs
  // no control loop.
#if !defined(CONFIG_PAL_DISPLAY_TEST) && !defined(CONFIG_PAL_MCP23017_TEST)
  re_enable_page::start();
#endif
  // FW-S28: the DS3231 on the second bus, which never touches the loads.
  rtc::start();
  // FW-S21, FW-S04: the notice "Restart" with the time of the DS3231, and the
  // time stored approx. every minute (E255). Not in the MCP23017 test, which
  // restarts on purpose every few seconds.
#ifndef CONFIG_PAL_MCP23017_TEST
  restart_notice::start(i2c_note, full_test_note.result.has_value(), update_pending);
#endif
  // FW-O01, FW-O02: the day plan and with it the CO2 valve, after the clock.
  // Normal firmware only: the tests drive no load by the plan.
#if !defined(CONFIG_PAL_DISPLAY_TEST) && !defined(CONFIG_PAL_MCP23017_TEST)
  day_plan::start();
#endif
  // FW-O13: Wi-Fi and the time from the network, after the first heartbeat
  // (FW-S07). Normal firmware only.
  net::start();
  display_test::run();
  mcp23017_test::run();
}
