---
type: requirements
status: current
description: "Requirements for the connection to Apple Home over Matter, each with ID, decision, criterion and stage: the one endpoint, the sensor “Light should be on”, pairing, Wi-Fi credentials, Wi-Fi change and factory reset."
decisions: [E21, E22, E50, E181, E207, E208, E209]
---
# Apple Home requirements

What the firmware must do toward Apple Home over Matter, one row per requirement. The columns and the rules for IDs and values are in [doc_rules](../../project/doc_rules.md#requirements), “Requirements”. The role of Apple Home, the sequence of waking up and light and the steps of the setup are in [apple_home](../apple_home.md), the reasons in [decisions](../../project/decisions.md). The code is part of the firmware (`src/firmware/`, E133), Apple Home has no program of its own. The shortcuts for the day do not go through Apple Home but through the backend ([BE-C03](backend.md#be-c03), E209).

The sections: E endpoint, S setup.

**How to read the rows:**
- **Apple Home is only an extra** (E50): nothing that protects the animals depends on it ([FW-S01](firmware.md#fw-s01)). Apple Home only shows the sensor for the lamp and sends the device no commands. Matter starts after the heartbeat and must not block the loop cycle ([FW-S07](firmware.md#fw-s07), [FW-S08](firmware.md#fw-s08)).
- **Endpoint** is one building block of the device in Matter, e.g. a switch or a sensor. The Home app shows each one as a tile of its own.
- **Open and closed** are the states of the sensor as the Home app shows them. Every change goes to Apple Home at once ([FW-L03](firmware.md#fw-l03)).
- **Stage:** the connection to Apple Home is software Prio 4 ([project_plan](../../project/project_plan.md#priorities)), so every row has SW 4, except [AH-S03](#ah-s03), which the OTA update of SW 1 needs.
- **Test on the prototype** means a test with the Home app on the iPhone and the Apple TV as home hub (E184). **Unit test** as in the [firmware requirements](firmware.md): the logic on the computer, without hardware.

## E · Endpoint

| ID | Requirement | Decision | Counts as met when … | Stage |
|---|---|---|---|---|
| <a id="ah-e01"></a>AH-E01 | The firmware must itself be a Matter device over Wi-Fi, without Thread and without Home Assistant, and offer, besides the root node (endpoint 0) that Matter requires, exactly one endpoint: the sensor “Light should be on” as *Contact Sensor*. It must take no command apart from those Matter requires of every device (e.g. *Identify*, [open_questions](../../project/open_questions.md), “Identify from the Home app”), switch no load and change no setting | E21, E22, E50, E181, E208, E209, V3, V10, V99, V100 | Check of the configuration: the data model of the firmware has the root node and this one contact sensor, nothing else. Test on the prototype: the Home app shows one contact sensor and nothing else | SW 4 |
| <a id="ah-e02"></a>AH-E02 | The sensor “Light should be on” must be closed (Matter: StateValue true) exactly while the firmware reports “Light should be on” ([FW-O02](firmware.md#fw-o02)), and open otherwise. After a start the firmware must set it from the plan of the day ([FW-S03](firmware.md#fw-s03)) before Matter reports anything, so that a restart neither switches the lamp on nor off | E21, E181, E207 | Unit test: a day start at 07:00 gives closed from 07:00 to 15:00, “Day ends” at 12:00 and a reset give open, the first value after a simulated start is the one of the plan. Test on the prototype: with the automations of the [setup](../apple_home.md#setup) the lamp follows the sensor, a restart at 02:00 leaves it off, one at 12:00 on | SW 4 |

## S · Setup

A **partition** is a fixed area of the flash memory of the ESP32. Erasing one over USB leaves the others as they are.

| ID | Requirement | Decision | Counts as met when … | Stage |
|---|---|---|---|---|
| <a id="ah-s01"></a>AH-S01 | As long as the device is not paired, the firmware must open the pairing by itself after every start, over Bluetooth, so that the Home app hands over the Wi-Fi credentials with it. The device has no function of its own to open it (V36). The pairing code must come from the `.env` file when building, never from the repo. From SW 4 on the Wi-Fi credentials must come only from the pairing, no longer from [AH-S03](#ah-s03) | E22, E207, V36 | Check: the repo holds no pairing code, a build without it in the `.env` file stops with an error. Test on the prototype: an unpaired device can be paired with the code on the sticker and is then in the Wi-Fi, a paired one opens no pairing after a restart | SW 4 |
| <a id="ah-s02"></a>AH-S02 | The firmware must keep the data of Matter and Wi-Fi in a partition of their own, apart from the settings, calibrations, offsets, counters, locks and the log ([FW-L02](firmware.md#fw-l02), [FW-L04](firmware.md#fw-l04), [FW-L05](firmware.md#fw-l05), [FW-O12](firmware.md#fw-o12), [FW-S57](firmware.md#fw-s57)). Erasing only this partition over USB must bring the device back to pairing ([AH-S01](#ah-s01)) and keep everything else, for a change of Wi-Fi. Erasing the whole flash and flashing again is the factory reset | E207, V36 | Test on the prototype, the setup played through once: after erasing the partition the device opens the pairing, can be paired again into another Wi-Fi (e.g. a hotspot of the phone) and still has its settings, pump counters, a lock and the log, the log of the time without Wi-Fi arrives at the platform afterwards | SW 4 |
| <a id="ah-s03"></a>AH-S03 | Until the pairing takes over ([AH-S01](#ah-s01)), the firmware must take the Wi-Fi credentials from the `.env` file when building, never from the repo | E207 | Check: the repo holds no Wi-Fi credentials, a build without them in the `.env` file stops with an error. Breadboard: the device joins the Wi-Fi with them and takes an OTA update | SW 1 |
