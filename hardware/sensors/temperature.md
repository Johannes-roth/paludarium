---
type: thema
status: aktuell
description: Wassertemperatur mit zwei DS18B20 (DFRobot KIT0021), die Erkenntnisse zu Genauigkeit und Abgleich und die Montage.
updated: 2026-11-03
decisions: [E70]
---
# Temperatur

## Erkenntnisse

- **±0,5 °C beim DS18B20 klingt schlecht, ist aber unkritisch.** Es ist die *Worst-Case*-Toleranz des Chips über den Bereich −10 bis +85 °C. Für die Tiere ist es egal, ob das Becken 22,0 oder 22,4 °C hat. Wichtig sind **Stabilität und Wiederholbarkeit**, und die sind gut. Auflösung: 0,0625 °C bei 12 bit.
- **Der eigentliche Haken:** Die Sicherheitsregel sperrt das Heizen, wenn sich die Fühler um mehr als ca. 1 °C widersprechen. Zwei DS18B20, die je ±0,5 °C danebenliegen, dürfen sich laut Datenblatt aber um bis zu 1,0 °C unterscheiden. Das gäbe Fehlauslösungen. **Lösung:** einmaliger **Offset-Abgleich bei der Inbetriebnahme** (alle Fühler zusammen in dasselbe Wasser, Abweichungen als Korrektur speichern). Danach liegen sie typischerweise wenige Hundertstel auseinander.
- **PT1000 ist bei 22 °C kaum genauer.** Klasse B nach IEC 60751 heißt ±(0,3 + 0,005 · T) °C, bei 22 °C also etwa ±0,41 °C. Die ±0,3 °C von Atlas gelten bei 0 °C. Dazu braucht ein PT1000 eine analoge Auswertung und einen ADC-Kanal.
- **Gemeinsamer 1-Wire-Bus ist ein gemeinsamer Fehlerpunkt:** Hängen beide DS18B20 am selben GPIO, legt ein Kurzschluss oder ein defekter Fühler den Bus lahm und damit beide Werte. Abhilfe: jeder DS18B20 an einem **eigenen GPIO**.
- **Nur ein Messprinzip, gemeinsame Fehler abfangen (E70):** Beide Fühler sind DS18B20 an derselben Versorgung. Nach einem Spannungseinbruch meldet ein DS18B20 genau 85,0 °C (Startwert seines Registers), bei Lesefehlern −127 °C, im ungünstigen Fall beide gleichzeitig. Dann wären sie sich einig, und die Regelung hielte ein normales Becken für zu heiß und würde eventuell kühlen. Deshalb verwirft die Firmware genau diese Werte und jede Messung mit falscher Prüfsumme (CRC) ([03](../../docs/konzept/03_firmware_und_betrieb.md)). Gegen gemeinsames Herausrutschen hilft die getrennte Montage (siehe Ergebnis).
- **Gefälschte DS18B20** sind bei Billigsonden verbreitet und teils ungenauer. Bei bekannten Händlern kaufen.

## Gewählt: 2× DFRobot DS18B20

Gewählt ist das DFRobot KIT0021: Edelstahlhülse 6 × 35 mm, ±0,5 °C (−10 bis +85 °C), 90 cm Kabel, Adapter mit Pull-up. Die angesehenen Kandidaten (Stand 18. Oktober 2026) stehen im [Archiv](../../docs/archiv/09_sensorik_recherche.md#temperatur).

## Ergebnis

| Fühler | Prinzip | Anschluss | Rolle |
|---|---|---|---|
| DS18B20 Nr. 1 | Digital, 1-Wire | Eigener GPIO | Regelung, Temperaturkompensation EC |
| DS18B20 Nr. 2 | Digital, 1-Wire | Eigener GPIO | Redundanz |

Kein dritter Wert, keine 2-aus-3-Logik: Bei Widerspruch oder Ausfall wird das Heizen gesperrt (E70, V50).

**Montage:** Beide Fühler an **verschiedenen Stellen**, beide sicher unter dem niedrigsten Wasserstand (unter dem ATO-Startpunkt). Sonst messen sie gemeinsam Luft, wenn sie zusammen herausrutschen. Nicht direkt neben die Rohre oder den Heizer ([cooling](../actuators/cooling.md)). Konkrete Orte und der Vergleich mit einem Referenzthermometer vor dem Einbau: [open_questions](../../project/open_questions.md).
