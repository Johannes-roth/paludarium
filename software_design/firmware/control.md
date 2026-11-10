---
type: topic
status: current
description: Control of cooling, heating, ATO, CO2, circulation pump and conductivity with the interlocks and safety rules that always apply.
decisions: [E30, E31, E33, E35, E58, E70, E71, E97, E105, E106, E160, E163, E176, E179]
---
# Control

## Summer: cooling
In stage 3 a D4184 switches the Peltier on and off (E97), from stage 4 the H-bridge in the direction “cooling” ([project_plan](../../project/project_plan.md)). On/off control with hysteresis: on above 23.0 °C, off at 22.0 °C (starting values, E163). The firmware logs the run time per cooling cycle, there is no time limit (E162). The fan speed follows the heat-sink temperature via PWM. The Peltier is **only switched on and off, not dimmed via PWM**: Fast thermal cycles are the main wear mechanism of Peltier elements, few long cycles spare it.

## Winter: heating
Primarily via the heater (1–2× Nissō Super Mini, E71, [heating](../../hardware_design/actuators/heating.md)), same hysteresis logic: on below 21.5 °C, off from 22.0 °C (starting values, E163). The heater has a fixed built-in thermostat (26 °C ± 2.5 °C). The target temperature therefore stays **well below 23.5 °C**, otherwise it switches itself off, and the diagnosis “Heating has no effect” reports a fault that does not exist. **The on-time is logged:** On the side it measures the real heat demand (on-time × heating power = heat loss of the tank) and shows whether a second heater is needed ([project_plan](../../project/project_plan.md), “Temperature stage plan”). Peltier heating as backup (from stage 4): H-bridge in the direction “heating”, Noctua at minimum speed. When the current direction changes, a **dead time of approx. 5 minutes without power** applies, so that the temperature gradient in the element can level out. This avoids mechanical stress on the internal solder joints.

## ATO (refilling)
Sensor 1 starts and stops, sensor 2 is the overfill protection (E31, E160). The values are starting values, checked on the tank ([open_questions](../../project/open_questions.md)):
- Sensor 1 (target level) dry without a break for **60 s** → peristaltic pump runs until sensor 1 is wet again without a break for **10 s**. The long time for “dry” keeps steps on the floor and waves from starting a refill.
- Sensor 2 (overfill protection) wet for 10 s → pump hard off, alarm.
- At most **150 ml per refill operation** (run time from the calibrated flow, E54) and **600 ml per day** (E161).

**Further rules** (from the research on the pump, pump and drive in [dosing_pumps](../../hardware_design/actuators/dosing_pumps.md)):
- **Limit per operation reached:** an **error state that must be cleared manually** (at the encoder or in the web app, E53), instead of just a warning. **Limit per day reached:** the pump stops, warning.
- **No refill operation for 2 days:** warning “Clean the level sensor” (E161).
- **Wait time** of at least 15 minutes between two fill operations.
- **No refilling during quiet hours** (pump noise in the bedroom), until the test of the pump volume allows it (E164). The buffer between the sensors covers the night.
- **Plausibility:** lower sensor dry, upper wet → defect, disable the pump.
- **Servo signal only in the forward and stop range** (≤ 1600 µs), reverse is disabled in the firmware.

## CO2
- **Purely time-controlled:** The solenoid valve opens and closes according to the daily schedule (see daily rhythm in [operation](operation.md)). The needle valve sets the amount.
- **No feedback loop**, because there is no pH sensor in the device (E33, see [ph](../../hardware_design/sensors/ph.md)). Whether the dosing is right is shown by the weekly manual measurement. The needle valve is set so that even continuous operation is harmless (E155, [safety](safety.md)).

## Circulation pump
Always runs, except in maintenance mode. Its safe state is “on”: Without an active signal from the firmware it runs, it is switched off only actively (E58, hardware in [hardware_design/overview](../../hardware_design/overview.md)).

## Conductivity
Measurement only, no control depends on it (E35). The firmware regularly sends the EZO-EC the temperature of DS18B20 no. 1, if that one fails the temperature of no. 2, for temperature compensation (E69, E70). If both fail, the conductivity is marked as “uncertain”.

## Interlocks and safety rules
- Heating is disabled if the temperature sensors disagree by more than approx. 1 °C or one of them fails. Prerequisite: a one-time **offset calibration** of all probes at commissioning (procedure in E179), otherwise the ±0.5 °C tolerance of the DS18B20 triggers the rule already in normal operation (see [temperature](../../hardware_design/sensors/temperature.md)). There are only two probes, no 2-out-of-3 logic (E70).
- A DS18B20 value of exactly 85.0 °C (start-up value after a voltage dip) or −127 °C (read error), as well as every measurement with a wrong checksum (CRC), counts as invalid and is treated like a failed probe (E70).
- **In the component test** these interlocks and cut-offs stay active, the part is only switched without the control (E176).
- Peltier heating and heater are interlocked against each other. From stage 3 the same applies to heater and cooler: **never at the same time** (E163). The device accepts the switching points from the web app only in the order heater on < heater off ≤ cooler off < cooler on.
- **Fogger ⟷ Peltier interlock: only in reserve** (E30). The power supply GST220A12 does not need it ([power_supply](../../hardware_design/power_supply.md), “Current demand”). Stays in the firmware as an option: During a fog session the Peltier pauses. Thanks to the inertia of the water, the temperature moves only by tenths of a degree in those few minutes.
- **Upper limit of the water temperature** (E105): Above 27 °C heater and CO2 are disabled, alarm. The main switch goes off, unless cooling is running at that moment. If the water does not get cooler within one hour with that, the cause is the room: The main switch may turn on again and stays on until the water has been below 26 °C. The heater stays disabled until below 26 °C. **The fogger is never disabled**, it is only off while the main switch is off. Catches a shorted heater or fogger switch ([failure analysis](../../hardware_design/failure_analysis.md), MA8).
- **Stuck Peltier** (E106, from stage 3): If the Peltier is off, the fan also stands still after the run-on. If the heat sink still gets hot (above approx. 50 °C), the Peltier is running unintentionally: main switch off, alarm.
- **Peltier after a start** (E153): After every start of the firmware the Peltier switches on only after the dead time of approx. 5 min, as for a change of direction. Flickering power thus does not create fast thermal cycles.
- **Main switch only where the own switch is not enough** (E151): The list of cases is in [watchdog_main_switch](../../hardware_design/watchdog_main_switch.md#who-switches-off). Otherwise only the affected function is disabled (heating for disagreeing probes, ATO for an implausible water level).
- Heater enabled only if the water level reports “OK”. Whether the heater itself has dry-run protection is open ([open_questions](../../project/open_questions.md)).

These protection rules always apply. They are not alarm limits and cannot be changed in the web app. The alarm limits, by contrast, are freely adjustable there (E52).

**What the circuit requires from the firmware** (inverted logic for circulation pump and fan, re-initializing the MCP23017 after every start, servo signal only with the pump switch on): section “Firmware implications” in the [connection table](../../hardware_design/connection_table.md).
