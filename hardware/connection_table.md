# Verbindungstabelle

*Stand: 1. November 2026. Umbau, Teil A: Pull-down und LED auf dem bestellten D4184-Modul nach dem Produktfoto (E94). Davor am selben Tag: Steuerleitung der D4184 einadrig (E122, Baugruppe G), Hinweis zur Stiftleiste des INA219 (E123). Bestellte Typen bei X15/X16, U13/U14 und den Sicherungshaltern eingetragen. Davor 31.10.: Strom in „Signal / Strom“ bei allen Leistungsleitungen ergänzt (A07, A13–A17, G02–G36, G43, G45), jeweils aus der Nachbarzeile desselben Zweigs übernommen, nichts neu gerechnet. Der Aufbauplan markiert damit alles ab ca. 1 A als „nicht übers Steckbrett“. Davor am selben Tag: Bestellt (Schlusscheck der Bestellliste, [15_review_protokoll](../docs/archiv/15_review_protokoll.md)): Encoder Elma E33-VT6C2-M45T mit 32 Rasten (E120), Piezo PUI Audio AT-2440-TWT-R statt Murata (E121), Board-Nachbau mit Antennenbuchse (Nachtrag zu E118, Prüfpunkte (4) und (5) und die Fotos des Angebots in Baugruppe C), gekauft ist Litze mit 2,5 und 0,75 mm². Davor 30.10.: Bestellung: Board als Nachbau DevKitC-1 N16R8, weil kein Original lieferbar ist (E118, Prüfpunkte in Baugruppe C), RTC Adafruit DS3231 (5188) statt DFR0821 (E119), HUB75 auf dem Breadboard über einen selbstgebauten Adapter statt Adafruit 2104, Flachbandkabel W2 liegt der Matrix nicht bei und wird bestellt. Davor am selben Tag: Encoder: der Elma E33 gleich auf dem Breadboard, KY-040 und E05 nur noch Option als Notlösung (E117). Davor 29.10.: Review von PR #23 ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)): Bedienhinweis bei D14, die Umwälzpumpe läuft weiter (E116). Anschlag des INA219 zählt als Überstrom (E115). ATtiny nur stromlos umstecken, Reihenfolge im Bauhinweis, 3 s nach jedem Neustart (E114), IC-Sockel 8-polig mit gedrehten Kontakten. Davor: Schritt 4 des Technik-Reviews ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)): E114 (ATtiny vor dem Flashen über USB ziehen), E115 (Überstrom am Nebler), E116 (Matrix ohne 3,3 V, Restrisiko akzeptiert), Rückströme als Draht an U1 GND und U12 GND, Querschnitte als Mindestwerte. Faktenkorrekturen ohne Änderung am Aufbau (Low-Puls an GPIO15/16, Anschluss des Leckagesensors), Bauhinweis IN/OUT am Panel, Prüfkriterien für Leckagesensor und F7. Davor: Review von PR #20 ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)): Board N8R8 (E108, V72), CO2-Rückmeldung wird immer geprüft (E102, E110), Wartezeit des Watchdogs 3 s (E111), Leck-Seite mit „Nebler stoppen“, Notlösung für D ohne Auftrennen am Board, Grund für die Messung „Wasser als Leiter“ ergänzt. Davor 28.10.: Schritt 3 des Technik-Reviews ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)): Controller-Board mit neuer Pinzuordnung, zweiter I²C-Bus fest eingeplant, INTA entfällt, Pumpenschalter am MCP23017 (E108). Strommessung für Nebler und Umwälzpumpe (U13, U14, E109). Regeln für die Firmware zu Rückmeldungen und Watchdog (E110, E111). Schalt-MOSFET SUP53P06-20-E3 statt des abgekündigten IPP120P04P4L-03 (E112). R29 in die Plus-Leitung des Piezos, R48/R54 100 kΩ, Steckerbelegung, Bauhinweise. Davor: HUB75-Pin 8 gemessen, ist GND (E90). Davor: Firmware-Regel für den Lüfter ergänzt (E106), CO2-Rückmeldung klarer formuliert. Davor: Steckerregel ergänzt (E99): Matrix-Strom (X5) und Umwälzpumpe (X17) mit JST-XH, Liste der Anschlüsse für den Endausbau. Neu angelegt: Schritt 1 des Technik-Reviews ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)), mit den Schaltplan-Werten aus E86–E98 ([decisions](../project/decisions.md)). Ergänzt um die Maßnahmen der [Ausfallanalyse](failure_analysis.md): Rückmeldungen von Hauptschalter und CO2-Schalter (E101, E102), Absicherung der Abgänge nach außen (E103), zweiter I²C-Bus als erste Verwendung freier Pins (E100), Regeln für die Firmware. Nach dem Review vereinfacht (E104): F7 und F8 flink, 47-Ω-Widerstände stärker, kein Notbetrieb, Selbsttest nur beim Start.*

Hier steht **jede Leitung des Geräts** im Zielbild: woher, wohin, was sie führt, auf welche Masse sie sich bezieht und wie sie aufgebaut wird. Auch Leitungen, die erst in einer späteren Stufe gebraucht werden, stehen schon drin. So sind Pins, Sicherungsplätze und Leitungen reserviert, und später muss nichts umverdrahtet werden ([project_plan](../project/project_plan.md)). Die Tabelle ist die Vorstufe zum Schaltplan in KiCad und die Grundlage für die Bestellliste.

**Diese Datei ist der einzige Ort für Pinzuordnung und Bauteilwerte.** Das Konzept erklärt das Warum ([02](../docs/konzept/02_hardware.md), [watchdog_main_switch](watchdog_main_switch.md)) und verlinkt hierher. Offene Prüfpunkte am Prototyp stehen in [open_questions](../project/open_questions.md).

## Lesehilfe

| Spalte | Bedeutung |
|---|---|
| Nr. | Kennung der Leitung, z. B. A03. Der Buchstabe ist die Baugruppe |
| Von, Nach | Bauteil und Anschluss. Kennzeichen wie R3 oder Q1 stehen in der Bauteilliste unter jeder Baugruppe |
| Signal / Strom | Was die Leitung führt, bei Lasten der höchste Dauerstrom |
| Spannung | Höchste Spannung, die im Betrieb anliegt |
| Bezug | Auf welche Masse sich die Spannung bezieht. Fast überall GND. Bei Lasten hinter einem D4184 ist der Minuspol **geschaltet** (siehe Netze) |
| Ausführung | Stiftleiste (Signale, unter ca. 3 A), Schraubklemme 5,08 mm (Leistung), Draht (verlötet) oder Steckverbinder (E49). „Breadboard“ steht nur dort, wo der erste Aufbau anders aussieht als die Platine. Bei Kabeln, die von der Platine abgehen, gilt die Stiftleiste für den Erstaufbau, im Endausbau kommt JST-XH (E99, „Stecker“ unten). **Querschnitte sind Mindestwerte**, dicker ist erlaubt, wenn er an den Anschluss passt. Welche Querschnitte gekauft werden, entscheidet der Nutzer später (29.10.2026) |
| Prio | Hardware-Priorität aus [project_plan](../project/project_plan.md), in der die Leitung gebraucht wird (1–6). „Option“: vorbereitet, nur bei Bedarf bestückt. „Reserve“: frei gehalten |
| Bemerkung | Pull-up, Pull-down, sicherer Zustand, Besonderheiten |

**Begriffe:** *Pull-up* und *Pull-down* sind Widerstände, die eine Leitung ohne aktives Signal auf High (Versorgung) bzw. Low (Masse) ziehen. So ist jeder Eingang definiert, auch beim Booten oder wenn ein Kabel abfällt. *Strapping-Pins* sind Pins des ESP32, deren Pegel beim Start den Bootmodus festlegt. *High-side* schaltet die Plus-Leitung, *low-side* die Masse-Leitung.

## Netze

Ein *Netz* ist alles, was elektrisch verbunden ist und deshalb einen gemeinsamen Namen bekommt.

| Netz | Was | Woher | Sicherung |
|---|---|---|---|
| `+12V_IN` | 12 V vor dem Hauptschalter, für 20 A ausgelegt (E49) | Netzteil über X1, X2 | keine (Netzteil begrenzt, E49) |
| `+12V_F1` | 12 V für den 5-V-Buck und die Piezo-Option | hinter F1 | F1 |
| `+12V_SW` | 12 V hinter dem Hauptschalter, für 20 A ausgelegt | Q1 Drain | keine, Zweigsicherungen dahinter |
| `+12V_F2` … `+12V_F6` | je ein Lastzweig | hinter F2 … F6 | F2 … F6 |
| `+5V` | 5-V-Kreis, immer an | U1 (D36V50F5) | F1. Umwälzpumpe und Matrix zusätzlich F7, F8 (E103) |
| `+3V3` | 3,3 V für ESP32, MCP23017 und Sensoren | Regler auf dem DevKitC | F1 |
| `+3V3_WD` | 3,3 V nur für den Watchdog (E74) | U3 (MCP1702) | F1 |
| `+6V_P` | 6 V für die beiden Dosierpumpen | U12 (D36V50F6) | F5 |
| `+24V_NEB` | 24 V für den Nebler | U11 (U3V50F24) | F4 |
| `GND` | gemeinsame Masse. **Über das Netzteil mit dem Schutzleiter verbunden**, das ganze Gerät ist damit geerdet ([02](../docs/konzept/02_hardware.md)) | X2 Minus | – |
| `CO2−`, `NEB_GND`, `HEIZ−`, `PELT−`, `UWP−` | **geschaltete Minuspole** hinter einem D4184 (CO2-Ventil, Boost samt Nebler, Heizer, Peltier in Stufe 3, Umwälzpumpe). Im ausgeschalteten Zustand liegen sie bei ca. +12 V bzw. +5 V gegenüber GND | OUT− des D4184 | – |

**Regel für geschaltete Minuspole:** Sie dürfen nirgends GND berühren, auch nicht über ein Metallgehäuse, eine Buchse, eine Befestigungsschraube oder den Schirm eines Kabels. Sonst ist der D4184 überbrückt, und die Last läuft immer ([02](../docs/konzept/02_hardware.md)). Deshalb Einbaubuchsen aus Kunststoff. **Das gilt auch über das Beckenwasser:** Nebler, Heizer und Umwälzpumpe liegen im Wasser und haben ausgeschaltet ca. +12 V bzw. +5 V gegenüber GND. Ihre Original-Netzteile waren potentialfrei, jetzt hängt alles an einer Masse. Kein Teil im Wasser darf deshalb eine leitende Verbindung zu GND haben (z. B. die Edelstahlhülse eines Temperaturfühlers), sonst fließt Gleichstrom durchs Wasser. Der würde nicht nur Schalter überbrücken, sondern mit der Zeit auch Metall aus Hülsen und Kontakten lösen, darauf reagieren Garnelen empfindlich. Am Prototyp messen ([open_questions](../project/open_questions.md)).

**Masse als Stern (E86):** Die Minusklemme von X2 ist der Sternpunkt. Die Leistungsmasse (Lastzweige, D4184, Wandler) und die Signalmasse (ESP32, MCP23017, Sensoren über den 5-V-Buck) laufen getrennt zu diesem Punkt. So fließt der Strom des Peltier nicht durch die Masseleitung der Sensoren.

---

## A · Versorgung und Absicherung

Vom Netzteil bis zu den Sicherungen. Alles vor den Zweigsicherungen F2–F6 ist für 20 A ausgelegt (E49). Reihenfolge und Werte der Sicherungen: „Absicherung“ in [02](../docs/konzept/02_hardware.md) (E48).

**Leistungspfade als Draht (E86):** Die Kupferbahnen der EPLZON-Platinen sind für Signale gedacht, eine Belastbarkeit ist nicht angegeben. Jede Verbindung über ca. 1 A läuft deshalb als Draht im Querschnitt der Leitung, direkt von Lötpunkt zu Lötpunkt verlötet (an Klemme, Sicherungshalter, Hauptschalter), nicht über die Bahnen.

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| A01 | Netzteil GST220A12-R7B | X1 Einbaubuchse KPJX-PM-4S | 12 V, bis 15 A (Fehlerfall 20 A) | 12 V (11,4–12,6 V) | GND | Power-DIN-Stecker, verriegelt (E81) | 1 | Pin 1 und 4 Plus, Pin 2 und 3 Minus. Minus = Schutzleiter. Überspannungsschutz des Netzteils bei 105–135 %, also 12,6–16,2 V (Datenblatt). Alle Teile hier vertragen das, am Gate von Q1 liegen dann höchstens ca. −13 V |
| A02 | X1 Pin 1 + 4 | X2 Plus | `+12V_IN`, 20 A | 12 V | GND | Draht 2,5 mm² (W1), an X1 gelötet, an X2 geschraubt | 1 | Beide Plus-Kontakte von X1 an der Buchse verbinden, dann eine Ader |
| A03 | X1 Pin 2 + 3 | X2 Minus (Sternpunkt) | `GND`, 20 A | – | – | Draht 2,5 mm² (W1) | 1 | wie A02 |
| A04 | X2 Plus | C1 Plus | Puffer | 12 V | GND | Beinchen direkt an X2 | 2 | Puffer-Elko **vor** dem Hauptschalter (E48, E87). Fängt den Ladestrom der Kondensatoren hinter Q1 ab. Für den Display-Test (Prio 1) nicht nötig |
| A05 | X2 Plus | F1 Eingang | `+12V_IN`, bis 1,5 A | 12 V | GND | Draht 2,5 mm², kurz | 1 | Liegt **vor** F1 und ist damit nicht abgesichert: Querschnitt für 20 A (E49) |
| A06 | F1 Ausgang | U1 VIN | `+12V_F1`, bis 1,5 A | 12 V | GND | Draht 0,75 mm² auf Stiftleiste des Pololu | 1 | D36V50F5: Header-Pin 3 A, Strom 12-V-seitig höchstens ca. 1,5 A |
| A07 | U1 GND | X2 Minus | Signalmasse, bis ca. 3,2 A | – | – | Draht 0,75 mm², **beide GND-Pins von U1** benutzen (je 3 A) | 1 | eigene Ader zum Sternpunkt. An U1 GND kommen auch die Rückströme des 5-V-Kreises an (Matrix über X5, Umwälzpumpe über M3), zusammen bis ca. 3,2 A (Schritt 4) |
| A08 | U1 VOUT (beide Pins) | `+5V`-Verteilung, C2 | 5 V, bis 3,2 A | 5 V | GND | Draht 0,75 mm², beide VOUT-Pins benutzen (je 3 A) | 1 | EN offen lassen: intern 100 kΩ nach VIN, Wandler immer an. PG unbenutzt |
| A09 | `+5V`-Verteilung | ESP32 Pin J1-21 (5V) | 5 V, bis 0,45 A | 5 V | GND | Stiftleiste (Buchsenleiste für das DevKitC) | 1 | Das DevKitC hat Schottky-Dioden zwischen USB und 5V (beim Nachbau prüfen, Baugruppe C): USB-Kabel darf bei laufendem Gerät stecken. **Umgekehrt nicht:** Ohne Netzteil versorgt ein gestecktes USB-Kabel über diese Dioden (1 A) den ganzen 5-V-Kreis, auch Umwälzpumpe und Matrix. Deshalb nur mit gestecktem Netzteil programmieren, am Breadboard zuerst die 5-V-Versorgung einschalten |
| A10 | ESP32 Pin J1-1, J1-2 (3V3) | `+3V3`-Verteilung | 3,3 V, Zusatzlast ca. 0,1 A | 3,3 V | GND | Stiftleiste | 1 | Regler auf dem DevKitC (SGM2212). Versorgt MCP23017, RTC, Lichtsensor, EZO-EC, DS18B20, Leckagesensor, Pull-ups |
| A11 | X2 Plus | Q1 Source (Pin 3) | `+12V_IN`, bis 11,2 A (20 A Fehler) | 12 V | GND | Draht 2,5 mm², ans Beinchen gelötet | 2 | Hauptschalter siehe Baugruppe B |
| A12 | Q1 Drain (Pin 2, Metallfahne) | Verteilung zu F2–F6 | `+12V_SW`, bis 11,2 A (20 A Fehler) | 12 V | GND | Draht 2,5 mm², ein Strang an allen fünf Haltern entlang | 2 | Die Fahne liegt an `+12V_SW` und darf nichts berühren (E77) |
| A13 | `+12V_SW` | F2 Eingang | Peltier und Lüfter, bis ca. 6,7 A | 12 V | GND | Draht 2,5 mm² | 6 | Halter mit Prio 2 einlöten, Sicherung 10 A T (UL, Keramik) erst mit dem Peltier (Stufe 3) |
| A14 | `+12V_SW` | F3 Eingang | Heizer, zusammen bis 3,3 A | 12 V | GND | Draht 2,5 mm² | 6 | Halter Prio 2, Sicherung 5 A T mit Stufe 2 |
| A15 | `+12V_SW` | F4 Eingang | Nebler, bis 2,2 A | 12 V | GND | Draht 2,5 mm² | 3 | Halter Prio 2, Sicherung 4 A T |
| A16 | `+12V_SW` | F5 Eingang | Pumpen-Buck, bis 2 A | 12 V | GND | Draht 2,5 mm² | 4 | Halter Prio 2, Sicherung 3,15 A T |
| A17 | `+12V_SW` | F6 Eingang | CO2-Ventil, ca. 0,45 A | 12 V | GND | Draht 2,5 mm² | 2 | Sicherung 2 A T |
| A18 | X2 Minus | Leistungsmasse (Strang an den Lastanschlüssen entlang) | `GND`, bis 11,2 A | – | – | Draht 2,5 mm² | 2 | Rückleiter aller Lastzweige. Getrennt von der Signalmasse A07 bis zum Sternpunkt |
| A19 | `+5V`-Verteilung | C2 | Puffer 5-V-Kreis | 5 V | GND | Beinchen | 1 | gegen Einbrüche durch Matrix, WLAN und Umwälzpumpe |

**Bauhinweise (Ausfallanalyse, MA11):** Litze in Schraubklemmen immer mit Aderendhülsen. Die Klemmen im 20-A-Pfad nach einigen Tagen Betrieb nachziehen, eine lockere Klemme wird heiß, ohne dass es jemand merkt. Den Wert jeder Sicherung neben ihren Halter schreiben. Polung der Elkos und der Freilaufdiode vor dem ersten Einschalten prüfen.

**X2 ist der Verteilpunkt:** Das Kabel von X1 ist oben eingeschraubt, die Drähte zu C1, F1 und Q1 (A04, A05, A11) sind unten an die Lötstifte von X2 gelötet. Ebenso am Minus: Signalmasse (A07) und Leistungsmasse (A18) gehen getrennt vom Lötstift ab.

Die Ausgänge der Sicherungen F2–F6 und die Lasten dahinter stehen in Baugruppe G.

**Für den ersten Display-Test (Prio 1)** reicht statt Netzteil und Buck auch ein Labornetzteil oder ein 5-V-Netzteil mit mindestens 3 A direkt an `+5V`. Das DevKitC hängt dann zusätzlich am USB-Anschluss, das ist wegen seiner Dioden erlaubt (A09). Den Matrix-Strom dabei nicht über die Schienen des Breadboards führen (meist nur für ca. 1 A gedacht), sondern direkt vom Netzteil zum Panel.

### Bauteile A

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| X1 | Netzteil-Einbaubuchse | Kycon KPJX-PM-4S | Gehäusewand | 1 | E81 |
| W1 | Litze | 2,5 mm², rot und schwarz, je ca. 20 cm | – | 1 | E81 |
| X2 | Einspeiseklemme | Schraubklemme 2-polig, 5,08 mm, **mindestens 20 A**, z. B. Phoenix Contact MKDS 3/2-5,08 (24 A, bis 2,5 mm²) | THT | 1 | E86. Billige Klemmen (oft 8–16 A) reichen hier nicht |
| C1 | Puffer-Elko | 1000 µF / 25 V, 105 °C, low-ESR, Rastermaß 5 mm | radial | 2 | E87 |
| F1 | Feinsicherung | 3,15 A T (5 × 20 mm; 3 A T geht auch) | im Halter | 1 | E48 |
| F2 | Feinsicherung | 10 A T nach UL, Keramik | im Halter | 6 | E49, erst mit dem Peltier |
| F3 | Feinsicherung | 5 A T | im Halter | 6 | |
| F4 | Feinsicherung | 4 A T | im Halter | 3 | |
| F5 | Feinsicherung | 3,15 A T | im Halter | 4 | |
| F6 | Feinsicherung | 2 A T (nach Messung ggf. 1 A T) | im Halter | 2 | |
| F7 | Feinsicherung Umwälzpumpe (5-V-Seite) | 1 A F (flink) | im Halter | 3 | E103 |
| F8 | Feinsicherung Matrix (5-V-Seite) | 2,5 A F (flink) | im Halter | 1 | E103 |
| – | Sicherungshalter (8×) | 5 × 20 Printmontage RM 15 mm, mit Haube: Würth WR-FSH 696106003002, Haube 696122003001 (laut Würth 20 A nach UL, 6,3 A nach VDE, für F2 die Prüfung in [open_questions](../project/open_questions.md)) | THT | 1 (F1, F8), 2 (F2–F7) | E49, E103. Alle Plätze spätestens mit Prio 2 einlöten. F7 und F8 flink, alle anderen träge: Der 5-V-Wandler begrenzt einen Kurzschluss selbst auf wenige Ampere, eine träge Sicherung bräuchte dafür zu lange |
| U1 | Buck 12 → 5 V | Pololu D36V50F5 (5,5 A) | Modul, Stiftleiste | 1 | |
| C2 | Elko 5-V-Kreis | 470 µF / 16 V, 105 °C | radial | 1 | E86 |
| – | Litze | 0,75 mm², rot und schwarz | – | 1 | Gekauft mit der ersten Bestellung, auch für alle Leitungen mit 0,5 mm² (Querschnitte sind Mindestwerte). 2,5 mm² siehe W1 |
| – | Litze | 1,5 mm² | – | 6 | Nur Peltier-Zweig (G38, G43–G45), noch nicht gekauft |

---

## B · Hauptschalter und Watchdog

Aufbau und Begründung in [watchdog_main_switch](watchdog_main_switch.md). Hier die Leitungen und Werte (E87, E88).

**So arbeitet die Schaltung:** R1 hält das Gate von Q1 auf Source-Potenzial, Q1 ist aus. Nur wenn Q2 (ESP32) **und** Q3 (Watchdog) leiten, zieht die Kette das Gate über R2 nach unten. R1 und R2 teilen die 12 V: Am Gate liegen dann ca. −9,8 V gegenüber Source (erlaubt ±20 V, E112), Q1 ist voll an.

**Sanftes Einschalten (E87):** C3 zwischen Gate und Drain bremst den Anstieg der Ausgangsspannung auf ca. 16 V pro Millisekunde, die Kondensatoren hinter Q1 laden sich also in knapp 1 ms statt in Mikrosekunden. C4 zwischen Gate und Source sorgt dafür, dass Q1 beim Einstecken des Netzteils nicht kurz einschaltet (ohne C4 würde C3 das Gate beim Spannungssprung mitziehen). Folge von C4: Q1 schaltet ca. 3 ms nach der Freigabe ein und ca. 45 ms nach dem Wegnehmen der Freigabe aus. Beides ist für den Zweck egal. Beim Ausschalten durchläuft Q1 ca. 8 ms lang den Übergang zwischen an und aus, die Wärme dabei ist gering (unter 0,2 J bei 11 A). Der Puffer-Elko C1 vor Q1 (A04) liefert den Ladestrom, das Netzteil sieht ihn kaum.

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| B01 | Q1 Gate (Pin 1) | Q1 Source über R1 (10 kΩ) | Pull-up, aus ohne Signal | 12 V | `+12V_IN` | verlötet | 2 | Sicherer Zustand: aus (E43) |
| B02 | Q1 Gate | Q1 Source über C4 (3,3 µF) | hält das Gate beim Einstecken | 12 V | `+12V_IN` | verlötet, kurz an Q1 | 2 | Keramik X7R, 50 V |
| B03 | Q1 Gate | Q1 Drain über C3 (220 nF) | sanfte Einschaltflanke | 12 V | GND | verlötet, kurz an Q1 | 2 | Folie, 100 V |
| B04 | Q1 Gate | R2 (2,2 kΩ) → Q2 Kollektor | Gate-Strom, ca. 1 mA | 12 V | GND | verlötet | 2 | |
| B05 | Q2 Emitter | Q3 Kollektor | Reihenschaltung = UND | < 1 V | GND | verlötet | 2 | Q2 oben (ESP32), Q3 unten (Watchdog) |
| B06 | Q3 Emitter | GND (Signalmasse) | | – | – | verlötet | 2 | |
| B07 | ESP32 GPIO15 | Q2 Basis über R3 (10 kΩ) | Freigabe ESP32, High = an | 3,3 V | GND | Stiftleiste | 2 | R4 (100 kΩ) Basis → GND. GPIO15 hat beim Start keinen Pull-up und keinen High-Puls, nur wie GPIO1–17 einen Low-Puls von ca. 60 µs: harmlos, Low heißt aus (E89, Datenblatt Tabelle 2-2, Schritt 4) |
| B08 | ATtiny PB3 (Pin 2) | Q3 Basis über R5 (10 kΩ) | Freigabe Watchdog, High = an | 3,3 V | GND | verlötet | 2 | R6 (100 kΩ) Basis → GND: stromloser ATtiny = aus (E74) |
| B09 | ATtiny PB3 (Pin 2) | MCP23017 GPB3 über R7 (10 kΩ) | Rückmeldung: gibt der Watchdog frei? | 3,3 V | GND | verlötet | 2 | Abgriff **vor** R5 (E82). R8 (100 kΩ) an GPB3 → GND, interner Pull-up des MCP **aus**: Er würde einen stromlosen ATtiny über R7 mitversorgen. High am MCP: 3,0 V (Schwelle 2,64 V) |
| B10 | ESP32 GPIO16 | ATtiny PB2 (Pin 7) über R12 (10 kΩ) | Lebenszeichen (Pulse) | 3,3 V | GND | Stiftleiste | 2 | R13 (100 kΩ) an PB2 → GND: Ein ESP32 im Reset liefert sauber Low statt Störungen, die als Wechsel zählen könnten. PB2 = INT0 zum Zählen |
| B11 | MCP23017 GPB7 | ATtiny PB0 (Pin 5) über R14 (10 kΩ) | Sperre aufheben (festes Muster, E75) | 3,3 V | GND | verlötet | 2 | R15 (100 kΩ) an PB0 → GND. GPB7 kann nur Ausgang (E89) |
| B12 | ATtiny PB4 (Pin 3) | Q4 Basis über R9 (10 kΩ) | Reset des ESP32 | 3,3 V | GND | verlötet | 2 | R10 (100 kΩ) Basis → GND |
| B13 | Q4 Kollektor | über R11 (220 Ω) an ESP32 J1-3 (RST/EN) und MCP23017 RESET (Pin 18) | zieht EN auf Low | 3,3 V | GND | Stiftleiste | 2 | Nur aktiv nach unten (E74). R11 begrenzt den Entladestrom des Kondensators an EN. Emitter an GND |
| B14 | ATtiny RESET (Pin 1) | `+3V3_WD` über R16 (10 kΩ) | Reset inaktiv | 3,3 V | GND | verlötet | 2 | Kein Kondensator, damit ISP möglich bleibt |
| B15 | `+5V` | U3 VIN (Pin 2) | Versorgung Watchdog, wenige mA | 5 V | GND | verlötet | 2 | C6 (1 µF) VIN → GND |
| B16 | U3 VOUT (Pin 3) | ATtiny VCC (Pin 8) | `+3V3_WD` | 3,3 V | GND | verlötet | 2 | C7 (1 µF) VOUT → GND, C5 (100 nF) direkt an Pin 8/Pin 4 |
| B17 | U3 GND (Pin 1), ATtiny GND (Pin 4) | GND | | – | – | verlötet | 2 | |
| B18 | ATtiny PB1 (Pin 6) | – | frei | – | – | – | Reserve | MISO der ISP-Leiste. In der Firmware als Ausgang Low setzen |
| B20 | `+12V_SW` | R63 (27 kΩ) → MCP23017 GPB6 | Rückmeldung: Spannung hinter dem Hauptschalter, High = an | 12 V → 3,3 V | GND | verlötet | 2 | E101. R64 (10 kΩ) GPB6 → GND, C16 (100 nF) GPB6 → GND. Bei 12,6 V liegen 3,4 V am Eingang, bei 11,4 V noch 3,1 V (Schwelle 2,64 V). Selbsttest in 5 Schritten ([Ausfallanalyse](failure_analysis.md), MA3). Der Teiler entlädt die Kondensatoren hinter Q1 nach dem Abschalten in einigen Sekunden |
| B19 | X3 ISP-Steckleiste 2 × 3 | ATtiny Pins 1, 5, 6, 7, 8, 4 | Programmieren in der Schaltung | 3,3 V | GND | Stiftleiste 2 × 3 | Option | Nicht bestückt (E85): Der ATtiny wird außerhalb am Arduino Uno programmiert. **Nie den Uno (5 V) in der Schaltung anschließen** |

**ATtiny85, Pinbelegung (E88):**

| Pin | Name | ISP-Funktion | Belegung | Richtung |
|---|---|---|---|---|
| 1 | PB5 / RESET | RESET | Reset, bleibt Reset (sonst keine ISP) | – |
| 2 | PB3 | – | **Freigabe** Hauptschalter (B08) und Rückmeldung (B09) | Ausgang |
| 3 | PB4 | – | **Reset des ESP32** (B12) | Ausgang |
| 4 | GND | GND | GND | – |
| 5 | PB0 | MOSI | Sperre aufheben (B11) | Eingang |
| 6 | PB1 | MISO | frei (B18) | – |
| 7 | PB2 | SCK | Lebenszeichen (B10) | Eingang |
| 8 | VCC | VCC | `+3V3_WD` | – |

Die beiden Ausgänge liegen auf Pins, die die ISP nicht benutzt. Würde der ATtiny später doch in der Schaltung programmiert, bewegt der Programmer nur Eingänge, die über 10 kΩ entkoppelt sind. Freigabe und Reset zucken dabei nicht. Takt: interner Oszillator, PB3 und PB4 sind deshalb frei. Fuses: BOD 2,7 V (E74).

**Bauhinweis Flashen (E114):** Vor jedem Flashen oder Debuggen des ESP32 über USB den ATtiny aus dem Sockel nehmen, danach wieder einstecken. Ebenso, solange die Firmware noch keine Lebenszeichen schickt. **Den ATtiny nur stromlos ziehen und stecken**, wie das DevKitC (D14): Unter Strom bekommen die Beinchen in zufälliger Reihenfolge Kontakt, und verkehrt herum gesteckt liegen Plus und Minus vertauscht. Geflasht wird aber mit gestecktem Netzteil (A09). Reihenfolge: Netzteil ab, ATtiny ziehen, Netzteil an, flashen, Netzteil ab, ATtiny stecken (Kerbe beachten), Netzteil an. Ohne ATtiny bleibt der Hauptschalter aus (R6) und es gibt keinen Reset (R10). Lasten lassen sich nur mit eingestecktem ATtiny testen. Updates über WLAN brauchen das nicht.

### Bauteile B

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| Q1 | Hauptschalter | Vishay SUP53P06-20-E3 (P-Kanal, 60 V, 19,5 mΩ bei −10 V, Gate ±20 V) | TO-220 | 2 | E112, statt des abgekündigten IPP120P04P4L-03 (E77). Pin 1 Gate, 2 Drain (Fahne), 3 Source. **Ohne Kühlkörper bis ca. 5 A**, das reicht bis Prio 4 (höchstens ca. 4,7 A, ca. 40 K über der Gehäuseluft). Vor Prio 6 (bis 11,2 A) neu entscheiden ([open_questions](../project/open_questions.md)) |
| R1 | Pull-up Gate | 10 kΩ | 0,25 W, bedrahtet | 2 | |
| R2 | Gate-Widerstand | 2,2 kΩ | 0,25 W | 2 | |
| C3 | Gate–Drain | 220 nF / 100 V, Folie, RM 5 mm | radial | 2 | E87 |
| C4 | Gate–Source | 3,3 µF / 50 V, Keramik X7R, RM 5,08 mm | radial | 2 | E87 |
| Q2, Q3, Q4 | Kleinsignaltransistor | BC547 (B oder C) | TO-92 | 2 | E82. Pinbelegung C-B-E prüfen |
| R3, R5, R9 | Basiswiderstand | 10 kΩ | 0,25 W | 2 | |
| R4, R6, R10 | Basis-Pull-down | 100 kΩ | 0,25 W | 2 | |
| R7, R12, R14 | Schutzwiderstand Watchdog-Leitung | 10 kΩ | 0,25 W | 2 | gegen Rückwärts-Speisung (E74) |
| R8, R13, R15 | Pull-down | 100 kΩ | 0,25 W | 2 | |
| R11 | Kollektorwiderstand EN | 220 Ω | 0,25 W | 2 | |
| R16 | Reset-Pull-up | 10 kΩ | 0,25 W | 2 | |
| U2 | Watchdog | ATtiny85-20PU | DIP-8 im Sockel | 2 | E44 |
| – | IC-Sockel | 8-polig, **mit gedrehten Kontakten** (Präzisionssockel) | DIP | 2 | Der ATtiny wird vor jedem Flashen über USB umgesteckt (E114), ein Präzisionssockel verträgt das besser |
| U3 | Regler Watchdog | MCP1702-3302E/TO | TO-92 | 2 | E74. Pin 1 GND, 2 VIN, 3 VOUT |
| C5 | Abblockkondensator | 100 nF / 50 V, Keramik | radial | 2 | |
| C6, C7 | Regler-Kondensatoren | 1 µF / 50 V, Keramik X7R | radial | 2 | laut Datenblatt mindestens 1 µF am Ausgang |
| X3 | ISP-Steckleiste | Stiftleiste 2 × 3, 2,54 mm | THT | Option | E85 |
| R63 | Teiler Rückmeldung, oben | 27 kΩ | 0,25 W | 2 | E101 |
| R64 | Teiler Rückmeldung, unten | 10 kΩ | 0,25 W | 2 | |
| C16 | Filter Rückmeldung | 100 nF / 50 V, Keramik | radial | 2 | |

---

## C · ESP32 und MCP23017

### Regeln für die Pinwahl (E89)

Aus dem Datenblatt des ESP32-S3 (Tabelle 2-1: Zustand der Pins beim Reset, Tabelle 2-2: kurze Pulse beim Einschalten) und dem Schaltplan des DevKitC-1 v1.1:

- **Nicht nutzbar:** GPIO19/20 (USB zum Programmieren), **GPIO38** (RGB-LED auf dem Board, bei v1.0 des Boards ist es GPIO48; nur als Notlösung, siehe D10) und **GPIO44** (Empfangsleitung von UART0, wird vom USB-UART-Wandler auf dem Board aktiv getrieben). **Seit E108 außerdem GPIO35–37:** Die Module N8R8 und N16R8 haben Octal-PSRAM, der diese drei Pins intern belegt. Damit bleiben **29 Pins**.
- **Strapping-Pins** GPIO0, 3, 45, 46, dazu **GPIO43** (gibt beim Booten Text aus) und **GPIO18** (kurzer High-Puls beim Einschalten): nur für die Farbdaten der Matrix. Die gehen in hochohmige Eingänge der 74HCT245 und ziehen nichts. Solange OE die Matrix dunkel hält, ist ihr Zucken unsichtbar.
- **Lasten, Hauptschalter, Lebenszeichen:** nur Pins ohne Pull-up beim Reset und ohne High-Puls. GPIO1–17 (auch GPIO15 und 16, im Datenblatt XTAL_32K_P/N) haben beim Einschalten einen Low-Puls von ca. 60 µs. Das ist für eine Last mit Pull-down harmlos, Low heißt ohnehin aus.
- **GPIO39** hat nach dem Reset einen schwachen Pull-up. Er bekommt deshalb einen Eingang, der ohnehin einen Pull-up hat (Lüfter-Tacho).
- **Eingänge mit Pull-up** nie an GPIO0, 45, 46: Ein hängender Bus oder ein gedrückter Taster könnte den Bootmodus verstellen.

Der ESP32 wird **nur über die USB-Buchse „USB“** (GPIO19/20, natives USB) programmiert und ausgelesen, nicht über die Buchse „UART“: GPIO43 ist von der Matrix belegt.

### ESP32-S3-DevKitC-1, Pinbelegung

**Prüfen beim Auspacken:** Variante (N16R8, keine mit „V“ wie N32R16V, dort arbeiten GPIO47/48 mit 1,8 V) und Revision des Boards. Bei v1.0 sitzt die RGB-LED an GPIO48: Dann tauschen GPIO38 und GPIO48 die Rollen (Matrix B an GPIO38, Notlösung für D ist GPIO48).

**Zusätzlich beim Nachbau (E118),** vor dem ersten Einstecken: (1) **44 Pins**, Beschriftung in genau der Reihenfolge der Tabelle unten (J1-1 3V3 bis J1-22 G, J3-1 G bis J3-22 G). Manche Nachbauten haben 42 Pins oder eine andere Reihenfolge, dann nicht verbauen und neu entscheiden. (2) **RGB-LED:** an welchem GPIO sie hängt (38 oder 48), dann wie oben. Gibt es eine Lötbrücke „RGB“, sie öffnen. (3) **Lötbrücke zwischen USB und 5-V-Pin** (oft „IN-OUT“ oder „USB-OTG“ beschriftet): Sie muss offen sein, damit der 5-V-Pin wie beim Original über eine Diode von USB getrennt ist (A09). Ist sie geschlossen, speist das Netzteil bei gestecktem USB-Kabel in den PC. Mit dem Multimeter prüfen: Durchgang zwischen VBUS der USB-Buchse und J1-21 darf es nur in Durchlassrichtung einer Diode geben. (4) **Antenne:** Gekauft ist die Variante mit Antennenbuchse (Nachtrag zu E118). Neben der Buchse sitzt laut Angebotsfoto ein 0-Ω-Widerstand, der zwischen Platinenantenne und Buchse wählt. Nachsehen, wie er steht: Auf „extern“ die mitgelieferte Antenne anschrauben, bevor das WLAN zum ersten Mal läuft. Auf „intern“ nichts umlöten. (5) **Flash und PSRAM:** Beim ersten Anschließen mit `esptool.py flash_id` ablesen: 16 MB Flash und 8 MB eingebauter PSRAM. Die Pinzuordnung (GPIO35–37 belegt, E108) setzt den Octal-PSRAM des N16R8 voraus.

**Was das Angebot zeigt** (diymore, [Amazon B0FKBPJRQC](https://www.amazon.de/dp/B0FKBPJRQC), Fotos ausgewertet am 31.10.2026, vor der Lieferung): Die Fotos zeigen **zwei verschiedene Boards**. Welches kommt, zeigt erst das Auspacken. **Board A:** 44 Pins in der Reihenfolge des Originals (links 3V3, 3V3, RST, GPIO4 bis 14, 5V, G; rechts G, TX, RX, GPIO1, 2, 42 bis 19, G, G), USB-Seriell-Wandler CH343P, RGB-LED WS2812 an **GPIO48** wie beim Original v1.0. Dann tauschen GPIO38 und GPIO48 die Rollen (oben). Auf der Platine stehen die Lötbrücken „RGB“ und „IN-OUT“, beide nach (2) und (3) prüfen. **Board B:** 42 Pins in anderer Reihenfolge (laut Foto links GND, 3V3, EN, GPIO4 bis 18, 8, 19, 20, 3, 46, 9 bis 12, 3V3; rechts GND, GPIO1, 2, TX, RX, 42 bis 35, 0, 45, 48, 47, 21, 14, 13, 5V), USB-Seriell-Wandler im SOIC-Gehäuse und Regler AMS1117. Board B hat dieselben 36 GPIOs, aber eine andere Lage und weniger GND-Pins. Nach (1): nicht verbauen, neu entscheiden. Betreffen würde das die Belegung der Buchsenleisten, nicht die Zuordnung der GPIOs. **Antenne:** Laut Foto hat das Modul eine Platinenantenne und eine Buchse, ein 0-Ω-Widerstand neben der Buchse wählt zwischen beiden. Die Module tragen auf den Fotos verschiedene Aufdrucke (N8R2, N16R8, XH-S3E), deshalb (5).

| Pin | Name | Belegung | Nr. | Prio |
|---|---|---|---|---|
| J1-1, J1-2 | 3V3 | `+3V3`-Verteilung | A10 | 1 |
| J1-3 | RST (EN) | Reset vom Watchdog (Q4), MCP23017 RESET | B13, C06 | 2 |
| J1-4 | GPIO4 | I²C-2 SDA (RTC, Lichtsensor, EZO-EC, Strommesser) | C07 | 2 |
| J1-5 | GPIO5 | I²C-2 SCL | C08 | 2 |
| J1-6 | GPIO6 | ATO-Pumpe, Servo-Signal | G23 | 4 |
| J1-7 | GPIO7 | Dünger-Pumpe, Servo-Signal | G29 | 4 |
| J1-8 | GPIO15 | Hauptschalter-Freigabe (Q2) | B07 | 2 |
| J1-9 | GPIO16 | Lebenszeichen an den Watchdog | B10 | 2 |
| J1-10 | GPIO17 | Piezo (Q5) | E08 | 2 |
| J1-11 | GPIO18 | Matrix B2 | D06 | 1 |
| J1-12 | GPIO8 | I²C-1 SDA (nur MCP23017) | C02 | 2 |
| J1-13 | GPIO3 | Matrix R2 | D04 | 1 |
| J1-14 | GPIO46 | Matrix G2 | D05 | 1 |
| J1-15 | GPIO9 | I²C-1 SCL (nur MCP23017) | C03 | 2 |
| J1-16 | GPIO10 | Encoder A | E02 | 2 |
| J1-17 | GPIO11 | Encoder B | E03 | 2 |
| J1-18 | GPIO12 | Encoder Taster | E04 | 2 |
| J1-19 | GPIO13 | 1-Wire Bus 1: DS18B20 Nr. 1 | F01 | 4 |
| J1-20 | GPIO14 | 1-Wire Bus 2: DS18B20 Nr. 2, Kühlkörperfühler | F02 | 4 |
| J1-21 | 5V | `+5V` | A09 | 1 |
| J1-22 | G | GND | – | 1 |
| J3-1 | G | GND | – | 1 |
| J3-2 | TX (GPIO43) | Matrix R1 | D01 | 1 |
| J3-3 | RX (GPIO44) | **nicht belegt** (USB-UART-Wandler) | – | – |
| J3-4 | GPIO1 | Lüfter PWM (Q13) | G41 | 6 |
| J3-5 | GPIO2 | Matrix C | D09 | 1 |
| J3-6 | GPIO42 | Matrix CLK | D12 | 1 |
| J3-7 | GPIO41 | Matrix LAT | D13 | 1 |
| J3-8 | GPIO40 | Matrix OE | D14 | 1 |
| J3-9 | GPIO39 | Lüfter Tacho | G42 | 6 |
| J3-10 | GPIO38 | **RGB-LED des Boards.** Notlösung: Matrix D, nur falls vier Adressleitungen gebraucht werden | D10 | Option |
| J3-11 | GPIO37 | **nicht nutzbar** (Octal-PSRAM, E108) | – | – |
| J3-12 | GPIO36 | **nicht nutzbar** (Octal-PSRAM) | – | – |
| J3-13 | GPIO35 | **nicht nutzbar** (Octal-PSRAM) | – | – |
| J3-14 | GPIO0 | Matrix G1 | D02 | 1 |
| J3-15 | GPIO45 | Matrix B1 | D03 | 1 |
| J3-16 | GPIO48 | Matrix B | D08 | 1 |
| J3-17 | GPIO47 | Matrix A | D07 | 1 |
| J3-18 | GPIO21 | Heizer-Gate (M4) | G33 | 6 |
| J3-19 | GPIO20 | USB D+ | – | – |
| J3-20 | GPIO19 | USB D− | – | – |
| J3-21, J3-22 | G | GND | – | 1 |

**Bilanz (E108):** 29 von 29 nutzbaren Pins belegt, davon 12 für die Matrix (6 Farbe, CLK, LAT, OE, 3 Adressleitungen), **keine Reserve**. So kommt es zusammen:
- Die Adressleitung E entfällt: HUB75-Pin 8 ist GND (gemessen 28.10.2026, E90).
- Von A–D braucht der Zeilentreiber RT5960 nach seinem Datenblatt nur drei (DIN, LCK, BK, [led_matrix](display_and_controls/led_matrix.md)). Welche drei, zeigt der Matrix-Test. Die benutzten liegen auf **GPIO47, 48 und 2** (alle ohne Pull-up und ohne High-Puls beim Start). Zeigt der Test doch vier, kommt die vierte als Notlösung auf GPIO38 (D10).
- Der **zweite I²C-Bus** (GPIO4/5) ist fest eingeplant (E100, E108): Am ersten hängt nur noch der MCP23017, am zweiten RTC, Lichtsensor, EZO-EC und die Strommesser.
- Die Schalter der Dosierpumpen sitzen am MCP23017 (GPB4, GPB5), die Servo-Signale bleiben am ESP32.
- Die Interrupt-Leitung des MCP23017 (INTA) entfällt, die Firmware fragt ihn in jedem Durchlauf ab (MA6).

Ein zweites Heizer-Gate (E97) ist damit nicht mehr möglich. Braucht es später mehr Ein- oder Ausgänge: zweiter MCP23017 am ersten Bus (Adresse 0x21).

### MCP23017, Pinbelegung

Adresse 0x20 (A0–A2 an GND). Nach einem Reset sind alle Pins Eingänge und hochohmig, die internen Pull-ups aus. **GPA7 und GPB7 können laut aktuellem Datenblatt nur Ausgang sein**, sie bekommen deshalb nur Ausgänge.

| Pin | Name | Richtung | Belegung | Ruhe ohne Signal | Nr. | Prio |
|---|---|---|---|---|---|---|
| 21 | GPA0 | Ausgang | CO2-Ventil, Gate (M1) | R38 → aus | G03 | 2 |
| 22 | GPA1 | Ausgang | Nebler, Gate (M2) | R39 → aus | G09 | 3 |
| 23 | GPA2 | Ausgang | Umwälzpumpe **aus** (Q8), High = Pumpe aus | R42 → Pumpe **an** | G15 | 3 |
| 24 | GPA3 | Ausgang | Peltier: Stufe 3 Gate (M5), Stufe 4 RPWM „Kühlen“ | R56 → aus | G37 | 6 |
| 25 | GPA4 | Ausgang | H-Brücke LPWM „Heizen“ (Stufe 4) | R58 → aus | G39 | 6 |
| 26 | GPA5 | Ausgang | H-Brücke R_EN + L_EN (Stufe 4) | R59 → aus | G40 | 6 |
| 27 | GPA6 | Eingang | Rückmeldung CO2-Schalter: `CO2−` über Teiler, High = Ventil stromlos | R66 → Low | G48 | 2 |
| 28 | GPA7 | nur Ausgang | Piezo 12-V-Stufe (Q7) | R35 → 5-V-Stufe | E11 | Option |
| 1 | GPB0 | Eingang | Füllstand 1 (Arbeitsniveau), High = nass | Pull-up → „nass“ | F10 | 4 |
| 2 | GPB1 | Eingang | Füllstand 2 (Überfüllschutz), High = nass | Pull-up → „nass“ | F11 | 4 |
| 3 | GPB2 | Eingang | Leckagesensor, High = nass | interner Pull-up → „nass“ | F12 | 4 |
| 4 | GPB3 | Eingang | Watchdog-Rückmeldung, High = gibt frei | R8 → „gesperrt“ | B09 | 2 |
| 5 | GPB4 | Ausgang | ATO-Pumpe, Schalter (Q10), High = an | R46 → aus | G21 | 4 |
| 6 | GPB5 | Ausgang | Dünger-Pumpe, Schalter (Q12), High = an | R52 → aus | G27 | 4 |
| 7 | GPB6 | Eingang | Rückmeldung Hauptschalter: `+12V_SW` über Teiler, High = an | R64 → Low | B20 | 2 |
| 8 | GPB7 | nur Ausgang | Sperre aufheben → ATtiny PB0 | R15 → nichts | B11 | 2 |

**Bilanz:** 15 von 16 belegt, mit der Piezo-Option 16. Die beiden für Tasten reservierten Pins (E59) tragen seit E108 die Pumpenschalter. Kommen später doch Tasten: zweiter MCP23017 an denselben Bus (0x21). Die früher freien Pins tragen die Rückmeldungen aus der Ausfallanalyse (E101, E102). Port B hat damit auch Ausgänge (GPB4, GPB5, GPB7).

### Leitungen C

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| C01 | `+3V3` | U5 VDD (Pin 9) | Versorgung MCP23017 | 3,3 V | GND | verlötet | 2 | E83. C8 (100 nF) direkt an Pin 9/10. VSS (Pin 10) an GND |
| C02 | ESP32 GPIO8 | I²C-1 SDA: U5 Pin 13 | Daten, 100 kHz | 3,3 V | GND | Stiftleiste, verlötet | 2 | R18 (4,7 kΩ) → `+3V3`. Am ersten Bus hängt nur der MCP23017 (E100, E108) |
| C03 | ESP32 GPIO9 | I²C-1 SCL: U5 Pin 12 | Takt, 100 kHz | 3,3 V | GND | Stiftleiste, verlötet | 2 | R19 (4,7 kΩ) → `+3V3` |
| C04 | U5 A0, A1, A2 (Pins 15–17) | GND | Adresse 0x20 | – | – | verlötet | 2 | Erster Bus: MCP23017 0x20. Zweiter Bus: VEML7700 0x10, INA219 0x40 und 0x41, EZO-EC 0x64, DS3231 0x68 |
| C05 | U5 INTA (Pin 20) | – | frei | – | – | – | Reserve | E108: wird nicht mehr benutzt, der ESP32 fragt den MCP23017 ab. INTA und INTB (Pin 19) offen lassen, es sind Ausgänge |
| C06 | U5 RESET (Pin 18) | ESP32 EN (J1-3) | Reset gemeinsam mit dem ESP32 | 3,3 V | GND | verlötet | 2 | Setzt den MCP zurück, wenn EN Low ist (Einschalten, Watchdog). **Ein Software-Neustart des ESP32 setzt ihn nicht zurück**, siehe „Folgen für die Firmware“ |
| C07 | ESP32 GPIO4 | I²C-2 SDA: RTC, Lichtsensor, EZO-EC, U13, U14 | Daten, 100 kHz | 3,3 V | GND | Stiftleiste, verlötet | 2 | R73 (4,7 kΩ) → `+3V3`. Zweiter Bus (E100, E108). GPIO4 hat beim Start nur einen kurzen Low-Puls, harmlos. Mit den Pull-ups der Module im ungünstigsten Fall ca. 1,2 kΩ, knapp 3 mA. **R73, R74 erst nach Messung einlöten:** alle Module gesteckt, stromlos, Widerstand SDA → `+3V3` messen. Unter ca. 2 kΩ bleiben R73 und R74 weg |
| C08 | ESP32 GPIO5 | I²C-2 SCL: RTC, Lichtsensor, EZO-EC, U13, U14 | Takt, 100 kHz | 3,3 V | GND | Stiftleiste, verlötet | 2 | R74 (4,7 kΩ) → `+3V3`, nach Messung wie C07 |

### Bauteile C

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| U4 | Controller | ESP32-S3-DevKitC-1 **N16R8, Nachbau** (vorerst, E118, kein Original lieferbar), gekauft mit Antennenbuchse, Antennenwahl per Lötbrücke | Modul | 1 | E118, Pinzuordnung wie E108. Keine Variante mit „V“. Prüfpunkte beim Auspacken oben in Baugruppe C |
| – | Buchsenleiste | 1 × 22, 2,54 mm (2×) | THT | 1 | ESP32 gesteckt, tauschbar |
| U5 | I/O-Erweiterung | MCP23017-E/SP | DIP-28 (schmal, 7,62 mm) im Sockel | 2 | E83 |
| – | IC-Sockel | 28-polig, schmal | DIP | 2 | |
| C8 | Abblockkondensator | 100 nF / 50 V, Keramik | radial | 2 | |
| R18, R19 | I²C-Pull-ups, erster Bus | 4,7 kΩ | 0,25 W | 2 | |
| R73, R74 | I²C-Pull-ups, zweiter Bus | 4,7 kΩ | 0,25 W | 2 | E108. Mitbestellen, erst nach Messung einlöten (C07) |

---

## D · Matrix

HUB75 über zwei Pegelwandler 74HCT245 (E38, [led_matrix](display_and_controls/led_matrix.md)): Sie erkennen die 3,3 V des ESP32 sicher als High und geben 5 V aus. Beide arbeiten fest in eine Richtung (A → B) und sind immer freigegeben. **Die Matrix ist noch nicht getestet:** Die Adressleitung E entfällt, HUB75-Pin 8 ist GND (E90). Von A–D braucht das Panel vermutlich drei (DIN, LCK, BK des Zeilentreibers). Welche, klärt die Prüfliste in [led_matrix](display_and_controls/led_matrix.md). Die benutzten kommen auf GPIO47, 48 und 2 (D07–D09), eine vierte nur als Notlösung auf GPIO38 (D10, E108). Am Breadboard lassen sie sich nach dem Test frei zuordnen.

**Sicherer Zustand (E90):** R20 zieht OE vor dem Pegelwandler auf High. Solange der ESP32 nicht aktiv treibt (Start, Absturz, Reset), bleibt die Matrix dunkel, und keine Zeile kann mit voller Last stehen bleiben ([led_matrix](display_and_controls/led_matrix.md)). Deshalb liegt OE auf einem normalen Pin (GPIO40) und nicht auf einem Strapping-Pin: GPIO45/46 brauchen beim Start Low und vertragen keinen Pull-up.

**HUB75-Pin 8 (E90):** Auf manchen Panels ist Pin 8 nicht E, sondern GND. Dann würde der Pegelwandler gegen Masse treiben. Deshalb war für E ein Jumper JP1 vorgesehen, der erst nach der Messung gesteckt wird. **Ergebnis (28.10.2026):** Pin 8 ist GND. Seit E108 entfallen die Leitung E und JP1 ganz, der Eingang U7 A5 liegt an GND (D11), Pin 8 wird wie Pin 4 und 16 mit GND verbunden (D15): ein weiterer Rückweg für den schnellen Takt. Bei einem anderen Panel, bei dem Pin 8 die Leitung E ist, läge E damit nur fest auf Low, kaputt geht nichts.

**Ausführung (E90):** Auf dem Breadboard ein **selbstgebauter Adapter**: der zweite Wannenstecker 2 × 8 auf einem Stück Lochraster, jede seiner Reihen über Drahtbrücken an eine eigene Stiftleiste 1 × 8, die beiden Stiftleisten so weit auseinander, dass sie beiderseits der Mittelrille stecken. Ein fertiger Adapter war am 30.10.2026 nirgends lieferbar (Verlauf oben). Für die Drahtbrücken reichen abgeschnittene Dupont-Kabel, 0,75 mm² ist dafür zu dick. Auf der Platine ein **Wannenstecker 2 × 8** (gerade, 2,54 mm, z. B. WSL 16G). Die Nase des Wannensteckers sorgt dafür, dass das Kabel nur richtig herum passt. Flachbandkabel 16-polig mit zwei Pfostenbuchsen, Pin 1 am Panel ist mit „MARK“ markiert. **Am Panel in den Stecker IN** (rechts, [led_matrix](display_and_controls/led_matrix.md)), nicht in OUT: Dort liegen Ausgänge des Panels, und die Pegelwandler würden gegen sie treiben (Schritt 4). Kabel möglichst kurz halten (unter ca. 50 cm).

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| D01 | ESP32 GPIO43 | U6 A1 (Pin 2) → B1 (Pin 18) → HUB75 Pin 1 | R1 (Rot, obere Hälfte) | 3,3 V → 5 V | GND | Stiftleiste, verlötet, Flachbandkabel | 1 | UART0-TX: zuckt beim Booten, harmlos bei OE aus |
| D02 | ESP32 GPIO0 | U6 A2 (3) → B2 (17) → HUB75 Pin 2 | G1 | 3,3 V → 5 V | GND | wie D01 | 1 | Strapping-Pin, Boot-Taster des Boards. Kein Pull-down an dieser Leitung |
| D03 | ESP32 GPIO45 | U6 A3 (4) → B3 (16) → HUB75 Pin 3 | B1 | 3,3 V → 5 V | GND | wie D01 | 1 | Strapping-Pin, muss beim Start Low sein: **kein Pull-up** |
| D04 | ESP32 GPIO3 | U6 A4 (5) → B4 (15) → HUB75 Pin 5 | R2 (untere Hälfte) | 3,3 V → 5 V | GND | wie D01 | 1 | Strapping-Pin |
| D05 | ESP32 GPIO46 | U6 A5 (6) → B5 (14) → HUB75 Pin 6 | G2 | 3,3 V → 5 V | GND | wie D01 | 1 | Strapping-Pin, kein Pull-up |
| D06 | ESP32 GPIO18 | U6 A6 (7) → B6 (13) → HUB75 Pin 7 | B2 | 3,3 V → 5 V | GND | wie D01 | 1 | High-Puls beim Einschalten, hier harmlos |
| D07 | ESP32 GPIO47 | U7 A1 (2) → B1 (18) → HUB75 Pin 9 | A | 3,3 V → 5 V | GND | wie D01 | 1 | E108. Ohne Puls beim Start |
| D08 | ESP32 GPIO48 | U7 A2 (3) → B2 (17) → HUB75 Pin 10 | B | 3,3 V → 5 V | GND | wie D01 | 1 | E108. Ohne Puls beim Start |
| D09 | ESP32 GPIO2 | U7 A3 (4) → B3 (16) → HUB75 Pin 11 | C | 3,3 V → 5 V | GND | wie D01 | 1 | E108. Kurzer Low-Puls beim Start, bei dunkler Matrix harmlos |
| D10 | ESP32 GPIO38 | U7 A4 (5) → B4 (15) → HUB75 Pin 12 | D | 3,3 V → 5 V | GND | wie D01 | Option | Nur falls der Matrix-Test vier Adressleitungen zeigt (E108). GPIO38 steuert auch die RGB-LED des Boards, sie blinkt dann zufällig bunt. Die LED mit schwarzem Klebeband abdecken, am Board nichts auftrennen (Nutzer, 29.10.2026). Ob D gebraucht wird, zeigt der Display-Test (Prio 1). Wird D nicht gebraucht: U7 A4 an GND wie A7 und A8 |
| D11 | U7 A5 (Pin 6) | GND | unbenutzter Eingang (früher E) | – | – | verlötet | 1 | E entfällt: HUB75-Pin 8 ist GND (E90). Ausgang B5 bleibt frei |
| D12 | ESP32 GPIO42 | U6 A7 (8) → B7 (12) → HUB75 Pin 13 | CLK (Takt) | 3,3 V → 5 V | GND | wie D01 | 1 | Schnellste Leitung. Bei Bildfehlern 33 Ω in Reihe am Ausgang ergänzen |
| D13 | ESP32 GPIO41 | U6 A8 (9) → B8 (11) → HUB75 Pin 14 | LAT (Übernahme) | 3,3 V → 5 V | GND | wie D01 | 1 | |
| D14 | ESP32 GPIO40 | U7 A6 (7) → B6 (13) → HUB75 Pin 15 | OE (Low = Matrix leuchtet) | 3,3 V → 5 V | GND | wie D01 | 1 | R20 (10 kΩ) von U7 Pin 7 nach `+3V3`: ohne Signal dunkel. **Bauhinweis:** Das DevKitC nur stromlos stecken oder ziehen. Fehlen die 3,3 V, während die 5 V anliegen, hält R20 OE nicht mehr hoch, und eine Zeile kann mit den zuletzt geladenen Daten statisch leuchten. Ebenso, wenn der 3,3-V-Regler des DevKitC ausfällt: R20 hängt dann an einer Leitung nahe 0 V und zieht OE sogar nach unten. Für Tiere und Pflanzen ungefährlich, das Panel kann bei längerem Leuchten Schaden nehmen (1/64-Scan). Bewusst akzeptiert (E116). **Bedienhinweis:** Steht eine Zeile hell und bewegt sich nichts, Gerät kurz vom Strom trennen, Gehäuse öffnen, X5 abziehen, Gerät wieder einstecken. So läuft die Umwälzpumpe weiter (E95), die Matrix bleibt bis zur Reparatur dunkel |
| D15 | HUB75 Pin 4, 8, 16 | GND | Masse der Signale | – | – | Flachbandkabel, Wannenstecker | 1 | Pin 8 ist am Panel GND (gemessen 28.10.2026) und wird seit dem Review von PR #20 auch auf der Platine an GND gelegt, auf dem Breadboard am Adapter ebenso |
| D16 | U7 A7, A8 (Pins 8, 9) | GND | unbenutzte Eingänge | – | – | verlötet | 1 | CMOS-Eingänge nie offen lassen. Die zugehörigen Ausgänge bleiben frei |
| D17 | `+5V` | U6, U7 VCC (Pin 20) | Versorgung Pegelwandler | 5 V | GND | verlötet | 1 | GND an Pin 10. C9, C10 (100 nF) je direkt an Pin 20/10 |
| D18 | `+5V` / GND | U6, U7 DIR (Pin 1) an `+5V`, OE̅ (Pin 19) an GND | Richtung A → B, immer an | 5 V | GND | verlötet | 1 | |
| D19 | `+5V`-Verteilung | F8 (2,5 A F) → X5 → Matrix POWER1 (VCC, GND) | Matrix, bis 2 A (Firmware deckelt auf 1 A) | 5 V | GND | JST-XH 2-polig (E99). Panel-Kabel: POWER1-Stecker am Panel, offene Adern am anderen Ende, dort ein vorgecrimptes XH-Kabel (AWG 22) angelötet, Schrumpfschlauch. Von X5 zur `+5V`-Verteilung Draht 0,75 mm². **Minus von X5 als eigener Draht 0,75 mm² direkt an U1 GND**, nicht über die Bahnen der Platine (E86, Schritt 4) | 1 | F8: Ein Kurzschluss im Kabel in der Brücke trennt nur die Matrix (E103). Direkt vom Buck, nicht über das DevKitC ([led_matrix](display_and_controls/led_matrix.md)). Gegenstecker POWER1 am Panel bestimmen, ein Stromkabel liegt meist bei |

### Bauteile D

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| U6, U7 | Pegelwandler | 74HCT245 (HCT, nicht HC) | DIP-20 im Sockel | 1 | E38 |
| – | IC-Sockel | 20-polig | DIP | 1 | |
| C9, C10 | Abblockkondensator | 100 nF / 50 V, Keramik | radial | 1 | |
| R20 | Pull-up OE | 10 kΩ | 0,25 W | 1 | |
| X4 | HUB75-Anschluss | Breadboard: selbstgebauter Adapter mit dem zweiten Wannenstecker. Platine: Wannenstecker 2 × 8, gerade, 2,54 mm (Würth 61201621621) | THT | 1 | E90 |
| W2 | Flachbandkabel | 16-polig, zwei Pfostenbuchsen 2 × 8 | – | 1 | Liegt dem Panel **nicht** bei (Nutzer, 30.10.2026), wird bestellt. Für den Einbau ggf. passend lang neu konfektionieren |
| X5 | Matrix-Strom | JST-XH Stiftleiste 2-polig, gerade, mit Gegenstecker | THT | 1 | E99. Kabel mit AWG 22 |

---

## E · Bedienung

**Encoder (E91, [encoder](display_and_controls/encoder.md)):** Werte wie in [encoder](display_and_controls/encoder.md), jetzt bestätigt. Pull-up 10 kΩ nahe am Kabeleingang, dann 10 kΩ in Reihe und 10 nF nach GND direkt am ESP32 (Zeitkonstante 0,1 ms). Auch auf dem Breadboard kommt gleich der E33 auf seinem Trägerplatinchen zum Einsatz (E117). Bestellt ist die Variante VT6C2 mit 32 Rasten bei 16 PPR (E120): gleiche Pins und gleiche Beschaltung, nur ist eine Raste ein halber Signalzyklus (Folgen für die Firmware). Nur als Notlösung, falls er nicht lieferbar ist, ein KY-040-Modul (+ an `+3V3`, nicht an 5 V, E05): Es hat eigene 10-kΩ-Pull-ups an CLK und DT, parallel zu R21/R22 ergibt das 5 kΩ, das schadet nicht.

**Piezo (E91, E85):** Q5 schaltet den Piezo gegen Masse. Weil ein Piezo elektrisch ein Kondensator ist, entlädt R30 ihn in jeder Pause, sonst bliebe er geladen und würde leise. R29 sitzt **in der Plus-Leitung zum Piezo** (Schritt 3 des Reviews): Er begrenzt den Ladestrom beim Einschalten und zugleich den Strom, wenn das Piezo-Kabel einen Kurzschluss nach GND hat, auf ca. 50 mA. Vorher saß er auf der Minus-Seite, und ein solcher Kurzschluss hätte den 5-V-Kreis über D1 lahmgelegt, wie vor E103 bei den anderen Abgängen. D1 sitzt immer im 5-V-Pfad. In der 5-V-Variante kostet er nur 0,3 V, für die 12-V-Option ist er dann schon da. Die **12-V-Option** schaltet über Q6 die 12 V **hinter F1** dazu (vor dem Hauptschalter, also auch bei offenem Hauptschalter laut). R31 und R29 zusammen begrenzen den Strom bei einem Kurzschluss im Piezo-Kabel auf ca. 60 mA, damit F1 und damit der ganze 5-V-Kreis nicht betroffen sind. Beide deshalb mit 0,6 W. Der bestellte Piezo PUI Audio AT-2440-TWT-R (E121) hat 21 nF ± 30 %: R29 lädt ihn in höchstens ca. 3 µs, R30 entlädt ihn in einer halben Periode bei 4 kHz (125 µs) zu über 98 %. Die Werte bleiben.

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| E01 | X6 GND | GND | Masse Encoder (C und ein S) | – | – | Stiftleiste 4-polig (GND, A, B, SW), Kabel zum Trägerplatinchen | 2 | |
| E02 | Encoder A | X6 → GPIO10 über R24 (10 kΩ) | Quadratur A, aktiv Low | 3,3 V | GND | Stiftleiste | 2 | R21 (10 kΩ) an X6 → `+3V3`, C11 (10 nF) an GPIO10 → GND. Auswertung über PCNT |
| E03 | Encoder B | X6 → GPIO11 über R25 (10 kΩ) | Quadratur B, aktiv Low | 3,3 V | GND | Stiftleiste | 2 | R22, C12 wie E02 |
| E04 | Encoder Taster | X6 → GPIO12 über R26 (10 kΩ) | Druck, aktiv Low | 3,3 V | GND | Stiftleiste | 2 | R23, C13 wie E02. Auslösen bei fallender Flanke (E59) |
| E05 | `+3V3` | KY-040 „+“ | nur Notlösung auf dem Breadboard | 3,3 V | GND | Breadboard | Option | Nur, falls statt des E33 ein KY-040 dient (E117). Der Elma E33 ist passiv und braucht keine Versorgung (E68) |
| E06 | `+5V` | D1 Anode, D1 Kathode → R29 (100 Ω) → LS1 Plus | Versorgung Piezo, Spitzen bis ca. 50 mA | 5 V | GND | verlötet, X24 Stiftleiste 2-polig zum Piezo | 2 | R29 in der Plus-Leitung, vor X24: begrenzt auch einen Kurzschluss im Piezo-Kabel |
| E07 | LS1 Minus | Q5 Kollektor | Piezo-Strom, Spitzen bis ca. 50 mA | 5 V | GND | verlötet, X24 | 2 | R30 (1 kΩ) direkt parallel zum Piezo (Plus–Minus), hinter R29 |
| E08 | ESP32 GPIO17 | Q5 Basis über R27 (4,7 kΩ) | PWM, Lautstärke über das Tastverhältnis | 3,3 V | GND | Stiftleiste | 2 | R28 (100 kΩ) Basis → GND. Q5 Emitter an GND |
| E09 | `+12V_F1` | R31 (100 Ω) → Q6 Emitter, Q6 Kollektor → R29 → LS1 Plus | 12-V-Stufe für Alarme | 12 V | GND | verlötet | Option | Q6 Kollektor an D1 Kathode, also vor R29. R33 (10 kΩ) Q6 Basis–Emitter: ohne Signal aus. D1 sperrt den Weg zurück in den 5-V-Kreis |
| E10 | Q7 Kollektor | R32 (10 kΩ) → Q6 Basis | Ansteuerung Q6 | 12 V | GND | verlötet | Option | Q7 Emitter an GND |
| E11 | MCP23017 GPA7 | Q7 Basis über R34 (10 kΩ) | 12-V-Stufe ein | 3,3 V | GND | verlötet | Option | R35 (100 kΩ) Basis → GND |

### Bauteile E

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| – | Encoder Notlösung | KY-040-Modul (EC11) | Modul | Option | Nicht bestellen, nur falls der E33 nicht lieferbar ist (E117, [encoder](display_and_controls/encoder.md)) |
| – | Encoder | Elma E33-VT6C2-M45T (32 Rasten, 16 PPR, 1,5 Ncm) auf Lochraster-Trägerplatinchen ca. 2 × 2 cm, Stiftleiste 4-polig gewinkelt | THT | 2 | E68, E120, auch auf dem Breadboard (E117) |
| X6 | Encoder-Anschluss | Stiftleiste 1 × 4, 2,54 mm | THT | 2 | |
| R21–R26 | Pull-ups, Reihenwiderstände | 10 kΩ | 0,25 W | 2 | |
| C11–C13 | Filter | 10 nF / 50 V, Keramik | radial | 2 | |
| LS1 | Piezo | PUI Audio AT-2440-TWT-R (passiv, Ø 24 mm, 4 kHz, 21 nF) | THT | 2 | E12, E121. Plus-Markierung am Gehäuse an R29 |
| X24 | Piezo-Anschluss | Stiftleiste 1 × 2 | THT | 2 | |
| Q5 | Piezo-Treiber | BC547 | TO-92 | 2 | E85 |
| R27 | Basiswiderstand | 4,7 kΩ | 0,25 W | 2 | |
| R28 | Basis-Pull-down | 100 kΩ | 0,25 W | 2 | |
| R29 | Lade- und Kurzschlussstrom | 100 Ω | 0,6 W | 2 | In der Plus-Leitung (Schritt 3, [15_review_protokoll](../docs/archiv/15_review_protokoll.md)) |
| R30 | Entladewiderstand | 1 kΩ | 0,25 W | 2 | |
| D1 | Schottky-Diode | 1N5819 | DO-41 | 2 | E85 |
| Q6 | 12-V-Schalter | BC557 | TO-92 | Option | E85, mitbestellen |
| Q7 | Ansteuerung Q6 | BC547 | TO-92 | Option | |
| R31 | Strombegrenzung 12 V | 100 Ω | 0,6 W | Option | |
| R32, R33, R34 | | 10 kΩ | 0,25 W | Option | |
| R35 | Basis-Pull-down | 100 kΩ | 0,25 W | Option | |

---

## F · Sensoren

Alle Sensoren außer den Füllstandssensoren laufen an `+3V3`, damit ihre Pegel zum ESP32 und MCP23017 passen (E83). Die Füllstandssensoren brauchen 5 V ([09](../docs/konzept/09_sensorik.md)).

**Füllstand (E92):** Der SEN0205 gibt im Wasser High (über 4,6 V), in Luft Low (unter 0,1 V), und kann 12 mA treiben. Statt eines Spannungsteilers sitzt eine Schottky-Diode zwischen Sensor und Eingang, der Eingang hat einen Pull-up auf 3,3 V. Sensor Low zieht den Eingang über die Diode auf ca. 0,3 V herunter (Schwelle 0,66 V), Sensor High sperrt die Diode, dann liefert der Pull-up 3,3 V. **Fällt das Kabel ab, liest das Gerät „nass“:** Die ATO pumpt dann nicht, und der Überfüllschutz löst aus. Mit einem Spannungsteiler wäre es umgekehrt gewesen: Ein abgefallener Arbeitssensor hätte „trocken“ gemeldet, und die Pumpe wäre gelaufen (V62).

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| F01 | ESP32 GPIO13 | X7 → Adapter DS18B20 Nr. 1 (D) | 1-Wire Bus 1 | 3,3 V | GND | Stiftleiste 3-polig (D, +, −), Gravity-Kabel | 4 | Pull-up 4,7 kΩ sitzt auf dem Adapter von KIT0021, deshalb Adapter an `+3V3` (nicht 5 V). Eigener Pin pro Fühler (E70) |
| F02 | ESP32 GPIO14 | X8 → Adapter DS18B20 Nr. 2 (D) | 1-Wire Bus 2 | 3,3 V | GND | wie F01 | 4 | Der Kühlkörperfühler (F09) hängt parallel an diesem Bus ([02](../docs/konzept/02_hardware.md)) |
| F03 | `+3V3`, GND | X7, X8 (+, −) | Versorgung Fühler | 3,3 V | GND | wie F01 | 4 | Je 47 Ω in der Versorgung (R69, R70): Ein nasses Fühlerkabel zieht dann höchstens ca. 70 mA statt den 3,3-V-Regler zu überlasten (E103) |
| F04 | `+3V3`, GND, SCL, SDA | X9 → RTC Adafruit 5188 (VIN, GND, SCL, SDA) | I²C, Adresse 0x68 | 3,3 V | GND | Buchsenleiste, Modul gesteckt | 2 | E119 (ändert E84). Am zweiten I²C-Bus (C07, C08, E108). CR1220 einsetzen. Übrige Pins des Moduls (32K, SQW, RST, BAT) offen. Pull-ups des Moduls hängen an VIN, also an 3,3 V (E83), Wert beim Messen für R73/R74 mit erfasst (C07). Reihenfolge der Pins am Teil ablesen, X9 entsprechend. STEMMA-QT-Buchsen bleiben frei. Die ON-LED des Moduls leuchtet, solange 3,3 V anliegen (im Gehäuse unsichtbar) |
| F05 | `+3V3`, GND, SCL, SDA | X10 → Kabel zur Brücke → Lichtsensor (VIN, GND, SCL, SDA) | I²C, Adresse 0x10 | 3,3 V | GND | Stiftleiste 4-polig (GND, `+3V3`, SDA, SCL wie X11), Kabel ca. 40 cm | 2 | E93: Adafruit VEML7700 (4162). Pin 3Vo offen. VIN über R72 (47 Ω, E103). Hinter der Gehäusewand, optisch von der Matrix getrennt ([02](../docs/konzept/02_hardware.md)). Längstes I²C-Kabel, deshalb am zweiten Bus (C07, C08, E100, E108): Ein Kurzschluss im Kabel legt den MCP23017 nicht lahm |
| F06 | `+3V3`, GND, SDA, SCL | X11 → EZO-EC auf isoliertem Carrier Board (VCC, GND, SDA/TX, SCL/RX) | I²C, Adresse 0x64 | 3,3 V | GND | Stiftleiste 4-polig (GND, `+3V3`, SDA, SCL wie X10) | 5 | E69. Am zweiten I²C-Bus (E108). Das EZO kommt im **UART-Modus** und muss einmal auf I²C umgestellt werden (Befehl oder Brücke beim Einschalten, Anleitung von Atlas). **Erst nach dem Umstellen an den Bus hängen:** Im UART-Modus sendet es auf der SDA-Leitung und stört den Bus. Sondenseite galvanisch getrennt |
| F07 | `+5V`, GND | X12 → Füllstand 1 (VCC, GND) | Versorgung, ca. 15–25 mA | 5 V | GND | Stiftleiste 3-polig (OUT, VCC, GND), Gravity-Kabel | 4 | Adapterplatine des SEN0205 nahe am Board, Sensorkabel 45 cm. VCC über R67 (47 Ω, 1 W): Kurzschluss im Sensorkabel höchstens ca. 0,1 A (E103). Der Sensor läuft laut Hersteller auch an 3,3 V, der Spannungsabfall stört nicht |
| F08 | `+5V`, GND | X13 → Füllstand 2 (VCC, GND) | wie F07 | 5 V | GND | wie F07 | 4 | VCC über R68 (47 Ω) |
| F09 | Kühlkörperfühler DS18B20 | Bus 2 (F02), parallel zu Nr. 2 | 1-Wire | 3,3 V | GND | an die Schraubklemmen des Adapters von F02 | 6 | Stufe 3. Bauform offen (TO-92 aufgeklebt oder Hülse) |
| F10 | X12 OUT | D2 (BAT85, Kathode zum Sensor) → MCP23017 GPB0 | Füllstand 1, High = nass | 5 V → 3,3 V | GND | Stiftleiste, verlötet | 4 | R36 (10 kΩ) GPB0 → `+3V3`. Kabelbruch = nass (sicher) |
| F11 | X13 OUT | D3 (BAT85) → MCP23017 GPB1 | Füllstand 2, High = nass | 5 V → 3,3 V | GND | wie F10 | 4 | R37 (10 kΩ) → `+3V3`. Kabelbruch = nass = Alarm |
| F12 | X14 S | MCP23017 GPB2 | Leck, High = nass | 3,3 V | GND | Stiftleiste 3-polig (S, +, −), Kabel zum Rucksackboden | 4 | Interner Pull-up des MCP an (E79): Kabelbruch = Leck-Alarm. Voraussetzung: Der Sensor zieht trocken kräftig nach GND. Ein Schaltplan des Moduls war nicht zu finden, deshalb am Teil messen ([open_questions](../project/open_questions.md)). **Kriterien an GPB2 mit eingeschaltetem Pull-up:** trocken unter 0,66 V, nass (auch mit einem einzelnen Tropfen) über 2,64 V. Laut Adafruit treibt ein „leicht vorgespannter Transistor“ den Ausgang, die Spannung schwankt mit der Wassermenge. Ist es ein Emitterfolger, liefert er an 3,3 V höchstens ca. 2,6 V, also genau an der Grenze (Schritt 4) |
| F13 | `+3V3`, GND | X14 (+, −) | Versorgung Leckagesensor | 3,3 V | GND | wie F12 | 4 | Über R71 (47 Ω, E103), der Sensor liegt an der nassesten Stelle. Fällt nur die Versorgung ab, bleibt er stumm (E79), Test mit nassem Finger |

### Bauteile F

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| – | Temperaturfühler (2×) | DFRobot KIT0021 (DS18B20 mit Adapter) | Kit | 4 | E70 |
| – | Kühlkörperfühler | DS18B20 | TO-92 oder Hülse | 6 | |
| X7, X8 | Fühler-Anschluss | Stiftleiste 1 × 3 | THT | 4 | |
| U8 | RTC | Adafruit DS3231 Precision RTC, STEMMA QT (5188), mit CR1220 | Modul | 2 | E119. Ersatz: Adafruit 3013 (gleicher Chip, gleiche Pins) |
| X9 | RTC-Steckplatz | Buchsenleiste passend zum Modul | THT | 2 | |
| U9 | Lichtsensor | Adafruit VEML7700 Lux Sensor (4162) | Modul | 2 | E93 |
| X10 | Lichtsensor-Anschluss | Stiftleiste 1 × 4 und 4-adriges Kabel ca. 40 cm | THT | 2 | |
| U10 | Leitwert | Atlas Mini Conductivity K 1.0 Kit | Kit | 5 | E69 |
| X11 | EZO-Anschluss | Stiftleiste 1 × 4 | THT | 5 | |
| – | Füllstandssensor (2×) | DFRobot SEN0205 | Kit | 4 | |
| X12, X13 | Füllstand-Anschluss | Stiftleiste 1 × 3 | THT | 4 | |
| D2, D3 | Schottky-Diode | BAT85 (Ersatz BAT43) | DO-35 | 4 | E92 |
| R36, R37 | Pull-up Füllstand | 10 kΩ | 0,25 W | 4 | |
| – | Leckagesensor | Adafruit Simple Water Detection Sensor (4965). Am Sensor sitzt laut Adafruit eine 3-polige Stiftleiste 2,54 mm (−, +, S), kein JST PH. Dazu ein Kabel Buchse–Buchse 3-polig (Schritt 4, beim Auspacken prüfen) | Modul | 4 | E79 |
| X14 | Leck-Anschluss | Stiftleiste 1 × 3 | THT | 4 | |
| R67, R68 | Strombegrenzung Füllstand | 47 Ω | 1 W, Metallschicht | 4 | E103. Hält einen Kurzschluss im Kabel auf Dauer aus (0,53 W) |
| R69, R70 | Strombegrenzung Temperaturfühler | 47 Ω | 0,6 W | 4 | E103. 0,6 W statt 0,25 W: Ein Kurzschluss setzt 0,23 W um |
| R71 | Strombegrenzung Leckagesensor | 47 Ω | 0,6 W | 4 | E103 |
| R72 | Strombegrenzung Lichtsensor | 47 Ω | 0,6 W | 2 | E103 |

---

## G · Lasten

Jede Last hinter dem Hauptschalter hat **zwei Schalter in Reihe**: Q1 und ihren eigenen (E6). Die Leitungen von den Sicherungen zu den Lasten haben den Querschnitt, der zur Sicherung passt ([02](../docs/konzept/02_hardware.md)): bis 5 A 0,5–0,75 mm², 10 A 1,5 mm².

**D4184-Module (E94):** Im Handel gibt es zwei Bauformen unter diesem Namen: eine mit zwei MOSFETs parallel, die direkt vom Eingang angesteuert werden (für 3,3–20 V Eingang, die im Konzept gemeinte), und eine mit Optokoppler, die die Gate-Spannung aus der Lastspannung erzeugt und erst ab ca. 6 V Lastspannung arbeitet. **Gemeint ist die erste.** Ob sie einen Pull-down am Gate hat, ließ sich vor der Bestellung nicht sicher klären. **Laut Produktfoto des bestellten Angebots** ([Bestellliste](order_list.md), Abschnitt 2, [15_review_protokoll](../docs/archiv/15_review_protokoll.md), „Funde aus der Bestellung“) sitzen auf dem Modul ein 10-kΩ-Widerstand (R1, Aufdruck 103, vermutlich der Pull-down am Gate) und eine Status-LED mit 1,2 kΩ (R2, Aufdruck 122, vermutlich am Eingang). Mit der LED zieht jeder Eingang bis ca. 2 mA (erlaubt am MCP23017: 25 mA), an M3 (ohne eigenen Pull-down, Pull-up R40, E95) liegen dann ca. 3,4–3,8 V an TRIG statt 5 V, über der 3-V-Grenze aus [open_questions](../project/open_questions.md). Am Teil messen ([open_questions](../project/open_questions.md): Widerstand TRIG–GND, Spannung an TRIG). Jedes Modul außer M3 bekommt trotzdem einen eigenen **10-kΩ-Pull-down direkt an seiner Eingangsklemme** (TRIG–GND). Er hält den Eingang auch dann auf Low, wenn das Steuerkabel abfällt. Hat das Modul schon einen, schadet der zweite nicht. Anschluss der Module: VIN+/VIN− an die Versorgung, OUT+/OUT− an die Last. **Steuerleitung einadrig (E122):** Nur TRIG (der Steuereingang, oft „PWM“ beschriftet) bekommt eine Ader vom MCP23017 bzw. ESP32. Die GND-Klemme des Steuereingangs trägt nur den Pull-down (bei M3 bleibt sie frei) und wird **nicht** mit der Signalmasse verbunden: GND des Eingangs und VIN− sind auf dem Modul verbunden, eine zweite Ader wäre ein zweiter Rückweg für den Laststrom (AA-02 in [15_review_protokoll](../docs/archiv/15_review_protokoll.md)). Das Signal bezieht sich über den Sternpunkt auf die Signalmasse. Für einen Test außerhalb des Geräts VIN− mit GND des ESP32 verbinden.

**Umwälzpumpe (E95):** Hier ist der sichere Zustand „an“ (E58). Ein Pull-up von 1 kΩ auf **5 V** hält den Eingang des D4184 hoch, Q8 zieht ihn zum Abschalten nach unten. Der MCP23017 steuert Q8: High = Pumpe aus. Ohne Signal (Start, Reset des MCP, abgefallenes Steuerkabel, **ausgefallener 3,3-V-Regler**) läuft die Pumpe, solange 5 V da sind. Mit dem bisherigen Pull-up auf 3,3 V wäre sie bei einem Ausfall des 3,3-V-Reglers stehen geblieben (V63). Die 5 V liefern außerdem genug Gate-Spannung, auch wenn das Modul einen eigenen Pull-down hat. Kein zusätzlicher Pull-down an diesem Modul.

**Dosierpumpen high-side (E96):** Die DFR0523 haben eine Signalleitung zum ESP32 und Masse am selben Stecker. Ein D4184 auf der Masse-Seite hätte ihre Masse abgetrennt, dann sucht sich der Strom den Weg über die Servo-Leitung in den ESP32 (dasselbe Problem wie beim Hauptschalter, [watchdog_main_switch](watchdog_main_switch.md), V64). Deshalb schaltet jede Pumpe ein P-Kanal-MOSFET in der Plus-Leitung, derselbe Typ wie der Hauptschalter. Masse bleibt immer verbunden. Q10 bzw. Q12 zieht das Gate über 1 kΩ nach unten, das Gate liegt dann bei ca. −5,5 V (Datenblatt-Wert gilt ab −4,5 V). Ohne Signal hält R43 bzw. R49 das Gate auf Source: aus. Die Servo-Leitung hat 1 kΩ in Reihe (begrenzt den Strom, falls sie bei ausgeschalteter Pumpe High ist) und 10 kΩ nach GND. **Ein Schalter pro Pumpe**, nicht ein gemeinsamer über den EN-Eingang des Pumpen-Buck: Sonst liefe eine defekte Dünger-Pumpe bei jedem Nachfüllen mit (V67). EN von U12 bleibt offen, der Wandler läuft, solange der Hauptschalter an ist.

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| G01 | F6 Ausgang | M1 VIN+ | `+12V_F6`, ca. 0,45 A | 12 V | GND | Draht 0,5 mm², Schraubklemme des Moduls | 2 | |
| G02 | M1 OUT+ | X15 Mitte (Plus) | CO2-Ventil Plus, ca. 0,45 A | 12 V | GND | Draht 0,5 mm² | 2 | Mitte = Plus wie am Original-Netzteil (Polarität beim Auspacken messen, [10](../docs/konzept/10_aktorik.md)) |
| G03 | MCP23017 GPA0 | M1 TRIG | CO2 auf, High = auf | 3,3 V | GND | Stiftleiste, **eine Ader** zum Modul (E122) | 2 | R38 (10 kΩ) TRIG–GND an der Modulklemme. Sicherer Zustand: zu |
| G04 | X15 Hülse (Minus) | M1 OUT− | `CO2−`, geschaltet, ca. 0,45 A | 12 V | geschaltet | Draht 0,5 mm² | 2 | X15 aus Kunststoff, Hülse nirgends an GND. Beschriftung „CO2“ (E80) |
| G05 | M1 VIN− | Leistungsmasse | Rückleiter, ca. 0,45 A | – | – | Draht 0,5 mm² | 2 | |
| G06 | D4 Kathode an X15 Mitte, Anode an X15 Hülse | | Freilauf | 12 V | – | direkt an die Buchse gelötet | 2 | 1N4007, Kathode an Plus (E84) |
| G07 | F4 Ausgang → U13 VIN+, U13 VIN− | M2 VIN+ | `+12V_F4`, bis 2,2 A | 12 V | GND | Draht 0,75 mm², Schraubklemmen des Moduls | 3 | U13 misst den Strom des Neblers (E109) |
| G08 | M2 OUT+ | U11 VIN | Boost-Eingang, bis 2,2 A | 12 V | `NEB_GND` | Draht 0,75 mm² | 3 | Geschaltet wird der Eingang, ENABLE bleibt offen (E73) |
| G09 | MCP23017 GPA1 | M2 TRIG | Nebler an, High = an | 3,3 V | GND | Stiftleiste, eine Ader (E122) | 3 | R39 (10 kΩ) TRIG–GND an der Modulklemme. Hinter dem Hauptschalter (E46) |
| G10 | U11 GND | M2 OUT− | `NEB_GND`, geschaltet, bis 2,2 A | 12 V | geschaltet | Draht 0,75 mm² | 3 | Ein- und Ausgangsmasse des Boost sind dieselbe: Der ganze Boost und der Mistflow hängen an der geschalteten Masse. Boost isoliert montieren |
| G11 | M2 VIN− | Leistungsmasse | Rückleiter, bis 2,2 A | – | – | Draht 0,75 mm² | 3 | |
| G12 | U11 VOUT | X16 Mitte (Plus) | `+24V_NEB`, bis 1 A | 24 V | `NEB_GND` | Draht 0,5 mm² | 3 | Mistflow Mitte Plus ([12](../docs/konzept/12_bestand_dooa.md)) |
| G13 | X16 Hülse | U11 GND | `NEB_GND`, bis 1 A | – | geschaltet | Draht 0,5 mm² | 3 | X16 aus Kunststoff. Beschriftung „NEBEL 24 V“ (E80) |
| G14 | `+5V` | F7 (1 A F) → U14 VIN+, U14 VIN− → M3 VIN+ | Umwälzpumpe, bis 0,6 A | 5 V | GND | Draht 0,5 mm², Schraubklemmen des Moduls | 3 | U14 misst den Strom der Pumpe (E109). Vor dem Hauptschalter (E58). F7: Ein Kurzschluss im Pumpenkabel (im Wasser) trennt nur die Pumpe. Vielleicht startet das Gerät dabei einmal neu, danach laufen ESP32 und Alarm ohne die Pumpe weiter (E103). **Am Breadboard prüfen:** Pumpe mit eingesetzter F7 ca. 50-mal ein- und ausschalten. Den Anlaufstrom der Umwälzpumpe ([12](../docs/konzept/12_bestand_dooa.md)) kennt niemand, und wiederholte Stromstöße können eine flinke Sicherung mit der Zeit auslösen lassen (Schritt 4). U14 würde das melden |
| G15 | MCP23017 GPA2 | Q8 Basis über R41 (10 kΩ) | Pumpe **aus**, High = aus | 3,3 V | GND | Stiftleiste | 3 | R42 (100 kΩ) Basis → GND: ohne Signal läuft die Pumpe. Q8 Emitter an GND |
| G16 | Q8 Kollektor | M3 TRIG | Gate-Steuerung | 5 V | GND | eine Ader zum Modul (E122) | 3 | R40 (1 kΩ) TRIG → `+5V` an der Modulklemme. **Kein** Pull-down an diesem Modul |
| G17 | M3 OUT+ | X17 Plus | Pumpe Plus, bis 0,6 A | 5 V | GND | Draht 0,5 mm² | 3 | |
| G18 | X17 Minus | M3 OUT− | `UWP−`, geschaltet, bis 0,6 A | 5 V | geschaltet | Draht 0,5 mm² | 3 | E95: USB-Stecker der Pumpe abschneiden, Kabel durch die Kabelverschraubung, dann JST-XH-Stecker anlöten (vorgecrimptes Kabel, E99). Polarität vorher messen und markieren. Der Kunststoffstecker kann den Schalter nicht überbrücken, ein Metallgehäuse hätte es gekonnt |
| G19 | M3 VIN− | GND am 5-V-Buck | Rückleiter, bis 0,6 A | – | – | Draht 0,5 mm² | 3 | |
| G20 | F5 Ausgang | U12 VIN; U12 GND an Leistungsmasse; U12 VOUT an `+6V_P` | Pumpen-Buck, 12-V-seitig bis 2 A | 12 V → 6 V | GND | Draht 0,75 mm², beide VOUT-Pins | 4 | C14 (1000 µF / 16 V) an `+6V_P` gegen Einbrüche beim Anlauf ([10](../docs/konzept/10_aktorik.md)). Masse fest verbunden |
| G21 | MCP23017 GPB4 | Q10 Basis über R45 (10 kΩ) | ATO-Pumpe Strom an, High = an | 3,3 V | GND | verlötet | 4 | E108 (vorher GPIO4). R46 (100 kΩ) Basis → GND: nach einem Reset des MCP23017 aus. Q10 Emitter an GND |
| G22 | Q10 Kollektor | R44 (1 kΩ) → Q9 Gate | Gate-Steuerung | 6 V | `+6V_P` | verlötet | 4 | R43 (10 kΩ) Q9 Gate–Source: ohne Signal aus |
| G23 | ESP32 GPIO6 | R47 (1 kΩ) → X18 Pin D | Servo-Signal ATO | 3,3 V | GND | Stiftleiste 3-polig (D, +, −), Adapterkabel der Pumpe | 4 | R48 (100 kΩ) X18-D → GND. 100 statt 10 kΩ: Mit R47 zusammen kommen so 3,27 V statt 3,0 V an. Erkennt die Pumpe 3,3 V sicher? Prüfen ([open_questions](../project/open_questions.md)) |
| G24 | `+6V_P` | Q9 Source (Pin 3) | Versorgung ATO-Pumpe, bis 1,8 A (Spitze 2,5 A) | 6 V | GND | Draht 0,5 mm² | 4 | |
| G25 | Q9 Drain (Pin 2) | X18 Pin + | ATO-Pumpe, bis 1,8 A (Spitze 2,5 A) | 6 V | GND | Draht 0,5 mm² | 4 | Fahne von Q9 liegt an Drain, nichts berühren lassen |
| G26 | X18 Pin − | U12 GND (Leistungsmasse) | Masse der Pumpe, **fest**, Rückstrom bis 1,8 A (Anlauf 2,5 A) | – | – | Draht 0,75 mm² vom Lötpunkt der Stiftleiste X18 direkt an U12 GND | 4 | Nicht über die Signalmasse der Platine: Der Motorstrom ist getaktet und würde I²C und Fühler stören (E86, Schritt 4). Die Servo-Leitung bezieht sich auf dieselbe Masse |
| G27 | MCP23017 GPB5 | Q12 Basis über R51 (10 kΩ) | Dünger-Pumpe Strom an, High = an | 3,3 V | GND | verlötet | 4 | E108 (vorher GPIO5). R52 (100 kΩ) Basis → GND |
| G28 | Q12 Kollektor | R50 (1 kΩ) → Q11 Gate | Gate-Steuerung | 6 V | `+6V_P` | verlötet | 4 | R49 (10 kΩ) Q11 Gate–Source |
| G29 | ESP32 GPIO7 | R53 (1 kΩ) → X19 Pin D | Servo-Signal Dünger | 3,3 V | GND | wie G23 | 4 | R54 (100 kΩ) X19-D → GND |
| G30 | `+6V_P` | Q11 Source | Versorgung Dünger-Pumpe, bis 1,8 A | 6 V | GND | Draht 0,5 mm² | 4 | |
| G31 | Q11 Drain | X19 Pin + | Dünger-Pumpe, bis 1,8 A | 6 V | GND | Draht 0,5 mm² | 4 | |
| G32 | X19 Pin − | U12 GND (Leistungsmasse) | Masse, fest, Rückstrom bis 1,8 A | – | – | wie G26 | 4 | wie G26 |
| G33 | ESP32 GPIO21 | M4 TRIG | Heizer an, High = an | 3,3 V | GND | Stiftleiste, eine Ader (E122) | 6 | R55 (10 kΩ) TRIG–GND an der Modulklemme. Ein Gate für beide Heizer (E97) |
| G34 | F3 Ausgang → M4 VIN+, M4 OUT+ | X20 Mitte, X21 Mitte | Heizer Plus, zusammen bis 3,3 A | 12 V | GND | Draht 0,75 mm² | 6 | Stufe 2 |
| G35 | X20 Hülse, X21 Hülse | M4 OUT− | `HEIZ−`, geschaltet, zusammen bis 3,3 A | 12 V | geschaltet | Draht 0,75 mm² | 6 | X20, X21 aus Kunststoff, Maß passend zum Stecker des Nissō (noch offen, [heating](actuators/heating.md)). Beschriftung „HEIZER“ (E80) |
| G36 | M4 VIN− | Leistungsmasse | Rückleiter, bis 3,3 A | – | – | Draht 0,75 mm² | 6 | |
| G37 | MCP23017 GPA3 | M5 TRIG (Stufe 3), später M6 RPWM (Stufe 4) | Peltier kühlen, High = an | 3,3 V | GND | Stiftleiste, eine Ader zu M5 (E122) | 6 | R56 (10 kΩ) an M5, in Stufe 4 R57 (10 kΩ) an M6. Ob 3,3 V am Gate für 6,5 A reichen, ist offen ([open_questions](../project/open_questions.md)) |
| G38 | F2 Ausgang → M5 VIN+, M5 OUT+ | X22 Plus → Peltier | `+12V_F2`, 6,5 A | 12 V | GND | Draht 1,5 mm², Schraubklemme 2-polig 5,08 mm | 6 | Stufe 3. Ein Thermoschalter des Originals bleibt in Reihe ([10](../docs/konzept/10_aktorik.md)) |
| G39 | MCP23017 GPA4 | M6 LPWM | Peltier heizen (Stufe 4) | 3,3 V | GND | Stiftleiste, Kabel | 6 | R58 (10 kΩ) an M6 → GND |
| G40 | MCP23017 GPA5 | M6 R_EN und L_EN (gebrückt) | H-Brücke freigeben (Stufe 4) | 3,3 V | GND | Stiftleiste, Kabel | 6 | R59 (10 kΩ) an M6 → GND. M6 braucht 5-V-Signale, Anpassung offen (E83, [open_questions](../project/open_questions.md)) |
| G41 | ESP32 GPIO1 | Q13 Basis über R60 (10 kΩ); Q13 Kollektor → X23 Pin 4 | Lüfter-PWM, 25 kHz, **invertiert** | 3,3 V | GND | Stiftleiste, Lüfterstecker | 6 | E98. R61 (100 kΩ) Basis → GND. Der Lüfter zieht Pin 4 intern auf 3,3 oder 5 V, Q13 zieht ihn nur nach unten (offener Kollektor) |
| G42 | X23 Pin 3 | ESP32 GPIO39 | Tacho, 2 Pulse pro Umdrehung | 3,3 V | GND | Lüfterstecker | 6 | R62 (4,7 kΩ) → `+3V3`, C15 (100 nF) → GND. Offener Kollektor im Lüfter, höchstens 5 mA |
| G43 | X22 Minus | M5 OUT− | `PELT−`, geschaltet, 6,5 A | 12 V | geschaltet | Draht 1,5 mm² | 6 | Stufe 3 |
| G44 | M5 VIN− | Leistungsmasse | Rückleiter, 6,5 A | – | – | Draht 1,5 mm² | 6 | |
| G45 | `+12V_F2`, Leistungsmasse | M6 B+, B−; M6 M+/M− → X22 | H-Brücke ersetzt M5 (Stufe 4), 6,5 A | 12 V | GND | Draht 1,5 mm², Schraubklemmen | 6 | Peltier dann zwischen M+ und M−, kein geschalteter Minuspol mehr. R_IS, L_IS offen |
| G46 | `+5V`, GND | M6 VCC, GND | Logik der H-Brücke | 5 V | GND | Stiftleiste | 6 | Stufe 4 |
| G47 | `+12V_F2`, Leistungsmasse | X23 Pin 2 (+12 V), Pin 1 (GND) | Lüfter, ca. 0,15 A | 12 V | GND | Draht 0,5 mm², Lüfterstecker 4-polig | 6 | E98: **Masse fest an GND, nie an `PELT−`**: Sonst flösse der Strom des Lüfters bei ausgeschaltetem Peltier über PWM- und Tacho-Leitung in den ESP32. Läuft bei 0 % PWM nicht ([Noctua](https://www.noctua.at/en/support/faqs/microcontroller-guide-pwm-setup-and-rpm-monitoring)) |
| G48 | `CO2−` (X15 Hülse) | R65 (27 kΩ) → MCP23017 GPA6 | Rückmeldung CO2-Schalter: High = Ventil stromlos | 12 V → 3,3 V | GND | verlötet | 2 | E102. R66 (10 kΩ) GPA6 → GND, C17 (100 nF) GPA6 → GND. Bei eingeschaltetem Hauptschalter: Ventil zu → High, Ventil auf → Low. Low, obwohl zu sein soll: M1 durchlegiert, Ventilkabel ab oder Spule unterbrochen, F6 ausgelöst. Die Firmware kann die drei Fälle nicht unterscheiden → Alarm, Hauptschalter aus (in der CO2-Zeit erst zu deren Ende, E110). Die Prüfung läuft immer, auch bei ausgeschalteter CO2-Funktion (E102). Bei ausgeschaltetem Hauptschalter immer Low. Der Teiler verbindet `CO2−` über 37 kΩ mit GND, das sind 0,3 mA, das Ventil bleibt zu |
| G49 | `+3V3`, GND | U13 VCC, GND; U14 VCC, GND | Versorgung Strommesser | 3,3 V | GND | Stiftleiste | 3 | E109. SDA und SCL am zweiten I²C-Bus (C07, C08). U13 Adresse 0x40, U14 0x41 (Lötbrücke A0). Kein 47 Ω nötig, beide Module sitzen im Gehäuse |

### Bauteile G

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| M1 | Schalter CO2 | D4184-Modul (zwei MOSFETs, ohne Optokoppler) | Modul | 2 | E94 |
| M2 | Schalter Nebler | D4184-Modul | Modul | 3 | |
| M3 | Schalter Umwälzpumpe | D4184-Modul | Modul | 3 | E95 |
| M4 | Schalter Heizer | D4184-Modul | Modul | 6 | E97 |
| M5 | Schalter Peltier (Stufe 3) | D4184-Modul | Modul | 6 | E97 |
| M6 | H-Brücke (Stufe 4) | BTS7960-Modul | Modul | 6 | ersetzt M5 |
| R38, R39, R55, R56 | Pull-down an der Modulklemme | 10 kΩ | 0,25 W | 2, 3, 6, 6 | E94 |
| R57, R58, R59 | Pull-down H-Brücke | 10 kΩ | 0,25 W | 6 | |
| R40 | Pull-up Umwälzpumpe | 1 kΩ | 0,25 W | 3 | E95 |
| Q8 | Abschalter Umwälzpumpe | BC547 | TO-92 | 3 | |
| R41 | Basiswiderstand | 10 kΩ | 0,25 W | 3 | |
| R42 | Basis-Pull-down | 100 kΩ | 0,25 W | 3 | |
| D4 | Freilaufdiode | 1N4007 | DO-41 | 2 | E84 |
| X15, X16 | Ausgangsbuchse CO2, Nebler | Einbaubuchse Hohlstecker 5,5 × 2,1 mm, Kunststoff: Switchcraft 721A | Gehäusewand | 2, 3 | E80 |
| X20, X21 | Ausgangsbuchse Heizer | Einbaubuchse Hohlstecker, Kunststoff, Maß nach dem Nissō | Gehäusewand | 6 | |
| U11 | Boost 12 → 24 V | Pololu U3V50F24 | Modul | 3 | E73 |
| X17 | Umwälzpumpe | JST-XH Stiftleiste 2-polig, gerade, mit Gegenstecker | THT | 3 | E95, E99 |
| U12 | Buck 12 → 6 V | Pololu D36V50F6 | Modul | 4 | |
| C14 | Elko Pumpen | 1000 µF / 16 V, 105 °C | radial | 4 | |
| Q9, Q11 | Pumpenschalter | Vishay SUP53P06-20-E3 (25 mΩ bei −4,5 V) | TO-220 | 4 | E96, E112, gleicher Typ wie Q1. Bei 1,8 A wenige mW |
| Q10, Q12 | Ansteuerung | BC547 | TO-92 | 4 | |
| R43, R49 | Gate–Source | 10 kΩ | 0,25 W | 4 | |
| R44, R50 | Gate-Widerstand | 1 kΩ | 0,25 W | 4 | |
| R45, R51 | Basiswiderstand | 10 kΩ | 0,25 W | 4 | |
| R46, R52 | Basis-Pull-down | 100 kΩ | 0,25 W | 4 | |
| R47, R53 | Reihenwiderstand Servo | 1 kΩ | 0,25 W | 4 | |
| R48, R54 | Pull-down Servo | 100 kΩ | 0,25 W | 4 | Schritt 3 des Reviews, vorher 10 kΩ |
| X18, X19 | Pumpenanschluss | Stiftleiste 1 × 3 | THT | 4 | für das mitgelieferte Adapterkabel |
| X22 | Peltier | Schraubklemme 2-polig, 5,08 mm | THT | 6 | 1,5 mm² |
| X23 | Lüfter | Lüfter-Stiftleiste 4-polig mit Führung (PC-Standard, 2,54 mm) | THT | 6 | E98 |
| Q13 | Lüfter-PWM | BC547 | TO-92 | 6 | |
| R60 | Basiswiderstand | 10 kΩ | 0,25 W | 6 | |
| R61 | Basis-Pull-down | 100 kΩ | 0,25 W | 6 | |
| R62 | Pull-up Tacho | 4,7 kΩ | 0,25 W | 6 | |
| C15 | Filter Tacho | 100 nF / 50 V, Keramik | radial | 6 | |
| R65 | Teiler CO2-Rückmeldung, oben | 27 kΩ | 0,25 W | 2 | E102 |
| R66 | Teiler CO2-Rückmeldung, unten | 10 kΩ | 0,25 W | 2 | |
| C17 | Filter CO2-Rückmeldung | 100 nF / 50 V, Keramik | radial | 2 | |
| U13, U14 | Strommesser Nebler, Umwälzpumpe | Adafruit INA219 (904), Shunt 0,1 Ω, bis 3,2 A und 26 V, I²C | Modul | 3 | E109, E115 (Überstrom am Nebler schaltet ab, schützt den Shunt). In der Plus-Leitung hinter F4 bzw. F7. U14 mit Adresse 0x41 (Lötbrücke A0 schließen). **Stiftleiste (E123):** VIN+ und VIN− liegen auch auf der Stiftleiste, direkt neben SDA (Reihenfolge laut Adafruit VCC, GND, SCL, SDA, VIN−, VIN+, am Teil prüfen). Beim Einlöten auf Lötbrücken achten, vor dem ersten Einschalten Durchgang VIN+/VIN− gegen SDA, SCL und VCC messen. Laststrom nur über die Schraubklemme |

---

## Stecker (E99)

Erst mit den mitgelieferten Kabeln aufbauen und testen (Dupont-Buchsen auf Stiftleisten), danach die Kabel, die dauerhaft von der Platine abgehen, auf **JST-XH** umrüsten. An gekauften Teilen wird nichts abgeschnitten: Teile mit eigener Buchse bekommen ein eigenes Kabel, das Original bleibt. Die Umrüstung steht als Aufgabe in [open_questions](../project/open_questions.md).

| Anschluss | Pole | Zu | Erstaufbau | Endausbau |
|---|---|---|---|---|
| X5 | 2 | Matrix-Strom | JST-XH | JST-XH (Kabel AWG 22) |
| X17 | 2 | Umwälzpumpe | JST-XH | JST-XH |
| X24 | 2 | Piezo | Stiftleiste | JST-XH |
| X7, X8 | 3 | Temperaturfühler (Adapter KIT0021) | Gravity-Kabel auf Stiftleiste | eigenes Kabel PH2.0 → XH |
| X12, X13 | 3 | Füllstand (Adapter SEN0205) | Gravity-Kabel auf Stiftleiste | eigenes Kabel PH2.0 → XH |
| X18, X19 | 3 | Dosierpumpen DFR0523 | Gravity-Kabel auf Stiftleiste | eigenes Kabel PH2.0 → XH |
| X14 | 3 | Leckagesensor Adafruit 4965 | Kabel Buchse–Buchse (Dupont) auf beide Stiftleisten | eigenes Kabel: Dupont-Buchse am Sensor, XH an der Platine |
| X6 | 4 | Encoder (Trägerplatinchen) | Stiftleiste | JST-XH, auch am Trägerplatinchen |
| X10 | 4 | Lichtsensor | Stiftleiste | JST-XH |
| X11 | 4 | EZO-EC | Stiftleiste | JST-XH, falls das Carrier Board über ein Kabel angebunden ist |

**Belegung, damit ein vertauschter Stecker nichts kaputt macht** (Schritt 3 des Reviews): Im Erstaufbau stecken lose Dupont-Buchsen, die man verdreht oder am falschen Anschluss aufstecken kann.

- **3-polig:** immer Signal, Plus, Minus wie bei den Gravity-Kabeln, also Plus in der Mitte. Verdreht aufgesteckt liegen dann nur Signal und GND vertauscht, nie die Versorgung an GND.
- **4-polig:** GND an Pin 1. X10 und X11 gleich belegt (GND, `+3V3`, SDA, SCL): Beide hängen am zweiten I²C-Bus, ein Vertauschen schadet nicht.
- **2-polig JST-XH (X5, X17, X24):** XH lässt sich nicht verpolen, die drei Anschlüsse aber untereinander verwechseln. Auf der Platine beschriften. Das Pumpenkabel (X17) kommt durch die Kabelverschraubung und wird getrennt von den anderen Kabeln geführt.

Für die Bestellliste: XH-Stiftleisten und vorgecrimpte XH-Kabel (2-, 3- und 4-polig, möglichst schwarz), dazu vorgecrimpte PH2.0-Kabel 3-polig für die DFRobot-Teile. Der Adafruit 4965 hat eine Stiftleiste, dort für den Endausbau eine 3-polige Dupont-Buchse (Schritt 4). XH (2,50 mm) passt bis 4 Pole ohne Weiteres ins 2,54-mm-Lochraster. Nicht betroffen: Leistung über Schraubklemmen (E49), Hohlstecker am Gehäuse (E80), Netzteil (E81), HUB75 (E90), Lüfter (E98) und Module, die direkt auf der Platine stecken.

## Strombudget

Die Ströme der Zweige und die Szenarien stehen in [02](../docs/konzept/02_hardware.md) (Abschnitt „Strombedarf“). Kurz: im ungünstigsten Fall ca. 12,7 A am Netzteil (15 A), davon höchstens ca. 11,2 A durch den Hauptschalter.

## Folgen für die Firmware

Was die Schaltung von der Firmware verlangt. Die Regeln aus [03](../docs/konzept/03_firmware_und_betrieb.md) gelten zusätzlich.

- **MCP23017 nach jedem Start neu setzen.** Ein Software-Neustart des ESP32 (Absturz, Update) setzt den MCP23017 nicht zurück (C06), seine Ausgänge stehen dann noch auf dem alten Wert. Deshalb beim Start zuerst die Ausgangswerte schreiben (alle Lasten aus, Umwälzpumpe an), dann die Richtungen. Ausgänge: GPA0–GPA5, GPA7, GPB4, GPB5, GPB7, Startwert Low (GPA2 Low = Umwälzpumpe an). INTA wird nicht benutzt (C05), IOCON bleibt auf dem Grundwert. Interner Pull-up an GPB2 (Leck), außerdem an GPB0 und GPB1, solange die Füllstandssensoren mit R36/R37 noch nicht aufgebaut sind (Prio 4): Dann lesen sie „nass“, und die ATO pumpt nicht. **Kein interner Pull-up an GPB3** (B09), GPB6 (B20) und GPA6 (G48), dort sitzen Teiler oder Pull-downs.
- **Fehlende Hardware abschalten:** Funktionen, deren Teile noch nicht aufgebaut sind (z. B. Leck und Füllstand vor Prio 4), in der Konfiguration ausschalten. Sonst meldet der Pull-up dauernd „nass“ bzw. ein Leck.
- **Umgekehrte Logik:** GPA2 High = Umwälzpumpe **aus** (G15). Lüfter-PWM invertiert ausgeben, 25 kHz (G41).
- **Dosierpumpen:** Servo-Signal nur senden, solange der Pumpenschalter an ist (GPB4 bzw. GPB5 High, E108), und nur im Vorwärts- und Stoppbereich (≤ 1600 µs, [03](../docs/konzept/03_firmware_und_betrieb.md)).
- **Reihenfolge (E114):** Lebenszeichen an den Watchdog (GPIO16) und Update über WLAN mit Rollback (E111) gehören zu den ersten Funktionen der Firmware. Bis dahin wird über USB geflasht, und dafür muss der ATtiny jedes Mal aus dem Sockel. Danach laufen Updates nur noch über WLAN, das Gehäuse bleibt zu. Nach **jedem** Neustart, nicht nur nach einem Update, muss die Firmware innerhalb von ca. 3 s wieder Lebenszeichen schicken (E111), sonst zählt der Neustart für die Sperre (E45). Regelschleife und Lebenszeichen deshalb vor WLAN und Matter starten.
- **Konsole über USB:** GPIO43 ist Matrix R1. Die Ausgabe der Firmware läuft über das native USB (in ESP-IDF „USB Serial/JTAG“), nicht über UART0. Nur der Bootloader schreibt beim Start noch kurz auf GPIO43, das ist harmlos.
- **Encoder (E120):** 32 Rasten bei 16 PPR, eine Raste ist ein halber Signalzyklus: Ein Bedienschritt sind **2 gezählte Flanken**, nicht 4 wie in [encoder](display_and_controls/encoder.md) (gilt dort für die VT652). In Ruhe stehen A und B abwechselnd beide offen und beide geschlossen.
- **Matrix:** OE erst freigeben, wenn der DMA-Strom läuft. Helligkeitssumme auf ca. 1 A deckeln ([led_matrix](display_and_controls/led_matrix.md)).
- **Hauptschalter:** Q1 braucht nach der Freigabe ca. 3 ms bis „an“ und nach dem Wegnehmen ca. 45 ms bis „aus“ (B, E87). Lasten nach der Freigabe erst einschalten, wenn Q1 an ist.
- **Selbsttest des Hauptschalters** bei jedem Start (von Hand auslösbar im Bauteiltest), in fünf Schritten über die Rückmeldung an GPB6 ([Ausfallanalyse](failure_analysis.md), MA3, E101). Schlägt ein Schritt fehl: Alarm, **der Betrieb läuft weiter** (E110). Eine fehlende Schutzschicht ist noch keine Gefahr, gesperrte Lasten wären es (Nebler, Heizer). Geht der Hauptschalter gar nicht an, laufen die Lasten ohnehin nicht.
- **I²C-Fehler am MCP23017** ([Ausfallanalyse](failure_analysis.md), MA1): Lesefehler einmal sofort wiederholen. Bestätigt er sich: Hauptschalter aus, ATO und Dünger sperren, Alarm. Dann Bus freimachen (neun Takte auf SCL) und neu initialisieren. Gelingt das nicht, oder fällt der Bus öfter als dreimal pro Stunde aus: Grund im Flash vermerken und absichtlich keine Lebenszeichen mehr senden, damit der Watchdog ESP32 und MCP23017 zurücksetzt (nach ca. 30 s, E111). Bleibt der Bus danach tot: Hauptschalter bleibt aus, Alarm, kein Notbetrieb (V68, E104). Lebenszeichen nur aus einem Durchlauf, der seine Pflichtlesungen geschafft hat.
- **Ausgänge des MCP23017 zurücklesen** (MA6): bei jedem Durchlauf den Pinzustand (Register GPIO) mit dem Sollwert (OLAT) vergleichen und die Konfiguration (IODIR, IOCON) prüfen. Abweichung: Hauptschalter aus, Alarm, MCP neu setzen.
- **CO2-Rückmeldung** (MA4, E102, E110): Bei eingeschaltetem Hauptschalter muss GPA6 High sein, solange das Ventil zu sein soll, und Low, solange es auf ist. **Die Prüfung läuft immer**, egal ob die CO2-Funktion an oder aus ist oder Wartung läuft (das Ventilkabel bleibt beim Flaschenwechsel stecken, E102). Passt es nicht: Alarm, CO2 bleibt aus, bis der Nutzer freigibt, die Prüfung läuft weiter. Zeigt die Rückmeldung „bestromt“, obwohl das Ventil zu sein soll, geht der Hauptschalter sofort aus (nachts ist offenes CO2 gefährlich). Ausnahme: In der Zeit, in der CO2 ohnehin laufen soll, bleibt er an, damit Nebler und Heizer weiterlaufen, und geht zu deren Ende aus, falls die Rückmeldung dann noch „bestromt“ zeigt (E110). Low hat drei Ursachen, die die Firmware nicht unterscheiden kann (G48).
- **Lüfter nach dem Nachlauf aus** (E106, ab Stufe 3): Ist das Peltier aus, läuft der Lüfter nach seinem Nachlauf nicht weiter, auch wenn der Kühlkörper warm ist. Wird der Kühlkörper dann über ca. 50 °C heiß, läuft das Peltier ungewollt: Hauptschalter aus, Alarm.
- **Gültige Uhrzeit** (MA7): Die Uhrzeit des DS3231 gilt nur, wenn sein Merker für einen Oszillator-Stopp nicht gesetzt ist, oder wenn die Zeit aus dem Netz kommt. Ohne gültige Uhrzeit startet der Tag nur auf ein echtes Signal, nie über die Fallback-Uhrzeit.
- **Pumpen abschalten:** erst Servo auf Stopp, dann den Schalter aus.
- **Leck** (E79, E110): stoppt ATO- und Dünger-Pumpe, Alarm. Der Nebler läuft weiter: Er pumpt kein Wasser, und ein Fehlalarm würde sonst die Pflanzen austrocknen. Die Alarmseite bietet „Nebler stoppen“, falls das Wasser vom Nebel kommt (E110). Wie lange er dann aus bleibt, klärt der Alarmkatalog (E113).
- **Strommessung Nebler und Umwälzpumpe** (U13, U14, E109): In jedem Durchlauf den Strom lesen. Den üblichen Strom lernt die Firmware in den ersten Tagen. Alarm, wenn bei eingeschalteter Last deutlich zu wenig fließt (Last steht, Sicherung, Kabel ab, Wandler) oder deutlich zu viel (Motor blockiert), und wenn bei ausgeschalteter Last Strom fließt (Schalter klemmt). Der Nebler hat nur Strom, solange der Hauptschalter an ist. Antwortet ein INA219 nicht, ist das selbst ein Alarm. Die Messung schaltet nichts ab, sie meldet nur. **Ausnahme (E115):** Zeigt U13 länger als ca. 5 s mehr als ca. 3 A, Nebler aus (GPA1 Low) und Alarm, wieder ein nur über die Alarmseite. Über ca. 3,2 A zeigt der INA219 nur seinen Höchstwert oder setzt das Überlauf-Bit: **Ein Messwert am Anschlag zählt als Überstrom**, nicht als unsinniger Wert eines defekten Moduls. Gerade dann ist der Strom am größten, denn bricht die Ausgangsspannung von U11 unter 12 V ein, fließt er an dessen 5-A-Grenze vorbei (E115).
- **Watchdog** (E111): Ausgeblieben heißt ca. **3 s** ohne Lebenszeichen (Startwert). **Im Normalbetrieb darf das nie passieren:** Speicher in kleinen Stücken schreiben und löschen, WLAN und Speicher blockieren die Regelung nicht. Bleibt das Lebenszeichen aus, nimmt der Watchdog **sofort** die Freigabe weg, setzt den ESP32 über EN aber erst nach **ca. 30 s** ohne Lebenszeichen zurück. Kommen die Lebenszeichen vorher wieder, gibt er wieder frei, ohne Neustart. Jeder Ausfall zählt für die Sperre nach N Eingriffen (E45). Die Firmware muss deshalb damit rechnen, dass der Hauptschalter zwischendurch aus war: Rückmeldung an GPB6 lesen, Lasten erst nach der neuen Freigabe wieder einschalten, Vorfall melden.
- **Firmware-Update** (E111): Die neue Firmware erst dann als gültig markieren (ESP-IDF, App-Rollback), wenn ein Durchlauf mit allen Pflichtlesungen gelaufen ist und der Watchdog freigibt. Hängt sie vorher, setzt der Watchdog sie nach ca. 30 s zurück, und der Bootloader startet wieder die alte Firmware.

## Prüfen beim Aufbau

Die Prüfpunkte zu dieser Tabelle stehen in [open_questions](../project/open_questions.md), Abschnitt „Früh am Prototyp testen“, die der Matrix in [led_matrix](display_and_controls/led_matrix.md). Die wichtigsten vor dem ersten Einschalten: Variante, Pinbelegung und Revision des DevKitC (N16R8 ohne „V“, beim Nachbau 44 Pins in der richtigen Reihenfolge, Lage der RGB-LED, Lötbrücke USB–5 V offen, siehe Baugruppe C), ~~HUB75-Pin 8 gegen GND~~ (erledigt 28.10.2026: GND), Widerstand TRIG–GND an jedem D4184-Modul, Pinbelegung jedes BC547 (C-B-E), Adresse der beiden INA219 (U14 auf 0x41 umlöten), EZO-EC auf I²C umgestellt (F06). Zum Programmieren über USB das Netzteil einstecken (A09).

## Quellen

- ESP32-S3 Datenblatt (Espressif), Tabelle 2-1 (Pin-Zustand beim Reset) und 2-2 (Pulse beim Einschalten): [documentation.espressif.com](https://documentation.espressif.com/esp32-s3_datasheet_en.pdf)
- ESP32-S3-DevKitC-1 v1.1, Benutzerhandbuch und Schaltplan: [Benutzerhandbuch](https://docs.espressif.com/projects/esp-dev-kits/en/latest/esp32s3/esp32-s3-devkitc-1/user_guide_v1.1.html), [Schaltplan](https://dl.espressif.com/dl/schematics/SCH_ESP32-S3-DevKitC-1_V1.1_20221130.pdf)
- Vishay SUP53P06-20 Datenblatt (Q1, Q9, Q11, E112): [vishay.com](https://www.vishay.com/docs/68633/sup53p06-20.pdf)
- Infineon IPP120P04P4L-03 Datenblatt (bis E112, abgekündigt): [infineon.com](https://www.infineon.com/dgdl/Infineon-IPP_B_I120P04P4L_03-DataSheet-v01_02-EN.pdf)
- ESP32-S3-WROOM-1 Datenblatt (Octal-PSRAM belegt GPIO35–37, Varianten): [espressif.com](https://www.espressif.com/sites/default/files/documentation/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf)
- Adafruit INA219 (Shunt 0,1 Ω, Messbereich, Adressen): [adafruit.com](https://learn.adafruit.com/adafruit-ina219-current-sensor-breakout)
- MCP23017 Datenblatt (GPA7/GPB7 nur Ausgang, Pegel): [farnell.com](https://www.farnell.com/datasheets/4797368.pdf)
- MCP1702 Datenblatt (Pinbelegung TO-92): [reichelt.de](https://cdn-reichelt.de/documents/datenblatt/A200/MCP1702_MIC.pdf)
- Pololu D36V50F5 (EN, Header-Pins): [pololu.com](https://www.pololu.com/product/4091)
- DFRobot SEN0205 (Pegel im Wasser): [DFRobot-Wiki](https://github.com/jimaobian/DFRobotWiki/wiki/Liquid_Level_Sensor-FS-IR02_SKU__SEN0205)
- DFRobot DFR0523 (Strom, Signal): [DFRobot-Wiki](https://wiki.dfrobot.com/Gravity__Digital_Peristaltic_Pump_SKU__DFR0523)
- Noctua PWM-Spezifikation (Pull-up im Lüfter, Tacho): [noctua.at](https://www.noctua.at/en/support/faqs/microcontroller-guide-pwm-setup-and-rpm-monitoring)
- D4184-Module, zwei Bauformen: [ProtoSupplies](https://protosupplies.com/product/d4184-mosfet-control-module/) (mit Optokoppler), [Codrey](https://www.codrey.com/electronics/dual-mosfet-switch-module/) (zwei MOSFETs parallel)
- Elma E33, Datenblatt 05|21, Bestellschlüssel Stelle 5 („C“ = 32 Rasten, 16 PPR, 1,5 Ncm, E120): [onlinecomponents.com](https://onlinecomponents.com/upload/globalresourcefiles/elma%20-%20e33.pdf)
- PUI Audio AT-2440-TWT-R Datenblatt (21 nF, 1–30 Vp-p, E121): [puiaudio.com](https://api.puiaudio.com/filename/AT-2440-TWT-R.pdf)
- Adafruit DS3231 Precision RTC (Pins, ON-LED): [learn.adafruit.com](https://learn.adafruit.com/adafruit-ds3231-precision-rtc-breakout/pinouts)
- Meanwell GST220A Datenblatt (Toleranz, Anstiegszeit, −V an FG): [meanwellaustralia.com.au](https://meanwellaustralia.com.au/sites/default/files/2024-12/MEAN%20WELL%20GST220A%20DATA%20SHEET.pdf)
