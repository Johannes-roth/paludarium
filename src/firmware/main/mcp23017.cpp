#include "mcp23017.h"

#include <cstdint>
#include <cstdio>

#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "esp_rom_sys.h"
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
// end a good transfer at once. After a NACK or a timeout ESP-IDF waits for the
// bus with limits of its own on top: by its source up to approx. 50 ms, not
// measured.
constexpr int kTransferTimeoutMs = 20;

constexpr gpio_num_t kSda = static_cast<gpio_num_t>(pins::kI2c1Sda);
constexpr gpio_num_t kScl = static_cast<gpio_num_t>(pins::kI2c1Scl);

// FW-S05 must work after every restart. One in the middle of a transfer leaves
// the MCP23017 waiting for the rest of its clocks, and it can hold SDA Low:
// then no transfer gets through. At most nine clocks on SCL make it let go. It
// stops as soon as SDA is High: the START of the next transfer then ends the
// old one, and no further clock shifts a byte into a register.
// Not i2c_master_bus_reset(): on the ESP32-S3 it returns before its clocks are
// out, and before the first transfer their timing is not set.
void release_sda() {
  constexpr std::uint32_t kHalfClockUs = 5;  // 100 kHz
  gpio_set_level(kSda, 1);
  gpio_set_level(kScl, 1);
  gpio_config_t config = {};
  config.pin_bit_mask = (1ULL << kSda) | (1ULL << kScl);
  config.mode = GPIO_MODE_INPUT_OUTPUT_OD;
  gpio_config(&config);
  esp_rom_delay_us(kHalfClockUs);
  for (int clock = 0; clock < 9 && gpio_get_level(kSda) == 0; ++clock) {
    gpio_set_level(kScl, 0);
    esp_rom_delay_us(kHalfClockUs);
    gpio_set_level(kScl, 1);
    esp_rom_delay_us(kHalfClockUs);
  }
}

class I2cBus final : public logic::mcp23017::RegisterBus {
 public:
  bool open() {
    release_sda();

    i2c_master_bus_config_t bus_config = {};
    bus_config.i2c_port = I2C_NUM_0;
    bus_config.sda_io_num = kSda;
    bus_config.scl_io_num = kScl;
    bus_config.clk_source = I2C_CLK_SRC_DEFAULT;
    bus_config.glitch_ignore_cnt = 7;
    // The pull-ups are R18 and R19 (C02, C03).
    bus_config.flags.enable_internal_pullup = false;
    if (i2c_new_master_bus(&bus_config, &bus_) != ESP_OK) {
      bus_ = nullptr;
      return false;
    }

    i2c_device_config_t device_config = {};
    device_config.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    device_config.device_address = kAddress;
    device_config.scl_speed_hz = kClockHz;
    if (i2c_master_bus_add_device(bus_, &device_config, &device_) != ESP_OK) {
      device_ = nullptr;
      return false;
    }
    return true;
  }

  // FW-S25: free the bus and open it again. The driver of ESP-IDF lets go of
  // the pins first, then release_sda() in open() gives the nine clocks. A
  // handle that ESP-IDF refuses to delete is kept, so that the next try (the
  // next set-up of FW-S25) can delete it: false until then.
  bool reopen() {
    if (device_ != nullptr) {
      if (i2c_master_bus_rm_device(device_) != ESP_OK) return false;
      device_ = nullptr;
    }
    if (bus_ != nullptr) {
      if (i2c_del_master_bus(bus_) != ESP_OK) return false;
      bus_ = nullptr;
    }
    return open();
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
  i2c_master_bus_handle_t bus_ = nullptr;
  i2c_master_dev_handle_t device_ = nullptr;
};

class I2cBusRecovery final : public logic::mcp23017::BusRecovery {
 public:
  explicit I2cBusRecovery(I2cBus& bus) : bus_(bus) {}
  bool free_bus() override { return bus_.reopen(); }

 private:
  I2cBus& bus_;
};

I2cBus bus;
logic::mcp23017::Mcp23017 the_driver(bus);
I2cBusRecovery the_recovery(bus);

logic::ConsoleLine new_line(const char* event) {
  return logic::ConsoleLine(static_cast<std::uint64_t>(esp_timer_get_time() / 1000), "mcp23017",
                            event);
}

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

}  // namespace

bool start() { return bus.open() && the_driver.set_up(); }

logic::mcp23017::Mcp23017& driver() { return the_driver; }

logic::mcp23017::BusRecovery& bus_recovery() { return the_recovery; }

void print_set_up(bool ok, bool again) {
  logic::ConsoleLine line = new_line("set_up");
  line.add("ok", static_cast<std::int64_t>(ok));
  if (again) line.add("again", std::int64_t{1});
  print_line(line);
}

void print_reading(const logic::mcp23017::Reading& reading) {
  logic::ConsoleLine line = new_line("reading");
  line.add("ok", static_cast<std::int64_t>(reading.ok()))
      .add("bus", static_cast<std::int64_t>(reading.bus_ok))
      .add("set_up", static_cast<std::int64_t>(reading.set_up));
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
        .add("pull_up", static_cast<std::int64_t>(reading.pull_up_deviates >> pin & 1))
        .add("polarity", static_cast<std::int64_t>(reading.polarity_deviates >> pin & 1));
    print_line(deviation);
  }
}

}  // namespace mcp23017
