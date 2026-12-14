#include "control_loop.h"

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <string_view>

#include "driver/rmt_encoder.h"
#include "driver/rmt_tx.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "day_plan.h"
#include "freertos/task.h"
#include "locks.h"
#include "logic/co2_feedback.h"
#include "logic/locks.h"
#include "logic/console_line.h"
#include "logic/control_loop.h"
#include "logic/main_switch.h"
#include "logic/mcp23017_supervisor.h"
#include "main_switch.h"
#include "mcp23017.h"
#include "pins.h"
#include "restart_note.h"
#include "sdkconfig.h"
#include "update.h"

namespace control_loop {

namespace {

using logic::control_loop::kHeartbeatPulseUs;

#ifdef CONFIG_PAL_UPDATE_TEST_PULSE_1MS
// FW-S23, breadboard only (README "Update tests"): pulses of 1 ms, which the
// watchdog does not count (WD-01).
constexpr std::uint32_t kPulseUs = 1'000;
#else
constexpr std::uint32_t kPulseUs = kHeartbeatPulseUs;
#endif

class EspClock final : public logic::control_loop::Clock {
 public:
  std::uint64_t now_us() override { return static_cast<std::uint64_t>(esp_timer_get_time()); }
};

// FW-S06: the RMT peripheral shapes the pulse, the loop cycle starts it. Each
// call sends exactly one pulse, no loop and no timer, so without a cycle there
// is none. The hardware holds its length also while the flash stalls the CPUs
// (FW-S08): a pulse timed by the CPU would grow longer then, and WD-01 counts
// none longer than 20 ms. Idle and at the end the line is Low.
//
// Issue #389: a pulse must never wait in the driver and go out later than the
// cycle that started it, or it could come closer than 100 ms to the next one
// (WD-01), the row breaks (WD-04) and the watchdog intervenes for nothing.
// ESP-IDF queues a pulse while the interrupt of the previous one has not run
// yet, and still returns ESP_OK. So the queue holds one transaction only: while
// the previous one is not taken back by its interrupt, rmt_transmit() finds no
// free one, sends nothing and returns an error, and the cycle counts no
// heartbeat (pulse_failed). And open() runs in the task of the loop, pinned to
// the second core, so that the interrupt of the channel runs on the same core
// as rmt_transmit() and the two never overlap: on two cores the interrupt
// that ends one pulse (rmt_isr_handle_tx_done) could run in the few µs while
// rmt_transmit() queues the next, and leave that one in the driver with
// ESP_OK, never sent (rmt_tx.c, ESP-IDF v6.0.2). The core is not chosen
// because of the flash: the interrupt is not in IRAM
// (CONFIG_RMT_TX_ISR_CACHE_SAFE is off), and while the flash is written ESP-IDF
// holds off such interrupts on both cores alike (cache_utils.c).
class RmtHeartbeat final : public logic::control_loop::HeartbeatPin {
 public:
  bool open() {
    rmt_tx_channel_config_t channel_config = {};
    channel_config.gpio_num = static_cast<gpio_num_t>(pins::kWatchdogHeartbeat);
    channel_config.clk_src = RMT_CLK_SRC_DEFAULT;
    channel_config.resolution_hz = kTicksPerSecond;
    channel_config.mem_block_symbols = 48;  // the least one channel has
    channel_config.trans_queue_depth = 1;  // #389: nothing waits in a queue
    if (rmt_new_tx_channel(&channel_config, &channel_) != ESP_OK) return false;
    rmt_copy_encoder_config_t encoder_config = {};
    if (rmt_new_copy_encoder(&encoder_config, &encoder_) != ESP_OK) return false;
    if (rmt_enable(channel_) != ESP_OK) return false;
    open_ = true;
    return true;
  }

  bool send_pulse() override {
    if (!open_) return false;
    rmt_transmit_config_t transmit_config = {};
    transmit_config.loop_count = 0;              // once
    transmit_config.flags.eot_level = 0;         // Low after the pulse
    transmit_config.flags.queue_nonblocking = 1;  // never holds up the cycle
    // ESP_ERR_INVALID_STATE (no free transaction, #389) or another error: no
    // pulse was sent.
    return rmt_transmit(channel_, encoder_, &pulse_, sizeof(pulse_), &transmit_config) == ESP_OK;
  }

 private:
  static constexpr std::uint32_t kTicksPerSecond = 1'000'000;  // 1 tick = 1 µs
  static_assert(kPulseUs < (1u << 15), "the length must fit into one RMT symbol");
  // High for the pulse, then Low (one tick, the end level holds it). In RAM,
  // not in the flash: RMT reads it while the flash may be busy.
  rmt_symbol_word_t pulse_ = {{static_cast<std::uint16_t>(kPulseUs), 1, 1, 0}};
  rmt_channel_handle_t channel_ = nullptr;
  rmt_encoder_handle_t encoder_ = nullptr;
  bool open_ = false;
};

// FW-S25: what goes off at once when an error is confirmed.
class EspShutdown final : public logic::mcp23017::Shutdown {
 public:
  void main_switch_off() override { main_switch::off(); }
  // ATO and fertilizer do not run yet (they come with their issues): their
  // pumps at GPB4 and GPB5 stay off with every other load.
  void ato_and_fertilizer_off() override {}
};

// FW-S13, FW-S14: GPIO15, driven only by the task of the loop.
class EspEnablePin final : public logic::control_loop::EnablePin {
 public:
  void set(bool on) override { main_switch::set(on); }
};

EspClock the_clock;
EspEnablePin the_enable_pin;
RmtHeartbeat the_heartbeat;
EspShutdown the_shutdown;

std::uint64_t uptime_ms() { return the_clock.now_us() / 1000; }

void print_heartbeat(std::string_view event, const char* reason = nullptr) {
  logic::ConsoleLine line(uptime_ms(), "heartbeat", event);
  if (reason != nullptr) line.add("reason", reason);
  // The least free stack of this task so far, in bytes (ESP-IDF counts the
  // stack in bytes). At "resume" it includes the lines printed at "stop".
  line.add("stack_free_bytes", static_cast<std::int64_t>(uxTaskGetStackHighWaterMark(nullptr)));
  std::printf("%s\n", line.c_str());
}

const char* reason_text(const logic::control_loop::Cycle& cycle) {
  using logic::control_loop::Incomplete;
  switch (cycle.incomplete) {
    case Incomplete::kMcp23017Reset: return "mcp23017_reset";
    case Incomplete::kNo: break;
  }
  return "pulse";
}

const char* cause_text(logic::mcp23017::Cause cause) {
  using logic::mcp23017::Cause;
  switch (cause) {
    case Cause::kConnection: return "connection";
    case Cause::kOutput: return "output";
    case Cause::kConfiguration: return "configuration";
    case Cause::kNone: break;
  }
  return "none";
}

void print_mcp23017(std::string_view event, const char* key, std::int64_t value) {
  logic::ConsoleLine line(uptime_ms(), "mcp23017", event);
  line.add(key, value);
  std::printf("%s\n", line.c_str());
}

// FW-S25: one line for each thing that happened in this cycle, in the order
// it happened. Only on an error: a good cycle writes nothing.
void print_mcp23017_step(const logic::mcp23017::Step& step) {
  const bool confirmed = step.confirmed != logic::mcp23017::Cause::kNone;
  if (step.repeated) print_mcp23017("repeat", "ok", !confirmed);
  if (confirmed) {
    logic::ConsoleLine line(uptime_ms(), "alarm", "raise");
    line.add("level", "alarm").add("id", "mcp23017").add("cause", cause_text(step.confirmed));
    std::printf("%s\n", line.c_str());
    mcp23017::print_reading(step.confirmed_reading);
  }
  if (step.set_up_again) mcp23017::print_set_up(step.set_up_again_ok, true);
  if (step.alarm_ended) {
    logic::ConsoleLine line(uptime_ms(), "alarm", "end");
    line.add("id", "mcp23017");
    std::printf("%s\n", line.c_str());
  }
  if (step.reset_requested) print_mcp23017("reset", "note", step.note_written);
  if (step.left_the_loop) print_mcp23017("out_of_loop", "retry_s",
                                        logic::mcp23017::kRetryOutOfLoopUs / 1'000'000);
}

void print_alarm(const char* level, const char* id, int step = 0) {
  logic::ConsoleLine line(uptime_ms(), "alarm", "raise");
  line.add("level", level).add("id", id);
  if (step != 0) line.add("step", static_cast<std::int64_t>(step));
  std::printf("%s\n", line.c_str());
}

// FW-S13, FW-S14, E249: one line for each thing the main switch did in this
// cycle. Only on a change: a quiet cycle writes nothing.
void print_main_switch(const logic::control_loop::Cycle& cycle, bool& enable_before) {
  using logic::main_switch::step_bit;
  const logic::main_switch::Events& ev = cycle.main_switch;
  if (ev.enables_without_heartbeats) {
    print_alarm("warning", "watchdog_enables_without_heartbeats");
  }
  for (int step = 1; step <= 5; ++step) {
    const char* result = nullptr;
    if (ev.passed & step_bit(step)) result = "passed";
    if (ev.failed & step_bit(step)) result = "failed";
    if (ev.skipped & step_bit(step)) result = "skipped";
    if (result == nullptr) continue;
    logic::ConsoleLine line(uptime_ms(), "selftest", "step");
    line.add("n", static_cast<std::int64_t>(step)).add("result", result);
    std::printf("%s\n", line.c_str());
    if (ev.failed & step_bit(step)) {
      // E110, E197: step 4 (the main switch does not turn on) is an alarm,
      // the others a warning.
      if (step == 4) {
        print_alarm("alarm", "main_switch_does_not_turn_on");
      } else {
        print_alarm("warning", "main_switch_self_test", step);
      }
    }
  }
  if (ev.incomplete) {
    logic::ConsoleLine line(uptime_ms(), "selftest", "incomplete");
    std::printf("%s\n", line.c_str());
  }
  if (ev.done) {
    logic::ConsoleLine line(uptime_ms(), "selftest", "done");
    std::printf("%s\n", line.c_str());
  }
  if (cycle.enable != enable_before) {
    logic::ConsoleLine line(uptime_ms(), "main_switch", "enable");
    line.add("on", static_cast<std::int64_t>(cycle.enable));
    std::printf("%s\n", line.c_str());
    enable_before = cycle.enable;
  }
  if (ev.turned_on || ev.turned_off) {
    logic::ConsoleLine line(uptime_ms(), "main_switch", ev.turned_on ? "on" : "off");
    std::printf("%s\n", line.c_str());
  }
}

// Not used in the display test, which has no CO2 valve.
[[maybe_unused]] void print_lock(std::string_view event, const char* key, std::int64_t value, const char* key2,
                std::int64_t value2) {
  logic::ConsoleLine line(uptime_ms(), "lock", event);
  line.add(key, value).add(key2, value2);
  std::printf("%s\n", line.c_str());
}

// FW-S29, FW-S57: the warning or alarm of the feedback, and the locks set in
// this cycle. Only on a change.
[[maybe_unused]] void print_co2_feedback(const logic::control_loop::Cycle& cycle, std::uint16_t lock_bits) {
  const logic::co2_feedback::Events& ev = cycle.co2_feedback;
  if (ev.unpowered) print_alarm("warning", "co2_unpowered");
  if (ev.energized) {
    logic::ConsoleLine line(uptime_ms(), "alarm", "raise");
    line.add("level", "alarm").add("id", "co2_energized");
    // E110: within the CO2 time the main switch goes off only at its end.
    line.add("main_switch", ev.waits_for_co2_end ? "co2_end" : "now");
    std::printf("%s\n", line.c_str());
  }
  if (ev.main_switch_locked && !ev.energized) {
    // E110: at the end of the CO2 time, after the alarm above.
    logic::ConsoleLine line(uptime_ms(), "co2", "main_switch_off");
    std::printf("%s\n", line.c_str());
  }
  if (cycle.locks_saved) {
    print_lock("set", "bits", lock_bits, "ok", static_cast<std::int64_t>(*cycle.locks_saved));
  }
}

// Waits until `until_us`, never shorter: the logic sends no heartbeat in a
// cycle that comes too early. vTaskDelay(n) can end up to one tick before n
// ticks, so it checks again.
void wait_until(std::uint64_t until_us) {
  constexpr std::uint64_t kTickUs = static_cast<std::uint64_t>(portTICK_PERIOD_MS) * 1000;
  for (std::uint64_t now = the_clock.now_us(); now < until_us; now = the_clock.now_us()) {
    const std::uint64_t ticks = (until_us - now + kTickUs - 1) / kTickUs;
    vTaskDelay(static_cast<TickType_t>(ticks));
  }
}

void print_failed(std::string_view event) {
  logic::ConsoleLine line(uptime_ms(), "heartbeat", event);
  line.add("ok", std::int64_t{0});
  std::printf("%s\n", line.c_str());
}

// FW-S06, FW-S08: nothing in this task waits for Wi-Fi, the flash or the
// matrix. The console lines come only when the state changes, so that they do
// not hold up the cycles.
// FW-S07: set by the task of the loop with the first heartbeat.
std::atomic<bool> first_heartbeat{false};

// FW-S25: the note of a reset that FW-S25 asked for was there at this start
// (main.cpp reads it). Set before the task is created, read only by it.
bool started_after_restart = false;
// E249: the reset reason of this start is power-on. Set like the one above.
bool started_after_power_on = false;

void loop_task(void*) {
  // #389: here, on the core of the loop. Without the output there is no
  // heartbeat, and the watchdog never enables (WD-04): the safe side. The
  // loop runs all the same and keeps the outputs off.
  if (!the_heartbeat.open()) print_failed("open");
  const bool after_restart = started_after_restart;
  if (after_restart) print_mcp23017("restart_note", "found", 1);
  logic::mcp23017::Supervisor supervisor(mcp23017::driver(), mcp23017::bus_recovery(),
                                         the_shutdown, restart_note::note(), after_restart);
  logic::control_loop::ControlLoop loop(mcp23017::driver(), supervisor, the_clock,
                                        the_heartbeat);
  // FW-S13, FW-S14, FW-S17: the self-test at the start, then GPIO15 on.
  // Not in the display test, which drives no main switch (README).
#ifndef CONFIG_PAL_DISPLAY_TEST
  logic::main_switch::MainSwitch main_switch(started_after_power_on);
  loop.attach_main_switch(main_switch, the_enable_pin);
  // FW-S57: the stored locks hold from the first cycle on.
  logic::locks::Locks lock_state(locks::store());
  const std::uint16_t found = lock_state.start();
  if (found != 0) {
    logic::ConsoleLine line(uptime_ms(), "lock", "found");
    line.add("bits", static_cast<std::int64_t>(found));
    std::printf("%s\n", line.c_str());
  }
  // FW-O02: the CO2 valve within the CO2 time of the day plan, FW-S29 its
  // feedback in every cycle.
  loop.attach_co2(day_plan::co2_plan(), lock_state);
#endif
  bool enable_before = false;
  bool co2_before = false;
  bool any_heartbeat = false;
  bool stopped = false;
  for (;;) {
    wait_until(loop.next_cycle_us());
#ifndef CONFIG_PAL_DISPLAY_TEST
    // FW-S57: "Re-enable" from the console, in this task, between two
    // cycles.
    if (locks::take_reenable()) {
      const logic::locks::Reenabled r = lock_state.reenable();
      print_lock("reenable", "lifted", r.lifted, "ok", static_cast<std::int64_t>(r.save_ok));
    }
#endif
    const logic::control_loop::Cycle cycle = loop.run_cycle();
    print_mcp23017_step(cycle.mcp);
    if (cycle.write_failed) print_mcp23017_step(cycle.after_write);
#ifndef CONFIG_PAL_DISPLAY_TEST
    print_co2_feedback(cycle, lock_state.bits());
#endif
    print_main_switch(cycle, enable_before);
    // FW-O02, FW-S14: the output of the CO2 valve, only on a change.
    if (cycle.co2_open != co2_before) {
      logic::ConsoleLine line(uptime_ms(), "co2", "valve");
      line.add("open", static_cast<std::int64_t>(cycle.co2_open));
      std::printf("%s\n", line.c_str());
      co2_before = cycle.co2_open;
    }
    // FW-S23: after an update, whether the new firmware may mark itself.
    update::after_cycle(cycle);
    if (cycle.heartbeat) {
      if (!any_heartbeat) {
        first_heartbeat.store(true);
        print_heartbeat("first");
      }
      else if (stopped) print_heartbeat("resume");
      any_heartbeat = true;
      stopped = false;
    } else if (!stopped && (cycle.incomplete != logic::control_loop::Incomplete::kNo ||
                            cycle.pulse_failed)) {
      print_heartbeat("stop", reason_text(cycle));
      stopped = true;
    }
  }
}

}  // namespace

bool first_heartbeat_sent() { return first_heartbeat.load(); }

void start(bool after_restart, bool after_power_on) {
  started_after_restart = after_restart;
  started_after_power_on = after_power_on;
  // Without the task there is no heartbeat, and the watchdog never enables
  // (WD-04): the safe side.
  // FW-S06, FW-S08: on the second core, above every task of the firmware and
  // of lwIP (18), below the timer (22) and Wi-Fi (23) tasks of ESP-IDF, which
  // run on the first core.
  constexpr UBaseType_t kPriority = configMAX_PRIORITIES - 5;
  // The stack: 4096 bytes for the loop, plus room for the NVS: the note of
  // FW-S25 (restart_note) is written in this task, only on a fault.
  constexpr std::uint32_t kStackBytes = 6144;
  if (xTaskCreatePinnedToCore(loop_task, "control_loop", kStackBytes, nullptr,
                              kPriority, nullptr, 1) != pdPASS) {
    print_failed("task");
  }
}

}  // namespace control_loop
