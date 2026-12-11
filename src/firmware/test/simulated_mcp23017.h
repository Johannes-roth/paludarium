// A simulated MCP23017 for the unit tests, written from its datasheet
// (Microchip DS20001952, chapter 3), not from the driver: 22 registers, the
// two address layouts of IOCON.BANK, the address pointer with IOCON.SEQOP,
// pins that follow OLAT, IODIR, GPPU and IPOL. Faults of the bus and of the
// pins can be set.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <set>
#include <utility>
#include <vector>

#include "logic/mcp23017.h"

// The registers by their address with IOCON.BANK = 0.
enum Register : std::uint8_t {
  IODIRA = 0x00, IODIRB, IPOLA, IPOLB, GPINTENA, GPINTENB, DEFVALA, DEFVALB,
  INTCONA, INTCONB, IOCON, IOCON_MIRROR, GPPUA, GPPUB, INTFA, INTFB,
  INTCAPA, INTCAPB, GPIOA, GPIOB, OLATA, OLATB, kRegisterCount
};

class SimulatedMcp23017 final : public logic::mcp23017::RegisterBus {
 public:
  using Write = std::pair<std::uint8_t, std::uint8_t>;  // register, value

  SimulatedMcp23017() { reset(); }

  // Power-on or RESET Low: all pins are inputs, everything else is 0. A
  // software restart of the ESP32 does not do this.
  void reset() {
    regs_.fill(0);
    regs_[IODIRA] = regs_[IODIRB] = 0xFF;
  }

  // --- The bus ------------------------------------------------------------

  bool write(std::uint8_t reg, std::uint8_t value) override {
    if (!transfer_arrives()) return false;
    const int target = decode(reg);
    if (target >= 0) {
      writes.emplace_back(static_cast<std::uint8_t>(target), value);
      store(target, value);
    }
    if (after_write) after_write();
    return true;
  }

  bool read(std::uint8_t first_reg, std::uint8_t* values, std::size_t count) override {
    if (!transfer_arrives()) return false;
    std::uint8_t address = first_reg;
    for (std::size_t i = 0; i < count; ++i) {
      const int source = decode(address);
      values[i] = source >= 0 ? load(source) : 0;
      address = next(address);
    }
    return true;
  }

  // --- What the tests look at ---------------------------------------------

  std::uint8_t reg(Register r) const { return regs_[r]; }
  // Changes a register past the bus, as a disturbance does.
  void disturb(Register r, std::uint8_t value) { store(r, value); }

  bool is_output(int pin) const { return (regs_[IODIRA + pin / 8] >> (pin % 8) & 1) == 0; }
  // The level at the pin.
  bool level(int pin) const {
    const auto forced = forced_.find(pin);
    if (forced != forced_.end()) return forced->second;
    if (is_output(pin)) return regs_[OLATA + pin / 8] >> (pin % 8) & 1;
    const auto outside = outside_.find(pin);
    if (outside != outside_.end()) return outside->second;
    return regs_[GPPUA + pin / 8] >> (pin % 8) & 1;  // open: only the pull-up
  }
  // What a load sees: High only if the pin drives it, otherwise its resistor
  // on the board holds it Low.
  bool drives_high(int pin) const { return is_output(pin) && level(pin); }

  // A pin held at a level whatever the MCP23017 does (driver faulty, short).
  void force(int pin, bool high) { forced_[pin] = high; }
  void release(int pin) { forced_.erase(pin); }
  // The level from outside at an input. Without one it is open.
  void set_outside(int pin, bool high) { outside_[pin] = high; }

  // Every write that arrived, with the register it really reached.
  std::vector<Write> writes;
  // Called after every write that arrived.
  std::function<void()> after_write;
  // Number of transfers so far, and which of them fail (the first is 0).
  int transfers = 0;
  std::set<int> failing_transfers;
  bool dead = false;

 private:
  bool transfer_arrives() { return failing_transfers.count(transfers++) == 0 && !dead; }

  bool bank() const { return regs_[IOCON] & 0x80; }
  bool byte_mode() const { return regs_[IOCON] & 0x20; }  // SEQOP = 1

  // The register behind an address, -1 for an address without one.
  int decode(std::uint8_t address) const {
    int r = address;
    if (bank()) {
      if ((address & 0x0F) > 0x0A || address > 0x1A) return -1;
      r = (address & 0x0F) * 2 + (address >> 4);
    }
    if (r >= kRegisterCount) return -1;
    return r == IOCON_MIRROR ? IOCON : r;
  }

  std::uint8_t next(std::uint8_t address) const {
    if (!byte_mode()) return static_cast<std::uint8_t>(address + 1);
    return bank() ? address : static_cast<std::uint8_t>(address ^ 1);
  }

  void store(int r, std::uint8_t value) {
    switch (r) {
      case GPIOA: regs_[OLATA] = value; return;  // writing GPIO writes OLAT
      case GPIOB: regs_[OLATB] = value; return;
      case INTFA: case INTFB: case INTCAPA: case INTCAPB: return;  // read only
      case IOCON: regs_[IOCON] = value & 0xFE; return;  // bit 0 does not exist
      default: regs_[r] = value;
    }
  }

  std::uint8_t load(int r) const {
    if (r != GPIOA && r != GPIOB) return regs_[r];
    const int port = r - GPIOA;
    std::uint8_t value = 0;
    for (int i = 0; i < 8; ++i) {
      if (level(port * 8 + i)) value = static_cast<std::uint8_t>(value | 1u << i);
    }
    return value ^ regs_[IPOLA + port];
  }

  std::array<std::uint8_t, kRegisterCount> regs_{};
  std::map<int, bool> forced_;
  std::map<int, bool> outside_;
};
