// A simulated NVS for the locks of FW-S19 and FW-S57 (logic/locks.h): it
// keeps the block as the NVS would, in its encoded form, so that a new
// Locks on the same store is a restart. It can refuse reading and writing.
#pragma once

#include <optional>
#include <vector>

#include "logic/locks.h"

class SimulatedLockStore final : public logic::locks::Store {
 public:
  Read read(logic::locks::Stored& out) override {
    ++reads;
    if (read_fails) return Read::kUnreadable;
    if (!block) return Read::kEmpty;
    const auto decoded = logic::locks::decode(block->data(), block->size());
    if (!decoded) return Read::kUnreadable;
    out = *decoded;
    return Read::kOk;
  }
  bool write(const logic::locks::Stored& stored) override {
    writes.push_back(stored);
    if (write_fails) return false;
    block = logic::locks::encode(stored);
    return true;
  }

  // What the NVS holds now (empty before the first write).
  std::optional<logic::locks::Stored> held() const {
    if (!block) return std::nullopt;
    return logic::locks::decode(block->data(), block->size());
  }
  std::optional<logic::locks::Element> held_note() const {
    const auto h = held();
    return h ? h->note : std::nullopt;
  }

  std::optional<logic::locks::Encoded> block;
  std::vector<logic::locks::Stored> writes;
  int reads = 0;
  bool read_fails = false;
  bool write_fails = false;
};
