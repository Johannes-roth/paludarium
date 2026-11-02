# 04 · Bedienung und Alarme

*Stand: 1. November 2026. Umbau, Teil A ([15](../archiv/15_review_protokoll.md)): Wartung unterdrückt nur die passenden Alarme (E124), Nebler im Bauteiltest ohne Messwert (E65), keine Seite „Luftfeuchte“ im Karussell (Nutzer), Encoder mit 32 Rasten (E120), Piezo PUI (E121), Bedienhinweis bei Matrix ohne 3,3 V (E116), Tasten-Pins seit E108 belegt, die Frage zur hängenden Matrix nach 08. Davor 26.10.: Interaktionskonzept am Gerät ergänzt (E59–E66): Seiten statt Popups, Vorauswahl nur nach eigener Eingabe, kein langer Druck. E56 und E57 entsprechend geändert. Verweis auf die Vorbild-Analyse (16) und Encoder oben (E67) ergänzt. Encoder-Modell gewählt (E68).*

## Calm Tech als übergeordnetes Designprinzip

Gilt für das ganze System, nicht nur für Alarme:

- Technik fordert **so wenig Aufmerksamkeit wie möglich**.
- Sie informiert über die **Peripherie** (eine LED aus dem Augenwinkel) statt über das Zentrum (Ton, Bildschirm).
- Sie wird **erst lauter, wenn es wirklich nötig ist**.
- Sie bleibt auch bei Ausfällen verständlich.

Das Gerät steht im Schlafzimmer: **Dunkel und still ist der Normalzustand.**

## Lokale Bedienung am Gerät

Alles hier funktioniert ohne WLAN und ohne Internet.

### Was man am Gerät tun kann (E51)

Am Gerät gibt es nur, was man vor Ort braucht. Die Web-App ist im Alltag die Zentrale ([06](06_plattform.md)). Was ohne Davorstehen sinnvoll ist, geht auch dort. **Nur am Gerät** gibt es, was nur Sinn ergibt, wenn man davorsteht und hinsieht: Watchdog-Sperre aufheben und Bauteiltest (E50).

| Funktion | Hinweise | Wo im Interaktionskonzept |
|---|---|---|
| **Status auf einen Blick** | Ampel, Sensorwerte, was gerade läuft | Statusseiten im Karussell |
| **Info-Seite** | WLAN-, Cloud- und Matter-Status, Firmware-Version, Uptime, Grund für den letzten Neustart (Watchdog, Spannungseinbruch, Absturz), Fehlercode zum Notieren beim Debuggen | Menü → Info |
| **Alarme und Fehler ablesen und quittieren** | Quittieren heißt „bekannt, solange es nicht schlimmer wird“ (siehe unten) | Alarmseite, Button „Gesehen“ (E63) |
| **Aktionen** | Mit eingebauter Logik und Schutz, z. B. Nebel für einige Minuten, jetzt nachfüllen (läuft bis zum Sensor, mit Laufzeitgrenze), jetzt düngen (eine Dosis). **Eine laufende Aktion lässt sich stoppen**, auch eine automatische Nebelsession (E57) | Starten im Menü, Stoppen auf der Aktionsseite |
| **Wartungsmodus** an und aus | Mit Ablaufzeit (E17). 2 Minuten vor dem Ende Vorwarnung, verlängern oder beenden (E56). Beim Beenden kommt eine Push-Nachricht, auf dem Handy trägt man ein, was gemacht wurde (E55) | Starten im Menü, alles Weitere auf der Wartungsseite |
| **Bauteiltest** | Einzelne Bauteile roh ein und aus. **Nur im Wartungsmodus**, endet mit ihm. **Nur am Gerät** (E50): Ein Bauteil roh einzuschalten, ohne zu sehen, was passiert, ergibt keinen Sinn | Wartungsseite → Test (E65) |
| **Watchdog-Sperre aufheben** | **Nur am Gerät** (E53). Wer eine Sicherheitssperre aufhebt, soll davorstehen und sehen, ob etwas qualmt, tropft oder riecht | Sperrseite, Button „Freigeben“ |
| **ATO-Fehler freigeben** | Am Gerät und in der Web-App (E53). Ein Timeout bedeutet meist Tank leer oder Sensor verschmutzt, das lässt sich auch aus der Ferne freigeben | Fehlerseite, Button „Freigeben“ |

**Bewusst nicht am Gerät** (V36, V39):
- **Kalibrierung** von Pumpen und Leitwertsonde: geführt in der Web-App, das Gerät führt nur aus (E54).
- **Einträge** wie Tank aufgefüllt, Sensoren gereinigt, Wasserwechsel: auf dem Handy (E55).
- **Probealarm:** Button in der Web-App (E27).
- **Tagesstart** auslösen und zurücksetzen: Web-App, zusätzlich Apple Home (E18, E50).
- **Grenzwerte und alle übrigen Einstellungen:** Web-App (E52).
- **Neustart:** Den macht der Watchdog bei Problemen selbst. Sonst steht man davor und zieht den Stecker.
- **Werksreset, Pairing-Modus, Kontoverknüpfung:** Einrichtung über Apple Home, Zurücksetzen per USB am Laptop (siehe „Einrichtung“ in [05](05_apple_home.md)).
- **Licht kurz an, Fütterungspause:** Licht über Apple Home, fürs Füttern reicht der Wartungsmodus (V39).

### Drei Zustände der Anzeige

1. **Ruhe** (99 % der Zeit): Alles ist dunkel, nur ein paar Pixel der Matrix atmen schwach. Während der Wartung ist stattdessen die Wartungsseite an (E64).
2. **Blick im Vorbeigehen:** Die Status-Pixel zeigen die Ampel. Ein kurzer Dreh weckt die Matrix und zeigt die wichtigste Seite, ohne etwas zu bewegen oder auszulösen (E62).
3. **Bedienen:** Durch Seiten blättern, Aktionen auslösen (z. B. Nebel), Wartung starten.

### Status-Pixel: dunkel darf nicht mehrdeutig sein

„Alles dunkel“ könnte auch „Gerät tot“ heißen. Deshalb:
- **Ein paar Pixel der Matrix atmen ganz schwach** (wie früher die LED bei MacBooks). Atmen heißt „ich lebe“.
- Da das Atmen von der Firmware erzeugt wird, bleibt es bei einem Absturz stehen. **Stillstand heißt „etwas stimmt nicht“.**
- Farbe als Ampel: grün/neutral = ok, gelb = Warnung, rot = Alarm.

**Geändert am 22.10.2026:** Bisher war dafür eine eigene Status-LED vorgesehen, unabhängig von der Matrix. Sie entfällt aus Designgründen. **Bewusst in Kauf genommen:** Fällt die Matrix selbst aus (Panel, Kabel, Treiber), zeigt das Gerät lokal gar nichts mehr an und merkt es auch nicht. Dann bleiben Push und Piezo, und der Wächter in der Cloud bemerkt, wenn das ganze Gerät verstummt. Zum Debuggen bei offenem Gehäuse genügt die RGB-LED auf dem ESP32-Board.

**Matrix bei hängender Firmware:** Was sie dann zeigt (eingefrorenes Bild oder eine stehende Zeile), prüft der Prototyp ([08](08_offene_fragen_und_ideen.md)). Hält der ESP32 OE fest, kann eine Zeile bis zum Neustart durch den Watchdog nach ca. 30 s hell leuchten (E111, [13](13_led_matrix.md)).

**Matrix ohne 3,3 V (E116):** Fällt der 3,3-V-Regler des DevKitC aus oder wird das DevKitC unter Strom gezogen, kann eine Zeile dauerhaft hell leuchten. Das ist bewusst akzeptiert. **Bedienhinweis:** Steht eine Zeile hell und bewegt sich nichts, das Gerät kurz vom Strom trennen, das Gehäuse öffnen, den Matrix-Stecker X5 abziehen und das Gerät wieder einstecken. Die Umwälzpumpe läuft dann weiter, die Matrix bleibt bis zur Reparatur dunkel.

### LED-Matrix

- **Leuchtet nur, wenn es etwas zu melden gibt oder wenn der Encoder benutzt wird.** Ausnahme: Während der Wartung bleibt die Wartungsseite an (E64).
- Automatisches Dimmen über Umgebungslichtsensor (LED-Matrizen sind auf kleinster Stufe oft noch hell).
- Nachtruhe: komplett aus, Aufwecken per Encoder.
- **Eigene Zeichensprache:** Wenige eigene Icons (Tropfen, Thermometer, Nebelwolke, Welle) plus Zahlen statt Lauftext. **Dazu kurze Textlabels** für alles, was ein Druck auslöst (E61). Mit einer kleinen Pixelschrift passen etwa 10–12 Zeichen in eine Zeile, die Labels müssen also kurz bleiben.
- **RGB** (E38): Houkem P1.25, 64 × 32 Pixel, sichtbare Fläche 80 × 40 mm. Details in [13](13_led_matrix.md).

## Interaktionskonzept (E59–E66)

Vorbilder waren Geräte ohne Maus und Touch: vor allem das **Nest-Thermostat** (drehbarer Ring, das ganze Gerät drückbar, keine Taste, immer nur eine Sache auf dem Bildschirm), außerdem der iPod Classic, Spielkonsolen und das erste BMW iDrive. Die Analyse dieser Vorbilder (Nest, iPod, Apple Watch, Surface Dial) steht im Archiv ([16](../archiv/16_vorbilder_drehbedienung.md)), die daraus abgeleiteten Anregungen als offene Fragen in [08](08_offene_fragen_und_ideen.md). Der Encoder sitzt auf der Oberseite des Gehäuses (E67).

### Bedienelement (E59)

**Ein Drehencoder mit Druckfunktion, keine Tasten, zwei Gesten:**

| Geste | Wirkung |
|---|---|
| Drehen | Bewegt den Fokus eine Station weiter, eine Raste ist ein Schritt. Im Dunkeln: weckt nur |
| Kurz drücken | Löst den Button aus, der gerade den Fokus hat. Hat kein Button den Fokus, passiert nichts |

- **Kein langer Druck.** Zurück geht über den Eintrag „Zurück“ am linken Anschlag oder durch Weggehen (E64). So kann ein Druck schon beim Herunterdrücken reagieren. Der lange Druck bleibt als Reserve unbelegt (V42).
- Zeigt der Prototyp, dass Tasten fehlen (V43), bräuchten sie einen zweiten MCP23017. Die dafür reservierten Pins tragen seit E108 die Pumpenschalter.
- Gewählt ist ein Elma E33 mit IP68 (E68), bestellt mit 32 statt 16 Rasten (E120, Details in [17](17_encoder.md)). „Kräftig nach links“ braucht damit eine ganze Umdrehung, oder die Firmware rechnet um, und der Ton pro Raste (E66) kommt doppelt so oft.

### Seiten: eine Sache pro Seite (E60)

Es gibt kein Dashboard und möglichst keine Listen, sondern immer **eine Sache pro Seite**. Die Seiten liegen in Reihen nebeneinander, höchstens zwei Ebenen tief (die Info liegt vorerst eine Ebene tiefer, offen).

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

Eine Statusseite „Luftfeuchte“ gibt es nicht, das Gerät hat keinen Feuchtesensor (Nutzer, 01.11.2026, vorher stand sie im Karussell).

**Sonderseiten** erscheinen nur bei Bedarf, immer links und nach Wichtigkeit geordnet. Sie verschieben die Statusseiten, das Menü bleibt am Anschlag.

**Paginierung:** Beim Drehen erscheint eine Zeile Punkte (wie beim iPhone) und blendet nach ein, zwei Sekunden wieder aus. Sonderseiten tragen ihre Farbe im Punkt (rot für Alarm, Wartungsfarbe für Wartung), das Menü bekommt eine eigene Form, z. B. einen kleinen Strich. Details offen ([08](08_offene_fragen_und_ideen.md)).

### Fokus und Druck (E61)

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
| Alarm oder Warnung | „Gesehen“, zweite Option offen |
| Heizung gesperrt (Watchdog) | „Freigeben“ |
| Nachfüllen gestoppt (Timeout) | „Freigeben“ |
| Wartung aktiv, mit Countdown | „+30 min“, „Beenden“, „Test“ |
| Aktion läuft, mit Restzeit | „Stoppen“ |

Das Menü ändert sich dadurch nie: Nebel, Nachfüllen, Düngen, Wartung starten, Info.

### Vorauswahl nur nach eigener Eingabe (E62)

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

**Preis:** Quittieren ist nicht mehr ein einzelner Druck, sondern drehen und drücken. Im Prototyp prüfen, ob das im Halbschlaf gut geht.

### Alarme während der Bedienung: nie wegreißen (E63)

Erscheint ein Alarm oder die Vorwarnung der Wartung, während man gerade bedient, **bleibt die Anzeige auf der aktuellen Seite**:
- Der Ton zeigt, dass etwas los ist, die Paginierung zeigt rot, wo.
- Der Weg dorthin ist immer derselbe: **kräftig nach links**. Aus dem Menü heraus: „Zurück“, dann kräftig nach links.

Wer gerade nicht bedient, wird ohnehin nicht weggerissen: Nach dem Zeitablauf ist das Gerät zu Hause, beim nächsten Aufwecken ist die Alarmseite als Erstes da.

Warum das geht: **Am Gerät zählen nie Sekunden.** Alles, was schnell gehen muss, erledigt das Gerät selbst (Hauptschalter, Watchdog, Laufzeitgrenzen, Thermostat im Heizer, E6, E7). Alarme an den Menschen betreffen Lagen, die sich über Minuten oder Stunden entwickeln, und die Reaktion ist meist körperlich (Stecker ziehen, Wasser aufwischen).

**Quittieren:** Auf der Alarmseite steht ein Button „Gesehen“ (Arbeitstitel, gleiches Wort wie in der Web-App). „Alarm beenden“ wäre falsch, weil Quittieren das Problem nicht beendet (E16). **Quittieren ändert nur den Ton, nie die Information:** Ton und Eskalation hören auf, die Seite bleibt mit demselben Text stehen, bis der Wert wieder normal ist. Nur der Button ändert sich.

### Zuhause und Zeitablauf (E64)

- Nach ein paar Sekunden ohne Eingabe kehrt das Gerät **nach Hause** zurück. Das erledigt die meisten Wege zurück: aufwecken, draufschauen, weggehen.
- **Zuhause** ist normalerweise der dunkle Ruhezustand. **Während der Wartung ist es die Wartungsseite** mit dem Countdown, die Anzeige geht dann nicht in den Ruhezustand.
- **Die laufende Wartung ist überall sichtbar**, auf jeder Seite und im Ruhezustand. Sie unterdrückt die passenden Alarme (E124), wer sie vergisst, verlässt sich auf eine Überwachung, die zum Teil gerade aus ist. Darstellung offen: Rahmen in der Wartungsfarbe, Statusleiste oder die atmenden Pixel in der Wartungsfarbe. Favorit ist Rahmen plus atmende Pixel ([08](08_offene_fragen_und_ideen.md)).
- Wer die Wartungsseite verlässt, um z. B. die Temperatur anzusehen, **beendet die Wartung nicht**.

### Wartung und Bauteiltest (E56, E65)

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
| Nebler, Dünger-Pumpe, CO2-Ventil, Umwälzpumpe | Kein passender Sensor, man schaut hin (Nebler: E65, geändert 01.11.2026, vorher „Luftfeuchte“) |

- **Ein Leck und Fehler am Gerät** werden auch im Bauteiltest gemeldet (E124).

- **Wer die Seite verlässt, schaltet das Bauteil aus.** So läuft höchstens das Bauteil der sichtbaren Seite, und nichts läuft roh weiter, das man nicht mehr sieht.
- Der Bauteiltest endet spätestens mit dem Wartungsmodus.
- Offen: Zeitablauf, solange ein Bauteil an ist (der Heizer braucht Minuten, bis sich die Temperatur bewegt), und ob ein Test zwei Bauteile gleichzeitig braucht ([08](08_offene_fragen_und_ideen.md)).

### Aktion stoppen (E57)

- Solange eine Aktion läuft, gibt es eine eigene Seite im Karussell mit Icon, Restzeit und dem Button „Stoppen“, z. B. Nebelwolke und „3:20“.
- Gilt für manuell ausgelöste Aktionen und für eine **laufende automatische Nebelsession**. Diese eine Session entfällt, die nächste kommt normal. Typischer Fall: Man steht vor dem Becken, fotografiert, und die geplante Nebelsession startet.
- **Nicht** für Heizen, Kühlen, ATO und CO2. Wer dort eingreifen will, nimmt den Wartungsmodus.
- Abgebrochene Mengen werden nicht nachgeholt (E9): Eine abgebrochene Düngerdosis bleibt eine halbe Dosis, abgebrochenes Nachfüllen holt die ATO beim nächsten regulären Vorgang nach.
- Stoppen geht auch in der Web-App (E50).

### Töne als Navigationshilfe (E66)

- Ein Ton pro Raste beim Blättern.
- Ein anderer Ton am Anschlag, er ersetzt den fühlbaren Anschlag, den der Encoder nicht hat.
- Ein Klick beim Auslösen eines Buttons.

Sie zählen zu den Bedienungstönen (siehe unten). Ausgestaltung im Sounddesign ([08](08_offene_fragen_und_ideen.md)).

### Offene Punkte

Die offenen Fragen zum Interaktionskonzept stehen in [08](08_offene_fragen_und_ideen.md) unter „Bedienung am Gerät“.

## Tongeber und Sounddesign

Ein Tongeber für Notfälle und als Sounddesign-Aufgabe (Navigationstöne, Bestätigungstöne, Vorwarnung, Alarm). Im Rest des Dokuments heißt er der Einfachheit halber „Piezo“.

**Entschieden am 22.10.2026: Piezo, kein Lautsprecher.** Gewählt war der Murata PKM22EPPH4001-B0, bestellt ist der PUI Audio AT-2440-TWT-R, weil der Murata ausläuft (E121, [02](02_hardware.md)). Für Töne und Klang ändert sich nichts. Zur Einordnung der Vergleich:

| | Passiver Piezo + Transistor | Kleiner Lautsprecher + I²S-Verstärker (z. B. MAX98357A) |
|---|---|---|
| Klang | Nur Töne, hell und etwas schrill. Am lautesten nahe seiner Resonanzfrequenz (meist 2–4 kHz), tiefe Töne kaum hörbar | Echte Klänge: weiche Töne mit Ein- und Ausblenden, Akkorde, kurze Samples, Synthese in der Firmware |
| Lautstärke | Sehr laut bei wenig Strom, gut für Alarme | Ausreichend laut (bis ca. 3 W), in Stufen regelbar |
| Robustheit | Unverwüstlich, unempfindlich gegen Feuchte | Membran braucht Schutz vor Feuchte und eine kleine Resonanzkammer im Gehäuse |
| Pins | 1 (PWM) | 3 (I²S), dazu Abschaltung des Verstärkers, damit er nachts nicht rauscht |
| Platz | Scheibe ca. 24 mm (PUI) | Lautsprecher ca. 20–30 mm plus Verstärkerplatine (ca. 18 × 18 mm) |

**Was mit dem Piezo fürs Sounddesign geht:** Töne beliebiger Höhe, Melodien, Glissandi (gleitende Tonhöhe), Rhythmen, Triller, Pausen. Lautstärke über das Tastverhältnis. Am besten klingen Töne zwischen ca. 2 und 5 kHz, darunter wird er leiser. Ein- und Ausblenden geht nur grob. Das Sounddesign lebt also eher von Tonfolgen und Rhythmus als von Klangfarbe.

**Lautstärke:** Die 87 dB aus dem Datenblatt gelten in 10 cm Abstand. In 1 m Abstand sind es schon rund 20 dB weniger, durch die Gehäusewand noch etwas weniger. Leiser machen lässt er sich auf zwei Wegen:

| Weg | Wirkung auf den Klang |
|---|---|
| **Tastverhältnis** (Software) | Leiser, aber der Ton wird dünner und schnarrender, weil die Obertöne relativ stärker werden. Grob gestuft, bei sehr kleinen Werten klickt es eher |
| **Treiberspannung** (Hardware) | Leiser bei **gleichem Klang**. Deshalb zwei Spannungsstufen: niedrig für Bedienungstöne am Gerät, 12 V für Alarme |

Plan (E85): **zunächst nur 5 V.** Der Alarm läuft mit vollem Tastverhältnis (sauberster Klang), Bedienungstöne werden über das Tastverhältnis leiser. Erst im Gehäuse testen: Ist der Alarm zu leise oder klingt er schlecht, kommt die **12-V-Stufe** dazu (Bedienungstöne mit 5 V, Alarme mit 12 V, Umschaltung über einen reservierten Pin am MCP23017, [02](02_hardware.md)). Die Teile dafür werden gleich mitbestellt.

- **Bedienungstöne** (Navigationstöne nach E66, Bestätigungen) folgen der Nachtruhe und sind abschaltbar.
- **Ausnahme: der Vorwarnton vor dem Ende der Wartung** (E56). Er ist sanft wie ein Bedienungston, kommt aber immer.
- **Der Alarmton** folgt weder der Nachtruhe noch der Abschaltung.
- Der Alarmton unterscheidet sich klar von allen anderen Tönen, sodass er auch im Halbschlaf nie mit einem Bestätigungston verwechselt wird.

## Alarmstufen

| Stufe | Beispiele | Lokal | Handy |
|---|---|---|---|
| **Info** | Dosierung erledigt | Nur auf Abruf | Nur im Protokoll |
| **Erinnerung** | Wasserwechsel fällig, wöchentliche pH-Messung fällig | Optional Hinweis auf der Matrix | Push |
| **Warnung** | Becken wird zu warm, Vorrat wird knapp, eingetragener pH-Wert außerhalb des gewohnten Bereichs | Status-Pixel gelb | Push, dann Eskalation |
| **Alarm** | Temperatur kritisch, Leck | Status-Pixel rot | Push, schnelle Eskalation bis Piezo |

**Grenzwerte** stellt man pro Messwert in der Web-App ein: die Stufen nach oben und unten, was als „schlimmer“ zählt und die Erinnerungszeiten. Sie sind frei einstellbar, ohne feste Schranken in der Firmware (E52). Das Gerät speichert eine Kopie, weil die Eskalation lokal läuft. Die konkreten Werte sind offen ([08](08_offene_fragen_und_ideen.md)).

## Eskalation: erst leise und persönlich, dann laut und für alle

Beispiel „Becken wird zu warm“:

1. **Push-Nachricht** aufs Handy, Status-Pixel gelb.
2. **Keine Reaktion nach X Minuten:** Matrix zeigt den Hinweis deutlicher.
3. **Immer noch keine Reaktion:** Piezo beginnt leise.
4. **Danach:** lauter und häufiger.

**Als Reaktion zählt:** „Gesehen“ in der Web-App oder „Gesehen“ auf der Alarmseite am Gerät (E63).

**Die Eskalation läuft auf dem Gerät und wartet auf eine Bestätigung.** Das Gerät weiß nicht, ob eine Push-Nachricht angekommen ist, nur ob eine Reaktion zurückkam. Dieselbe Logik deckt damit beide Fälle ab:
- Du hast die Nachricht übersehen.
- Sie kam nie an (Internet weg, Backend ausgefallen).

In beiden Fällen meldet sich irgendwann das Gerät selbst.

### Stellschrauben

- **Die Schwere bestimmt das Tempo.** 23,5 °C eskaliert langsam, evtl. über Stunden und nie bis zum Piezo. 28 °C eskaliert in Minuten.
- **Die Änderungsgeschwindigkeit zählt.** Schneller Anstieg ist ernster als langsamer Drift.
- **Nachtruhe bremst.** Nicht dringende Warnungen warten bis zum Aufwachen. Nur echte Notfälle dürfen nachts bis zum Piezo eskalieren.

### Quittieren heißt „bekannt, solange es nicht schlimmer wird“ (E16)

Manche Zustände lassen sich nicht sofort beheben, z. B. ist das Becken im Hochsommer einen Tag lang 2 °C zu warm. Dann soll nicht alle halbe Stunde der Alarm wiederkommen. Deshalb:

- Quittieren bestätigt: „Ich habe es gesehen.“ Danach ist der Alarm ruhig, **bis sich die Lage verschlechtert** oder der Wert wieder normal ist. Die Ursache ist damit natürlich nicht behoben, und die Alarmseite bleibt so lange stehen (E63).
- **„Schlimmer“ ist fest definiert**, sonst ginge er bei jedem Zehntelgrad wieder los: Die nächste Stufe wird erreicht (Warnung wird Alarm), oder der Wert entfernt sich um einen festen Betrag weiter, z. B. 1 °C. Dann beginnt sofort eine neue Eskalation, die man wieder quittieren kann.
- **Erinnerung nur selten und je nach Schwere:** Bei einer Warnung höchstens eine Erinnerung am nächsten Morgen, falls es dann noch so ist. Bei einem Alarm nach einigen Stunden.
- Ein Alarm erlischt erst, wenn der Messwert wieder sicher im Normalbereich ist (mit Hysterese).
- **Es gibt kein eigenes Stummschalten** (V34). Wer sich um ein Problem kümmert, steht am Becken und schaltet den Wartungsmodus ein. Der unterdrückt die passenden Alarme, mit Ablaufzeit. Ein Leck und Fehler am Gerät kommen trotzdem durch (E124).

Beispiel Hochsommer: Das Becken hat 26 °C, es kommt eine Push-Nachricht, du quittierst. Danach ist Ruhe. Erreicht es 27 °C, kommt eine neue Meldung. Erst im wirklich gefährlichen Bereich eskaliert es bis zum Piezo.

### Fehlalarme vermeiden

Jeder Fehlalarm macht den nächsten echten Alarm unglaubwürdiger:
- Alarme bekommen dieselbe **Hysterese** wie die Regelung.
- **Bestätigungszeit:** Ein einzelner Ausreißer ist kein Alarm, fünf Minuten über dem Grenzwert schon.

## Alarmkanäle im Überblick

| Kanal | Funktioniert wenn | Wofür |
|---|---|---|
| Gerät lokal (Matrix, Piezo) | Gerät lebt | Immer, letzte Eskalationsstufe |
| Push über das Backend (Web-App) | Internet + Backend laufen | Erinnerungen, Warnungen, erste Eskalationsstufe |
| Wächter (Heartbeat) | Backend läuft (bzw. externer Dienst) | Stromausfall, Gerät tot, Verbindung weg |
| Apple-Home-Mitteilung (optional) | Internet + Apple TV laufen | Zusätzlicher, vom eigenen Backend unabhängiger Weg, z. B. für Leckage |

## Durchgespielt: Wer erfährt wann was?

| Situation | Was passiert |
|---|---|
| Kritischer Wert, alles online | Push, bei fehlender Reaktion Eskalation bis Piezo |
| Kritischer Wert, Internet weg | Push kommt nicht an → keine Reaktion → lokale Eskalation. Das Gerät meldet später nach, was passiert ist |
| Stromausfall im Haus | Gerät stumm, Wächter bemerkt die Stille und schickt eine Push-Nachricht |
| Gerät hängt | Watchdog startet neu. Klappt das nicht, bemerkt der Wächter die Stille |
| Backend ausgefallen | Keine Push-Nachrichten, lokale Eskalation greift |
| Du schläfst, jemand anderes ist zuhause | Piezo bei echten Notfällen |

## Probealarm (E27, geändert am 23.10.2026)

Ein Button in der Web-App schickt einen Testalarm über alle Kanäle: Push, Matrix, Piezo. Du quittierst ihn, und die Web-App zeigt, welcher Kanal funktioniert hat. **Es gibt keinen automatischen Test**, der von selbst losgeht (V33), und keinen am Gerät.

Dass ein Alarmweg still kaputtgeht, ist zum Teil schon anders abgedeckt: Der Wächter merkt, wenn das Gerät verstummt, und jede echte Push-Nachricht zeigt, dass der Weg funktioniert.
