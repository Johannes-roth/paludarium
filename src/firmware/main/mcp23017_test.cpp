#include "mcp23017_test.h"

#include "sdkconfig.h"

#ifdef CONFIG_PAL_MCP23017_TEST

#include <cstdint>
#include <cstdio>

#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "mcp23017.h"
#include "pins.h"

namespace mcp23017_test {

namespace {

constexpr std::uint32_t kPauseMs = 2000;
constexpr std::uint32_t kReadingMs = 500;
constexpr int kReadingsPerPhase = 6;

void print_event(const char* event, const char* key, std::int64_t value) {
  logic::ConsoleLine line(static_cast<std::uint64_t>(esp_timer_get_time() / 1000), "mcptest",
                          event);
  line.add(key, value);
  std::printf("%s\n", line.c_str());
}

// 3 s of readings, as the control loop will do them.
void read_for_a_while() {
  for (int i = 0; i < kReadingsPerPhase; ++i) {
    vTaskDelay(pdMS_TO_TICKS(kReadingMs));
    mcp23017::print_reading(mcp23017::driver().read_and_compare());
  }
}

}  // namespace

void pause_after_set_up() { vTaskDelay(pdMS_TO_TICKS(kPauseMs)); }

void run() {
  read_for_a_while();
  const bool ok = mcp23017::driver().write_outputs(1u << pins::mcp::kCo2Valve);
  print_event("co2_valve_on", "ok", static_cast<std::int64_t>(ok));
  read_for_a_while();
  // The output stays High: switching it off is the job of the next start.
  print_event("restart", "co2_valve", static_cast<std::int64_t>(ok));
  std::fflush(stdout);
  vTaskDelay(pdMS_TO_TICKS(100));
  esp_restart();
}

}  // namespace mcp23017_test

#else  // CONFIG_PAL_MCP23017_TEST

namespace mcp23017_test {
void pause_after_set_up() {}
void run() {}
}  // namespace mcp23017_test

#endif  // CONFIG_PAL_MCP23017_TEST
