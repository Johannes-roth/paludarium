// Logic of the pulse meter (issue #446): turns the edges of six lines into
// lengths, gaps and counts. No Arduino header in here, so that it is tested on
// the computer (src/firmware/test/pulse_meter_test.cpp). All times in
// microseconds from one clock.

#pragma once

#include <cstdarg>
#include <cstdint>
#include <cstdio>

namespace pulse_meter {

enum Channel { kHeartbeat, kEn, kEnable, kReset, kClear, kMainSwitch, kChannels };

// What counts as a heartbeat is WD-01, the gap is the limit of FW-S08, the
// window of the pattern is WD-08.
constexpr int64_t kPulseMinUs = 2000;
constexpr int64_t kPulseMaxUs = 20000;
constexpr int64_t kSpacingMinUs = 100000;
constexpr int64_t kGapUs = 1000000;
constexpr int64_t kPatternMinUs = 2500000;
constexpr int64_t kPatternMaxUs = 5000000;
constexpr int kRow = 3;  // WD-04: enabled from the third heartbeat in a row
// EN rises slowly and the button RST bounces: a Low this soon after the last
// release belongs to the same reset.
constexpr int64_t kEnBounceUs = 50000;
// A shorter Low at EN is interference on the line of 100 kOhm, not a reset.
constexpr int64_t kEnLowMinUs = 1000;
constexpr int64_t kFirstUs = 1500000;  // FW-S07: first heartbeat after the release of EN

constexpr int64_t kNever = -1;

// Smallest and largest value seen.
struct Range {
  int64_t min = kNever;
  int64_t max = kNever;
  void add(int64_t v) {
    if (min == kNever || v < min) min = v;
    if (v > max) max = v;
  }
};

class Meter {
 public:
  using Print = void (*)(const char *line);
  explicit Meter(Print print) : print_(print) {}

  // The level of a line when the measurement starts.
  void begin(Channel ch, bool high) { level_[ch] = high; }

  // One edge, in the order of time. An edge without a change of the level is
  // two edges too close together to tell apart: counted as interference.
  void edge(Channel ch, bool high, int64_t t) {
    if (high == level_[ch]) {
      glitches_[ch]++;
      return;
    }
    level_[ch] = high;
    const int64_t before = changed_[ch];
    changed_[ch] = t;
    // Length of the High that ends now, unknown if it began before the start.
    const int64_t length = (!high && before != kNever) ? t - before : kNever;
    switch (ch) {
      case kHeartbeat:
        if (!high && length != kNever) pulse(before, length);
        break;
      case kEn:
        if (high) {
          enReleased(t);
        } else {
          en_low_at_ = t;
        }
        break;
      case kEnable:
        if (!high) {
          enable_losses_++;
          // Off before the third heartbeat still belongs to this start.
          if (!third_reported_) enable_reported_ = false;
        }
        line(t, "enable on=%d row=%d since_heartbeat_ms=%.1f", high, row_, since(last_valid_, t));
        if (high && released_ != kNever && !enable_reported_) {
          enable_reported_ = true;
          line(t, "start enable_ms=%.1f", ms(t - released_));
        }
        break;
      case kReset:
        if (length != kNever) line(t, "reset_pulse length_ms=%.1f", ms(length));
        break;
      case kClear:
        if (length != kNever) {
          line(t, "clear_pattern length_ms=%.1f in_window=%d", ms(length),
               length >= kPatternMinUs && length <= kPatternMaxUs);
        }
        break;
      case kMainSwitch:
        if (high) {
          line(t, "main_switch on=1");
        } else {
          line(t, "main_switch on=0 was_on_ms=%.1f", length == kNever ? -1.0 : ms(length));
        }
        break;
      default:
        break;
    }
  }

  // Called all the time: reports a gap while it is still going on, also when
  // the first heartbeat after a reset does not come.
  void tick(int64_t now) {
    if (en_low_at_ != kNever && now - en_low_at_ >= kEnLowMinUs) reset(now);
    // A heartbeat that runs right now is judged at its end.
    if (level_[kHeartbeat] && changed_[kHeartbeat] != kNever && now - changed_[kHeartbeat] <= kPulseMaxUs) return;
    if (missing_) return;
    if (last_valid_ != kNever) {
      if (now - last_valid_ <= kGapUs) return;
      missing_ = true;
      line(now, "heartbeat missing since_ms=%.1f", ms(now - last_valid_));
    } else if (released_ != kNever && en_low_at_ == kNever && now - released_ > kFirstUs) {
      missing_ = true;
      line(now, "heartbeat missing since_release_ms=%.1f", ms(now - released_));
    }
  }

  void summary(int64_t now, uint32_t lost) {
    line(now, "summary measured_s=%.0f valid=%lu invalid=%lu length_ms=%.2f..%.2f spacing_ms=%.1f..%.1f",
         ms(now - since_) / 1000, (unsigned long)valid_, (unsigned long)invalid_, ms(length_.min),
         ms(length_.max), ms(spacing_.min), ms(spacing_.max));
    line(now, "summary gaps_over_1s=%lu now_since_heartbeat_ms=%.1f resets=%lu enable_losses=%lu lost_edges=%lu",
         (unsigned long)gaps_, since(last_valid_, now), (unsigned long)resets_, (unsigned long)enable_losses_,
         (unsigned long)lost);
    line(now, "summary interference heartbeat=%lu en=%lu enable=%lu reset=%lu clear=%lu main_switch=%lu",
         (unsigned long)glitches_[kHeartbeat], (unsigned long)glitches_[kEn], (unsigned long)glitches_[kEnable],
         (unsigned long)glitches_[kReset], (unsigned long)glitches_[kClear], (unsigned long)glitches_[kMainSwitch]);
  }

  // Sets the counters to zero. What is running (levels, the last heartbeat)
  // stays, so that a gap across the command is still seen.
  void clear(int64_t now) {
    since_ = now;
    valid_ = invalid_ = gaps_ = resets_ = enable_losses_ = 0;
    length_ = spacing_ = Range();
    for (auto &g : glitches_) g = 0;
  }

  uint32_t valid() const { return valid_; }
  uint32_t invalid() const { return invalid_; }
  uint32_t gaps() const { return gaps_; }
  uint32_t resets() const { return resets_; }
  uint32_t enableLosses() const { return enable_losses_; }
  uint32_t glitches(Channel ch) const { return glitches_[ch]; }
  Range length() const { return length_; }
  Range spacing() const { return spacing_; }

 private:
  static double ms(int64_t us) { return us == kNever ? -1.0 : us / 1000.0; }
  static double since(int64_t from, int64_t t) { return from == kNever ? -1.0 : ms(t - from); }

  void line(int64_t t, const char *format, ...) __attribute__((format(printf, 3, 4))) {
    char text[200];
    int n = snprintf(text, sizeof(text), "MET %.1f ", t / 1000.0);
    va_list args;
    va_start(args, format);
    vsnprintf(text + n, sizeof(text) - n, format, args);
    va_end(args);
    print_(text);
  }

  void pulse(int64_t start, int64_t length) {
    const int64_t end = start + length;
    // Cut off by a reset or from before its release: not a heartbeat (WD-03).
    if (en_low_at_ != kNever || (released_ != kNever && start < released_)) return;
    // WD-01: the spacing counts from the previous pulse, valid or not.
    const int64_t spacing = last_pulse_ == kNever ? kNever : start - last_pulse_;
    last_pulse_ = start;
    if (length < kPulseMinUs || length > kPulseMaxUs || (spacing != kNever && spacing < kSpacingMinUs)) {
      invalid_++;
      row_ = 0;
      line(end, "heartbeat invalid length_ms=%.3f spacing_ms=%.1f", ms(length), ms(spacing));
      return;
    }
    valid_++;
    length_.add(length);
    // Between two starts of valid heartbeats. After a reset over EN there is
    // no gap to measure (last_valid_ is cleared): that time is start first_ms.
    if (last_valid_ != kNever) {
      const int64_t gap = start - last_valid_;
      spacing_.add(gap);
      if (gap > kGapUs) {
        gaps_++;
        row_ = 0;  // WD-04
        line(end, "heartbeat gap_ms=%.1f", ms(gap));
      }
    }
    last_valid_ = start;
    missing_ = false;
    row_++;
    if (released_ == kNever) return;
    if (!first_reported_) {
      first_reported_ = true;
      line(end, "start first_ms=%.1f", ms(start - released_));
    }
    if (row_ == kRow && !third_reported_) {
      third_reported_ = true;
      line(end, "start third_ms=%.1f", ms(start - released_));
    }
  }

  // EN has been Low long enough to count as a reset. Once per Low.
  void reset(int64_t now) {
    if (reset_counted_) return;
    reset_counted_ = true;
    if (released_ != kNever && en_low_at_ - released_ < kEnBounceUs) return;
    resets_++;
    // The reset ends a gap that was running: say how long it was by then.
    line(now, "en low=1 since_heartbeat_ms=%.1f", since(last_valid_, en_low_at_));
    last_valid_ = last_pulse_ = kNever;
    missing_ = false;
    row_ = 0;
  }

  void enReleased(int64_t t) {
    // Low since before the measurement (breadboard 2 switched on after the
    // meter): a start to measure, but no reset to count.
    if (en_low_at_ == kNever) {
      last_valid_ = last_pulse_ = kNever;
      missing_ = false;
      row_ = 0;
      started(t);
      return;
    }
    if (t - en_low_at_ < kEnLowMinUs) {
      en_low_at_ = kNever;
      glitches_[kEn]++;
      return;
    }
    reset(t);
    en_low_at_ = kNever;
    reset_counted_ = false;
    started(t);
  }

  void started(int64_t t) {
    released_ = t;
    first_reported_ = third_reported_ = false;
    // After a short reset the watchdog still enables (WD-02): nothing to time.
    enable_reported_ = level_[kEnable];
  }

  Print print_;
  bool level_[kChannels] = {};
  int64_t changed_[kChannels] = {kNever, kNever, kNever, kNever, kNever, kNever};
  uint32_t glitches_[kChannels] = {};

  int64_t since_ = 0;
  int64_t last_pulse_ = kNever;  // start of the last pulse, valid or not
  int64_t last_valid_ = kNever;  // start of the last valid heartbeat
  int64_t released_ = kNever;    // last release of EN
  int64_t en_low_at_ = kNever;   // EN went Low then and is still Low
  bool reset_counted_ = false;
  bool missing_ = false;
  bool first_reported_ = false;
  bool third_reported_ = false;
  bool enable_reported_ = false;
  int row_ = 0;

  uint32_t valid_ = 0;
  uint32_t invalid_ = 0;
  uint32_t gaps_ = 0;
  uint32_t resets_ = 0;
  uint32_t enable_losses_ = 0;
  Range length_;
  Range spacing_;
};

}  // namespace pulse_meter
