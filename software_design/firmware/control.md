---
type: thema
status: aktuell
description: Regelung von Kühlen, Heizen, ATO, CO2, Umwälzpumpe und Leitwert mit den Verriegelungen und Sicherheitsregeln, die immer gelten.
decisions: [E30, E31, E33, E35, E58, E70, E71, E97, E105, E106]
---
# Regelung

## Sommer: Kühlen
In Stufe 3 schaltet ein D4184 das Peltier ein und aus (E97), ab Stufe 4 die H-Brücke in Richtung „Kühlen“ ([project_plan](../../project/project_plan.md)). Zweipunktregelung mit Hysterese (z. B. ein bei 22,5 °C, aus bei 21,5 °C). Die Lüfterdrehzahl folgt per PWM der Kühlkörpertemperatur. Das Peltier wird **nur ein- und ausgeschaltet, nicht per PWM gedimmt**: Schnelle Thermozyklen sind der Hauptverschleißmechanismus von Peltier-Elementen, wenige lange Zyklen schonen es.

## Winter: Heizen
Primär über den Heizer (1–2× Nissō Super Mini, E71, [heating](../../hardware_design/actuators/heating.md)), gleiche Hysterese-Logik. Der Heizer hat einen eigenen festen Thermostat (26 °C ± 2,5 °C). Die Solltemperatur bleibt deshalb **deutlich unter 23,5 °C**, sonst schaltet er sich selbst ab, und die Diagnose „Heizung wirkt nicht“ meldet einen Fehler, den es nicht gibt. **Die Einschaltdauer wird mitgeschrieben:** Sie misst nebenbei den echten Wärmebedarf (Einschaltdauer × Heizleistung = Wärmeverlust des Beckens) und zeigt, ob ein zweiter Heizer nötig ist ([project_plan](../../project/project_plan.md), Stufenplan Temperatur). Peltier-Heizen als Backup (ab Stufe 4): H-Brücke in Richtung „Heizen“, Noctua auf Minimaldrehzahl. Beim Wechsel der Stromrichtung gilt eine **Totzeit von ca. 5 Minuten stromlos**, damit sich das Temperaturgefälle im Element abbaut. Das vermeidet mechanischen Stress auf die internen Lötstellen.

## ATO (Nachfüllen)
- Sensor 1 (Arbeitsniveau) trocken → Peristaltikpumpe läuft, bis Sensor 1 wieder nass ist.
- Sensor 2 (Überfüllschutz) nass → Pumpe hart aus, Alarm.
- Maximale Pumplaufzeit **pro Nachfüllvorgang** und **pro Tag**. Wird eine Grenze erreicht, stoppt die Pumpe und es gibt eine Warnung.

**Offen:** welche Rolle die zwei Sensoren haben. Frage und Optionen stehen in [open_questions](../../project/open_questions.md) („Rolle der Füllstandssensoren klären“).

**Weitere Regeln** (aus der Recherche zur Pumpe, Pumpe und Ansteuerung in [dosing_pumps](../../hardware_design/actuators/dosing_pumps.md)):
- **Entprellung:** Ein Sensor gilt erst nach 10–30 s durchgehend gleichem Signal als umgeschaltet (Wellen).
- **Timeout pro Vorgang** ca. das Doppelte der kalibrierten Füllzeit (ca. 8 min). Danach **Fehlerzustand, der manuell freigegeben werden muss** (am Encoder oder in der Web-App, E53), statt nur einer Warnung.
- **Sperrzeit** von mindestens 15 Minuten zwischen zwei Füllvorgängen.
- **Kein Nachfüllen in der Nachtruhe** (Pumpengeräusch im Schlafzimmer). Der Puffer zwischen den Sensoren deckt die Nacht ab.
- **Plausibilität:** unterer Sensor trocken, oberer nass → Defekt, Pumpe sperren.
- **Servo-Signal nur im Vorwärts- und Stoppbereich** (≤ 1600 µs), Rückwärts ist in der Firmware gesperrt.

## CO2
- **Rein zeitgesteuert:** Das Magnetventil öffnet und schließt nach dem Tagesplan (siehe Tagesrhythmus in [operation](operation.md)). Die Menge bestimmt das Nadelventil.
- **Keine Rückkopplung**, weil es im Gerät keinen pH-Sensor gibt (E33, siehe [ph](../../hardware_design/sensors/ph.md)). Ob die Dosierung passt, zeigt die wöchentliche Handmessung.

## Umwälzpumpe
Läuft immer, außer im Wartungsmodus. Ihr sicherer Zustand ist „an“: Ohne aktives Signal der Firmware läuft sie, abgeschaltet wird sie nur aktiv (E58, Hardware in [hardware_design/overview](../../hardware_design/overview.md)).

## Leitwert
Nur Messung, keine Regelung hängt daran (E35). Die Firmware schickt dem EZO-EC regelmäßig die Temperatur von DS18B20 Nr. 1, bei dessen Ausfall von Nr. 2, zur Temperaturkompensation (E69, E70). Fallen beide aus, wird der Leitwert als „unsicher“ markiert.

## Verriegelungen und Sicherheitsregeln
- Heizen wird gesperrt, wenn sich die Temperatursensoren um mehr als ca. 1 °C widersprechen oder einer ausfällt. Voraussetzung: einmaliger **Offset-Abgleich** aller Fühler bei der Inbetriebnahme, sonst lösen die ±0,5 °C Toleranz des DS18B20 die Regel schon im Normalbetrieb aus (siehe [temperature](../../hardware_design/sensors/temperature.md)). Es gibt nur zwei Fühler, keine 2-aus-3-Logik (E70).
- Ein DS18B20-Wert von genau 85,0 °C (Startwert nach Spannungseinbruch) oder −127 °C (Lesefehler) sowie jede Messung mit falscher Prüfsumme (CRC) gilt als ungültig und wird wie ein ausgefallener Fühler behandelt (E70).
- Peltier-Heizen und Heizer sind gegeneinander verriegelt.
- **Verriegelung Nebler ⟷ Peltier: nur Reserve** (E30). Das Netzteil GST220A12 braucht sie nicht ([power_supply](../../hardware_design/power_supply.md), „Strombedarf“). Bleibt in der Firmware als Option: Während einer Nebelsession pausiert das Peltier. Dank der Trägheit des Wassers bewegt sich die Temperatur in den wenigen Minuten nur um Zehntelgrade.
- **Obergrenze der Wassertemperatur** (E105): Über 27 °C sind Heizer und CO2 gesperrt, Alarm. Der Hauptschalter geht aus, außer es wird gerade gekühlt. Wird das Wasser damit in einer Stunde nicht kühler, liegt es am Zimmer: Der Hauptschalter darf wieder an und bleibt an, bis das Wasser unter 26 °C war. Der Heizer bleibt bis unter 26 °C gesperrt. **Der Nebler wird nie gesperrt**, er ist nur aus, solange der Hauptschalter aus ist. Fängt einen durchlegierten Heizer- oder Nebler-Schalter ab ([Ausfallanalyse](../../hardware_design/failure_analysis.md), MA8).
- **Klemmendes Peltier** (E106, ab Stufe 3): Ist das Peltier aus, steht nach dem Nachlauf auch der Lüfter. Wird der Kühlkörper trotzdem heiß (über ca. 50 °C), läuft das Peltier ungewollt: Hauptschalter aus, Alarm.
- Heizer nur frei, wenn der Wasserstand „OK“ meldet. Ob der Heizer selbst einen Trockenlaufschutz hat, ist offen ([open_questions](../../project/open_questions.md)).

Diese Schutzregeln gelten immer. Sie sind keine Alarmgrenzen und lassen sich in der Web-App nicht verstellen. Die Alarmgrenzen dagegen sind dort frei einstellbar (E52).

**Was die Schaltung von der Firmware verlangt** (umgekehrte Logik bei Umwälzpumpe und Lüfter, Neuaufsetzen des MCP23017 nach jedem Start, Servo-Signal nur bei eingeschaltetem Pumpenschalter): Abschnitt „Folgen für die Firmware“ in der [Verbindungstabelle](../../hardware_design/connection_table.md).
