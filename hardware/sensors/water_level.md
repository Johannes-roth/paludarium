---
type: thema
status: aktuell
description: Füllstand mit zwei optischen Sensoren DFRobot SEN0205 auf zwei Pegelpunkten mit Prinzip, Anordnung, Einbauort und Wartung.
updated: 2026-11-03
decisions: [E31, E92]
---
# Füllstand

## Entscheidung: der Klassiker, zwei optische Sensoren auf verschiedenen Höhen (E31)

Arbeitsniveau + Überfüllschutz, dazu Laufzeitgrenzen. Anordnung und Logik stehen [unten](#anordnung-zwei-pegelpunkte-statt-zwei-gleicher-sensoren) und in [03](../../docs/konzept/03_firmware_und_betrieb.md). Bewährt, billig, digital, nichts zu kalibrieren. Alternativen, die eher experimentell sind, werden nicht weiter verfolgt.

## Gewählt: DFRobot SEN0205

[Gravity: Photoelectric High Accuracy Liquid Level Sensor (SEN0205, Typ FS-IR02)](https://www.dfrobot.com/product-1470.html), Stand 18. Oktober 2026:

| Eigenschaft | Wert | Bedeutung für uns |
|---|---|---|
| Prinzip | Optisch (Prisma, IR), keine beweglichen Teile | Passt zu „keine beweglichen Teile“ |
| Versorgung | 5 V | Betrieb an 5 V |
| Ausgang | Digital-Pegel: low < 0,1 V, high > 4,6 V (bei 5 V), bis 12 mA. **Im Wasser High, in Luft Low** | Nicht direkt an 3,3-V-Eingänge. Anpassung über Schottky-Diode und Pull-up, ein abgefallenes Kabel liest dann „nass“ (E92, [Verbindungstabelle](../connection_table.md)) |
| Genauigkeit | ±0,5 mm Schaltpunkt | Mehr als genug |
| Bauform | 28 × 28 mm, PC-Gehäuse, 45 cm Kabel, Wandlerboard dabei | Halterung selbst drucken |
| Temperatur | −25 bis 105 °C | Unkritisch |
| Lebensdauer | Laut Hersteller 50.000 h | Rund 5,7 Jahre Dauerbetrieb |
| Preis | 6,90 $ | Zwei Stück plus Ersatz kosten fast nichts |

**Zu beachten:**
- **Fremdlicht:** Der Hersteller warnt vor hellem Licht und direkter Sonne. Die Beckenleuchte strahlt direkt aufs Wasser → Sensoren beschattet montieren, z. B. in der Filterkammer oder hinter der Rückwand. Am Prototyp mit Licht an und aus testen.
- **Biofilm** auf dem Prisma: siehe [unten](#wartung-biofilm-auf-der-prismenspitze) (Plausibilitätsregel, monatlich abwischen).
- **Spritzwasser und Kondensat** an der Spitze könnten „nass“ vortäuschen, vor allem beim Überfüllsensor über der Wasserlinie bei laufendem Nebler. Am Prototyp prüfen.

Ein Ultraschallsensor für einen kontinuierlichen Pegel ist verworfen (V23), die Recherche dazu steht im [Archiv](../../docs/archiv/09_sensorik_recherche.md#verworfen-ultraschall-v23).

## Füllstand und ATO

### Prinzip der optischen Sensoren

Kleine Kunststoff- oder Edelstahlkörper (etwa daumennagelgroß, mit M8/M12-Gewinde oder Klebehalter) mit transparenter Prismenspitze. Innen sitzen eine IR-LED und ein Fototransistor. Ist die Spitze in Luft, wird das Licht intern reflektiert; taucht sie ins Wasser, bricht es hinaus und das Signal kippt digital um.

**Gewählt ist der SEN0205** (siehe Komponenten in [hardware/overview](../overview.md)): 5 V Versorgung, Ausgang im Wasser High. Er hängt über eine Schottky-Diode mit Pull-up am MCP23017, ein abgefallenes Kabel liest „nass“ (E92, [Verbindungstabelle](../connection_table.md)).

### Anordnung: zwei Pegelpunkte statt zwei gleicher Sensoren

| Sensor | Höhe | Funktion |
|---|---|---|
| **Sensor 1** | Arbeitsniveau | Meldet „Wasser gesunken“ → Peristaltikpumpe läuft, bis der Sensor wieder nass ist |
| **Sensor 2** | Etwas höher | **Überfüllschutz.** Wird er jemals nass, ist etwas schiefgelaufen → Pumpe hart aus, Alarm |

Dazu kommen in Software eine **maximale Pumplaufzeit pro Nachfüllvorgang und pro Tag** und physikalisch der **begrenzte Vorratsbehälter**. Für die sicherheitskritische Richtung (Überfüllen) gibt es damit vier unabhängige Schichten: Arbeitssensor, Überfüllsensor, Laufzeitwächter, Vorratsvolumen.

**Offen:** welche Rolle die zwei Sensoren haben. Frage und Optionen stehen in [open_questions](../../project/open_questions.md) („Rolle der Füllstandssensoren klären“).

**Aus der Pumpen-Recherche:** Die Sensoren sitzen in einem **Beruhigungsrohr** (gegen Wellen), Signale werden 10–30 s entprellt.

**Einbauort:** Naheliegend sind die Filterkammern des Terra 30 (K2 oder K3). Unter dem Filterdeckel ist es dunkel (kein Fremdlicht) und ruhiger als im vorderen Becken. K1 meiden, dort spritzt der Mistflow. Der Pegel muss außerdem zum Mistflow passen: Dessen Sensor soll ca. 1 cm unter der Oberfläche liegen, und die Pumpe muss immer unter Wasser bleiben ([12](../../docs/konzept/12_bestand_dooa.md)).

### Wartung: Biofilm auf der Prismenspitze

Algen oder Biofilm können irgendwann „dauerhaft nass“ vortäuschen. Dann füllt das System nie nach und der Pegel sinkt unbemerkt. Gegenmittel:
- Die Spitze einmal im Monat bei der wöchentlichen pH-Messung kurz mitwischen.
- Plausibilitätsregel in Software: **„Seit X Tagen kein einziger Nachfüllvorgang → Warnung“**. Bei einem offenen Becken mit Nebler ist „keine Verdunstung“ physikalisch unmöglich.
