// Output layer of the LED matrix (FW-H05, E228, E235). The settings come from the
// breadboard test (data sheet houkem_p125_panel.md, "With
// ESP32-HUB75-MatrixPanel-DMA"; led_matrix.md, "Ready-made library?").

#include "matrix.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <new>

#include "ESP32-HUB75-MatrixPanel-I2S-DMA.h"
#include "driver/gpio.h"
#include "esp_attr.h"
#include "esp_heap_caps.h"
#include "esp_rom_gpio.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "logic/matrix_test_images.h"
#include "pins.h"
#include "soc/gpio_sig_map.h"
#include "soc/gpio_struct.h"

namespace matrix {

namespace lm = logic::matrix;

namespace {

// FW-H05: OE goes to the DMA output only after this time. vTaskDelay waits
// at least 50 ms of it (one tick of 10 ms less at worst). At the minimum
// refresh rate of 200 Hz an image takes at most 5 ms, so at least 10 whole
// black images have run (12 or more at the 256 Hz of E235): every row has
// shifted 32 black column bits, and the row register has had 64 pulses with
// only one "1" (data sheet houkem_p125_panel.md, "Drive", "Clear the row
// register at start"). A rest of the boot text on R1 (GPIO43) or of the
// image before a reset is gone before OE goes Low (#154).
constexpr int kDarkStartMs = 60;

// The library sends OE as bit 7 of its 16 bit word (BIT_OE), which the LCD
// peripheral outputs as LCD_DATA_OUT7.
static_assert(BIT_OE == (1 << 7), "OE must be bit 7 of the DMA word");
constexpr int kOeSignal = LCD_DATA_OUT7_IDX;

static_assert(static_cast<std::uint32_t>(HUB75_I2S_CFG::HZ_10M) == lm::kClockHz,
              "clock of the library and of refresh_rate_hz() must match");
static_assert(lm::kLatchBlanking <= MAX_LAT_BLANKING, "latch blanking out of range");

MatrixPanel_I2S_DMA* panel = nullptr;
Status state;

static_assert(pins::kMatrixOe >= 32 && pins::kMatrixOe < 49,
              "the panic hook writes OE in the second bank of GPIO registers");

// OE back to a plain GPIO, driven High (dark).
void hold_oe_high() {
  gpio_set_level(static_cast<gpio_num_t>(pins::kMatrixOe), 1);
  esp_rom_gpio_connect_out_signal(pins::kMatrixOe, SIG_GPIO_OUT_IDX, false, false);
  gpio_set_level(static_cast<gpio_num_t>(pins::kMatrixOe), 1);
}

// FW-H05: esp_restart() resets the DMA but neither the LCD peripheral nor
// the routing of GPIO40. Without this, OE could stay on the stopped LCD
// output, Low, until the next start() and light the last row 64 times
// brighter than in operation (led_matrix.md, "Safe state on crash"). A
// reset over EN or a brownout resets everything, R20 then holds OE High.
void on_shutdown() { hold_oe_high(); }

}  // namespace

// FW-S60 (E233): OE High by the registers of the GPIO, from the panic. Only
// register writes, no driver call and no lock. It sits in IRAM so that it
// still runs if a later setting moves the panic handler into IRAM
// (CONFIG_ESP_PANIC_HANDLER_IRAM). The level is set before OE leaves the LCD
// output, so the pin never passes through Low.
//
// It acts only while OE follows the LCD output, and reads that from the
// routing of the pin itself, not from a flag in RAM that a memory fault
// behind the panic could have changed (#301). Before start() after a reset of
// the GPIO matrix the routing is at its reset value, OE is an input and R20
// holds it High (E90): the hook leaves the pin alone. If a restart left OE on
// the LCD output, the hook takes it over even before start(), which is right.
// Before the handover in start() and after on_shutdown() OE is a GPIO output
// driven High: nothing to do either.
IRAM_ATTR void hold_oe_high_on_panic() {
  if (GPIO.func_out_sel_cfg[pins::kMatrixOe].func_sel != kOeSignal) return;
  constexpr std::uint32_t kBit = 1UL << (pins::kMatrixOe - 32);
  GPIO.out1_w1ts.val = kBit;
  GPIO.enable1_w1ts.val = kBit;
  GPIO.func_out_sel_cfg[pins::kMatrixOe].oen_sel = 1;  // enable from GPIO_ENABLE
  GPIO.func_out_sel_cfg[pins::kMatrixOe].inv_sel = 0;
  GPIO.func_out_sel_cfg[pins::kMatrixOe].func_sel = SIG_GPIO_OUT_IDX;
}

namespace {

std::uint64_t uptime_ms() { return static_cast<std::uint64_t>(esp_timer_get_time() / 1000); }

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

}  // namespace

bool start(int latch_blanking) {
  if (panel != nullptr) return true;

  // FW-H05: OE High (dark) by the GPIO before anything else. R20 holds it
  // High until here (E90).
  gpio_set_level(static_cast<gpio_num_t>(pins::kMatrixOe), 1);
  gpio_config_t oe_config = {};
  oe_config.pin_bit_mask = 1ULL << pins::kMatrixOe;
  oe_config.mode = GPIO_MODE_OUTPUT;
  gpio_config(&oe_config);
  gpio_set_level(static_cast<gpio_num_t>(pins::kMatrixOe), 1);
  // The same drive strength as the library gives its pins.
  gpio_set_drive_capability(static_cast<gpio_num_t>(pins::kMatrixOe), GPIO_DRIVE_CAP_3);

  // The library's "red" and "blue" outputs are swapped on purpose: R1 lights
  // blue and B1 red on this panel (data sheet houkem_p125_panel.md, "HUB75
  // pinout"). OE is not given to the library (-1): it would hand OE to the
  // DMA output before the stream runs, which made a row flash on the
  // breadboard.
  HUB75_I2S_CFG::i2s_pins pin_map = {
      static_cast<int8_t>(pins::kMatrixB1), static_cast<int8_t>(pins::kMatrixG1),
      static_cast<int8_t>(pins::kMatrixR1),
      -1, -1, -1,  // R2, G2, B2: not connected (E182)
      static_cast<int8_t>(pins::kMatrixA), static_cast<int8_t>(pins::kMatrixB),
      static_cast<int8_t>(pins::kMatrixC),
      -1, -1,  // D, E: not used on this panel
      static_cast<int8_t>(pins::kMatrixLat),
      -1,  // OE, see above
      static_cast<int8_t>(pins::kMatrixClk)};
  HUB75_I2S_CFG cfg(lm::kLibraryWidth, lm::kLibraryHeight, 1, pin_map);
  cfg.driver = HUB75_I2S_CFG::SHIFTREG;      // DP5125F: plain shifting
  cfg.line_decoder = HUB75_I2S_CFG::SM5368;  // A row clock, B blanking, C row data
  cfg.double_buff = true;                    // a new frame replaces the old one whole
  cfg.i2sspeed = HUB75_I2S_CFG::HZ_10M;
  // E232: 1 clock, 2 and 4 only in the display test (#263). A value the
  // test does not offer starts with 1.
  if (!lm::is_test_latch_blanking(latch_blanking)) latch_blanking = lm::kLatchBlanking;
  cfg.latch_blanking = static_cast<std::uint8_t>(latch_blanking);
  cfg.clkphase = false;  // with true, red and green land one step off
  cfg.min_refresh_rate = lm::kMinRefreshHz;
  // E235: 8 bits per color.
  cfg.setPixelColorDepthBits(static_cast<std::uint8_t>(lm::kColorDepthBits));

  // #309: how much internal RAM the library takes, mostly its DMA buffers.
  const std::size_t heap_before = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
  auto* candidate = new (std::nothrow) MatrixPanel_I2S_DMA(cfg);
  const bool ok = candidate != nullptr && candidate->begin();

  const std::size_t heap_after = heap_caps_get_free_size(MALLOC_CAP_INTERNAL);
  logic::ConsoleLine line(uptime_ms(), "matrix", "start");
  if (!ok) {
    // OE was never handed over: it stays High and the matrix dark. The
    // object is left as it is, the library may hold parts of it.
    line.add("ok", std::int64_t{0})
        .add("heap_free_bytes", static_cast<std::int64_t>(heap_after));
    print_line(line);
    return false;
  }

  // Dark in the image as well: brightness 0 keeps OE High in every word of
  // both buffers, the buffers are black since begin().
  candidate->setBrightness8(0);
  vTaskDelay(pdMS_TO_TICKS(kDarkStartMs));

  // FW-H05: the DMA stream runs, the registers of the panel are black. Only
  // now OE follows the stream.
  esp_register_shutdown_handler(on_shutdown);
  esp_rom_gpio_connect_out_signal(pins::kMatrixOe, kOeSignal, false, false);

  panel = candidate;
  state.running = true;
  state.transition_bit = panel->get_lsbMsbTransitionBit();
  state.depth_bits = cfg.getPixelColorDepthBits();
  state.latch_blanking = latch_blanking;
  state.max_oe_clocks = lm::max_oe_clocks(latch_blanking);
  line.add("ok", std::int64_t{1})
      .add("depth_bits", static_cast<std::int64_t>(state.depth_bits))
      .add("latch_blanking", static_cast<std::int64_t>(state.latch_blanking))
      .add("max_oe_clocks", static_cast<std::int64_t>(state.max_oe_clocks))
      .add("transition_bit", static_cast<std::int64_t>(state.transition_bit))
      .add("refresh_hz",
           static_cast<std::int64_t>(lm::refresh_rate_hz(state.depth_bits, state.transition_bit)))
      .add("heap_used_bytes",
           static_cast<std::int64_t>(heap_before) - static_cast<std::int64_t>(heap_after))
      .add("heap_free_bytes", static_cast<std::int64_t>(heap_after));
  print_line(line);
  return true;
}

void show(const lm::Frame& frame, int oe_clocks, lm::WhiteBalance balance) {
  if (panel == nullptr) return;

  // E234: no current limit, the window is only kept within the longest
  // one of the running latch blanking.
  const int clocks = std::clamp(oe_clocks, 0, state.max_oe_clocks);
  // A shorter window before the new image, a longer one after it (FW-H05, #266).
  const lm::OeStep step = lm::oe_step(state.oe_clocks, clocks);
  if (step == lm::OeStep::kBeforeImage)
    panel->setBrightness8(lm::library_brightness(clocks, state.max_oe_clocks));

  for (int y = 0; y < lm::kHeight; ++y) {
    for (int x = 0; x < lm::kWidth; ++x) {
      lm::LibraryPos pos;
      if (!lm::to_library(x, y, pos)) continue;
      const lm::Rgb c = lm::apply_white_balance(frame.get(x, y), balance);
      panel->drawPixelRGB888(static_cast<int16_t>(pos.x), static_cast<int16_t>(pos.y), c.r, c.g, c.b);
    }
  }
  // Returns once the DMA output reads the new buffer.
  panel->flipDMABuffer();

  if (step == lm::OeStep::kAfterImage)
    panel->setBrightness8(lm::library_brightness(clocks, state.max_oe_clocks));
  state.oe_clocks = clocks;
}

Status status() { return state; }

}  // namespace matrix

// FW-S60 (E233): the linker sends every call of ESP-IDF's esp_panic_handler
// here (main/CMakeLists.txt, --wrap). Every way into a panic passes it: an
// exception, abort(), the task watchdog with CONFIG_ESP_TASK_WDT_PANIC and
// the interrupt watchdog. It runs before the core dump and before ESP-IDF
// resets the DMA and halts (FW-S18): the output stopped with OE Low and left
// one row lit at 1.2 A (#176). The argument is ESP-IDF's panic_info_t, passed on unread.
// tools/check_panic_hook.py checks after every build that the panic goes
// through here (#301).
extern "C" void __real_esp_panic_handler(void* info);
extern "C" IRAM_ATTR void __wrap_esp_panic_handler(void* info) {
  matrix::hold_oe_high_on_panic();
  __real_esp_panic_handler(info);
}
