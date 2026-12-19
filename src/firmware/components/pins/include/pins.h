// GENERATED FILE, do not edit by hand.
// Made by src/firmware/tools/gen_pins.py from hardware_design/assembly_plan/connections.json.
// It carries no date, so that only a change to a pin, its priority or its
// function makes it stale. After a change to the table run build.py, then gen_pins.py, and
// commit both (issue #237).
//
// Every constant names its row of the connection table and its priority, the
// stage from which its part is built. What applies to parts not built yet is
// FW-H01, what applies to every MCP23017 output at every start is FW-S05.

#pragma once

namespace pins {

// ESP32-S3 GPIO numbers (connection table, group C, ESP32 pinout).
// B07 · Prio 2 · J1-8 · Main switch enable (Q2)
inline constexpr int kMainSwitchEnable = 15;
// B10 · Prio 2 · J1-9 · Heartbeat to the watchdog
inline constexpr int kWatchdogHeartbeat = 16;
// C02 · Prio 2 · J1-12 · I²C-1 SDA (MCP23017 only)
inline constexpr int kI2c1Sda = 8;
// C03 · Prio 2 · J1-15 · I²C-1 SCL (MCP23017 only)
inline constexpr int kI2c1Scl = 9;
// C07 · Prio 2 · J1-4 · I²C-2 SDA (RTC, light sensor, EZO-EC, current sensors)
inline constexpr int kI2c2Sda = 4;
// C08 · Prio 2 · J1-5 · I²C-2 SCL
inline constexpr int kI2c2Scl = 5;
// D01 · Prio 1 · J3-2 · Matrix R1 (blue on this panel)
inline constexpr int kMatrixR1 = 43;
// D02 · Prio 1 · J3-14 · Matrix G1
inline constexpr int kMatrixG1 = 0;
// D03 · Prio 1 · J3-15 · Matrix B1 (red on this panel)
inline constexpr int kMatrixB1 = 45;
// D07 · Prio 1 · J3-17 · Matrix A (row clock)
inline constexpr int kMatrixA = 47;
// D08 · Prio 1 · J3-16 · Matrix B (rows off); on the delivered clones also the data input of the RGB LED (E237)
inline constexpr int kMatrixB = 48;
// D09 · Prio 1 · J3-5 · Matrix C (row data)
inline constexpr int kMatrixC = 2;
// D12 · Prio 1 · J3-6 · Matrix CLK
inline constexpr int kMatrixClk = 42;
// D13 · Prio 1 · J3-7 · Matrix LAT
inline constexpr int kMatrixLat = 41;
// D14 · Prio 1 · J3-8 · Matrix OE
inline constexpr int kMatrixOe = 40;
// E02 · Prio 2 · J1-16 · Encoder A
inline constexpr int kEncoderA = 10;
// E03 · Prio 2 · J1-17 · Encoder B
inline constexpr int kEncoderB = 11;
// E04 · Prio 2 · J1-18 · Encoder push button
inline constexpr int kEncoderButton = 12;
// E08 · Prio 2 · J1-10 · Piezo (Q5)
inline constexpr int kPiezo = 17;
// F01 · Prio 4 · J1-19 · 1-Wire bus 1: DS18B20 no. 1
inline constexpr int kOneWireBus1 = 13;
// F02 · Prio 4 · J1-20 · 1-Wire bus 2: DS18B20 no. 2, heat-sink sensor
inline constexpr int kOneWireBus2 = 14;
// G23 · Prio 4 · J1-6 · ATO pump, servo signal
inline constexpr int kAtoPumpServo = 6;
// G29 · Prio 4 · J1-7 · Fertilizer pump, servo signal
inline constexpr int kFertilizerPumpServo = 7;
// G33 · Prio 6 · J3-18 · Heater gate (M4)
inline constexpr int kHeaterGate = 21;
// G41 · Prio 6 · J3-4 · Fan PWM (Q13)
inline constexpr int kFanPwm = 1;
// G42 · Prio 6 · J3-9 · Fan tach
inline constexpr int kFanTach = 39;

// GPIOs without a connection (spare or not usable, as the table says):
//   GPIO3: free (spare, strapping pin, E182)
//   GPIO18: free (spare, High pulse at power-up, E182)
//   GPIO19: USB D−
//   GPIO20: USB D+
//   GPIO35: not usable (octal PSRAM)
//   GPIO36: not usable (octal PSRAM)
//   GPIO37: not usable (octal PSRAM, E108)
//   GPIO38: not used (RGB LED on the original board; on the delivered clones it sits on GPIO48, E182, E237)
//   GPIO44: not used (USB-UART converter)
//   GPIO46: free (spare, strapping pin, no pull-up, E182)

// MCP23017 pins as bit numbers: 0-7 = GPA0-GPA7, 8-15 = GPB0-GPB7
// (connection table, group C, MCP23017 pinout).
namespace mcp {
// G03 · Prio 2 · GPA0 · Output · CO2 valve, gate (M1), without signal: R38 → off
inline constexpr int kCo2Valve = 0;
// G09 · Prio 3 · GPA1 · Output · Fogger, gate (M2), without signal: R39 → off
inline constexpr int kFogger = 1;
// G15 · Prio 3 · GPA2 · Output · Circulation pump off (Q8), High = pump off, without signal: R42 → pump on
inline constexpr int kCirculationPumpOff = 2;
// G37 · Prio 6 · GPA3 · Output · Peltier on, gate (M5), both directions (E273), without signal: R56 → off
inline constexpr int kPeltierCool = 3;
// G39 · Prio 6 · GPA4 · Output · Peltier direction: relay K1 over Q14, High = heat (stage 4, E273), without signal: R58 → cool
inline constexpr int kHBridgeHeat = 4;
// G40 · Prio 6 · GPA5 · Output · spare (E273), held Low, without signal: nothing hangs on it
inline constexpr int kHBridgeEnable = 5;
// G48 · Prio 2 · GPA6 · Input · Feedback CO2 switch: CO2− via divider, High = valve unpowered, without signal: R66 → Low
inline constexpr int kCo2SwitchFeedback = 6;
// E11 · Prio – · GPA7 · Output only · spare (E276), held Low, without signal: nothing hangs on it
inline constexpr int kPiezo12V = 7;
// F10 · Prio 4 · GPB0 · Input · Level sensor 1 (target level), High = wet, without signal: Pull-up → “wet”
inline constexpr int kLevelSensor1 = 8;
// F11 · Prio 4 · GPB1 · Input · Level sensor 2 (overfill protection), High = wet, without signal: Pull-up → “wet”
inline constexpr int kLevelSensor2 = 9;
// F12 · Prio 4 · GPB2 · Input · Leak sensor, High = wet, without signal: internal pull-up → “wet”
inline constexpr int kLeakSensor = 10;
// B09 · Prio 2 · GPB3 · Input · Watchdog feedback, High = enables, without signal: R8 → “not enabled”
inline constexpr int kWatchdogFeedback = 11;
// G21 · Prio 4 · GPB4 · Output · ATO pump, switch (Q10), High = on, without signal: R46 → off
inline constexpr int kAtoPump = 12;
// G27 · Prio 4 · GPB5 · Output · Fertilizer pump, switch (Q12), High = on, without signal: R52 → off
inline constexpr int kFertilizerPump = 13;
// B20 · Prio 2 · GPB6 · Input · Feedback main switch: +12V_SW via divider, High = on, without signal: R64 → Low
inline constexpr int kMainSwitchFeedback = 14;
// B11 · Prio 2 · GPB7 · Output only · Clear the lockout → ATtiny PB0, without signal: R15 → nothing
inline constexpr int kClearLockout = 15;
}  // namespace mcp

}  // namespace pins
