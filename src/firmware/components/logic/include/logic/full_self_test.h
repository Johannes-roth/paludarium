// The full self-test by hand (FW-S15, E143, E250): its pause of the
// heartbeats, before the reset by the watchdog via Q4.
//
// The control loop calls cycle() once in every cycle, after the main switch
// and before the heartbeat, and sends no heartbeat while it returns `hold`.
// The order:
//
//   request()            the trigger (until the page in the component test:
//                        the console command `full_self_test`)
//   first cycle          the note in the NVS (without a result), GPB3 of this
//                        reading kept: "right before the heartbeats were held
//                        back"; from here on no heartbeat
//   approx. 5 s          GPB3 read once, the result into the note (E250)
//   approx. 45 s         no reset came: the note deleted, heartbeats again,
//                        the warnings of FW-S15
//
// What the start after the reset does with the note is in MainSwitch
// (logic/main_switch.h). The note is written and deleted by the hardware
// side (main/full_self_test_note.cpp).
//
// This file is part of the logic: it uses no ESP-IDF header and builds on the
// computer (E225).
#pragma once

#include <cstdint>
#include <optional>

namespace logic::full_self_test {

// FW-S15, E250: GPB3 is read approx. 2 s after the time of WD-02 (approx.
// 3 s, starting value), approx. 5 s after the last heartbeat. The 2 s are
// margin for the clocks.
inline constexpr std::uint64_t kReadAfterUs = 5'000'000;
// FW-S15: without a reset within approx. 45 s after the last heartbeat the
// firmware gives up and sends heartbeats again. WD-03 resets after approx.
// 30 s.
inline constexpr std::uint64_t kGiveUpAfterUs = 45'000'000;

// FW-S15, E250: the result in the note.
enum class Result : std::uint8_t {
  // The note is there, GPB3 not read yet (or its result could not be
  // written).
  kNone,
  kNotEnabled,
  kEnabled,
  // An I²C error, or GPB3 did not show "enabled" right before the heartbeats
  // were held back: WD-02 cannot be checked.
  kNotRead,
};

// The note in the NVS, written by the hardware side.
class Note {
 public:
  // Writes the note with this result, replacing one that is there. False
  // when it could not be written.
  virtual bool write(Result result) = 0;
  // Deletes the note. False when it could not be deleted.
  virtual bool erase() = 0;

 protected:
  ~Note() = default;
};

// What one cycle did.
struct Step {
  // FW-S15: no heartbeat in this cycle.
  bool hold = false;
  // The test started in this cycle (the note was written), or could not
  // start because the note could not be written: then it holds nothing
  // (E265 (a)).
  bool started = false;
  bool start_failed = false;
  // E250: GPB3 was read in this cycle, with this result, and whether the
  // result went into the note.
  bool read = false;
  Result result = Result::kNone;
  bool result_written = false;
  // FW-S15: no reset within kGiveUpAfterUs. The test ended, heartbeats
  // again from this cycle on, the note deleted (or not, note_deleted, then
  // only reported, E265 (c)).
  bool gave_up = false;
  bool note_deleted = false;
  // With gave_up: the warning "Watchdog cannot restart the ESP32" is always
  // given; with the result "enabled" also the warning that the watchdog
  // enables without heartbeats, with "not read" the log entry "Self-test
  // incomplete".
  bool enables_without_heartbeats = false;
  bool incomplete = false;
};

class FullSelfTest {
 public:
  explicit FullSelfTest(Note& note) : note_(note) {}

  // The trigger. Starts with the next cycle; ignored while a test runs
  // (E265 (b)).
  void request() { requested_ = true; }

  // One cycle. `now_us` the time of this cycle, `last_heartbeat_us` the
  // time of the last heartbeat sent (empty before the first), `gpb3` GPB3
  // from this cycle's reading of the MCP23017, empty when the reading cannot
  // be used.
  Step cycle(std::uint64_t now_us, std::optional<std::uint64_t> last_heartbeat_us,
             std::optional<bool> gpb3);

  // A test holds back the heartbeats.
  bool running() const { return running_; }

 private:
  Note& note_;
  bool requested_ = false;
  bool running_ = false;
  bool read_ = false;
  bool enabled_before_ = false;
  std::uint64_t since_us_ = 0;  // the last heartbeat before the pause
  Result result_ = Result::kNone;
};

}  // namespace logic::full_self_test
