---
type: thema
status: aktuell
description: "Interaktionskonzept mit dem Encoder: Bedienelement, Seiten im Karussell, Fokus und Druck, Vorauswahl, Alarme während der Bedienung, Zuhause, Wartung und Bauteiltest, Aktion stoppen und Töne."
updated: 2026-11-04
decisions: [E56, E57, E59, E60, E61, E62, E63, E64, E65, E66]
---
# Interaktionskonzept (E59–E66)

Vorbilder waren Geräte ohne Maus und Touch: vor allem das **Nest-Thermostat** (drehbarer Ring, das ganze Gerät drückbar, keine Taste, immer nur eine Sache auf dem Bildschirm), außerdem der iPod Classic, Spielkonsolen und das erste BMW iDrive. Die Analyse dieser Vorbilder (Nest, iPod, Apple Watch, Surface Dial) steht im Archiv ([16](../archive/16_vorbilder_drehbedienung.md)), die daraus abgeleiteten Anregungen als offene Fragen in [open_questions](../project/open_questions.md). Der Encoder sitzt auf der Oberseite des Gehäuses (E67).

## Bedienelement (E59)

**Ein Drehencoder mit Druckfunktion, keine Tasten, zwei Gesten:**

| Geste | Wirkung |
|---|---|
| Drehen | Bewegt den Fokus eine Station weiter, eine Raste ist ein Schritt. Im Dunkeln: weckt nur |
| Kurz drücken | Löst den Button aus, der gerade den Fokus hat. Hat kein Button den Fokus, passiert nichts |

- **Kein langer Druck.** Zurück geht über den Eintrag „Zurück“ am linken Anschlag oder durch Weggehen (E64). So kann ein Druck schon beim Herunterdrücken reagieren. Der lange Druck bleibt als Reserve unbelegt (V42).
- Zeigt der Prototyp, dass Tasten fehlen (V43), bräuchten sie einen zweiten MCP23017. Am ersten ist kein Pin frei (E108).
- Gewählt ist ein Elma E33 mit IP68 (E68), bestellt mit 32 Rasten (E120, Details in [encoder](../hardware/display_and_controls/encoder.md)). „Kräftig nach links“ braucht damit eine ganze Umdrehung, oder die Firmware rechnet um. Der Ton pro Raste (E66) kommt 32-mal pro Umdrehung.

## Seiten: eine Sache pro Seite (E60)

Es gibt kein Dashboard und möglichst keine Listen, sondern immer **eine Sache pro Seite**. Die Seiten liegen in Reihen nebeneinander, höchstens zwei Ebenen tief (die Info liegt vorerst eine Ebene tiefer, offen in [open_questions](../project/open_questions.md), „Info“).

```
Ebene 0  Ruhe (dunkel, atmende Pixel) · in der Wartung: Wartungsseite

Ebene 1  Karussell
         |◀ [Alarm/Warnung] [Sperre] [ATO-Fehler] [Wartung] [Aktion läuft] · Temperatur · Leitwert · … · Menü ▶|
            └──────────────── erscheinen nur bei Bedarf ───────────────┘                                immer ganz rechts

Ebene 2  Menü          |◀ Zurück · Nebel · Nachfüllen · Düngen · Wartung starten · Info ▶|
         Bauteiltest   |◀ Zurück · Heizer · Peltier · Nebler · ATO-Pumpe · Dünger · CO2 · Umwälzpumpe ▶|   (über „Test“ auf der Wartungsseite)

Ebene 3  Info          |◀ Zurück · Verbindungen · Firmware und Uptime · Letzter Neustart ▶|
```

**Anschlag statt Kreis:** Jede Reihe hat einen Anfang und ein Ende. Am Ende geht es nicht weiter, ein eigener Ton und ein kurzes Zurückfedern der Seite zeigen den Anschlag. Damit geht vieles blind:
- **Kräftig nach links** heißt im Karussell immer: das Wichtigste. In Menü und Bauteiltest: „Zurück“.
- **Kräftig nach rechts** heißt im Karussell immer: Menü, egal wie viele Sonderseiten gerade da sind.

Eine Statusseite „Luftfeuchte“ gibt es nicht, das Gerät hat keinen Feuchtesensor (Nutzer).

**Sonderseiten** erscheinen nur bei Bedarf, immer links und nach Wichtigkeit geordnet. Sie verschieben die Statusseiten, das Menü bleibt am Anschlag.

**Paginierung:** Beim Drehen erscheint eine Zeile Punkte (wie beim iPhone) und blendet nach ein, zwei Sekunden wieder aus. Sonderseiten tragen ihre Farbe im Punkt (rot für Alarm, Wartungsfarbe für Wartung), das Menü bekommt eine eigene Form, z. B. einen kleinen Strich. Details offen ([open_questions](../project/open_questions.md)).

## Fokus und Druck (E61)

Drehen bewegt einen **Fokus** durch eine Kette, in der Seiten und Buttons gleichwertige Stationen sind, wie die Tab-Reihenfolge im Web:

```
… Temperatur → Alarm „Temp. hoch“ → [Gesehen] → [2. Option] → Wartung → [+30 min] → [Beenden] → [Test] → …
               └ man kommt auf der Seite an: Text und Buttons sichtbar, noch keiner gewählt
```

Die Paginierung zählt nur Seiten, die Buttons sind Zwischenstationen.

- **Was ein Druck bewirkt, steht immer als Text auf der Matrix.** Keine Geste hat eine unsichtbare Bedeutung, auch nicht beim Alarm.
- **Keine Popups.** Buttons stehen direkt auf der Seite. Die sichere Option ist „nichts tun“: weiterdrehen oder weggehen. Deshalb braucht es keine Buttons wie „Weiterlaufen“ oder „Abbrechen“ (V41).
- **Funktionen stehen an ihrem Objekt**, nicht im Menü (V45):

| Seite (erscheint nur bei Bedarf) | Buttons |
|---|---|
| Alarm oder Warnung | „Gesehen“, zweite Option offen ([open_questions](../project/open_questions.md), „Alarmseite“) |
| Watchdog-Sperre | „Freigeben“ |
| Nachfüllen gestoppt (Timeout) | „Freigeben“ |
| Wartung aktiv, mit Countdown | „+30 min“, „Beenden“, „Test“ |
| Aktion läuft, mit Restzeit | „Stoppen“ |

Das Menü ändert sich dadurch nie: Nebel, Nachfüllen, Düngen, Wartung starten, Info.

## Vorauswahl nur nach eigener Eingabe (E62)

**Ist ein Bildschirm die direkte Folge deiner Eingabe, hat sein erster echter Eintrag den Fokus. Alles, was von selbst erscheint oder auf das man erst zugeht, kommt ohne Auswahl.**

| Situation | Wer hat sie ausgelöst? | Vorauswahl |
|---|---|---|
| Aufwecken | Du, aber blind | Nein. Die erste Eingabe weckt nur |
| Alarm erscheint, auch mitten im Bedienen | Das Gerät | Nein |
| Wartung läuft ab, Vorwarnung (E56) | Das Gerät | Nein |
| Automatische Nebelsession startet | Das Gerät | Nein |
| Menü, Bauteiltest oder Info geöffnet | Du | Ja, der erste echte Eintrag. „Zurück“ steht links davon, hat aber nie den Fokus |

Im Bedienfluss ist die Aufmerksamkeit schon da, dann spart die Vorauswahl einen Schritt. Wer erst herantritt, womöglich panisch oder im Halbschlaf, soll mit einem Druck nichts auslösen, was er noch nicht gelesen hat.

**Die erste Eingabe im Dunkeln weckt nur.** Sie blättert nicht und löst nichts aus, man sieht zuerst die wichtigste Seite. Ein Druck genau während des Ausblendens zählt noch als „wach“, sonst wirkt das Gerät, als hätte es ihn verschluckt.

**Preis:** Quittieren ist kein einzelner Druck, sondern drehen und drücken. Ob das im Halbschlaf gut geht, prüft der Prototyp ([open_questions](../project/open_questions.md#früh-am-prototyp-testen)).

## Alarme während der Bedienung: nie wegreißen (E63)

Erscheint ein Alarm oder die Vorwarnung der Wartung, während man gerade bedient, **bleibt die Anzeige auf der aktuellen Seite**:
- Der Ton zeigt, dass etwas los ist, die Paginierung zeigt rot, wo.
- Der Weg dorthin ist immer derselbe: **kräftig nach links**. Aus dem Menü heraus: „Zurück“, dann kräftig nach links.

Wer gerade nicht bedient, wird ohnehin nicht weggerissen: Nach dem Zeitablauf ist das Gerät zu Hause, beim nächsten Aufwecken ist die Alarmseite als Erstes da.

Warum das geht: **Am Gerät zählen nie Sekunden.** Alles, was schnell gehen muss, erledigt das Gerät selbst (Hauptschalter, Watchdog, Laufzeitgrenzen, Thermostat im Heizer, E6, E7). Alarme an den Menschen betreffen Lagen, die sich über Minuten oder Stunden entwickeln, und die Reaktion ist meist körperlich (Stecker ziehen, Wasser aufwischen).

**Quittieren:** Auf der Alarmseite steht ein Button „Gesehen“ (Arbeitstitel, gleiches Wort wie in der Web-App). „Alarm beenden“ wäre falsch, weil Quittieren das Problem nicht beendet (E16). **Quittieren ändert nur den Ton, nie die Information:** Ton und Eskalation hören auf, die Seite bleibt mit demselben Text stehen, bis der Wert wieder normal ist. Nur der Button ändert sich.

## Zuhause und Zeitablauf (E64)

- Nach ein paar Sekunden ohne Eingabe kehrt das Gerät **nach Hause** zurück. Das erledigt die meisten Wege zurück: aufwecken, draufschauen, weggehen.
- **Zuhause** ist normalerweise der dunkle Ruhezustand. **Während der Wartung ist es die Wartungsseite** mit dem Countdown, die Anzeige geht dann nicht in den Ruhezustand.
- **Die laufende Wartung ist überall sichtbar**, auf jeder Seite und im Ruhezustand. Sie unterdrückt die passenden Alarme (E124), wer sie vergisst, verlässt sich auf eine Überwachung, die zum Teil gerade aus ist. Darstellung offen: Rahmen in der Wartungsfarbe, Statusleiste oder die atmenden Pixel in der Wartungsfarbe. Favorit ist Rahmen plus atmende Pixel ([open_questions](../project/open_questions.md)).
- Wer die Wartungsseite verlässt, um z. B. die Temperatur anzusehen, **beendet die Wartung nicht**.

## Wartung und Bauteiltest (E56, E65)

**Wartungsseite:** Countdown und die Buttons „+30 min“, „Beenden“ und „Test“.

**Vorwarnung vor dem Ende (E56):**
- **2 Minuten vor dem Ende** kommt ein sanfter Ton, die Wartungsseite zeigt den Countdown.
- **Nichts ist vorausgewählt.** Wer weiterarbeiten will, dreht auf „+30 min“ und drückt. Fürs Beenden muss man nichts tun, das passiert nach den 2 Minuten ohnehin. „Beenden“ ist für den, der fertig ist und nicht warten will.
- Wer gerade eine andere Seite bedient, wird nicht dorthin geholt (E63).
- **Ohne Reaktion** endet die Wartung wie geplant, danach kommt die Push-Nachricht für die Einträge (E55).
- **Verlängern geht beliebig oft**, jedes Mal mit neuer Vorwarnung. Die Ablaufzeit als Schutz gegen Vergessen bleibt erhalten (E17).
- **Der Vorwarnton kommt immer**, auch bei abgeschalteten Bedienungstönen und in der Nachtruhe. Er gehört zur bewusst gestarteten Wartung.
- Verlängern und Beenden gehen auch in der Web-App (E50).

**Bauteiltest (E65):** „Test“ auf der Wartungsseite öffnet eine Reihe mit **einer Seite pro Bauteil**. Jede Seite zeigt den Sensor, an dem man die Wirkung sieht, und einen Button zum Ein- und Ausschalten:

| Bauteil | Wert auf derselben Seite |
|---|---|
| Heizer | Wassertemperatur |
| Peltier | Wassertemperatur |
| ATO-Pumpe | Füllstandssensor nass oder trocken |
| Nebler, Dünger-Pumpe, CO2-Ventil, Umwälzpumpe | Kein passender Sensor, man schaut hin (Nebler: E65) |

- **Ein Leck und Fehler am Gerät** werden auch im Bauteiltest gemeldet (E124).
- **Wer die Seite verlässt, schaltet das Bauteil aus.** So läuft höchstens das Bauteil der sichtbaren Seite, und nichts läuft roh weiter, das man nicht mehr sieht.
- Der Bauteiltest endet spätestens mit dem Wartungsmodus.
- Offen: Zeitablauf, solange ein Bauteil an ist (der Heizer braucht Minuten, bis sich die Temperatur bewegt), und ob ein Test zwei Bauteile gleichzeitig braucht ([open_questions](../project/open_questions.md)).

## Aktion stoppen (E57)

- Solange eine Aktion läuft, gibt es eine eigene Seite im Karussell mit Icon, Restzeit und dem Button „Stoppen“, z. B. Nebelwolke und „3:20“.
- Gilt für manuell ausgelöste Aktionen und für eine **laufende automatische Nebelsession**. Diese eine Session entfällt, die nächste kommt normal. Typischer Fall: Man steht vor dem Becken, fotografiert, und die geplante Nebelsession startet.
- **Nicht** für Heizen, Kühlen, ATO und CO2. Wer dort eingreifen will, nimmt den Wartungsmodus.
- Abgebrochene Mengen werden nicht nachgeholt (E9): Eine abgebrochene Düngerdosis bleibt eine halbe Dosis, abgebrochenes Nachfüllen holt die ATO beim nächsten regulären Vorgang nach.
- Stoppen geht auch in der Web-App (E50).

## Töne als Navigationshilfe (E66)

- Ein Ton pro Raste beim Blättern.
- Ein anderer Ton am Anschlag, er ersetzt den fühlbaren Anschlag, den der Encoder nicht hat.
- Ein Klick beim Auslösen eines Buttons.

Sie zählen zu den Bedienungstönen (siehe [sound_design](sound_design.md)). Ausgestaltung im Sounddesign ([open_questions](../project/open_questions.md)).

## Offene Punkte

Die offenen Fragen zum Interaktionskonzept stehen in [open_questions](../project/open_questions.md) unter „Bedienung am Gerät“.
