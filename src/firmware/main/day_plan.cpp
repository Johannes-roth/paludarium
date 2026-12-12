#include "day_plan.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <optional>

#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "logic/console_line.h"
#include "logic/day_plan.h"
#include "logic/local_time.h"
#include "nvs.h"
#include "rtc.h"

namespace day_plan {

namespace {

namespace ld = logic::day_plan;
namespace lt = logic::local_time;

// FW-O01: where the time of the day start is kept (UTC, whole seconds).
constexpr const char* kNamespace = "day_plan";
constexpr const char* kStartKey = "start";
// How often the task asks the plan. The control loop closes the valve at the
// end of the CO2 time by itself, this only sets when a day start is seen.
constexpr std::uint32_t kPeriodMs = 1000;

std::uint64_t uptime_us() { return static_cast<std::uint64_t>(esp_timer_get_time()); }
std::uint64_t uptime_ms() { return uptime_us() / 1000; }

void print_line(logic::ConsoleLine& line) { std::printf("%s\n", line.c_str()); }

class NvsStore final : public ld::Store {
 public:
  bool load(ld::UtcSeconds& day_start) override {
    nvs_handle_t handle;
    if (nvs_open(kNamespace, NVS_READONLY, &handle) != ESP_OK) return false;
    std::int64_t value = 0;
    const bool found = nvs_get_i64(handle, kStartKey, &value) == ESP_OK;
    nvs_close(handle);
    if (found) day_start = value;
    return found;
  }

  bool save(ld::UtcSeconds day_start) override {
    nvs_handle_t handle;
    if (nvs_open(kNamespace, NVS_READWRITE, &handle) != ESP_OK) return false;
    const bool ok = nvs_set_i64(handle, kStartKey, day_start) == ESP_OK &&
                    nvs_commit(handle) == ESP_OK;
    nvs_close(handle);
    return ok;
  }
};

// FW-O02: the end of the CO2 time as a time since the start, 0 = closed.
// Written by the task of the plan, read by the control loop in every cycle.
std::atomic<std::uint64_t> g_co2_until_us{0};
// FW-O01: a signal "Day starts" is waiting for the task.
std::atomic<bool> g_signal{false};

class LoopCo2Plan final : public logic::control_loop::Co2Plan {
 public:
  std::uint64_t co2_open_until_us() override { return g_co2_until_us.load(); }
};

LoopCo2Plan g_co2_plan;
lt::TimeZone g_zone;

const char* start_text(ld::Start start) {
  switch (start) {
    case ld::Start::kSignal: return "signal";
    case ld::Start::kFallback: return "fallback";
    case ld::Start::kStored: return "stored";
    case ld::Start::kNone: break;
  }
  return "none";
}

// "YYYY-MM-DDTHH:MM:SS".
void format(char (&out)[20], const lt::LocalTime& t) {
  std::snprintf(out, sizeof out, "%04d-%02d-%02dT%02d:%02d:%02d", t.year, t.month, t.day, t.hour,
                t.minute, t.second);
}

// FW-L09: one line per thing that happened, only on a change.
void print_events(const ld::State& st) {
  const ld::Events& ev = st.events;
  if (ev.own_clock_ended) {
    // FW-O07, E260 (3): the time became valid, the plan of the clock applies.
    logic::ConsoleLine line(uptime_ms(), "day", "own_clock_end");
    print_line(line);
  }
  if (ev.started != ld::Start::kNone) {
    logic::ConsoleLine line(uptime_ms(), "day", "start");
    line.add("by", start_text(ev.started));
    if (ev.start_utc) {
      char utc[20];
      char local[20];
      format(utc, lt::utc_fields(*ev.start_utc));
      format(local, lt::to_local(g_zone, *ev.start_utc));
      line.add("time", utc).add("local", local);
    } else {
      // FW-O07: without a valid time the day start has no time yet.
      line.add("time", "-");
    }
    print_line(line);
  }
  if (ev.saved && !ev.save_ok) {
    logic::ConsoleLine line(uptime_ms(), "day", "store");
    line.add("ok", std::int64_t{0});
    print_line(line);
  }
  if (ev.signal_ignored) {
    logic::ConsoleLine line(uptime_ms(), "day", "signal_ignored");
    print_line(line);
  }
  if (ev.light_changed) {
    logic::ConsoleLine line(uptime_ms(), "day", "light");
    line.add("on", static_cast<std::int64_t>(st.light_on));
    print_line(line);
  }
  if (ev.co2_changed) {
    logic::ConsoleLine line(uptime_ms(), "day", "co2");
    line.add("open", static_cast<std::int64_t>(st.co2_open));
    if (st.co2_open) {
      // The rest of the CO2 time in seconds.
      const std::uint64_t now = uptime_us();
      const std::uint64_t rest = st.co2_until_uptime_us > now ? st.co2_until_uptime_us - now : 0;
      line.add("for_s", static_cast<std::int64_t>(rest / 1'000'000));
    }
    print_line(line);
  }
}

void plan_task(void*) {
  NvsStore store;
  ld::DayPlan plan(g_zone, store);
  plan.start();
  for (;;) {
    ld::Now now;
    now.uptime_us = uptime_us();
    // FW-S28: the time only while it is valid, from the one source of the
    // firmware (the DS3231 at the start or the network, E255).
    std::int64_t utc = 0;
    if (rtc::now_utc(utc)) now.utc = utc;
    const ld::State st = g_signal.exchange(false) ? plan.signal(now) : plan.update(now);
    g_co2_until_us.store(st.co2_open ? st.co2_until_uptime_us : 0);
    print_events(st);
    vTaskDelay(pdMS_TO_TICKS(kPeriodMs));
  }
}

}  // namespace

void start() {
  // FW-O13: without a time zone there is no local time and no plan (E9): the
  // CO2 valve stays closed.
  bool ok = rtc::zone(g_zone);
  // Above the console and the time store (1), below the loop. The stack
  // includes the NVS.
  ok = ok && xTaskCreate(plan_task, "day_plan", 4096, nullptr, 2, nullptr) == pdPASS;
  logic::ConsoleLine line(uptime_ms(), "day", "plan");
  line.add("ok", static_cast<std::int64_t>(ok));
  print_line(line);
}

void signal() {
  g_signal.store(true);
  logic::ConsoleLine line(uptime_ms(), "day", "signal");
  print_line(line);
}

logic::control_loop::Co2Plan& co2_plan() { return g_co2_plan; }

}  // namespace day_plan
