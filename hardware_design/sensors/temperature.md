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
