---
type: topic
status: current
description: Sicherheit in drei Ebenen mit externem Watchdog und bewusst akzeptiertem Restrisiko, dazu die Ausfallszenarien für das ganze System.
decisions: [E6, E7, E9, E33, E45, E58, E71, E79, E110, E111]
---
# Sicherheit

## Sicherheit in drei Ebenen

| Ebene | Was | Schützt vor |
|---|---|---|
| **1 · Software** | Verriegelungen, Plausibilität, Laufzeitgrenzen, Redundanz | Defekte Sensoren, falsche Werte |
| **2 · Unabhängiger Aufpasser** | Externer Watchdog + Hauptschalter in Reihe vor den kritischen Lasten | Firmware hängt, Boot-Schleife, durchlegierter MOSFET |
| **3 · Passive Physik** | Fester Thermostat im Heizer (E71), begrenzter ATO-Vorrat, gedrosseltes CO2 | Fehler, die Software und Elektronik gemeinsam nicht abfangen |

### Der externe Watchdog

Prinzip Totmannschaltung (wie das Pedal beim Lokführer): Der ESP32 gibt einem kleinen externen Chip regelmäßig einen Impuls. Bleibt er ca. 3 s aus, gibt der Chip den Hauptschalter nicht mehr frei, nach ca. 30 s startet er den ESP32 neu. Im Normalbetrieb setzt der Impuls nie aus (E111, Details in [watchdog_main_switch](../../hardware_design/watchdog_main_switch.md)).

- **Warum extern?** Der interne Watchdog sitzt im selben Chip und kann bei einem seltsamen Zustand (Spannungseinbruch, Hängen im Boot) mit betroffen sein. Außerdem startet er nur neu und schaltet keine Lasten ab. Der externe hält die Lasten auch während Neustart und Boot-Schleife aus.
- **Wichtig:** Den Impuls **nicht blind per Timer** senden, sondern erst nach einem sauberen Durchlauf der Hauptschleife (Sensoren gelesen, Plausibilität geprüft, Aktoren gesetzt). Sonst „lebt“ die Firmware für den Watchdog, obwohl die Regelung hängt.
- **Fail-safe:** Fällt der Aufpasser selbst aus, sind die Lasten aus.
- **Sperre:** Nach zu vielen Eingriffen bleibt der Hauptschalter gesperrt, bis man ihn **am Gerät** freigibt (E45, E53), auch über einen Stromausfall hinweg. Der ESP32 liest mit, ob der Watchdog freigibt, und zeigt die Sperre an (E75).

### Bewusst akzeptiertes Restrisiko

Eine Firmware, die läuft, Lebenszeichen sendet und trotzdem falsch regelt, fängt Ebene 2 nicht ab. Für ATO und CO2 greift die Physik (Ebene 3). **Für Überhitzung durch Wasser gibt es nur eine grobe Barriere außerhalb der Firmware:** den festen Thermostat im Heizer (26 °C ± 2,5 °C, greift im ungünstigsten Fall erst bei 28,5 °C, E71). Beim Peltier-Heizen gibt es keine, ein Schutz dafür ist offen ([open_questions](../../project/open_questions.md), „Peltier-Heizen: Übertemperaturschutz und Strömung“). Ein Bimetall-Thermoschalter wurde bewusst verworfen (V6 in [decisions](../../project/decisions.md)). Beide Temperaturfühler werden von derselben Firmware gelesen. Folge: Die Heizlogik muss sauber und gut getestet sein. Ein zweiter Mikrocontroller kann später nachgerüstet werden (Idee in [open_questions](../../project/open_questions.md#ideen-für-später)).

**CO2-Überdosierung (E33):** Sie erkennt das Gerät nicht selbst, weil es keinen pH-Sensor hat. Dagegen schützen nur das konservativ eingestellte Nadelventil (Ebene 3) und der Hauptschalter bei hängender Firmware (Ebene 2).

**Umwälzpumpe nach einem Neustart (E58):** Hängt die Firmware mitten im Wasserwechsel, läuft die Umwälzpumpe nach dem Neustart an, weil ihr sicherer Zustand „an“ ist. Ob die Wartung einen Neustart übersteht, ist offen ([open_questions](../../project/open_questions.md)).

**Rückmeldung des CO2-Schalters (E102, E110):** Zeigt die Rückmeldung des CO2-Schalters außerhalb der CO2-Zeit „bestromt“, geht der Hauptschalter aus, mit ihm Nebler und Heizer. Das passiert auch bei harmlosen Ursachen (Ventilkabel ab, Spule offen, F6 ausgelöst), die Firmware kann sie nicht vom durchlegierten Schalter unterscheiden ([Verbindungstabelle](../../hardware_design/connection_table.md), G48).

**Matrix ohne 3,3 V (E116):** Fällt der 3,3-V-Regler des DevKitC aus oder wird das DevKitC unter Strom gezogen, kann eine Zeile der Matrix dauerhaft hell leuchten. Für Tiere und Pflanzen ungefährlich, die Umwälzpumpe läuft weiter. Bedienhinweis in [device_use](../../ux_design/device_use.md).

## Ausfallszenarien

| Szenario | Was passiert | Schutz |
|---|---|---|
| Kurzer Stromausfall | Alles steht. Das Wasser puffert die Temperatur für Stunden | Sauberer Neustart, **nichts nachholen**, Dauer per RTC notieren und melden. Cloud-Wächter alarmiert |
| Flackernder Strom | Ständige Neustarts, Stress für das Peltier | Boot-Schleifen erkennen → Notbetrieb. Was „Notbetrieb“ hier heißt, ist offen ([open_questions](../../project/open_questions.md)) |
| Firmware hängt | Regelung steht still | Externer Watchdog: Lasten nach ca. 3 s aus, Neustart nach ca. 30 s (E111); die atmenden Pixel der Matrix bleiben stehen. Die Umwälzpumpe läuft weiter (E58) |
| Fehlerhaftes Update | Gerät startet nicht mehr | Zwei Firmware-Partitionen mit automatischem Zurückrollen |
| Heizung bleibt an | Überhitzung | Hauptschalter, fester Thermostat im Heizer (spätestens ca. 28,5 °C, E71). Beim Peltier-Heizen nur der Hauptschalter |
| **ATO-Pumpe bleibt an** | **Überschwemmung** | Überfüllsensor, Laufzeitgrenze, Hauptschalter, Vorratsbehälter kleiner als freier Platz im Becken |
| ATO-Sensor verschmutzt | Pumpe füllt nie nach, Pegel sinkt unbemerkt | Plausibilität „X Tage kein Nachfüllen“, monatliches Reinigen |
| Pegel sinkt trotzdem weit ab | Mistflow schaltet ab (eigener Trockenlaufschutz), danach läuft die Umwälzpumpe trocken und wird beschädigt | ATO-Diagnosen; Heizer ist über „Wasserstand OK“ gesperrt |
| Wasserwechsel, Pegel absichtlich niedrig | Umwälzpumpe könnte trocken laufen | Wartungsmodus stoppt sie (E58), Vorwarnung vor dem Ende (E56) |
| Netzteil fällt aus | Wie Stromausfall | Netzteil extern und ohne Werkzeug tauschbar; Cloud-Wächter alarmiert |
| **CO2-Ventil bleibt offen** | **Lebensgefahr für Tiere** | Gedrosselter Durchfluss, Hauptschalter. Das Gerät erkennt es nicht, weil es keinen pH-Sensor hat (E33, [ph](../../hardware_design/sensors/ph.md)) |
| CO2-Flasche leer | Pflanzen bekommen kein CO2, für Tiere ungefährlich | Fällt erst bei der wöchentlichen pH-Messung auf. Bessere Erkennung offen ([open_questions](../../project/open_questions.md), „CO2-Überwachung ohne pH-Sonde“) |
| Lüfter fällt aus | Warme Seite des Peltier überhitzt | Tacho überwachen, Peltier abschalten |
| Sensor defekt oder widersprüchlich | Falsche Regelung | Redundanz, Plausibilität, sicherer Zustand |
| Wasser läuft aus dem Becken | Leeres Becken | Auffällig häufiges Nachfüllen ([diagnostics](diagnostics.md)), ATO durch die Tankgröße begrenzt (E7). Kein verkabelter Sensor unter dem Becken (V58), optional ein Apple-Home-Sensor ([apple_home](../apple_home.md)) |
| I²C-Bus hängt | Ausgänge des MCP23017 frieren ein, Füllstand und Leck unlesbar | Hauptschalter aus, ATO und Dünger gesperrt, Reset über den Watchdog. Bleibt der Bus tot: Hauptschalter aus und Alarm, kein Notbetrieb (V68) ([Ausfallanalyse](../../hardware_design/failure_analysis.md), MA1). Am ersten Bus hängt nur der MCP23017, RTC, Lichtsensor, EZO-EC und Strommesser am zweiten (E100, E108) |
| Wasser im Gerät (Schlauch abgesprungen, Kondensat, Brücke undicht) | Wasser an der Elektronik | Konstruktion des Rucksacks (E78). Leckagesensor im Rucksackboden (E79): **ATO- und Dünger-Pumpe stoppen, Alarm.** Der Nebler läuft weiter, die Alarmseite bietet „Nebler stoppen“, falls das Wasser vom Nebel kommt (E110). Heizer, Peltier und Umwälzpumpe laufen weiter, der Hauptschalter bleibt unberührt (V57). Der Alarm kommt auch in der Wartung durch (E124) |
| Vorratstank undicht (Ventil, Klebestelle) | Osmosewasser oder Dünger läuft am Tankplatz aus | Tank fasst wenig (E7). Kein Leckagesensor am Tankplatz (V58) |
| WLAN oder Internet weg | Kein Logging, keine Push-Nachrichten | Gerät arbeitet weiter, puffert, eskaliert lokal |
| Backend ausgefallen | Kein Logging, keine Erinnerungen | Gerät arbeitet weiter; Eskalation mangels Reaktion bis zum Piezo (Tongeber im Gerät, [sound_design](../../ux_design/sound_design.md)) |
| Apple TV ausgefallen | Licht schaltet nicht, kein Aufwach-Signal | Tagesbeginn per Fallback-Uhrzeit oder von Hand in der Web-App; Diagnose „Licht soll an, aber dunkel“ |
| Mensch vergisst etwas | Z. B. Wartungsmodus bleibt an | Alles Manuelle hat eine Ablaufzeit |

Bauteil für Bauteil durchgegangen in der [Ausfallanalyse](../../hardware_design/failure_analysis.md).

**Nach jedem Fehler:** Definierter Zustand, auf die Uhr schauen, Ausfallzeit notieren und melden, dann normal weiter. Keine verpassten Aktionen nachholen (z. B. nicht drei Düngerdosierungen auf einmal).
