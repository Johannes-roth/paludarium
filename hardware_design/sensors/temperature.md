---
type: topic
status: current
description: Water temperature with two DS18B20 (DFRobot KIT0021), the findings on accuracy and calibration, and the mounting.
decisions: [E70, E179]
---
# Temperature

## Findings

- **±0.5 °C for the DS18B20 sounds bad, but is not critical.** It is the *worst-case* tolerance of the chip over the range −10 to +85 °C. For the animals it does not matter whether the tank is at 22.0 or 22.4 °C. What matters is **stability and repeatability**, and those are good. Resolution: 0.0625 °C at 12 bit.
- **The real catch:** The safety rule disables heating if the probes disagree ([FW-S31](../../software_design/requirements/firmware.md#fw-s31)). Two DS18B20 that are each off by ±0.5 °C may, according to the datasheet, differ by up to 1.0 °C, enough to trip the rule. That would cause false trips. **Solution:** a one-time **offset calibration at commissioning** (both probes side by side in the tank, store the deviations as corrections, procedure in E179). After that they are typically a few hundredths apart. If they differ by more than approx. 1 °C, at least one is outside its tolerance, and the device rejects the calibration so that the defect stays visible (E216).
- **PT1000 is hardly more accurate at 22 °C.** Class B to IEC 60751 means ±(0.3 + 0.005 · T) °C, so at 22 °C about ±0.41 °C. The ±0.3 °C from Atlas apply at 0 °C. On top of that, a PT1000 needs analog evaluation and an ADC channel.
- **A shared 1-Wire bus is a shared point of failure:** If both DS18B20 hang on the same GPIO, a short circuit or a defective probe brings the bus down and with it both values. Remedy: each DS18B20 on its **own GPIO**.
- **Only one measuring principle, catch common faults (E70):** Both probes are DS18B20 on the same supply. After a voltage dip a DS18B20 reports exactly 85.0 °C (start value of its register), on read errors −127 °C, in the unfavorable case both at the same time. Then they would agree, and the control would take a normal tank for too hot and might cool. That is why the firmware discards exactly these values and every reading with a wrong checksum (CRC) ([FW-S30](../../software_design/requirements/firmware.md#fw-s30)). Against both slipping out together, separate mounting helps (see Result).
- **Fake DS18B20** are common in cheap probes and partly less accurate. Buy from known retailers.

## Chosen: 2× DFRobot DS18B20

Chosen is the DFRobot KIT0021: stainless steel sleeve 6 × 35 mm, ±0.5 °C (−10 to +85 °C), 90 cm cable, adapter with pull-up. The candidates looked at (as of 18 October 2026) are in the [archive](../../archive/09_sensorik_recherche.md#temperatur).

## Result

| Probe | Principle | Interface | Role |
|---|---|---|---|
| DS18B20 no. 1 | Digital, 1-Wire | Own GPIO | Control, temperature compensation EC |
| DS18B20 no. 2 | Digital, 1-Wire | Own GPIO | Redundancy |

No third value, no 2-out-of-3 logic: on disagreement or failure, heating is disabled (E70, V50).

**Mounting:** Both probes at **different places**, both safely below the lowest water level (below the ATO start point). Otherwise they measure air together if they slip out together. Not directly next to the pipes or the heater ([cooling](../actuators/cooling.md)). Concrete places and the comparison with a reference thermometer before installation: issues [#221](https://github.com/Johannes-roth/paludarium/issues/221) and [#153](https://github.com/Johannes-roth/paludarium/issues/153). **No reference thermometer has to be bought:** both probes in stirred ice water (crushed ice, just covered with water, wait until the value stands still) must show 0 °C ± 0.5 °C (tolerance of the DS18B20 by its datasheet), and next to each other in water at approx. 25 °C they may differ by at most 1 °C ([FW-O12](../../software_design/requirements/firmware.md#fw-o12) then aligns them). A cheap thermometer is not more accurate.

## Sources

Read on 21.12.2026 (issue [#356](https://github.com/Johannes-roth/paludarium/issues/356)).

- [DFRobot KIT0021](https://www.dfrobot.com/product-1354.html) (product page) and [wiki KIT0021](https://wiki.dfrobot.com/kit0021/): probe ±0.5 °C from −10 to +85 °C, range −55 to 125 °C, 9 to 12 bit, cable 90 cm and 4 mm thick, sleeve 6 × 35 mm, sensor 3.0–5.5 V. In the kit is the adapter DFR0055 (“Terminal sensor adapter”), its pull-up “can be enabled via a jumper cap”. Wire colors: type A red VCC, black GND, yellow DATA; type B red VCC, green DATA, GND black (wiki) or yellow (product page): check on the probe before wiring.
- [Schematic of the adapter, V3](https://dfimg.dfrobot.com/wiki/17501/DFR0055_terminal-sensor-adapter-module_schematics_v1.0.pdf) (DFRobot, 11.07.2013, linked from the [wiki DFR0055](https://wiki.dfrobot.com/dfr0055/)): only passive parts. J1 (PH 3-pin, the Gravity socket) and J2 (screw terminal 3-pin) are connected pin by pin. Pin 1 (the signal) has **10 kΩ** to pin 2 and **10 kΩ** to pin 3, each through a position of the jumper JP1. So the jumper decides whether the 10 kΩ pulls the signal up or down. Which of pin 2 and 3 is + is not marked in the schematic. Without active parts the adapter works at 3.3 V as well, although the wiki of the DFR0055 names “+5 V”. The wiki of the DFR0055 V2.0 describes the same two 10 kΩ without a jumper; taken literally, the signal would sit at half the supply and 1-Wire would not work. Probably the same board as in the schematic V3, which that wiki page links: on the part, signal → + must show approx. 10 kΩ and signal → − open.
- **Differs from the concept:** the connection table had assumed 4.7 kΩ on the adapter. Whether 10 kΩ at 3.3 V is enough for the 1-Wire bus with 90 cm of cable is in [open_questions](../../project/open_questions.md) (“Device and hardware”). **Unchecked:** which version of the adapter is in the delivered kits, and the jumper position: check on the part.
