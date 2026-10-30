# Preismatrix: jede Zeile bei jedem Händler

*Stand: 30. Oktober 2026. Neu aufgebaut: alle Zeilen der [Bestellliste](bestellliste.md) (56), alle Händler (8), nur Preise für Privatkunden. Wird in Durchgängen gefüllt, siehe „So wird die Matrix gefüllt“ unten.*

**Zelle:** Preis **brutto** · Lager oder Lieferzeit · Link · Quelle und Datum.
**offen** = noch nicht geprüft. **–** = Händler führt das Teil nicht (geprüft).
**S** = Shopseite direkt geöffnet. **O** = Octopart-Export oder -Teileseite (dort netto, hier mal 1,19 gerechnet). Treffer aus Suchmaschinen zählen nicht, sie zeigen oft einen alten Stand.

**Händler:** DigiKey, Mouser, Reichelt, Conrad, Berrybase, Eckstein, RobotShop EU, Botland. Farnell fehlt, weil es nur an Gewerbe liefert. **Botland ist vorläufig:** Der internationale Shop (botland.store) verkauft nur an registrierte Geschäftskunden, für botland.de ist das im ersten Durchgang zu prüfen. Amazon und AZ-Delivery stehen nur in der kleinen Tabelle unten, für die zwei Teile, die es vor allem dort gibt.

### Module, Board, Netzteil, Encoder

| Kennz. | Teil | Menge | DigiKey | Mouser | Reichelt | Conrad | Berrybase | Eckstein | RobotShop EU | Botland |
|---|---|---|---|---|---|---|---|---|---|---|
| U4 | Espressif ESP32-S3-DevKitC-1-**N8R8** | 2 | 15,67 € · 50 · [↗](https://www.digikey.de/de/products/result?keywords=1965-ESP32-S3-DEVKITC-1-N8R8-ND) · O 30.10. | offen | offen | offen | 20,90 € · **nicht verfügbar** · [↗](https://www.berrybase.de/en/espressif-esp32-s3-devkitc-1-n8r8-wifi-bluetooth-le-8mb-flash-8mb-psram-240mhz-5v-3-3v) · S 30.10. | offen | offen | offen |
| – | Mean Well GST220A12-R7B | 1 | offen | offen | offen | offen | offen | offen | offen | offen |
| – | Elma E33-VT652-M45T | 1 | offen | offen | offen | offen | offen | offen | offen | offen |
| U1 | Pololu D36V50F5 | 1 | offen | offen | offen | offen | 34,95 € · **nicht verfügbar** · [↗](https://www.berrybase.de/en/pololu-d36v50f5-5v-5.5a-step-down-voltage-regulator) · S 30.10. | 41,59 € · 8–10 Tage · [↗](https://eckstein-shop.de/Pololu-5V-55A-Step-Down-Voltage-Regulator-D36V50F5-EN) · S 30.10. | offen | offen |
| U11 | Pololu U3V50F24 | 1 | offen | offen | offen | offen | offen | 38,02 € · 8–10 Tage · [↗](https://eckstein-shop.de/Pololu-24V-Step-Up-Spannungsregler-U3V50F24-EN) · S 30.10. | offen | offen |
| U12 | Pololu D36V50F6 | 1 | offen | offen | offen | offen | offen | 41,59 € · 8–10 Tage · [↗](https://eckstein-shop.de/Pololu-6V-55A-Step-Down-Voltage-Regulator-D36V50F6-EN) · S 30.10. | offen | offen |
| X4 | Adafruit 2104 (HUB75-Breakout) | 1 | offen | 1,33 € · 114 · [↗](https://www.mouser.de/c/?q=485-2104) · O 30.10. | offen | offen | offen | offen | offen | offen |
| U9 | Adafruit 4162 (VEML7700-Modul) | 1 | offen | offen | offen | offen | offen | offen | offen | offen |
| U13, U14 | Adafruit 904 (INA219) | 3 | 10,40 € · 1 039 · [↗](https://www.digikey.de/de/products/result?keywords=1528-904-ND) · O 30.10. | offen | offen | offen | offen | offen | offen | offen |
| – | Adafruit 4965 (Leckagesensor) | 1 | 2,03 € · 153 · [↗](https://www.digikey.de/de/products/result?keywords=adafruit%204965) · O 30.10. | offen | offen | offen | offen | offen | offen | offen |
| U8 | DFRobot DFR0821 (RTC) | 1 | offen | offen | offen | offen | offen | offen | offen | offen |
| – | DFRobot KIT0021 (DS18B20) | 2 | offen | offen | offen | offen | offen | offen | offen | offen |
| – | DFRobot SEN0205 (Füllstand) | 2 | 7,21 € · 212 · [↗](https://www.digikey.de/de/products/result?keywords=SEN0205) · O 30.10. | offen | offen | offen | offen | offen | offen | offen |
| – | DFRobot DFR0523 (Dosierpumpe) | 2 | 25,07 € · 23 · [↗](https://www.digikey.de/de/products/result?keywords=DFR0523) · O 30.10. | offen | offen | offen | offen | offen | offen | offen |
| M1–M3 | D4184-Modul ohne Optokoppler | 5 | offen | offen | offen | offen | offen | offen | offen | offen |

### ICs und Halbleiter

| Kennz. | Teil | Menge | DigiKey | Mouser | Reichelt | Conrad | Berrybase | Eckstein | RobotShop EU | Botland |
|---|---|---|---|---|---|---|---|---|---|---|
| Q1, Q9, Q11 | Vishay SUP53P06-20-E3 | 4 | offen | offen | offen | offen | offen | offen | offen | offen |
| U2 | ATtiny85-20PU | 2 | offen | offen | offen | offen | offen | offen | offen | offen |
| U5 | MCP23017-E/SP | 2 | offen | offen | offen | offen | offen | offen | offen | offen |
| U6, U7 | 74**HCT**245, DIP-20 | 3 | offen | offen | offen | offen | offen | offen | offen | offen |
| U3 | MCP1702-3302E/TO | 2 | offen | offen | offen | offen | offen | offen | offen | offen |
| Q2–Q5, Q7, Q8, Q10, Q12 | BC547B | 20 | offen | offen | offen | offen | offen | offen | offen | offen |
| Q6 | BC557B | 5 | offen | offen | offen | offen | offen | offen | offen | offen |
| D1 | 1N5819 | 5 | offen | 0,15 € (ab 10) · 20 589 · [↗](https://www.mouser.de/c/?q=821-1N5819) · O 30.10. | offen | offen | offen | offen | offen | offen |
| D2, D3 | BAT85 | 5 | offen | offen | offen | offen | offen | offen | offen | offen |
| D4 | 1N4007 | 5 | 0,25 € · 419 898 · [↗](https://www.digikey.de/de/products/result?keywords=1N4007) · O 30.10. | offen | offen | offen | offen | offen | offen | offen |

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
| X1 | Kycon KPJX-PM-4S (ohne „-S“) | 1 | 2,56 € · 21 114 · [↗](https://www.digikey.de/de/products/result?keywords=2092-KPJX-PM-4S-ND) · O 30.10. | offen | offen | offen | offen | offen | offen | offen |
| X2 | Phoenix MKDS 3/2-5,08 | 2 | offen | offen | offen | offen | offen | offen | offen | offen |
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
| LS1 | Murata PKM22EPPH4001-B0 | 2 | offen | offen | offen | offen | offen | offen | offen | offen |
| W1 … | Litze 2,5 / 1,5 / 0,75 / 0,5 mm², rot und schwarz | je m | offen | offen | offen | offen | offen | offen | offen | offen |
| X10 | Kabel 4-adrig | 1 m | offen | offen | offen | offen | offen | offen | offen | offen |

### Nur Amazon und AZ-Delivery

| Kennz. | Teil | Menge | Amazon | AZ-Delivery |
|---|---|---|---|---|
| M1–M3 | D4184-Modul ohne Optokoppler | 5er-Pack | offen | offen |
| X5, X17, X24 | JST-XH-Set mit vorgecrimpten Kabeln | 1 | offen | offen |

## So wird die Matrix gefüllt

- **DigiKey, Mouser, Conrad (und Reichelt, falls Octopart ihn führt):** je ein Octopart-Export, bei dem im BOM-Tool **nur dieser eine Händler** zugelassen ist. Dann hat jede Zeile ein Angebot dieses Händlers, und eine ganze Spalte ist in einem Schritt gefüllt. Den Export hochladen, Claude trägt ihn ein.
- **Berrybase, Eckstein, RobotShop EU, Botland und Reichelt (falls nicht über Octopart):** von Claude in Durchgängen, jede Zelle über die geöffnete Shopseite. Nach jedem Durchgang committen.
- Den genauen Typ beachten: N8R8 (kein N16R8), KPJX-PM-4S (kein „-S“), 74**HCT**245.
