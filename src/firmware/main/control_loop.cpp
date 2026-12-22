#include "control_loop.h"

#include <array>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <optional>
#include <string_view>

#include "driver/rmt_encoder.h"
#include "driver/rmt_tx.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "day_plan.h"
#include "hardware_test.h"
#include "freertos/task.h"
#include "full_self_test_note.h"
#include "logic/console_line.h"
#include "logic/control_loop.h"
#include "logic/main_switch.h"
#include "logic/mcp23017_supervisor.h"
#include "logic/locks.h"
#include "logic/re_enable.h"
#include "lock_store.h"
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
    case Incomplete::kFullSelfTest: return "full_self_test";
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

// E142: the log entry "Self-test incomplete".
void print_selftest_incomplete() {
  logic::ConsoleLine line(uptime_ms(), "selftest", "incomplete");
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
  if (ev.incomplete) print_selftest_incomplete();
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
  // FW-S10: the notice of an intervention without a restart.
  if (ev.intervention) {
    logic::ConsoleLine line(uptime_ms(), "watchdog", "intervention");
    std::printf("%s\n", line.c_str());
  }
  // FW-S11: the alarm "Watchdog does not enable", with the page of E269.
  if (ev.no_enable_raised) print_alarm("alarm", "watchdog_does_not_enable");
  if (ev.no_enable_ended) {
    logic::ConsoleLine line(uptime_ms(), "alarm", "end");
    line.add("id", "watchdog_does_not_enable");
    std::printf("%s\n", line.c_str());
  }
}

const char* result_text(logic::full_self_test::Result result) {
  using logic::full_self_test::Result;
  switch (result) {
    case Result::kNotEnabled: return "not_enabled";
    case Result::kEnabled: return "enabled";
    case Result::kNotRead: return "not_read";
    case Result::kNone: break;
  }
  return "-";
}

// FW-S15, E250: one line for each thing the full self-test did in this
// cycle. Only on a change.
void print_full_self_test(const logic::full_self_test::Step& s) {
  if (s.started || s.start_failed) {
    logic::ConsoleLine line(uptime_ms(), "fullselftest", "start");
    line.add("ok", static_cast<std::int64_t>(s.started));
    std::printf("%s\n", line.c_str());
  }
  if (s.read) {
    logic::ConsoleLine line(uptime_ms(), "fullselftest", "read");
    line.add("result", result_text(s.result))
        .add("note", static_cast<std::int64_t>(s.result_written));
    std::printf("%s\n", line.c_str());
  }
  if (s.gave_up) {
    logic::ConsoleLine line(uptime_ms(), "fullselftest", "give_up");
    line.add("result", result_text(s.result))
        .add("note_deleted", static_cast<std::int64_t>(s.note_deleted));
    std::printf("%s\n", line.c_str());
    // FW-S15: the reset via Q4 did not come within approx. 45 s.
    print_alarm("warning", "watchdog_cannot_restart_esp32");
    if (s.enables_without_heartbeats) print_alarm("warning", "watchdog_enables_without_heartbeats");
    if (s.incomplete) print_selftest_incomplete();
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
// FW-S15: the note of the full self-test at this start. Set like the ones
// above.
std::optional<logic::full_self_test::Result> started_full_test;
bool started_full_test_note_deleted = false;
// FW-S15: the trigger, set by the console task, taken by the loop.
std::atomic<bool> full_test_requested{false};
// E269: a short press of the encoder, set by the encoder task, taken by the
// loop, which checks the page itself (it may have gone in between).
std::atomic<bool> encoder_pressed{false};
// E269: the page with "Re-enable" (logic::re_enable::Page), set by the loop
// after every cycle, read by the task of the page (re_enable_page.cpp).
std::atomic<std::uint8_t> page{0};

const char* element_text(logic::locks::Element e) {
  switch (e) {
    case logic::locks::Element::kMainSwitch: return "main_switch";
    case logic::locks::Element::kCo2Valve: return "co2_valve";
  }
  return "-";
}

// FW-S19, FW-S57: the alarm of a lock names its element. The name is
// provisional until the alarm catalog (#212).
void print_lock_alarm(std::string_view event, logic::locks::Element e) {
  logic::ConsoleLine line(uptime_ms(), "alarm", event);
  if (event == "raise") line.add("level", "alarm");
  line.add("id", "failed_starts").add("element", element_text(e));
  std::printf("%s\n", line.c_str());
}

// FW-S29, E267: the alarm "CO2 energized", once for both locks it sets.
void print_co2_energized(std::string_view event) {
  logic::ConsoleLine line(uptime_ms(), "alarm", event);
  if (event == "raise") line.add("level", "alarm");
  line.add("id", "co2_energized");
  std::printf("%s\n", line.c_str());
}

// FW-S57: the alarm of every cause in `causes` (by Element), at the start
// or at the lift.
void print_lock_alarms(std::string_view event,
                       const std::array<std::uint8_t, logic::locks::kElementCount>& causes) {
  using logic::locks::Element;
  for (const auto e : {Element::kMainSwitch, Element::kCo2Valve}) {
    if ((causes[static_cast<std::size_t>(e)] & logic::locks::kFailedStarts) != 0) {
      print_lock_alarm(event, e);
    }
  }
  if (((causes[0] | causes[1]) & logic::locks::kCo2Energized) != 0) print_co2_energized(event);
}

// FW-S29: the check of the feedback of the CO2 switch, only when it did
// something.
void print_co2_feedback(const logic::control_loop::Cycle& cycle) {
  const auto& ev = cycle.co2_feedback;
  if (ev.unpowered_raised) print_alarm("warning", "co2_unpowered");
  if (ev.unpowered_ended) {
    logic::ConsoleLine line(uptime_ms(), "alarm", "end");
    line.add("id", "co2_unpowered");
    std::printf("%s\n", line.c_str());
  }
  if (ev.energized) {
    print_co2_energized("raise");
    logic::ConsoleLine line(uptime_ms(), "locks", "lock");
    line.add("cause", "co2_energized")
        .add("stored", static_cast<std::int64_t>(cycle.co2_energized_stored));
    std::printf("%s\n", line.c_str());
  }
}

// FW-S19, FW-S57, E268 (4): what the start found in the store, and the
// alarm of every lock that stands.
void print_locks_start(const logic::locks::Start& st, const logic::locks::Locks& locks) {
  if (st.unreadable) {
    logic::ConsoleLine line(uptime_ms(), "locks", "read");
    line.add("ok", std::int64_t{0});
    std::printf("%s\n", line.c_str());
  }
  if (st.failed_start) {
    logic::ConsoleLine line(uptime_ms(), "locks", "failed_start");
    line.add("element", element_text(*st.failed_start))
        .add("count", static_cast<std::int64_t>(st.failed_count))
        .add("stored", static_cast<std::int64_t>(!st.write_failed));
    std::printf("%s\n", line.c_str());
  }
  print_lock_alarms("raise", {locks.causes(logic::locks::Element::kMainSwitch),
                              locks.causes(logic::locks::Element::kCo2Valve)});
}

// FW-S19: the notes of the first switch-ons, only when one is written or
// deleted.
void print_locks_cycle(const logic::locks::Cycle& ev) {
  if (ev.note_written) {
    logic::ConsoleLine line(uptime_ms(), "locks", "note");
    line.add("element", element_text(*ev.note_written))
        .add("ok", static_cast<std::int64_t>(ev.note_written_ok));
    std::printf("%s\n", line.c_str());
  }
  if (ev.note_deleted) {
    logic::ConsoleLine line(uptime_ms(), "locks", "note_deleted");
    line.add("element", element_text(*ev.note_deleted))
        .add("ok", static_cast<std::int64_t>(ev.note_deleted_ok));
    std::printf("%s\n", line.c_str());
  }
}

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
  // FW-S15: after the reset of the full self-test the start runs the full
  // test, with the result of its note (E249, E250).
  const std::optional<logic::full_self_test::Result> full_test = started_full_test;
  if (full_test) {
    logic::ConsoleLine line(uptime_ms(), "fullselftest", "note");
    line.add("result", result_text(*full_test))
        .add("deleted", static_cast<std::int64_t>(started_full_test_note_deleted));
    std::printf("%s\n", line.c_str());
  }
  logic::main_switch::MainSwitch main_switch(started_after_power_on, full_test);
  loop.attach_main_switch(main_switch, the_enable_pin);
#ifdef CONFIG_PAL_HARDWARE_TEST
  // #494: the CO2 valve by the console command, not by the day plan.
  loop.attach_co2(hardware_test::co2_plan());
#else
  // FW-O02: the CO2 valve within the CO2 time of the day plan.
  loop.attach_co2(day_plan::co2_plan());
#endif
  // FW-S15: the pause of the heartbeats of the full self-test.
  logic::full_self_test::FullSelfTest full_self_test(full_self_test_note::note());
  loop.attach_full_self_test(full_self_test);
  // FW-S12, E269: "Re-enable" on GPB7.
  logic::re_enable::ReEnable re_enable;
  loop.attach_re_enable(re_enable);
  // FW-S19, FW-S57: the locks from the NVS, before the first cycle.
  logic::locks::Locks locks(lock_store::store());
  print_locks_start(locks.start(), locks);
  loop.attach_locks(locks);
#endif
  bool enable_before = false;
  bool co2_before = false;
  bool gpb7_before = false;
  bool any_heartbeat = false;
  bool stopped = false;
  for (;;) {
    wait_until(loop.next_cycle_us());
#ifndef CONFIG_PAL_DISPLAY_TEST
    if (full_test_requested.exchange(false)) full_self_test.request();
#endif
    // E269: the press, only on the device (FW-S12). Without the page it does
    // nothing (logic/re_enable.h).
    if (encoder_pressed.exchange(false)) {
      const auto press = loop.press_re_enable(logic::re_enable::Source::kDevice);
      if (press.pressed.lift_locks) {
        logic::ConsoleLine line(uptime_ms(), "watchdog", "re_enable");
        line.add("pattern", static_cast<std::int64_t>(press.pressed.pattern));
        std::printf("%s\n", line.c_str());
      }
      // FW-S57: every lock lifted at once.
      if (press.lifted != 0) {
        logic::ConsoleLine line(uptime_ms(), "locks", "lift");
        line.add("stored", static_cast<std::int64_t>(press.lifted_stored));
        std::printf("%s\n", line.c_str());
        print_lock_alarms("end", press.lifted_causes);
      }
    }
    const logic::control_loop::Cycle cycle = loop.run_cycle();
    page.store(static_cast<std::uint8_t>(loop.re_enable_page()));
    print_locks_cycle(cycle.locks);
    // FW-S12: the output GPB7, only on a change.
    if (cycle.gpb7 != gpb7_before) {
      logic::ConsoleLine line(uptime_ms(), "watchdog", "gpb7");
      line.add("high", static_cast<std::int64_t>(cycle.gpb7));
      std::printf("%s\n", line.c_str());
      gpb7_before = cycle.gpb7;
    }
    print_mcp23017_step(cycle.mcp);
    if (cycle.write_failed) print_mcp23017_step(cycle.after_write);
    print_main_switch(cycle, enable_before);
    // FW-S29: after `main_switch enable on=0`, which went off first.
    print_co2_feedback(cycle);
    print_full_self_test(cycle.full_self_test);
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

void request_full_self_test() { full_test_requested.store(true); }

void encoder_press() { encoder_pressed.store(true); }

logic::re_enable::Page re_enable_page() {
  return static_cast<logic::re_enable::Page>(page.load());
}

void start(bool after_restart, bool after_power_on,
           std::optional<logic::full_self_test::Result> full_test, bool full_test_note_deleted) {
  started_after_restart = after_restart;
  started_after_power_on = after_power_on;
  started_full_test = full_test;
  started_full_test_note_deleted = full_test_note_deleted;
  // Without the task there is no heartbeat, and the watchdog never enables
  // (WD-04): the safe side.
  // FW-S06, FW-S08: on the second core, above every task of the firmware and
  // of lwIP (18), below the timer (22) and Wi-Fi (23) tasks of ESP-IDF, which
  // run on the first core.
  constexpr UBaseType_t kPriority = configMAX_PRIORITIES - 5;
  // The stack: 4096 bytes for the loop, plus room for the NVS: the note of
  // FW-S25 (restart_note) is written in this task, only on a fault, and the
  // note of the full self-test (FW-S15), only in its pause.
  constexpr std::uint32_t kStackBytes = 6144;
  if (xTaskCreatePinnedToCore(loop_task, "control_loop", kStackBytes, nullptr,
                              kPriority, nullptr, 1) != pdPASS) {
    print_failed("task");
  }
}

}  // namespace control_loop
