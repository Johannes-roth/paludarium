// The second I²C bus (FW-S26) and the clock DS3231 on it: when the time
// counts as valid and the reminder to replace its coin cell (FW-S28).
//
// The hardware side (main/rtc.cpp) gives the transfers on the bus, the nine
// clocks on SCL and the NVS. This file is part of the logic: it uses no
// ESP-IDF header and builds on the computer (E225).
//
// Nothing here touches the MCP23017, the main switch or the heartbeat: an
// error on the second bus only takes its measurements away (E147, FC12).
#pragma once

#include <cstddef>
#include <cstdint>

namespace logic::rtc {

// Connection table C04, F04: the DS3231 on the second bus.
inline constexpr std::uint8_t kDs3231Address = 0x68;
// DS3231 data sheet: seconds to year in 0x00-0x06 (BCD), status in 0x0F.
inline constexpr std::uint8_t kRegSeconds = 0x00;
inline constexpr std::size_t kTimeBytes = 7;
inline constexpr std::uint8_t kRegStatus = 0x0F;
// FW-S28: the oscillator-stop flag, bit 7 of the status register. Set when
// the oscillator stopped (coin cell empty or out) and at the first power-on.
inline constexpr std::uint8_t kStatusOsf = 0x80;

// The transfers on the second bus, given by the hardware side.
class Transport {
 public:
  // Reads n bytes from register reg of the device at address. False on an
  // I²C error (no ACK, timeout, bus held).
  virtual bool read(std::uint8_t address, std::uint8_t reg, std::uint8_t* data,
                    std::size_t n) = 0;
  virtual bool write(std::uint8_t address, std::uint8_t reg, const std::uint8_t* data,
                     std::size_t n) = 0;
  // FW-S26: nine clocks on SCL and the bus set up again, as on the first
  // bus (FW-S25).
  virtual void free_and_set_up() = 0;

 protected:
  ~Transport() = default;
};

// FW-S26: every transfer on the second bus goes through here. On an error it
// frees the bus, counts the error and asks for a warning. It never switches
// anything off and does not repeat the transfer.
class Bus2 {
 public:
  explicit Bus2(Transport& transport) : transport_(transport) {}

  bool read(std::uint8_t address, std::uint8_t reg, std::uint8_t* data, std::size_t n);
  bool write(std::uint8_t address, std::uint8_t reg, const std::uint8_t* data, std::size_t n);

  // The errors since the start.
  std::uint32_t errors() const { return errors_; }
  // FW-S26: true once after every error, for the warning.
  bool take_warning();

 private:
  void on_error();

  Transport& transport_;
  std::uint32_t errors_ = 0;
  bool warning_ = false;
};

// A date and time as the DS3231 keeps it (24 h, years 2000-2099).
struct DateTime {
  int year = 2000;
  int month = 1;
  int day = 1;
  int hour = 0;
  int minute = 0;
  int second = 0;
};

// What the DS3231 gave at the start (FW-S28).
struct Ds3231Reading {
  // Both the status and the time could be read. If only the status could,
  // the DS3231 counts as not answering (FW-S28: no reminder for this start,
  // even with the flag set; the time stays invalid, the safe side).
  bool answered = false;
  // The oscillator-stop flag is set.
  bool osf = false;
  // The registers hold a possible date and time. Registers that do not
  // (wrong BCD digits, month 13) are never taken as a time (E9).
  bool time_plausible = false;
  DateTime time;
};

// Decodes the seven time registers. False if they hold no possible date and
// time.
bool decode_time(const std::uint8_t (&regs)[kTimeBytes], DateTime& out);
// Encodes a date and time into the seven registers. False if it cannot be
// kept by the DS3231 (outside 2000-2099 or not a possible date).
bool encode_time(const DateTime& time, std::uint8_t (&regs)[kTimeBytes]);

// Reads status and time once.
Ds3231Reading read_ds3231(Bus2& bus);
// Sets the time and clears the oscillator-stop flag (time from the network,
// FW-S28). False if a transfer failed or the time cannot be kept.
bool set_ds3231(Bus2& bus, const DateTime& time);

// The reminder "Replace the coin cell of the clock", kept in the NVS by the
// hardware side (FW-S28).
class ReminderStore {
 public:
  virtual bool load() = 0;
  virtual void save(bool active) = 0;

 protected:
  ~ReminderStore() = default;
};

// FW-S28: whether the time counts as valid, and the reminder.
class TimeState {
 public:
  explicit TimeState(ReminderStore& store) : store_(store) {}

  // Once at the start, with what the DS3231 gave. The time is valid only if
  // the DS3231 answered, its flag is clear and its time is possible. A set
  // flag raises the reminder and keeps it in the store; a DS3231 that does
  // not answer counts like a set flag but raises no reminder. A reminder
  // kept from an earlier start stays active. Returns true if the reminder
  // was raised now (it was not active before).
  bool start(const Ds3231Reading& reading);

  // A time from the network makes the time valid. The hardware side then
  // sets the DS3231 (set_ds3231), which clears its flag.
  void network_time() { valid_ = true; }

  // The entry "coin cell replaced" (WA-E02, until M7 a console command):
  // ends the reminder and removes it from the store.
  void coin_cell_replaced();

  bool valid() const { return valid_; }
  bool reminder_active() const { return reminder_; }

 private:
  ReminderStore& store_;
  bool valid_ = false;
  bool reminder_ = false;
};

// FW-O13, FW-S28: a time from the network (SNTP), in UTC. It makes the time
// valid and sets the DS3231, which clears its flag. The time stays valid
// even if a transfer fails (the system clock has it from the network); the
// next time from the network tries again. A time the DS3231 cannot keep
// (outside 2000-2099) changes nothing (E9). False if the DS3231 was not set.
bool take_network_time(Bus2& bus, TimeState& state, const DateTime& utc);

// FW-S04, FW-S28: the time now, counted on with the time since the start of
// the ESP32. Set only with a valid time: from the DS3231 at the start, then
// with every time from the network. All in µs, UTC.
class RunningTime {
 public:
  void set(std::int64_t utc_us, std::int64_t uptime_us) {
    offset_us_ = utc_us - uptime_us;
    set_ = true;
  }
  // The time in whole seconds. False as long as none was set.
  bool now(std::int64_t uptime_us, std::int64_t& utc_seconds) const {
    if (!set_) return false;
    utc_seconds = (offset_us_ + uptime_us) / 1'000'000;
    return true;
  }

 private:
  std::int64_t offset_us_ = 0;
  bool set_ = false;
};

}  // namespace logic::rtc
