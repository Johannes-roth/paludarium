---
type: thema
status: aktuell
description: Was das Gerät misst, mit Verweisen auf die einzelnen Sensoren, und warum sie über I²C angebunden sind.
updated: 2026-11-02
decisions: [E34, E100, E108]
---
# Sensorik

Hier stehen die Erkenntnisse aus den Recherchen zu den einzelnen Sensoren: was wir gelernt haben, welche Modelle gewählt sind und welche Entscheidungen daraus folgen. Die kompakte Bauteilliste bleibt in [hardware/overview.md](../overview.md), hier steht das **Warum** und die Details. Welche Modelle angesehen wurden, steht im [Archiv](../../docs/archiv/09_sensorik_recherche.md).

## Übersicht: Was das Gerät misst

| Messgröße | Im Gerät? | Wie | Details |
|---|---|---|---|
| Wassertemperatur | Ja, 2× (E70) | DS18B20 wasserdicht, je eigener GPIO, DFRobot KIT0021 | [temperature](temperature.md) |
| Leitwert (EC) | Ja, **1×** (E35) | Atlas Mini Conductivity K 1.0 Kit (E69), I²C, galvanisch getrennt | [conductivity](conductivity.md) |
| Füllstand | Ja, 2 Pegelpunkte | 2× optischer Sensor DFRobot SEN0205 | [water_level](water_level.md) |
| Leckage | Ja, 1× (E79) | Adafruit 4965 im Boden des Rucksacks | [hardware/overview](../overview.md) |
| Umgebungslicht | Ja | VEML7700, Modul Adafruit 4162 (E93) | [hardware/overview](../overview.md) |
| Lüfterdrehzahl | Ja | Tacho-Signal des Noctua | [hardware/overview](../overview.md) |
| Kühlkörpertemperatur | Ja (ab Stufe 3) | DS18B20 am Kühlkörper, am 1-Wire-Bus von Nr. 2 | [hardware/overview](../overview.md) |
| Strom von Nebler und Umwälzpumpe | Ja, 2× (E109) | INA219-Module (Adafruit 904) in den Zuleitungen, U13 und U14 | [hardware/overview](../overview.md) |
| **pH** | **Nein** | **Wöchentlich manuell mit externem Messgerät**, Wert als Eintrag auf der Plattform | [ph](ph.md) |

## Schnittstelle: I²C statt Modbus/RS485 (E34)

- **RS485 mit Modbus-RTU** ist für Industrie, Landwirtschaft und lange Kabelwege gedacht. Sensoren dieser Klasse brauchen typischerweise eine eigene Versorgung (z. B. 10–30 V beim DFRobot SEN0708) und einen RS485-Transceiver am Controller. Am Nano-Becken mit Kabelwegen von wenigen Zentimetern bringt das nichts.
- **I²C** geht direkt an den ESP32, mehrere Sensoren teilen sich zwei Leitungen, und gängige Sensorboards (z. B. Atlas Scientific EZO) unterstützen es.
- **Zwei I²C-Busse (E108):** Am ersten hängt nur der MCP23017 mit den Sicherheitssignalen (Füllstand, Leck, Watchdog, Lastschalter). Am zweiten hängen RTC, Lichtsensor, EZO-EC und die beiden Strommesser. Ein hängendes Modul am zweiten Bus kann so die Sicherheitssignale nicht blockieren (E100). Adressen am zweiten Bus: Lichtsensor 0x10, Strommesser 0x40 und 0x41, EZO-EC 0x64, RTC 0x68 ([Verbindungstabelle](../connection_table.md), C04).
- **Analoge Ausgänge** meiden: Der ADC des ESP32 ist ungenau (siehe V2 in [decisions](../../project/decisions.md)). Wenn ein Sensor nur analog kann, dann nur mit externem ADC.
