// Unit tests of the MCP23017 driver against a simulated MCP23017: the set-up
// at every start (FW-S05) and the reading and comparison in every loop cycle
// (FW-S27). The expected values are written out from the requirement rows and
// the pinout of the connection table, not taken from pins.h.
#include <gtest/gtest.h>

#include <cstdint>
#include <set>
#include <string>
#include <vector>

#include "logic/mcp23017.h"
#include "simulated_mcp23017.h"

using logic::mcp23017::Mcp23017;
using logic::mcp23017::pin_name;
using logic::mcp23017::Reading;

namespace {

// Bit numbers: 0-7 = GPA0-GPA7, 8-15 = GPB0-GPB7.
constexpr int kGpa0 = 0, kGpa2 = 2, kGpa6 = 6;
constexpr int kGpb0 = 8, kGpb1 = 9, kGpb2 = 10, kGpb3 = 11, kGpb6 = 14, kGpb7 = 15;

// FW-S05: GPA0-GPA5, GPA7, GPB4, GPB5 and GPB7 are outputs.
const std::vector<int> kOutputPins = {0, 1, 2, 3, 4, 5, 7, 12, 13, 15};
const std::vector<int> kInputPins = {kGpa6, kGpb0, kGpb1, kGpb2, kGpb3, kGpb6};
constexpr std::uint16_t kAllOutputs = 0xB0BF;

constexpr std::uint16_t mask(int pin) { return static_cast<std::uint16_t>(1u << pin); }

bool is_output_value(const SimulatedMcp23017::Write& w) {
  return w.first == OLATA || w.first == OLATB;
}

// The state FW-S05 asks for after every start.
void expect_set_up(const SimulatedMcp23017& chip) {
  EXPECT_EQ(chip.reg(OLATA), 0x00);
  EXPECT_EQ(chip.reg(OLATB), 0x00);
  EXPECT_EQ(chip.reg(IODIRA), 0x40);  // input: GPA6
  EXPECT_EQ(chip.reg(IODIRB), 0x4F);  // inputs: GPB0-GPB3, GPB6
  EXPECT_EQ(chip.reg(IOCON), 0x00);
  EXPECT_EQ(chip.reg(GPPUA), 0x00);
  EXPECT_EQ(chip.reg(GPPUB), 0x07);  // GPB0, GPB1, GPB2
  EXPECT_EQ(chip.reg(IPOLA), 0x00);
  EXPECT_EQ(chip.reg(IPOLB), 0x00);
  EXPECT_EQ(chip.reg(GPINTENA), 0x00);
  EXPECT_EQ(chip.reg(GPINTENB), 0x00);
}

// A chip that is set up, with all inputs at a fixed level.
struct Running {
  SimulatedMcp23017 chip;
  Mcp23017 driver{chip};
  Running() {
    for (int pin : kInputPins) chip.set_outside(pin, false);
    EXPECT_TRUE(driver.set_up());
  }
};

void expect_no_i2c_error_and_inputs_unusable(const Reading& r) {
  EXPECT_TRUE(r.bus_ok);
  EXPECT_FALSE(r.ok());
  EXPECT_FALSE(r.inputs.has_value());
}

}  // namespace

// --- FW-S05: the set-up at every start ------------------------------------

TEST(Mcp23017SetUp, FW_S05_order_and_values_of_the_register_writes) {
  SimulatedMcp23017 chip;
  Mcp23017 driver(chip);
  ASSERT_TRUE(driver.set_up());
  const std::vector<SimulatedMcp23017::Write> expected = {
      // First the output values, all Low. OLATB once more in front for
      // IOCON.BANK = 1 (FW_S05_sets_up_whatever_the_registers_held).
      {OLATB, 0x00}, {OLATA, 0x00}, {OLATB, 0x00},
      // Then the directions.
      {IODIRA, 0x40}, {IODIRB, 0x4F},
      // Then the rest.
      {IOCON, 0x00}, {GPPUA, 0x00}, {GPPUB, 0x07},
      {IPOLA, 0x00}, {IPOLB, 0x00}, {GPINTENA, 0x00}, {GPINTENB, 0x00}};
  EXPECT_EQ(chip.writes, expected);
  expect_set_up(chip);
}

TEST(Mcp23017SetUp, FW_S05_software_restart_switches_every_load_off_first) {
  // A software restart does not reset the MCP23017: every output is still
  // High, the CO2 valve open, the circulation pump off (GPA2 High).
  Running before;
  ASSERT_TRUE(before.driver.write_outputs(kAllOutputs));
  SimulatedMcp23017& chip = before.chip;
  for (int pin : kOutputPins) ASSERT_TRUE(chip.drives_high(pin)) << pin;
  chip.writes.clear();

  Mcp23017 driver(chip);
  // All outputs are Low before anything but an output value is written.
  chip.after_write = [&chip] {
    if (is_output_value(chip.writes.back())) return;
    for (int pin : kOutputPins) EXPECT_FALSE(chip.drives_high(pin)) << pin;
  };
  ASSERT_TRUE(driver.set_up());
  expect_set_up(chip);
  for (int pin : kOutputPins) EXPECT_FALSE(chip.drives_high(pin)) << pin;
}

TEST(Mcp23017SetUp, FW_S05_no_output_goes_high_during_the_set_up) {
  // Old output values behind pins that are inputs: a direction written first
  // would switch the loads on.
  SimulatedMcp23017 chip;
  chip.disturb(OLATA, 0xFF);
  chip.disturb(OLATB, 0xFF);
  Mcp23017 driver(chip);
  chip.after_write = [&chip] {
    for (int pin = 0; pin < 16; ++pin) EXPECT_FALSE(chip.drives_high(pin)) << pin;
  };
  ASSERT_TRUE(driver.set_up());
  expect_set_up(chip);
}

TEST(Mcp23017SetUp, FW_S05_sets_up_whatever_the_registers_held) {
  // Every value of IOCON, also BANK = 1, where all addresses are different.
  // Everything else disturbed and all outputs High.
  for (int iocon = 0; iocon < 256; iocon += 2) {
    SCOPED_TRACE(iocon);
    SimulatedMcp23017 chip;
    for (int r = 0; r < kRegisterCount; ++r) chip.disturb(static_cast<Register>(r), 0xFF);
    chip.disturb(IODIRA, 0x00);
    chip.disturb(IODIRB, 0x00);
    chip.disturb(IOCON, static_cast<std::uint8_t>(iocon));
    Mcp23017 driver(chip);
    // Once anything but an output value is written, the outputs are Low. With
    // BANK = 1 the very first write reaches IOCON and sets BANK back.
    chip.after_write = [&chip] {
      if (is_output_value(chip.writes.back()) || chip.writes.size() == 1) return;
      for (int pin : kOutputPins) EXPECT_FALSE(chip.drives_high(pin)) << pin;
    };
    ASSERT_TRUE(driver.set_up());
    expect_set_up(chip);
  }
}

TEST(Mcp23017SetUp, FW_S05_failed_write_reports_and_never_writes_a_direction_too_early) {
  SimulatedMcp23017 counter;
  ASSERT_TRUE(Mcp23017(counter).set_up());
  const int transfers = counter.transfers;

  for (int failing = 0; failing < transfers; ++failing) {
    SCOPED_TRACE(failing);
    // After a software restart with old output values behind inputs.
    SimulatedMcp23017 chip;
    chip.disturb(OLATA, 0xFF);
    chip.disturb(OLATB, 0xFF);
    chip.failing_transfers = {failing};
    Mcp23017 driver(chip);
    EXPECT_FALSE(driver.set_up());
    for (int pin = 0; pin < 16; ++pin) EXPECT_FALSE(chip.drives_high(pin)) << pin;
    // Not set up: no output can be switched on.
    chip.writes.clear();
    EXPECT_FALSE(driver.write_outputs(kAllOutputs));
    EXPECT_TRUE(chip.writes.empty());
    // A second set-up without an error works.
    EXPECT_TRUE(driver.set_up());
    expect_set_up(chip);
    EXPECT_TRUE(driver.read_and_compare().ok());
  }
}

TEST(Mcp23017SetUp, FW_S05_failed_output_write_does_not_keep_the_other_port_on) {
  // One failed write at the first port must not leave the loads of the second
  // port running, and the other way round.
  for (int failing = 0; failing < 3; ++failing) {
    SCOPED_TRACE(failing);
    Running before;
    ASSERT_TRUE(before.driver.write_outputs(kAllOutputs));
    SimulatedMcp23017& chip = before.chip;
    chip.failing_transfers = {chip.transfers + failing};
    EXPECT_FALSE(Mcp23017(chip).set_up());
    // Transfers 0 and 2 are the two writes of port B, transfer 1 is port A.
    EXPECT_EQ(chip.reg(OLATB), 0x00);
    EXPECT_EQ(chip.reg(OLATA), failing == 1 ? 0xBF : 0x00);
  }
}

TEST(Mcp23017SetUp, FW_S05_dead_bus_reports_and_allows_no_output) {
  SimulatedMcp23017 chip;
  chip.dead = true;
  Mcp23017 driver(chip);
  EXPECT_FALSE(driver.set_up());
  EXPECT_FALSE(driver.write_outputs(kAllOutputs));
}

TEST(Mcp23017SetUp, FW_S05_second_set_up_switches_everything_off_again) {
  // FW-S25 sets up again while loads run.
  Running r;
  ASSERT_TRUE(r.driver.write_outputs(kAllOutputs));
  ASSERT_TRUE(r.driver.set_up());
  expect_set_up(r.chip);
  // The target is Low again as well, so the reading agrees.
  EXPECT_TRUE(r.driver.read_and_compare().ok());
}

TEST(Mcp23017SetUp, FW_S05_failed_second_set_up_allows_no_output) {
  // It worked before, then the bus died during the set-up of FW-S25.
  Running r;
  r.chip.dead = true;
  EXPECT_FALSE(r.driver.set_up());
  r.chip.dead = false;
  EXPECT_FALSE(r.driver.write_outputs(kAllOutputs));
  for (int pin : kOutputPins) EXPECT_FALSE(r.chip.drives_high(pin)) << pin;
}

TEST(Mcp23017SetUp, FW_S05_failed_set_up_is_never_read_as_fine) {
  // After a software restart the registers can still be right from before.
  // Without a complete set-up the reading must not look as if all were well:
  // here IPOL turned over too, and the wet leak sensor (GPB2) would read dry.
  for (int failing = 0; failing < 12; ++failing) {
    SCOPED_TRACE(failing);
    Running before;
    SimulatedMcp23017& chip = before.chip;
    chip.set_outside(kGpb2, true);
    chip.disturb(IPOLB, 0x04);
    chip.failing_transfers = {chip.transfers + failing};
    Mcp23017 driver(chip);
    ASSERT_FALSE(driver.set_up());
    const Reading reading = driver.read_and_compare();
    EXPECT_TRUE(reading.bus_ok);
    EXPECT_FALSE(reading.set_up);
    EXPECT_FALSE(reading.ok());
    EXPECT_FALSE(reading.inputs.has_value());
    // The next set-up makes it right.
    ASSERT_TRUE(driver.set_up());
    const Reading after = driver.read_and_compare();
    EXPECT_TRUE(after.ok());
    EXPECT_EQ(after.inputs.value_or(0), mask(kGpb2));
  }
}

// --- The outputs ----------------------------------------------------------

TEST(Mcp23017Outputs, FW_S27_every_output_is_set_alone_and_reads_back) {
  Running r;
  for (int pin : kOutputPins) {
    SCOPED_TRACE(pin);
    ASSERT_TRUE(r.driver.write_outputs(mask(pin)));
    for (int other = 0; other < 16; ++other) EXPECT_EQ(r.chip.drives_high(other), other == pin);
    EXPECT_TRUE(r.driver.read_and_compare().ok());
  }
}

TEST(Mcp23017Outputs, FW_S05_bits_of_inputs_are_never_written) {
  Running r;
  ASSERT_TRUE(r.driver.write_outputs(0xFFFF));
  EXPECT_EQ(r.chip.reg(OLATA), 0xBF);
  EXPECT_EQ(r.chip.reg(OLATB), 0xB0);
  EXPECT_TRUE(r.driver.read_and_compare().ok());
}

TEST(Mcp23017Outputs, FW_S27_failed_write_is_reported_and_seen_by_the_next_reading) {
  Running r;
  ASSERT_TRUE(r.driver.write_outputs(kAllOutputs));
  // Switching everything off, the write to port A fails: the CO2 valve stays
  // open, port B goes off all the same.
  r.chip.failing_transfers = {r.chip.transfers};
  EXPECT_FALSE(r.driver.write_outputs(0));
  EXPECT_EQ(r.chip.reg(OLATB), 0x00);
  const Reading reading = r.driver.read_and_compare();
  EXPECT_TRUE(reading.bus_ok);
  EXPECT_EQ(reading.level_deviates, 0x00BF);
  // The write to port B fails.
  ASSERT_TRUE(r.driver.write_outputs(kAllOutputs));
  r.chip.failing_transfers = {r.chip.transfers + 1};
  EXPECT_FALSE(r.driver.write_outputs(0));
  EXPECT_EQ(r.driver.read_and_compare().level_deviates, 0xB000);
}

// --- FW-S27: reading and comparing ----------------------------------------

TEST(Mcp23017Reading, FW_S27_undisturbed_chip_gives_no_deviation) {
  Running r;
  for (std::uint16_t levels : {std::uint16_t{0}, kAllOutputs, std::uint16_t{0x1005}}) {
    ASSERT_TRUE(r.driver.write_outputs(levels));
    for (int cycle = 0; cycle < 3; ++cycle) {
      const Reading reading = r.driver.read_and_compare();
      EXPECT_TRUE(reading.ok());
      EXPECT_EQ(reading.deviating_pins(), 0);
      EXPECT_FALSE(reading.iocon_deviates);
      EXPECT_TRUE(reading.inputs.has_value());
    }
  }
}

TEST(Mcp23017Reading, FW_S27_reading_writes_nothing) {
  Running r;
  r.chip.writes.clear();
  r.driver.read_and_compare();
  EXPECT_TRUE(r.chip.writes.empty());
}

TEST(Mcp23017Reading, FW_S27_every_output_pin_at_the_other_level_is_named) {
  for (int pin : kOutputPins) {
    for (std::uint16_t levels : {std::uint16_t{0}, kAllOutputs}) {
      SCOPED_TRACE(pin_name(pin));
      Running r;
      ASSERT_TRUE(r.driver.write_outputs(levels));
      r.chip.force(pin, levels == 0);
      const Reading reading = r.driver.read_and_compare();
      EXPECT_TRUE(reading.bus_ok);
      EXPECT_FALSE(reading.ok());
      EXPECT_EQ(reading.level_deviates, mask(pin));
      EXPECT_EQ(reading.deviating_pins(), mask(pin));
      // It stays reported as long as it is there, and no longer.
      EXPECT_EQ(r.driver.read_and_compare().level_deviates, mask(pin));
      r.chip.release(pin);
      EXPECT_TRUE(r.driver.read_and_compare().ok());
    }
  }
}

TEST(Mcp23017Reading, FW_S27_output_register_that_changed_by_itself_is_named) {
  // GPIO and OLAT then agree with each other, but not with what the firmware
  // wrote: e.g. the CO2 valve opens without a command.
  for (int pin : kOutputPins) {
    SCOPED_TRACE(pin_name(pin));
    Running r;
    r.chip.disturb(pin < 8 ? OLATA : OLATB, static_cast<std::uint8_t>(1u << (pin % 8)));
    ASSERT_TRUE(r.chip.drives_high(pin));
    EXPECT_EQ(r.driver.read_and_compare().level_deviates, mask(pin));
  }
}

TEST(Mcp23017Reading, FW_S27_output_register_changed_behind_a_stuck_pin_is_named) {
  Running r;
  r.chip.disturb(OLATA, 0x01);
  r.chip.force(kGpa0, false);
  EXPECT_EQ(r.driver.read_and_compare().level_deviates, mask(kGpa0));
}

TEST(Mcp23017Reading, FW_S27_every_wrong_direction_is_named) {
  for (int pin = 0; pin < 16; ++pin) {
    SCOPED_TRACE(pin_name(pin));
    Running r;
    const Register iodir = pin < 8 ? IODIRA : IODIRB;
    r.chip.disturb(iodir, static_cast<std::uint8_t>(r.chip.reg(iodir) ^ (1u << (pin % 8))));
    const Reading reading = r.driver.read_and_compare();
    expect_no_i2c_error_and_inputs_unusable(reading);
    EXPECT_EQ(reading.direction_deviates, mask(pin));
    EXPECT_EQ(reading.pull_up_deviates, 0);
    EXPECT_EQ(reading.polarity_deviates, 0);
    EXPECT_EQ(reading.deviating_pins(), mask(pin));
  }
}

TEST(Mcp23017Reading, FW_S27_every_wrong_pull_up_is_named) {
  // Among them a pull-up on GPB3, with which it could read "enabled" (E210),
  // and a missing one on GPB0, GPB1 and GPB2.
  for (int pin = 0; pin < 16; ++pin) {
    SCOPED_TRACE(pin_name(pin));
    Running r;
    const Register gppu = pin < 8 ? GPPUA : GPPUB;
    r.chip.disturb(gppu, static_cast<std::uint8_t>(r.chip.reg(gppu) ^ (1u << (pin % 8))));
    const Reading reading = r.driver.read_and_compare();
    expect_no_i2c_error_and_inputs_unusable(reading);
    EXPECT_EQ(reading.pull_up_deviates, mask(pin));
    EXPECT_EQ(reading.direction_deviates, 0);
    EXPECT_EQ(reading.polarity_deviates, 0);
    EXPECT_EQ(reading.deviating_pins(), mask(pin));
  }
}

TEST(Mcp23017Reading, FW_S27_every_inverted_pin_is_named) {
  // E247: IPOL. The simulated chip inverts the reading of an output too, so
  // an output may also be named for its level.
  for (int pin = 0; pin < 16; ++pin) {
    SCOPED_TRACE(pin_name(pin));
    Running r;
    const Register ipol = pin < 8 ? IPOLA : IPOLB;
    r.chip.disturb(ipol, static_cast<std::uint8_t>(1u << (pin % 8)));
    const Reading reading = r.driver.read_and_compare();
    expect_no_i2c_error_and_inputs_unusable(reading);
    EXPECT_EQ(reading.polarity_deviates, mask(pin));
    EXPECT_EQ(reading.direction_deviates, 0);
    EXPECT_EQ(reading.pull_up_deviates, 0);
    EXPECT_FALSE(reading.iocon_deviates);
    EXPECT_EQ(reading.deviating_pins(), mask(pin));
  }
}

TEST(Mcp23017Reading, FW_S27_inverted_leak_sensor_never_reads_dry) {
  // The row's example: the leak sensor at GPB2 is wet (High), IPOL turns it
  // over. No reading may report it dry, in every loop cycle until the next
  // set-up, and the set-up of FW-S25 makes it right.
  Running r;
  r.chip.set_outside(kGpb2, true);
  ASSERT_EQ(r.driver.read_and_compare().inputs.value_or(0), mask(kGpb2));
  r.chip.disturb(IPOLB, 0x04);
  for (int cycle = 0; cycle < 3; ++cycle) {
    const Reading reading = r.driver.read_and_compare();
    expect_no_i2c_error_and_inputs_unusable(reading);
    EXPECT_EQ(reading.polarity_deviates, mask(kGpb2));
  }
  ASSERT_TRUE(r.driver.set_up());
  const Reading after = r.driver.read_and_compare();
  EXPECT_TRUE(after.ok());
  EXPECT_EQ(after.inputs.value_or(0), mask(kGpb2));
}

TEST(Mcp23017Reading, FW_S27_every_bit_of_iocon_is_detected) {
  // Bits 1 to 7, bit 0 does not exist. Bit 7 (BANK) moves every address,
  // bit 5 (SEQOP) changes how two registers are read in one transfer.
  for (int iocon = 2; iocon < 256; iocon += 2) {
    for (std::uint16_t levels : {std::uint16_t{0}, kAllOutputs}) {
      SCOPED_TRACE(iocon);
      Running r;
      ASSERT_TRUE(r.driver.write_outputs(levels));
      r.chip.disturb(IOCON, static_cast<std::uint8_t>(iocon));
      const Reading reading = r.driver.read_and_compare();
      expect_no_i2c_error_and_inputs_unusable(reading);
      EXPECT_TRUE(reading.iocon_deviates);
      // No pin is named that has no deviation.
      EXPECT_EQ(reading.deviating_pins(), 0);
    }
  }
}

TEST(Mcp23017Reading, FW_S27_command_lost_to_a_disturbed_iocon_is_detected) {
  // IOCON turns over between a reading and the next command. With BANK = 1 the
  // command reaches other registers: "valve closed" never arrives at OLATA,
  // and the value for port B sets BANK back, so that IOCON looks right again.
  // The next reading must see either the valve or IOCON.
  for (int iocon = 2; iocon < 256; iocon += 2) {
    for (std::uint16_t before : {std::uint16_t{0}, kAllOutputs, mask(kGpa0)}) {
      for (std::uint16_t command : {std::uint16_t{0}, kAllOutputs, mask(kGpa0)}) {
        SCOPED_TRACE(iocon);
        Running r;
        ASSERT_TRUE(r.driver.write_outputs(before));
        r.chip.disturb(IOCON, static_cast<std::uint8_t>(iocon));
        ASSERT_TRUE(r.driver.write_outputs(command));
        bool as_commanded = true;
        for (int pin : kOutputPins) {
          if (r.chip.drives_high(pin) != ((command >> pin & 1) != 0)) as_commanded = false;
        }
        const Reading reading = r.driver.read_and_compare();
        ASSERT_TRUE(reading.bus_ok);
        if (!as_commanded || r.chip.reg(IOCON) != 0) {
          EXPECT_FALSE(reading.ok());
        }
      }
    }
  }
}

TEST(Mcp23017Reading, FW_S27_chip_that_reset_itself_is_detected) {
  // FC08: its outputs are inputs then, the loads off.
  Running r;
  r.chip.reset();
  const Reading reading = r.driver.read_and_compare();
  expect_no_i2c_error_and_inputs_unusable(reading);
  EXPECT_EQ(reading.direction_deviates, kAllOutputs);
  EXPECT_EQ(reading.pull_up_deviates, 0x0700);
  EXPECT_EQ(reading.polarity_deviates, 0);
}

TEST(Mcp23017Reading, FW_S27_several_deviations_are_all_named) {
  Running r;
  r.chip.force(kGpa0, true);
  r.chip.disturb(IODIRB, 0xCF);  // GPB7 as an input
  r.chip.disturb(GPPUB, 0x0F);   // pull-up on GPB3
  r.chip.disturb(IPOLB, 0x04);   // GPB2 inverted
  const Reading reading = r.driver.read_and_compare();
  EXPECT_EQ(reading.level_deviates & mask(kGpa0), mask(kGpa0));
  EXPECT_EQ(reading.direction_deviates, mask(kGpb7));
  EXPECT_EQ(reading.pull_up_deviates, mask(kGpb3));
  EXPECT_EQ(reading.polarity_deviates, mask(kGpb2));
  const std::uint16_t named = mask(kGpa0) | mask(kGpb2) | mask(kGpb3) | mask(kGpb7);
  EXPECT_EQ(reading.deviating_pins() & named, named);
}

TEST(Mcp23017Reading, FW_S27_i2c_error_is_no_deviation_and_gives_no_inputs) {
  Running counter;
  const int before = counter.chip.transfers;
  counter.driver.read_and_compare();
  const int transfers = counter.chip.transfers - before;
  ASSERT_GT(transfers, 0);

  for (int failing = 0; failing < transfers; ++failing) {
    SCOPED_TRACE(failing);
    Running r;
    r.chip.failing_transfers = {r.chip.transfers + failing};
    const Reading reading = r.driver.read_and_compare();
    EXPECT_FALSE(reading.bus_ok);
    EXPECT_FALSE(reading.ok());
    EXPECT_FALSE(reading.iocon_deviates);
    EXPECT_EQ(reading.deviating_pins(), 0);
    EXPECT_FALSE(reading.inputs.has_value());
    // FW-S25 repeats the reading once at once: it finds nothing wrong.
    EXPECT_TRUE(r.driver.read_and_compare().ok());
  }
}

TEST(Mcp23017Reading, FW_S27_dead_bus_stops_after_the_first_transfer) {
  // Each transfer on a dead bus takes its time limit, the loop must go on.
  Running r;
  r.chip.dead = true;
  const int before = r.chip.transfers;
  EXPECT_FALSE(r.driver.read_and_compare().bus_ok);
  EXPECT_EQ(r.chip.transfers - before, 1);
}

// --- The inputs -----------------------------------------------------------

TEST(Mcp23017Inputs, FW_S06_every_input_is_read_alone) {
  for (int pin : kInputPins) {
    SCOPED_TRACE(pin_name(pin));
    Running r;
    ASSERT_TRUE(r.driver.write_outputs(kAllOutputs));
    r.chip.set_outside(pin, true);
    const Reading reading = r.driver.read_and_compare();
    EXPECT_TRUE(reading.ok());  // an input is never a deviation
    ASSERT_TRUE(reading.inputs.has_value());
    EXPECT_EQ(*reading.inputs, mask(pin));
  }
}

TEST(Mcp23017Inputs, FW_S05_open_level_and_leak_sensors_read_wet) {
  // The internal pull-ups: a broken wire at GPB0, GPB1 or GPB2 reads High =
  // wet (E148).
  SimulatedMcp23017 chip;
  Mcp23017 driver(chip);
  ASSERT_TRUE(driver.set_up());
  const Reading reading = driver.read_and_compare();
  ASSERT_TRUE(reading.inputs.has_value());
  EXPECT_EQ(*reading.inputs, mask(kGpb0) | mask(kGpb1) | mask(kGpb2));
}

TEST(Mcp23017Inputs, FW_S27_stuck_output_leaves_the_inputs_usable) {
  Running r;
  r.chip.set_outside(kGpb2, true);
  r.chip.force(kGpa2, true);
  const Reading reading = r.driver.read_and_compare();
  EXPECT_FALSE(reading.ok());
  ASSERT_TRUE(reading.inputs.has_value());
  EXPECT_EQ(*reading.inputs, mask(kGpb2));
}

// --- The names ------------------------------------------------------------

TEST(Mcp23017Names, FW_S27_every_pin_has_the_name_of_its_function) {
  const std::vector<std::string> expected = {
      "co2_valve", "fogger", "circulation_pump_off", "peltier_cool", "h_bridge_heat",
      "h_bridge_enable", "co2_switch_feedback", "piezo_12v", "level_sensor_1",
      "level_sensor_2", "leak_sensor", "watchdog_feedback", "ato_pump", "fertilizer_pump",
      "main_switch_feedback", "clear_lockout"};
  for (int pin = 0; pin < 16; ++pin) EXPECT_EQ(pin_name(pin), expected[pin]);
  EXPECT_STREQ(pin_name(16), "unknown");
  EXPECT_STREQ(pin_name(-1), "unknown");
}
