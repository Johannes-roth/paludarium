# Preismatrix: Module bei jedem Händler, Kleinteile bei DigiKey

*Stand: 30. Oktober 2026, Durchgang 3, Teil 1: Kleinteile ohne Preisvergleich, nur noch DigiKey (Regel unten). Für jede Zeile ist eine Herstellernummer gewählt, Preis und Lager fehlen noch (Octopart-Export DigiKey). Von den Widerständen werden nur die 1-W-Typen bestellt, der Rest ist vorhanden. Davor Durchgang 2: Reichelt, Berrybase und Eckstein für die Module nach der Shop-Recherche des Nutzers, Treffer von Claude auf der Shopseite gegengeprüft. Davor Durchgang 1: DigiKey, Mouser und Conrad aus je einem Octopart-Export, bei dem nur dieser Händler zugelassen war, automatisch geprüft mit [`octopart/pruefen.py`](octopart/pruefen.py). Alle Zeilen der [Bestellliste](bestellliste.md), nur Preise für Privatkunden. Wird in Durchgängen gefüllt, siehe „So wird die Matrix gefüllt“ unten.*

**Zelle:** Stückpreis **brutto** · Lager · Link · Prüfergebnis · Quelle und Datum.
- **✓** = richtiges Teil: Teilenummer, Hersteller, Gehäuse, Preisspanne und Lager passen zu den Regeln in [`octopart/typpruefung.csv`](octopart/typpruefung.csv).
- **⚠** = richtiges Teil mit Haken, z. B. Mindestmenge größer als der Bedarf.
- **✗** = Octopart hat ein anderes Teil zugeordnet. Zählt nicht.
- **kein Angebot** = Octopart hat bei diesem Händler kein lieferbares Angebot gefunden. Heißt nicht sicher, dass er das Teil nicht führt.
- **offen** = noch nicht geprüft. **–** = Händler führt das Teil nicht (auf der Shopseite geprüft).
- **Prüfregel:** Jede Zeile hat eine Regel in [`octopart/typpruefung.csv`](octopart/typpruefung.csv), auch die Teile ohne Octopart-Angebot: was genau stimmen muss, plausible Preisspanne, bekannte Verwechslungen. Ein Shop-Eintrag bekommt ✓ nur, wenn er dagegen geprüft ist.
- **S** = Shopseite direkt geöffnet. **O** = Octopart. Octopart liefert netto, hier mal 1,19 gerechnet. **N** = vom Nutzer im Shop geprüft (Suche, Lagerstand). „– · Suche o. Treffer · N“ heißt: Die Suche im Shop nach Teilenummer und Name hat nichts ergeben. Treffer aus Suchmaschinen zählen nicht.

**Regel ab Durchgang 3 (Nutzer, 30.10.2026):** Bei mehreren Händlern verglichen werden nur noch die Module in der ersten Tabelle. Alles andere (ICs, Halbleiter, passive Bauteile, Sicherungen, Stecker) kommt von **einem** Händler: **DigiKey**, weil das Board nur dort lieferbar ist und diese Bestellung ohnehin kommt. Grund: Bei den zehn ICs und Halbleitern lagen DigiKey und Mouser in Durchgang 1 für die ganzen Mengen zusammen knapp 3 € auseinander, fast alles davon beim SUP53P06. Das ist weniger als ein zusätzlicher Versand. Was DigiKey nicht führt, nur in großen Mindestmengen verkauft oder was als Set billiger ist, geht zuerst zu einem Händler, bei dem ohnehin bestellt wird (Amazon, RS, Eckstein oder Botland), erst danach zu einem neuen. Jede gewählte Herstellernummer hat eine Prüfregel in [`octopart/typpruefung.csv`](octopart/typpruefung.csv). Mindestmenge und Lagerbestand meldet [`octopart/pruefen.py`](octopart/pruefen.py) beim Export.

**Conrad:** Octopart zeigt die Preise von Conrad netto. Ob sie für Privatkunden auf conrad.de genauso gelten, beim ersten Shop-Durchgang an einem Teil gegenprüfen.

**Händler:** DigiKey, Mouser, Reichelt, Conrad, Berrybase, Eckstein, RobotShop EU, Botland. Farnell fehlt, weil es nur an Gewerbe liefert. **Botland:** Gemeint ist **botland.de**. Der internationale Shop (botland.store) verkauft nur an registrierte Geschäftskunden, botland.de dagegen an Privatkunden (geprüft 30.10. auf botland.de: Bestellen ohne Konto, Widerrufsrecht „steht Verbrauchern zu“, Versand nach Deutschland, Preise mit 19 % deutscher MwSt.). Versand aus Polen, 4,69 € (GLS), frei ab 100 €. Botlands EAN (590…) ist eine eigene Händlernummer, nicht die Hersteller-EAN, geprüft wird über die Pololu-Nummer im Titel. Botland nennt bei den D36V50Fx den Spitzenstrom („5V 8A“), Pololu den Dauerstrom (5,5 A): gleiches Teil. Amazon (auch für AZ-Delivery, das dort verkauft) steht in der Tabelle unten, für Sets und Teile, die es dort einfacher gibt.

### Module, Board, Netzteil, Encoder

| Kennz. | Teil | Menge | DigiKey | Mouser | Reichelt | Conrad | Berrybase | Eckstein | RobotShop EU | Botland |
|---|---|---|---|---|---|---|---|---|---|---|
| U4 | Espressif ESP32-S3-DevKitC-1-**N8R8** | 2 | 15,67 € · 50 · [↗](https://www.digikey.de/de/products/result?keywords=1965-ESP32-S3-DEVKITC-1-N8R8-ND) · ✓ · O 30.10. | kein Angebot · O 30.10. | ausverkauft · [↗](https://www.reichelt.de/de/de/shop/produkt/entwicklungsboard_esp32-s3-wroom-1-n8r8-411139) · N 30.10. | kein Angebot · O 30.10. | 20,90 € · **nicht verfügbar** · [↗](https://www.berrybase.de/en/espressif-esp32-s3-devkitc-1-n8r8-wifi-bluetooth-le-8mb-flash-8mb-psram-240mhz-5v-3-3v) · S 30.10. | – · Suche o. Treffer · N 30.10. | offen | offen |
| – | Mean Well GST220A12-R7B | 1 | 75,65 € · 439 · [↗](https://www.digikey.de/de/products/result?keywords=1866-2082-ND) · ✓ · O 30.10. | 77,25 € · 82 · [↗](https://www.mouser.de/c/?q=709-GST220A12-R7B) · ✓ · O 30.10. | 82,95 € · ab Lager · [↗](https://www.reichelt.de/de/de/shop/produkt/tischnetzteil_180_w_12_v_15_a-171076) · ✓ · S 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | – · Suche o. Treffer · N 30.10. | offen | offen |
| – | Elma E33-VT652-M45T | 1 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | – · Suche o. Treffer · N 30.10. | offen · Suche o. Treffer 30.10. | offen · Suche o. Treffer 30.10. |
| U1 | Pololu D36V50F5 | 1 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | 34,95 € · **nicht verfügbar** · [↗](https://www.berrybase.de/en/pololu-d36v50f5-5v-5.5a-step-down-voltage-regulator) · S 30.10. | 41,59 € · 8–10 Tage · [↗](https://eckstein-shop.de/Pololu-5V-55A-Step-Down-Voltage-Regulator-D36V50F5-EN) · S 30.10. | offen | offen |
| U11 | Pololu U3V50F24 | 1 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | 38,02 € · 8–10 Tage · [↗](https://eckstein-shop.de/Pololu-24V-Step-Up-Spannungsregler-U3V50F24-EN) · S 30.10. | offen | offen |
| U12 | Pololu D36V50F6 | 1 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | 41,59 € · 8–10 Tage · [↗](https://eckstein-shop.de/Pololu-6V-55A-Step-Down-Voltage-Regulator-D36V50F6-EN) · S 30.10. | offen | offen |
| X4 | Adafruit 2104 (HUB75-Breakout) | 1 | kein Angebot · O 30.10. | 1,33 € · 114 · [↗](https://www.mouser.de/c/?q=485-2104) · ✓ · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | – · Suche o. Treffer · N 30.10. | offen | offen |
| U9 | Adafruit 4162 (VEML7700-Modul) | 1 | ✗ falsches Teil (4-1625885-3) · O 30.10. | ✗ falsches Teil (4-1625885-3) · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | 5,45 € · **nicht verfügbar** · [↗](https://www.berrybase.de/en/adafruit-veml7700-lux-sensor-i2c-light-sensor) · ✓ · S 30.10. | 6,95 € · lieferbar · [↗](https://eckstein-shop.de/Adafruit-VEML7700-Lux-Sensor-I2C-Light-Sensor-STEMMA-QT-Qwiic-4162) · ✓ · S 30.10. | offen | offen |
| U13, U14 | Adafruit 904 (INA219) | 3 | 10,40 € · 1 039 · [↗](https://www.digikey.de/de/products/result?keywords=1528-904-ND) · ✓ · O 30.10. | 10,61 € · 448 · [↗](https://www.mouser.de/c/?q=485-904) · ✓ · O 30.10. | 13,40 € · ab Lager · [↗](https://www.reichelt.de/de/de/shop/produkt/entwicklerboards_-_dc-stromssensor-235508) · ✓ · S 30.10. | kein Angebot · O 30.10. | 10,70 € · **nicht verfügbar** · [↗](https://www.berrybase.de/en/ina219-high-side-dc-voltage-sensor-breakout-26v-3.2a-max) · ✓ · S 30.10. | 12,01 € · **nicht verfügbar** (N), Shop: ca. 4 Wochen · [↗](https://eckstein-shop.de/Adafruit-INA219-High-Side-DC-Current-Sensor-Breakout-26V-u00b132A-Max-904) · ✓ · S 30.10. | offen | offen |
| – | Adafruit 4965 (Leckagesensor) | 1 | 2,03 € · 153 · [↗](https://www.digikey.de/de/products/result?keywords=1528-4965-ND) · ✓ · O 30.10. | 2,08 € · 140 · [↗](https://www.mouser.de/c/?q=485-4965) · ✓ · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | – · Suche o. Treffer · N 30.10. | offen | offen |
| U8 | DFRobot DFR0821 (RTC) | 1 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | ✗ falsches Teil (DFR0151, DS1307) · [↗](https://eckstein-shop.de/DFRobot-Gravity-I2C-DS1307-RTC-Module-for-Arduino) · S 30.10. | offen | offen |
| – | DFRobot KIT0021 (DS18B20) | 2 | 7,84 € · 166 · [↗](https://www.digikey.de/de/products/result?keywords=1738-1257-ND) · ✓ · O 30.10. | 8,01 € · 158 · [↗](https://www.mouser.de/c/?q=426-KIT0021) · ✓ · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | – · Suche o. Treffer · N 30.10. | 9,95 € · **nicht verfügbar** (N), Shop: ca. 4 Wochen · [↗](https://eckstein-shop.de/DFRobot-Gravity-Waterproof-DS18B20-Temperature-Sensor-Kit) · ✓ · S 30.10. | offen | offen |
| – | DFRobot SEN0205 (Füllstand) | 2 | 7,21 € · 212 · [↗](https://www.digikey.de/de/products/result?keywords=1738-1193-ND) · ✓ · O 30.10. | 7,37 € · 95 · [↗](https://www.mouser.de/c/?q=426-SEN0205) · ✓ · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | offen | – · Suche o. Treffer · N 30.10. | offen | offen |
| – | DFRobot DFR0523 (Dosierpumpe) | 2 | 25,07 € · 23 · [↗](https://www.digikey.de/de/products/result?keywords=DFR0523-ND) · ✓ · O 30.10. | 30,20 € · 69 · [↗](https://www.mouser.de/c/?q=426-DFR0523) · ✓ · O 30.10. | – · Suche o. Treffer · N 30.10. | kein Angebot · O 30.10. | 23,50 € · 6 · [↗](https://www.berrybase.de/en/gravity-digital-peristaltic-pump-liquid-system-5w-45ml-min-bpt-tube-5-6v) · ✓ · S 30.10. | 36,35 € · 2 (N) · [↗](https://eckstein-shop.de/dfrobot-gravity-digital-peristaltic-pump-fluessigkeitspumpenmodul-dfr0523) · ⚠ über Preisspanne · S 30.10. | offen | offen |
| M1–M3 | D4184-Modul ohne Optokoppler | 5 | offen | offen | ✗ falsches Teil (AOD4184A, nackter MOSFET, SMD) · [↗](https://www.reichelt.de/de/de/shop/produkt/mosfet_n-ch_40v_50a_0_0058r_dpak-166479) · S 30.10. | offen | – · Suche o. Treffer · N 30.10. | – · Suche o. Treffer · N 30.10. | offen | offen |

### Kleinteile: nur DigiKey

Spalte DigiKey wie oben (Stückpreis brutto · Lager · Link · Prüfergebnis · Quelle). Quelle ist der Octopart-Export vom 30.10. ([`octopart/export_2026-10-30_DigiKey_d3.csv`](octopart/export_2026-10-30_DigiKey_d3.csv)), bei vier Zeilen die Websuche, dort Lager im Warenkorb prüfen. Alle Zeilen zum Hochladen in den DigiKey-Warenkorb: [`octopart/digikey_warenkorb.csv`](octopart/digikey_warenkorb.csv), zusammen mit Board, Netzteil und den Modulen aus der ersten Tabelle, die bei DigiKey am günstigsten sind. Summe ca. 337 € brutto, Versand kostenlos (UPS, DDP, Probewarenkorb des Nutzers 30.10.).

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
| LS1 | Piezo | Murata **PKM22EPPH4001-B0** | 3 | 0,71 € · 5 566 · [↗](https://www.digikey.de/de/products/result?keywords=490-4692-ND) · Websuche DigiKey 30.10. Octopart findet ihn nicht, im Warenkorb prüfen. Last Time Buy |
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

### Widerstände: nur die 1-W-Typen werden bestellt

Alle Widerstände mit 0,25 W sind vorhanden (Nutzer, 30.10.2026): Sortiment, Arduino-Starter-Kit (u. a. 20 × 220 Ω, 20 × 10 kΩ, 5 × 1 kΩ, 5 × 4,7 kΩ) und Widerstände in der Werkstatt. Bestellt werden nur 47 Ω und 100 Ω mit 1 W (Tabelle oben).

Sortiment: Quadrios 201711P002, Metallschicht 0,25 W, 1 %, 400 Stück, 20 Werte (also vermutlich 20 Stück je Wert): 1, 10, 47, 100, 150, 220, 330, 470 Ω, 1, 1,5, 2,2, 4,7, 10, 22, 33, 47, 100, 220, 470 kΩ, 1 MΩ.

| Wert | Bedarf | Woher |
|---|---|---|
| 220 Ω | 1 | ja |
| 1 kΩ | 6 | ja |
| 2,2 kΩ | 1 | ja |
| 4,7 kΩ | 5 | ja |
| 100 kΩ | 13 | ja, **nachzählen** (13 von vermutlich 20) |
| 10 kΩ | 29 | 20 im Sortiment, 20 im Starter-Kit |
| 27 kΩ | 2 | nicht im Sortiment und nicht im Starter-Kit, aus der Werkstatt |
| 47 Ω (R69–R72, 0,6 W) | 4 | nein: Im Sortiment nur 0,25 W, ein Kurzschluss setzt 0,23 W um (E103). Zusammen mit R67, R68 als 47 Ω, 1 W |
| 100 Ω (R29, R31, 0,6 W) | 2 | nein, 0,25 W reicht nicht, bei DigiKey 1 W |

### Amazon oder AZ-Delivery (Sets und Teile, die es dort einfacher gibt)

Lieferdatum im Warenkorb prüfen, nur Angebote mit Lieferung in wenigen Tagen. Alle Zeilen offen.

| Kennz. | Teil | Menge | Worauf achten |
|---|---|---|---|
| U4 | **ESP32-S3-DevKitC-1 N16R8, Nachbau** (diymore, 2er-Pack, ca. 23 €) | 2 | Kein Original lieferbar (30.10.: DigiKey nicht auf Lager, bei Mouser „End of Life“). Beim Auspacken prüfen: 44 Pins in der Reihenfolge des Originals (Pin-Tabelle U4 in der Verbindungstabelle), an welchem GPIO die RGB-LED hängt (38 oder 48), Lötbrücke zwischen USB und 5-V-Pin offen (sonst speist das Netzteil in den PC). Antenne auf der Platine lassen. Entscheidung folgt als E118 |
| W2 | **HUB75-Flachbandkabel**, 16-polig, an beiden Enden Pfostenbuchse 2 × 8 | 1–2 | Liegt der Matrix nicht bei (Nutzer, 30.10.), stand fälschlich unter „vorhanden“. Länge ca. 20–30 cm |
| – | **Kaltgerätekabel** (C13 auf Schuko), ca. 1,5–2 m | 1 | Liegt dem Netzteil nicht bei. Dreipolig mit Schutzleiter: Über das Netzteil ist GND des Geräts geerdet |
| – | **Aderendhülsen-Set mit Crimpzange** | 1 | Isolierte Hülsen mindestens für 0,5 / 0,75 / 1,5 / 2,5 mm². Jede Litze an einer Schraubklemme bekommt eine Hülse |
| M1–M3 | D4184-Modul ohne Optokoppler | 5er-Pack | zwei MOSFETs nebeneinander, kein vierbeiniger Optokoppler (E94) |
| X5, X17, X24 | JST-XH-Set mit vorgecrimpten Kabeln | 1 Set | XH (2,50 mm), nicht PH oder Dupont, 2-polige Stecker dabei, möglichst schwarz (E99) |
| X3, X6–X8, X10, X12–X14, X18, X19, X24, U4, X9 | **Set Stift- und Buchsenleisten**, 2,54 mm | 1 Set | einreihig gerade, einreihig gewinkelt (Encoder-Platinchen), Buchsenleisten mindestens 6 × 1 × 40 (2 × 22 für das DevKitC). Ersetzt die drei Einzelzeilen |
| X14, X10 | **Dupont-Kabel Buchse–Buchse**, 30–40 cm | 1 Set | Buchse–Buchse. Vier zusammenhängende Adern dienen als Kabel zum Lichtsensor (X10), drei als Kabel zum Leckagesensor (X14). Passt zur Steckerregel: erst Dupont, später JST-XH (E99). Ersetzt die Zeile „Kabel 4-adrig“ |
| W1 … | Litze 2,5 / 1,5 / 0,75 / 0,5 mm², rot und schwarz | je einige m | Querschnitt in **mm²**, nicht AWG. 12 AWG (3,3 mm²) passt nicht mehr in die MKDS 3 (Litze mit Aderendhülse bis 2,5 mm²), 14 AWG (2,1 mm²) ist zu dünn für W1 |
| U8 | Knopfzelle CR1220 | 2 | CR1220, nicht CR1225 oder CR1216. Nicht über DigiKey: Lithiumzellen sind beim Luftversand aus den USA eingeschränkt |
| F1–F8 | Sicherungshalter 5 × 20, RM 15 mm, 10 A, mit Haube | 10 | nur, wenn es genau diese Halter mit schneller Lieferung gibt. Sonst wie geplant [Wittko](https://wittko.eu/product-10-stueck-sicherungshalter-5x20mm-fuer-printmontage-rm-15-mm-10-a-250-v) (E49). DigiKey hat Markenhalter mit 10 A nur mit RM 22,5 mm |

## Offene Punkte

- **Durchgang 3, Teil 2 (30.10.):** Octopart-Export DigiKey geprüft. Ersetzt wurden zu teure Teile (100 nF, Sockel 20-polig), eine falsche Nummer (2,5 A flink) und einige Mengen. Im Warenkorb noch prüfen: Lager bei Adafruit 4162, Piezo, 2,5-A-Sicherung und Sockel 20-polig (nicht oder falsch im Export).
- **MKDS 3/2-5,08:** Octopart fand die Klemme nicht, weil nach dem Namen gesucht wurde. Die Bestellnummer ist **1711725** (24 A). Achtung, 1715721 ist die MKDS 1,5/2-5,08 mit nur 17,5 A.
- **Piezo PKM22EPPH4001-B0:** Murata führt ihn als „Last Time Buy“, letzte Bestellung bis 31.03.2027. Octopart findet ihn bei DigiKey nicht, laut DigiKey-Liste am 30.10. aber 5 566 auf Lager (0,60 € netto). Deshalb 3 statt 2 Stück. Fehlt er im Warenkorb, braucht es einen Ersatz, und das wäre eine Änderung an E12 (Entscheidung in 07).
- **Hohlbuchsen X15, X16 (Switchcraft 721A):** Gehäuse aus Kunststoff, Gewindehülse und Mutter aber aus Metall. Laut Switchcraft gibt es für isolierte Montage eigene Isolierscheiben, die Hülse ist also vermutlich mit dem Minus-Kontakt verbunden. In einem Kunststoffgehäuse unkritisch, in einem Metallgehäuse nur mit Isolierscheiben (geschaltete Masse, E80). Das Gehäusematerial ist noch offen.
- **Nicht bei DigiKey, kommt in den Durchgang für RobotShop EU und Botland** (zusammen mit den Pololu-Wandlern, damit es eine Lieferung bleibt): DFRobot **DFR0821** (Mouser nur ab Werk, 4–6 Wochen), Adafruit **2104** und **4162** falls DigiKey sie beim Export nicht auf Lager hat (4162 gibt es bei Eckstein lieferbar).
- **Encoder E33, Bezugsweg für Privatkunden: RS Components (de.rs-online.com).** RS liefert seit Kurzem auch an Privatkunden, nur per Gastbestellung und Kreditkarte, mit eigenen AGB für Verbraucher (S 30.10., Hilfeseite „Privatkunden“). RS führt die M45T als Einzelstück unter **RS-Nr. 241-2353** (241-2352 ist die 10er-Box). Preis und Lager auf der deutschen Produktseite sind **noch nicht geprüft** (Durchgang 2). Achtung: RS beschreibt die Achse als „6 mm, geschlitzt“, Farnell und [17](../docs/konzept/17_encoder.md) als 4,5 mm Vierkant mit Gewindebohrung (Typ 45). Vor der Bestellung auf der Produktseite die Herstellernummer **E33-VT652-M45T** prüfen, nicht die Achsangabe. Farnell liefert nur an Gewerbe (33,90 € netto, 30.10.). Bei den Hobby-Shops (Reichelt, Berrybase, Eckstein, RobotShop EU, Botland) hat die Websuche am 30.10. keinen Treffer ergeben, im Shop selbst ist das noch nicht geprüft. don-audio.com (Privatkunden) führt die E33-VT652-**M03T** (andere Achse, siehe 17), die M45T dort nicht gefunden.
- **Adafruit 4162:** Octopart ordnet die Nummer einem falschen Teil zu. Bei DigiKey (Bestellnummer 1528-2891-ND) und Mouser über die Shopseite prüfen.
- **Conrad:** Gilt der Octopart-Preis (netto × 1,19) auch für Privatkunden? Im ersten Durchgang **nicht prüfbar**: conrad.de blockiert den automatischen Abruf (Bot-Erkennung, 30.10.). Den Abgleich an MCP23017-E/SP (Conrad 651440, Octopart 3,61 € netto = 4,30 € brutto) einmal von Hand im Browser machen. Bis dahin gelten die Conrad-Zellen nur unter diesem Vorbehalt.
- **Berrybase, falscher ESP32-Treffer:** Die Suche nach dem DevKitC führt bei Berrybase auch auf eine Seite mit dem **N32R16V** (32 MB Flash, 16 MB Octal-PSRAM, 1,8-V-Flash, Artikelnummer widersprüchlich „ESP32S3N8R16“, 28,90 €, lieferbar). Nicht bestellen, falsches Board (E108). Die richtige N8R8-Seite steht in der Matrix und ist nicht verfügbar.
- **Reichelt, falscher D4184-Treffer:** Reichelt führt nur den nackten MOSFET **AOD4184A** (DPAK, SMD, 0,43 €), nicht das Modul. Kein SMD gewünscht, für M1–M3 also weiter Amazon oder AZ-Delivery.
- **Eckstein, falsche RTC:** Der Treffer ist DFRobot **DFR0151 (DS1307)**, kein DS3232. Den DFR0821 hat bisher kein Händler der Matrix, gesehen am 30.10. bei Mouser (ca. 10,32 €, „ab Werk“, Octopart fand dort kein Angebot) und Tinytronics (NL, 11,50 €). Im Durchgang für RobotShop EU und Botland auf der Shopseite prüfen. Gleichwertiger Ersatz wäre DFR0819 (DS3231, gleiche Bauform), laut Mouser derzeit vom Hersteller nicht bestellbar.
- **Eckstein „in Ihrem Lieferland nicht verfügbar“:** Beim automatischen Abruf zeigen alle Eckstein-Seiten diesen Hinweis, vermutlich weil kein Lieferland gewählt ist. Maßgeblich ist der Lagerstand, den der Nutzer im Shop gesehen hat (N).
- **Reichelt GST220A12-R7B:** Herstellernummer auf der Seite bestätigt, Ausgang „DIN 4-Pin“. Netzkabel (Kaltgeräte C13) **nicht** im Lieferumfang, falls keins vorhanden, beim Händler des Netzteils mitbestellen (bei Reichelt z. B. NKSK 200 SW).
- **Noch offen nach Durchgang 2:** Berrybase SEN0205, alle Zellen bei RobotShop EU und Botland. Reichelt für ICs und Kleinteile entfällt (Regel ab Durchgang 3).
- **Bei keinem der drei Distributoren ein Angebot (Durchgang 1):** Pololu D36V50F5, D36V50F6, U3V50F24, DFR0821. Piezo PKM22 und MKDS 3/2-5,08 siehe oben.

## So wird die Matrix gefüllt

- **DigiKey, Mouser, Conrad:** je ein Octopart-Export, bei dem im BOM-Tool **nur dieser eine Händler** zugelassen ist (erledigt 30.10.2026). Exporte in [`octopart/`](octopart/), vor dem Eintragen mit `python3 hardware/octopart/pruefen.py <Export>` prüfen. Neue Teile brauchen zuerst eine Zeile in `typpruefung.csv`.
- **Richtige Ausführung im Shop:** Bei jeder Shopseite die Spalten „Verwechslungsgefahr“ und „Preis min/max“ aus `typpruefung.csv` gegenlesen. Wo der Shop die Herstellernummer oder EAN zeigt, muss sie übereinstimmen.
- **Berrybase, Eckstein, RobotShop EU, Botland:** nur noch für die erste Tabelle (Module), von Claude in Durchgängen, jede Zelle über die geöffnete Shopseite. Nach jedem Durchgang committen.
- **Kleinteile (ab Durchgang 3):** nur DigiKey über den Octopart-Export. Fällt ein Teil durch, zuerst die Alternative in der Stückliste, dann ein Händler, bei dem ohnehin bestellt wird.
- Den genauen Typ beachten: N8R8 (kein N16R8), KPJX-PM-4S (kein „-S“), 74**HCT**245, MKDS 3 = 1711725 (nicht 1715721).
