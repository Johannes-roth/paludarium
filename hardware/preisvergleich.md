# Preisvergleich Prio 1–4

*Stand: 30. Oktober 2026, zweiter Durchgang. Quellen: Octopart-BOM-Export des Nutzers vom 30.10.2026 ([`octopart_export_2026-10-30.csv`](octopart_export_2026-10-30.csv), Live-Preise und Lager der Distributoren) und Shopseiten von Eckstein und Berrybase, am 30.10. direkt geöffnet. Grundlage ist die [Bestellliste](bestellliste.md) nach PR #24.*

Preise von Distributoren (DigiKey, Mouser, Farnell) sind **netto**, in Klammern brutto mit 19 % MwSt. Eckstein, Berrybase, Conrad und Reichelt zeigen brutto.

## Warenkörbe

### 1 · DigiKey: fest (Octopart-Export)

| Kennz. | Teil | Menge | Stückpreis | Summe | Lager |
|---|---|---|---|---|---|
| U4 | ESP32-S3-DevKitC-1-N8R8 | 2 | 13,17 € | 26,34 € | 50 |
| X1 | Kycon **KPJX-PM-4S** (ohne Schirmblech, wie in E81) | 1 | 2,15 € | 2,15 € | 21 114 |
| U13, U14 | Adafruit 904 (INA219) | 3 | 8,74 € | 26,22 € | 1 039 |
| – | Adafruit 4965 (Leckagesensor) | 1 | 1,71 € | 1,71 € | 153 |
| – | DFRobot SEN0205 | 2 | 6,06 € | 12,12 € | 212 |
| – | DFRobot DFR0523 | 2 | 21,07 € | 42,14 € | 23 |
| D4 | 1N4007 | 5 | 0,21 € | 1,05 € | 419 898 |
| | | | | **111,73 € (132,96 €)** | |

### 2 · DigiKey oder Mouser: Preis aus zweitem Export

Für diese Zeilen hat Octopart Anbieter gewählt, bei denen Privatkunden in Deutschland nicht oder nur unklar bestellen können (Farnell, RC Electronics), oder das falsche Teil gefunden (4162). Die Preise unten sind die günstigsten aus dem Export. Bei DigiKey oder Mouser liegen sie erfahrungsgemäß in ähnlicher Höhe, genau zeigt es erst ein zweiter Export mit DigiKey und Mouser als bevorzugten Händlern.

| Kennz. | Teil | Menge | im Export | Summe |
|---|---|---|---|---|
| Q1, Q9, Q11 | SUP53P06-20-E3 | 4 | 1,78 € (RC Electronics) | 7,14 € |
| U2 | ATtiny85-20PU | 2 | 1,37 € (RC Electronics) | 2,74 € |
| U5 | MCP23017-E/SP | 2 | 1,10 € (RC Electronics) | 2,21 € |
| U6, U7 | SN74HCT245N | 3 | 0,26 € (RC Electronics) | 0,78 € |
| U3 | MCP1702-3302E/TO | 2 | 0,43 € (RC Electronics) | 0,86 € |
| Q2–Q5, Q7, Q8, Q10, Q12 | BC547B | 20 | 0,07 € (Farnell) | 1,45 € |
| Q6 | BC557B | 5 | 0,10 € (Farnell) | 0,49 € |
| D1 | 1N5819 | 5 | 0,13 € (Mouser, 10er) | 1,27 € |
| D2, D3 | BAT85 | 5 | 0,05 € (RC Electronics) | 0,27 € |
| LS1 | Murata PKM22EPPH4001-B0 | 2 | 0,57 € (Farnell) | 1,14 € |
| X4 | Adafruit 2104 | 1 | 1,12 € (Mouser) | 1,12 € |
| U8 | DFRobot DFR0821 | 1 | 10,35 € (Farnell, 8 lagernd) | 10,35 € |
| – | DFRobot KIT0021 | 2 | 6,47 € (Farnell, 36 lagernd) | 12,94 € |
| U9 | Adafruit 4162 (VEML7700) | 1 | **falsch zugeordnet:** Octopart fand nur den Sensor-Chip (0,25 €), nicht das Modul | ca. 5 € |
| | | | | **ca. 48 € (ca. 57 €)** |

### 3 · Eckstein: Pololu-Wandler (Shopseiten am 30.10. geöffnet)

| Kennz. | Teil | Preis brutto | Lieferzeit laut Shop |
|---|---|---|---|
| U1 | D36V50F5 | 41,59 € | ca. 8–10 Tage |
| U12 | D36V50F6 | 41,59 € | ca. 8–10 Tage, „selten verkauft, meist nicht aktiv gelagert“ |
| U11 | U3V50F24 | 38,02 € | ca. 8–10 Tage, ebenso |
| | | **121,20 €** | |

Octopart führt für die drei Wandler keinen Händler. **Berrybase** hat den D36V50F5 für 34,95 €, am 30.10. aber **nicht verfügbar**. D36V50F6 und U3V50F24 führt Berrybase nicht.

### 4 · Netzteil Mean Well GST220A12-R7B

| Händler | Preis | Hinweis |
|---|---|---|
| Schukat | 62,80 € netto (74,73 €), 74 lagernd | aus dem Octopart-Export. Liefert nach eigener Ausrichtung an Gewerbe, für Privatkunden prüfen |
| Conrad | ca. 73,90 € brutto, 101 lagernd | aus der Händlerübersicht von Conrad, Seite nicht einzeln geöffnet |
| Reichelt | 82,95 € brutto | aus der Händlerübersicht, Seite nicht einzeln geöffnet |

### 5 · Encoder Elma E33-VT652-M45T

| Händler | Preis | Hinweis |
|---|---|---|
| Farnell | 33,90 € netto (**40,34 €**), 100 lagernd | aus dem Octopart-Export. **Farnell Deutschland liefert nur an Gewerbe.** |

Der erste Durchgang nannte ca. 30 €, das war falsch. 40,34 € deckt sich mit dem Wert in [17](../docs/konzept/17_encoder.md).

### 6 · Noch nicht geprüft (Schätzung aus der Bestellliste)

| Was | Schätzung |
|---|---|
| Reichelt: Einspeiseklemme MKDS 3/2-5,08 (Octopart ohne Angebot), Widerstandssortiment, Kondensatoren, IC-Sockel, Sicherungen, Stift- und Buchsenleisten, Hohlstecker-Einbaubuchsen, CR1220, Litze | ca. 55–90 € |
| Amazon oder AZ-Delivery: D4184-Module, JST-XH-Set | ca. 18–30 € |
| Wittko: Sicherungshalter RM 15 mm | ca. 3–6 € |

## Summe

| Block | brutto |
|---|---|
| 1 · DigiKey fest | 132,96 € |
| 2 · DigiKey/Mouser, Preis aus zweitem Export | ca. 57 € |
| 3 · Eckstein | 121,20 € |
| 4 · Netzteil | 73,90–82,95 € |
| 5 · Encoder | 40,34 € |
| 6 · nicht geprüft | ca. 76–126 € |
| **Zusammen** | **ca. 500–560 € plus Versand** |

Davon sind rund 425 € mit Live-Preisen belegt, der Rest sind Kleinteile.

## Offen vor dem Bestellen

- **Encoder:** Wie kommt der E33 zu dir, wenn Farnell nur an Gewerbe liefert?
- **Block 2:** Im Octopart-BOM-Tool DigiKey und Mouser als bevorzugte Händler einstellen, neu exportieren. Dann stehen auch dort feste Preise.
- **Netzteil:** Bei Conrad im Warenkorb bestätigen, ob 73,90 € brutto auch für Privatkunden gelten.
