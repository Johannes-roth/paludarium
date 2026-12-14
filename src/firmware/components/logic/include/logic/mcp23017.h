// Driver of the MCP23017, the I/O expander on the first I²C bus: sets it up at
// every start (FW-S05), reads its inputs and compares its outputs and its
// configuration with what they should be (FW-S27), and writes its outputs.
//
// It only detects and reports. What follows from an I²C error or a deviation
// (repeat once, main switch off, free the bus, set up again, reset) is FW-S25
// and not in this file. The control loop calls read_and_compare() once in
// every loop cycle (FW-S06).
//
// This file is part of the logic: it uses no ESP-IDF header and builds on the
// computer (E225). Pins are bit numbers as in pins.h: 0-7 = GPA0-GPA7,
// 8-15 = GPB0-GPB7. A set of pins is a mask with these bits.
#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>

namespace logic::mcp23017 {

// The registers of the one MCP23017, over I²C. Each call is one transfer and
// must return within a short time, also on a dead bus.
class RegisterBus {
 public:
  // True only if the MCP23017 acknowledged the whole transfer.
  virtual bool write(std::uint8_t reg, std::uint8_t value) = 0;
  // Reads `count` registers from `first_reg` on. On false `values` is not
  // used.
  virtual bool read(std::uint8_t first_reg, std::uint8_t* values, std::size_t count) = 0;

 protected:
  ~RegisterBus() = default;
};

// What one reading of the MCP23017 found (FW-S27).
struct Reading {
  // Every register was read. False: an I²C error, nothing else here counts.
  bool bus_ok = false;

  // The last set_up() succeeded. False: the registers may still hold old
  // values that a reading cannot see all of (e.g. GPINTEN is not compared),
  // so the reading is never ok().
  bool set_up = false;

  // IOCON is not at its default (FW-S05).
  bool iocon_deviates = false;
  // Outputs that do not have the level the firmware last wrote: the pin
  // (GPIO) or the output register (OLAT).
  std::uint16_t level_deviates = 0;
  // Pins with the wrong direction (IODIR).
  std::uint16_t direction_deviates = 0;
  // Pins whose internal pull-up is on and must be off, or the other way
  // round (GPPU).
  std::uint16_t pull_up_deviates = 0;
  // Pins whose input reads inverted (IPOL, E247): e.g. a wet leak sensor
  // would read dry.
  std::uint16_t polarity_deviates = 0;

  // The levels of the inputs, 1 = High, the bits of the outputs are 0. Empty
  // when they cannot be trusted: after an I²C error, without a complete
  // set-up or with a wrong configuration (e.g. with a pull-up on GPB3 it can
  // read "enabled", E210, with IPOL set at GPB2 a wet leak reads dry, E247).
  std::optional<std::uint16_t> inputs;

  // Every pin with a deviation, to name them in the alarm (FW-S27).
  std::uint16_t deviating_pins() const;
  // Set up, read completely and without a deviation.
  bool ok() const;
};

class Mcp23017 {
 public:
  explicit Mcp23017(RegisterBus& bus) : bus_(bus) {}

  // FW-S05: sets up the MCP23017, whatever state it is in: all loads off and
  // the circulation pump on, then the directions, then the rest. Returns
  // false on an I²C error: then it is not set up, and write_outputs() does
  // nothing until a later set_up() succeeds. True means only that every write
  // was acknowledged, read_and_compare() shows whether it took effect.
  bool set_up();

  // FW-S27: one reading, for every loop cycle. Stops at the first I²C error.
  Reading read_and_compare();

  // Sets all outputs at once, 1 = High. The bits of the inputs are ignored.
  // GPA2 is inverted: High switches the circulation pump off (E95). Returns
  // false on an I²C error or when the MCP23017 is not set up. After an error
  // the next reading reports every output that does not have its new level.
  bool write_outputs(std::uint16_t levels);

  // The levels the outputs should have (1 = High, the bits of the inputs
  // are 0): the last write_outputs(), every load off after set_up(). A reading that
  // is ok() shows them at the pins (FW-S27), e.g. the target of the CO2
  // valve for FW-S29.
  std::uint16_t target() const { return target_; }

 private:
  bool write_output_registers();

  RegisterBus& bus_;
  // The levels the outputs should have.
  std::uint16_t target_ = 0;
  bool set_up_ = false;
};

// The name of a pin for the console and the log, e.g. "co2_valve", "unknown"
// for a number above 15.
const char* pin_name(int pin);

}  // namespace logic::mcp23017
