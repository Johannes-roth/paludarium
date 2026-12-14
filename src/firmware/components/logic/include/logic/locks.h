// Failed starts and the locks "until Re-enable" (FW-S19, FW-S57, E268),
// built as far as M2 needs: the main switch and the CO2 valve.
//
// FW-S19: before the first switch-on of an element after a start the
// note "enable in progress" with its name goes into the NVS, and it is
// deleted approx. 2 s later. The first switch-ons run one after the other:
// while the note of one element is there, no other element switches on for
// the first time. A start at which the note is still there is a failed start
// of that element, whatever the reset reason (E268 (1)). After 3 failed
// starts in a row exactly that element is locked; a successful switch-on
// (its note deleted after the approx. 2 s) resets its count. Re-enable
// does not reset the count: the next failed start of the element locks it
// again at once.
//
// FW-S57: every lock is stored in the NVS, survives every restart and is
// lifted only by "Re-enable". One "Re-enable" on the device lifts every lock
// at once (FW-S12, E268 (3)). Each lock keeps its causes; a cause in
// kOnlyOnDevice may be lifted only on the device (failed starts, E141). A
// store that cannot be read at the start counts as "no lock stored", with a
// log entry (E268 (4)).
//
// #350 locks the CO2 valve and the main switch after "CO2 energized"
// (FW-S29) with lock() and a cause of its own.
//
// This file is part of the logic: it uses no ESP-IDF header and builds on the
// computer (E225). The hardware side keeps Stored in the NVS
// (main/lock_store.cpp).
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace logic::locks {

// The elements of FW-S19 and FW-S57 that M2 switches (E268 (3)). The values
// are stored in the NVS: fixed numbers.
enum class Element : std::uint8_t {
  kMainSwitch = 0,
  kCo2Valve = 1,
};
inline constexpr int kElementCount = 2;
inline constexpr std::uint8_t bit(Element e) {
  return static_cast<std::uint8_t>(1u << static_cast<std::uint8_t>(e));
}

// FW-S57: the causes of a lock, as bits (stored in the NVS).
enum Cause : std::uint8_t {
  kFailedStarts = 1u << 0,  // FW-S19
  kCo2Energized = 1u << 1,  // FW-S29: CO2 valve and main switch
};
inline constexpr std::uint8_t kKnownCauses = kFailedStarts | kCo2Energized;
// FW-S57, E141, E192: the causes that only the device may lift.
inline constexpr std::uint8_t kOnlyOnDevice = kFailedStarts;

// FW-S19: the note is deleted approx. 2 s after the switch-on.
inline constexpr std::uint64_t kNoteUs = 2'000'000;
// FW-S19: 3 failed starts in a row lock the element.
inline constexpr std::uint8_t kFailedStartsToLock = 3;

// What the NVS holds.
struct Stored {
  // FW-S19: the note "enable in progress", empty when there is none.
  std::optional<Element> note;
  // FW-S19: failed starts in a row, per element.
  std::array<std::uint8_t, kElementCount> failed{};
  // FW-S57: the causes of the lock, per element (0: not locked).
  std::array<std::uint8_t, kElementCount> locks{};
};

// The form in the NVS: one block, so that a write changes everything at
// once. Byte 0 the version, 1 the note (0 none, 1 + element), then the
// counts and the causes per element. The size follows kElementCount: the
// change that adds an element (the next load) must raise kVersion and still
// read version 1, so that a lock stored before the update survives it
// (FW-S57). Otherwise the old block counts as unreadable and its locks go.
inline constexpr std::uint8_t kVersion = 1;
inline constexpr std::size_t kEncodedSize = 2 + 2 * kElementCount;
using Encoded = std::array<std::uint8_t, kEncodedSize>;
Encoded encode(const Stored& stored);
// Empty when the block is not one this firmware wrote (other size or
// version, an unknown element or cause): E9, nothing is made up.
std::optional<Stored> decode(const std::uint8_t* bytes, std::size_t size);

// The NVS, on the hardware side.
class Store {
 public:
  enum class Read : std::uint8_t {
    kOk,          // `out` holds what is stored
    kEmpty,       // nothing stored yet (the first start)
    kUnreadable,  // E268 (4): cannot be read
  };
  virtual Read read(Stored& out) = 0;
  // False when it could not be written.
  virtual bool write(const Stored& stored) = 0;

 protected:
  ~Store() = default;
};

// What start() found, for the console.
struct Start {
  // E268 (4): the store could not be read: no lock, the log entry.
  bool unreadable = false;
  // FW-S19: the note was there: a failed start of this element, with the
  // count of failed starts in a row it has now.
  std::optional<Element> failed_start;
  std::uint8_t failed_count = 0;
  // FW-S19: the elements locked at this start (bits of bit()).
  std::uint8_t newly_locked = 0;
  // The store could not be written after the note was taken.
  bool write_failed = false;
};

// What one cycle did with the notes, for the console.
struct Cycle {
  // FW-S19: the note was written before the first switch-on of this element
  // (`note_written_ok` false when the NVS did not take it: the element
  // switches on all the same).
  std::optional<Element> note_written;
  bool note_written_ok = false;
  // FW-S19: the note was deleted after approx. 2 s, the switch-on counts as
  // successful.
  std::optional<Element> note_deleted;
  bool note_deleted_ok = false;

  bool any() const { return note_written.has_value() || note_deleted.has_value(); }
};

class Locks {
 public:
  explicit Locks(Store& store) : store_(store) {}

  // FW-S19, FW-S57: once at the start, before the first switch-on. Reads the
  // store, counts a failed start and locks after the third.
  Start start();

  bool locked(Element e) const { return stored_.locks[index(e)] != 0; }
  bool any() const;
  std::uint8_t causes(Element e) const { return stored_.locks[index(e)]; }
  // FW-S57: the lock of `e` may be lifted only on the device.
  bool only_on_device(Element e) const { return (causes(e) & kOnlyOnDevice) != 0; }

  // FW-S57 (for #350): locks `e` for `cause`, stored at once. False when the
  // NVS did not take it: the lock then holds until the next start. A cause
  // not in kKnownCauses is left out: add every new cause there.
  bool lock(Element e, std::uint8_t cause);

  // FW-S12, FW-S57: "Re-enable" on the device lifts every lock at once.
  // Returns the elements that were locked (bits of bit()); `stored` false
  // when the NVS did not take it (the locks are lifted until the next
  // start).
  std::uint8_t lift_all(bool& stored);

  // FW-S19: once at the start of every loop cycle. Deletes the note approx.
  // 2 s after the last switch-on of its element.
  void begin_cycle(std::uint64_t now_us, Cycle& ev);

  // FW-S19: call in every cycle in which `e` is to be on, before its output
  // is set. False while `e` is locked, or while the note of another element
  // is there and `e` has not been switched on yet in this start. Before the
  // first switch-on it writes the note. A new switch-on of `e` while its
  // note is there (e.g. the main switch after step 5 of the self-test)
  // starts the approx. 2 s again.
  bool switch_on(Element e, std::uint64_t now_us, Cycle& ev);

  // FW-S19: the note of an element is there now.
  std::optional<Element> note() const { return stored_.note; }

 private:
  static int index(Element e) { return static_cast<int>(e); }

  Store& store_;
  Stored stored_;
  // FW-S19: the elements switched on successfully in this start.
  std::array<bool, kElementCount> done_{};
  // switch_on() was called in the last cycle, and in this one.
  std::array<bool, kElementCount> on_before_{};
  std::array<bool, kElementCount> on_now_{};
  std::uint64_t note_since_us_ = 0;
};

}  // namespace logic::locks
