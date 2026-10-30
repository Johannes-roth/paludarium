# Preismatrix: jede Zeile bei jedem Händler

*Stand: 30. Oktober 2026, Durchgang 2: Reichelt, Berrybase und Eckstein für die Module nach der Shop-Recherche des Nutzers, Treffer von Claude auf der Shopseite gegengeprüft. Davor Durchgang 1: DigiKey, Mouser und Conrad aus je einem Octopart-Export, bei dem nur dieser Händler zugelassen war, automatisch geprüft mit [`octopart/pruefen.py`](octopart/pruefen.py). Alle Zeilen der [Bestellliste](bestellliste.md), nur Preise für Privatkunden. Wird in Durchgängen gefüllt, siehe „So wird die Matrix gefüllt“ unten.*

**Zelle:** Stückpreis **brutto** · Lager · Link · Prüfergebnis · Quelle und Datum.
- **✓** = richtiges Teil: Teilenummer, Hersteller, Gehäuse, Preisspanne und Lager passen zu den Regeln in [`octopart/typpruefung.csv`](octopart/typpruefung.csv).
- **⚠** = richtiges Teil mit Haken, z. B. Mindestmenge größer als der Bedarf.
- **✗** = Octopart hat ein anderes Teil zugeordnet. Zählt nicht.
- **kein Angebot** = Octopart hat bei diesem Händler kein lieferbares Angebot gefunden. Heißt nicht sicher, dass er das Teil nicht führt.
- **offen** = noch nicht geprüft. **–** = Händler führt das Teil nicht (auf der Shopseite geprüft).
- **Prüfregel:** Jede Zeile hat eine Regel in [`octopart/typpruefung.csv`](octopart/typpruefung.csv), auch die Teile ohne Octopart-Angebot: was genau stimmen muss, plausible Preisspanne, bekannte Verwechslungen. Ein Shop-Eintrag bekommt ✓ nur, wenn er dagegen geprüft ist.
- **S** = Shopseite direkt geöffnet. **O** = Octopart. Octopart liefert netto, hier mal 1,19 gerechnet. **N** = vom Nutzer im Shop geprüft (Suche, Lagerstand). „– · Suche o. Treffer · N“ heißt: Die Suche im Shop nach Teilenummer und Name hat nichts ergeben. Treffer aus Suchmaschinen zählen nicht.

**Conrad:** Octopart zeigt die Preise von Conrad netto. Ob sie für Privatkunden auf conrad.de genauso gelten, beim ersten Shop-Durchgang an einem Teil gegenprüfen.

**Händler:** DigiKey, Mouser, Reichelt, Conrad, Berrybase, Eckstein, RobotShop EU, Botland. Farnell fehlt, weil es nur an Gewerbe liefert. **Botland:** Gemeint ist **botland.de**. Der internationale Shop (botland.store) verkauft nur an registrierte Geschäftskunden, botland.de dagegen an Privatkunden (geprüft 30.10. auf botland.de: Bestellen ohne Konto, Widerrufsrecht „steht Verbrauchern zu“, Versand nach Deutschland, Preise mit 19 % deutscher MwSt.). Versand aus Polen, 4,69 € (GLS), frei ab 100 €. Botlands EAN (590…) ist eine eigene Händlernummer, nicht die Hersteller-EAN, geprüft wird über die Pololu-Nummer im Titel. Botland nennt bei den D36V50Fx den Spitzenstrom („5V 8A“), Pololu den Dauerstrom (5,5 A): gleiches Teil. Amazon und AZ-Delivery stehen nur in der kleinen Tabelle unten, für die zwei Teile, die es vor allem dort gibt.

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

### ICs und Halbleiter

| Kennz. | Teil | Menge | DigiKey | Mouser | Reichelt | Conrad | Berrybase | Eckstein | RobotShop EU | Botland |
|---|---|---|---|---|---|---|---|---|---|---|
| Q1, Q9, Q11 | Vishay SUP53P06-20-E3 | 4 | 5,31 € · 3 964 · [↗](https://www.digikey.de/de/products/result?keywords=SUP53P06-20-E3-ND) · ✓ · O 30.10. | 4,61 € · 154 · [↗](https://www.mouser.de/c/?q=781-SUP53P06-20-E3) · ✓ · O 30.10. | offen | kein Angebot · O 30.10. | offen | offen | offen | offen |
| U2 | ATtiny85-20PU | 2 | 1,74 € · 17 951 · [↗](https://www.digikey.de/de/products/result?keywords=ATTINY85-20PU-ND) · ✓ · O 30.10. | 1,77 € · 7 617 · [↗](https://www.mouser.de/c/?q=556-ATTINY85-20PU) · ✓ · O 30.10. | offen | 5,49 € · 75 · [↗](https://www.conrad.de/de/search.html?search=3027679) · ✓ · O 30.10. | offen | offen | offen | offen |
| U5 | MCP23017-E/SP | 2 | 1,76 € · 7 690 · [↗](https://www.digikey.de/de/products/result?keywords=MCP23017-E/SP-ND) · ✓ · O 30.10. | 1,81 € · 11 402 · [↗](https://www.mouser.de/c/?q=579-MCP23017-E/SP) · ✓ · O 30.10. | offen | 4,30 € · 1 111 · [↗](https://www.conrad.de/de/search.html?search=651440) · ✓ · O 30.10. | offen | offen | offen | offen |
| U6, U7 | 74**HCT**245, DIP-20 | 3 | 1,06 € · 1 978 · [↗](https://www.digikey.de/de/products/result?keywords=296-1612-5-ND) · ✓ · O 30.10. | 1,00 € · 6 695 · [↗](https://www.mouser.de/c/?q=595-SN74HCT245N) · ✓ · O 30.10. | offen | 1,99 € · 256 · [↗](https://www.conrad.de/de/search.html?search=2993683) · ✓ · O 30.10. | offen | offen | offen | offen |
| U3 | MCP1702-3302E/TO | 2 | 0,68 € · 3 411 · [↗](https://www.digikey.de/de/products/result?keywords=MCP1702-3302E/TO-ND) · ✓ · O 30.10. | 0,69 € · 1 787 · [↗](https://www.mouser.de/c/?q=579-MCP1702-3302E/TO) · ✓ · O 30.10. | offen | kein Angebot · O 30.10. | offen | offen | offen | offen |
| Q2–Q5, Q7, Q8, Q10, Q12 | BC547B | 20 | 0,09 € · 23 059 · [↗](https://www.digikey.de/de/products/result?keywords=4878-BC547BCT-ND) · ✓ · O 30.10. | 0,10 € · 20 760 · [↗](https://www.mouser.de/c/?q=637-BC547B) · ✓ · O 30.10. | offen | 0,04 € · 4 686 · [↗](https://www.conrad.de/de/search.html?search=155012) · ✓ · O 30.10. | offen | offen | offen | offen |
| Q6 | BC557B | 5 | 0,15 € · 2 454 · [↗](https://www.digikey.de/de/products/result?keywords=4878-BC557BCT-ND) · ✓ · O 30.10. | 0,16 € · 4 807 · [↗](https://www.mouser.de/c/?q=637-BC557B) · ✓ · O 30.10. | offen | 0,04 € · 1 137 · [↗](https://www.conrad.de/de/search.html?search=155098) · ✓ · O 30.10. | offen | offen | offen | offen |
| D1 | 1N5819 | 5 | 0,33 € · 8 587 · [↗](https://www.digikey.de/de/products/result?keywords=1801-1N5819CT-ND) · ✓ · O 30.10. | 0,15 € · 20 589 · [↗](https://www.mouser.de/c/?q=821-1N5819) · ⚠ Mindestmenge 10 · O 30.10. | offen | 0,10 € · 338 · [↗](https://www.conrad.de/de/search.html?search=2994469) · ✓ · O 30.10. | offen | offen | offen | offen |
| D2, D3 | BAT85 | 5 | 0,52 € · 31 132 · [↗](https://www.digikey.de/de/products/result?keywords=BAT85S-TAPCT-ND) · ✓ · O 30.10. | 0,24 € · 41 943 · [↗](https://www.mouser.de/c/?q=78-BAT85S-TAP) · ⚠ Mindestmenge 10 · O 30.10. | offen | 0,13 € · 980 · [↗](https://www.conrad.de/de/search.html?search=3028246) · ✓ · O 30.10. | offen | offen | offen | offen |
| D4 | 1N4007 | 5 | 0,25 € · 419 898 · [↗](https://www.digikey.de/de/products/result?keywords=1N4007-TPMSCT-ND) · ✓ · O 30.10. | kein Angebot · O 30.10. | offen | kein Angebot · O 30.10. | offen | offen | offen | offen |

### Passive Bauteile

| Kennz. | Teil | Menge | DigiKey | Mouser | Reichelt | Conrad | Berrybase | Eckstein | RobotShop EU | Botland |
|---|---|---|---|---|---|---|---|---|---|---|
| R… | Widerstandssortiment Metallschicht 0,6 W, E12 | 1 | offen | offen | offen | offen | offen | offen | offen | offen |
| R67, R68 | 47 Ω, 1 W, Metallschicht | 5 | offen | offen | offen | offen | offen | offen | offen | offen |
| C5, C8–C10, C16, C17 | 100 nF / 50 V, Keramik, radial | 20 | offen | offen | offen | offen | offen | offen | offen | offen |
| C6, C7 | 1 µF / 50 V, Keramik X7R | 5 | offen | offen | offen | offen | offen | offen | offen | offen |
| C4 | 3,3 µF / 50 V, Keramik X7R, RM 5,08 | 3 | offen | offen | offen | offen | offen | offen | offen | offen |
| C3 | 220 nF / 100 V, Folie, RM 5 | 3 | offen | offen | offen | offen | offen | offen | offen | offen |
| C11–C13 | 10 nF / 50 V, Keramik | 10 | offen | offen | offen | offen | offen | offen | offen | offen |
| C1, C14 | 1000 µF / 25 V, 105 °C, low-ESR, RM 5 | 3 | offen | offen | offen | offen | offen | offen | offen | offen |
| C2 | 470 µF / 16 V, 105 °C | 2 | offen | offen | offen | offen | offen | offen | offen | offen |

### Sicherungen

| Kennz. | Teil | Menge | DigiKey | Mouser | Reichelt | Conrad | Berrybase | Eckstein | RobotShop EU | Botland |
|---|---|---|---|---|---|---|---|---|---|---|
| F1–F8 | Sicherungshalter 5 × 20, RM 15 mm, mit Haube | 10 | offen | offen | offen | offen | offen | offen | offen | offen |
| F1, F5 | Feinsicherung 3,15 A träge | je 5 | offen | offen | offen | offen | offen | offen | offen | offen |
| F4 | Feinsicherung 4 A träge | 5 | offen | offen | offen | offen | offen | offen | offen | offen |
| F6 | Feinsicherung 2 A träge (+ 1 A träge) | je 5 | offen | offen | offen | offen | offen | offen | offen | offen |
| F7 | Feinsicherung 1 A flink | 5 | offen | offen | offen | offen | offen | offen | offen | offen |
| F8 | Feinsicherung 2,5 A flink | 5 | offen | offen | offen | offen | offen | offen | offen | offen |

### Stecker, Leisten, Kabel

| Kennz. | Teil | Menge | DigiKey | Mouser | Reichelt | Conrad | Berrybase | Eckstein | RobotShop EU | Botland |
|---|---|---|---|---|---|---|---|---|---|---|
| X1 | Kycon KPJX-PM-4S (ohne „-S“) | 1 | 2,56 € · 21 114 · [↗](https://www.digikey.de/de/products/result?keywords=2092-KPJX-PM-4S-ND) · ✓ · O 30.10. | 2,86 € · 8 458 · [↗](https://www.mouser.de/c/?q=806-KPJX-PM-4S) · ✓ · O 30.10. | offen | kein Angebot · O 30.10. | offen | offen | offen | offen |
| X2 | Phoenix MKDS 3/2-5,08 | 2 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | offen | kein Angebot · O 30.10. | offen | offen | offen | offen |
| X4 | Wannenstecker 2 × 8, gerade (z. B. WSL 16G) | 2 | offen | offen | offen | offen | offen | offen | offen | offen |
| X5, X17, X24 | JST-XH-Set mit vorgecrimpten Kabeln | 1 | offen | offen | offen | offen | offen | offen | offen | offen |
| X15, X16 | Hohlstecker-Einbaubuchse 5,5 × 2,1, Kunststoff | 3 | offen | offen | offen | offen | offen | offen | offen | offen |
| X6 … | Stiftleiste 1 × 40, gerade | 6 | offen | offen | offen | offen | offen | offen | offen | offen |
| – | Stiftleiste 1 × 40, gewinkelt | 1 | offen | offen | offen | offen | offen | offen | offen | offen |
| U4, X9 | Buchsenleiste 1 × 40 | 6 | offen | offen | offen | offen | offen | offen | offen | offen |
| U2 | IC-Sockel 8-polig, gedrehte Kontakte | 2 | offen | offen | offen | offen | offen | offen | offen | offen |
| U6, U7 | IC-Sockel 20-polig | 3 | offen | offen | offen | offen | offen | offen | offen | offen |
| U5 | IC-Sockel 28-polig schmal | 2 | offen | offen | offen | offen | offen | offen | offen | offen |
| X14 | Steckbrücken Buchse–Buchse | 1 Set | offen | offen | offen | offen | offen | offen | offen | offen |
| U8 | Knopfzelle CR1220 | 2 | offen | offen | offen | offen | offen | offen | offen | offen |
| LS1 | Murata PKM22EPPH4001-B0 | 2 | kein Angebot · O 30.10. | kein Angebot · O 30.10. | offen | kein Angebot · O 30.10. | offen | offen | offen | offen |
| W1 … | Litze 2,5 / 1,5 / 0,75 / 0,5 mm², rot und schwarz | je m | offen | offen | offen | offen | offen | offen | offen | offen |
| X10 | Kabel 4-adrig | 1 m | offen | offen | offen | offen | offen | offen | offen | offen |

### Nur Amazon und AZ-Delivery

| Kennz. | Teil | Menge | Amazon | AZ-Delivery |
|---|---|---|---|---|
| M1–M3 | D4184-Modul ohne Optokoppler | 5er-Pack | offen | offen |
| X5, X17, X24 | JST-XH-Set mit vorgecrimpten Kabeln | 1 | offen | offen |

## Offene Punkte

- **Encoder E33, Bezugsweg für Privatkunden: RS Components (de.rs-online.com).** RS liefert seit Kurzem auch an Privatkunden, nur per Gastbestellung und Kreditkarte, mit eigenen AGB für Verbraucher (S 30.10., Hilfeseite „Privatkunden“). RS führt die M45T als Einzelstück unter **RS-Nr. 241-2353** (241-2352 ist die 10er-Box). Preis und Lager auf der deutschen Produktseite sind **noch nicht geprüft** (Durchgang 2). Achtung: RS beschreibt die Achse als „6 mm, geschlitzt“, Farnell und [17](../docs/konzept/17_encoder.md) als 4,5 mm Vierkant mit Gewindebohrung (Typ 45). Vor der Bestellung auf der Produktseite die Herstellernummer **E33-VT652-M45T** prüfen, nicht die Achsangabe. Farnell liefert nur an Gewerbe (33,90 € netto, 30.10.). Bei den Hobby-Shops (Reichelt, Berrybase, Eckstein, RobotShop EU, Botland) hat die Websuche am 30.10. keinen Treffer ergeben, im Shop selbst ist das noch nicht geprüft. don-audio.com (Privatkunden) führt die E33-VT652-**M03T** (andere Achse, siehe 17), die M45T dort nicht gefunden.
- **Adafruit 4162:** Octopart ordnet die Nummer einem falschen Teil zu. Bei DigiKey (Bestellnummer 1528-2891-ND) und Mouser über die Shopseite prüfen.
- **Conrad:** Gilt der Octopart-Preis (netto × 1,19) auch für Privatkunden? Im ersten Durchgang **nicht prüfbar**: conrad.de blockiert den automatischen Abruf (Bot-Erkennung, 30.10.). Den Abgleich an MCP23017-E/SP (Conrad 651440, Octopart 3,61 € netto = 4,30 € brutto) einmal von Hand im Browser machen. Bis dahin gelten die Conrad-Zellen nur unter diesem Vorbehalt.
- **Berrybase, falscher ESP32-Treffer:** Die Suche nach dem DevKitC führt bei Berrybase auch auf eine Seite mit dem **N32R16V** (32 MB Flash, 16 MB Octal-PSRAM, 1,8-V-Flash, Artikelnummer widersprüchlich „ESP32S3N8R16“, 28,90 €, lieferbar). Nicht bestellen, falsches Board (E108). Die richtige N8R8-Seite steht in der Matrix und ist nicht verfügbar.
- **Reichelt, falscher D4184-Treffer:** Reichelt führt nur den nackten MOSFET **AOD4184A** (DPAK, SMD, 0,43 €), nicht das Modul. Kein SMD gewünscht, für M1–M3 also weiter Amazon oder AZ-Delivery.
- **Eckstein, falsche RTC:** Der Treffer ist DFRobot **DFR0151 (DS1307)**, kein DS3232. Den DFR0821 hat bisher kein Händler der Matrix, gesehen am 30.10. bei Mouser (ca. 10,32 €, „ab Werk“, Octopart fand dort kein Angebot) und Tinytronics (NL, 11,50 €). In Durchgang 3 auf der Shopseite prüfen. Gleichwertiger Ersatz wäre DFR0819 (DS3231, gleiche Bauform), laut Mouser derzeit vom Hersteller nicht bestellbar.
- **Eckstein „in Ihrem Lieferland nicht verfügbar“:** Beim automatischen Abruf zeigen alle Eckstein-Seiten diesen Hinweis, vermutlich weil kein Lieferland gewählt ist. Maßgeblich ist der Lagerstand, den der Nutzer im Shop gesehen hat (N).
- **Reichelt GST220A12-R7B:** Herstellernummer auf der Seite bestätigt, Ausgang „DIN 4-Pin“. Netzkabel (Kaltgeräte C13) **nicht** im Lieferumfang, bei Reichelt z. B. NKSK 200 SW mitbestellen, falls keins vorhanden.
- **Noch offen nach Durchgang 2:** Berrybase SEN0205, alle Zellen bei RobotShop EU und Botland, Reichelt für ICs und Kleinteile.
- **Bei keinem der drei Distributoren ein Angebot:** Pololu D36V50F5, D36V50F6, U3V50F24, DFR0821, Piezo PKM22, MKDS 3/2-5,08. Kommen in den Shop-Durchgängen dran.

## So wird die Matrix gefüllt

- **DigiKey, Mouser, Conrad:** je ein Octopart-Export, bei dem im BOM-Tool **nur dieser eine Händler** zugelassen ist (erledigt 30.10.2026). Exporte in [`octopart/`](octopart/), vor dem Eintragen mit `python3 hardware/octopart/pruefen.py <Export>` prüfen. Neue Teile brauchen zuerst eine Zeile in `typpruefung.csv`.
- **Richtige Ausführung im Shop:** Bei jeder Shopseite die Spalten „Verwechslungsgefahr“ und „Preis min/max“ aus `typpruefung.csv` gegenlesen. Wo der Shop die Herstellernummer oder EAN zeigt, muss sie übereinstimmen.
- **Berrybase, Eckstein, RobotShop EU, Botland und Reichelt (falls nicht über Octopart):** von Claude in Durchgängen, jede Zelle über die geöffnete Shopseite. Nach jedem Durchgang committen.
- Den genauen Typ beachten: N8R8 (kein N16R8), KPJX-PM-4S (kein „-S“), 74**HCT**245.
