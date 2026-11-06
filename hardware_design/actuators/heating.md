---
type: topic
status: current
description: Heizung mit dem gewählten Heizer Nissō Super Mini 20 W, Einbau, Sicherheit, mitgeliefertem Netzteil und Wärmebedarf.
decisions: [E7, E71, E97]
---
# Heizung

Hier steht alles zum Heizer: gewähltes Modell, Einbau, Sicherheit und Wärmebedarf. Die Marktübersicht und die Recherche zum Selbstbau stehen im [Archiv](../../archive/19_heizung_recherche.md). **Woanders stehen:** Strom, Sicherung F3 und Pins in [hardware_design/overview](../overview.md) (Gesamtsystem) und [power_supply](../power_supply.md), die Regelung und Verriegelungen in [control](../../software_design/firmware/control.md), das Heizen per Peltier in [cooling](cooling.md#heating-by-reversing-the-polarity), die Reihenfolge der Umsetzung im Stufenplan in [project_plan](../../project/project_plan.md). Heizen und Kühlen bleiben in getrennten Dateien.

## Gewählter Heizer

E71. Noch nicht bestellt: Die Temperatur kommt laut Projektplan zuletzt, in Stufen ([project_plan](../../project/project_plan.md)).

**Ziel:** 1–2× **Nissō NEW Protect Auto Super Mini 20 W** (Marukan Nissō, Modell NHA-110) oder das offenbar baugleiche Modell von **MINEHO** (ebenfalls 12 V / 20 W, gleiche Werbeaussagen; dass es dasselbe Gerät ist, ist eine Vermutung). Ein fertiger Aquarienheizer, der direkt mit 12 V läuft.

| Eigenschaft | Wert |
|---|---|
| Spannung | **12 V DC** |
| Leistung | 20 W, also ca. 1,7 A |
| Thermostat | **fest 26 °C ± 2,5 °C**, nicht einstellbar, keine Anzeige |
| Ausgelegt für | bis ca. 8 L (Hersteller) |
| Maße | 130 × 40 × 16 mm (laut Angebot; die Herstellerseite nennt 25 × 16 × 130 mm) |
| Material | Keramik-Heizelement, Gehäuse aus ABS |
| Bezug | Nissō nur in Japan (z. B. Monotaro, Rakuten, ca. 4.000 ¥), MINEHO nur in den USA (eBay, ca. 25 $). Dazu Versand und 19 % Einfuhrumsatzsteuer |
| Anschluss | 12-V-Hohlstecker Mitte Plus, Maß offen (siehe „Mitgeliefertes Netzteil“) |
| Nicht belegt | Trockenlaufschutz, Kabellänge |

**Einbauort:** im Durchgang unten zwischen Filterkammer 1 und 2, gemessen **200 × 75 × 60 mm**. Zwei Heizer passen übereinander (2 × 16 mm). Durch diesen Durchgang fließt das Wasser von K1 nach K2, er darf also nicht zugestellt werden. Der Heizer muss von oben durch den Schacht eingeführt werden, dessen Maße noch offen sind ([open_questions](../../project/open_questions.md)).

**Elektrisch:** eigenes D4184-Modul, 5-A-Sicherung (F3), gleiche Hysterese-Logik wie beim Peltier. Zwei Heizer ziehen zusammen 3,3 A. Beide hängen an **einem gemeinsamen D4184** mit je einer eigenen Ausgangsbuchse (E97). Leitungen in der [Verbindungstabelle](../connection_table.md), Baugruppe G.

**Warum ein Fertigheizer** (E71):
- **Keine selbst gebaute Abdichtung.** Eine Tauchhülse mit Epoxid oder Kabelverschraubung ist ein Leckagerisiko (V51).
- **Eigener Thermostat als grobe zweite Grenze** gegen zu warmes Wasser, unabhängig von unserer Firmware. Die Solltemperatur von ca. 22 °C liegt darunter, er stört die Regelung also nicht.
- **Fester Wert:** Wir schalten den Heizer ständig ein und aus. Ein einstellbarer Heizer müsste sich den Sollwert ohne Strom merken, beim festen Wert gibt es nichts zu vergessen.
- **Keine Anzeige** (Calm Tech), flach, passt in den Durchgang.

**Rollen:** Der Heizer ist der primäre Winterheizer (lautlos, der Lüfter muss nicht laufen). Peltier-Heizen bleibt Backup-Pfad. In welcher Reihenfolge das eingebaut wird und ob Peltier-Heizen den Heizer später ersetzt, regelt der Stufenplan ([project_plan](../../project/project_plan.md)).

**Sicherheitsauflagen:**
1. **Betrieb nur unter Wasser.** In Software gekoppelt: Heizung nur frei, wenn der Wasserstand „OK“ meldet. Ob der Heizer selbst einen Trockenlaufschutz hat, ist nicht belegt. Der Hersteller wirbt damit, dass sich Papier daran nicht entzündet. Das spricht für eine niedrige Oberflächentemperatur, ist aber kein Nachweis.
2. **Position in der Strömung** der Umwälzpumpe, damit die Wärme verteilt wird. Die Temperaturfühler nicht direkt daneben ([temperature](../sensors/temperature.md)).
3. **Kein Kontakt zum Glas.** Laut Hersteller des Beckens können punktuelle Hitze und schnelle Temperaturwechsel das Glas springen lassen ([paludarium](../../industrial_design/paludarium.md)).
4. **Solltemperatur deutlich unter 23,5 °C**, sonst schaltet der eigene Thermostat ab (Toleranz ± 2,5 °C), siehe [control](../../software_design/firmware/control.md).
5. **Grenze des eigenen Thermostats:** Im ungünstigsten Fall greift er erst bei 28,5 °C. Für die Caridina ist das schon gefährlich warm. Er ist eine Notbremse, kein Ersatz für die eigene Regelung.

**Wie viel Leistung?** Grob geschätzt braucht das Becken dauerhaft ca. 10–13 W, die Spanne reicht von 8 bis 25 W (Rechnung [unten](#wärmebedarf-abschätzung)). Ein Heizer reicht vermutlich, zwei bringen Reserve für Wasserwechsel und kalte Nächte. Das klärt Stufe 1 des Stufenplans.

## Mitgeliefertes Netzteil

Laut Typenschild (Screenshot aus einem YouTube-Review, siehe [Quellen](#quellen)), Vertrieb Marukan Nissō:

| Eigenschaft | Wert |
|---|---|
| Modell | XY-1202000-P (Xing Yuan Electronics) |
| Eingang | 100–240 V, 50/60 Hz, 0,6 A |
| Ausgang | **12 V DC, 2,0 A**, Hohlstecker **Mitte Plus** |
| Sonstiges | Prüfzeichen PSE (Japan) und TÜV SÜD, IP20, bis 40 °C Umgebung, Netzstecker Typ A (Japan/USA) |

**Was das bedeutet:**
- **Bestätigt 12 V Gleichspannung.** Das Gerät versorgt den Heizer direkt, das Netzteil wird nicht verwendet (wie beim Mistflow und beim AQ-75C).
- **2 A ist die Belastbarkeit des Netzteils, nicht der Verbrauch des Heizers.** 20 W bei 12 V sind ca. 1,7 A, das Netzteil hat also rund 20 % Reserve. Vermutlich auch für einen kurzen Einschaltstrom, falls das Keramikelement kalt etwas mehr zieht. An F3 (5 A, träge) ändert das nichts, auch nicht mit zwei Heizern.
- **Hohlstecker Mitte Plus:** Das Maß (5,5 × 2,1 oder 5,5 × 2,5 mm) ist noch offen ([open_questions](../../project/open_questions.md)). Wie beim CO2-Ventil endet der Heizer also in einem 12-V-Hohlstecker. **Verwechslungsschutz durch Beschriftung (E80):** Vertauscht würde das CO2-Ventil öffnen, sobald geheizt wird, auch nachts, und der Heizer liefe nach dem CO2-Zeitplan ([power_supply](../power_supply.md)).
- **100–240 V:** Mit einem Reiseadapter für Typ A läuft das Netzteil auch in Deutschland. Damit lässt sich ein Heizer nach der Ankunft vorab allein testen, z. B. in einem Eimer mit Thermometer, wo sein Thermostat wirklich abschaltet. Das Netzteil (IP20) dabei vom Wasser fernhalten. Am Becken mit Garnelen ist das kein Dauerbetrieb: Allein heizt der Heizer auf seine 26 °C.

## Anforderung

- **12 V** (unser Netzteil), zusammen ca. 20–40 W.
- **Passt in den Durchgang** zwischen Filterkammer 1 und 2 (gemessen 200 × 75 × 60 mm) und lässt sich von oben durch den Schacht einführen.
- **Für Dauerbetrieb unter Wasser gemacht.** Keine selbst gebaute Hülse oder Abdichtung (V51).
- **Nur garnelenverträgliche Materialien im Wasser:** Edelstahl (316 besser als 304), Glas, Silikon, PTFE, Kunststoffe für Aquarien. **Kein Kupfer, Messing oder Nickel.**

## Wärmebedarf (Abschätzung)

Grobe Abschätzung für Wasser 22 °C bei ca. 18 °C Raumtemperatur (4 °C Unterschied):

| Posten | Rechnung | Ergebnis |
|---|---|---|
| Verlust über Glas und nasse Außenflächen | ca. 0,15 m² × ca. 8 W pro m² und Grad × 4 °C | ca. 5 W |
| **Verdunstung** | Annahme 285 ml pro Tag ([dosing_pumps](dosing_pumps.md), noch nicht gemessen). Jedes verdunstete Gramm nimmt ca. 2,45 kJ mit | ca. 8 W |
| Abwärme der Umwälzpumpe | 1–3 W landen im Wasser | ca. −2 W |
| **Bedarf im Dauerbetrieb** | | **ca. 10–13 W**, realistische Spanne 8–25 W |

- **Verdunstung ist der größte Posten.** Die Kaskade über die nassen Matten und der Nebler treiben sie hoch. Ein geschlossenes Würfelbecken mit 8 L verliert deutlich weniger.
- **Das gleicht sich aus:** Der Nissō ist für 26 °C gebaut, seine Angabe „bis ca. 8 L“ gilt vermutlich für 8–10 °C über Raumtemperatur. Wir brauchen nur ca. 4 °C, und der Wärmeverlust wächst ungefähr mit diesem Unterschied. Ein Heizer mit 20 W hat damit grob die doppelte Reserve.
- **Knapp wird es nach dem Wasserwechsel:** 2,5 L Leitungswasser mit 15 °C bringen ein Defizit von ca. 73 kJ. Mit einem Heizer bleiben nach Abzug der Verluste ca. 8 W übrig, das Aufholen dauert etwa 2,5 Stunden. Mit zwei Heizern etwa 45 Minuten.
- **Und in kalten Nächten:** Bei 15 °C im Raum (z. B. Fenster offen) steigt der Bedarf auf ca. 18–20 W. Ein Heizer läuft dann an der Grenze.
- **Messen statt rechnen:** Stufe 1 des Stufenplans ([project_plan](../../project/project_plan.md)) prüft die Leistung mit einem günstigen 20-W-Heizer. Später schreibt die Firmware die Einschaltdauer mit ([control](../../software_design/firmware/control.md)): Läuft ein 20-W-Heizer die Hälfte der Zeit, verliert das Becken 10 W.

## Fertige Heizer mit Kleinspannung

Die Marktübersicht der fertigen Heizer mit Kleinspannung und die angesehenen Heizelemente für einen Selbstbau (V51, V52, mit der Rechnung zum Heizkabel im Durchgang) stehen im [Archiv](../../archive/19_heizung_recherche.md). Was davon für den aktuellen Stand gilt:

- **USB-Heizer als Rückfalloption:** zwei à 10 W an einem eigenen 5-V-Wandler **hinter** dem Hauptschalter. Nicht am vorhandenen 5-V-Kreis: Der liegt vor dem Hauptschalter und ist durch die Matrix schon belastet.

## Quellen

- Nissō Super Mini 20 W: [Marukan](https://page.mkgr.jp/product/13294/), [Monotaro](https://www.monotaro.com/g/07048475/), [Aqua Tailors](https://aquatailors.jp/SHOP/443000122000.html)
- [MINEHO 12 V / 20 W (Amazon USA)](https://www.amazon.com/MINEHO-Aquarium-Heater%EF%BC%9ALow-Covering-Ultrathin/dp/B08LKN39RS)
- Typenschild des mitgelieferten Netzteils: Screenshot aus einem [Review der Nissō Super Mini von VIVA AQUA auf YouTube](https://www.youtube.com/watch?v=rvaSz9tEAZE) (09.11.2021, 10 W und 20 W). Die Werte stehen oben unter „Mitgeliefertes Netzteil“.

Quellen zu den übrigen angesehenen Heizern und Heizelementen stehen im [Archiv](../../archive/19_heizung_recherche.md#quellen).
