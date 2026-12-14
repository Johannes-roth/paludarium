#include "logic/locks.h"

namespace logic::locks {

Encoded encode(const Stored& stored) {
  Encoded out{};
  out[0] = kVersion;
  out[1] = stored.note ? static_cast<std::uint8_t>(1 + static_cast<std::uint8_t>(*stored.note)) : 0;
  for (int i = 0; i < kElementCount; ++i) {
    out[2 + i] = stored.failed[i];
    out[2 + kElementCount + i] = stored.locks[i];
  }
  return out;
}

std::optional<Stored> decode(const std::uint8_t* bytes, std::size_t size) {
  // E9: only a block this firmware wrote counts.
  if (bytes == nullptr || size != kEncodedSize || bytes[0] != kVersion) return std::nullopt;
  Stored out;
  if (bytes[1] > kElementCount) return std::nullopt;
  if (bytes[1] != 0) out.note = static_cast<Element>(bytes[1] - 1);
  for (int i = 0; i < kElementCount; ++i) {
    out.failed[i] = bytes[2 + i];
    const std::uint8_t causes = bytes[2 + kElementCount + i];
    if ((causes & ~kKnownCauses) != 0) return std::nullopt;
    out.locks[i] = causes;
  }
  return out;
}

Start Locks::start() {
  Start ev;
  Stored read;
  switch (store_.read(read)) {
    case Store::Read::kOk: stored_ = read; break;
    case Store::Read::kEmpty: stored_ = Stored{}; break;
    case Store::Read::kUnreadable:
      // E268 (4): no lock stored, with the log entry. Without a readable
      // store there is no note either: no failed start can be counted.
      stored_ = Stored{};
      ev.unreadable = true;
      return ev;
  }
  if (!stored_.note) return ev;
  // FW-S19, E268 (1): the note is still there: a failed start of this
  // element, whatever the reset reason.
  const Element e = *stored_.note;
  stored_.note.reset();
  std::uint8_t& count = stored_.failed[index(e)];
  if (count < UINT8_MAX) ++count;
  ev.failed_start = e;
  ev.failed_count = count;
  if (count >= kFailedStartsToLock && (stored_.locks[index(e)] & kFailedStarts) == 0) {
    // FW-S19: exactly this element is locked (FW-S57).
    stored_.locks[index(e)] |= kFailedStarts;
    ev.newly_locked = bit(e);
  }
  ev.write_failed = !store_.write(stored_);
  return ev;
}

bool Locks::any() const {
  for (const std::uint8_t causes : stored_.locks) {
    if (causes != 0) return true;
  }
  return false;
}

bool Locks::lock(Element e, std::uint8_t cause) {
  // Only the causes decode() knows: an unknown bit would make the whole
  // block unreadable at the next start and lose every lock with it.
  stored_.locks[index(e)] |= cause & kKnownCauses;
  return store_.write(stored_);
}

std::uint8_t Locks::lift_all(bool& stored) {
  std::uint8_t lifted = 0;
  for (int i = 0; i < kElementCount; ++i) {
    if (stored_.locks[i] != 0) lifted |= bit(static_cast<Element>(i));
    stored_.locks[i] = 0;
  }
  // FW-S19: the count of failed starts stays: only a successful switch-on
  // resets it.
  stored = lifted == 0 || store_.write(stored_);
  return lifted;
}

void Locks::begin_cycle(std::uint64_t now_us, Cycle& ev) {
  on_before_ = on_now_;
  on_now_ = {};
  if (!stored_.note || now_us - note_since_us_ < kNoteUs) return;
  // FW-S19: approx. 2 s after the switch-on the note goes, the switch-on
  // was successful and resets the count of its element.
  const Element e = *stored_.note;
  stored_.note.reset();
  stored_.failed[index(e)] = 0;
  done_[index(e)] = true;
  ev.note_deleted = e;
  ev.note_deleted_ok = store_.write(stored_);
}

bool Locks::switch_on(Element e, std::uint64_t now_us, Cycle& ev) {
  const int i = index(e);
  if (locked(e)) return false;
  if (done_[i]) {
    on_now_[i] = true;
    return true;
  }
  if (stored_.note) {
    // FW-S19: one after the other.
    if (*stored_.note != e) return false;
    // A new switch-on while the note is there starts the approx. 2 s again.
    if (!on_before_[i]) note_since_us_ = now_us;
    on_now_[i] = true;
    return true;
  }
  // FW-S19: the note before the first switch-on. If the NVS does not take
  // it, the element switches on all the same (E268 (4): a NVS that cannot
  // be written cannot keep the note either), with the log entry.
  stored_.note = e;
  note_since_us_ = now_us;
  ev.note_written = e;
  ev.note_written_ok = store_.write(stored_);
  on_now_[i] = true;
  return true;
}

}  // namespace logic::locks
