---
type: requirements
status: current
description: "Requirements for the connection to Apple Home over Matter, each with ID, decision, criterion and stage: the endpoints with the switches “Day starts” and “Day ends” and the sensor “Light should be on”, pairing, Wi-Fi change and factory reset."
decisions: [E18, E20, E21, E22, E50, E180, E181, E207, E208]
---
# Apple Home requirements

What the firmware must do toward Apple Home over Matter, one row per requirement. The columns and the rules for IDs and values are in [doc_rules](../../project/doc_rules.md#requirements), “Requirements”. The role of Apple Home, the sequence of waking up and light and the steps of the setup are in [apple_home](../apple_home.md), the reasons in [decisions](../../project/decisions.md). The code is part of the firmware (`src/firmware/`, E133), Apple Home has no program of its own.

The sections: E endpoints, S setup.

**How to read the rows:**
- **Apple Home is only an extra** (E50): nothing that protects the animals depends on it ([FW-S01](firmware.md#fw-s01)), and a command from Apple Home is a request that the firmware checks like one from the web app ([FW-S02](firmware.md#fw-s02)). Matter starts after the heartbeat and must not block the loop cycle ([FW-S07](firmware.md#fw-s07), [FW-S08](firmware.md#fw-s08)).
- **Endpoint** is one building block of the device in Matter, e.g. a switch or a sensor. The Home app shows each one as a tile of its own.
- **On and off, open and closed** are the states as the Home app shows them. Every change goes to Apple Home at once ([FW-L03](firmware.md#fw-l03)).
- **Stage:** the connection to Apple Home is software Prio 4 ([project_plan](../../project/project_plan.md#priorities)), so every row has SW 4.
- **Test on the prototype** means a test with the Home app on the iPhone and the Apple TV as home hub (E184). **Unit test** as in the [firmware requirements](firmware.md): the logic on the computer, without hardware.

## E · Endpoints

| ID | Requirement | Decision | Counts as met when … | Stage |
|---|---|---|---|---|
| <a id="ah-e01"></a>AH-E01 | The firmware must itself be a Matter device over Wi-Fi, without Thread and without Home Assistant, and offer exactly these endpoints: the switches “Day starts” and “Day ends” as *On/Off Plug-in Units* and the sensor “Light should be on” as *Contact Sensor*. No endpoint switches a load or the circulation pump or changes a setting. For every endpoint that takes a command the web app has the same function ([WA-O01](web_app.md#wa-o01)) | E20, E22, E50, E181, E208, V3, V10, V99 | Check of the configuration: the data model of the firmware has exactly these endpoints with these device types. Test on the prototype: the Home app shows them as switches and as a contact sensor, and nothing else | SW 4 |
| <a id="ah-e02"></a>AH-E02 | Switching “Day starts” on must give the signal “Day starts” ([FW-O01](firmware.md#fw-o01)), switching it off the reset of the day start ([FW-O03](firmware.md#fw-o03)). The switch must be on while the day has started and the quiet hours do not run ([FW-O06](firmware.md#fw-o06)), whoever started the day, and off otherwise, so that the wake-up automation finds it off every morning | E18, E19, E181, E207 | Unit test with a simulated clock: on at 07:00 starts the day and the switch is on, off at 07:30 resets the day, the fallback time at 10:00 switches it on without a command, at 24:00 it goes off, “Day ends” at 20:00 switches it off and switching that off at 21:00 on again. Test on the prototype: on and off in the Home app start and reset the day | SW 4 |
| <a id="ah-e03"></a>AH-E03 | Switching “Day ends” on must end the day early ([FW-O04](firmware.md#fw-o04)), switching it off before the next day start returns to the plan of the day. The switch must be on while the early end runs, also when it came from the web app, and go off by itself at the next day start | E180, E181, E207 | Unit test with a simulated clock: on at 20:00 switches light and CO2 off, off at 21:00 returns to the plan, on at 20:00 goes off by itself with the day start at 07:00, “Day ends” from the web app switches it on. Test on the prototype: on in the Home app ends the day | SW 4 |
| <a id="ah-e04"></a>AH-E04 | The sensor “Light should be on” must be closed (Matter: StateValue true) exactly while the firmware reports “Light should be on” ([FW-O02](firmware.md#fw-o02)), and open otherwise. After a start the firmware must set it from the plan of the day ([FW-S03](firmware.md#fw-s03)) before Matter reports anything, so that a restart neither switches the lamp on nor off | E21, E181, E207 | Unit test: a day start at 07:00 gives closed from 07:00 to 15:00, “Day ends” at 12:00 and a reset give open, the first value after a simulated start is the one of the plan. Test on the prototype: with the automations of the [setup](../apple_home.md#setup) the lamp follows the sensor, a restart at 02:00 leaves it off, one at 12:00 on | SW 4 |

## S · Setup

A **partition** is a fixed area of the flash memory of the ESP32. Erasing one over USB leaves the others as they are.

| ID | Requirement | Decision | Counts as met when … | Stage |
|---|---|---|---|---|
| <a id="ah-s01"></a>AH-S01 | As long as the device is not paired, the firmware must open the pairing by itself after every start, over Bluetooth, so that the Home app hands over the Wi-Fi credentials with it. The device has no function of its own to open it (V36). The pairing code must come from the `.env` file when building, never from the repo. From SW 4 on the Wi-Fi credentials come only from the pairing, until then from the `.env` file | E22, E207, V36 | Check: the repo holds neither the pairing code nor Wi-Fi credentials, a build without the `.env` file stops with an error. Test on the prototype: an unpaired device can be paired with the code on the sticker and is then in the Wi-Fi, a paired one opens no pairing after a restart | SW 4 |
| <a id="ah-s02"></a>AH-S02 | The firmware must keep the data of Matter and Wi-Fi in a partition of their own, apart from the settings, calibrations, offsets, counters and the log ([FW-L02](firmware.md#fw-l02), [FW-L04](firmware.md#fw-l04), [FW-L05](firmware.md#fw-l05), [FW-O12](firmware.md#fw-o12)). Erasing only this partition over USB must bring the device back to pairing ([AH-S01](#ah-s01)) and keep everything else, for a change of Wi-Fi. Erasing the whole flash is the factory reset | E207, V36 | Test on the prototype, the setup played through once: after erasing the partition the device opens the pairing, can be paired again and still has its settings, pump counters and log, the log of the time without Wi-Fi arrives at the platform afterwards | SW 4 |
