#include "hardware_test.h"

#include "sdkconfig.h"

#ifdef CONFIG_PAL_HARDWARE_TEST

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>

#include "esp_timer.h"
#include "logic/console_line.h"

namespace hardware_test {

namespace {

// Written by the console task, read by the control loop in every cycle.
std::atomic<bool> g_co2_open{false};

class CommandedCo2 final : public logic::control_loop::Co2Plan {
 public:
  std::uint64_t co2_open_until_us() override { return g_co2_open.load() ? UINT64_MAX : 0; }
};

CommandedCo2 g_co2_plan;

}  // namespace

void command(const char* line) {
  const bool open = std::strcmp(line, "co2_test open") == 0;
  if (!open && std::strcmp(line, "co2_test closed") != 0) return;
  g_co2_open.store(open);
  logic::ConsoleLine out(static_cast<std::uint64_t>(esp_timer_get_time() / 1000), "hwtest", "co2");
  out.add("open", static_cast<std::int64_t>(open));
  std::printf("%s\n", out.c_str());
}

logic::control_loop::Co2Plan& co2_plan() { return g_co2_plan; }

}  // namespace hardware_test

#endif  // CONFIG_PAL_HARDWARE_TEST
