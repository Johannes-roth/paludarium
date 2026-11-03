# Bestellliste Prio 1–4

*Stand: 1. November 2026. CO2-Set unter „Schon vorhanden“ (vom Nutzer nachgesehen). Davor 31.10.: Regel 2: Die Liste „kabel“ im Aufbauplan ist jetzt vollständig und wird erzeugt, Kabeltabelle um X11 und den Kühlkörperfühler ergänzt (beide später). Davor am selben Tag: **Bestellt** bei DigiKey, Amazon, Eckstein und RS (gemeldet vom Nutzer am 31.10.2026). Davor Schlusscheck der Liste und der Warenkörbe ([15_review_protokoll](../docs/archiv/15_review_protokoll.md), „Schlusscheck der Bestellliste“): Encoder als E33-VT6C2-M45T mit 32 Rasten (E120), Piezo PUI Audio AT-2440-TWT-R statt Murata (E121), Board-Nachbau mit Antennenbuchse (Nachtrag zu E118), Sicherungshalter und Hauben bei RS, Litze nur mit 2,5 und 0,75 mm², Amazon-Teile wie bestellt. Was nicht bestellt wurde und in der Werkstatt sein müsste, steht unter „Nicht bestellt, aus der Werkstatt“. Piezo (2) und Hauben (10) vom Nutzer bestätigt, Fotos des Board-Angebots ausgewertet (zwei verschiedene Boards, Antennenwahl per Lötbrücke, Verbindungstabelle Baugruppe C). D4184: das in PR #29 geprüfte 8er-Pack nachbestellt, das versehentlich bestellte 16er-Pack aus einem anderen Angebot geht zurück (Nutzer, 31.10.). Davor 30.10.: D4184-Module: Angebot bei Amazon ausgewählt (8er-Pack) und an den Produktfotos geprüft, neue Regel „Jedes Teil mit konkretem Angebot“ (PR #29). Davor am selben Tag: Neu geordnet nach Händlern und mit der Verbindungstabelle abgeglichen (Durchgang 3 der [Preismatrix](price_matrix.md)): Kleinteile und Module bei DigiKey, Board als Nachbau über Amazon (E118), RTC Adafruit 5188 statt DFR0821 (E119), Pololu-Wandler bei Eckstein, Encoder bei RS. Neu auf der Liste: HUB75-Flachbandkabel (lag der Matrix nicht bei) und Kaltgerätekabel. Widerstände mit 0,25 W sind vorhanden. Gegen vergessene Teile gibt es den Abschnitt „Damit nichts fehlt“. Davor am selben Tag: Preisvergleich in die [Preismatrix](price_matrix.md) verlegt. Davor am selben Tag: Encoder Elma E33 gleich mit der ersten Bestellung, KY-040 entfällt (E117). Kalibrierlösung für den Leitwert ist vorhanden. Davor 29.10.: Review von PR #23: IC-Sockel 8-polig mit gedrehten Kontakten (E114). Davor: Schritt 4 des Technik-Reviews ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)): Kabel Buchse–Buchse für den Leckagesensor und gewinkelte Stiftleiste ergänzt, Strommesser entschieden (E115). Davor: Review von PR #20: Board N8R8 bei DigiKey statt N16R8 bei Mouser (E108, V72), Wannenstecker X4 ergänzt, R73/R74 erst nach Messung. Davor 28.10.: Neu angelegt nach Schritt 3 des Technik-Reviews ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)), aus den Bauteillisten der [Verbindungstabelle](connection_table.md) (Spalte „Prio“, 1 bis 4 und „Option“). Bestellt wird erst nach dem zweiten Blick von außen (E107, [project_plan](../project/project_plan.md)).*

Die Kennzeichen (U4, Q1, …) verweisen auf die [Verbindungstabelle](connection_table.md). Preise: DigiKey brutto aus dem Octopart-Export vom 30.10.2026 (sechs Zeilen aus der Websuche), Eckstein brutto, RS netto und Amazon aus den Warenkörben des Nutzers. Preise und Lager je Händler stehen in der [Preismatrix](price_matrix.md).

## Überblick

| Händler | Was | Betrag | Versand | Lieferung |
|---|---|---|---|---|
| **DigiKey** | Netzteil, Sensoren und Module, RTC, ICs, alle Kleinteile | ca. 322 € brutto | kostenlos (ab 50 €) | ca. 3 Tage |
| **Amazon** | Board (Nachbau), D4184-Module, Sets, Flachbandkabel, Litze, Knopfzellen, Kaltgerätekabel | 58,25 € für die fünf Teile mit bekanntem Preis, dazu D4184-8er-Pack (nachbestellt), Stiftleisten-Set, CR1220 und Litze 0,75 mm². Das D4184-16er-Pack (8,99 €) geht zurück | kostenlos (Prime) | 31.10. bis 4.11., das nachbestellte 8er-Pack: Termin nicht notiert |
| **Eckstein** | drei Pololu-Wandler | 121,20 € | ab 6,50 € | 5-V-Wandler sofort, die anderen bis 14.11. (Warenkorb) |
| **RS** | Encoder, Sicherungshalter, Hauben | 43,61 € netto ohne Hauben | 14,95 € netto | 04.11. |
| **Zusammen** | | **ca. 620 €** mit Versand (Hauben und drei Amazon-Teile geschätzt) | | |

## 1 · DigiKey

Hochgeladen aus [`octopart/digikey_warenkorb.csv`](octopart/digikey_warenkorb.csv) (41 Zeilen: Menge, DigiKey-Nummer, Kennzeichen als Kundenreferenz). Im Warenkorb-Export des Nutzers vom 30.10. fehlte danach die Zeile F3086-ND (3,15 A träge), der Nutzer hat sie von Hand ergänzt. Alle anderen Zeilen waren auf Lager, außer dem Murata-Piezo: Er ist durch den PUI ersetzt (E121), die Datei ist angepasst.

| Kennz. | Teil | Typ | Menge | ca. | DigiKey-Nr. |
|---|---|---|---|---|---|
| – | Netzteil 12 V, 15 A, Stecker R7B | Mean Well **GST220A12-R7B** | 1 | 75,65 € | 1866-2082-ND |
| U13, U14 | Strommesser INA219 (1 Reserve) | Adafruit **904** | 3 | 31,20 € | 1528-904-ND |
| – | Leckagesensor | Adafruit **4965** | 1 | 2,03 € | 1528-4965-ND |
| T1, T2 | Temperaturfühler mit Adapter | DFRobot **KIT0021** | 2 | 15,68 € | 1738-1257-ND |
| L1, L2 | Füllstandssensor | DFRobot **SEN0205** | 2 | 14,42 € | 1738-1193-ND |
| – | Dosierpumpe (ATO, Dünger) | DFRobot **DFR0523** | 2 | 50,15 € | DFR0523-ND |
| U9 | Lichtsensor | Adafruit **4162** (VEML7700) | 1 | 5,00 € | 1528-2891-ND |
| U8 | RTC | Adafruit **5188** (DS3231, STEMMA QT), E119 | 1 | 14,20 € | 1528-5188-ND |
| Q1, Q9, Q11 | P-Kanal-MOSFET (1 Reserve) | Vishay **SUP53P06-20-E3** | 4 | 21,23 € | SUP53P06-20-E3-ND |
| U2 | Watchdog (1 Reserve) | **ATtiny85-20PU** | 2 | 3,47 € | ATTINY85-20PU-ND |
| U5 | I/O-Erweiterung (1 Reserve) | **MCP23017-E/SP** | 2 | 3,52 € | MCP23017-E/SP-ND |
| U6, U7 | Pegelwandler, **HCT** | TI **SN74HCT245N** | 3 | 3,18 € | 296-1612-5-ND |
| U3 | Regler 3,3 V Watchdog | **MCP1702-3302E/TO** | 2 | 1,36 € | MCP1702-3302E/TO-ND |
| Q2–Q5, Q7, Q8, Q10, Q12 | NPN | **BC547B** | 20 | 1,83 € | 4878-BC547BCT-ND |
| Q6 | PNP (Option) | **BC557B** | 5 | 0,77 € | 4878-BC557BCT-ND |
| D1 | Schottky | **1N5819** | 5 | 1,67 € | 1801-1N5819CT-ND |
| D2, D3 | Schottky | **BAT85** | 5 | 2,62 € | BAT85S-TAPCT-ND |
| D4 | Freilaufdiode | **1N4007** | 5 | 1,25 € | 1N4007-TPMSCT-ND |
| X1 | Einbaubuchse Netzteil | Kycon **KPJX-PM-4S** | 1 | 2,56 € | 2092-KPJX-PM-4S-ND |
| X2 | Einspeiseklemme 24 A | Phoenix Contact **1711725** (MKDS 3/2-5,08) | 2 | 3,78 € | 277-1027-ND |
| X4 | Wannenstecker 2 × 8 (einer für den Breadboard-Adapter) | Würth **61201621621** | 2 | 1,26 € | 732-2095-ND |
| X15, X16 | Hohlbuchse 5,5 × 2,1, Kunststoffgehäuse | Switchcraft **721A** | 2 | 10,57 € | SC3508-ND |
| LS1 | Piezo, passiv (E121) | PUI Audio **AT-2440-TWT-R** | 2 | 4,97 € | 668-1103-ND |
| R67–R72 | 47 Ω, 1 W (R69–R72 brauchen 0,6 W) | YAGEO **FMP100JR-52-47R** | 10 | 0,93 € | 47WCT-ND |
| R29, R31 | 100 Ω, 1 W (0,6 W gebraucht) | YAGEO **FMP100JR-52-100R** | 5 | 0,77 € | 100WCT-ND |
| C5, C8–C10, C16, C17 | 100 nF / 50 V, X7R | TDK **FG18X7R1H104KNT06** | 10 | 1,42 € | 445-173265-1-ND |
| C11–C13 | 10 nF / 50 V, X7R | KEMET **C320C103K5R5TA** | 5 | 1,55 € | 399-9772-ND |
| C6, C7 | 1 µF / 50 V, X7R | TDK **FG14X7R1H105KRT06** | 5 | 2,80 € | 445-173135-1-ND |
| C4 | 3,3 µF / 50 V, X7R, RM 5 | TDK **FG26X7R1H335KRT06** | 3 | 2,96 € | 445-173440-1-ND |
| C3 | 220 nF / 100 V, Folie, RM 5 | WIMA **MKS2D032201C00KSSD** | 3 | 2,18 € | 1928-MKS2D032201C00KSSD-ND |
| C1, C14 | 1000 µF / 25 V, 105 °C, low-ESR, RM 5 | Nichicon **UHE1E102MHD6** | 3 | 4,11 € | 493-1558-ND |
| C2 | 470 µF / 16 V, 105 °C | Nichicon **UHE1C471MPD** | 2 | 1,57 € | 493-1522-ND |
| F1, F5 | Feinsicherung 3,15 A **träge** | Littelfuse **02133.15MXP** | 4 | 6,24 € | F3086-ND |
| F4 | Feinsicherung 4 A **träge** | Littelfuse **0213004.MXP** | 2 | 3,21 € | F3594-ND |
| F6 | Feinsicherung 2 A **träge** | Littelfuse **0213002.MXP** | 2 | 3,12 € | F3085-ND |
| F6 | Feinsicherung 1 A **träge** (falls die Messung am Ventil es erlaubt) | Littelfuse **0213001.MXP** | 2 | 3,12 € | F3084-ND |
| F7 | Feinsicherung 1 A **flink** | Littelfuse **0217001.MXP** | 2 | 1,29 € | F5929-ND |
| F8 | Feinsicherung 2,5 A **flink** | Littelfuse **021702.5MXP** | 2 | 1,43 € | F4639-ND |
| U2 | IC-Sockel 8-polig, gedrehte Kontakte (E114) | Mill-Max **110-43-308-41-001000** | 2 | 4,02 € | ED90032-ND |
| U6, U7 | IC-Sockel 20-polig | Mill-Max **110-44-320-41-001000** | 2 | 3,21 € | ED90052-ND |
| U5 | IC-Sockel 28-polig schmal | Mill-Max **110-43-328-41-001000** | 1 | 6,10 € | ED90038-ND |
| | **Summe** | | | **ca. 322 €** | |

Mengen mit Reserve. Littelfuse 213 ist träge, 217 flink. Das Board ist nicht dabei (E118). Piezo: 2 Stück (vom Nutzer bestätigt, 31.10.).

## 2 · Amazon

Wie bestellt, alles mit „Versand durch Amazon“ (Prime).

| Kennz. | Teil, wie bestellt | Menge | Preis | Hinweis |
|---|---|---|---|---|
| U4 | **ESP32-S3-DevKitC-1 N16R8, Nachbau** (diymore, 2er-Pack, Variante „with antenna“, [Amazon B0FKBPJRQC](https://www.amazon.de/dp/B0FKBPJRQC)), zwei Antennen liegen bei | 2 (1 Reserve) | 18,88 € | Nachbau (E118): In keinem der Shops war ein Original lieferbar (Nutzer, 31.10.). Die Fotos im Angebot zeigen **zwei verschiedene Boards** und eine **Lötbrücke für die Antenne** (Platine oder Buchse). Was das heißt und was beim Auspacken zu prüfen ist: Verbindungstabelle, Baugruppe C. Ohne „V“, USB-C |
| M1–M3 | D4184-Modul, **Bauform mit zwei MOSFETs ohne Optokoppler** (E94): [Amazon B0GXDLXPW4](https://www.amazon.de/dp/B0GXDLXPW4), Titel „DC 5V-36V 400W FET Trigger Switch Drive Module Board Pack of 8“ | 8er-Pack (M4, M5 für Prio 6 gleich mit, 3 Reserve) | nicht notiert | **Nachbestellt** (Nutzer, 31.10.): das in PR #29 an den Produktfotos geprüfte Angebot, zwei Chips „D4184“ mit dem Logo von Alpha & Omega (AOD4184A), kein Optokoppler, Rückseite „XY-MOS“. Zuerst lag versehentlich ein 16er-Pack aus einem anderen Angebot im Warenkorb, das geht zurück |
| X5, X17, X24 (Platinenseite) | JST-XH-Set JTAREA, 600 Teile, 2- bis 8-polig: Stiftleisten gerade und gewinkelt, Buchsengehäuse, **lose Crimpkontakte** | 1 Set | 9,99 € | **Keine vorgecrimpten Kabel.** Für die Kabelseite braucht es eine XH-Crimpzange oder fertige Kabel (unten, „Nicht bestellt“) |
| X6–X8, X9, X10, X12–X14, X18, X19, X24, U4, HUB75-Adapter | **Set Stift- und Buchsenleisten**, 2,54 mm | 1 Set | | Einreihig gerade (HUB75-Adapter, schon für Prio 1) und gewinkelt (Encoder-Platinchen), Buchsenleisten (2 × 22 für das Board, X9 für die RTC) |
| W2 | **HUB75-Flachbandkabel** (sourcing map), 16-polig, 2,54 mm, 30 cm, Buchse–Buchse, „A Type“ | 1 | 7,69 € | Liegt der Matrix nicht bei (Nutzer, 30.10.). Beim Auspacken Pin 1 an beiden Enden durchmessen |
| W1 und Leistungspfade | Fahrzeugleitung FLRY-B **2,5 mm²** (DCSk), rot und schwarz je 5 m | 1 Set | 14,90 € | |
| alle Leitungen mit 0,75 oder 0,5 mm² | Litze **0,75 mm²**, rot und schwarz | 1 Set | | Querschnitte in der Verbindungstabelle sind Mindestwerte, 0,75 mm² deckt 0,5 mm² mit ab. 1,5 mm² erst mit Prio 6 |
| U8 | Knopfzelle **CR1220** | 2 | | Nicht CR1225 oder CR1216 |
| – | **Kaltgerätekabel** (Amazon Basics), Schuko auf C13, **0,9 m** | 1 | 6,79 € | Liegt dem Netzteil nicht bei. Dreipolig mit Schutzleiter, über das Netzteil ist GND geerdet. Kürzer als geplant (1,5–2 m): reicht es bis zur Steckdose? |

**Warum zwei Querschnitte:** 2,5 mm² ist elektrisch überall erlaubt, passt aber nicht an Stiftleisten und Lochraster (Ader mit Isolierung ca. 3 mm, Raster 2,54 mm), nicht an die Pins der Pololu-Wandler, nicht in die kleinen Klemmen des INA219 und nicht an die Lötfahnen der Hohlbuchsen. Deshalb 2,5 mm² nur für den 12-V-Leistungsweg (X1 → X2, X2 → F1 und Q1, Strang an den Sicherungshaltern, Leistungsmasse), sonst 0,75 mm². Für die Drahtbrücken im HUB75-Adapter ist auch 0,75 mm² zu dick, dafür reichen abgeschnittene Dupont-Kabel.

## 3 · Eckstein

| Kennz. | Teil | Typ | Menge | ca. |
|---|---|---|---|---|
| U1 | Buck 12 → 5 V | Pololu **D36V50F5** (Eckstein PO4091) | 1 | im Warenkorb zusammen 121,20 € |
| U11 | Boost 12 → 24 V | Pololu **U3V50F24** (PO2569) | 1 | |
| U12 | Buck 12 → 6 V | Pololu **D36V50F6** (PO4092) | 1 | |

Bestellt, Typen im Warenkorb geprüft (30.10.). Für Prio 1 wird nur U1 gebraucht, U11 erst ab Prio 3, U12 ab Prio 4. Laut Warenkorb ist der 5-V-Wandler sofort lieferbar, die anderen bis 14.11. Ob Eckstein den 5-V-Wandler vorab schickt, ist nicht notiert. Sonst wartet der erste Test bis zur Komplettlieferung.

## 4 · RS

| Kennz. | Teil | Typ | Menge | netto |
|---|---|---|---|---|
| – | Encoder | Elma **E33-VT6C2-M45T** (32 Rasten, 16 PPR, 1,5 Ncm, E120), RS-Nr. **241-2358** | 1 | 36,79 € |
| F1–F8 | Sicherungshalter 5 × 20 mm, Printmontage, **Rastermaß 15 mm, ohne Polarisationsstift** | Würth **696106003002** (WR-FSH), RS-Nr. **893-0586** (VPE 10) | 10 (8 gebraucht) | 6,82 € |
| F1–F8 | **Haube** dazu, wird **separat** verkauft | Würth **696122003001**, RS-Nr. **893-0596** | 10 (bestätigt 31.10.) | Preis nicht notiert |

Versand 14,95 € netto, Lieferung 04.11. (Warenkorb des Nutzers).

**Encoder:** Geplant war die E33-VT652-M45T mit 16 Rasten (RS 241-2353). Im Warenkorb lag die VT6C2, der Nutzer hat sie bewusst behalten (E120): gleiche Pins und gleiche Beschaltung, nur doppelt so viele Rasten. Die Firmware zählt deshalb 2 statt 4 Flanken pro Schritt (Verbindungstabelle, „Folgen für die Firmware“). RS beschreibt die Achse anders als Farnell. Maßgeblich ist die Herstellernummer **M45T** (Achse Typ 45, [encoder](display_and_controls/encoder.md)). Das Netzteil kostet bei RS 122,36 € statt 75,65 € bei DigiKey (Nutzer, 30.10.) und bleibt deshalb bei DigiKey.

**Sicherungshalter:** Gefunden vom Nutzer, 30.10.2026. Erfüllt E49: 5 × 20 mm, zum Einlöten, Rastermaß 15 mm, laut Würth 20 A nach UL (E49 rechnet mit der UL-Angabe), mit Haube. Nicht die Variante **mit** Polarisationsstift (696105003002): Der Stift braucht ein zusätzliches Loch an fester Stelle, das im Lochraster womöglich nicht liegt. Nach VDE ist der Halter nur für 6,3 A zugelassen. Für Prio 1–4 reicht das (größte Sicherung 4 A), für F2 (Peltier, Prio 6) gilt die Prüfung aus [open_questions](../project/open_questions.md): wird der Halter im Betrieb warm, auf einen Halter mit 10 A wechseln.

Ersatz, falls nicht lieferbar: Wittko ([10 Stück, RM 15 mm, 10 A, mit Haube](https://wittko.eu/product-10-stueck-sicherungshalter-5x20mm-fuer-printmontage-rm-15-mm-10-a-250-v)) oder Typ BLX-A (in E49 zugelassen, Rastermaß ca. 22,3 mm). Suchbegriffe: „Sicherungshalter 5x20 Print“, „PCB fuse holder 5x20mm cover“, dazu „RM 15“. Worauf achten: 5 × 20 mm, zum Einlöten, zwei Lötbeine im Abstand 15 mm, 10 A, mit Haube (bei Marken oft separat), Lötbeine dünn genug für das Lochraster.

## Schon vorhanden

Nur, was der Nutzer selbst nachgesehen hat (Datum in Klammern).

- **LED-Matrix** Houkem P1.25 64 × 32 mit **Stromkabel** (28.10., offene Adern am anderen Ende), **ohne HUB75-Kabel** (30.10., bestellt).
- **Kalibrierlösung** für den Leitwert (30.10.).
- **CO2-Set** mit 12-V-Magnetventil (01.11., [co2](actuators/co2.md)).
- **Ohne Datum, beim nächsten Nachsehen eintragen:** DOOA Mistflow und Umwälzpumpe JYC-D1022 ([aquarium](../industrial_design/aquarium.md)), Arduino Uno (Programmer für den ATtiny, E85).
- **Werkzeug und Verbrauchsmaterial** (30.10.): Breadboard, Steckbrücken und Jumperkabel, **Dupont-Kabel, „jede Menge“** (Antwort auf die Frage nach Buchse–Buchse mit mindestens 30 cm, für X10 und X14), Lochrasterplatinen, Lötkolben und Lötzinn, Multimeter, Schrumpfschlauch, USB-C-Datenkabel, Aderendhülsen mit Crimpzange.
- **Widerstände mit 0,25 W** (30.10.): Metallschicht-Sortiment Quadrios 201711P002 (20 Werte, vermutlich 20 Stück je Wert), Arduino-Starter-Kit (u. a. 20 × 220 Ω, 20 × 10 kΩ, 5 × 1 kΩ, 5 × 4,7 kΩ), dazu Widerstände in der Werkstatt:

| Wert | Bedarf | Woher |
|---|---|---|
| 220 Ω | 1 | Sortiment, Starter-Kit |
| 1 kΩ | 6 | Sortiment |
| 2,2 kΩ | 1 | Sortiment |
| 4,7 kΩ | 5 | Sortiment |
| 10 kΩ | 29 | Sortiment (20) und Starter-Kit (20) |
| 27 kΩ | 2 | Werkstatt, **noch nachsehen** |
| 100 kΩ | 13 | Sortiment, **nachzählen** (13 von vermutlich 20) |
| 47 Ω (6) und 100 Ω (2) mit 0,6 W | 8 | nicht vorhanden, 1-W-Typen bei DigiKey bestellt |

Welche 20 Werte das Sortiment hat, ist nicht notiert. Beim Aufbau die Werte der Tabelle einmal abhaken.

## Nicht bestellt, aus der Werkstatt

Laut Nutzer (31.10.2026) müssten diese Kleinigkeiten in der Werkstatt sein. Noch nicht nachgesehen, also noch nicht „vorhanden“ (Regel 1 unten). Vor dem jeweiligen Aufbau-Schritt nachsehen und mit Datum unter „Schon vorhanden“ eintragen, sonst nachkaufen.

| Was | Wofür | Ab |
|---|---|---|
| **Crimpzange für JST-XH** (für die Kontakte aus dem JTAREA-Set) **oder vorgecrimpte XH-Kabel AWG 22**, 2-, 3- und 4-polig | X5 (Matrix-Strom), später X17, X24 und die Umrüstung auf XH (E99). Die Zange für Aderendhülsen passt nicht | **Prio 1** |
| Seitenschneider, Abisolierzange, Schlitzschraubendreher für die Klemmen, Feuerzeug oder Heißluft für den Schrumpfschlauch | Aufbau allgemein (bisher nicht abgefragt, Regel 4) | Prio 1 |
| Bohrer ca. 1,5–2 mm oder Handreibahle | Halteklammern des E33 im Lochraster ([encoder](display_and_controls/encoder.md)), falls nötig auch für die Lötstifte von Einspeiseklemme und Sicherungshaltern | Prio 1–2 |
| Zweites Breadboard | Das DevKitC-1 lässt auf einem Standard-Breadboard nur auf einer Seite eine Lochreihe frei (aus dem Gedächtnis, nicht geprüft) | Prio 1 |
| Widerstand 33 Ω | Nur bei Bildfehlern der Matrix (D12) | Prio 1, bei Bedarf |
| Elko 10 µF, ab 16 V | Arduino Uno als ATtiny-Programmer („Arduino as ISP“), zwischen RESET und GND | Prio 2 |
| USB-Kabel für den Arduino Uno (beim Uno R3 USB-B) | ATtiny programmieren | Prio 2 |
| 27 kΩ (2 Stück), 100 kΩ nachzählen | Tabelle oben | Prio 2–4 |

**Fehlen Zange und XH-Kabel beim ersten Test:** Die offenen Adern des Matrix-Stromkabels können für den Breadboard-Test vorerst direkt an die Stelle von X5 gelötet werden, der Stecker kommt später.

**Fehlen 27 kΩ:** aus dem Sortiment kombinieren, **22 kΩ + 4,7 kΩ in Reihe** (26,7 kΩ: bei 12,6 V liegen 3,43 V am Eingang, bei 11,4 V 3,11 V, Schwelle 2,64 V). Nicht 22 kΩ allein (3,9 V, zu viel für den MCP23017) und nicht 33 kΩ allein (bei 11,4 V nur 2,65 V, zu knapp).

## Später, nicht in dieser Bestellung

- **Prio 5** (Atlas Mini Conductivity K 1.0 Kit, X11), **Prio 6** (F2, F3, M4–M6, X20–X23, Q13, R55–R62, C15, Kühlkörperfühler, Heizer, Peltier, Lüfter, Litze 1,5 mm²). Vor Prio 6 den Hauptschalter neu entscheiden (E112, [open_questions](../project/open_questions.md)).
- **PH2.0-Kabel 3-polig** (6 Stück und Reserve) für den Endausbau von X7, X8, X12, X13, X18 und X19: PH2.0 an den DFRobot-Teilen, XH an der Platine (E99, Verbindungstabelle, Abschnitt „Stecker“). Für den Breadboard-Aufbau nicht nötig.
- **Vorratstanks und Schlauch** ([refill_tanks](../industrial_design/refill_tanks.md)) für den Betrieb von ATO und Dünger. Für den Pumpentest auf dem Breadboard reicht ein Glas Wasser.
- **Gehäuse und Befestigung:** Gehäuse, Abstandsbolzen, Schrauben, Kabelverschraubung für das Pumpenkabel (G18), Beschriftung der Buchsen (E80), Platz für die Antenne des Boards (E118). Noch nicht geplant. Mit dem Gehäuse klären: Hohlbuchsen im Metallgehäuse ([open_questions](../project/open_questions.md)).
- **Original-Board** für das fertige Gerät, sobald lieferbar ([open_questions](../project/open_questions.md)).
- **Bewusst nicht bestellt, weil nur Option:** KY-040 (Notlösung, falls der E33 fehlt, E117), Stiftleiste 2 × 3 für X3 (ISP, nicht bestückt, E85; notfalls aus zwei einreihigen Stücken).

## Bestellung (erledigt, gemeldet am 31.10.2026)

- [x] Sicherungshalter und Hauben bei RS, zusammen mit dem Encoder.
- [x] DigiKey: Datei hochgeladen. F3086-ND fehlte danach und wurde von Hand ergänzt, Piezo getauscht (E121). 41 Zeilen.
- [x] Amazon: wie in Abschnitt 2. Das JST-XH-Set hat keine vorgecrimpten Kabel (Abschnitt „Nicht bestellt“).
- [x] D4184: Zuerst versehentlich ein 16er-Pack aus einem anderen Angebot bestellt, dann das geprüfte 8er-Pack (B0GXDLXPW4) nachbestellt (31.10.).
- [ ] D4184-16er-Pack an Amazon zurückschicken.
- [x] Eckstein: drei Wandler. Teillieferung nicht notiert.
- [x] RS: E33-VT6C2-M45T statt VT652, vom Nutzer so gewollt (E120).

## Beim Auspacken prüfen

- [ ] **Board-Nachbau:** 44 Pins in der Reihenfolge des Originals (eines der Boards im Angebot hat 42 Pins in anderer Reihenfolge), Pin der RGB-LED, Lötbrücke zwischen USB und 5-V-Pin offen, Stellung der Antennen-Lötbrücke am Modul (auf „extern“: Antenne anschrauben, bevor das WLAN läuft), Flash und PSRAM beim ersten Anschließen. Alles in der Verbindungstabelle, Baugruppe C. Stimmt die Pinbelegung nicht, nicht verbauen.
- [ ] **Mitgeliefertes:** Gravity-Kabel bei KIT0021 und SEN0205, Adapterkabel bei DFR0523, Stiftleisten bei den Pololu- und Adafruit-Modulen, Schraubklemmen beim INA219, Anschluss am Leckagesensor 4965 (laut Verbindungstabelle eine Stiftleiste, laut E99 JST PH). Fehlt etwas, vor dem Aufbau nachbestellen.
- [ ] **D4184 (8er-Pack):** zwei Chips mit Aufdruck „D4184“ und dem Logo von Alpha & Omega, kein Optokoppler. Die Produktfotos zeigen nicht unbedingt den gelieferten Stand. Jedes Modul messen und unter Last testen ([open_questions](../project/open_questions.md)). Was durchfällt, gegen ein Reservemodul tauschen. Das 16er-Pack geht zurück, nicht damit mischen.
- [ ] **Sicherungen:** F7 und F8 flink (Littelfuse 217), alle anderen träge (213).
- [ ] **Lochraster:** Lötstifte von Einspeiseklemme (MKDS 3) und Sicherungshaltern in ein Reststück stecken. Passen sie nicht, aufbohren.
- [ ] **Encoder:** E33-VT6C2-M45T (Achse Typ 45).
- [ ] **Piezo:** PUI AT-2440-TWT-R, Plus-Markierung am Gehäuse an R29 (Verbindungstabelle, E06).
- [ ] **Flachbandkabel:** Pin 1 an beiden Enden durchmessen.
- [ ] **RTC:** Reihenfolge der Pins am Modul ablesen, Buchsenleiste X9 danach zuschneiden.
- [ ] **INA219 für U14:** Lötbrücke A0 schließen (Adresse 0x41).
- [ ] **Kaltgerätekabel:** Reichen 0,9 m bis zur Steckdose?

## Damit nichts fehlt

Entstanden aus dem vergessenen HUB75-Kabel ([15_review_protokoll](../docs/archiv/15_review_protokoll.md), „Funde aus der Bestellung“), ergänzt nach dem Schlusscheck („Schlusscheck der Bestellliste“). Vor jeder Bestellung und nach jeder Änderung an dieser Liste durchgehen:

1. **„Vorhanden“ nur nach Nachsehen.** Ein Teil steht unter „Schon vorhanden“ nur, wenn der Nutzer es gesehen hat, mit Datum. „Liegt meist bei“ zählt nicht.
2. **Jede Verbindung nach außen hat zwei Enden.** Für jedes Teil außerhalb der Platine und jedes Kabel im Aufbauplan (`assembly_plan/connections.json`, Liste „kabel“) steht in der Tabelle unten, woher Kabel und Gegenstecker kommen. Kommt ein Anschluss dazu, kommt auch eine Zeile dazu. Die Liste „kabel“ erzeugt `build.py` seit 31.10.2026 aus der Verbindungstabelle (jede Verbindung von einem Anschluss X… zu einem Teil außerhalb) und aus `layout.json`. Fehlt einem Anschluss aus dem Abschnitt „Stecker“ der Verbindungstabelle das Kabel, meldet das Skript einen Hinweis.
3. **Zubehör, das nicht mitgeliefert wird:** Bei jedem Gerät mit Netz- oder Datenanschluss klären, was im Karton liegt (Netzteil: kein Kaltgerätekabel).
4. **Werkzeug und Verbrauchsmaterial abfragen,** nicht als „falls nicht vorhanden“ stehen lassen.
5. **Lieferbarkeit vor der Auswahl:** Bevor ein Teil ins Konzept kommt, Lebenszyklus („End of Life“, „Last Time Buy“) und Lager bei mindestens zwei Händlern für Privatkunden prüfen (E118, E119, E121).
6. **Was der Aufbau-Schritt zusätzlich braucht:** Breadboard-Phase: HUB75-Adapter (selbst gebaut, Verbindungstabelle D), ATtiny programmieren mit dem Arduino Uno („Arduino as ISP“): Der Uno braucht dafür einen Elko zwischen RESET und GND, üblich sind 10 µF (aus der Werkstatt, oben).
7. **Warenkorb gegen Liste:** Nach dem Hochladen die Zeilenzahl vergleichen. Fehlende Zeilen sind oft Teile, die nicht lieferbar sind. Am 30.10. fehlte aber auch eine Zeile, die auf Lager war (F3086-ND), deshalb immer zählen. Teile, die bei einem anderen Händler bestellt werden, stehen dort als eigene Zeile, nie als „hier oder dort“.
8. **Teilenummern statt Namen** in Stücklisten (MKDS 3/2-5,08 findet Octopart nur als 1711725), jeden Export mit `octopart/pruefen.py` prüfen.
9. **Jedes Teil mit konkretem Angebot.** Steht nur ein Gattungsname in der Liste (z. B. „D4184-Modul“), vor der Bestellung ein Angebot auswählen, den Link eintragen und Fotos und Beschreibung gegen die Prüfregel in [`octopart/typpruefung.csv`](octopart/typpruefung.csv) prüfen. Unter einem Gattungsnamen verkaufen Händler oft mehrere Bauformen.
10. **Sets und Varianten am Foto prüfen,** bevor sie in den Warenkorb kommen: Was liegt bei, welche Variante? Am 30.10. hatte das JST-XH-Set keine Kabel, das Angebot für das Board zeigte zwei verschiedene Boards, beim D4184 landete ein anderes Angebot als das geprüfte im Warenkorb (nachbestellt, zurückgeschickt), und im RS-Warenkorb lag die Encoder-Variante mit 32 Rasten.

### Kabel und Gegenstecker nach außen (Stand 31.10.2026)

| Verbindung | Woher |
|---|---|
| Steckdose → Netzteil | Kaltgerätekabel 0,9 m (Amazon) |
| Netzteil → X1 | Stecker R7B am Netzteil, Einbaubuchse X1 (DigiKey) |
| X1 → X2 und Leistungspfade | Litze 2,5 mm² FLRY-B (Amazon), Aderendhülsen (vorhanden) |
| X4 → Matrix (HUB75) | Flachbandkabel W2 (Amazon). Auf dem Breadboard der selbstgebaute Adapter, Drahtbrücken aus Dupont-Kabeln (vorhanden) |
| X5 → Matrix (Strom) | Stromkabel der Matrix (vorhanden, offene Adern). XH-Gehäuse und -Kontakte aus dem JTAREA-Set (Amazon), gecrimpt mit XH-Zange, oder vorgecrimptes XH-Kabel AWG 22, beides aus der Werkstatt (noch nicht nachgesehen) |
| X6 → Encoder | Trägerplatinchen aus Lochraster mit gewinkelter Stiftleiste (Set), Dupont-Kabel (vorhanden) |
| X24 → Piezo | Zwei Adern (Dupont-Kabel oder Litze 0,75 mm²) an den Piezo gelötet, Schrumpfschlauch |
| X7, X8 → Temperaturfühler | Gravity-Kabel aus KIT0021 (beim Auspacken prüfen). Endausbau: PH2.0-Kabel (später) |
| X9 → RTC | Modul in Buchsenleiste gesteckt (Set) |
| X10 → Lichtsensor | Dupont-Kabel Buchse–Buchse, 4 Adern (vorhanden; 40 cm für das Gehäuse, auf dem Breadboard reicht kürzer) |
| X12, X13 → Füllstand | Gravity-Kabel aus SEN0205 (beim Auspacken prüfen). Endausbau: PH2.0-Kabel (später) |
| X14 → Leckagesensor | Dupont-Kabel Buchse–Buchse, 3 Adern (vorhanden) |
| X15 → CO2-Ventil | Hohlstecker am Ventilkabel (laut [co2](actuators/co2.md) am 27.10. gemessen, Set vorhanden seit 01.11.) |
| X16 → Nebler | Hohlstecker am Mistflow (vorhanden) |
| X17 → Umwälzpumpe | Pumpenkabel (vorhanden, USB-Stecker wird abgeschnitten, E95), JST-XH wie X5 |
| X18, X19 → Dosierpumpen | Adapterkabel aus DFR0523 (beim Auspacken prüfen). Endausbau: PH2.0-Kabel (später) |
| X11 → EZO-EC (Prio 5), Kühlkörperfühler an X8 und X20–X23 → Heizer, Peltier, Lüfter (Prio 6) | später |
| Board → PC | USB-C-Datenkabel (vorhanden) |
| Arduino Uno → PC | USB-Kabel (aus der Werkstatt) |
| ATtiny → Arduino Uno | Breadboard und Steckbrücken (vorhanden), Elko 10 µF (aus der Werkstatt) |
