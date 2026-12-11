#include "logic/mcp23017.h"

#include "pins.h"

namespace logic::mcp23017 {

namespace {

// Register addresses with IOCON at its default, i.e. IOCON.BANK = 0
// (datasheet, table 3-1): port A at the even address, port B behind it.
constexpr std::uint8_t kIodirA = 0x00;
constexpr std::uint8_t kIodirB = 0x01;
constexpr std::uint8_t kIpolA = 0x02;
constexpr std::uint8_t kIpolB = 0x03;
constexpr std::uint8_t kGpintenA = 0x04;
constexpr std::uint8_t kGpintenB = 0x05;
constexpr std::uint8_t kIocon = 0x0A;
constexpr std::uint8_t kGppuA = 0x0C;
constexpr std::uint8_t kGppuB = 0x0D;
constexpr std::uint8_t kGpioA = 0x12;
constexpr std::uint8_t kOlatA = 0x14;
constexpr std::uint8_t kOlatB = 0x15;

// With IOCON.BANK = 1 all registers move. IOCON is then at 0x05 and 0x15,
// where GPINTENB and OLATB are otherwise.
constexpr std::uint8_t kIoconIfBankSet = 0x05;
static_assert(kIoconIfBankSet == kGpintenB);
constexpr std::uint8_t kBankBit = 0x80;

constexpr std::uint16_t bit(int pin) { return static_cast<std::uint16_t>(1u << pin); }
constexpr std::uint8_t port_a(std::uint16_t pins) { return static_cast<std::uint8_t>(pins & 0xFF); }
constexpr std::uint8_t port_b(std::uint16_t pins) { return static_cast<std::uint8_t>(pins >> 8); }

// Directions of the connection table, group C, MCP23017 pinout.
constexpr std::uint16_t kInputs =
    bit(pins::mcp::kCo2SwitchFeedback) | bit(pins::mcp::kLevelSensor1) |
    bit(pins::mcp::kLevelSensor2) | bit(pins::mcp::kLeakSensor) |
    bit(pins::mcp::kWatchdogFeedback) | bit(pins::mcp::kMainSwitchFeedback);
constexpr std::uint16_t kOutputs =
    bit(pins::mcp::kCo2Valve) | bit(pins::mcp::kFogger) | bit(pins::mcp::kCirculationPumpOff) |
    bit(pins::mcp::kPeltierCool) | bit(pins::mcp::kHBridgeHeat) | bit(pins::mcp::kHBridgeEnable) |
    bit(pins::mcp::kPiezo12V) | bit(pins::mcp::kAtoPump) | bit(pins::mcp::kFertilizerPump) |
    bit(pins::mcp::kClearLockout);
static_assert((kInputs | kOutputs) == 0xFFFF && (kInputs & kOutputs) == 0,
              "every pin is either an input or an output");

// FW-S05: every output Low: all loads off, the circulation pump on.
constexpr std::uint16_t kOutputsAtStart = 0;
// FW-S05: 1 = input.
constexpr std::uint16_t kIodir = kInputs;
// FW-S05: the internal pull-ups, on at GPB0, GPB1 and GPB2 and nowhere else.
constexpr std::uint16_t kGppu = bit(pins::mcp::kLevelSensor1) | bit(pins::mcp::kLevelSensor2) |
                                bit(pins::mcp::kLeakSensor);
// FW-S05, E247: no input reads inverted.
constexpr std::uint16_t kIpol = 0;
// FW-S05: IOCON at its default.
constexpr std::uint8_t kIoconDefault = 0x00;

}  // namespace

std::uint16_t Reading::deviating_pins() const {
  return static_cast<std::uint16_t>(level_deviates | direction_deviates | pull_up_deviates |
                                    polarity_deviates);
}

bool Reading::ok() const { return bus_ok && set_up && !iocon_deviates && deviating_pins() == 0; }

bool Mcp23017::write_output_registers() {
  // Both ports even if the first one fails: switching off on one port must
  // not depend on the other.
  const bool a = bus_.write(kOlatA, port_a(target_));
  const bool b = bus_.write(kOlatB, port_b(target_));
  return a && b;
}

bool Mcp23017::set_up() {
  set_up_ = false;
  target_ = kOutputsAtStart;

  // FW-S05: first the output values. OLATB once more in front, for an
  // MCP23017 that a disturbance left with IOCON.BANK = 1: there this address
  // is IOCON, and the value 0 sets BANK back. Then the two writes behind it
  // reach OLATA and OLATB in any case.
  static_assert(port_b(kOutputsAtStart) == kIoconDefault);
  const bool bank_ok = bus_.write(kOlatB, port_b(kOutputsAtStart));
  const bool outputs_ok = write_output_registers();
  // Never a direction before all output values are in: an output could switch
  // a load on with an old value.
  if (!bank_ok || !outputs_ok) return false;

  struct Write {
    std::uint8_t reg;
    std::uint8_t value;
  };
  static constexpr Write kConfiguration[] = {
      // FW-S05: then the directions.
      {kIodirA, port_a(kIodir)},
      {kIodirB, port_b(kIodir)},
      {kIocon, kIoconDefault},
      {kGppuA, port_a(kGppu)},
      {kGppuB, port_b(kGppu)},
      // High is High at every input (connection table), and INTA is unused
      // (FW-S05): both at their default, a software restart does not reset
      // them either.
      {kIpolA, port_a(kIpol)},
      {kIpolB, port_b(kIpol)},
      {kGpintenA, 0x00},
      {kGpintenB, 0x00},
  };
  for (const Write& w : kConfiguration) {
    if (!bus_.write(w.reg, w.value)) return false;
  }
  set_up_ = true;
  return true;
}

Reading Mcp23017::read_and_compare() {
  Reading result;
  result.set_up = set_up_;

  // IOCON first, because with IOCON.BANK = 1 every other address is wrong.
  // With BANK = 0 the register read here is GPINTENB, which set_up() wrote to
  // 0. If its bit 7 turned over instead, it is reported as IOCON all the same:
  // the chip was disturbed and needs a new set-up either way.
  std::uint8_t iocon_if_bank_set = 0;
  if (!bus_.read(kIoconIfBankSet, &iocon_if_bank_set, 1)) return result;
  if ((iocon_if_bank_set & kBankBit) != 0) {
    result.bus_ok = true;
    result.iocon_deviates = true;
    return result;
  }

  const auto read_byte = [this](std::uint8_t reg, std::uint8_t& value) {
    return bus_.read(reg, &value, 1);
  };
  // Both ports in one transfer, so that they belong to the same moment.
  const auto read_ports = [this](std::uint8_t reg_a, std::uint16_t& pins) {
    std::uint8_t ports[2] = {};
    if (!bus_.read(reg_a, ports, 2)) return false;
    pins = static_cast<std::uint16_t>(ports[0] | (ports[1] << 8));
    return true;
  };
  std::uint8_t iocon = 0;
  std::uint16_t iodir = 0;
  std::uint16_t gppu = 0;
  std::uint16_t ipol = 0;
  std::uint16_t olat = 0;
  std::uint16_t gpio = 0;
  if (!read_byte(kIocon, iocon) || !read_ports(kIodirA, iodir) || !read_ports(kGppuA, gppu) ||
      !read_ports(kIpolA, ipol) || !read_ports(kOlatA, olat) || !read_ports(kGpioA, gpio)) {
    return result;
  }
  result.bus_ok = true;

  // FW-S27. OLAT is compared with the target too: if it changed by itself,
  // the pin follows it, and GPIO and OLAT agree on the wrong level.
  result.iocon_deviates = iocon != kIoconDefault;
  result.direction_deviates = static_cast<std::uint16_t>(iodir ^ kIodir);
  result.pull_up_deviates = static_cast<std::uint16_t>(gppu ^ kGppu);
  // E247: IPOL as well, on every pin. Behind an output a set bit does no harm
  // today, but nothing but a disturbance sets it.
  result.polarity_deviates = static_cast<std::uint16_t>(ipol ^ kIpol);
  result.level_deviates =
      static_cast<std::uint16_t>(((gpio ^ target_) | (olat ^ target_)) & kOutputs);

  const bool configuration_ok = set_up_ && !result.iocon_deviates && result.direction_deviates == 0 &&
                                result.pull_up_deviates == 0 && result.polarity_deviates == 0;
  if (configuration_ok) result.inputs = static_cast<std::uint16_t>(gpio & kInputs);
  return result;
}

bool Mcp23017::write_outputs(std::uint16_t levels) {
  // Without a complete set-up the directions are not known.
  if (!set_up_) return false;
  target_ = static_cast<std::uint16_t>(levels & kOutputs);
  return write_output_registers();
}

const char* pin_name(int pin) {
  switch (pin) {
    case pins::mcp::kCo2Valve: return "co2_valve";
    case pins::mcp::kFogger: return "fogger";
    case pins::mcp::kCirculationPumpOff: return "circulation_pump_off";
    case pins::mcp::kPeltierCool: return "peltier_cool";
    case pins::mcp::kHBridgeHeat: return "h_bridge_heat";
    case pins::mcp::kHBridgeEnable: return "h_bridge_enable";
    case pins::mcp::kCo2SwitchFeedback: return "co2_switch_feedback";
    case pins::mcp::kPiezo12V: return "piezo_12v";
    case pins::mcp::kLevelSensor1: return "level_sensor_1";
    case pins::mcp::kLevelSensor2: return "level_sensor_2";
    case pins::mcp::kLeakSensor: return "leak_sensor";
    case pins::mcp::kWatchdogFeedback: return "watchdog_feedback";
    case pins::mcp::kAtoPump: return "ato_pump";
    case pins::mcp::kFertilizerPump: return "fertilizer_pump";
    case pins::mcp::kMainSwitchFeedback: return "main_switch_feedback";
    case pins::mcp::kClearLockout: return "clear_lockout";
    default: return "unknown";
  }
}

}  // namespace logic::mcp23017
