---
type: overview
status: current
description: German–English glossary of the technical terms with a short explanation each, plus the English values for frontmatter and log.md.
---
# Glossary

Conversations with Claude are in German, the repository is in English (E125). This glossary maps the German terms to the English ones used in the files, so that a German term in a conversation points to exactly one English term. Every file still explains a term the first time it uses it (rule 7 in [doc_rules](doc_rules.md)), the glossary is for looking terms up.

Sorted by topic, within a topic alphabetically by the German term. American spelling, decimal point (3.3 V), dates in the text as DD.MM.YYYY (E136).

Two English words have several meanings here and are never used alone: “level” always with its addition (alarm level, dimming level, water level, target level, level 0–3 of the interaction concept), “home” as the state of the display only where it cannot be confused with home screen, home hub or Apple Home.

## Device and functions

| German | English | Meaning |
|---|---|---|
| Alarmkatalog | alarm catalog | List of all alarms, one row per alarm, with the seven questions every alarm answers (E113) |
| Alarmseite | alarm page | Page that shows an alarm and offers the actions for it |
| Arbeitsniveau, Arbeitssensor | target level, target-level sensor | The water level the ATO keeps. Level sensor 1 sits at this height: if it reads dry, the ATO pump refills until it reads wet again |
| ATO | ATO (*auto top-off*) | Refills evaporated water automatically from a reservoir |
| Backend | backend | Server part of the platform: database, logic, push notifications |
| Becken | tank | The paludarium, a DOOA System Terra 30 |
| Beruhigungsrohr | stilling tube | Tube around the level sensors that keeps waves away from them ([water_level](../hardware_design/sensors/water_level.md)) |
| Brücke | bridge | Top part of the backpack over the tank rim, carries matrix and encoder. Everything that goes into the water runs through it (E78) |
| CO2-Magnetventil | CO2 solenoid valve | Valve at the CO2 cylinder, opened by the device. Safe state: closed |
| CO2-Zeit | CO2 time | The period of the day in which CO2 should run and the valve is open. Outside it the valve stays closed (E102, E110) |
| Dosierpumpe | dosing pump | Peristaltic pump (DFR0523), used for ATO and fertilizer |
| Drehencoder, Encoder | rotary encoder, encoder | Knob with detents that can also be pressed, the only control on the device |
| Dünger-Pumpe | fertilizer pump | Dosing pump for liquid fertilizer |
| EC-Sonde, pH-Sonde, Handmessgerät (Sonde allein: probe) | EC probe, pH probe, handheld meter | Probe: the part of a sensor that sits in the water. Handheld meter: the external pH meter for the weekly measurement (E33) |
| Endpunkt | endpoint | One building block of the device in Matter, e.g. a switch or a sensor, a tile of its own in the Home app ([Apple Home requirements](../software_design/requirements/apple_home.md)) |
| ESP32 | ESP32 | Small, low-cost microcontroller with Wi-Fi, the "brain" of the device |
| Fremdlicht | stray light | Light from outside that disturbs an optical sensor, e.g. the tank lamp at the level sensors. Not the ambient light that the light sensor measures (Umgebungslicht) |
| Füllstand, Füllstandssensor | water level, level sensor | Optical sensor (SEN0205) that reports wet or dry at its height. Level sensor 1 sits at the target level, level sensor 2 higher as overfill protection |
| Gerät hat das letzte Wort | the device has the last word | Guiding principle 2 in the [overview](overview.md): commands from outside are requests that the device checks against its own limits |
| Heizer | heater | Aquarium heater (Nissō) switched by the device |
| Heizpatrone, Tauchhülse | heating cartridge, immersion sleeve | Self-built heater from a 12 V heating cartridge in a stainless steel tube closed at one end, rejected (V51) |
| Home-Hub | home hub | Device that runs Apple Home automations at home, here an Apple TV |
| Koppeln, Kopplungscode | pairing, pairing code | Adding the device to Apple Home: the Home app scans the code on the sticker and hands over the Wi-Fi credentials ([AH-S01](../software_design/requirements/apple_home.md#ah-s01)) |
| Kühlkörperfühler | heat-sink sensor | DS18B20 on the heat sink of the Peltier cooler |
| Kurzbefehl | shortcut | Button of one's own in Apple's Shortcuts app on the iPhone. Here four of them start and end the day through the backend (E209, [apple_home](../software_design/apple_home.md#shortcuts-for-the-day)) |
| Laufzeitgrenze, Laufzeitwächter | run-time limit, run-time monitor | How long the ATO pump may run per refill operation and per day, and the firmware rule that watches it (E31) |
| Leckagesensor | leak sensor | Sensor on the backpack bottom that reports water |
| Leitwert | conductivity | Electrical conductivity of the water, measured by the EZO-EC |
| Lichtsensor | light sensor | VEML7700 at the bridge behind the enclosure wall, measures the light in the room |
| Lüfter, Tacho, Nachlauf | fan, tach, run-on | Fan on the heat sink of the Peltier cooler. Tach: its speed signal, pulses per revolution. Run-on: the fan keeps running for a while after the Peltier switches off |
| Matrix, Panel | LED matrix, panel | The 64 × 32 RGB LED display, connected over HUB75 |
| Matter | Matter | Open smart-home standard the device uses to talk to Apple Home |
| Nebler, Nebel | fogger, fog | DOOA Mistflow, makes fog for the plants (24 V) |
| Pegelpunkt | level point | Height at which a level sensor switches. The ATO has two: target level and overfill protection |
| Peltier-Kühler | Peltier cooler | Converted DYT AQ-75C, cools the water with a Peltier element |
| Piezo | piezo | Small passive sounder for interaction sounds and alarms |
| Raste | detent | One click position of the encoder |
| RTC | RTC (*real-time clock*) | Clock with its own battery, keeps running without power and internet |
| Rucksack, Rucksackboden | backpack, backpack bottom | The enclosure of the device that hangs beside the tank. The leak sensor lies on its bottom |
| Schicht (Architektur) | layer | One of the three layers of the [architecture](../software_design/architecture.md): device, home network, cloud. Not the safety layers (Ebene der Sicherheit) |
| Steuergerät | control unit | The whole device that controls the tank: the boards with ESP32, watchdog and switches in the backpack. Not the ESP32 alone, the microcontroller that [decisions](decisions.md) calls “controller” (E4) |
| Strommesser | current sensor | INA219 module that measures the current of the fogger and the circulation pump |
| Taster (am Encoder) | push button | The press function of the encoder |
| Temperaturfühler | temperature probe | DS18B20 in the water |
| Thermostat im Heizer | built-in heater thermostat | The heater switches itself off at approx. 26 °C, without our software. A coarse second limit against water that is too warm |
| Trägerplatinchen | breakout board | Small piece of perfboard that carries a part: the encoder, on the breadboard and in the device, where it plugs into the HMI board (E117, E248); the relay of the Peltier with its small parts, screwed onto the plate of the loads like a module (relay breakout, E273) |
| Überfüllschutz | overfill protection | Level sensor 2, mounted above the target level. Trips only if the target-level sensor fails |
| Überfüllsensor | overfill sensor | Level sensor 2, the sensor of the overfill protection ([water_level](../hardware_design/sensors/water_level.md)) |
| Umgebungslicht | ambient light | The light in the room, measured by the light sensor |
| Umwälzpumpe | circulation pump | Pump that moves the water through the tank. The only load whose safe state is "on" (E5, E58) |
| Watchdog | watchdog | Small supervisor chip (ATtiny85): if the firmware stops sending its heartbeat, it switches the loads off and restarts the ESP32 |
| Web-App (PWA) | web app (PWA) | Website that behaves like an app on the home screen |
| Wunsch (Befehl von außen) | request | A command from Apple Home or the platform, e.g. “fog on”. The device checks it against its own limits and may refuse it ([architecture](../software_design/architecture.md), E2) |
| Zeilentreiber, Adressleitung | row driver, address line | Chip on the panel that selects the row being lit. The address lines tell it which row |

## Safety and operation

| German | English | Meaning |
|---|---|---|
| Absturz | crash | |
| Ausfallanalyse, Ausfallszenario | failure analysis, failure scenario | The [failure analysis](../hardware_design/failure_analysis.md) goes through the device part by part. The failure scenarios for the whole system are in [safety](../software_design/firmware/safety.md) |
| Ausfallart | failure mode | One way a part can fail: stays off, stays on, gives wrong values, hangs, loses its supply, loose or broken cable, short circuit. The failure analysis goes through them for each part (FMEA, [review](review.md)) |
| Bauteiltest | component test | Test of single parts, started by hand in maintenance |
| Bewertung (Ausfallanalyse): akzeptiert, Lücke, Vorschlag …, offen | rating: accepted, gap, proposal …, open | Last column of the [failure analysis](../hardware_design/failure_analysis.md): “ok”, “accepted”, “Gap → MA…” (a measure follows), “Proposal AA-…, open” (finding from the second look, not yet decided) |
| Core Dump | core dump | Memory image that ESP-IDF writes into the flash on a crash. After the restart it shows that and why the firmware crashed (E146, E152) |
| durchlegiert | shorted | A transistor that has failed as a permanent short and always conducts |
| Ebene der Sicherheit | safety layer | One of the three safety layers in [safety](../software_design/firmware/safety.md): software, independent supervisor, passive physics. Always “safety layer”, so that “layer 2” is not confused with the layers of the architecture (Schicht) |
| Eingriff (des Watchdogs) | watchdog intervention | The watchdog removes its enable or resets the ESP32. N interventions lead to the lockout (E45) |
| Einschaltdauer | on-time | How long a load is on. Logged for the heater: on-time × heating power = heat loss of the tank ([control](../software_design/firmware/control.md)) |
| Eintrag | entry | What the user records in the web app: a measured value, a task done or a part replaced ([WA-E01](../software_design/requirements/web_app.md#wa-e01)). It goes into the event log and resets the matching reminders and counters (E55) |
| Entprellung | debouncing | A sensor counts as switched only after its signal has stayed the same for a while, e.g. the level sensors against waves ([control](../software_design/firmware/control.md)) |
| Ereignisprotokoll | event log | The timeline in the web app with the events of the device (the log) and the entries ([WA-V02](../software_design/requirements/web_app.md#wa-v02)) |
| Fehlstart | failed start | A start at which the note “enable in progress” is still there. After a few in a row for the same element exactly this one stays locked out, a load or the main switch. This holds after a brownout too, a brownout without the note is no failed start (E141, E202, [FW-S19](../software_design/requirements/firmware.md#fw-s19)) |
| Flashen | flashing | Writing firmware to the ESP32 or the ATtiny |
| Freigabe | enable | Signal that allows the main switch to turn on. Both the ESP32 and the watchdog must give it |
| freigeben (durch den Nutzer) | clear, re-enable | The user allows a function again after an alarm. The button for it, on the device and in the web app, is “Re-enable” |
| gesperrt (eine Funktion) | disabled | The firmware does not let a function run, e.g. heating while the temperature probes disagree. The opposite, a function that may run, is “enabled” (“heater enabled only if …”). Not the lockout of the main switch by the watchdog, that stays “locked out” (Sperre) |
| Hauptschalter | main switch | Electronic switch (P-channel MOSFET Q1, high side) in front of the critical loads. On only if ESP32 and watchdog both enable it |
| Inbetriebnahme | commissioning | First start-up of the device at the tank |
| Kabelbruch | broken wire | |
| Lebenszeichen | heartbeat, sign of life | Heartbeat: pulses from the ESP32 (GPIO16) to the watchdog that show the firmware is running. Sign of life: the few breathing pixels on the matrix (E12), not a signal to the watchdog |
| linearer Betrieb | linear mode | A MOSFET that is only half on acts like a resistor and gets hot, e.g. the main switch with a flickering enable (E140) |
| Meldung ans Backend, Wächter (bisher „Heartbeat“, „Wächter“) | alive signal, alive-signal monitor | The device reports to the backend at regular intervals. If the reports stop, the alive-signal monitor in the backend warns (E170) |
| nass, trocken | wet, dry | What a level or leak sensor reports |
| Neustart, Software-Neustart | restart, software restart | A software restart (update, brownout) does not pull EN low, a restart by the watchdog does. A crash halts, then the watchdog restarts (E146) |
| Notbetrieb | degraded mode | Running on with reduced functions after a fault. The device has none (V68, E153) |
| Notlösung | fallback | Alternative that is used only if the planned part or pin does not work |
| Offset-Abgleich | offset calibration | One-time comparison of all temperature probes at commissioning, so that their tolerance does not trip the safety rule in normal operation (E70) |
| Pflichtlesungen | mandatory readings | Readings a loop cycle must complete before it may send a heartbeat ([FW-S06](../software_design/requirements/firmware.md#fw-s06), E191) |
| Regelschleife, Durchlauf | control loop, loop cycle | The repeating main loop of the firmware and one pass through it |
| Restrisiko | residual risk | Risk that is deliberately accepted ([safety](../software_design/firmware/safety.md)) |
| Rückmeldung | feedback | Signal that reports back what really happened, e.g. the voltage behind the main switch at GPB6 |
| Schutzmaßnahme | protective measure | A part, firmware rule, check or alarm against a fault, only under the bar of E159 |
| Schutzschicht | layer of protection | A protective measure on top of the others, e.g. the main switch as a second switch in front of every load (E110, E113). Not one of the three safety layers (Ebene der Sicherheit) |
| Selbsttest | self-test | Check of the main switch in five steps at every start (MA3 in the [failure analysis](../hardware_design/failure_analysis.md)) |
| sicherer Arbeitsbereich | safe operating area (SOA) | The limits of current, voltage and time that a transistor withstands while switching (AA-04) |
| sicherer Zustand | safe state | The state a load takes without an active signal |
| Sperre, sperren, Sperre aufheben | lockout, lock out, clear the lockout | After N watchdog interventions the watchdog keeps the main switch off until the user clears the lockout on the device (E45, E75) |
| Sperrzeit (ATO) | wait time | Minimum time between two refill operations. Not a lockout |
| Stromausfall | power outage | |
| Totmannschaltung | dead man's switch | Principle of the watchdog: without a regular sign of life, the loads go off |
| Update über WLAN | OTA update (over Wi-Fi) | Firmware update without a cable, with rollback to the old firmware if the new one hangs |
| Verriegelung, verriegelt | interlock, interlocked | Rule in the firmware that keeps two functions from running together or a function from running in an unsafe state ([control](../software_design/firmware/control.md)) |
| Wartung | maintenance | Mode for working on the tank, e.g. changing the CO2 cylinder |

## Interface and alarms

| German | English | Meaning |
|---|---|---|
| Alarmstufe | alarm level | One of the four levels of an alarm: Info, Reminder, Warning, Alarm. Not the *stage* of the temperature plan (Stufe) |
| Anschlag (am Ende einer Reihe) | end stop | Where a row of pages ends. The device marks it with its own sound and a short bounce of the page, because the encoder has no stop you can feel (E60, E66) |
| Bedienung (am Gerät), lokale Bedienung | operation on the device, local operation | How the user operates the device with encoder, matrix and sounder ([device_use](../ux_design/device_use.md)). Always with “on the device” or “local”, because “operation” alone is Betrieb, as in [operation](../software_design/firmware/operation.md). Not the group E of the connection table, that is HMI (Bedienung, Baugruppe E) |
| Bedienungstöne | interaction sounds | Navigation sounds and confirmations. They always come, also in the quiet hours (E66, E218) |
| Eskalation, Eskalationsstufe | escalation, escalation step | An alarm gets more visible and louder in steps until someone reacts (E14) |
| Fokus | focus | The station the encoder points at. A press triggers the button that has the focus (E61) |
| Karussell | carousel | The row of status pages and special pages, level 1 of the [interaction concept](../ux_design/interaction_concept.md) |
| Nachtruhe | quiet hours | Time in which the display is off except the breathing pixels with the traffic-light color (E186, E218), reminders and warnings wait until the day start and only alarms escalate up to the piezo |
| Paginierung | pagination | Row of dots that shows the pages while the encoder turns |
| Probealarm | test alarm | Alarm that the web app sends through all channels (E27) |
| Push-Nachricht | push notification | |
| quittieren | acknowledge | Confirm an alarm with the button “Seen”. Stops sound and escalation, not the cause (E16) |
| Ruhezustand (Anzeige „Ruhe“) | idle state | The dark state of the display in which only a few pixels breathe. “Ruhe” is the first of the three states of the display: idle (E64) |
| Sonderseite, Statusseite | special page, status page | Special pages appear only when needed (alarm, lockout, ATO error, maintenance, running action). Status pages show a measured value (E60) |
| Status-Pixel | status pixels | A few pixels of the matrix that show the traffic light colors (E12) |
| Taste | physical button | A key you can press on a device. The device has none (E59), only the encoder. “Button” alone is a button on the matrix or in the web app |
| Tongeber | sounder | The piezo in the device |
| Vorauswahl | preselection | The first real entry of a screen already has the focus (E62) |
| Vorwarnung, Vorwarnton | advance warning, advance-warning tone | Warning before a maintenance session ends (E56) |
| Zuhause (Zustand der Anzeige) | home | The page the device returns to after a few seconds without input: the idle state, during maintenance the maintenance page (E64) |

## Interface texts

Texts on the matrix, in the web app, in Apple Home and of the shortcuts are English (E138). Most labels are provisional. On the matrix a line has about 10–12 characters ([device_use](../ux_design/device_use.md)). Sorted alphabetically by the German text.

| German | English | Where |
|---|---|---|
| +30 min | +30 min | Button on the maintenance page (E56) |
| 2. Option | Option 2 | Placeholder for the second option on the alarm page in the diagram of the [interaction concept](../ux_design/interaction_concept.md) |
| Abbrechen | Cancel | Rejected button of the earlier popup (V41) |
| Aktion läuft | Action running | Special page while an action runs |
| Aktionen | Actions | Candidate for the name of the group of everything that triggers something, next to the group “Info”: the menu when the info is no longer in it, structure C of the [click prototype](../src/hmi_prototype/README.md#structure-c-two-groups) (user, 15.11.2026) |
| Alarm beenden | End alarm | Rejected label for acknowledging (E63) |
| Alarm/Warnung | Alarm/Warning | Special page of an alarm or warning |
| ATO-Fehler | ATO error | Special page after an ATO timeout |
| ATO-Fehler freigeben | Clear ATO error | Rejected menu entry (V45) |
| ATO-Pumpe | ATO pump | Page of the component test |
| Bauteiltest | Component test | Rejected menu entry (V45). The component test opens with “Test” on the maintenance page (E65) |
| Beenden | End | Button on the maintenance page (E56) |
| Beim Aufwachen | Waking Up | Apple's own name of the automation in the Shortcuts app, not a text of ours |
| CO2 | CO2 | Page of the component test, label on the socket X15 (E80) |
| Details | Details | Rejected as a general second option on the alarm page (E175) |
| Düngen | Fertilize | Menu entry |
| Dünger | Fertilizer | Page of the component test |
| Erledigt | Done | Button at a due task in the web app ([BE-R04](../software_design/requirements/backend.md#be-r04)). In a notification only with a native app (idea for later), the web app cannot show buttons there ([platform](../software_design/platform.md#app-or-web-app)) |
| Firmware und Uptime | Firmware and uptime | Entry of the info menu |
| Flasche leer | Cylinder empty | Example of a CO2 diagnosis that was dropped with the continuous pH measurement (V21) |
| Freigeben | Re-enable | Button on the device and in the web app, see freigeben |
| Gerät meldet sich nicht | Device does not report | Alarm of the alive-signal monitor, its push repeats until “Seen” and again 4 h after “Seen” ([BE-M01](../software_design/requirements/backend.md#be-m01), E170, E219) |
| Gerät meldet sich wieder | Device reports again | Push of the alive-signal monitor when the device reports again ([BE-M01](../software_design/requirements/backend.md#be-m01)) |
| Gesehen | Seen | Button to acknowledge an alarm, see quittieren. The final label is open, alternative “Sound off” |
| Hauptschalter defekt | Main switch faulty | Alarm if Q1 is half on (E140) |
| Hauptschalter geht nicht an | Main switch does not turn on | Report of the self-test if GPB6 always reads Low (FB20 in the [failure analysis](../hardware_design/failure_analysis.md)) |
| Heizer | Heater | Page of the component test |
| HEIZER | HEATER | Label on the socket X20 (E80) |
| Heizung an, aber kein Strom | Heating on, but no current | Example of a load current diagnosis (V30) |
| Heizung wirkt nicht | Heating has no effect | Diagnosis |
| Info | Info | Menu entry |
| kritische Hinweise | Critical Alerts | Apple's own name of the notifications that break through Focus modes, not a text of ours (V13) |
| Kühler kommt nicht nach, Raum zu warm? | Cooler can't keep up, room too warm? | Rejected warning for the continuous run time of the cooler (E162, V89) |
| Leck GPB2 | Leak GPB2 | Example of an unclear label on the device (E113) |
| Lecksensor | Leak sensor | Page of the component test (E177) |
| Leitwert | Conductivity | Status page |
| Leitwert hoch | Conduct. high | Example of an alarm title, in the click prototype |
| Letzter Neustart | Last restart | Entry of the info menu |
| Licht kurz an | Light on briefly | Rejected function on the device (V39) |
| Licht soll an sein | Light should be on | Sensor in Apple Home |
| Licht soll an, aber dunkel | Light should be on, but dark | Diagnosis |
| Luftfeuchte | Humidity | Only an example of a status page, the device has no humidity sensor |
| Menü | Menu | Last page of the carousel |
| Nachfüllen | Refill | Menu entry |
| Nebel | Fog | Menu entry |
| NEBEL 24 V | FOG 24 V | Label on the socket X16 (E80) |
| Nebel erlaubt | Fog allowed | Rejected switch in Apple Home (V99) |
| Nebler | Fogger | Page of the component test |
| Nebler steht | Fogger stopped | Example of an alarm from the current measurement (E113) |
| Nebler stoppen | Stop fogger | Button on the alarm page of the leak (E110) and in the web app (E212). The fogger then stays off until it is switched on again (E156) |
| Neustart | Restart | Notice (level Info) after every unplanned restart, with the reason (crash, I²C error, brownout, power outage or watchdog) and the downtime (E196, E200, E204, E255) |
| Neustart (Stromausfall oder Watchdog) | Restart (power outage or watchdog) | Rejected as a notice of its own, now the reason “power outage or watchdog” in the notice “Restart” (E196) |
| Neustart durch den Watchdog nach Absturz | Restart by the watchdog after a crash | Rejected as a notice of its own, now the reason “crash” in the notice “Restart” (E196) |
| Peltier | Peltier | Page of the component test |
| Rückmeldung defekt | Feedback faulty | Warning if GPB6 contradicts U13 (E144, E197) |
| Selbsttest | Self-test | Page of the component test (E177) |
| Selbsttest unvollständig | Self-test incomplete | Log entry when steps of the self-test are skipped, e.g. after a software restart (E142, E200) |
| Sperre | Lockout | Special page of the watchdog lockout, its text is “Watchdog does not enable” (E195) |
| Sperre aufheben | Clear lockout | Rejected menu entry (V45) and rejected physical button (V43) |
| Starten | Start | Button on a menu entry, open whether it exists |
| Stoppen | Stop | Button on the page of a running action (E57) |
| Tag beenden | End day | Shortcut on the iPhone that starts “Day ends” (E209) |
| Tag beginnt | Day starts | Signal that starts the day ([FW-O01](../software_design/requirements/firmware.md#fw-o01)), from the shortcut “Start day” or the web app |
| Tag endet | Day ends | The early end of the day (E180), from the shortcut “End day” or the web app |
| Tag fortsetzen | Resume day | Shortcut on the iPhone that switches “Day ends” off again (E209) |
| Tag starten | Start day | Shortcut on the iPhone, also run by the automation “Waking Up”, and button in the web app (E209) |
| Tank aufgefüllt? | Reservoir refilled? | Rejected question after a reservoir change (V38) |
| Tank sitzt | reservoir seated | Rejected contact at the reservoir, see [reservoirs](../industrial_design/reservoirs.md) |
| Temp. hoch | Temp. high | Example of an alarm title |
| Temperatur | Temperature | Status page |
| Test | Test | Button on the maintenance page that opens the component test (E65) |
| Tiere sicher | Animals safe | Example of how the device shows the urgency of an alarm (E113) |
| Ton aus | Sound off | Alternative label for “Seen” |
| Umwälzpumpe | Circulation pump | Page of the component test |
| unsicher | uncertain | Mark of a conductivity value that is not reliable ([control](../software_design/firmware/control.md)) |
| Ventil undicht | Valve leaking | Example of a CO2 diagnosis that was dropped with the continuous pH measurement (V21) |
| Verbindungen | Connections | Entry of the info menu |
| Wartung | Maintenance | Page. Not a switch in Apple Home (V99) and not a second option on the alarm page (E175) |
| Wartung starten | Start maintenance | Menu entry on the device and button in the web app. In a notification only with a native app (idea for later) |
| Wasser im Gerät | Water in device | Example of an unambiguous label on the device (E113) |
| Watchdog gibt nicht frei | Watchdog does not enable | Text of the lockout page if the watchdog does not enable although heartbeats run: locked out, unpowered, missing or a loose contact (E195) |
| Watchdog gibt ohne Herzschlag frei | Watchdog enables without heartbeats | Warning if GPB3 shows the enable before the first heartbeat after power-on, or in the full self-test before the first heartbeat or approx. 5 s into the pause of the heartbeats (E249, E250) |
| Weiterlaufen | Keep running | Rejected button of the earlier popup (V41) |
| Weiterschlafen | Sleep in | Shortcut on the iPhone that resets the day start (E209, [FW-O03](../software_design/requirements/firmware.md#fw-o03)) |
| Zurück | Back | Entry at the left end stop of menu and component test |
| zu hoch | too high | Candidate for the alert after a measured value on its status page, instead of a special page ([click prototype](../src/hmi_prototype/README.md#zones-and-building-blocks), user, 15.11.2026) |
| zu niedrig | too low | As “too high” |

## Tank and enclosure

| German | English | Meaning |
|---|---|---|
| Auslass (des Terra 30) | outflow point | Where outflow pipe A ends at the top, above the cascade spillway. Name as in the ADA manual |
| Durchflussregler | flow rate controller | Part of the Terra 30 between outflow pipes B and A that sets the flow of the cascade (low, medium, high). Name as in the ADA manual |
| Filterkammer | filter chamber | One of the three chambers K1–K3 of the filter behind the rear wall of the tank |
| Heberwirkung | siphon effect | Liquid flows by itself through a hose when one end is lower than the other, e.g. from a reservoir into the tank ([reservoirs](../industrial_design/reservoirs.md)) |
| Heizbetrieb, Kühlbetrieb | heating mode, cooling mode | The two directions of the Peltier element: heating the water (stage 4) or cooling it |
| Kaskadenrinne | cascade spillway | Channel above the rear wall of the Terra 30, the water runs from it over the mats. Name as in the ADA manual |
| Rinne | gutter | Any other open channel that leads drops away, e.g. the condensation gutter under the heat sink |
| Rohr A, Rohr B, Rohr C, Bogen | outflow pipe A, B, C, elbow | The pipes of the Terra 30 from the pump (C) to the outflow point (A). Outflow pipe A is the elbow. Names as in the ADA manual |
| Rückschlagloch | backflow preventing hole | Hole of 2 mm in the elbow (outflow pipe A). Name as in the ADA manual, which does not say what it is for |
| Schlitze (in der Filterwand) | inflow slits | Slits at the bottom of the filter wall, through which the water flows from the front tank into the filter chambers. Name as in the ADA manual. The slots in the backpack bottom stay “slots” |
| Schwingplatte | vibration plate | Plate of the Mistflow that makes the fog. The manufacturer calls it “vibration plate” |
| Steckdose, Smart-Steckdose | outlet, smart outlet | Wall outlet. The smart one is switched over Matter and powers the aquarium lamp (E21) |
| Tankplatz | reservoir location | Where the reservoirs stand behind the tank (V58) |
| Tropfschlaufe | drip loop | Cable or hose hung down in a loop, so that water drips off at the lowest point and does not run on |
| Vorrat, Vorratstank | stock, reservoir | Stock: the amount of RO water or fertilizer that is kept ready (not “supply”, that is Versorgung). Reservoir: the tank that holds it, built as a drop-in reservoir (E37). Always “reservoir” for these tanks, never just “tank”, because tank is the paludarium (Becken) |

## Source tags

The tags in backticks that say where a value comes from, used at the end of a statement. Written in English like the rest of the text. Names, part numbers, revisions and dates in a tag stay as they are, e.g. `[Zensui, Mail 26.10.2026]` → `[Zensui, email 26.10.2026]`.

| German | English | Meaning |
|---|---|---|
| `[am Teil prüfen]` | `[check on the part]` | Still to be checked on the part itself |
| `[Datenblatt]`, `[Datenblatt …]` | `[datasheet]`, `[datasheet …]` | Datasheet, if needed with the part it belongs to |
| `[Einschätzung]` | `[estimate]` | Own derivation |
| `[Foto …]` | `[photo …]` | Photo, e.g. of a board revision |
| `[gemessen]` | `[measured]` | Measured or tried out ourselves |
| `[Händler]` | `[retailer]` | Retailer page |
| `[Hersteller]` | `[manufacturer]` | Manual from the manufacturer, or manufacturer data at retailers |
| `[Hersteller-Mail]`, `[… Mail]` | `[manufacturer email]`, `[… email]` | Email to the user from the manufacturer or the named sender |
| `[prüfen]` | `[check]` | Still to be checked |
| `[Rechnung]` | `[invoice]` | Stated on the invoice |
| `[Shop-Hinweise DYT]` | `[DYT shop notes]` | Notes in the DYT shop |
| `[Typenschild]` | `[nameplate]` | Read off the device itself |

## Plan and stages

| German | English | Meaning |
|---|---|---|
| Bezug (Bezugsquelle) | source | Where a part is bought, e.g. “Source DigiKey (668-1103-ND)” (E118–E121). Not the column “Relative to” (Bezug) |
| Endausbau | final assembly | The permanent build: cables that leave a board for a part outside get JST-XH connectors (E99) |
| Erstaufbau | initial assembly | The first build with the supplied cables on pin headers |
| Nachbau | clone | Board by another maker built like the original, here the ESP32-S3-DevKitC-1 (E118) |
| Option (Spalte Prio) | Option | Prepared, fitted only if needed |
| Prio | priority, short "Prio" | Hardware priority 1–6 from the [project plan](project_plan.md), the order of building |
| Reserve (Spalte Prio) | Spare | Kept free |
| Stufe | stage | Stage 1–4 of the temperature plan in the [project plan](project_plan.md) |
| Zielbild | target design | The device as finally intended, including the later stages |

## Procurement

Terms of the [order list](../hardware_design/procurement/order_list.md) and the [price matrix](../hardware_design/procurement/price_matrix.md).

| German | English | Meaning |
|---|---|---|
| Abgleich (Spalte), exakt, gleichwertig | Match (column), exact, equivalent | Column of [`type_checks.csv`](../hardware_design/procurement/octopart/type_checks.csv) that says how `check_exports.py` compares a part. Exact: the part number Octopart matched must be the one in the check rule (with a suffix it is reported as a variant) and the manufacturer must match, if the rule names one. Equivalent: any part whose number contains it counts, from any manufacturer, the words in “Must be in description” confirm the package. Not the offset calibration (Offset-Abgleich) |
| Angebot (eines Händlers) | listing, offer | Listing: the page of a product at a retailer, e.g. on Amazon. Offer: what Octopart finds for a part at one retailer (“no offer” in the price matrix) |
| brutto, netto | gross, net | Price with or without VAT. Octopart shows net prices |
| Durchgang (der Preismatrix) | pass | One round of filling the price matrix, e.g. pass 3 (E130). Not a loop cycle (Durchlauf) |
| Händler | retailer | Shop the parts are bought from, e.g. DigiKey, Amazon, RS |
| Hersteller-Teilenummer | manufacturer part number (MPN) | Number under which the manufacturer sells a part, e.g. SUP53P06-20-E3. Column “MPN” in `type_checks.csv`, “Manufacturer Part Number” in [`parts_list.csv`](../hardware_design/procurement/octopart/parts_list.csv) and the Octopart exports |
| Lager (beim Händler), auf Lager | stock, in stock | How many pieces a retailer has available. Not the stock of RO water or fertilizer (Vorrat) |
| Mindestmenge | minimum quantity | Smallest quantity a retailer sells of a part |
| Privatkunde | private customer | Customer without a business. A part needs retailers that sell to private customers (E131) |
| Prüfregel | check rule | Row in [`type_checks.csv`](../hardware_design/procurement/octopart/type_checks.csv): what must match for a part, plausible price range, known mix-ups |
| Stückliste (für Octopart) | parts list | [`parts_list.csv`](../hardware_design/procurement/octopart/parts_list.csv), uploaded to the BOM tool of Octopart |
| vorhanden | on hand | A part counts as on hand only once the user has seen it, with a date (order list, rule 1 in “So that nothing is missing”) |
| Warenkorb | cart (shopping cart) | Shopping cart at a retailer |

## Documentation and process

| German | English | Meaning |
|---|---|---|
| Änderungsprotokoll | change log | [`log.md`](log.md): what changed when, newest first, one sentence per PR (E127, E132) |
| Anforderung, Anforderungsdatei | requirement, requirement file | One row in a file in [`software_design/requirements/`](../software_design/requirements/): ID, a sentence with “must”, decision, criterion “Counts as met when …” and stage. The code names the ID ([doc_rules](doc_rules.md#requirements)) |
| Bedingung für „fertig“ | condition for “done” | A condition that can be checked and says when a task is finished, e.g. “tests pass” (E126, [working_with_claude](working_with_claude.md)) |
| Doku-Review | documentation review | Review of whether the concept is free of contradictions, current and understandable ([doc_rules](doc_rules.md), [review](review.md)). Not the technical review (Technik-Review) |
| Durchgang (eines Reviews) | pass | One run of a review step over its material, e.g. the pass of step 3 over the whole connection table. Not a loop cycle (Durchlauf) |
| Ersetzt durch, Geändert durch, Ändert, Stattdessen | Replaced by, Changed by, Changes, Instead | Notes in [decisions](decisions.md): “Replaced by E…” or “Changed by E…:” in bold at the beginning of the older decision, “Changes E…” in the newer one, “Instead E…” at the end of a V entry with a chosen alternative ([doc_rules](doc_rules.md)) |
| Fehlerklasse | error class | One kind of error that the checklist of the technical review goes through for every connection, e.g. ground and return currents ([review](review.md)) |
| Fund (aus einem Review oder einer Prüfung) | finding | Something a review or a check script found. Open ones are collected in [open_questions](open_questions.md), “Review” |
| Issue | issue | A task on [GitHub](https://github.com/Johannes-roth/paludarium/issues) that ends with “done”: a test, a measurement, a check or code, with labels and a milestone. Its result goes into the file of the topic (E134, [doc_rules](doc_rules.md)) |
| Kurzbegründung | short reason | Third column of the table in [decisions](decisions.md) |
| Label | label | Tag on an issue: the area (`firmware`, `watchdog`, `backend`, `web`, `shared`, `hardware`, `hmi`, `docs`) and the kind (`breadboard-test` for what the user does at the hardware, `safety` for code that switches loads, E134) |
| Leitprinzipien | guiding principles | The seven principles in the [overview](overview.md) that stand above all single decisions |
| Meilenstein | milestone | A goal on GitHub that is done when all its issues are closed: since E282 M3–M7 after the phases of the [project plan](project_plan.md#phases-where-the-work-happens), S2–S5 for the software and P1; before that after its priorities and stages (E134) |
| Prüfskript | check script | Script in [`tools/`](../.github/tools/README.md) that checks the repo, e.g. its links (E137, E188) |
| reiner Code-PR | pure code PR | A PR that changes only files in `src/`, but no `CLAUDE.md` there and not `src/firmware/sdkconfig.defaults`. Claude merges it itself after the review, every other PR is merged by the user (E227, [doc_rules](doc_rules.md#pure-code-prs)) |
| Review-Subagent | review subagent | A second Claude that the first one starts for a review, with a fresh context: it has not seen the conversation that produced the PR. It reviews every pure code PR before the merge and changes nothing ([review](review.md#part-3--review-of-a-pr), E227) |
| Stufenplan (Temperatur) | temperature stage plan | The four stages of heating and cooling in the [project plan](project_plan.md), see Stufe |
| Technik-Review | technical review | Review of whether the parts fit together and what happens when one fails ([review](review.md), E107). Not the documentation review (Doku-Review) |
| Themendatei | topic file | File that describes the current state of one topic (`type: topic`) |
| Umbau (des Repos) | restructuring | The restructuring of the repo in parts A to D ([project plan](project_plan.md), E107). “Umbau” in the title of a PR stays German |
| von Claude gewählt, von Claude vorgeschlagen | chosen by Claude, proposed by Claude | Notes on where a decision comes from, followed by “Bestätigung im PR” (confirmation in the PR) or “vom Nutzer bestätigt” (confirmed by the user). See user's wish |
| Vorlage | template | Text that the user copies into a chat to start a task ([working_with_claude](working_with_claude.md)) |
| Wunsch des Nutzers | user's wish | Note on where a decision comes from: the user asked for it. Not a request from outside (Wunsch, Befehl von außen) |
| zweiter Blick (von außen) | second look (from outside) | Step 4 of the technical review: someone who did not write the concept checks it, in a fresh chat ([review](review.md)) |

## Circuit and parts

| German | English | Meaning |
|---|---|---|
| Abblockkondensator | decoupling capacitor | 100 nF directly at the supply pins of a chip |
| Abgang (nach außen) | outgoing external connection | Supply that leaves a board to a part outside, e.g. a sensor in the water. Each one has its own fuse or resistor (E103) |
| Abschalter (Q8) | cut-off | Transistor that switches the circulation pump off. Without a signal the pump runs |
| Absicherung | fusing | The fuses of a circuit, their values and their order, e.g. group A “Supply and fusing” |
| Anschlag (des Messbereichs) | top end (of the measuring range) | Highest value a measurement can show, e.g. approx. 3.2 A at the INA219 (E115). Not the end stop of a row of pages (Anschlag) |
| Ansteuerung | driver, drive | Driver: small transistor that drives a bigger switch. Drive: how a part is controlled as a whole, e.g. the section “Drive” in [led_matrix](../hardware_design/display_and_controls/led_matrix.md) |
| Basiswiderstand, Reihenwiderstand, Entladewiderstand, Schutzwiderstand | base resistor, series resistor, discharge resistor, protection resistor | |
| Bauform | form factor | Physical shape of a part: TO-220, radial, module, THT, … The two kinds of D4184 modules that are sold under the same name are two “designs” (E94) |
| Baugruppe | group | One of the groups A–G of the [connection table](../hardware_design/connection_table.md) |
| Bauteil, Bauteilliste, Bauteilwert | part, parts list, part value | |
| Bauteilgehäuse (Gehäuse eines Bauteils) | package, housing | Package of a chip or transistor (TO-220, DIP-8), housing of a sensor or the piezo. The enclosure of the device is “enclosure” (Gehäuse) |
| bestromt, stromlos | energized, unpowered | Whether current flows through a coil, e.g. the CO2 valve: energized = open, unpowered = closed (E102) |
| Bilanz (der Pins) | pin budget | How many pins are used and how many are free |
| Bootmodus, Strapping-Pin | boot mode, strapping pin | The level of a strapping pin of the ESP32 at start selects the boot mode |
| Buck, Boost, Wandler, Regler | buck converter, boost converter, converter, regulator | Buck steps a voltage down, boost steps it up, both switching. A regulator here is linear |
| Durchgang (Messung), Durchgangsprüfung | continuity, continuity check | Measuring with a multimeter whether two points are connected, e.g. VIN+ against SDA before the first start (E230). Not the pass of a review (Durchgang) |
| Elko, Puffer-Elko | electrolytic capacitor, bulk capacitor | A bulk capacitor supplies current peaks (C1, C2, C14) |
| Feinsicherung, träge, flink, auslösen | fuse, time-delay (T), fast-acting (F), blow | 5 × 20 mm fuses in holders |
| Flanke | edge | Change of a signal from Low to High or back. The encoder counts 2 edges per detent (E120) |
| Folie, Keramik (Kondensator) | film, ceramic | Kind of capacitor, e.g. “220 nF / 100 V, film” |
| Freilaufdiode | flyback diode | Diode across a coil (CO2 valve) that takes the voltage spike at switch-off |
| Fuse (ATtiny) | fuse | Setting in the ATtiny that is written once when programming, e.g. the brown-out detection at 2.7 V (E74). Not a fuse in a holder (Feinsicherung) |
| geschalteter Minuspol | switched negative | Negative terminal of a load behind a D4184. It is not ground: when off it sits near +12 V or +5 V (nets `CO2−`, `FOG_GND`, …) |
| H-Brücke | H-bridge | Circuit that can reverse the polarity of a load. Not used, the Peltier changes direction over a relay (E273) |
| Polwende-Relais | polarity relay | Relay with two changeover contacts that swaps the poles of the Peltier for heating, K1 (E273) |
| Hiccup-Modus | hiccup mode | The power supply switches off briefly on overload or short circuit and then tries again |
| High-side, low-side | high side, low side | High side switches the positive line, low side the ground line |
| Kennzeichen | reference designator (Ref.) | R3, Q1, U4, … |
| Kleinsignaltransistor | small-signal transistor | BC547, BC557 |
| Kleinteile | small parts | Resistors, capacitors, diodes. The assembly plan shows them with the part they belong to |
| Knopfzelle | coin cell | Battery of the RTC (CR1220) |
| Kriechstrom | leakage current | Small current through a film of moisture or dirt on the board, e.g. between neighboring terminals (AA-17) |
| Kühlkörper | heat sink | |
| Kurzschluss, Überstrom | short circuit, overcurrent | |
| Ladestrom, Anlaufstrom | charging current, inrush current | |
| Last, Lastzweig, Zweigsicherung | load, load branch, branch fuse | Each load branch behind the main switch has its own fuse (F2–F6) |
| Lastmanagement | load management | Firmware rule that keeps loads from running together so that the power supply is not overloaded. Not needed with the GST220A12 (E30) |
| Leistungspfad | power path | Connection that carries more than approx. 1 A, made as soldered wire (E86) |
| Leitung | connection, wiring | One row of the connection table, e.g. A03. The physical wire or cable (cross-section, fuse protects it) is “wiring” or “wire”. Compounds keep the usual English: signal line, address line, ground wire |
| Masse, Leistungsmasse, Signalmasse, Sternpunkt | ground (GND), power ground, signal ground, star point | Power and signal ground run separately to the star point at X2 (E86) |
| Netz | net | Everything that is electrically connected, with one name, e.g. `+5V` |
| Netzspannung, Netzstecker | mains voltage, mains plug | The 230 V from the wall outlet. Not a net (Netz) |
| Netzteil | power supply (PSU) | |
| Pegelwandler | level shifter | 74HCT245: turns the 3.3 V signals of the ESP32 into 5 V for the matrix |
| Pinbelegung, Pinzuordnung | pinout, pin assignment | |
| Pull-up, Pull-down | pull-up, pull-down | Resistor that pulls a line to the supply or to ground when no active signal drives it |
| Querschnitt | cross-section | Of a wire, in mm² |
| Rückleiter | return | Wire that carries the current of a load back to ground |
| Rückwärts-Speisung | back-feeding | A powered line supplies an unpowered chip through its inputs |
| sanftes Einschalten | soft start | The main switch turns on slowly so that the capacitors behind it charge gently (E87) |
| Schalter (D4184-Modul), Pumpenschalter | switch, pump switch | |
| Schiene (12-V-Schiene) | rail (12 V rail) | The 12 V from the power supply that all branches are fed from |
| Schutzlack | conformal coating | Thin coating on the board against moisture |
| Schutzleiter | protective earth (PE) | |
| Sicherungshalter, Haube | fuse holder, cover | |
| Strombedarf | current demand | Current that a load or branch draws, e.g. the section “Current demand” in [power_supply](../hardware_design/power_supply.md) |
| Strombegrenzung | current limiting (resistor) | |
| Strombudget | current budget | |
| Stromversorgung | power supply, supply | Power supply: the whole topic, as in [power_supply](../hardware_design/power_supply.md). Supply: how a single part is powered, e.g. the section “Supply” in [led_matrix](../hardware_design/display_and_controls/led_matrix.md). The device itself is the PSU (Netzteil) |
| Teiler | voltage divider | |
| Thermosicherung | thermal fuse | Fuse that opens for good above a set temperature. Planned on the heating cartridge, replaced by the built-in heater thermostat (E7, E71) |
| Übersprechen | crosstalk | A signal couples over onto a neighboring line, e.g. on the perfboard (E145) |
| Versorgung, Versorgungsleitung | supply, supply line | Voltage that powers a part or a circuit, e.g. the 5 V supply, and the connection that carries it. Not the power supply (PSU), that is the Netzteil |
| Verteilung | distribution | Point where a supply branches, e.g. the `+5V` distribution |

## Wiring and connectors

| German | English | Meaning |
|---|---|---|
| Ader | core | Single conductor of a cable |
| Aderendhülse | ferrule | |
| Anschluss (X…), Steckverbinder | connector | |
| Bauhinweis, Bedienhinweis | build note, operating note | |
| Beinchen | lead | Wire leg of a part |
| Breadboard, Steckbrett | breadboard | Its contacts and jumpers usually carry only approx. 1 A |
| Buchse, Stecker | socket, plug | The two halves of a plug connection. A socket in the enclosure wall is a panel-mount socket |
| Buchsenleiste | socket header | |
| Crimpkontakt, Crimpzange | crimp contact, crimping tool | |
| Draht, Litze | wire, stranded wire | |
| Drahtbrücke, Steckbrücke | jumper wire, jumper | |
| Einbaubuchse | panel-mount socket | |
| Fahne | tab | Metal tab of a TO-220 package, connected to the drain |
| Fahrzeugleitung | automotive wire | Stranded wire for vehicles (FLRY-B), here for the 2.5 mm² power paths |
| Flachbandkabel | ribbon cable | |
| Gegenstecker | mating connector | |
| Gehäuse, Gehäusewand | enclosure, enclosure wall | |
| Hohlbuchse | DC barrel socket | Panel-mount socket for a DC barrel connector, e.g. X15, X16 |
| Hohlstecker | DC barrel connector | |
| IC-Sockel, Präzisionssockel, gedrehte Kontakte | IC socket, machined-pin socket, turned contacts | |
| Kabel nach außen | external cable | Cable from a connector X… to a part outside the boards |
| Kabelverschraubung | cable gland | |
| Kaltgerätekabel | IEC power cord | Mains cable with an IEC C13 plug from the wall outlet to the power supply |
| Kupferbahnen | copper traces | |
| Lochraster | perfboard | |
| Lötbrücke | solder jumper, solder bridge | Solder jumper: made on purpose, e.g. between USB and 5 V pin of the DevKitC (E118). Solder bridge: unwanted short between neighboring pads (E230) |
| Lötfahne | solder lug | Metal tab of a socket to which a wire is soldered, e.g. at the DC barrel sockets |
| Lötpunkt, Lötstift | solder pad, solder pin | |
| Lötstelle, kalte Lötstelle | solder joint, cold solder joint | The soldered connection itself, e.g. one that breaks or does not wet properly |
| mechanische Verriegelung (Stecker, Tank) | locking, latch | Mechanical lock, e.g. of the power DIN plug or of a reservoir. Not the interlock in the firmware (Verriegelung) |
| Montageplatte | mounting plate | Plate to which modules are screwed without perfboard: the plate of the loads and the plate of the sensors (E229) |
| offene Adern | unterminated wires | Cable end without a plug or ferrules, e.g. the power cable of the matrix. Not “open” (that is offen as in not closed) |
| Pfostenbuchse | IDC socket | |
| Platine | board | One of the perfboards of the device, one per assembly group (E229): power board, controller board, matrix board, HMI board, small board G. The ESP32 sits on its own board, the DevKitC. There is no main board (E229) |
| Platinenstecker | board connector | Connector with cable between two boards: JST-XH, e.g. X25 (E229), or for 12 V and power a pluggable terminal, X35 (E271) |
| -polig (z. B. 4-polig) | -pin (e.g. 4-pin) | Number of contacts of a connector or pin header |
| Rastermaß (RM) | pitch | |
| Schraubflansch | screw flange | Two small screws that hold the plug of a pluggable terminal on its header. Not used: X34, X35 hold by strain relief (E271) |
| Schraubklemme, Einspeiseklemme | screw terminal, power input terminal | |
| Schrumpfschlauch | heat-shrink tubing | |
| steckbare Schraubklemme | pluggable terminal (block) | Header soldered on the board, plug with screws for the wires, pulled off as a whole: X34, X35 (Molex Eurostyle, E271, E274) |
| Steckplatine | plug-in board | The EPLZON board (2.54 mm perfboard) that modules are plugged into with pin headers and socket headers (E49) |
| Stiftleiste | pin header | |
| vorgecrimpt | pre-crimped | |
| Wannenstecker | box header | |

## Connection table and assembly plan

| German | English | Meaning |
|---|---|---|
| Aufbauplan | assembly plan | Interactive plan generated from the connection table ([assembly_plan](../hardware_design/assembly_plan/README.md)) |
| Ausführung (Spalte) | Wiring (column) | How a connection is made: pin header, screw terminal, wire with its cross-section, soldered |
| Bedienung (Baugruppe E) | HMI (*human–machine interface*) | Encoder and piezo |
| Bemerkung (Spalte) | Remarks (column) | |
| Bezug (Spalte) | Relative to (column) | Which ground the voltage refers to: GND, switched negative or a supply |
| Detailfeld | detail panel | Panel on the right of the assembly plan with the details of a part or link |
| eckig, geschwungen | orthogonal, curved | The two ways the assembly plan draws its links |
| Folgen für die Firmware | Firmware implications | Section of the connection table, now only a pointer: what the circuit requires from the firmware is in the [firmware requirements](../software_design/requirements/firmware.md) |
| Hinweise (von `build.py`) | warnings | Inconsistencies in the connection table found by `build.py`. With `--check` the script then exits with an error |
| Netzliste | netlist | `connections.json`, the machine-readable list of parts and connections |
| Prüfen beim Aufbau | Checks during assembly | Section of the connection table |
| Schaltplan | schematic | Drawing of the circuit, later in KiCad. Until then the connection table takes its place ([review](review.md)) |
| Schild (im Aufbauplan) | badge | Small sign on a part instead of a drawn supply link |
| Verbindung (im Aufbauplan) | link | Line drawn between two parts, can combine several connections |
| Verbindungstabelle | connection table | The only place for pins, connections and part values |

## Frontmatter and log.md

Keys and values of the frontmatter are English in all files, also in the archive (E136). The table gives the German values that were used until C2a. `log.md` is written in English from C1 on (E136).

| German | English | Where |
|---|---|---|
| einstieg | overview | `type` |
| thema | topic | `type` |
| entscheidungen | decisions | `type` |
| offene-fragen | open-questions | `type` |
| anforderungen | requirements | `type` |
| recherche | research | `type` |
| review | review | `type` |
| aktuell | current | `status` |
| archiv | archive | `status` |
| Neu | New | first word of a log.md entry |
| Geändert | Changed | first word of a log.md entry |
| Entschieden | Decided | first word of a log.md entry |
| Archiviert | Archived | first word of a log.md entry |
| Gelöscht | Deleted | first word of a log.md entry |
