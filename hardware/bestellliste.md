# Bestellliste Prio 1–4

*Stand: 30. Oktober 2026. D4184-Module: Angebot bei Amazon ausgewählt (8er-Pack) und an den Produktfotos geprüft, neue Regel „Jedes Teil mit konkretem Angebot“. Davor am selben Tag: Neu geordnet nach Händlern und mit der Verbindungstabelle abgeglichen (Durchgang 3 der [Preismatrix](preismatrix.md)): Kleinteile und Module bei DigiKey, Board als Nachbau über Amazon (E118), RTC Adafruit 5188 statt DFR0821 (E119), Pololu-Wandler bei Eckstein, Encoder bei RS. Neu auf der Liste: HUB75-Flachbandkabel (lag der Matrix nicht bei) und Kaltgerätekabel. Widerstände mit 0,25 W sind vorhanden. Gegen vergessene Teile gibt es den Abschnitt „Damit nichts fehlt“. Davor am selben Tag: Preisvergleich in die [Preismatrix](preismatrix.md) verlegt. Davor am selben Tag: Encoder Elma E33 gleich mit der ersten Bestellung, KY-040 entfällt (E117). Kalibrierlösung für den Leitwert ist vorhanden. Davor 29.10.: Review von PR #23: IC-Sockel 8-polig mit gedrehten Kontakten (E114). Davor: Schritt 4 des Technik-Reviews ([15](../docs/konzept/15_review.md)): Kabel Buchse–Buchse für den Leckagesensor und gewinkelte Stiftleiste ergänzt, Strommesser entschieden (E115). Davor: Review von PR #20: Board N8R8 bei DigiKey statt N16R8 bei Mouser (E108, V72), Wannenstecker X4 ergänzt, R73/R74 erst nach Messung. Davor 28.10.: Neu angelegt nach Schritt 3 des Technik-Reviews ([15](../docs/konzept/15_review.md)), aus den Bauteillisten der [Verbindungstabelle](verbindungstabelle.md) (Spalte „Prio“, 1 bis 4 und „Option“). Bestellt wird erst nach dem zweiten Blick von außen (E107, [18](../docs/konzept/18_projektplan.md)).*

Die Kennzeichen (U4, Q1, …) verweisen auf die [Verbindungstabelle](verbindungstabelle.md). Preise brutto: DigiKey aus dem Octopart-Export vom 30.10.2026 (vier Zeilen aus der Websuche), Eckstein und RS aus den Warenkörben des Nutzers, Amazon geschätzt. Preise und Lager je Händler stehen in der [Preismatrix](preismatrix.md).

## Überblick

| Händler | Was | ca. brutto | Versand | Lieferung |
|---|---|---|---|---|
| **DigiKey** | Netzteil, Sensoren und Module, RTC, ICs, alle Kleinteile | 319 € | kostenlos (ab 50 €). An der Kasse **UPS** wählen: DDP, Zoll und Einfuhrabgaben zahlt DigiKey | ca. 3 Tage (Probewarenkorb des Nutzers, 30.10.) |
| **Amazon** | Board (Nachbau), D4184-Module, Sets, Kabel, Litze, Knopfzelle | ca. 90–110 € (geschätzt) | kostenlos mit Prime oder ab 29 €, aber nur bei „Versand durch Amazon“ | 1–2 Tage |
| **Eckstein** | drei Pololu-Wandler | 121,20 € | ab 6,50 € | 5-V-Wandler sofort, die anderen bis 14.11. |
| **RS** | Encoder | ca. 40 € | fällig, frei erst ab 100 € netto | |
| **Sicherungshalter** | Würth 696106003002 mit Haube (Abschnitt 5), bei DigiKey oder RS | ca. 10 € | ohne eigenen Versand | |
| **Zusammen** | | **ca. 580–600 €** plus ca. 15–25 € Versand | | |

## 1 · DigiKey

Die Datei [`octopart/digikey_warenkorb.csv`](octopart/digikey_warenkorb.csv) (41 Zeilen: Menge, DigiKey-Nummer, Kennzeichen als Kundenreferenz) im Warenkorb hochladen. Danach die Zeilenzahl vergleichen.

| Kennz. | Teil | Typ | Menge | ca. | DigiKey-Nr. |
|---|---|---|---|---|---|
| – | Netzteil 12 V, 15 A, Stecker R7B | Mean Well **GST220A12-R7B** | 1 | 75,65 € | 1866-2082-ND |
| U13, U14 | Strommesser INA219 (1 Reserve) | Adafruit **904** | 3 | 31,20 € | 1528-904-ND |
| – | Leckagesensor | Adafruit **4965** | 1 | 2,03 € | 1528-4965-ND |
| T1, T2 | Temperaturfühler mit Adapter | DFRobot **KIT0021** | 2 | 15,68 € | 1738-1257-ND |
| L1, L2 | Füllstandssensor | DFRobot **SEN0205** | 2 | 14,42 € | 1738-1193-ND |
| – | Dosierpumpe (ATO, Dünger) | DFRobot **DFR0523** | 2 | 50,15 € | DFR0523-ND |
| U9 | Lichtsensor | Adafruit **4162** (VEML7700) | 1 | 5,00 € | 1528-2891-ND |
| U8 | RTC | Adafruit **5188** (DS3231, STEMMA QT, schwarz), E119. Ersatz bei fehlendem Lager: 3013 (1528-3013-ND) | 1 | 14,20 € | 1528-5188-ND |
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
| LS1 | Piezo (läuft aus, deshalb 1 Reserve mehr) | Murata **PKM22EPPH4001-B0** | 3 | 2,14 € | 490-4692-ND |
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
| | **Summe** | | | **319 €** | |

Mengen mit Reserve. Littelfuse 213 ist träge, 217 flink. Das Board ist **nicht** dabei (kein Original lieferbar, E118).

## 2 · Amazon

Nur Angebote mit „Versand durch Amazon“ nehmen, dann kommt alles in einer kostenlosen Lieferung. Lieferdatum im Warenkorb prüfen.

| Kennz. | Teil | Menge | Worauf achten |
|---|---|---|---|
| U4 | **ESP32-S3-DevKitC-1 N16R8, Nachbau** (diymore, 2er-Pack, ca. 23 €) | 2 (1 Reserve) | Ohne „V“ im Namen. Prüfpunkte beim Auspacken stehen in der Verbindungstabelle, Baugruppe C (E118) |
| M1–M3 | D4184-Modul, **Bauform mit zwei MOSFETs ohne Optokoppler** (E94): [Amazon B0GXDLXPW4](https://www.amazon.de/dp/B0GXDLXPW4), Titel „DC 5V-36V 400W FET Trigger Switch Drive Module Board Pack of 8“ | 8er-Pack (M4, M5 für Prio 6 gleich mit, 3 Reserve) | An den Produktfotos geprüft (30.10.): zwei Chips „D4184“ mit dem Logo von Alpha & Omega (AOD4184A), kein vierbeiniger Optokoppler, Rückseite „XY-MOS“ mit VIN+, VIN−, OUT+, OUT−, TRIG/PWM, GND. Preis im Warenkorb prüfen und hier eintragen. Ist das Angebot weg, passt jedes mit denselben Merkmalen. **Nicht** „Isolated“, „Relais-Ersatz“, HW-532A oder mit Optokoppler PC817: Diese Bauform schaltet erst ab ca. 6 V Last. Zur Warnung vor 3,3 V in den Bewertungen siehe [15](../docs/konzept/15_review.md), „Funde aus der Bestellung“ |
| X5, X17, X24 | JST-XH-Set: **Stiftleisten für die Platine** (gerade) **und** vorgecrimpte Kabel mit Buchsengehäuse, 2-, 3- und 4-polig | 1 Set | XH (2,50 mm), nicht PH oder Dupont. Beide Seiten müssen dabei sein. Kabel **AWG 22** (Matrix-Strom X5), möglichst schwarz (E99) |
| X3, X6–X8, X10, X12–X14, X18, X19, X24, U4, X9 | **Set Stift- und Buchsenleisten**, 2,54 mm | 1 Set | Stiftleisten einreihig gerade und gewinkelt (Encoder-Platinchen), Buchsenleisten mindestens so viele wie 6 × 1 × 40 (2 × 22 für das Board, X9 für die RTC, Module). Zweireihige Stiftleiste wäre gut für X3 (ISP, Option) |
| W2 | **HUB75-Flachbandkabel**, 16-polig, an beiden Enden Pfostenbuchse 2 × 8 | 1–2 | Liegt der Matrix nicht bei (Nutzer, 30.10.). Länge ca. 20–30 cm |
| W1 … | Litze 2,5 / 1,5 / 0,75 / 0,5 mm², je rot und schwarz | je einige m | Querschnitt in **mm²**, nicht AWG. 12 AWG passt nicht mehr in die Einspeiseklemme, 14 AWG ist zu dünn für W1 |
| U8 | Knopfzelle **CR1220** | 2 | Nicht CR1225 oder CR1216 |
| – | **Kaltgerätekabel** C13 auf Schuko, ca. 1,5–2 m | 1 | Liegt dem Netzteil nicht bei. Dreipolig mit Schutzleiter, über das Netzteil ist GND geerdet |

## 3 · Eckstein

| Kennz. | Teil | Typ | Menge | ca. |
|---|---|---|---|---|
| U1 | Buck 12 → 5 V | Pololu **D36V50F5** (Eckstein PO4091) | 1 | im Warenkorb zusammen 121,20 € |
| U11 | Boost 12 → 24 V | Pololu **U3V50F24** (PO2569) | 1 | |
| U12 | Buck 12 → 6 V | Pololu **D36V50F6** (PO4092) | 1 | |

Für Prio 1 wird nur U1 gebraucht, U11 erst ab Prio 3, U12 ab Prio 4. Verschickt Eckstein nur komplett, nach einer Teillieferung fragen. Am 30.10. waren die drei Wandler nirgends sofort lieferbar, bei Eckstein mit dem besten Liefertermin.

## 4 · RS

| Kennz. | Teil | Typ | Menge | ca. |
|---|---|---|---|---|
| – | Encoder | Elma **E33-VT652-M45T**, RS-Nr. **241-2353** (Einzelstück, 241-2352 ist die 10er-Box) | 1 | ca. 40 € |

**Verwechslungsgefahr:** E33-VT**6C2**-M45T (RS 241-2357, 241-2358) sieht fast gleich aus, hat aber **32 Rasten**. Die fünfte Stelle muss eine **5** sein (16 Rasten, 16 Impulse, 1,5 Ncm).

RS beschreibt die Achse anders als Farnell. Maßgeblich ist die Herstellernummer **M45T** (Achse Typ 45, [17](../docs/konzept/17_encoder.md)). Das Netzteil kostet bei RS 122,36 € statt 75,65 € bei DigiKey (Nutzer, 30.10.) und bleibt deshalb bei DigiKey.

## 5 · Sicherungshalter

| Kennz. | Teil | Typ | Menge | Bezug |
|---|---|---|---|---|
| F1–F8 | Sicherungshalter 5 × 20 mm, Printmontage, **Rastermaß 15 mm, ohne Polarisationsstift** | Würth **696106003002** (WR-FSH) | 10 (8 gebraucht) | DigiKey (per Herstellernummer in den Warenkorb) oder RS 893-0586 (10er-Pack) zusammen mit dem Encoder |
| F1–F8 | **Haube** dazu, wird **separat** verkauft | Würth **696122003001** | 10 | DigiKey 732-11379-ND oder RS 893-0596 (10er-Pack) |

Gefunden vom Nutzer, 30.10.2026. Erfüllt E49: 5 × 20 mm, zum Einlöten, Rastermaß 15 mm, laut Würth 20 A nach UL (E49 rechnet mit der UL-Angabe), mit Haube. Nicht die Variante **mit** Polarisationsstift (696105003002): Der Stift braucht ein zusätzliches Loch an fester Stelle, das im Lochraster womöglich nicht liegt. Nach VDE ist der Halter nur für 6,3 A zugelassen. Für Prio 1–4 reicht das (größte Sicherung 4 A), für F2 (Peltier, Prio 6) gilt die Prüfung aus [08](../docs/konzept/08_offene_fragen_und_ideen.md): wird der Halter im Betrieb warm, auf einen Halter mit 10 A wechseln.

Ersatz, falls nicht lieferbar: Wittko ([10 Stück, RM 15 mm, 10 A, mit Haube](https://wittko.eu/product-10-stueck-sicherungshalter-5x20mm-fuer-printmontage-rm-15-mm-10-a-250-v)) oder Typ BLX-A (in E49 zugelassen, Rastermaß ca. 22,3 mm). Suchbegriffe: „Sicherungshalter 5x20 Print“, „PCB fuse holder 5x20mm cover“, dazu „RM 15“. Worauf achten: 5 × 20 mm, zum Einlöten, zwei Lötbeine im Abstand 15 mm, 10 A, mit Haube (bei Marken oft separat), Lötbeine dünn genug für das Lochraster.

## Schon vorhanden

Nur, was der Nutzer selbst nachgesehen hat (Datum in Klammern).

- **LED-Matrix** Houkem P1.25 64 × 32 mit **Stromkabel** (28.10.), **ohne HUB75-Kabel** (30.10., wird bestellt).
- DOOA Mistflow und Umwälzpumpe JYC-D1022 ([12](../docs/konzept/12_bestand_dooa.md)), CO2-Set mit 12-V-Magnetventil (bestellt), Arduino Uno (Programmer für den ATtiny, E85), Kalibrierlösung für den Leitwert.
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
| 47 Ω und 100 Ω mit 0,6 W | 6 | nicht vorhanden, 1-W-Typen bei DigiKey |

## Später, nicht in dieser Bestellung

- **Prio 5** (Atlas Mini Conductivity K 1.0 Kit, X11), **Prio 6** (F2, F3, M4–M6, X20–X23, Q13, R55–R62, C15, Kühlkörperfühler, Heizer, Peltier, Lüfter). Vor Prio 6 den Hauptschalter neu entscheiden (E112, [08](../docs/konzept/08_offene_fragen_und_ideen.md)).
- **Gehäuse und Befestigung:** Gehäuse, Abstandsbolzen, Schrauben, Kabelverschraubung für das Pumpenkabel (G18), Beschriftung der Buchsen (E80). Noch nicht geplant. Mit dem Gehäuse klären: Hohlbuchsen im Metallgehäuse ([08](../docs/konzept/08_offene_fragen_und_ideen.md)).
- **Original-Board** für das fertige Gerät, sobald lieferbar ([08](../docs/konzept/08_offene_fragen_und_ideen.md)).

## Vor dem Bestellen entscheiden oder prüfen

- [ ] Sicherungshalter Würth 696106003002 und Haube 696122003001: bei DigiKey in den Warenkorb, sonst bei RS mit dem Encoder (Abschnitt 5).
- [ ] 27 kΩ (2 Stück) in der Werkstatt nachsehen, 100 kΩ im Sortiment nachzählen (13). Fehlt etwas, aus dem Sortiment kombinieren: 27 kΩ als **22 kΩ + 4,7 kΩ in Reihe** (26,7 kΩ: bei 12,6 V liegen 3,43 V am Eingang, bei 11,4 V 3,11 V, Schwelle 2,64 V). Nicht 22 kΩ allein (3,9 V, zu viel für den MCP23017) und nicht 33 kΩ allein (bei 11,4 V nur 2,65 V, zu knapp).
- [ ] DigiKey: Datei hochladen, 41 Zeilen, kein Board. Versand 0 €, UPS mit DDP.
- [ ] Amazon: nur „Versand durch Amazon“. D4184 das Angebot aus Abschnitt 2 (B0GXDLXPW4), Preis notieren. JST-XH mit AWG 22.
- [ ] Eckstein: Teillieferung für den 5-V-Wandler.
- [ ] RS: genau **E33-VT652-M45T** (RS-Nr. 241-2353). **Nicht E33-VT6C2-M45T** (RS 241-2357, 241-2358): Das ist die Variante mit **32 Rasten**, gewählt sind 16 ([17](../docs/konzept/17_encoder.md)).

## Beim Auspacken prüfen

- [ ] **Board-Nachbau:** 44 Pins in der richtigen Reihenfolge, Pin der RGB-LED, Lötbrücke zwischen USB und 5-V-Pin offen (Verbindungstabelle, Baugruppe C). Stimmt die Pinbelegung nicht, nicht verbauen.
- [ ] **Mitgeliefertes:** Gravity-Kabel bei KIT0021 und SEN0205, Adapterkabel bei DFR0523, Stiftleisten bei den Pololu- und Adafruit-Modulen, Schraubklemmen beim INA219. Fehlt etwas, vor dem Aufbau nachbestellen.
- [ ] **D4184:** zwei Chips mit Aufdruck „D4184“ und dem Logo von Alpha & Omega, kein Optokoppler. Die Produktfotos zeigen nicht unbedingt den gelieferten Stand. Jedes Modul messen und unter Last testen ([08](../docs/konzept/08_offene_fragen_und_ideen.md)). Was durchfällt, gegen ein Reservemodul tauschen.
- [ ] **Sicherungen:** F7 und F8 flink (Littelfuse 217), alle anderen träge (213).
- [ ] **Encoder:** E33-VT652-M45T (Achse Typ 45).
- [ ] **RTC:** Reihenfolge der Pins am Modul ablesen, Buchsenleiste X9 danach zuschneiden.
- [ ] **INA219 für U14:** Lötbrücke A0 schließen (Adresse 0x41).

## Damit nichts fehlt

Entstanden aus dem vergessenen HUB75-Kabel ([15](../docs/konzept/15_review.md), „Funde aus der Bestellung“). Vor jeder Bestellung und nach jeder Änderung an dieser Liste durchgehen:

1. **„Vorhanden“ nur nach Nachsehen.** Ein Teil steht unter „Schon vorhanden“ nur, wenn der Nutzer es gesehen hat, mit Datum. „Liegt meist bei“ zählt nicht.
2. **Jede Verbindung nach außen hat zwei Enden.** Für jedes Teil außerhalb der Platine und jedes Kabel im Aufbauplan (`aufbauplan/verbindungen.json`, Liste „kabel“) steht in der Tabelle unten, woher Kabel und Gegenstecker kommen. Kommt ein Anschluss dazu, kommt auch eine Zeile dazu.
3. **Zubehör, das nicht mitgeliefert wird:** Bei jedem Gerät mit Netz- oder Datenanschluss klären, was im Karton liegt (Netzteil: kein Kaltgerätekabel).
4. **Werkzeug und Verbrauchsmaterial abfragen,** nicht als „falls nicht vorhanden“ stehen lassen.
5. **Lieferbarkeit vor der Auswahl:** Bevor ein Teil ins Konzept kommt, Lebenszyklus („End of Life“, „Last Time Buy“) und Lager bei mindestens zwei Händlern für Privatkunden prüfen (E118, E119).
6. **Was der Aufbau-Schritt zusätzlich braucht:** Breadboard-Phase: HUB75-Adapter (selbst gebaut, Verbindungstabelle D), ATtiny programmieren mit dem Arduino Uno („Arduino as ISP“): Der Uno braucht dafür einen Elko zwischen RESET und GND, üblich sind 10 µF. Die 100 µF aus dem Starter-Kit gehen in der Regel auch.
7. **Warenkorb gegen Liste:** Nach dem Hochladen die Zeilenzahl vergleichen. Fehlende Zeilen sind oft Teile, die nicht lieferbar sind.
8. **Teilenummern statt Namen** in Stücklisten (MKDS 3/2-5,08 findet Octopart nur als 1711725), jeden Export mit `octopart/pruefen.py` prüfen.
9. **Jedes Teil mit konkretem Angebot.** Steht nur ein Gattungsname in der Liste (z. B. „D4184-Modul“), vor der Bestellung ein Angebot auswählen, den Link eintragen und Fotos und Beschreibung gegen die Prüfregel in [`octopart/typpruefung.csv`](octopart/typpruefung.csv) prüfen. Unter einem Gattungsnamen verkaufen Händler oft mehrere Bauformen.

### Kabel und Gegenstecker nach außen (Stand 30.10.2026)

| Verbindung | Woher |
|---|---|
| Steckdose → Netzteil | Kaltgerätekabel (Amazon) |
| Netzteil → X1 | Stecker R7B am Netzteil, Einbaubuchse X1 (DigiKey) |
| X1 → X2 und Leistungspfade | Litze 2,5 mm² (Amazon), Aderendhülsen (vorhanden) |
| X4 → Matrix (HUB75) | Flachbandkabel W2 (Amazon). Auf dem Breadboard der selbstgebaute Adapter |
| X5 → Matrix (Strom) | Stromkabel der Matrix (vorhanden), vorgecrimptes JST-XH-Kabel AWG 22 (Amazon) |
| X6 → Encoder | Trägerplatinchen aus Lochraster mit gewinkelter Stiftleiste (Set), Dupont-Kabel (vorhanden) |
| X24 → Piezo | Zwei Adern (Dupont-Kabel oder Litze) an den Piezo gelötet, Schrumpfschlauch |
| X7, X8 → Temperaturfühler | Gravity-Kabel aus KIT0021 (beim Auspacken prüfen) |
| X9 → RTC | Modul in Buchsenleiste gesteckt (Set) |
| X10 → Lichtsensor | Dupont-Kabel Buchse–Buchse, 4 Adern, ca. 40 cm (vorhanden) |
| X12, X13 → Füllstand | Gravity-Kabel aus SEN0205 (beim Auspacken prüfen) |
| X14 → Leckagesensor | Dupont-Kabel Buchse–Buchse, 3 Adern (vorhanden) |
| X15 → CO2-Ventil | Hohlstecker am Ventilkabel (vorhanden) |
| X16 → Nebler | Hohlstecker am Mistflow (vorhanden) |
| X17 → Umwälzpumpe | Pumpenkabel (vorhanden, USB-Stecker wird abgeschnitten, E95), JST-XH (Amazon) |
| X18, X19 → Dosierpumpen | Adapterkabel aus DFR0523 (beim Auspacken prüfen) |
| Board → PC | USB-C-Datenkabel (vorhanden) |
| ATtiny → Arduino Uno | Breadboard und Steckbrücken (vorhanden) |
