#include "main_switch.h"

#include "driver/gpio.h"
#include "pins.h"

namespace main_switch {

void off() {
  constexpr gpio_num_t kPin = static_cast<gpio_num_t>(pins::kMainSwitchEnable);
  // Low first, then the output on: no High in between.
  gpio_set_level(kPin, 0);
  gpio_config_t config = {};
  config.pin_bit_mask = 1ULL << kPin;
  config.mode = GPIO_MODE_OUTPUT;
  gpio_config(&config);
  gpio_set_level(kPin, 0);
}

}  // namespace main_switch
