#include "logic/control_loop.h"

#include <cstdint>
#include <optional>

#include "pins.h"

namespace logic::control_loop {

namespace {

// FW-S05, FW-S17 (off wins): every load off and the circulation pump on
// (GPA2 Low). The rules below switch single loads on from here.
constexpr std::uint16_t kAllOff = 0;

}  // namespace

bool ControlLoop::co2_allowed(const logic::mcp23017::Step& step, std::uint64_t now_us,
                              Cycle& cycle) {
  if (co2_plan_ == nullptr || main_switch_ == nullptr) return false;
  // FW-S14: loads only while the main switch counts as on (after the
  // self-test, FW-S13). on() is from the last cycle: GPIO15 and the enable
  // must hold in this reading too, so that a lost enable or a confirmed error
  // of FW-S25 closes the valve in this cycle already (FW-S17, off wins).
  if (!main_switch_->on()) return false;
  if (!step.usable || !step.reading.inputs || step.main_switch_off) return false;
  // Connection table B09: GPB3 High = the watchdog enables.
  if (((*step.reading.inputs >> pins::mcp::kWatchdogFeedback) & 1u) == 0) return false;
  // FW-O02: open only before the end of the CO2 time. A plan that is no
  // longer asked cannot keep it open longer; the valve closes in the first
  // cycle after the end, at most one cycle (approx. 250 ms) late.
  if (now_us >= co2_plan_->co2_open_until_us()) return false;
  // FW-S57: not while it is locked. FW-S19: the note before its first
  // switch-on, only after that of the main switch is gone.
  if (locks_ != nullptr) {
    return locks_->switch_on(logic::locks::Element::kCo2Valve, now_us, cycle.locks);
  }
  return true;
}

void ControlLoop::evaluate_main_switch(Cycle& cycle, const logic::mcp23017::Step& last) {
  if (main_switch_ == nullptr) return;
  logic::main_switch::Inputs in;
  in.now_us = clock_.now_us();
  if (last.usable && last.reading.inputs) {
    // Connection table B09 (GPB3, High = enabled) and B20 (GPB6, High =
    // +12V_SW up).
    const std::uint16_t inputs = *last.reading.inputs;
    in.watchdog_enables = ((inputs >> pins::mcp::kWatchdogFeedback) & 1u) != 0;
    in.voltage_behind = ((inputs >> pins::mcp::kMainSwitchFeedback) & 1u) != 0;
  }
  in.heartbeats_sent = heartbeats_sent_;
  in.first_heartbeat_us = first_heartbeat_us_;
  // FW-S10, FW-S11: the run without a gap goes on only while the last
  // heartbeat is at most kHeartbeatGapUs ago.
  if (has_heartbeat_ && in.now_us - last_heartbeat_us_ <= logic::main_switch::kHeartbeatGapUs) {
    in.gapless_since_us = gapless_since_us_;
  }
  // FW-S17, FW-S25: a confirmed error of the MCP23017 keeps it off, also
  // one confirmed only after a failed write (`last` is then after_write).
  if (cycle.mcp.main_switch_off || last.main_switch_off) {
    in.off_cases |= logic::main_switch::kFwS25;
  }
  // FW-S19, FW-S57: a locked main switch keeps GPIO15 and the loads off.
  in.locked = locks_ != nullptr && locks_->locked(logic::locks::Element::kMainSwitch);
  const logic::main_switch::Output out = main_switch_->update(in);
  // FW-S19: the note before the first enable of the main switch: GPIO15 on
  // while GPB3 shows the enable, so that Q1 can conduct (step 4 of the
  // self-test, or the first GPIO15 in operation when the steps are
  // skipped). With a watchdog that enables too early that is already step 2
  // (E263: GPIO15 on until the second heartbeat): Q1 conducts there too.
  // Written before GPIO15 goes on. The main switch is always the
  // first element, and its lock is the input above: switch_on() cannot
  // refuse it here.
  if (locks_ != nullptr && out.enable && in.watchdog_enables.value_or(false)) {
    locks_->switch_on(logic::locks::Element::kMainSwitch, in.now_us, cycle.locks);
  }
  enable_pin_->set(out.enable);
  cycle.main_switch = out.events;
  cycle.enable = out.enable;
}

bool ControlLoop::re_enable_page_shown() const {
  if (main_switch_ == nullptr) return false;
  // E269 (1): the alarm of FW-S11 or a lock of FW-S57.
  return logic::re_enable::page_shown(main_switch_->no_enable_alarm(),
                                      locks_ != nullptr && locks_->any());
}

logic::re_enable::Page ControlLoop::re_enable_page() const {
  if (main_switch_ == nullptr) return logic::re_enable::Page::kNone;
  using logic::locks::Element;
  return logic::re_enable::page_of(main_switch_->no_enable_alarm(),
                                   locks_ != nullptr && locks_->locked(Element::kMainSwitch),
                                   locks_ != nullptr && locks_->locked(Element::kCo2Valve));
}

ControlLoop::ReEnablePress ControlLoop::press_re_enable(logic::re_enable::Source source) {
  ReEnablePress out;
  if (re_enable_ == nullptr) return out;
  out.pressed = re_enable_->press(source, re_enable_page_shown());
  // FW-S12, FW-S57: the same press lifts every lock at once.
  if (out.pressed.lift_locks && locks_ != nullptr) out.lifted = locks_->lift_all(out.lifted_stored);
  return out;
}

std::uint64_t ControlLoop::next_cycle_us() const {
  if (!started_) return 0;
  const std::uint64_t anchor =
      has_heartbeat_ && last_heartbeat_us_ > last_start_us_ ? last_heartbeat_us_ : last_start_us_;
  return anchor + kHeartbeatPeriodUs;
}

Cycle ControlLoop::run_cycle() {
  Cycle cycle;
  started_ = true;
  last_start_us_ = clock_.now_us();
  cycle.read_start_us = last_start_us_;
  // FW-S19: the note goes approx. 2 s after the switch-on of its element.
  if (locks_ != nullptr) locks_->begin_cycle(last_start_us_, cycle.locks);

  // FW-S06, FW-S27: read the inputs and read back the outputs, and FW-S25 for
  // an error or a deviation.
  cycle.mcp = supervisor_.run(last_start_us_);

  // FW-S06: evaluate the rules with the current values and set the outputs.
  // Only after a usable reading: after a confirmed error FW-S25 has already
  // set every output off with the set-up, and a write behind a reading with
  // IOCON.BANK = 1 would reach other registers.
  if (cycle.mcp.usable) {
    std::uint16_t outputs = kAllOff;
    // FW-O02, FW-S14: the CO2 valve (connection table G03, GPA0 High = on).
    if (co2_allowed(cycle.mcp, last_start_us_, cycle)) {
      outputs |= static_cast<std::uint16_t>(1u << pins::mcp::kCo2Valve);
      cycle.co2_open = true;
    }
    // FW-S12, WD-08: the pattern of "Re-enable" (connection table B11, GPB7
    // High = clear the lockout).
    if (re_enable_ != nullptr && re_enable_->gpb7(last_start_us_)) {
      outputs |= static_cast<std::uint16_t>(1u << pins::mcp::kClearLockout);
      cycle.gpb7 = true;
    }
    cycle.outputs_set = mcp_.write_outputs(outputs);
    if (!cycle.outputs_set) {
      // An I²C error: FW-S25 from its repeat on, with the same levels.
      cycle.write_failed = true;
      cycle.after_write = supervisor_.after_write_error(clock_.now_us(), outputs);
      // FW-S25: a confirmed error set every output off with the set-up.
      if (cycle.after_write.main_switch_off) {
        cycle.co2_open = false;
        cycle.gpb7 = false;
      }
    }
  }

  // FW-S23: the last reading of the cycle is in `last`, taken before now.
  cycle.read_end_us = clock_.now_us();

  const logic::mcp23017::Step& last = cycle.write_failed ? cycle.after_write : cycle.mcp;
  // FW-S13: GPIO15 is set before the heartbeat of this cycle (step 2 must be
  // off again before the third, WD-04), also in a cycle without one.
  evaluate_main_switch(cycle, last);
  // FW-S15, E250: the full self-test, in every cycle, also while FW-S25
  // holds the heartbeats (its times count from the last heartbeat).
  if (full_self_test_ != nullptr) {
    std::optional<bool> gpb3;
    // Connection table B09: GPB3 High = the watchdog enables.
    if (last.usable && last.reading.inputs) {
      gpb3 = ((*last.reading.inputs >> pins::mcp::kWatchdogFeedback) & 1u) != 0;
    }
    std::optional<std::uint64_t> last_heartbeat;
    if (has_heartbeat_) last_heartbeat = last_heartbeat_us_;
    // The start of the cycle, before the reading of GPB3: "not earlier than
    // approx. 5 s" holds for the reading itself (E250).
    cycle.full_self_test = full_self_test_->cycle(cycle.read_start_us, last_heartbeat, gpb3);
  }
  if (!last.done) {
    cycle.incomplete = Incomplete::kMcp23017Reset;
    return cycle;
  }
  if (cycle.full_self_test.hold) {
    // FW-S15: no heartbeat while the full self-test pauses.
    cycle.incomplete = Incomplete::kFullSelfTest;
    return cycle;
  }

  // FW-S06: the heartbeat, last, and never closer to the previous one than
  // kHeartbeatPeriodUs (WD-01 counts none closer than 100 ms).
  const std::uint64_t now = clock_.now_us();
  if (has_heartbeat_ && now - last_heartbeat_us_ < kHeartbeatPeriodUs) return cycle;
  if (!heartbeat_.send_pulse()) {
    cycle.pulse_failed = true;
    return cycle;
  }
  has_heartbeat_ = true;
  // #394: the time after send_pulse(), an upper bound for the start of the
  // pulse. A task held up between reading the clock and starting the pulse
  // (e.g. while the other core writes the flash) sent it later than `now`;
  // counted from `now`, the next one could come closer than 100 ms (WD-01).
  // The price: a task held up after the pulse started and before this line
  // delays the next one by that time too, so the gap of FW-S08 (below 1 s)
  // holds for a hold-up of up to approx. 750 ms instead of 1 s. Either way
  // only the watchdog steps in, the safe side.
  const std::uint64_t sent_us = clock_.now_us();
  // FW-S10, FW-S11: a gap of more than kHeartbeatGapUs starts a new run.
  if (heartbeats_sent_ == 0 || sent_us - last_heartbeat_us_ > logic::main_switch::kHeartbeatGapUs) {
    gapless_since_us_ = sent_us;
  }
  last_heartbeat_us_ = sent_us;
  if (heartbeats_sent_ == 0) first_heartbeat_us_ = last_heartbeat_us_;
  if (heartbeats_sent_ < UINT32_MAX) ++heartbeats_sent_;
  cycle.heartbeat = true;
  return cycle;
}

}  // namespace logic::control_loop
