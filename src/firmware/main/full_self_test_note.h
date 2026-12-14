// The note of the full self-test in the NVS (FW-S15, E143, E250): written
// before the pause of the heartbeats, with the result of GPB3 approx. 5 s
// into it. The start after the reset by the watchdog finds it and runs the
// full test (logic/main_switch.h); it is also how that restart counts as
// planned (FW-S21, E255 (3)). What the note means is decided in
// logic/full_self_test.h (E225).
#pragma once

#include <optional>

#include "logic/full_self_test.h"

namespace full_self_test_note {

// What the start found.
struct Found {
  // The note with its result, empty without a note.
  std::optional<logic::full_self_test::Result> result;
  // The note was deleted again. If not, the next restart is taken as the
  // full self-test too (E255 (3)): the console says so.
  bool deleted = false;
};

// Reads the note and deletes it, once at the start before the first loop
// cycle. A value this firmware does not know counts as a note without a
// result (E9). A NVS that cannot be opened counts as no note: the NVS is
// never erased here, on a device it holds the settings.
Found take();

// Writes and deletes the note, from the task of the loop.
logic::full_self_test::Note& note();

}  // namespace full_self_test_note
