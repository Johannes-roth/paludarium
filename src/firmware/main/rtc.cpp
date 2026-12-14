// The second I²C bus and the DS3231 on the hardware (FW-S26, FW-S28): the
// transfers on GPIO4/5, the nine clocks on SCL, the NVS and the console
// command. What they mean is decided in logic/rtc.h (E225).
#include "rtc.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <sys/time.h>

#include "control_loop.h"
#include "day_plan.h"
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "driver/usb_serial_jtag.h"
#include "esp_rom_sys.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "logic/local_time.h"
#include "logic/rtc.h"
#include "nvs.h"
#include "nvs_flash.h"
#include "pins.h"
#include "sdkconfig.h"
#include "usb_console.h"

namespace rtc {

namespace {

namespace lr = logic::rtc;

// Connection table C07, C08: the second bus at 100 kHz.
constexpr std::uint32_t kClockHz = 100'000;
// As on the first bus (main/mcp23017.cpp): 2 ticks of 10 ms, so that a dead
// bus does not hold the caller.
constexpr int kTransferTimeoutMs = 20;
constexpr gpio_num_t kSda = static_cast<gpio_num_t>(pins::kI2c2Sda);
constexpr gpio_num_t kScl = static_cast<gpio_num_t>(pins::kI2c2Scl);

// FW-S28: where the reminder is kept.
constexpr const char* kNvsNamespace = "rtc";
constexpr const char* kNvsReminderKey = "coin_cell";
// The console command for the entry "coin cell replaced" (WA-E02, until M7).
constexpr const char* kCommand = "coin_cell_replaced";
// FW-S15: the console command that starts the full self-test (until its page
// in the component test, E143).
constexpr const char* kFullSelfTestCommand = "full_self_test";

std::uint64_t uptime_ms() {
  return static_cast<std::uint64_t>(esp_timer_get_time() / 1000);
}

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

// FW-S26: as on the first bus (FW-S25, main/mcp23017.cpp): at most nine
// clocks on SCL until the device lets go of SDA.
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

class I2cBus2 final : public lr::Transport {
 public:
  void open() {
    release_sda();
    i2c_master_bus_config_t bus_config = {};
    bus_config.i2c_port = I2C_NUM_1;
    bus_config.sda_io_num = kSda;
    bus_config.scl_io_num = kScl;
    bus_config.clk_source = I2C_CLK_SRC_DEFAULT;
    bus_config.glitch_ignore_cnt = 7;
    // The pull-ups are R73 and R74 and those of the modules (C07, C08).
    bus_config.flags.enable_internal_pullup = false;
    if (i2c_new_master_bus(&bus_config, &bus_) != ESP_OK) {
      bus_ = nullptr;
      return;
    }
    i2c_device_config_t device_config = {};
    device_config.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    device_config.device_address = lr::kDs3231Address;
    device_config.scl_speed_hz = kClockHz;
    if (i2c_master_bus_add_device(bus_, &device_config, &ds3231_) != ESP_OK) ds3231_ = nullptr;
  }

  bool read(std::uint8_t address, std::uint8_t reg, std::uint8_t* data,
            std::size_t n) override {
    i2c_master_dev_handle_t dev = device(address);
    if (dev == nullptr) return false;
    return i2c_master_transmit_receive(dev, &reg, 1, data, n, kTransferTimeoutMs) == ESP_OK;
  }

  bool write(std::uint8_t address, std::uint8_t reg, const std::uint8_t* data,
             std::size_t n) override {
    i2c_master_dev_handle_t dev = device(address);
    if (dev == nullptr || n > 16) return false;
    std::uint8_t buffer[17];
    buffer[0] = reg;
    std::memcpy(buffer + 1, data, n);
    return i2c_master_transmit(dev, buffer, n + 1, kTransferTimeoutMs) == ESP_OK;
  }

  // FW-S26: free the bus and set it up again.
  void free_and_set_up() override {
    if (ds3231_ != nullptr) i2c_master_bus_rm_device(ds3231_);
    if (bus_ != nullptr) i2c_del_master_bus(bus_);
    ds3231_ = nullptr;
    bus_ = nullptr;
    open();
  }

 private:
  i2c_master_dev_handle_t device(std::uint8_t address) const {
    return address == lr::kDs3231Address ? ds3231_ : nullptr;
  }

  i2c_master_bus_handle_t bus_ = nullptr;
  i2c_master_dev_handle_t ds3231_ = nullptr;
};

class NvsStore final : public lr::ReminderStore {
 public:
  bool ok = false;

  bool load() override {
    nvs_handle_t handle;
    if (nvs_open(kNvsNamespace, NVS_READONLY, &handle) != ESP_OK) return false;
    std::uint8_t value = 0;
    const bool found = nvs_get_u8(handle, kNvsReminderKey, &value) == ESP_OK;
    nvs_close(handle);
    return found && value != 0;
  }

  void save(bool active) override {
    nvs_handle_t handle;
    if (nvs_open(kNvsNamespace, NVS_READWRITE, &handle) != ESP_OK) {
      ok = false;
      return;
    }
    ok = nvs_set_u8(handle, kNvsReminderKey, active ? 1 : 0) == ESP_OK &&
         nvs_commit(handle) == ESP_OK;
    nvs_close(handle);
  }
};

I2cBus2 g_transport;
lr::Bus2 g_bus(g_transport);
NvsStore g_store;
lr::TimeState g_state(g_store);
// The console task and the task of net.cpp both use g_state, and later
// tasks the bus: one at a time. Static, so that it cannot fail.
StaticSemaphore_t g_lock_buffer;
SemaphoreHandle_t g_lock = nullptr;

class Locked {
 public:
  Locked() { xSemaphoreTake(g_lock, portMAX_DELAY); }
  ~Locked() { xSemaphoreGive(g_lock); }
  Locked(const Locked&) = delete;
  Locked& operator=(const Locked&) = delete;
};

// FW-S04: the valid time is this plus the time since the start (µs). Set at
// the start from the DS3231 and with every time from the network, under
// g_lock.
std::int64_t g_anchor_us = 0;
bool g_anchor = false;

void set_anchor(std::int64_t utc_us) {
  g_anchor_us = utc_us - esp_timer_get_time();
  g_anchor = true;
}

// FW-O13: the time zone of the plan, from the configuration.
logic::local_time::TimeZone g_zone;
bool g_zone_ok = false;

// "YYYY-MM-DDTHH:MM:SS", as in "rtc start".
void format_time(char (&out)[20], int year, int month, int day, int hour, int minute, int second) {
  std::snprintf(out, sizeof out, "%04d-%02d-%02dT%02d:%02d:%02d", year, month, day, hour, minute,
                second);
}

// FW-S26: one warning line per error.
void print_bus_warning(std::uint32_t errors) {
  logic::ConsoleLine line(uptime_ms(), "alarm", "raise");
  line.add("level", "warning").add("id", "i2c2_error").add("errors",
                                                            static_cast<std::int64_t>(errors));
  print_line(line);
}

void report_bus_errors() {
  if (g_bus.take_warning()) print_bus_warning(g_bus.errors());
}

void print_start(const lr::Ds3231Reading& reading, bool nvs_ok) {
  logic::ConsoleLine line(uptime_ms(), "rtc", "start");
  line.add("answered", static_cast<std::int64_t>(reading.answered));
  if (reading.answered) {
    line.add("osf", static_cast<std::int64_t>(reading.osf));
    if (reading.time_plausible) {
      char time[20];
      format_time(time, reading.time.year, reading.time.month, reading.time.day, reading.time.hour,
                  reading.time.minute, reading.time.second);
      line.add("time", time);
    } else {
      // E9: registers that hold no possible time are not written as one.
      line.add("time", "-");
    }
  }
  line.add("valid", static_cast<std::int64_t>(g_state.valid()))
      .add("reminder", static_cast<std::int64_t>(g_state.reminder_active()))
      .add("nvs", static_cast<std::int64_t>(nvs_ok));
  print_line(line);
}

void print_reminder_raised() {
  logic::ConsoleLine line(uptime_ms(), "alarm", "raise");
  line.add("level", "reminder").add("id", "coin_cell");
  print_line(line);
}

#if !defined(CONFIG_PAL_DISPLAY_TEST) && !defined(CONFIG_PAL_MCP23017_TEST)
// WA-E02 until M7: the command ends the reminder. FW-O01, FW-O03, FW-O04
// until M7 and M8: "day_start", "day_reset", "day_end" and "day_resume" are
// the signals of the day plan (day_plan.cpp). Other lines are ignored.
void console_task(void*) {
  char buffer[32];
  std::size_t length = 0;
  bool too_long = false;
  for (;;) {
    char c;
    if (usb_serial_jtag_read_bytes(&c, 1, portMAX_DELAY) != 1) continue;
    if (c != '\n' && c != '\r') {
      if (length + 1 < sizeof buffer) {
        buffer[length++] = c;
      } else {
        too_long = true;
      }
      continue;
    }
    buffer[length] = '\0';
    if (!too_long && std::strcmp(buffer, kCommand) == 0) {
      Locked locked;
      g_state.coin_cell_replaced();
      logic::ConsoleLine line(uptime_ms(), "rtc", "coin_cell_replaced");
      line.add("reminder", static_cast<std::int64_t>(g_state.reminder_active()))
          .add("nvs", static_cast<std::int64_t>(g_store.ok));
      print_line(line);
    } else if (!too_long && std::strcmp(buffer, kFullSelfTestCommand) == 0) {
      // FW-S15: the trigger of the full self-test until its page in the
      // component test. The loop starts it with its next cycle.
      control_loop::request_full_self_test();
      logic::ConsoleLine line(uptime_ms(), "fullselftest", "request");
      print_line(line);
    } else if (!too_long) {
      day_plan::command(buffer);
    }
    length = 0;
    too_long = false;
  }
}

void start_console() {
  // Reading needs the driver of the USB port (usb_console.h). Lowest
  // priority above idle, as the line of the start. Without the driver or the
  // task the command cannot be read: the line says so.
  const bool ok = usb_console::install_driver() &&
                  xTaskCreate(console_task, "rtc_console", 3072, nullptr, 1, nullptr) == pdPASS;
  logic::ConsoleLine line(uptime_ms(), "rtc", "console");
  line.add("ok", static_cast<std::int64_t>(ok));
  print_line(line);
}
#else
void start_console() {}
#endif

}  // namespace

void start() {
  g_lock = xSemaphoreCreateMutexStatic(&g_lock_buffer);
  // A full or old NVS is not erased: on a device it holds the settings.
  const bool nvs_ok = nvs_flash_init() == ESP_OK;
  g_store.ok = nvs_ok;
  g_transport.open();
  const lr::Ds3231Reading reading = lr::read_ds3231(g_bus);
  const bool raised = g_state.start(reading);
  if (g_state.valid()) {
    // Valid only with a possible time (FW-S28). The DS3231 keeps whole
    // seconds: the time is behind by less than one.
    set_anchor(logic::local_time::from_utc_fields(reading.time.year, reading.time.month,
                                                  reading.time.day, reading.time.hour,
                                                  reading.time.minute, reading.time.second) *
               1'000'000);
  }
  print_start(reading, nvs_ok && g_store.ok);
  report_bus_errors();
  if (raised) print_reminder_raised();
  // FW-O13: a time zone the logic cannot read gives no local time (E9).
  g_zone_ok = logic::local_time::parse(CONFIG_PAL_TIME_ZONE, g_zone);
  logic::ConsoleLine zone(uptime_ms(), "rtc", "zone");
  zone.add("ok", static_cast<std::int64_t>(g_zone_ok)).add("tz", CONFIG_PAL_TIME_ZONE);
  print_line(zone);
  start_console();
}

void network_time() {
  // The DS3231 keeps whole seconds: wait for the next one, then set it.
  // vTaskDelay(n) ends after n-1 to n ticks, so it waits again until the
  // second has begun. The DS3231 is then behind by less than a tick and the
  // transfer.
  timeval now = {};
  gettimeofday(&now, nullptr);
  const time_t target = now.tv_sec + 1;
  vTaskDelay(pdMS_TO_TICKS((1'000'000 - now.tv_usec) / 1000) + 1);
  gettimeofday(&now, nullptr);
  while (now.tv_sec < target) {
    vTaskDelay(1);
    gettimeofday(&now, nullptr);
  }
  const logic::local_time::UtcSeconds utc = now.tv_sec;
  const logic::local_time::LocalTime fields = logic::local_time::utc_fields(utc);
  lr::DateTime time;
  time.year = fields.year;
  time.month = fields.month;
  time.day = fields.day;
  time.hour = fields.hour;
  time.minute = fields.minute;
  time.second = fields.second;
  bool set = false;
  bool valid = false;
  bool warning = false;
  std::uint32_t errors = 0;
  {
    // The warning is taken under the lock too: later tasks use the bus.
    Locked locked;
    set = lr::take_network_time(g_bus, g_state, time);
    valid = g_state.valid();
    if (valid) {
      // The system clock has the time from the network, to the µs.
      timeval system = {};
      gettimeofday(&system, nullptr);
      set_anchor(static_cast<std::int64_t>(system.tv_sec) * 1'000'000 + system.tv_usec);
    }
    warning = g_bus.take_warning();
    errors = g_bus.errors();
  }
  char text[20];
  format_time(text, fields.year, fields.month, fields.day, fields.hour, fields.minute, fields.second);
  logic::ConsoleLine line(uptime_ms(), "rtc", "network_time");
  line.add("time", text);
  if (g_zone_ok) {
    const logic::local_time::LocalTime local = logic::local_time::to_local(g_zone, utc);
    char local_text[20];
    format_time(local_text, local.year, local.month, local.day, local.hour, local.minute,
                local.second);
    line.add("local", local_text);
  } else {
    line.add("local", "-");
  }
  line.add("set", static_cast<std::int64_t>(set)).add("valid", static_cast<std::int64_t>(valid));
  print_line(line);
  if (warning) print_bus_warning(errors);
}

void refresh_from_ds3231() {
  if (g_lock == nullptr) return;
  bool warning = false;
  std::uint32_t errors = 0;
  {
    Locked locked;
    if (!g_state.valid()) return;
    const lr::Ds3231Reading reading = lr::read_ds3231(g_bus);
    // Only a time that FW-S28 would take at the start. Otherwise the time
    // carries on from the last anchor.
    if (reading.answered && !reading.osf && reading.time_plausible) {
      set_anchor(logic::local_time::from_utc_fields(reading.time.year, reading.time.month,
                                                    reading.time.day, reading.time.hour,
                                                    reading.time.minute, reading.time.second) *
                 1'000'000);
    }
    warning = g_bus.take_warning();
    errors = g_bus.errors();
  }
  if (warning) print_bus_warning(errors);
}

bool zone(logic::local_time::TimeZone& out) {
  // Set once in start(), read only after it.
  if (!g_zone_ok) return false;
  out = g_zone;
  return true;
}

bool now_utc(std::int64_t& seconds) {
  if (g_lock == nullptr) return false;
  Locked locked;
  if (!g_state.valid() || !g_anchor) return false;
  seconds = (g_anchor_us + esp_timer_get_time()) / 1'000'000;
  return true;
}

}  // namespace rtc
