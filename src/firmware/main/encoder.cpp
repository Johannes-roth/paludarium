// The encoder on the hardware (FW-H04, E59, E120): the PCNT counts the edges
// of A (GPIO10) and B (GPIO11) four-fold, a task reads the count and the push
// button (GPIO12) and hands them to the logic (logic/encoder.h, E225).
#include "encoder.h"

#include <cstdint>
#include <cstdio>

#include "control_loop.h"
#include "driver/gpio.h"
#include "driver/pulse_cnt.h"
#include "esp_err.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "logic/encoder.h"
#include "pins.h"

namespace encoder {

namespace {

// The limits of the hardware counter. With accum_count the driver adds the
// count at every limit, so pcnt_unit_get_count() runs on beyond them.
constexpr int kPcntLimit = 1000;
// FW-H04, issue #208: the glitch filter of the PCNT drops pulses shorter
// than this. 12 us is close to its maximum (1023 APB clocks at 80 MHz). The
// contacts bounce up to 2 ms (encoder.md), which the filter cannot remove;
// the quadrature counts such a bounce one edge forward and back, and the
// logic gives no step for it. Whether the RC element on board C is needed
// as well is the hardware test #208.
constexpr std::uint32_t kGlitchNs = 12'000;
// How often the task reads the count and the push button. 10 ms is one
// tick at 100 Hz; the push button needs a few readings within its
// kPressMs and kReleaseMs (logic/encoder.h).
constexpr std::uint32_t kPollMs = 10;

pcnt_unit_handle_t g_unit = nullptr;

std::uint64_t uptime_ms() {
  return static_cast<std::uint64_t>(esp_timer_get_time() / 1000);
}

bool set_up_pcnt() {
  pcnt_unit_config_t unit_config = {};
  unit_config.low_limit = -kPcntLimit;
  unit_config.high_limit = kPcntLimit;
  unit_config.flags.accum_count = 1;
  if (pcnt_new_unit(&unit_config, &g_unit) != ESP_OK) return false;

  pcnt_glitch_filter_config_t filter = {};
  filter.max_glitch_ns = kGlitchNs;
  if (pcnt_unit_set_glitch_filter(g_unit, &filter) != ESP_OK) return false;

  // Four-fold decoding: each channel counts the edges of one signal, the
  // other signal gives the direction. A falling first (A before B,
  // clockwise seen from above, encoder.md) counts up.
  pcnt_chan_config_t a_config = {};
  a_config.edge_gpio_num = pins::kEncoderA;
  a_config.level_gpio_num = pins::kEncoderB;
  pcnt_channel_handle_t a = nullptr;
  if (pcnt_new_channel(g_unit, &a_config, &a) != ESP_OK) return false;
  pcnt_chan_config_t b_config = {};
  b_config.edge_gpio_num = pins::kEncoderB;
  b_config.level_gpio_num = pins::kEncoderA;
  pcnt_channel_handle_t b = nullptr;
  if (pcnt_new_channel(g_unit, &b_config, &b) != ESP_OK) return false;
  if (pcnt_channel_set_edge_action(a, PCNT_CHANNEL_EDGE_ACTION_DECREASE,
                                   PCNT_CHANNEL_EDGE_ACTION_INCREASE) != ESP_OK ||
      pcnt_channel_set_level_action(a, PCNT_CHANNEL_LEVEL_ACTION_KEEP,
                                    PCNT_CHANNEL_LEVEL_ACTION_INVERSE) != ESP_OK ||
      pcnt_channel_set_edge_action(b, PCNT_CHANNEL_EDGE_ACTION_INCREASE,
                                   PCNT_CHANNEL_EDGE_ACTION_DECREASE) != ESP_OK ||
      pcnt_channel_set_level_action(b, PCNT_CHANNEL_LEVEL_ACTION_KEEP,
                                    PCNT_CHANNEL_LEVEL_ACTION_INVERSE) != ESP_OK) {
    return false;
  }
  // accum_count needs the limits as watch points.
  if (pcnt_unit_add_watch_point(g_unit, -kPcntLimit) != ESP_OK ||
      pcnt_unit_add_watch_point(g_unit, kPcntLimit) != ESP_OK) {
    return false;
  }
  return pcnt_unit_enable(g_unit) == ESP_OK && pcnt_unit_clear_count(g_unit) == ESP_OK &&
         pcnt_unit_start(g_unit) == ESP_OK;
}

// Connection table E04: the push button pulls GPIO12 Low, the pull-up R23
// is on board C, so the input has no pull of its own.
bool set_up_button() {
  gpio_config_t config = {};
  config.pin_bit_mask = 1ULL << pins::kEncoderButton;
  config.mode = GPIO_MODE_INPUT;
  config.pull_up_en = GPIO_PULLUP_DISABLE;
  config.pull_down_en = GPIO_PULLDOWN_DISABLE;
  config.intr_type = GPIO_INTR_DISABLE;
  return gpio_config(&config) == ESP_OK;
}

void print_start(bool ok) {
  logic::ConsoleLine line(uptime_ms(), "encoder", "start");
  line.add("ok", static_cast<std::int64_t>(ok ? 1 : 0));
  std::printf("%s\n", line.c_str());
}

void encoder_task(void*) {
  logic::encoder::Detents detents;
  logic::encoder::PushButton button;
  std::int64_t position = 0;  // steps since the start, + clockwise
  for (;;) {
    int edges = 0;
    if (pcnt_unit_get_count(g_unit, &edges) == ESP_OK) {
      const int steps = detents.update(static_cast<std::int32_t>(edges));
      if (steps != 0) {
        position += steps;
        logic::ConsoleLine line(uptime_ms(), "encoder", "step");
        line.add("steps", static_cast<std::int64_t>(steps));
        line.add("position", position);
        std::printf("%s\n", line.c_str());
      }
    }
    const bool pressed = gpio_get_level(static_cast<gpio_num_t>(pins::kEncoderButton)) == 0;
    if (button.update(pressed, static_cast<std::uint32_t>(uptime_ms()))) {
      logic::ConsoleLine line(uptime_ms(), "encoder", "press");
      line.add("position", position);
      std::printf("%s\n", line.c_str());
      // E269: the press goes to the page with "Re-enable"; the loop decides
      // whether it is shown. Steps go nowhere (E269 (2)).
      control_loop::encoder_press();
    }
    vTaskDelay(pdMS_TO_TICKS(kPollMs));
  }
}

}  // namespace

void start() {
  // Priority 1 as the line of the start: the operation can wait a tick,
  // nothing that protects the animals may wait for it. The stack as for the
  // line of the start (main.cpp), which also writes with printf.
  const bool ok = set_up_pcnt() && set_up_button() &&
                  xTaskCreate(encoder_task, "encoder", 4096, nullptr, 1, nullptr) == pdPASS;
  print_start(ok);
}

}  // namespace encoder
