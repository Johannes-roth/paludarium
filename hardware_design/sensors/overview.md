---
type: topic
status: current
description: What the device measures, with references to the individual sensors, and why they are connected over I²C.
decisions: [E34, E100, E108]
---
# Sensors

What the device measures and how the sensors are connected. What was learned about each sensor, which model is chosen and why, is in its own file (column “Details” below), the compact parts list in [hardware_design/overview](../overview.md). Which models were looked at is in the [archive](../../archive/09_sensorik_recherche.md).

## Overview: what the device measures

| Quantity | In the device? | How | Details |
|---|---|---|---|
| Water temperature | Yes, 2× (E70) | DS18B20 waterproof, each on its own GPIO, DFRobot KIT0021 | [temperature](temperature.md) |
| Conductivity (EC) | Yes, **1×** (E35) | Atlas Mini Conductivity K 1.0 Kit (E69), I²C, galvanically isolated | [conductivity](conductivity.md) |
| Water level | Yes, 2 level points | 2× optical sensor DFRobot SEN0205 | [water_level](water_level.md) |
| Leak | Yes, 1× (E79) | Adafruit 4965 in the bottom of the backpack | [hardware_design/overview](../overview.md) |
| Ambient light | Yes | VEML7700, module Adafruit 4162 (E93) | [hardware_design/overview](../overview.md) |
| Fan speed | Yes | Tach signal of the Noctua | [hardware_design/overview](../overview.md) |
| Heat-sink temperature | Yes (from stage 3) | DS18B20 on the heat sink, on the 1-Wire bus of no. 2 | [hardware_design/overview](../overview.md) |
| Current of fogger and circulation pump | Yes, 2× (E109) | INA219 modules (Adafruit 904) in the supply lines, U13 and U14 | [hardware_design/overview](../overview.md) |
| **pH** | **No** | **Weekly by hand with an external meter**, value as an entry on the platform | [ph](ph.md) |

## Interface: I²C instead of Modbus/RS485 (E34)

- **RS485 with Modbus RTU** is meant for industry, agriculture and long cable runs. Sensors of this class typically need their own supply (e.g. 10–30 V for the DFRobot SEN0708) and an RS485 transceiver at the controller. At a nano tank with cable runs of a few centimeters this brings nothing.
- **I²C** goes directly to the ESP32, several sensors share two lines, and common sensor boards (e.g. Atlas Scientific EZO) support it.
- **Two I²C buses (E108):** The first carries only the MCP23017 with the safety signals (water level, leak, watchdog, load switches). The second carries the RTC, light sensor, EZO-EC and the two current sensors. A hanging module on the second bus thus cannot block the safety signals (E100). Addresses on the second bus: light sensor 0x10, current sensors 0x40 and 0x41, EZO-EC 0x64, RTC 0x68 ([connection table](../connection_table.md), C04).
- **Avoid analog outputs:** The ADC of the ESP32 is inaccurate (see V2 in [decisions](../../project/decisions.md)). If a sensor can only do analog, then only with an external ADC.
