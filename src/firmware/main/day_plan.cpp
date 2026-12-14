#include "day_plan.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <optional>

#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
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
// E261: the last reset or "Day ends", as one blob (ld::encode_end()), so
// that its kind and time are always written together.
constexpr const char* kEndKey = "end";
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

  bool load_end(ld::DayEnd& end) override {
    nvs_handle_t handle;
    if (nvs_open(kNamespace, NVS_READONLY, &handle) != ESP_OK) return false;
    std::uint8_t data[ld::kDayEndBytes + 1];
    std::size_t length = sizeof data;
    const bool found = nvs_get_blob(handle, kEndKey, data, &length) == ESP_OK;
    nvs_close(handle);
    // E9: decode_end() takes only the right length and a known kind.
    return found && ld::decode_end(data, length, end);
  }

  bool save_end(const ld::DayEnd& end) override {
    nvs_handle_t handle;
    if (nvs_open(kNamespace, NVS_READWRITE, &handle) != ESP_OK) return false;
    const auto data = ld::encode_end(end);
    const bool ok = nvs_set_blob(handle, kEndKey, data.data(), data.size()) == ESP_OK &&
                    nvs_commit(handle) == ESP_OK;
    nvs_close(handle);
    return ok;
  }

  bool clear_end() override {
    nvs_handle_t handle;
    if (nvs_open(kNamespace, NVS_READWRITE, &handle) != ESP_OK) return false;
    const esp_err_t err = nvs_erase_key(handle, kEndKey);
    const bool ok = (err == ESP_OK || err == ESP_ERR_NVS_NOT_FOUND) && nvs_commit(handle) == ESP_OK;
    nvs_close(handle);
    return ok;
  }
};

// FW-O02: the end of the CO2 time as a time since the start, 0 = closed.
// Written by the task of the plan, read by the control loop in every cycle.
std::atomic<std::uint64_t> g_co2_until_us{0};
// The commands for the task, in their order (FW-O01, FW-O03, FW-O04).
enum class Command : std::uint8_t { kStart, kReset, kDayEnds, kResume };
// Created in start(), read by the console task: atomic.
std::atomic<QueueHandle_t> g_commands{nullptr};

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

const char* end_text(ld::End end) {
  switch (end) {
    case ld::End::kReset: return "reset";
    case ld::End::kDayEnds: return "day_ends";
    case ld::End::kNone: break;
  }
  return "none";
}

// "YYYY-MM-DDTHH:MM:SS".
void format(char (&out)[20], const lt::LocalTime& t) {
  std::snprintf(out, sizeof out, "%04d-%02d-%02dT%02d:%02d:%02d", t.year, t.month, t.day, t.hour,
                t.minute, t.second);
}

// `time` and `local` of an instant, or `time=-` without a valid time.
void add_time(logic::ConsoleLine& line, const std::optional<ld::UtcSeconds>& utc_time) {
  if (utc_time) {
    char utc[20];
    char local[20];
    format(utc, lt::utc_fields(*utc_time));
    format(local, lt::to_local(g_zone, *utc_time));
    line.add("time", utc).add("local", local);
  } else {
    line.add("time", "-");
  }
}

void print_simple(const char* event) {
  logic::ConsoleLine line(uptime_ms(), "day", event);
  print_line(line);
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
    // FW-O07: without a valid time the day start has no time (time=-).
    add_time(line, ev.start_utc);
    print_line(line);
  }
  if (ev.ended != ld::End::kNone) {
    // FW-O03, FW-O04: a reset or "Day ends", or the stored one after a
    // restart (E261).
    logic::ConsoleLine line(uptime_ms(), "day", "end");
    line.add("kind", end_text(ev.ended)).add("stored", static_cast<std::int64_t>(ev.end_stored));
    add_time(line, ev.end_utc);
    print_line(line);
  }
  if (ev.resumed) print_simple("resume");
  if (ev.saved && !ev.save_ok) {
    logic::ConsoleLine line(uptime_ms(), "day", "store");
    line.add("ok", std::int64_t{0});
    print_line(line);
  }
  if (ev.signal_ignored) print_simple("signal_ignored");
  if (ev.reset_ignored) print_simple("reset_ignored");
  if (ev.day_ends_ignored) print_simple("end_ignored");
  if (ev.resume_ignored) print_simple("resume_ignored");
  if (ev.quiet_changed) {
    logic::ConsoleLine line(uptime_ms(), "day", "quiet");
    line.add("on", static_cast<std::int64_t>(st.quiet));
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

void plan_task(void* arg) {
  auto queue = static_cast<QueueHandle_t>(arg);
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
    ld::State st;
    Command cmd;
    if (xQueueReceive(queue, &cmd, 0) == pdTRUE) {
      switch (cmd) {
        case Command::kStart: st = plan.signal(now); break;
        case Command::kReset: st = plan.reset(now); break;
        case Command::kDayEnds: st = plan.day_ends(now); break;
        case Command::kResume: st = plan.resume(now); break;
      }
    } else {
      st = plan.update(now);
    }
    g_co2_until_us.store(st.co2_open ? st.co2_until_uptime_us : 0);
    print_events(st);
    // A further command is taken at once, the next update after 1 s.
    if (uxQueueMessagesWaiting(queue) == 0) vTaskDelay(pdMS_TO_TICKS(kPeriodMs));
  }
}

}  // namespace

void start() {
  // FW-O13: without a time zone there is no local time and no plan (E9): the
  // CO2 valve stays closed.
  bool ok = rtc::zone(g_zone);
  // The commands of the console wait here for the task (a few at most).
  // The console sees the queue only once the task that empties it runs.
  QueueHandle_t queue = ok ? xQueueCreate(4, sizeof(Command)) : nullptr;
  ok = ok && queue != nullptr;
  // Above the console and the time store (1), below the loop. The stack
  // includes the NVS.
  ok = ok && xTaskCreate(plan_task, "day_plan", 4096, queue, 2, nullptr) == pdPASS;
  if (ok) g_commands.store(queue);
  logic::ConsoleLine line(uptime_ms(), "day", "plan");
  line.add("ok", static_cast<std::int64_t>(ok));
  print_line(line);
}

bool command(const char* text) {
  Command cmd;
  const char* event;
  if (std::strcmp(text, kCommand) == 0) {
    cmd = Command::kStart;
    event = "signal";
  } else if (std::strcmp(text, kResetCommand) == 0) {
    cmd = Command::kReset;
    event = "reset_signal";
  } else if (std::strcmp(text, kDayEndsCommand) == 0) {
    cmd = Command::kDayEnds;
    event = "end_signal";
  } else if (std::strcmp(text, kResumeCommand) == 0) {
    cmd = Command::kResume;
    event = "resume_signal";
  } else {
    return false;
  }
  // Without the task (no plan) or with the queue full the command is lost:
  // `queued=0` says so.
  QueueHandle_t queue = g_commands.load();
  const bool queued = queue != nullptr && xQueueSend(queue, &cmd, 0) == pdTRUE;
  logic::ConsoleLine line(uptime_ms(), "day", event);
  line.add("queued", static_cast<std::int64_t>(queued));
  print_line(line);
  return true;
}

logic::control_loop::Co2Plan& co2_plan() { return g_co2_plan; }

}  // namespace day_plan
