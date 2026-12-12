#include "main_switch.h"

#include "driver/gpio.h"
#include "pins.h"

namespace main_switch {

namespace {

constexpr gpio_num_t kPin = static_cast<gpio_num_t>(pins::kMainSwitchEnable);
bool is_output = false;

}  // namespace

void off() {
  // Low first, then the output on: no High in between.
  gpio_set_level(kPin, 0);
  gpio_config_t config = {};
  config.pin_bit_mask = 1ULL << kPin;
  config.mode = GPIO_MODE_OUTPUT;
  gpio_config(&config);
  gpio_set_level(kPin, 0);
  is_output = true;
}

void set(bool on) {
  // Set up as an output, Low, before the first level: once, not in every
  // cycle.
  if (!is_output) off();
  gpio_set_level(kPin, on ? 1 : 0);
}

}  // namespace main_switch
