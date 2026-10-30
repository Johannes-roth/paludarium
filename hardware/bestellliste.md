# Bestellliste Prio 1–4

*Stand: 30. Oktober 2026. **Wird gerade umgestellt:** Abschnitt 3 (Reichelt) kommt künftig von DigiKey, von den Widerständen nur die 1-W-Typen (der Rest ist vorhanden), Stift- und Buchsenleisten, Dupont-Kabel, Litze und CR1220 als Sets bei Amazon. Die gewählten Typen stehen schon in der [Preismatrix](preismatrix.md), diese Liste wird nach dem nächsten Octopart-Export neu nach Händlern geordnet. Davor am selben Tag: Preisvergleich in die [Preismatrix](preismatrix.md) verlegt. Davor am selben Tag: Encoder Elma E33 gleich mit der ersten Bestellung, KY-040 entfällt (E117). Kalibrierlösung für den Leitwert ist vorhanden. Davor 29.10.: Review von PR #23: IC-Sockel 8-polig mit gedrehten Kontakten (E114). Davor: Schritt 4 des Technik-Reviews ([15](../docs/konzept/15_review.md)): Kabel Buchse–Buchse für den Leckagesensor und gewinkelte Stiftleiste ergänzt, Strommesser entschieden (E115). Davor: Review von PR #20: Board N8R8 bei DigiKey statt N16R8 bei Mouser (E108, V72), Wannenstecker X4 ergänzt, R73/R74 erst nach Messung. Davor 28.10.: Neu angelegt nach Schritt 3 des Technik-Reviews ([15](../docs/konzept/15_review.md)), aus den Bauteillisten der [Verbindungstabelle](verbindungstabelle.md) (Spalte „Prio“, 1 bis 4 und „Option“). Bestellt wird erst nach dem zweiten Blick von außen (E107, [18](../docs/konzept/18_projektplan.md)).*

> **Wichtig: Preise und Lieferbarkeit sind fast alle NICHT geprüft.** Geprüft sind nur der SUP53P06-20-E3 (Mouser, ca. 3,72 €, lieferbar, 28.10.) und das Board ESP32-S3-DevKitC-1-N8R8 (DigiKey 50 Stück vorrätig, Mouser vergriffen, vom Nutzer geprüft am 29.10.2026). Alle anderen Preise sind Schätzungen. Die Recherche wurde zweimal von Nutzungsgrenzen unterbrochen, die Ergebnisse der ersten Runde sind verloren gegangen, und seit dem Abend des 28.10. sind Seitenabrufe bis zum 31.10.2026, 5 Uhr gesperrt (Einzelheiten in [15](../docs/konzept/15_review.md), „Grenzen dieses Durchgangs“). Links sind deshalb meist **Suchseiten** der Händler, keine geprüften Produktseiten. Vor dem Bestellen im Warenkorb Preis, Lagerbestand und genaue Typbezeichnung prüfen. Preise und Lager je Händler stehen in der [Preismatrix](preismatrix.md).

Die Kennzeichen (U4, Q1, …) verweisen auf die Verbindungstabelle. Bei Kleinteilen ist Reserve eingerechnet.

## Was nicht auf der Liste steht

- **Schon vorhanden:** LED-Matrix mit Flachbandkabel (W2, [13](../docs/konzept/13_led_matrix.md)), DOOA Mistflow und Umwälzpumpe JYC-D1022 ([12](../docs/konzept/12_bestand_dooa.md)), CO2-Set mit 12-V-Magnetventil (bestellt), Arduino Uno (Programmer für den ATtiny, E85), Kalibrierlösung für den Leitwert.
- **Später:** Prio 5 (Atlas Mini Conductivity K 1.0 Kit, X11), Prio 6 (F2, F3, M4–M6, X20–X23, Q13, R55–R62, C15, Kühlkörperfühler, Heizer, Peltier, Lüfter). Vor Prio 6 den Hauptschalter neu entscheiden (E112, [08](../docs/konzept/08_offene_fragen_und_ideen.md)).
- **Werkzeug und Verbrauchsmaterial, falls nicht vorhanden:** Breadboards und Steckbrücken, EPLZON-Lochrasterplatinen, Aderendhülsen mit Crimpzange (Schraubklemmen immer mit Aderendhülsen), Schrumpfschlauch, Lötzinn, Multimeter.

## 1 · DigiKey und Mouser

Das Board gibt es am 29.10.2026 nur bei DigiKey. Ob DigiKey auch die übrigen Teile dieses Abschnitts führt, ist nicht geprüft. Wenn ja, alles dort bestellen: Ohne das Board liegt die Bestellung bei Mouser unter der Grenze für freien Versand (ca. 50 €).

| Kennz. | Prio | Teil | Genauer Typ | Menge | Preis ca. | Link |
|---|---|---|---|---|---|---|
| U4 | 1 | Controller-Board | Espressif **ESP32-S3-DevKitC-1-N8R8** („ESP32-S3-WROOM-1-N8R8 DEV BRD“), Original, kein N16R8, kein „1U“, keine Variante mit „V“ (E108, V72) | 2 (1 Reserve) | 2 × 15–18 € | [DigiKey](https://www.digikey.com/en/products/detail/espressif-systems/ESP32-S3-DEVKITC-1-N8R8/15295894) (**am 29.10.2026 vorrätig**) |
| Q1, Q9, Q11 | 2, 4 | P-Kanal-MOSFET | Vishay **SUP53P06-20-E3**, TO-220 (E112) | 4 (1 Reserve) | 4 × 3,72 € (**geprüft**) | [Suche](https://www.mouser.de/c/?q=SUP53P06-20-E3), Alternative [Farnell 1684102](https://de.farnell.com/vishay/sup53p06-20-e3/mosfet-p-to-220/dp/1684102) |
| X1 | 1 | Einbaubuchse Netzteil | Kycon **KPJX-PM-4S** (passt zum Stecker R7B, E81) | 1 | 4–7 € | [Suche](https://www.mouser.de/c/?q=KPJX-PM-4S) |
| LS1 | 2 | Piezo | Murata **PKM22EPPH4001-B0** | 2 (1 Reserve) | 2 × 1–2 € | [Suche](https://www.mouser.de/c/?q=PKM22EPPH4001-B0) |

Zwischensumme ca. 50–65 €, davon Board bei DigiKey ca. 30–36 €.

## 2 · Maker-Händler: Pololu, Adafruit, DFRobot

Vorschlag Berrybase oder Eckstein (beide in Deutschland, führen die drei Marken). Ob jeder Artikel dort lieferbar ist, ist nicht geprüft. Mouser führt Adafruit und DFRobot ebenfalls, dann ließe sich mit Abschnitt 1 zusammenlegen.

| Kennz. | Prio | Teil | Genauer Typ | Menge | Preis ca. | Link |
|---|---|---|---|---|---|---|
| U1 | 1 | Buck 12 → 5 V | Pololu **D36V50F5** (5,5 A) | 1 | 27–32 € | [Berrybase](https://www.berrybase.de/en/pololu-d36v50f5-5v-5.5a-step-down-voltage-regulator), [Eckstein](https://eckstein-shop.de/Pololu-5V-55A-Step-Down-Voltage-Regulator-D36V50F5-EN) |
| U11 | 3 | Boost 12 → 24 V | Pololu **U3V50F24** | 1 | 18–23 € | [Pololu, mit Händlerliste](https://www.pololu.com/product/2569/distributors) |
| U12 | 4 | Buck 12 → 6 V | Pololu **D36V50F6** | 1 | 27–32 € | [Suche Eckstein](https://eckstein-shop.de/navi.php?qs=D36V50F6) |
| X4 | 1 | HUB75-Breakout fürs Breadboard | Adafruit **2104** (IDC Breakout Helper 2x8) | 1 | 3–4 € | [Adafruit](https://www.adafruit.com/product/2104) |
| U9 | 2 | Lichtsensor | Adafruit **4162** (VEML7700) | 1 | 5–7 € | [Adafruit](https://www.adafruit.com/product/4162) |
| U13, U14 | 3 | Strommesser | INA219-Modul, Vorschlag Adafruit **904** (Shunt 0,1 Ω, Lötbrücken für die Adresse) | 3 (1 Reserve) | 3 × 10–12 € | [Adafruit](https://www.adafruit.com/product/904) |
| – | 4 | Leckagesensor | Adafruit **4965** | 1 | 3–4 € | [Adafruit](https://www.adafruit.com/product/4965) |
| U8 | 2 | RTC | DFRobot **DFR0821** (DS3232) | 1 | 6–9 € | [Suche Eckstein](https://eckstein-shop.de/navi.php?qs=DFR0821) |
| – | 4 | Temperaturfühler | DFRobot **KIT0021** (DS18B20 mit Adapter) | 2 | 2 × 8–10 € | [Suche Eckstein](https://eckstein-shop.de/navi.php?qs=KIT0021) |
| – | 4 | Füllstandssensor | DFRobot **SEN0205** | 2 | 2 × 9–12 € | [Suche Eckstein](https://eckstein-shop.de/navi.php?qs=SEN0205) |
| – | 4 | Dosierpumpe (ATO, Dünger) | DFRobot **DFR0523** | 2 | 2 × 25–32 € | [Suche Eckstein](https://eckstein-shop.de/navi.php?qs=DFR0523) |

Zwischensumme ca. 230–290 €. **Strommesser:** Die Frage zum Kurzschluss hinter U13 ist entschieden (E115): Die Firmware schaltet den Nebler bei Überstrom ab, das Modul bleibt Adafruit 904. Sie werden erst für Prio 3 gebraucht.

## 3 · Reichelt: ICs, Transistoren, Kleinteile, Sicherungen, Stecker

Links sind Suchseiten. Bei Widerständen ist ein Sortiment einfacher als einzelne Werte.

**ICs und Halbleiter**

| Kennz. | Prio | Teil | Genauer Typ | Menge | Preis ca. | Link |
|---|---|---|---|---|---|---|
| U2 | 2 | Watchdog | **ATtiny85-20PU** (DIP-8) | 2 (1 Reserve) | 2 × 1,50–2,50 € | [Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=ATtiny85-20PU) |
| U5 | 2 | I/O-Erweiterung | **MCP23017-E/SP** (DIP-28 schmal) | 2 (1 Reserve) | 2 × 1,50–2,50 € | [Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=MCP23017-E%2FSP) |
| U6, U7 | 1 | Pegelwandler | **74HCT245** DIP-20, **HCT, nicht HC** | 3 (1 Reserve) | 3 × 0,50–1 € | [Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=74HCT245) |
| U3 | 2 | Regler Watchdog | **MCP1702-3302E/TO** | 2 (1 Reserve) | 2 × 0,50–1 € | [Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=MCP1702-3302) |
| – | 1, 2 | IC-Sockel | 8-polig **mit gedrehten Kontakten** (2, für den ATtiny, E114), 20-polig (3), 28-polig schmal (2) | 7 | 2–4 € | [Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=IC-Sockel) |
| Q2–Q5, Q7, Q8, Q10, Q12 | 2–4, Option | Kleinsignaltransistor | **BC547B** (oder C) | 20 | 1–2 € | [Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=BC547B) |
| Q6 | Option | 12-V-Schalter Piezo | **BC557B** | 5 | unter 1 € | [Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=BC557B) |
| D1 | 2 | Schottky-Diode | **1N5819** | 5 | unter 1 € | [Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=1N5819) |
| D2, D3 | 4 | Schottky-Diode | **BAT85** (Ersatz BAT43) | 5 | ca. 1 € | [Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=BAT85) |
| D4 | 2 | Freilaufdiode | **1N4007** | 5 | unter 1 € | [Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=1N4007) |

**Widerstände:** ein Sortiment Metallschicht 0,6 W, Reihe E12 (enthält alle Werte unten, 0,6 W statt 0,25 W schadet nirgends), ca. 10–20 € ([Suche](https://www.reichelt.de/index.html?ACTION=446&SEARCH=Widerstandssortiment+Metallschicht)). Prüfen, dass jeder Wert in ausreichender Zahl drin ist, sonst einzeln nachkaufen. Dazu einzeln: **47 Ω, 1 W, Metallschicht** für R67, R68, 5 Stück, ca. 1–2 €.

| Wert | Kennzeichen (Prio 1–4 und Option) | Bedarf |
|---|---|---|
| 47 Ω (0,6 W) | R69–R72 | 4 |
| 100 Ω (0,6 W) | R29, R31 | 2 |
| 220 Ω | R11 | 1 |
| 1 kΩ | R30, R40, R44, R47, R50, R53 | 6 |
| 2,2 kΩ | R2 | 1 |
| 4,7 kΩ | R18, R19, R27, R73, R74 (R73, R74 erst nach Messung einlöten, C07) | 5 |
| 10 kΩ | R1, R3, R5, R7, R9, R12, R14, R16, R20–R26, R32–R34, R36–R39, R41, R43, R45, R49, R51, R64, R66 | 29 |
| 27 kΩ | R63, R65 | 2 |
| 100 kΩ | R4, R6, R8, R10, R13, R15, R28, R35, R42, R46, R48, R52, R54 | 13 |

**Kondensatoren**

| Kennz. | Prio | Typ | Menge | Preis ca. |
|---|---|---|---|---|
| C5, C8–C10, C16, C17 | 1, 2 | 100 nF / 50 V, Keramik, radial | 20 | ca. 2 € |
| C6, C7 | 2 | 1 µF / 50 V, Keramik X7R, radial | 5 | 1–2 € |
| C4 | 2 | 3,3 µF / 50 V, Keramik X7R, RM 5,08 mm | 3 | 1–2 € |
| C3 | 2 | 220 nF / 100 V, Folie, RM 5 mm (z. B. WIMA MKS2) | 3 | ca. 1 € |
| C11–C13 | 2 | 10 nF / 50 V, Keramik | 10 | unter 1 € |
| C1, C14 | 2, 4 | 1000 µF / 25 V, 105 °C, low-ESR, RM 5 mm (25 V auch für C14, ein Typ für beide) | 3 | 2–3 € |
| C2 | 1 | 470 µF / 16 V (oder 25 V), 105 °C | 2 | ca. 1 € |

**Sicherungen 5 × 20 mm** (je eine Packung, ca. 1–2 € pro Wert)

| Kennz. | Prio | Wert |
|---|---|---|
| F1, F5 | 1, 4 | 3,15 A **träge** |
| F4 | 3 | 4 A **träge** |
| F6 | 2 | 2 A **träge**, dazu 1 A träge für den Fall, dass die Messung am Ventil es erlaubt |
| F7 | 3 | 1 A **flink** |
| F8 | 1 | 2,5 A **flink** |

**Stecker, Leisten, Kabel**

| Kennz. | Prio | Teil | Genauer Typ | Menge | Preis ca. |
|---|---|---|---|---|---|
| X4 | 1 | Wannenstecker HUB75 für die Platine | 2 × 8, gerade, 2,54 mm, z. B. **WSL 16G** (auf dem Breadboard reicht der Adafruit 2104) | 2 (1 Reserve) | unter 1 € |
| X2 | 1 | Einspeiseklemme | Phoenix Contact **MKDS 3/2-5,08** (24 A, bis 2,5 mm²) | 2 (1 Reserve) | 2 × 1,50–2,50 € |
| X6–X8, X10, X12–X14, X18, X19, X24, X3 | 1–4, Option | Stiftleisten | 1 × 40, gerade, 2,54 mm, zum Abbrechen (X3 aus einer 2 × 40) | 5 + 1 | 2–3 € |
| U4, X9, Module | 1, 2 | Buchsenleisten | 1 × 40, 2,54 mm, auf Länge kürzen (2 × 22 für das DevKitC) | 6 | 4–6 € |
| X5, X17 | 1, 3 | JST-XH 2-polig | Stiftleiste gerade mit Gegenstecker und Crimpkontakten, oder vorgecrimpte Kabel (siehe Abschnitt 6) | je 2 | 1–2 € |
| X15, X16 | 2, 3 | Hohlstecker-Einbaubuchse | 5,5 × 2,1 mm, **Gehäuse aus Kunststoff** (E80) | 3 (1 Reserve) | 3 × 1–3 € |
| – | 2 | Knopfzelle für U8 | CR1220 | 2 | 1–2 € |
| W1 | 1 | Litze | 2,5 mm², rot und schwarz | je 1 m | 3–5 € |
| – | 1–4 | Litze | 1,5 mm², 0,75 mm², 0,5 mm², je rot und schwarz | je einige m | 10–15 € |
| X10 | 2 | Kabel zum Lichtsensor | 4-adrig, ca. 40 cm | 1 m | 1–2 € |
| X14 | 4 | Kabel zum Leckagesensor | Steckbrücken **Buchse–Buchse** (Dupont), ca. 30–50 cm. Der Adafruit 4965 hat eine Stiftleiste, keinen JST-PH-Stecker (Schritt 4). Entfällt, falls vorhanden | 3 (besser ein Set) | 1–3 € |
| – | 2 | Stiftleiste gewinkelt | 1 × 40, 2,54 mm, **gewinkelt**, für das Trägerplatinchen des Encoders (Bauteile E, E117) | 1 | unter 1 € |

**Hohlbuchsen:** Der genaue Typ ist **nicht festgelegt**. Die Buchse HEBL 21 von Reichelt ist aus Metall und fällt weg: Über ein Metallgehäuse könnte die geschaltete Masse von CO2 oder Nebler mit anderen Teilen verbunden werden. Beim Bestellen auf „Kunststoff“ im Datenblatt achten.

Zwischensumme Reichelt ca. 70–110 €.

## 4 · RS oder Farnell: Netzteil, Encoder

| Kennz. | Prio | Teil | Genauer Typ | Menge | Preis ca. | Link |
|---|---|---|---|---|---|---|
| – | 1 | Netzteil | Mean Well **GST220A12-R7B** (12 V, 15 A, Stecker R7B, E29, E81) | 1 | 55–75 € | [RS 1176154](https://de.rs-online.com/web/p/steckernetzteile/1176154), [Farnell 2815872](https://de.farnell.com/mean-well/gst220a12-r7b/adaptor-ac-dc-12v-15a/dp/2815872) |
| – | 2 | Encoder | Elma **E33-VT652-M45T** (E68, E117) | 1 | 30–50 €, sehr unsicher | Farnell-Bestellnummer 3935230 ([08](../docs/konzept/08_offene_fragen_und_ideen.md)) |

Bei RS die genaue Bezeichnung GST220A12-**R7B** prüfen, der Treffer nannte nur „GST220A“. Der Encoder kommt gleich mit dieser Bestellung, er wird auch auf dem Breadboard verwendet (E117). Gefunden wurde er bisher nur bei Farnell, das Netzteil dann am besten auch dort bestellen, das spart einen Versand. Die Variante läuft womöglich aus: Ist sie nicht mehr lieferbar, eine der anderen Achsen aus [17](../docs/konzept/17_encoder.md) wählen.

## 5 · Wittko: Sicherungshalter

| Kennz. | Prio | Teil | Genauer Typ | Menge | Preis ca. | Link |
|---|---|---|---|---|---|---|
| F1–F8 | 1, 2 | Sicherungshalter | 5 × 20 mm, Printmontage, **RM 15 mm**, 10 A, mit Haube (E49) | 10 Stück (8 gebraucht) | 3–6 € | [Wittko](https://wittko.eu/product-10-stueck-sicherungshalter-5x20mm-fuer-printmontage-rm-15-mm-10-a-250-v) |

## 6 · Amazon oder AZ-Delivery: einfache Module

| Kennz. | Prio | Teil | Genauer Typ | Menge | Preis ca. | Link |
|---|---|---|---|---|---|---|
| M1, M2, M3 | 2, 3 | Lastschalter | **D4184-Modul, Bauform mit zwei MOSFETs ohne Optokoppler** (E94). Die Bauform mit Optokoppler arbeitet erst ab ca. 6 V Last und ist für die Umwälzpumpe ungeeignet | 5er-Pack (M4, M5 für Prio 6 gleich mit) | 8–15 € | [Suche](https://www.amazon.de/s?k=D4184+MOSFET+Modul) |
| X5, X17, X24 | 1–3 | JST-XH-Set | Stiftleisten und vorgecrimpte Kabel 2-, 3- und 4-polig, möglichst schwarz (E99) | 1 Set | 10–15 € | [Suche](https://www.amazon.de/s?k=JST+XH+2.54+vorgecrimpt) |

Bei den D4184 auf die Fotos achten: zwei MOSFETs nebeneinander, kein vierbeiniger Optokoppler. Nach Ankunft jedes Modul messen ([08](../docs/konzept/08_offene_fragen_und_ideen.md)).

## Summe (geschätzt)

| Händler | ca. |
|---|---|
| DigiKey und Mouser | 50–65 € |
| Maker-Händler | 230–290 € |
| Reichelt | 70–110 € |
| RS oder Farnell (mit Encoder) | 85–125 € |
| Wittko | 3–6 € |
| Amazon oder AZ-Delivery | 18–30 € |
| **Zusammen** | **ca. 455–625 € plus Versand** |

Größte Posten: die drei Pololu-Wandler (ca. 70–90 €), die beiden Dosierpumpen (ca. 50–65 €) und das Netzteil. Versand: bei sieben Händlern mehrmals, Zusammenlegen spart (z. B. die Mouser-Teile mit dem Board bei DigiKey, Adafruit und DFRobot über einen der beiden).

## Beim Bestellen prüfen

- [ ] Preise und Lagerbestand im Warenkorb (siehe Hinweis oben).
- [ ] DevKitC genau **-N8R8** („ESP32-S3-WROOM-1-N8R8 DEV BRD“), Original von Espressif, kein „1U“ (externe Antenne), keine Variante mit „V“, kein Nachbau.
- [ ] **74HCT245**, nicht 74HC245.
- [ ] MCP23017 und ATtiny85 in der **DIP**-Bauform (E/SP bzw. 20PU).
- [ ] D4184 in der Bauform ohne Optokoppler.
- [ ] Hohlbuchsen mit Kunststoffgehäuse.
- [ ] Sicherungen: F7 und F8 **flink**, alle anderen **träge**.
- [ ] Strommesser: Adafruit **904** (Frage zum Kurzschluss hinter U13 entschieden, E115).
- [ ] Für den Leckagesensor Steckbrücken **Buchse–Buchse** (nicht Stecker–Stecker).
- [ ] Netzteil mit Stecker **R7B** (passend zu X1).
- [ ] Encoder genau **E33-VT652-M45T** (Achse Typ 45, [17](../docs/konzept/17_encoder.md)).
