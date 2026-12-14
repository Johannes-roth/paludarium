// Display test on the breadboard (#261, #269, #176). The keys follow the
// Arduino sketch src/breadboard/display_test/ where they mean the same, the
// list is in the firmware README, "Display test". Every line it writes has
// the fixed format of FW-L09.

#include "display_test.h"

#include "logic/matrix_power.h"
#include "logic/matrix_test_images.h"
#include "logic/matrix_text_fonts.h"
#include "sdkconfig.h"

#ifdef CONFIG_PAL_DISPLAY_TEST

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include "esp_attr.h"

#include "driver/usb_serial_jtag.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "logic/matrix_test_images.h"
#include "matrix.h"
#include "test_load.h"
#include "usb_console.h"

namespace display_test {

namespace lm = logic::matrix;

namespace {

lm::Frame frame;
char image = '6';
int running_step = 0;
std::uint64_t image_since = 0;  // ms, for the fades
int text_font = 0;   // #291: the text test, keys t, c, v
int text_color = 0;
int text_level = 0;
int oe_clocks = 4;  // starts low on purpose, 1 to max_oe_clocks (30 at blanking 1)
lm::WhiteBalance balance = lm::kWhiteBalance;

// The latch blanking chosen with `k` (#263), kept over the software restart
// in memory that the start does not clear (lm::decode_saved_latch_blanking).
RTC_NOINIT_ATTR std::uint32_t saved_blanking;

std::uint64_t uptime_ms() { return static_cast<std::uint64_t>(esp_timer_get_time() / 1000); }

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

void print_state(const char* event) {
  const matrix::Status s = matrix::status();
  logic::ConsoleLine line(uptime_ms(), "disptest", event);
  line.add("image", std::string_view(&image, 1))
      .add("depth_bits", static_cast<std::int64_t>(s.depth_bits))
      .add("oe_clocks", static_cast<std::int64_t>(s.oe_clocks))
      .add("wb_r", static_cast<std::int64_t>(balance.r))
      .add("wb_g", static_cast<std::int64_t>(balance.g))
      .add("wb_b", static_cast<std::int64_t>(balance.b))
      .add("blank", static_cast<std::int64_t>(s.latch_blanking));
  if (image == 't') {
    line.add("font", std::string_view(lm::kTextFonts[text_font].name))
        .add("color", static_cast<std::int64_t>(text_color))
        .add("level", text_level < 3 ? std::string_view(text_level == 0 ? "255" : text_level == 1 ? "194" : "122")
                                     : std::string_view("lines"));
  }
  print_line(line);
}

void redraw() { matrix::show(frame, oe_clocks, balance); }

// #176: the firmware stops on purpose, the line says how. Each kind ends in
// a different watchdog of ESP-IDF (README "Display test").
[[noreturn]] void hang(const char* kind) {
  logic::ConsoleLine line(uptime_ms(), "disptest", "hang");
  line.add("kind", kind);
  print_line(line);
  std::fflush(stdout);
  vTaskDelay(pdMS_TO_TICKS(100));  // the line leaves the USB port first
  if (kind[0] == 'p') std::abort();  // "panic": a crash at once
  if (kind[0] == 'i') portDISABLE_INTERRUPTS();  // "irq": nothing runs on this core
  // "task" and "irq": a loop that never gives the core back.
  for (;;) __asm__ __volatile__("nop");
}

[[noreturn]] void restart() {
  logic::ConsoleLine line(uptime_ms(), "disptest", "restart");
  print_line(line);
  std::fflush(stdout);
  vTaskDelay(pdMS_TO_TICKS(100));
  esp_restart();
}

// The longest OE window at the running latch blanking (#263).
int max_clocks() {
  const int m = matrix::status().max_oe_clocks;
  return m > 0 ? m : lm::kMaxOeClocks;
}

std::uint8_t step_factor(std::uint8_t value, int delta) {
  return static_cast<std::uint8_t>(std::clamp(static_cast<int>(value) + delta, 0, 255));
}

void handle_key(char key) {
  switch (key) {
    case '0': case '1': case '2': case '3': case '4':
    case '5': case '6': case '7': case '8': case '9':
    case 's': case 'f':
      lm::draw_test_image(key, frame);
      image = key;
      running_step = 0;
      image_since = uptime_ms();
      break;
    // #291: t shows the text in the font last chosen, a second t the next
    // font; c and v change color and UI state of the text.
    case 't':
    case 'c':
    case 'v':
      if (key == 't' && image == 't') ++text_font;
      if (key == 'c' && image == 't') ++text_color;
      if (key == 'v' && image == 't') ++text_level;
      text_font %= lm::kTextFontCount;
      text_color %= lm::kTextTestColorCount;
      text_level %= lm::kTextTestLevelCount;
      lm::draw_text_test(text_font, text_color, text_level, frame);
      image = 't';
      break;
    case '+': oe_clocks = std::min(oe_clocks + 1, max_clocks()); break;
    case '-': oe_clocks = std::max(oe_clocks - 1, 1); break;
    case 'l': oe_clocks = 1; break;
    case 'm': oe_clocks = max_clocks() / 2; break;
    case 'x': oe_clocks = max_clocks(); break;
    // White balance by eye: lower/upper case = weaker/stronger by 5.
    case 'r': balance.r = step_factor(balance.r, -5); break;
    case 'R': balance.r = step_factor(balance.r, 5); break;
    case 'g': balance.g = step_factor(balance.g, -5); break;
    case 'G': balance.g = step_factor(balance.g, 5); break;
    case 'b': balance.b = step_factor(balance.b, -5); break;
    case 'B': balance.b = step_factor(balance.b, 5); break;
    case 'w':
      test_load::start();
      break;
    case 'i':
      print_state("info");
      test_load::report();
      return;
    case 'q':
      restart();
    case 'k':
      // #263: the library takes the latch blanking only at its start.
      saved_blanking = lm::encode_saved_latch_blanking(
          lm::next_test_latch_blanking(matrix::status().latch_blanking));
      restart();
    case 'h': hang("task");
    case 'H': hang("irq");
    case 'p': hang("panic");
    default:
      return;  // line endings and other keys
  }
  redraw();
  print_state("set");
}

}  // namespace

void run() {
  // Reading keys needs the driver of the USB port; the console output goes
  // through it as well from here on (FW-H02).
  usb_console::install_driver();

  lm::draw_test_image(image, frame);
  redraw();
  print_state("start");

  std::uint64_t last_step = 0;
  std::uint64_t last_report = 0;
  for (;;) {
    char key;
    if (usb_serial_jtag_read_bytes(&key, 1, pdMS_TO_TICKS(10)) == 1) handle_key(key);

    const std::uint64_t now = uptime_ms();
    if (image == '8' && now - last_step >= 50) {
      last_step = now;
      running_step = (running_step + 1) % lm::kRunningLineSteps;
      lm::draw_running_line(running_step, frame);
      redraw();
    }
    if (image == 'f' && now - last_step >= 20) {
      last_step = now;
      lm::draw_fades(static_cast<std::uint32_t>(now - image_since), frame);
      redraw();
    }
    if (now - last_report >= 10000) {
      last_report = now;
      test_load::report();
    }
  }
}

int latch_blanking() { return lm::decode_saved_latch_blanking(saved_blanking, true); }

}  // namespace display_test

#else  // CONFIG_PAL_DISPLAY_TEST

namespace display_test {
void run() {}
int latch_blanking() { return logic::matrix::decode_saved_latch_blanking(0, false); }
}  // namespace display_test

#endif  // CONFIG_PAL_DISPLAY_TEST
