#include "logic/control_loop.h"

#include <cstdint>

#include "pins.h"

namespace logic::control_loop {

namespace {

// FW-S05, FW-S17 (off wins): every load off and the circulation pump on
// (GPA2 Low). The rules below switch single loads on from here.
constexpr std::uint16_t kAllOff = 0;

}  // namespace

bool ControlLoop::main_switch_on_at(const logic::mcp23017::Step& step) const {
  if (main_switch_ == nullptr) return false;
  // FW-S14: the main switch counts as on (after the self-test, FW-S13).
  // on() is from the last cycle: GPIO15 and the enable must hold in this
  // reading too, so that a lost enable or a confirmed error of FW-S25 counts
  // in this cycle already (FW-S17, off wins). GPIO15 was set in the last
  // cycle, and on() was true only with it on.
  if (!main_switch_->on()) return false;
  if (!step.usable || !step.reading.inputs || step.main_switch_off) return false;
  // Connection table B09: GPB3 High = the watchdog enables.
  return ((*step.reading.inputs >> pins::mcp::kWatchdogFeedback) & 1u) != 0;
}

void ControlLoop::check_co2_feedback(Cycle& cycle, std::uint64_t now_us, std::uint16_t target) {
  fw_s29_off_ = false;
  if (!co2_feedback_) return;
  logic::co2_feedback::Inputs in;
  in.now_us = now_us;
  // FW-S29, FW-S14: whenever the main switch is on, also while CO2 is
  // locked; paused as soon as GPIO15 or GPB3 is off or the reading cannot
  // be used (GPB3 removed while +12V_SW falls slowly gives nothing).
  in.check_runs = main_switch_on_at(cycle.mcp);
  if (in.check_runs) {
    // Connection table G03 (GPA0 High = open) and G48 (GPA6 High =
    // unpowered). The target is the level GPA0 had at this reading: a
    // usable reading shows it at the pin (FW-S27).
    in.should_be_open = ((target >> pins::mcp::kCo2Valve) & 1u) != 0;
    in.gpa6_high = ((*cycle.mcp.reading.inputs >> pins::mcp::kCo2SwitchFeedback) & 1u) != 0;
  }
  // FW-S29, E110: the CO2 time of the plan, whether CO2 is locked or not.
  in.within_co2_time = now_us < co2_plan_->co2_open_until_us();
  const logic::co2_feedback::Output out = co2_feedback_->update(in);
  cycle.co2_feedback = out.events;
  fw_s29_off_ = out.main_switch_off;
}

bool ControlLoop::co2_allowed(const logic::mcp23017::Step& step, std::uint64_t now_us) {
  if (co2_plan_ == nullptr || locks_ == nullptr) return false;
  // FW-S14: loads only while the main switch counts as on.
  if (!main_switch_on_at(step)) return false;
  // FW-S29, FW-S57: closed while CO2 is locked, from the cycle that locks it
  // on; FW-S17: and while FW-S29 keeps the main switch off.
  if (locks_->held(logic::locks::kCo2Feedback) || fw_s29_off_) return false;
  // FW-O02: open only before the end of the CO2 time. A plan that is no
  // longer asked cannot keep it open longer; the valve closes in the first
  // cycle after the end, at most one cycle (approx. 250 ms) late.
  return now_us < co2_plan_->co2_open_until_us();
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
  // FW-S17, FW-S25: a confirmed error of the MCP23017 keeps it off, also
  // one confirmed only after a failed write (`last` is then after_write).
  if (cycle.mcp.main_switch_off || last.main_switch_off) {
    in.off_cases |= logic::main_switch::kFwS25;
  }
  // FW-S17, FW-S29: "CO2 energized" keeps it off in this cycle.
  if (fw_s29_off_) in.off_cases |= logic::main_switch::kFwS29;
  // FW-S57: locked after "CO2 energized" (FW-S29), from a stored lock from
  // the first cycle on. The lock of FW-S19 comes with #344.
  in.locked = locks_ != nullptr && locks_->held(logic::locks::kMainSwitchAfterCo2);
  const logic::main_switch::Output out = main_switch_->update(in);
  enable_pin_->set(out.enable);
  cycle.main_switch = out.events;
  cycle.enable = out.enable;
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

  // FW-S06, FW-S27: read the inputs and read back the outputs, and FW-S25 for
  // an error or a deviation.
  cycle.mcp = supervisor_.run(last_start_us_);

  // FW-S06: evaluate the rules with the current values and set the outputs.
  // Only after a usable reading: after a confirmed error FW-S25 has already
  // set every output off with the set-up, and a write behind a reading with
  // IOCON.BANK = 1 would reach other registers.
  // FW-S29: the feedback against the target the outputs had at this
  // reading, before the outputs are set, so that a lock closes the valve in
  // this cycle. In every cycle: one without a usable reading is a break.
  check_co2_feedback(cycle, last_start_us_, mcp_.target());

  if (cycle.mcp.usable) {
    std::uint16_t outputs = kAllOff;
    // FW-O02, FW-S14: the CO2 valve (connection table G03, GPA0 High = on).
    if (co2_allowed(cycle.mcp, last_start_us_)) {
      outputs |= static_cast<std::uint16_t>(1u << pins::mcp::kCo2Valve);
      cycle.co2_open = true;
    }
    cycle.outputs_set = mcp_.write_outputs(outputs);
    if (!cycle.outputs_set) {
      // An I²C error: FW-S25 from its repeat on, with the same levels.
      cycle.write_failed = true;
      cycle.after_write = supervisor_.after_write_error(clock_.now_us(), outputs);
      // FW-S25: a confirmed error set every output off with the set-up.
      if (cycle.after_write.main_switch_off) cycle.co2_open = false;
    }
  }

  // FW-S23: the last reading of the cycle is in `last`, taken before now.
  cycle.read_end_us = clock_.now_us();

  const logic::mcp23017::Step& last = cycle.write_failed ? cycle.after_write : cycle.mcp;
  // FW-S13: GPIO15 is set before the heartbeat of this cycle (step 2 must be
  // off again before the third, WD-04), also in a cycle without one.
  evaluate_main_switch(cycle, last);
  // FW-S57: a lock set in this cycle goes to the NVS only now, after GPIO15
  // and the valve are off: the write to the flash does not hold them up.
  if (locks_ != nullptr) cycle.locks_saved = locks_->save_pending();
  if (!last.done) {
    cycle.incomplete = Incomplete::kMcp23017Reset;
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
  last_heartbeat_us_ = clock_.now_us();
  if (heartbeats_sent_ == 0) first_heartbeat_us_ = last_heartbeat_us_;
  if (heartbeats_sent_ < UINT32_MAX) ++heartbeats_sent_;
  cycle.heartbeat = true;
  return cycle;
}

}  // namespace logic::control_loop
