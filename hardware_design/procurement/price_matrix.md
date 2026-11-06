---
type: topic
status: current
description: Preise und Lager der Module bei jedem Händler und der Kleinteile bei DigiKey, mit Prüfergebnis pro Zelle und der Arbeitsweise, wie die Matrix gefüllt wird.
decisions: [E118, E119, E120, E121, E130]
---
# Preismatrix: Module bei jedem Händler, Kleinteile bei DigiKey

Alle Zeilen der [Bestellliste](order_list.md), nur Preise für Privatkunden. Wird in Durchgängen gefüllt, siehe „So wird die Matrix gefüllt“ unten.

**Zelle:** Stückpreis **brutto** · Lager · Link · Prüfergebnis · Quelle und Datum.
- **✓** = richtiges Teil: Teilenummer, Hersteller, Gehäuse, Preisspanne und Lager passen zu den Regeln in [`octopart/type_checks.csv`](octopart/type_checks.csv).
- **⚠** = richtiges Teil mit Haken, z. B. Mindestmenge größer als der Bedarf.
- **✗** = Octopart hat ein anderes Teil zugeordnet. Zählt nicht.
- **kein Angebot** = Octopart hat bei diesem Händler kein lieferbares Angebot gefunden. Heißt nicht sicher, dass er das Teil nicht führt.
- **offen** = noch nicht geprüft. **–** = Händler führt das Teil nicht (auf der Shopseite geprüft).
- **Prüfregel:** Jede Zeile hat eine Regel in [`octopart/type_checks.csv`](octopart/type_checks.csv), auch die Teile ohne Octopart-Angebot: was genau stimmen muss, plausible Preisspanne, bekannte Verwechslungen. Ein Shop-Eintrag bekommt ✓ nur, wenn er dagegen geprüft ist.
- **S** = Shopseite direkt geöffnet. **O** = Octopart. Octopart liefert netto, hier mal 1,19 gerechnet. **N** = vom Nutzer im Shop geprüft (Suche, Lagerstand). „– · Suche o. Treffer · N“ heißt: Die Suche im Shop nach Teilenummer und Name hat nichts ergeben. Treffer aus Suchmaschinen zählen nicht.

**Regel ab Durchgang 3 (E130):** Bei mehreren Händlern verglichen werden nur noch die Module in der ersten Tabelle. Alles andere (ICs, Halbleiter, passive Bauteile, Sicherungen, Stecker) kommt von **einem** Händler: **DigiKey**, weil dort ohnehin bestellt wird (Netzteil, Sensoren und Module). Was DigiKey nicht führt, nur in großen Mindestmengen verkauft oder was als Set billiger ist, geht zuerst zu einem Händler, bei dem ohnehin bestellt wird (Amazon, RS, Eckstein oder Botland), erst danach zu einem neuen. Jede gewählte Herstellernummer hat eine Prüfregel in [`octopart/type_checks.csv`](octopart/type_checks.csv). Mindestmenge und Lagerbestand meldet [`octopart/check_exports.py`](octopart/check_exports.py) beim Export.

**Conrad:** Octopart zeigt die Preise von Conrad netto. Ob sie für Privatkunden auf conrad.de genauso gelten, beim ersten Shop-Durchgang an einem Teil gegenprüfen.

**Händler:** DigiKey, Mouser, Reichelt, Conrad, Berrybase, Eckstein, RobotShop EU, Botland. Farnell fehlt, weil es nur an Gewerbe liefert. **Botland:** Gemeint ist **botland.de**. Der internationale Shop (botland.store) verkauft nur an registrierte Geschäftskunden, botland.de dagegen an Privatkunden (geprüft 30.10. auf botland.de: Bestellen ohne Konto, Widerrufsrecht „steht Verbrauchern zu“, Versand nach Deutschland, Preise mit 19 % deutscher MwSt.). Versand aus Polen, 4,69 € (GLS), frei ab 100 €. Botlands EAN (590…) ist eine eigene Händlernummer, nicht die Hersteller-EAN, geprüft wird über die Pololu-Nummer im Titel. Botland nennt bei den D36V50Fx den Spitzenstrom („5V 8A“), Pololu den Dauerstrom (5,5 A): gleiches Teil. Amazon (auch für AZ-Delivery, das dort verkauft) steht in der Tabelle unten, für Sets und Teile, die es dort einfacher gibt.

### Module, Board, Netzteil, Encoder

| Kennz. | Teil | Menge | DigiKey | Mouser | Reichelt | Conrad | Berrybase | Eckstein | RobotShop EU | Botland |
|---|---|---|---|---|---|---|---|---|---|---|
| – | Mean Well GST220A12-R7B | 1 | 75,65 € · 439 · [↗](https://www.digikey.de/de/products/result?keywords=1866-2082-ND) · ✓ · O 30.10. | 77,25 € · 82 · [↗](https://www.mouser.de/c/?q=709-GST220A12-R7B) · ✓ · O 30.10. | 82,95 € · ab Lager · [↗](https://www.reichelt.de/de/de/shop/produkt/tischnetzteil_180_w_12_v_15_a-171076) · ✓ · S 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | – · Suche o. Treffer · N 30.10. | offen | offen |
| – | Elma E33-VT652-M45T (geplant, E68). **Bestellt: E33-VT6C2-M45T** bei RS, 241-2358, 36,79 € netto, Lieferung 04.11. (Warenkorb des Nutzers 30.10., E120) | 1 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | – · Suche o. Treffer · N 30.10. | offen · Suche o. Treffer 30.10. | offen · Suche o. Treffer 30.10. |
| U1 | Pololu D36V50F5 | 1 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | 34,95 € · **nicht verfügbar** · [↗](https://www.berrybase.de/en/pololu-d36v50f5-5v-5.5a-step-down-voltage-regulator) · S 30.10. **Gewählt** (Warenkorb des Nutzers 30.10.: drei Wandler 121,20 €, D36V50F5 sofort, die anderen bis 14.11., Versand ab 6,50 €; sonst nirgends sofort lieferbar) | 41,59 € · 8–10 Tage · [↗](https://eckstein-shop.de/Pololu-5V-55A-Step-Down-Voltage-Regulator-D36V50F5-EN) · S 30.10. | offen | offen |
| U11 | Pololu U3V50F24 | 1 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | 38,02 € · 8–10 Tage · [↗](https://eckstein-shop.de/Pololu-24V-Step-Up-Spannungsregler-U3V50F24-EN) · S 30.10. **Gewählt** (Warenkorb des Nutzers 30.10.: drei Wandler 121,20 €, D36V50F5 sofort, die anderen bis 14.11., Versand ab 6,50 €; sonst nirgends sofort lieferbar) | offen | offen |
| U12 | Pololu D36V50F6 | 1 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | 41,59 € · 8–10 Tage · [↗](https://eckstein-shop.de/Pololu-6V-55A-Step-Down-Voltage-Regulator-D36V50F6-EN) · S 30.10. **Gewählt** (Warenkorb des Nutzers 30.10.: drei Wandler 121,20 €, D36V50F5 sofort, die anderen bis 14.11., Versand ab 6,50 €; sonst nirgends sofort lieferbar) | offen | offen |
| U9 | Adafruit 4162 (VEML7700-Modul) | 1 | ✗ falsches Teil (4-1625885-3) · O 30.10. **Bestellt** über 1528-2891-ND, im Warenkorb als VEML7700 (STEMMA QT) auf Lager · N 30.10. | ✗ falsches Teil (4-1625885-3) · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | 5,45 € · **nicht verfügbar** · [↗](https://www.berrybase.de/en/adafruit-veml7700-lux-sensor-i2c-light-sensor) · ✓ · S 30.10. | 6,95 € · lieferbar · [↗](https://eckstein-shop.de/Adafruit-VEML7700-Lux-Sensor-I2C-Light-Sensor-STEMMA-QT-Qwiic-4162) · ✓ · S 30.10. | offen | offen |
| U13, U14 | Adafruit 904 (INA219) | 3 | 10,40 € · 1 039 · [↗](https://www.digikey.de/de/products/result?keywords=1528-904-ND) · ✓ · O 30.10. | 10,61 € · 448 · [↗](https://www.mouser.de/c/?q=485-904) · ✓ · O 30.10. | 13,40 € · ab Lager · [↗](https://www.reichelt.de/de/de/shop/produkt/entwicklerboards_-_dc-stromssensor-235508) · ✓ · S 30.10. | kein Angebot · O 30.10. | 10,70 € · **nicht verfügbar** · [↗](https://www.berrybase.de/en/ina219-high-side-dc-voltage-sensor-breakout-26v-3.2a-max) · ✓ · S 30.10. | 12,01 € · **nicht verfügbar** (N), Shop: ca. 4 Wochen · [↗](https://eckstein-shop.de/Adafruit-INA219-High-Side-DC-Current-Sensor-Breakout-26V-u00b132A-Max-904) · ✓ · S 30.10. | offen | offen |
| – | Adafruit 4965 (Leckagesensor) | 1 | 2,03 € · 153 · [↗](https://www.digikey.de/de/products/result?keywords=1528-4965-ND) · ✓ · O 30.10. | 2,08 € · 140 · [↗](https://www.mouser.de/c/?q=485-4965) · ✓ · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | – · Suche o. Treffer · N 30.10. | offen | offen |
| U8 | **Adafruit 5188 (DS3231, STEMMA QT), E119** | 1 | 13,95 $ · [↗](https://www.digikey.de/de/products/result?keywords=1528-5188-ND) · im Warenkorb als DS3231 auf Lager, bestellt · N 30.10. Ersatz wäre 3013 gewesen: 17,50 $, 1 606 auf Lager (Websuche 30.10.) | offen | offen | offen | offen | offen | offen | offen |
| – | DFRobot KIT0021 (DS18B20) | 2 | 7,84 € · 166 · [↗](https://www.digikey.de/de/products/result?keywords=1738-1257-ND) · ✓ · O 30.10. | 8,01 € · 158 · [↗](https://www.mouser.de/c/?q=426-KIT0021) · ✓ · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | 9,95 € · **nicht verfügbar** (N), Shop: ca. 4 Wochen · [↗](https://eckstein-shop.de/DFRobot-Gravity-Waterproof-DS18B20-Temperature-Sensor-Kit) · ✓ · S 30.10. | offen | offen |
| – | DFRobot SEN0205 (Füllstand) | 2 | 7,21 € · 212 · [↗](https://www.digikey.de/de/products/result?keywords=1738-1193-ND) · ✓ · O 30.10. | 7,37 € · 95 · [↗](https://www.mouser.de/c/?q=426-SEN0205) · ✓ · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | offen | – · Suche o. Treffer · N 30.10. | offen | offen |
| – | DFRobot DFR0523 (Dosierpumpe) | 2 | 25,07 € · 23 · [↗](https://www.digikey.de/de/products/result?keywords=DFR0523-ND) · ✓ · O 30.10. | 30,20 € · 69 · [↗](https://www.mouser.de/c/?q=426-DFR0523) · ✓ · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | 23,50 € · 6 · [↗](https://www.berrybase.de/en/gravity-digital-peristaltic-pump-liquid-system-5w-45ml-min-bpt-tube-5-6v) · ✓ · S 30.10. | 36,35 € · 2 (N) · [↗](https://eckstein-shop.de/dfrobot-gravity-digital-peristaltic-pump-fluessigkeitspumpenmodul-dfr0523) · ⚠ über Preisspanne · S 30.10. | offen | offen |
| M1–M3 | D4184-Modul ohne Optokoppler | 5 | offen | offen | ✗ falsches Teil (AOD4184A, nackter MOSFET, SMD) · [↗](https://www.reichelt.de/de/de/shop/produkt/mosfet_n-ch_40v_50a_0_0058r_dpak-166479) · S 30.10. | offen | – · Suche o. Treffer · N 30.10. | – · Suche o. Treffer · N 30.10. | offen | offen |

### Kleinteile: nur DigiKey

Spalte DigiKey wie oben (Stückpreis brutto · Lager · Link · Prüfergebnis · Quelle). Quelle ist der Octopart-Export vom 30.10. ([`octopart/export_2026-10-30_DigiKey_d3.csv`](octopart/export_2026-10-30_DigiKey_d3.csv)), bei vier Zeilen die Websuche. Im Warenkorb des Nutzers (30.10.) waren alle Zeilen auf Lager außer dem Murata-Piezo (ersetzt, E121). Alle Zeilen zum Hochladen in den DigiKey-Warenkorb: [`octopart/digikey_cart.csv`](octopart/digikey_cart.csv), zusammen mit Netzteil und den Modulen aus der ersten Tabelle, die bei DigiKey am günstigsten sind. Summe laut [Bestellliste](order_list.md) ca. 322 € brutto, Versand kostenlos (UPS, DDP, Probewarenkorb des Nutzers 30.10.).

| Kennz. | Teil | Gewählter Typ | Menge | DigiKey |
|---|---|---|---|---|
| Q1, Q9, Q11 | P-Kanal-MOSFET | Vishay **SUP53P06-20-E3** | 4 | 5,31 € · 3 964 · [↗](https://www.digikey.de/de/products/result?keywords=SUP53P06-20-E3-ND) · ✓ · O 30.10. (Mouser 4,61 €, für 4 Stück 2,80 € billiger, Regel: ein Händler) |
| U2 | Watchdog | Microchip **ATtiny85-20PU** | 2 | 1,74 € · 17 951 · [↗](https://www.digikey.de/de/products/result?keywords=ATTINY85-20PU-ND) · ✓ · O 30.10. |
| U5 | I/O-Erweiterung | Microchip **MCP23017-E/SP** | 2 | 1,76 € · 7 690 · [↗](https://www.digikey.de/de/products/result?keywords=MCP23017-E/SP-ND) · ✓ · O 30.10. |
| U6, U7 | Pegelwandler | TI **SN74HCT245N** | 3 | 1,06 € · 1 978 · [↗](https://www.digikey.de/de/products/result?keywords=296-1612-5-ND) · ✓ · O 30.10. |
| U3 | Regler 3,3 V | Microchip **MCP1702-3302E/TO** | 2 | 0,68 € · 3 411 · [↗](https://www.digikey.de/de/products/result?keywords=MCP1702-3302E/TO-ND) · ✓ · O 30.10. |
| Q2–Q5, Q7, Q8, Q10, Q12 | NPN | **BC547B** | 20 | 0,09 € · 23 059 · [↗](https://www.digikey.de/de/products/result?keywords=4878-BC547BCT-ND) · ✓ · O 30.10. |
| Q6 | PNP | **BC557B** | 5 | 0,15 € · 2 454 · [↗](https://www.digikey.de/de/products/result?keywords=4878-BC557BCT-ND) · ✓ · O 30.10. |
| D1 | Schottky | **1N5819** | 5 | 0,33 € · 8 587 · [↗](https://www.digikey.de/de/products/result?keywords=1801-1N5819CT-ND) · ✓ · O 30.10. |
| D2, D3 | Schottky | **BAT85** | 5 | 0,52 € · 31 132 · [↗](https://www.digikey.de/de/products/result?keywords=BAT85S-TAPCT-ND) · ✓ · O 30.10. |
| D4 | Freilaufdiode | **1N4007** | 5 | 0,25 € · 419 898 · [↗](https://www.digikey.de/de/products/result?keywords=1N4007-TPMSCT-ND) · ✓ · O 30.10. |
| X1 | Einbaubuchse Netzteil | Kycon **KPJX-PM-4S** | 1 | 2,56 € · 21 114 · [↗](https://www.digikey.de/de/products/result?keywords=2092-KPJX-PM-4S-ND) · ✓ · O 30.10. |
| X2 | Einspeiseklemme | Phoenix Contact **1711725** (MKDS 3/2-5,08, 24 A) | 2 | 1,89 € · 4 921 · [↗](https://www.digikey.de/de/products/result?keywords=277-1027-ND) · ✓ · O 30.10. |
| X4 | Wannenstecker 2 × 8, gerade | Würth **61201621621** | 2 | 0,63 € · 6 987 · [↗](https://www.digikey.de/de/products/result?keywords=732-2095-ND) · ✓ · O 30.10. |
| X15, X16 | Hohlbuchse 5,5 × 2,1, Einbau | Switchcraft **721A** (Kunststoffgehäuse) | 2 | 5,28 € · 2 309 · [↗](https://www.digikey.de/de/products/result?keywords=SC3508-ND) · ✓ · O 30.10. (2 statt 3 Stück, keine Reserve) |
| LS1 | Piezo | PUI Audio **AT-2440-TWT-R** (E121; der Murata PKM22EPPH4001-B0 war im Warenkorb nicht auf Lager, Last Time Buy) | 2 | ca. 2,49 € · 3 071 · [↗](https://www.digikey.de/de/products/result?keywords=668-1103-ND) · DigiKey-Produktseite 30.10. (2,09 € netto), nicht im Octopart-Export. Auch bei RS (276-857) |
| U2 | IC-Sockel 8-polig, gedrehte Kontakte | Mill-Max **110-43-308-41-001000** | 2 | 2,01 € · 23 267 · [↗](https://www.digikey.de/de/products/result?keywords=ED90032-ND) · ✓ · O 30.10. |
| U6, U7 | IC-Sockel 20-polig | Mill-Max **110-44-320-41-001000** (verzinnt) | 2 | ca. 1,60 € · [↗](https://www.digikey.de/de/products/result?keywords=ED90052-ND) · Websuche DigiKey 30.10., im Warenkorb prüfen. Statt 110-43-320 (3,55 € netto) |
| U5 | IC-Sockel 28-polig schmal | Mill-Max **110-43-328-41-001000** | 1 | 6,10 € · 1 256 · [↗](https://www.digikey.de/de/products/result?keywords=ED90038-ND) · ✓ · O 30.10. (teuer, deshalb nur 1 Stück) |
| R67–R72 | 47 Ω, 1 W, Metallschicht | YAGEO **FMP100JR-52-47R** (Bauform wie 0,25 W) | 10 | 0,09 € · 28 801 · [↗](https://www.digikey.de/de/products/result?keywords=47WCT-ND) · ✓ · O 30.10. |
| R29, R31 | 100 Ω, 1 W | YAGEO **FMP100JR-52-100R** | 5 | 0,15 € · 76 581 · [↗](https://www.digikey.de/de/products/result?keywords=100WCT-ND) · ✓ · O 30.10. |
| C5, C8–C10, C16, C17 | 100 nF / 50 V, X7R, RM 2,5 | TDK **FG18X7R1H104KNT06** | 10 | 0,14 € · 31 020 · [↗](https://www.digikey.de/de/products/result?keywords=445-173265-1-ND) · Websuche DigiKey 30.10. Statt KEMET C320C104K5R5TA (im Export 1,00 € pro Stück) |
| C11–C13 | 10 nF / 50 V, X7R, RM 2,54 | KEMET **C320C103K5R5TA** | 5 | 0,31 € · 2 143 · [↗](https://www.digikey.de/de/products/result?keywords=399-9772-ND) · ✓ · O 30.10. |
| C6, C7 | 1 µF / 50 V, X7R | TDK **FG14X7R1H105KRT06** | 5 | 0,56 € · 322 · [↗](https://www.digikey.de/de/products/result?keywords=445-173135-1-ND) · ✓ · O 30.10. |
| C4 | 3,3 µF / 50 V, X7R, RM 5 | TDK **FG26X7R1H335KRT06** | 3 | 0,99 € · 13 980 · [↗](https://www.digikey.de/de/products/result?keywords=445-173440-1-ND) · ✓ · O 30.10. |
| C3 | 220 nF / 100 V, Folie, RM 5 | WIMA **MKS2D032201C00KSSD** | 3 | 0,73 € · 8 460 · [↗](https://www.digikey.de/de/products/result?keywords=1928-MKS2D032201C00KSSD-ND) · ✓ · O 30.10. |
| C1, C14 | 1000 µF / 25 V, 105 °C, low-ESR, RM 5 | Nichicon **UHE1E102MHD6** (12,5 × 20 mm) | 3 | 1,37 € · 22 · [↗](https://www.digikey.de/de/products/result?keywords=493-1558-ND) · ✓ · O 30.10. Octopart nennt als Hersteller KYOCERA AVX, die DigiKey-Nummer gehört aber zum Nichicon-Teil. Ersatz Panasonic EEU-FR1E102L (1,52 €) |
| C2 | 470 µF / 16 V, 105 °C | Nichicon **UHE1C471MPD** | 2 | 0,79 € · 2 568 · [↗](https://www.digikey.de/de/products/result?keywords=493-1522-ND) · ✓ · O 30.10. |
| F1, F5 | Feinsicherung 3,15 A träge | Littelfuse **02133.15MXP** | 4 | 1,56 € · 2 912 · [↗](https://www.digikey.de/de/products/result?keywords=F3086-ND) · ✓ · O 30.10. |
| F4 | Feinsicherung 4 A träge | Littelfuse **0213004.MXP** | 2 | 1,61 € · 211 · [↗](https://www.digikey.de/de/products/result?keywords=F3594-ND) · ✓ · O 30.10. |
| F6 | Feinsicherung 2 A träge | Littelfuse **0213002.MXP** | 2 | 1,56 € · 3 799 · [↗](https://www.digikey.de/de/products/result?keywords=F3085-ND) · ✓ · O 30.10. |
| F6 | Feinsicherung 1 A träge (nach Messung) | Littelfuse **0213001.MXP** | 2 | 1,56 € · 7 346 · [↗](https://www.digikey.de/de/products/result?keywords=F3084-ND) · ✓ · O 30.10. |
| F7 | Feinsicherung 1 A flink | Littelfuse **0217001.MXP** | 2 | 0,64 € · 37 484 · [↗](https://www.digikey.de/de/products/result?keywords=F5929-ND) · ✓ · O 30.10. |
| F8 | Feinsicherung 2,5 A flink | Littelfuse **021702.5MXP** | 2 | [↗](https://www.digikey.de/de/products/result?keywords=F4639-ND) · nicht im Export, weil die Nummer in der Stückliste falsch war (02172.5MXP). Lager im Warenkorb prüfen, Ersatz 021702.5HXP (F2400-ND) |

Sicherungen: je eine im Halter und eine Reserve, bei 3,15 A für zwei Plätze. Littelfuse 213 ist träge, 217 flink, beide aus Glas. Den Mouser-Export ([`octopart/export_2026-10-30_Mouser_d3.csv`](octopart/export_2026-10-30_Mouser_d3.csv)) gibt es nur zum Vergleich.

### Widerstände

Bestellt werden nur 47 Ω und 100 Ω mit 1 W (Tabelle oben). Welche Werte vorhanden sind und woher, steht in der [Bestellliste](order_list.md).

### Amazon oder AZ-Delivery

Was bei Amazon bestellt wird und worauf zu achten ist, steht in der [Bestellliste](order_list.md), Abschnitt 2. Preise dort geschätzt, im Warenkorb prüfen.

## Offene Punkte

- ~~**Durchgang 3, Teil 2 (30.10.):** Octopart-Export DigiKey geprüft. Ersetzt wurden zu teure Teile (100 nF, Sockel 20-polig), eine falsche Nummer (2,5 A flink) und einige Mengen. Im Warenkorb des Nutzers geprüft (30.10.): 4162, 2,5-A-Sicherung und Sockel 20-polig auf Lager, der Murata-Piezo nicht (ersetzt, E121). Nach dem Hochladen fehlte F3086-ND, der Nutzer hat sie von Hand ergänzt.~~ Erledigt mit der Bestellung ([Bestellliste](order_list.md)).
- **MKDS 3/2-5,08:** Octopart fand die Klemme nicht, weil nach dem Namen gesucht wurde. Die Bestellnummer ist **1711725** (24 A). Achtung, 1715721 ist die MKDS 1,5/2-5,08 mit nur 17,5 A.
- ~~**Piezo:** Der Murata PKM22EPPH4001-B0 („Last Time Buy“ bis 31.03.2027) war im DigiKey-Warenkorb am 30.10. nicht auf Lager, obwohl die DigiKey-Liste vorher 5 566 Stück zeigte. Same Sky CPT-2207-84T und Soberton PT-2207 waren bei den Händlern dieser Bestellung ebenfalls nicht lieferbar. Bestellt ist der PUI Audio AT-2440-TWT-R, 2 Stück (E121).~~ Erledigt (E121).
- ~~**Hohlbuchsen X15, X16 (Switchcraft 721A):** Gehäuse aus Kunststoff, Gewindehülse und Mutter aber aus Metall. Laut Switchcraft gibt es für isolierte Montage eigene Isolierscheiben, die Hülse ist also vermutlich mit dem Minus-Kontakt verbunden. In einem Kunststoffgehäuse unkritisch, in einem Metallgehäuse nur mit Isolierscheiben (geschaltete Masse, E80). Das Gehäusematerial ist noch offen.~~ Offene Frage, steht in [open_questions](../../project/open_questions.md) („Enclosure material and DC barrel sockets X15, X16“).
- ~~**Encoder E33, Bezugsweg für Privatkunden: RS Components (de.rs-online.com).** RS liefert seit Kurzem auch an Privatkunden, nur per Gastbestellung und Kreditkarte, mit eigenen AGB für Verbraucher (S 30.10., Hilfeseite „Privatkunden“). RS führt die M45T als Einzelstück unter **RS-Nr. 241-2353** (241-2352 ist die 10er-Box). **Bestellt (30.10.) wurde die E33-VT6C2-M45T, RS 241-2358, 36,79 € netto, lieferbar 04.11.** (E120, 32 statt 16 Rasten), zusammen mit Sicherungshaltern (893-0586) und Hauben (893-0596), Versand 14,95 € netto. Achtung: RS beschreibt die Achse als „6 mm, geschlitzt“, Farnell und [encoder](../display_and_controls/encoder.md) als 4,5 mm Vierkant mit Gewindebohrung (Typ 45). Vor der Bestellung auf der Produktseite die Herstellernummer **E33-VT652-M45T** prüfen, nicht die Achsangabe. Farnell liefert nur an Gewerbe (33,90 € netto, 30.10.). Bei den Hobby-Shops (Reichelt, Berrybase, Eckstein, RobotShop EU, Botland) hat die Websuche am 30.10. keinen Treffer ergeben, im Shop selbst ist das noch nicht geprüft. don-audio.com (Privatkunden) führt die E33-VT652-**M03T** (andere Achse, siehe [encoder](../display_and_controls/encoder.md)), die M45T dort nicht gefunden.~~ Erledigt: bestellt bei RS ([Bestellliste](order_list.md), E120).
- ~~**Adafruit 4162:** Octopart ordnet die Nummer einem falschen Teil zu. Bestellt über DigiKey 1528-2891-ND, im Warenkorb als VEML7700 (STEMMA QT) bestätigt (N 30.10.).~~ Erledigt mit der Bestellung.
- **Conrad:** Gilt der Octopart-Preis (netto × 1,19) auch für Privatkunden? Im ersten Durchgang **nicht prüfbar**: conrad.de blockiert den automatischen Abruf (Bot-Erkennung, 30.10.). Den Abgleich an MCP23017-E/SP (Conrad 651440, Octopart 3,61 € netto = 4,30 € brutto) einmal von Hand im Browser machen. Bis dahin gelten die Conrad-Zellen nur unter diesem Vorbehalt.
- **Berrybase, falscher ESP32-Treffer:** Die Suche nach dem DevKitC führt bei Berrybase auch auf eine Seite mit dem **N32R16V** (32 MB Flash, 16 MB Octal-PSRAM, 1,8-V-Flash, Artikelnummer widersprüchlich „ESP32S3N8R16“, 28,90 €, lieferbar). Nicht bestellen, falsches Board (E108, E118).
- **Reichelt, falscher D4184-Treffer:** Reichelt führt nur den nackten MOSFET **AOD4184A** (DPAK, SMD, 0,43 €), nicht das Modul. Kein SMD gewünscht, für M1–M3 also weiter Amazon oder AZ-Delivery.
- **Eckstein, falsche RTC:** Die Suche nach einer RTC mit DS3231 oder DS3232 führt bei Eckstein auf DFRobot **DFR0151 (DS1307)**. Nicht gemeint, gewählt ist die Adafruit 5188 (E119).
- **Eckstein „in Ihrem Lieferland nicht verfügbar“:** Beim automatischen Abruf zeigen alle Eckstein-Seiten diesen Hinweis, vermutlich weil kein Lieferland gewählt ist. Maßgeblich ist der Lagerstand, den der Nutzer im Shop gesehen hat (N).
- **Reichelt GST220A12-R7B:** Herstellernummer auf der Seite bestätigt, Ausgang „DIN 4-Pin“. Netzkabel (Kaltgeräte C13) **nicht** im Lieferumfang, ~~falls keins vorhanden, beim Händler des Netzteils mitbestellen (bei Reichelt z. B. NKSK 200 SW).~~ Bestellt bei Amazon ([Bestellliste](order_list.md)).
- ~~**Noch offen nach Durchgang 2:** Berrybase SEN0205, alle Zellen bei RobotShop EU und Botland. Seit der Bestellung nicht mehr nötig. Reichelt für ICs und Kleinteile entfällt (Regel ab Durchgang 3).~~ Entfällt seit der Bestellung.
- **Bei keinem der drei Distributoren ein Angebot (Durchgang 1):** Pololu D36V50F5, D36V50F6, U3V50F24 und die damals geplante RTC. Piezo und MKDS 3/2-5,08 siehe oben.

## So wird die Matrix gefüllt

- **DigiKey, Mouser, Conrad:** je ein Octopart-Export, bei dem im BOM-Tool **nur dieser eine Händler** zugelassen ist (erledigt 30.10.2026). Exporte in [`octopart/`](octopart/), vor dem Eintragen mit `python3 hardware_design/procurement/octopart/check_exports.py <Export>` prüfen. Neue Teile brauchen zuerst eine Zeile in `type_checks.csv`.
- **Richtige Ausführung im Shop:** Bei jeder Shopseite die Spalten „Verwechslungsgefahr“ und „Preis min/max“ aus `type_checks.csv` gegenlesen. Wo der Shop die Herstellernummer oder EAN zeigt, muss sie übereinstimmen.
- **Berrybase, Eckstein, RobotShop EU, Botland:** nur noch für die erste Tabelle (Module), von Claude in Durchgängen, jede Zelle über die geöffnete Shopseite. Nach jedem Durchgang committen.
- **Kleinteile (ab Durchgang 3):** nur DigiKey über den Octopart-Export. Fällt ein Teil durch, zuerst die Alternative in der Stückliste, dann ein Händler, bei dem ohnehin bestellt wird.
- Den genauen Typ beachten: Board N16R8 ohne „V“ (E118), KPJX-PM-4S (kein „-S“), 74**HCT**245, MKDS 3 = 1711725 (nicht 1715721), RTC 5188 (nicht 5189), Encoder E33-VT6C2 (E120).
