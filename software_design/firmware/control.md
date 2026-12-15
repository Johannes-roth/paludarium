---
type: topic
status: current
description: Control of cooling, heating, ATO, CO2, circulation pump and conductivity, and what the interlocks and safety rules are about (the rules and their values are firmware requirements).
decisions: [E31, E33, E35, E58, E70, E71, E97, E105, E106, E160, E162, E163, E179, E203, E270]
---
# Control

The rules of the control and their values are requirements in section C of the [firmware requirements](../requirements/firmware.md#c--control), the protection rules in section S. This file explains how and why. The control and the alarms use one water temperature, the mean of the two water probes ([FW-C01](../requirements/firmware.md#fw-c01)).

## Summer: cooling
In stage 3 a D4184 switches the Peltier on and off (E97), from stage 4 the H-bridge in the direction “cooling” ([project_plan](../../project/project_plan.md)). On/off control with hysteresis ([FW-C02](../requirements/firmware.md#fw-c02), E163). The run time per cooling cycle goes into the log ([FW-L01](../requirements/firmware.md#fw-l01)), there is no time limit (E162). The fan speed follows the heat-sink temperature via PWM ([FW-C05](../requirements/firmware.md#fw-c05)). The Peltier is **only switched on and off, not dimmed via PWM**: Fast thermal cycles are the main wear mechanism of Peltier elements, few long cycles spare it.

## Winter: heating
Primarily via the heater (one Nissō Super Mini, E71, E270, [heating](../../hardware_design/actuators/heating.md)), same hysteresis logic ([FW-C03](../requirements/firmware.md#fw-c03), E163). The heater has a fixed built-in thermostat (26 °C ± 2.5 °C). The target temperature therefore stays **well below 23.5 °C**, otherwise it switches itself off, and the diagnosis “Heating has no effect” ([FW-D02](../requirements/firmware.md#fw-d02)) reports a fault that does not exist. **The on-time comes from the log** ([FW-L01](../requirements/firmware.md#fw-l01)): On the side it measures the real heat demand (on-time × heating power = heat loss of the tank) and confirms the result of stage 1 ([heating](../../hardware_design/actuators/heating.md#result-of-stage-1)). Peltier heating as backup (from stage 4, [FW-C04](../requirements/firmware.md#fw-c04)): H-bridge in the direction “heating”, Noctua at minimum speed. When the current direction changes, a **dead time without power** applies ([FW-S36](../requirements/firmware.md#fw-s36)), so that the temperature gradient in the element can level out. This avoids mechanical stress on the internal solder joints.

## ATO (refilling)
Sensor 1 starts and stops, sensor 2 is the overfill protection (E31, E160). The times are starting values, checked on the tank (issue [#172](https://github.com/Johannes-roth/paludarium/issues/172)):
- Sensor 1 (target level) dry for a long time → peristaltic pump runs until sensor 1 is wet again for a short time ([FW-C06](../requirements/firmware.md#fw-c06)). The long time for “dry” keeps steps on the floor and waves from starting a refill, the short time for “wet” keeps the overshoot small.
- **No automatic refilling during quiet hours** (pump noise in the bedroom), until the test of the pump volume allows it. Only the action “Refill” runs, provisionally ([FW-O06](../requirements/firmware.md#fw-o06), E164, E204). The buffer between the sensors covers the night.

The protection rules of the ATO are requirements ([FW-S45](../requirements/firmware.md#fw-s45) to [FW-S51](../requirements/firmware.md#fw-s51)): sensor 2 as overfill protection, the limits per refill operation and per day (E161), the wait time between two operations, the warning when refilling stays away for too long (biofilm on sensor 1), the plausibility of the two sensors and the servo signal only forward. The limit per operation leads to an **ATO error that is cleared by hand** ([FW-S46](../requirements/firmware.md#fw-s46)) instead of just a warning: it usually means that the reservoir is empty or sensor 1 is dirty. Pump and drive in [dosing_pumps](../../hardware_design/actuators/dosing_pumps.md).

## CO2
- **Purely time-controlled:** The solenoid valve opens and closes according to the daily schedule ([FW-O02](../requirements/firmware.md#fw-o02), daily rhythm in [operation](operation.md)). The needle valve sets the amount.
- **No feedback loop**, because there is no pH sensor in the device (E33, see [ph](../../hardware_design/sensors/ph.md)). Whether the dosing is right is shown by the weekly manual measurement. The needle valve is set so that even continuous operation is harmless (E155, [safety](safety.md)).

## Circulation pump
Always runs, except in maintenance mode ([FW-S43](../requirements/firmware.md#fw-s43)). Its safe state is “on”: Without an active signal from the firmware it runs, it is switched off only actively (E58, hardware in [hardware_design/overview](../../hardware_design/overview.md)).

## Conductivity
Measurement only, no control depends on it (E35). The EZO-EC compensates the temperature with the value of a DS18B20 that the firmware sends it, if both fail the conductivity is marked as “uncertain” ([FW-C07](../requirements/firmware.md#fw-c07), E69, E70).

## Interlocks and safety rules

The interlocks and safety rules that always apply are requirements, in section S of the [firmware requirements](../requirements/firmware.md). They are protection rules, not alarm limits, and cannot be changed in the web app. The alarm limits, by contrast, are freely adjustable there (E52). What the rules are about and why:

- **Disagreeing probes** disable heating ([FW-S31](../requirements/firmware.md#fw-s31)) and give a warning, no valid probe at all an alarm ([FW-D01](../requirements/firmware.md#fw-d01), E204), and then the Peltier goes off ([FW-C02](../requirements/firmware.md#fw-c02), E213). There are only two probes, no 2-out-of-3 logic (E70). The rule needs a one-time **offset calibration** of the probes at commissioning (procedure in E179), otherwise the tolerance of the DS18B20 of ±0.5 °C trips it already in normal operation (see [temperature](../../hardware_design/sensors/temperature.md)). Invalid values count like a failed probe ([FW-S30](../requirements/firmware.md#fw-s30)): 85.0 °C is the start-up value after a voltage dip, −127 °C a read error.
- **Heater and cooler, heater and Peltier heating** never run at the same time ([FW-S34](../requirements/firmware.md#fw-s34), [FW-S35](../requirements/firmware.md#fw-s35)). The order of the switching points is checked, so that no setting from the web app can make two of them run together (E2, E163).
- **No interlock fogger ⟷ Peltier** (E198): the power supply GST220A12 does not need it ([power_supply](../../hardware_design/power_supply.md), “Current demand”).
- **Upper limit of the water temperature** ([FW-S33](../requirements/firmware.md#fw-s33), E105): catches a shorted heater or fogger switch ([failure analysis](../../hardware_design/failure_analysis.md), MA8). The main switch stays on while cooling runs, and goes on again when the room is the cause, so that refilling and fog keep running. The rule never disables the fogger.
- **Stuck Peltier** ([FW-S37](../requirements/firmware.md#fw-s37), E106, from stage 3): a heat sink that gets hot while Peltier and fan are off shows a Peltier that runs although it should be off.
- **Peltier after a start** ([FW-S36](../requirements/firmware.md#fw-s36), E153, E217): the same dead time as for a change of direction, also after it went off for lack of a valid water temperature, so that flickering power creates no fast thermal cycles, also when a voltage dip resets only the probes.
- **Main switch only where the own switch is not enough** ([FW-S17](../requirements/firmware.md#fw-s17), E151): otherwise only the affected function is disabled. Overview of who switches off in [watchdog_main_switch](../../hardware_design/watchdog_main_switch.md#who-switches-off).
- **Heater only while the circulation pump runs** ([FW-S32](../requirements/firmware.md#fw-s32), E216): without circulation the heat is not distributed. The water level plays no part, the heater lies at the bottom and falls dry only in an almost empty tank.
- **In the component test** these rules stay active, the part is only switched without the control ([FW-S55](../requirements/firmware.md#fw-s55), E176).

**What the circuit requires from the firmware** (setting up the MCP23017 after every start, inverted logic for circulation pump and fan, servo signal only with the pump switch on): sections S and H of the [firmware requirements](../requirements/firmware.md), the circuit behind them in the [connection table](../../hardware_design/connection_table.md).
