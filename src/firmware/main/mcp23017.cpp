#include "mcp23017.h"

#include <cstdint>
#include <cstdio>

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_timer.h"
#include "logic/console_line.h"
#include "pins.h"

namespace mcp23017 {

namespace {

// Connection table C04: A0, A1 and A2 at GND.
constexpr std::uint16_t kAddress = 0x20;
// Connection table C02, C03.
constexpr std::uint32_t kClockHz = 100'000;
// The time limit of one transfer, so that a dead bus does not hold the caller.
// The longest one here takes approx. 0.5 ms. ESP-IDF counts in ticks of 10 ms
// and the first one can be almost over: 2 ticks are 10 to 20 ms, 1 tick could
// end a good transfer at once.
constexpr int kTransferTimeoutMs = 20;

class I2cBus final : public logic::mcp23017::RegisterBus {
 public:
  bool open() {
    i2c_master_bus_config_t bus_config = {};
    bus_config.i2c_port = I2C_NUM_0;
    bus_config.sda_io_num = static_cast<gpio_num_t>(pins::kI2c1Sda);
    bus_config.scl_io_num = static_cast<gpio_num_t>(pins::kI2c1Scl);
    bus_config.clk_source = I2C_CLK_SRC_DEFAULT;
    bus_config.glitch_ignore_cnt = 7;
    // The pull-ups are R18 and R19 (C02, C03).
    bus_config.flags.enable_internal_pullup = false;
    i2c_master_bus_handle_t bus = nullptr;
    if (i2c_new_master_bus(&bus_config, &bus) != ESP_OK) return false;

    // FW-S05 must work after every restart. One in the middle of a reading
    // leaves the MCP23017 waiting for the rest of its clocks, and it can hold
    // SDA Low: nine clocks on SCL free it.
    if (gpio_get_level(bus_config.sda_io_num) == 0) i2c_master_bus_reset(bus);

    i2c_device_config_t device_config = {};
    device_config.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    device_config.device_address = kAddress;
    device_config.scl_speed_hz = kClockHz;
    return i2c_master_bus_add_device(bus, &device_config, &device_) == ESP_OK;
  }

  bool write(std::uint8_t reg, std::uint8_t value) override {
    if (device_ == nullptr) return false;
    const std::uint8_t bytes[] = {reg, value};
    return i2c_master_transmit(device_, bytes, sizeof(bytes), kTransferTimeoutMs) == ESP_OK;
  }

  bool read(std::uint8_t first_reg, std::uint8_t* values, std::size_t count) override {
    if (device_ == nullptr) return false;
    return i2c_master_transmit_receive(device_, &first_reg, 1, values, count,
                                       kTransferTimeoutMs) == ESP_OK;
  }

 private:
  i2c_master_dev_handle_t device_ = nullptr;
};

I2cBus bus;
logic::mcp23017::Mcp23017 the_driver(bus);

logic::ConsoleLine new_line(const char* event) {
  return logic::ConsoleLine(static_cast<std::uint64_t>(esp_timer_get_time() / 1000), "mcp23017",
                            event);
}

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

}  // namespace

bool start() { return bus.open() && the_driver.set_up(); }

logic::mcp23017::Mcp23017& driver() { return the_driver; }

void print_set_up(bool ok) {
  logic::ConsoleLine line = new_line("set_up");
  line.add("ok", static_cast<std::int64_t>(ok));
  print_line(line);
}

void print_reading(const logic::mcp23017::Reading& reading) {
  logic::ConsoleLine line = new_line("reading");
  line.add("ok", static_cast<std::int64_t>(reading.ok()))
      .add("bus", static_cast<std::int64_t>(reading.bus_ok));
  if (reading.inputs.has_value()) {
    char inputs[8];
    std::snprintf(inputs, sizeof(inputs), "0x%04x", static_cast<unsigned>(*reading.inputs));
    line.add("inputs", inputs);
  }
  print_line(line);

  if (reading.iocon_deviates) {
    logic::ConsoleLine iocon = new_line("deviation");
    iocon.add("iocon", std::int64_t{1});
    print_line(iocon);
  }
  for (int pin = 0; pin < 16; ++pin) {
    if ((reading.deviating_pins() >> pin & 1) == 0) continue;
    logic::ConsoleLine deviation = new_line("deviation");
    deviation.add("pin", logic::mcp23017::pin_name(pin))
        .add("level", static_cast<std::int64_t>(reading.level_deviates >> pin & 1))
        .add("direction", static_cast<std::int64_t>(reading.direction_deviates >> pin & 1))
        .add("pull_up", static_cast<std::int64_t>(reading.pull_up_deviates >> pin & 1));
    print_line(deviation);
  }
}

}  // namespace mcp23017
