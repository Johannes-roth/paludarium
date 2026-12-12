// The second I²C bus and the DS3231 (FW-S26, FW-S28), see rtc.h.
#include "logic/rtc.h"

namespace logic::rtc {

namespace {

// One BCD byte with mask, false if a digit is above 9.
bool from_bcd(std::uint8_t value, int& out) {
  const int tens = value >> 4;
  const int ones = value & 0x0F;
  if (tens > 9 || ones > 9) return false;
  out = tens * 10 + ones;
  return true;
}

std::uint8_t to_bcd(int value) {
  return static_cast<std::uint8_t>(((value / 10) << 4) | (value % 10));
}

bool leap(int year) { return (year % 4 == 0 && year % 100 != 0) || year % 400 == 0; }

int days_in_month(int year, int month) {
  constexpr int kDays[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
  return month == 2 && leap(year) ? 29 : kDays[month - 1];
}

bool possible(const DateTime& t) {
  return t.year >= 2000 && t.year <= 2099 && t.month >= 1 && t.month <= 12 && t.day >= 1 &&
         t.day <= days_in_month(t.year, t.month) && t.hour >= 0 && t.hour <= 23 &&
         t.minute >= 0 && t.minute <= 59 && t.second >= 0 && t.second <= 59;
}

// Day of the week 1 (Monday) to 7 (Sunday), for the register 0x03.
int weekday(const DateTime& t) {
  // Sakamoto's method: 0 = Sunday.
  constexpr int kOffsets[12] = {0, 3, 2, 5, 0, 3, 5, 1, 4, 6, 2, 4};
  int y = t.year - (t.month < 3 ? 1 : 0);
  const int sunday_zero = (y + y / 4 - y / 100 + y / 400 + kOffsets[t.month - 1] + t.day) % 7;
  return sunday_zero == 0 ? 7 : sunday_zero;
}

}  // namespace

bool Bus2::read(std::uint8_t address, std::uint8_t reg, std::uint8_t* data, std::size_t n) {
  if (transport_.read(address, reg, data, n)) return true;
  on_error();
  return false;
}

bool Bus2::write(std::uint8_t address, std::uint8_t reg, const std::uint8_t* data,
                 std::size_t n) {
  if (transport_.write(address, reg, data, n)) return true;
  on_error();
  return false;
}

void Bus2::on_error() {
  // FW-S26: free the bus, count, warn. No main switch, no reset (E147).
  transport_.free_and_set_up();
  ++errors_;
  warning_ = true;
}

bool Bus2::take_warning() {
  const bool warning = warning_;
  warning_ = false;
  return warning;
}

bool decode_time(const std::uint8_t (&regs)[kTimeBytes], DateTime& out) {
  DateTime t;
  // Bit 7 of the seconds is always 0. Bit 6 of the hours is the 12 h mode,
  // which this firmware never writes: such registers are no time it set.
  if ((regs[0] & 0x80) != 0 || (regs[2] & 0x40) != 0) return false;
  // The day of the week (0x03) is not checked: this firmware does not use it,
  // and other tools write it differently (RTClib: Sunday 0). Only the date
  // and the time must be possible.
  int year2 = 0;
  // Bit 7 of the month is the century, the years here are 2000-2099.
  if (!from_bcd(regs[0], t.second) || !from_bcd(regs[1], t.minute) ||
      !from_bcd(regs[2], t.hour) || !from_bcd(regs[4], t.day) ||
      !from_bcd(regs[5] & 0x7F, t.month) || !from_bcd(regs[6], year2)) {
    return false;
  }
  t.year = 2000 + year2;
  if (!possible(t)) return false;
  out = t;
  return true;
}

bool encode_time(const DateTime& time, std::uint8_t (&regs)[kTimeBytes]) {
  if (!possible(time)) return false;
  regs[0] = to_bcd(time.second);
  regs[1] = to_bcd(time.minute);
  regs[2] = to_bcd(time.hour);  // 24 h mode
  regs[3] = static_cast<std::uint8_t>(weekday(time));
  regs[4] = to_bcd(time.day);
  regs[5] = to_bcd(time.month);  // century bit 0
  regs[6] = to_bcd(time.year - 2000);
  return true;
}

Ds3231Reading read_ds3231(Bus2& bus) {
  Ds3231Reading r;
  std::uint8_t status = 0;
  std::uint8_t regs[kTimeBytes] = {};
  if (!bus.read(kDs3231Address, kRegStatus, &status, 1)) return r;
  if (!bus.read(kDs3231Address, kRegSeconds, regs, kTimeBytes)) return r;
  r.answered = true;
  r.osf = (status & kStatusOsf) != 0;
  r.time_plausible = decode_time(regs, r.time);
  return r;
}

bool set_ds3231(Bus2& bus, const DateTime& time) {
  std::uint8_t regs[kTimeBytes];
  if (!encode_time(time, regs)) return false;
  if (!bus.write(kDs3231Address, kRegSeconds, regs, kTimeBytes)) return false;
  // Clear the flag only after the time is written, keep the other bits.
  std::uint8_t status = 0;
  if (!bus.read(kDs3231Address, kRegStatus, &status, 1)) return false;
  status = static_cast<std::uint8_t>(status & ~kStatusOsf);
  return bus.write(kDs3231Address, kRegStatus, &status, 1);
}

bool TimeState::start(const Ds3231Reading& reading) {
  // FW-S28: valid only with an answer, the flag clear and a possible time.
  valid_ = reading.answered && !reading.osf && reading.time_plausible;
  reminder_ = store_.load();
  // A set flag raises the reminder, a DS3231 that does not answer does not.
  if (reading.answered && reading.osf && !reminder_) {
    reminder_ = true;
    store_.save(true);
    return true;
  }
  return false;
}

void TimeState::coin_cell_replaced() {
  reminder_ = false;
  store_.save(false);
}

bool TimeState::day_start_allowed(DayStart trigger) const {
  // FW-S28: never via the fallback time without a valid time.
  return valid_ || trigger != DayStart::kFallbackTime;
}

bool take_network_time(Bus2& bus, TimeState& state, const DateTime& utc) {
  // E9: a time the DS3231 cannot keep (outside 2000-2099) is not taken.
  std::uint8_t regs[kTimeBytes];
  if (!encode_time(utc, regs)) return false;
  state.network_time();
  return set_ds3231(bus, utc);
}

}  // namespace logic::rtc
