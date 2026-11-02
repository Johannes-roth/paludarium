# 13 · LED-Matrix (Houkem P1.25 64×32)

*Stand: 1. November 2026 · Umbau, Teil A ([15](../archiv/15_review_protokoll.md)): Adressleitungen nach E108 (drei auf GPIO47, 48 und 2, Notlösung D auf GPIO38), Watchdog-Zeit und 3,3-V-Ausfall im sicheren Zustand (E111, E116). Davor 29.10.: HUB75-Belegung per Mail vom Hersteller, Widerspruch bei A–D notiert, Kontakt zum Hersteller ausgereizt, offene Fragen jetzt unter „Reverse Engineering am Modul“. Davor 28.10.: HUB75-Pin 8 gemessen: GND, JP1 bleibt offen (E90). Zuvor am selben Tag: Stromanschluss über JST-XH (E99). Davor: Anschluss und Pins jetzt in der [Verbindungstabelle](../../hardware/verbindungstabelle.md), Baugruppe D (E89, E90). Prüfpunkt HUB75-Pin 8 ergänzt. Vorher 22.10.: Modul bestellt, noch nicht angekommen*

Die lokale Anzeige wird eine RGB-Matrix (E38). Hier steht, was über das bestellte Modul bekannt ist, was davon noch unsicher ist und was es für Ansteuerung, Stromversorgung und Gehäuse bedeutet. Wann die Matrix leuchtet und was sie zeigt, steht in [04](04_bedienung_und_alarme.md).

**Herkunft der Angaben:** `[Hersteller]` = Produktseite bzw. Auskunft des Herstellers, `[Hersteller-Mail]` = Mail des Herstellers an den Nutzer vom 29.10.2026 zur HUB75-Belegung, `[Foto V1.1]` = Foto der Rückseite der aktuellen Revision (erhalten 22.10.2026), `[Foto V1.0]` = früheres Foto der alten Revision, `[Datenblatt DP5125D]` = Datenblatt des Treiber-ICs DP5125D (Depuw, Rev 1.2, 2023), `[Datenblatt RT5960]` = Datenblatt des Zeilentreibers (Raffar), `[Rechnung]` = Angabe auf der Rechnung, `[Einschätzung]` = eigene Ableitung, `[prüfen]` = nach Ankunft am Modul klären.

## Das Modul

| | |
|---|---|
| Hersteller | Houkem (Guangdong, China) |
| Teilenummer | Houkem-6432-BRGB |
| PCB-Aufdruck | **P1.25-64x32-V1.1**, Datum 2026-07-28, „2630“ (vermutlich KW 30/2026) `[Foto V1.1]` |
| Schnittstelle | **HUB75**: 2 × 16-polige Wannenstecker (IN rechts, OUT links, Pin 1 mit „MARK“ markiert) `[Foto V1.1]` `[Rechnung]` |
| Auflösung | 64 × 32 = 2048 RGB-Pixel |
| Pixelabstand | 1,25 mm (P1.25) |
| LED-Typ | 1010 SMD RGB (1,0 × 1,0 mm Gehäuse), 100–300 mcd pro Chip `[Hersteller]` |
| Scan-Rate | **1/64** `[Hersteller]` |
| Spaltentreiber | 6× **DP5125F** (Depuw), 16-Kanal-Konstantstrom: UR1/UR2, UG1/UG2, UB1/UB2, je einer pro Farbe und HUB75-Datenleitung `[Foto V1.1]` |
| Zeilentreiber | 4× **RT5960BSS** (Raffar), 16-Kanal-Scan-Treiber mit Schieberegister, UH1–UH4 `[Foto V1.1]` |
| Eingangspuffer | 2× **DP2450** (U1, U2) direkt am IN-Stecker, Funktion nicht dokumentiert `[Foto V1.1]` |
| Stromanschluss | 2-polige Steckbuchse POWER1 (VCC/GND), Elko 220 µF / 10 V auf der Platine `[Foto V1.1]` |
| Graustufen | laut Produktseite 8 bit pro Farbe (muss der Controller erzeugen, siehe unten) |
| Betriebsspannung | 5 V. Der RT5960 braucht 4,5–5,5 V `[Datenblatt RT5960]` |
| Platine | ca. **80 × 60 mm** inkl. Rahmen und Schraublöchern, ca. 9 mm dick `[Hersteller]`, die Wannenstecker stehen auf der Rückseite zusätzlich hervor |
| Aktive LED-Fläche | **80 × 40 mm** (64 × 1,25 und 32 × 1,25 mm) `[Hersteller]` |
| Verkettung | IN und OUT, mehrere Module hintereinander möglich |

**Fehler auf der Produktseite**, damit sie später nicht verwirren: „80 × 90 × 9 mm“ ist falsch (richtig 80 × 60). „Pixels: 1 mm“ meint die LED-Gehäusegröße (1010), nicht den Pixelabstand (1,25 mm).

**Alte Revision V1.0** (Datumscode 2024-12-06) `[Foto V1.0]`: eigene 9-Pin-Schnittstelle mit einer einzigen seriellen Datenleitung (SDI · C · B · A · OE · LAT · CLK · − · +5V), fest verlötetes Stromkabel, Treiber DP5125D. Für uns nicht mehr relevant, nur falls irgendwo noch alte Unterlagen auftauchen. Ob tatsächlich V1.1 geliefert wird, beim Auspacken bestätigen `[prüfen]`.

## Aufbau: wie das Bild entsteht

```
HUB75 IN ──► 2× DP2450 (Puffer)
               │
               ├─► R1 ─► UR1 ┐   je 16 Kanäle = 16 Spalten pro Farbe und Hälfte
               ├─► R2 ─► UR2 │   6 Treiber × 16 = 96 Kanäle
               ├─► G1/G2 ─► UG1/UG2   = 32 RGB-Pixel gleichzeitig
               ├─► B1/B2 ─► UB1/UB2 ┘
               │
               └─► Zeilensignale ─► UH1 → UH2 → UH3 → UH4   (4 × 16 = 64 Zeilen,
                                    DOUT → DIN verkettet)     eine „1“ wandert durch)
```

- **Spalten:** Jede der sechs HUB75-Datenleitungen speist genau einen 16-Bit-Treiber. Pro Scanschritt werden also nur **16 Takte** gebraucht, dann sind alle 32 RGB-Pixel einer Zeile geladen `[Einschätzung]`. Welche Pixel zu R1 und welche zu R2 gehören (z. B. linke und rechte Hälfte der kurzen Seite), ist noch zu kartieren.
- **Zeilen:** Der RT5960 ist **kein Adressdecoder**. Er hat statt A/B/C einen seriellen Dateneingang (DIN), einen Übernahme-Eingang (LCK), einen Freigabe-Eingang (BK) und einen Ausgang DOUT zum Weiterreichen `[Datenblatt RT5960]`. Laut Datenblatt ersetzt er die klassischen 74HC138-Decoder. Vier Stück hintereinander bilden ein 64-Bit-Schieberegister: Die aktive Zeile wird gewählt, indem eine einzelne „1“ Takt für Takt durch die Kette geschoben wird `[Einschätzung]`.
- **Folge für HUB75:** E gibt es auf diesem Panel nicht, Pin 8 ist GND (gemessen und `[Hersteller-Mail]`). Die Pins A, B, C, D werden ziemlich sicher **nicht als Binäradresse** genutzt, sondern führen (über den Puffer) auf DIN, LCK und BK der Zeilentreiber `[Einschätzung]` `[prüfen]`. Die Hersteller-Mail sagt das Gegenteil, siehe „Widerspruch bei A–D“.

### RT5960 (Zeilentreiber) in Kürze `[Datenblatt RT5960]`

| | |
|---|---|
| Funktion | 16-Kanal-Scan-Treiber mit 16-stufigem Schieberegister, ersetzt 74HC138-Decoder |
| Gehäuse | SSOP-24 |
| Pins | 1, 15 VDD · 2 DIN · 3 LCK · 4 BK · 5–12, 17–24 OUT0–15 · 13 GND · 14 DOUT · 16 NC |
| Versorgung | VDD 4,5–5,5 V (abs. max. 7 V) |
| Eingänge | V_IH = 0,7 × VDD, V_IL = 0,3 × VDD |
| Strom pro Ausgang | 2 A Dauer, 2,8 A Puls |
| Besonderheiten | Ghosting-Unterdrückung (Entladepfad), einstellbare Abschaltzeit zwischen Zeilen, Schutz bei kurzgeschlossenen oder offenen LEDs. Empfohlen für Panels ab 1/32 Scan (Wärme) |

## HUB75-Belegung

Belegung laut Hersteller-Mail `[Hersteller-Mail]`. Sie entspricht der Standardbelegung des 16-poligen Steckers. Pin 8 ist zusätzlich gemessen. **Offen ist nur, was A–D auf diesem Panel tun** `[prüfen]`:

| Pin | Signal | Pin | Signal |
|---|---|---|---|
| 1 | R1 (Daten obere Hälfte) | 2 | G1 |
| 3 | B1 | 4 | GND |
| 5 | R2 (Daten untere Hälfte) | 6 | G2 |
| 7 | B2 | 8 | **GND** (gemessen 28.10.2026, bestätigt per Mail) |
| 9 | A | 10 | B |
| 11 | C | 12 | D |
| 13 | CLK | 14 | LAT |
| 15 | OE (Low = an) | 16 | GND |

### Widerspruch bei A–D

**Laut Hersteller-Mail:** „Pin 9‑12: A, B, C, D (Row address lines; A is the least significant bit)“, also eine Binäradresse für die Zeile `[Hersteller-Mail]`.

**Dagegen spricht die Bestückung** `[Einschätzung]`:

- 4 Bit wählen nur 16 Zeilen aus. Das wäre 1/16 Scan, laut Produktseite hat das Panel aber 1/64 Scan `[Hersteller]`.
- Bei 1/16 Scan müssten pro Schritt eine ganze Zeile mit 64 Pixeln in jeder Hälfte geladen werden: 64 Spalten × 3 Farben × 2 Hälften = 384 Kanäle, also 24 Spaltentreiber mit je 16 Kanälen. Verbaut sind 6 `[Foto V1.1]`. Die passen nur zu 1/64 Scan (siehe „Aufbau“ oben).
- Die Zeilentreiber RT5960 haben keinen Adresseingang, nur DIN, LCK und BK `[Datenblatt RT5960]`.

**Mögliche Erklärungen:**

1. Die Mail ist ein Standardtext für HUB75-Panels und beschreibt dieses Panel nicht genau. Dann führen A–D auf DIN, LCK und BK, und vermutlich wird eine der vier Leitungen nicht gebraucht. *Wahrscheinlicher.*
2. Der DP2450 (U1, U2) übersetzt die Binäradresse in die Signale für die Schiebekette. Dann stimmt die Mail aus Sicht des Steckers, alle vier Leitungen werden gebraucht, und eine Standard-Library könnte ohne Anpassung funktionieren. Für einen 1/64-Scan reichen 4 Bit aber auch dann nicht, das Panel müsste die Zeilen anders zählen.

**Kontakt ausgereizt (Nutzer, 29.10.2026):** Vom Hersteller sind keine weiteren Antworten zu erwarten. Was offen ist, klären wir selbst am Modul (Fragen unter „Reverse Engineering am Modul“).

**Folge für die Pins (seit E108):** Die Leitung E entfällt. Gerechnet ist mit Erklärung 1, also drei Adressleitungen, sie liegen auf GPIO47, 48 und 2. Stimmt Erklärung 2 und werden alle vier gebraucht, kommt D als Notlösung auf GPIO38, die RGB-LED des Boards wird dann abgeklebt ([Verbindungstabelle](../../hardware/verbindungstabelle.md), D10). Das klärt der Display-Test mit dem ESP32 (Prio 1). Vor E108 hieß es hier: „GPIO47 (E) ist frei, ob GPIO48 frei wird, bleibt offen“, beide waren als Reserve gedacht.

**Zuordnung ohne Strom ermitteln:** Mit dem Durchgangsprüfer von den HUB75-Pins über den DP2450 bis zu den Pins 2 (DIN), 3 (LCK) und 4 (BK) von UH1 messen. Am Puffer liegen Ein- und Ausgang meist gegenüber (wie beim 74HC245). Bei den Spaltentreibern ebenso prüfen, welcher HUB75-Pin auf welchen Chip geht.

## Ansteuerung

- **Spaltentreiber nach Datenblatt DP5125D, unter Vorbehalt.** Verbaut ist der DP5125F. Er ist vermutlich aus derselben Familie, ein Datenblatt dazu liegt aber nicht vor. Beim D ist das Timing einfach: Daten bei jeder CLK-Flanke einschieben, mit LE übernehmen, mit OE einschalten `[Datenblatt DP5125D]`. Beim F zu klären: Gleiches Timing? Braucht er beim Start eine Konfiguration über Register? Manche „smarten“ Treiber bleiben sonst dunkel. Im Forum des hzeller-Projekts gilt die DP5125-Familie (B/D) als Standard-Treiber ohne Init-Sequenz.
- **Alle Signale als ein DMA-Datenstrom.** Nicht nur Daten und Takt, auch LAT, OE und die Zeilensignale müssen 64-mal pro Bild und Bitebene exakt im Takt wechseln. Steuert die CPU sie per Interrupt, kommt sie bei WLAN- und Matter-Last zu spät, und bei 1/64 Scan wird das sofort als Flackern sichtbar. Deshalb alle Leitungen über die parallele LCD-Peripherie des **ESP32-S3** (E4) als endlos laufenden DMA-Strom ausgeben, ohne CPU-Beteiligung. So arbeitet auch ESP32-HUB75-MatrixPanel-DMA `[Einschätzung]`.
- **Graustufen erzeugt der Controller.** Der DP5125 hat keine eigene PWM-Engine. Graustufen entstehen per Binary Code Modulation (BCM): Bitebenen nacheinander ausgeben, jede doppelt so lange wie die vorige `[Einschätzung]`.
- **Taktbudget:** 16 Takte × 64 Zeilen × 8 Bitebenen × 200 Hz ≈ 1,6 MHz pro Datenleitung, dazu der Zeilentakt. Weit unter dem, was Treiber und ESP32 können `[Einschätzung]`.
- **Bildwiederholrate eher 200 Hz als 100 Hz.** Bei 1/64 Scan leuchtet jede Zeile nur kurz, bei 100 Hz kann man im Augenwinkel Flimmern sehen `[Einschätzung]`.
- **Grafik und Ausgabe trennen.** Icons, Zahlen und Framebuffer unabhängig von der Ausgabeschicht schreiben. Dann lässt sich die Grafik schon vorher (z. B. am Rechner oder an einem Standard-Panel) entwickeln und nur die Ausgabeschicht hängt am Modul.
- **Ressourcen am S3:** 12 GPIOs (6 Farbe, 3 Adresse, CLK, LAT, OE), mit vier Adressleitungen 13 (E108), plus Pegelwandler, dauerhaft die LCD-Peripherie mit DMA. Der Ausgabepuffer braucht grob 50–100 KB RAM, je nach Bitbreite und Zahl der Bitebenen `[Einschätzung]`.

### Fertige Library?

ESP32-HUB75-MatrixPanel-DMA unterstützt laut README bereits Schieberegister-Zeilentreiber in einer Kombination (DP3246 mit SM5368). Der Code für Zeilen per Schieberegister existiert dort also grundsätzlich. 1/64 Scan, DP5125 und RT5960 werden aber nicht erwähnt. Realistisch:

1. Erst die Library mit passenden Einstellungen probieren.
2. Klappt das nicht, den vorhandenen Schieberegister-Pfad anpassen.
3. Sonst die Ausgabe selbst schreiben. Das Prinzip ist jetzt klar: 16 Bit pro Farbleitung schieben, latchen, eine „1“ in der Zeilenkette weiterschieben.

### Reverse Engineering am Modul

Durch die Chip-Identifikation ist das meiste geklärt. Vom Hersteller kommt nichts mehr (29.10.2026), alles Offene klären wir selbst. Offen bleibt:

1. **Signalzuordnung:** Welcher HUB75-Pin geht auf DIN, LCK und BK der Zeilentreiber (siehe oben)? Oder stimmt die Hersteller-Mail, und A–D sind eine Binäradresse, die der DP2450 übersetzt („Widerspruch bei A–D“)?
2. **Pixel-Zuordnung:** Welche Pixel hängen an R1/G1/B1, welche an R2/G2/B2, und in welcher Reihenfolge? Laut Mail gehört R1/G1/B1 zur oberen und R2/G2/B2 zur unteren Hälfte `[Hersteller-Mail]`. Ob „oben“ die lange oder die kurze Seite meint, mit Testmustern kartieren.
3. **Richtung der Zeilenkette:** Beginnt UH1 oben oder unten, läuft die „1“ von DIN nach OUT0 oder OUT15?
4. **DP5125F:** Timing wie beim D, oder Init-Sequenz nötig? Kein Datenblatt zu erwarten, am Modul ausprobieren.
5. **DP2450:** Nur Puffer (wie 74HC245), oder ein Baustein mit eigener Logik? Kein Datenblatt zu erwarten. Hinweis gibt Frage 1: Kommt jede Adressleitung an genau einem Bein an, und liegt ihr ein Bein gegenüber, das zu DIN, LCK oder BK führt, ist er vermutlich ein reiner Puffer.
6. **Werden alle vier Adressleitungen gebraucht?** Entscheidet, ob D als Notlösung auf GPIO38 muss (E108). Vor E108 entschied das, ob GPIO48 Reserve wird.

**Test ohne ESP32 möglich** `[Einschätzung]`, seit E108 aber nicht mehr nötig: Der Display-Test mit dem ESP32 (Prio 1) klärt die Frage ohnehin, und am Breadboard lassen sich die Adressleitungen danach frei zuordnen. Der Weg bleibt als Notlösung: Der Arduino Leonardo arbeitet mit 5-V-Pegeln und braucht deshalb keinen Pegelwandler. Für ein ganzes Bild ist er zu langsam, für statische Tests reicht er: wenige Pixel über R1 einschieben, mit LAT übernehmen, OE kurz auf Low, dann A–D nacheinander umschalten und beobachten, was passiert. Springt die leuchtende Zeile mit der Binärzahl, stimmt die Mail. Wandert sie nur bei Pulsen an einer bestimmten Leitung um eine Zeile weiter, ist es die Schiebekette, und die Leitung ist der Takt für die Zeilen. Vorsicht: Das Panel braucht dafür ein eigenes 5-V-Netzteil, nicht den USB-Anschluss. Nur wenige Pixel einschalten und OE nur kurz auf Low lassen, weil eine stehende Zeile die volle Last bekommt (siehe „Sicherer Zustand bei Absturz“).

## Pegel: 3,3 V reichen vermutlich nicht

Die Eingänge von DP5125D und RT5960 erwarten bei 5 V mindestens **3,5 V als High** (V_IH = 0,7 × VDD) `[Datenblatt DP5125D]` `[Datenblatt RT5960]`. Auf der V1.1 sitzen aber die DP2450 davor. Ob diese 3,3 V sicher erkennen, hängt davon ab, ob sie sich wie ein HC- oder HCT-Baustein verhalten. Dazu ist nichts dokumentiert. Viele HUB75-Panels mit 74HC245 laufen in der Praxis an 3,3 V, aber knapp.

- **Pegelwandler** zwischen ESP32 und Matrix, z. B. 74HCT245. HCT-Bausteine erkennen 3,3 V sicher als High und geben 5 V aus. *Bleibt eingeplant.*
- Dass es ohne Wandler „meistens“ funktioniert, ist kein Argument: Grenzwertige Pegel führen zu sporadischen Bildfehlern.

## Stromversorgung

Der Hersteller nennt keine Leistung. Abschätzung aus der Architektur `[Einschätzung]`: Bei 1/64 Scan sind ständig 96 Kanäle aktiv (eine Zeile mit 32 RGB-Pixeln). Bei vollem Weiß ergibt das je nach eingestelltem LED-Strom:

| LED-Strom pro Kanal | Strom | Leistung |
|---|---|---|
| 10 mA | ca. 1 A | ca. 5 W |
| 20 mA | ca. 2 A | ca. 10 W |

Dazu kommt der Eigenverbrauch der Treiber. Beim DP5125D wird der LED-Strom über den Widerstand R-EXT eingestellt: I_OUT = 20 / R-EXT [Ω] × 1000 mA, z. B. 1 kΩ → 20 mA `[Datenblatt DP5125D]`. Auf dem Foto sind neben jedem Spaltentreiber kleine Widerstände zu sehen (RR1, RG1, RB1 usw.), vermutlich die R-EXT. Wert ablesen `[prüfen]`.

**Folgen für den 5-V-Kreis** ([02](02_hardware.md)): Am 5-V-Buck (5,5 A) hängen auch ESP32, Sensorik und die Umwälzpumpe (bis 0,6 A). Volles Weiß ginge, wäre aber mit Abstand der größte Verbraucher im 5-V-Kreis. Im geplanten Betrieb (meist aus, gedimmt, wenige Icons) ist der Verbrauch ein Bruchteil davon. Absichern über:

- **Strombegrenzung in der Firmware:** Summe der Helligkeit aller Pixel deckeln, sodass die Matrix nie mehr als z. B. 1 A ziehen kann, egal was angezeigt wird.
- Versorgung der Matrix direkt vom Buck über die POWER1-Buchse, nicht über das ESP32-Board. Der 220-µF-Elko auf der Platine fängt einen Teil der Scan-Stromspitzen ab.
- Echten Verbrauch nach Ankunft messen (volles Weiß, typische Anzeige, kleinste Helligkeit).

## Sicherer Zustand bei Absturz

Bleibt die Ausgabe stehen (Absturz, Reset), kann eine einzelne Zeile dauerhaft an bleiben. Sie leuchtet dann 64-mal heller als im Betrieb, mit voller Last auf diesen LEDs. Passend zu E5: OE per Widerstand auf „aus“ ziehen, sodass die Matrix dunkel ist, solange der ESP32 nicht aktiv treibt `[Einschätzung]`. **Umgesetzt (E90):** 10 kΩ Pull-up an OE vor dem Pegelwandler, OE auf einem Pin ohne Strapping-Funktion ([Verbindungstabelle](../../hardware/verbindungstabelle.md)). Ein Absturz, bei dem der ESP32 OE aktiv auf Low hält, bleibt möglich, dann hilft nur der Watchdog-Neustart. Der kommt erst nach ca. 30 s (E111), so lange kann die Zeile leuchten. **Fällt der 3,3-V-Regler aus**, hält der Pull-up OE nicht mehr hoch, und eine Zeile kann dauerhaft leuchten. Das ist bewusst akzeptiert, mit einem Bedienhinweis (E116).

## Helligkeit und Calm Tech

- Jede LED leuchtet nur 1/64 der Zeit. Die maximale Helligkeit ist daher moderat, für innen ausreichend. Im Schlafzimmer ist das eher ein Vorteil `[Einschätzung]`.
- Entscheidend ist die **kleinste** Helligkeit: Über BCM-Tiefe und OE-Pulsbreite lässt sie sich sehr weit absenken. Mit 8 Bit und Gammakorrektur bleiben ganz unten aber nur wenige Stufen. Abhilfe: Grundhelligkeit über die OE-Pulsbreite absenken und die Bitebenen nur für Farbe nutzen, oder mehr Bitebenen. Im dunklen Schlafzimmer testen ([08](08_offene_fragen_und_ideen.md)).
- Farbe ergänzt die atmenden Status-Pixel und den Text, ersetzt sie aber nicht ([04](04_bedienung_und_alarme.md)). Eine eigene Status-LED gibt es seit E12 nicht mehr.

## Einbau

- Platine 80 × 60 × 9 mm mit Schraublöchern, sichtbare Fläche 80 × 40 mm.
- Auf der Rückseite stehen die beiden Wannenstecker und die Strombuchse hervor. Platz für Flachbandkabel bzw. Stecker einplanen.
- Strom über die POWER1-Buchse, also steckbar. Das mitgelieferte Kabel hat am Panel den passenden Stecker und am anderen Ende offene Adern (Nutzer, 28.10.2026). An die Adern kommt ein JST-XH-Stecker (E99), auf die Platine die Buchse X5 ([Verbindungstabelle](../../hardware/verbindungstabelle.md), D19).

## Nach Ankunft prüfen

- [ ] Ist es wirklich V1.1 mit HUB75? Aufdrucke von Treiber- und Zeilenchips bestätigen.
- [ ] HUB75-Signalzuordnung mit dem Durchgangsprüfer kartieren (vor allem A–D → DIN/LCK/BK der RT5960). Oder Binäradresse laut Hersteller-Mail? Siehe „Widerspruch bei A–D“.
- [x] ~~**Vor dem ersten Anschluss:** HUB75-Pin 8 gegen GND messen. Ist er GND, bleibt der Jumper JP1 für E offen (E90).~~ Erledigt 28.10.2026: Pin 8 ist GND, JP1 bleibt offen. Gemessen mit einem Arduino Leonardo (Eingang mit Pull-up, Panel stromlos, Pin 4 an GND). Gegenprobe: Pin 7 (ein Signal) zeigt HIGH, Pin 8 wieder LOW.
- [ ] Welche Adressleitungen werden gebraucht? E entfällt (Pin 8 ist GND, 28.10.2026). Drei Leitungen liegen auf GPIO47, 48 und 2 (E108), am Breadboard frei zuzuordnen. Werden alle vier gebraucht, D auf GPIO38 ([Verbindungstabelle](../../hardware/verbindungstabelle.md), D10). Vor E108 sollten GPIO47 und GPIO48 hier Reserve werden.
- [ ] DP2450: Ein- und Ausgänge zuordnen, Aufdruck nach weiteren Hinweisen absuchen.
- [ ] Erst mit ESP32-HUB75-MatrixPanel-DMA probieren, bevor ein eigenes Protokoll geschrieben wird.
- [ ] R-EXT ablesen, Stromaufnahme messen (volles Weiß, typische Anzeige).
- [ ] Pixel-Zuordnung und Richtung der Zeilenkette mit Testmustern kartieren.
- [ ] Pegelwandler (74HCT245) einbauen und Bild auf sporadische Fehler prüfen.
- [ ] Kleinste Helligkeit im dunklen Schlafzimmer: angenehm oder noch zu hell?
- [ ] Flackert die Anzeige, wenn WLAN und Matter gleichzeitig laufen?
- [x] ~~Typ der POWER1-Buchse bestimmen, Gegenstecker besorgen.~~ Erledigt 28.10.2026: Gegenstecker hängt am mitgelieferten Kabel, das andere Ende bekommt JST-XH (E99).

## Beim Hersteller anfragen

**Abgeschlossen (29.10.2026):** Der Kontakt ist ausgereizt, weitere Antworten sind nicht zu erwarten (Nutzer). Was offen ist, steht jetzt unter „Reverse Engineering am Modul“.

- Datenblatt DP5125F (Timing, Init-Sequenz nötig?): *keine Antwort, Frage 4 im Reverse Engineering*
- Datenblatt oder Funktion DP2450: *keine Antwort, Frage 5*
- Belegung des HUB75-Steckers für diese Revision und Ansteuerungs-Timing der Zeilentreiber: *Belegung beantwortet per Mail (siehe „HUB75-Belegung“), A–D widersprüchlich. Timing nicht beantwortet, Fragen 1 und 3*

## Quellen

- Raffar RT5960 Datenblatt: https://www.raffar.com.tw/upload_file/2019071018020117705.pdf
- ESP32-HUB75-MatrixPanel-DMA: https://github.com/mrcodetastic/ESP32-HUB75-MatrixPanel-DMA
- rpi-rgb-led-matrix Forum, DP5125B: https://rpi-rgb-led-matrix.discourse.group/t/support-for-dp5125b-chipset/1056
- DP5125D-Datenblatt (Depuw, Rev 1.2, 2023): liegt lokal vor, noch nicht im Projekt abgelegt
- Mail des Herstellers an den Nutzer vom 29.10.2026 mit der HUB75-Belegung: liegt beim Nutzer. Inhalt vollständig in der Tabelle unter „HUB75-Belegung“, die Zeile zu A–D wörtlich unter „Widerspruch bei A–D“
