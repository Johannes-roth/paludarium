---
type: topic
status: current
description: Prices and stock of the modules at every retailer and of the small parts at DigiKey, with a check result per cell and the way of working by which the matrix is filled.
decisions: [E118, E119, E120, E121, E130]
---
# Price matrix: modules at every retailer, small parts at DigiKey

All rows of the [order list](order_list.md), only prices for private customers. Filled in passes, see “How the matrix is filled” below.

**Cell:** unit price **gross** · stock · link · check result · source and date.
- **✓** = right part: part number, manufacturer, package, price range and stock match the rules in [`octopart/type_checks.csv`](octopart/type_checks.csv).
- **⚠** = right part with a catch, e.g. minimum quantity larger than the need.
- **✗** = Octopart has matched a different part. Does not count.
- **no offer** = Octopart has found no available offer at this retailer. Does not mean for certain that the retailer does not carry the part.
- **open** = not checked yet. **–** = retailer does not carry the part (checked on the shop page).
- **Check rule:** Every row has a rule in [`octopart/type_checks.csv`](octopart/type_checks.csv), also the parts without an Octopart offer: what exactly must match, plausible price range, known mix-ups. A shop entry gets ✓ only if it is checked against it.
- **S** = shop page opened directly. **O** = Octopart. Octopart gives net prices, here multiplied by 1.19. **N** = checked by the user in the shop (search, stock). “– · no search hits · N” means: The search in the shop by part number and name found nothing. Hits from search engines do not count.

**Rule from pass 3 on (E130):** Only the modules in the first table are still compared across several retailers. Everything else (ICs, semiconductors, passive components, fuses, connectors) comes from **one** retailer: **DigiKey**, because the order is placed there anyway (power supply, sensors and modules). What DigiKey does not carry, sells only in large minimum quantities or what is cheaper as a set goes first to a retailer that is ordered from anyway (Amazon, RS, Eckstein or Botland), only after that to a new one. Every chosen manufacturer part number has a check rule in [`octopart/type_checks.csv`](octopart/type_checks.csv). Minimum quantity and stock are reported by [`octopart/check_exports.py`](octopart/check_exports.py) for the export.

**Conrad:** Octopart shows the prices of Conrad net. Whether they apply in the same way to private customers on conrad.de, cross-check on one part at the first shop pass.

**Retailers:** DigiKey, Mouser, Reichelt, Conrad, Berrybase, Eckstein, RobotShop EU, Botland. Farnell is missing because it only delivers to businesses. **Botland:** Meant is **botland.de**. The international shop (botland.store) sells only to registered business customers, botland.de on the other hand to private customers (checked 30.10. on botland.de: ordering without an account, right of withdrawal “steht Verbrauchern zu”, shipping to Germany, prices with 19 % German VAT). Shipping from Poland, €4.69 (GLS), free from €100. Botland's EAN (590…) is a retailer number of its own, not the manufacturer EAN, the check goes via the Pololu number in the title. For the D36V50Fx Botland states the peak current (“5V 8A”), Pololu the continuous current (5.5 A): same part. Amazon (also for AZ-Delivery, which sells there) is in the table below, for sets and parts that are easier to get there.

### Modules, board, power supply, encoder

| Ref. | Part | Quantity | DigiKey | Mouser | Reichelt | Conrad | Berrybase | Eckstein | RobotShop EU | Botland |
|---|---|---|---|---|---|---|---|---|---|---|
| – | Mean Well GST220A12-R7B | 1 | €75.65 · 439 · [↗](https://www.digikey.de/de/products/result?keywords=1866-2082-ND) · ✓ · O 30.10. | €77.25 · 82 · [↗](https://www.mouser.de/c/?q=709-GST220A12-R7B) · ✓ · O 30.10. | €82.95 · in stock · [↗](https://www.reichelt.de/de/de/shop/produkt/tischnetzteil_180_w_12_v_15_a-171076) · ✓ · S 30.10. | no offer · O 30.10. | – · no search hits · N 30.10. | – · no search hits · N 30.10. | open | open |
| – | Elma E33-VT652-M45T (planned, E68). **Ordered: E33-VT6C2-M45T** at RS, 241-2358, €36.79 net, delivery 04.11. (user's cart 30.10., E120) | 1 | no offer · O 30.10. | no offer · O 30.10. | – · no search hits · N 30.10. | no offer · O 30.10. | – · no search hits · N 30.10. | – · no search hits · N 30.10. | open · no search hits 30.10. | open · no search hits 30.10. |
| U1 | Pololu D36V50F5 | 1 | no offer · O 30.10. | no offer · O 30.10. | – · no search hits · N 30.10. | no offer · O 30.10. | €34.95 · **not available** · [↗](https://www.berrybase.de/en/pololu-d36v50f5-5v-5.5a-step-down-voltage-regulator) · S 30.10. **Chosen** (user's cart 30.10.: three converters €121.20, D36V50F5 immediately, the others by 14.11., shipping from €6.50; available immediately nowhere else) | €41.59 · 8–10 days · [↗](https://eckstein-shop.de/Pololu-5V-55A-Step-Down-Voltage-Regulator-D36V50F5-EN) · S 30.10. | open | open |
| U11 | Pololu U3V50F24 | 1 | no offer · O 30.10. | no offer · O 30.10. | – · no search hits · N 30.10. | no offer · O 30.10. | – · no search hits · N 30.10. | €38.02 · 8–10 days · [↗](https://eckstein-shop.de/Pololu-24V-Step-Up-Spannungsregler-U3V50F24-EN) · S 30.10. **Chosen** (user's cart 30.10.: three converters €121.20, D36V50F5 immediately, the others by 14.11., shipping from €6.50; available immediately nowhere else) | open | open |
| U12 | Pololu D36V50F6 | 1 | no offer · O 30.10. | no offer · O 30.10. | – · no search hits · N 30.10. | no offer · O 30.10. | – · no search hits · N 30.10. | €41.59 · 8–10 days · [↗](https://eckstein-shop.de/Pololu-6V-55A-Step-Down-Voltage-Regulator-D36V50F6-EN) · S 30.10. **Chosen** (user's cart 30.10.: three converters €121.20, D36V50F5 immediately, the others by 14.11., shipping from €6.50; available immediately nowhere else) | open | open |
| U9 | Adafruit 4162 (VEML7700 module) | 1 | ✗ wrong part (4-1625885-3) · O 30.10. **Ordered** via 1528-2891-ND, in the cart as VEML7700 (STEMMA QT) in stock · N 30.10. | ✗ wrong part (4-1625885-3) · O 30.10. | – · no search hits · N 30.10. | no offer · O 30.10. | €5.45 · **not available** · [↗](https://www.berrybase.de/en/adafruit-veml7700-lux-sensor-i2c-light-sensor) · ✓ · S 30.10. | €6.95 · available · [↗](https://eckstein-shop.de/Adafruit-VEML7700-Lux-Sensor-I2C-Light-Sensor-STEMMA-QT-Qwiic-4162) · ✓ · S 30.10. | open | open |
| U13, U14 | Adafruit 904 (INA219) | 3 | €10.40 · 1 039 · [↗](https://www.digikey.de/de/products/result?keywords=1528-904-ND) · ✓ · O 30.10. | €10.61 · 448 · [↗](https://www.mouser.de/c/?q=485-904) · ✓ · O 30.10. | €13.40 · in stock · [↗](https://www.reichelt.de/de/de/shop/produkt/entwicklerboards_-_dc-stromssensor-235508) · ✓ · S 30.10. | no offer · O 30.10. | €10.70 · **not available** · [↗](https://www.berrybase.de/en/ina219-high-side-dc-voltage-sensor-breakout-26v-3.2a-max) · ✓ · S 30.10. | €12.01 · **not available** (N), shop: approx. 4 weeks · [↗](https://eckstein-shop.de/Adafruit-INA219-High-Side-DC-Current-Sensor-Breakout-26V-u00b132A-Max-904) · ✓ · S 30.10. | open | open |
| – | Adafruit 4965 (leak sensor) | 1 | €2.03 · 153 · [↗](https://www.digikey.de/de/products/result?keywords=1528-4965-ND) · ✓ · O 30.10. | €2.08 · 140 · [↗](https://www.mouser.de/c/?q=485-4965) · ✓ · O 30.10. | – · no search hits · N 30.10. | no offer · O 30.10. | – · no search hits · N 30.10. | – · no search hits · N 30.10. | open | open |
| U8 | **Adafruit 5188 (DS3231, STEMMA QT), E119** | 1 | $13.95 · [↗](https://www.digikey.de/de/products/result?keywords=1528-5188-ND) · in the cart as DS3231 in stock, ordered · N 30.10. Substitute would have been 3013: $17.50, 1 606 in stock (web search 30.10.) | open | open | open | open | open | open | open |
| – | DFRobot KIT0021 (DS18B20) | 2 | €7.84 · 166 · [↗](https://www.digikey.de/de/products/result?keywords=1738-1257-ND) · ✓ · O 30.10. | €8.01 · 158 · [↗](https://www.mouser.de/c/?q=426-KIT0021) · ✓ · O 30.10. | – · no search hits · N 30.10. | no offer · O 30.10. | – · no search hits · N 30.10. | €9.95 · **not available** (N), shop: approx. 4 weeks · [↗](https://eckstein-shop.de/DFRobot-Gravity-Waterproof-DS18B20-Temperature-Sensor-Kit) · ✓ · S 30.10. | open | open |
| – | DFRobot SEN0205 (level sensor) | 2 | €7.21 · 212 · [↗](https://www.digikey.de/de/products/result?keywords=1738-1193-ND) · ✓ · O 30.10. | €7.37 · 95 · [↗](https://www.mouser.de/c/?q=426-SEN0205) · ✓ · O 30.10. | – · no search hits · N 30.10. | no offer · O 30.10. | open | – · no search hits · N 30.10. | open | open |
| – | DFRobot DFR0523 (dosing pump) | 2 | €25.07 · 23 · [↗](https://www.digikey.de/de/products/result?keywords=DFR0523-ND) · ✓ · O 30.10. | €30.20 · 69 · [↗](https://www.mouser.de/c/?q=426-DFR0523) · ✓ · O 30.10. | – · no search hits · N 30.10. | no offer · O 30.10. | €23.50 · 6 · [↗](https://www.berrybase.de/en/gravity-digital-peristaltic-pump-liquid-system-5w-45ml-min-bpt-tube-5-6v) · ✓ · S 30.10. | €36.35 · 2 (N) · [↗](https://eckstein-shop.de/dfrobot-gravity-digital-peristaltic-pump-fluessigkeitspumpenmodul-dfr0523) · ⚠ above price range · S 30.10. | open | open |
| M1–M3 | D4184 module without optocoupler | 5 | open | open | ✗ wrong part (AOD4184A, bare MOSFET, SMD) · [↗](https://www.reichelt.de/de/de/shop/produkt/mosfet_n-ch_40v_50a_0_0058r_dpak-166479) · S 30.10. | open | – · no search hits · N 30.10. | – · no search hits · N 30.10. | open | open |

### Small parts: only DigiKey

Column DigiKey as above (unit price gross · stock · link · check result · source). Source is the Octopart export of 30.10. ([`octopart/export_2026-10-30_digikey_d3.csv`](octopart/export_2026-10-30_digikey_d3.csv)), for four rows the web search. In the user's cart (30.10.) all rows were in stock except the Murata piezo (replaced, E121). All rows for uploading into the DigiKey cart: [`octopart/digikey_cart.csv`](octopart/digikey_cart.csv), together with the power supply and the modules from the first table that are cheapest at DigiKey. Total according to the [order list](order_list.md) approx. €322 gross, shipping free (UPS, DDP, user's trial cart 30.10.).

| Ref. | Part | Chosen type | Quantity | DigiKey |
|---|---|---|---|---|
| Q1, Q9, Q11 | P-channel MOSFET | Vishay **SUP53P06-20-E3** | 4 | €5.31 · 3 964 · [↗](https://www.digikey.de/de/products/result?keywords=SUP53P06-20-E3-ND) · ✓ · O 30.10. (Mouser €4.61, €2.80 cheaper for 4 pieces, rule: one retailer) |
| U2 | Watchdog | Microchip **ATtiny85-20PU** | 2 | €1.74 · 17 951 · [↗](https://www.digikey.de/de/products/result?keywords=ATTINY85-20PU-ND) · ✓ · O 30.10. |
| U5 | I/O expander | Microchip **MCP23017-E/SP** | 2 | €1.76 · 7 690 · [↗](https://www.digikey.de/de/products/result?keywords=MCP23017-E/SP-ND) · ✓ · O 30.10. |
| U6, U7 | Level shifter | TI **SN74HCT245N** | 3 | €1.06 · 1 978 · [↗](https://www.digikey.de/de/products/result?keywords=296-1612-5-ND) · ✓ · O 30.10. |
| U3 | Regulator 3.3 V | Microchip **MCP1702-3302E/TO** | 2 | €0.68 · 3 411 · [↗](https://www.digikey.de/de/products/result?keywords=MCP1702-3302E/TO-ND) · ✓ · O 30.10. |
| Q2–Q5, Q7, Q8, Q10, Q12 | NPN (Q7 is a spare since E276) | **BC547B** | 20 | €0.09 · 23 059 · [↗](https://www.digikey.de/de/products/result?keywords=4878-BC547BCT-ND) · ✓ · O 30.10. |
| Q6 | PNP, spare since E276 | **BC557B** | 5 | €0.15 · 2 454 · [↗](https://www.digikey.de/de/products/result?keywords=4878-BC557BCT-ND) · ✓ · O 30.10. |
| D1 | Schottky, spare since E276 | **1N5819** | 5 | €0.33 · 8 587 · [↗](https://www.digikey.de/de/products/result?keywords=1801-1N5819CT-ND) · ✓ · O 30.10. |
| D2, D3 | Schottky | **BAT85** | 5 | €0.52 · 31 132 · [↗](https://www.digikey.de/de/products/result?keywords=BAT85S-TAPCT-ND) · ✓ · O 30.10. |
| D4 | Flyback diode | **1N4007** | 5 | €0.25 · 419 898 · [↗](https://www.digikey.de/de/products/result?keywords=1N4007-TPMSCT-ND) · ✓ · O 30.10. |
| X1 | Panel-mount socket, power supply | Kycon **KPJX-PM-4S** | 1 | €2.56 · 21 114 · [↗](https://www.digikey.de/de/products/result?keywords=2092-KPJX-PM-4S-ND) · ✓ · O 30.10. |
| X2 | Power input terminal | Phoenix Contact **1711725** (MKDS 3/2-5,08, 24 A) | 2 | €1.89 · 4 921 · [↗](https://www.digikey.de/de/products/result?keywords=277-1027-ND) · ✓ · O 30.10. |
| X4 | Box header 2 × 8, straight | Würth **61201621621** | 2 | €0.63 · 6 987 · [↗](https://www.digikey.de/de/products/result?keywords=732-2095-ND) · ✓ · O 30.10. |
| X15, X16 | DC barrel socket 5.5 × 2.1, panel mount | Switchcraft **721A** (plastic housing) | 2 | €5.28 · 2 309 · [↗](https://www.digikey.de/de/products/result?keywords=SC3508-ND) · ✓ · O 30.10. (2 instead of 3 pieces, no spare) |
| LS1 | Piezo | PUI Audio **AT-2440-TWT-R** (E121; the Murata PKM22EPPH4001-B0 was not in stock in the cart, Last Time Buy) | 2 | approx. €2.49 · 3 071 · [↗](https://www.digikey.de/de/products/result?keywords=668-1103-ND) · DigiKey product page 30.10. (€2.09 net), not in the Octopart export. Also at RS (276-857) |
| U2 | IC socket 8-pin, turned contacts | Mill-Max **110-43-308-41-001000** | 2 | €2.01 · 23 267 · [↗](https://www.digikey.de/de/products/result?keywords=ED90032-ND) · ✓ · O 30.10. |
| U6, U7 | IC socket 20-pin | Mill-Max **110-44-320-41-001000** (tin-plated) | 2 | approx. €1.60 · [↗](https://www.digikey.de/de/products/result?keywords=ED90052-ND) · web search DigiKey 30.10., check in the cart. Instead of 110-43-320 (€3.55 net) |
| U5 | IC socket 28-pin narrow | Mill-Max **110-43-328-41-001000** | 1 | €6.10 · 1 256 · [↗](https://www.digikey.de/de/products/result?keywords=ED90038-ND) · ✓ · O 30.10. (expensive, hence only 1 piece) |
| R67–R72 | 47 Ω, 1 W, metal film | YAGEO **FMP100JR-52-47R** (form factor as with 0.25 W) | 10 | €0.09 · 28 801 · [↗](https://www.digikey.de/de/products/result?keywords=47WCT-ND) · ✓ · O 30.10. |
| R29, R31 | 100 Ω, 1 W (R31 is a spare since E276) | YAGEO **FMP100JR-52-100R** | 5 | €0.15 · 76 581 · [↗](https://www.digikey.de/de/products/result?keywords=100WCT-ND) · ✓ · O 30.10. |
| C5, C8–C10, C16, C17 | 100 nF / 50 V, X7R, pitch 2.5 | TDK **FG18X7R1H104KNT06** | 10 | €0.14 · 31 020 · [↗](https://www.digikey.de/de/products/result?keywords=445-173265-1-ND) · web search DigiKey 30.10. Instead of KEMET C320C104K5R5TA (in the export €1.00 per piece) |
| C11–C13 | 10 nF / 50 V, X7R, pitch 2.54 | KEMET **C320C103K5R5TA** | 5 | €0.31 · 2 143 · [↗](https://www.digikey.de/de/products/result?keywords=399-9772-ND) · ✓ · O 30.10. |
| C6, C7 | 1 µF / 50 V, X7R | TDK **FG14X7R1H105KRT06** | 5 | €0.56 · 322 · [↗](https://www.digikey.de/de/products/result?keywords=445-173135-1-ND) · ✓ · O 30.10. |
| C4 | 3.3 µF / 50 V, X7R, pitch 5 | TDK **FG26X7R1H335KRT06** | 3 | €0.99 · 13 980 · [↗](https://www.digikey.de/de/products/result?keywords=445-173440-1-ND) · ✓ · O 30.10. |
| C3 | 220 nF / 100 V, film, pitch 5 | WIMA **MKS2D032201C00KSSD** | 3 | €0.73 · 8 460 · [↗](https://www.digikey.de/de/products/result?keywords=1928-MKS2D032201C00KSSD-ND) · ✓ · O 30.10. |
| C1, C14 | 1000 µF / 25 V, 105 °C, low-ESR, pitch 5 | Nichicon **UHE1E102MHD6** (12.5 × 20 mm) | 3 | €1.37 · 22 · [↗](https://www.digikey.de/de/products/result?keywords=493-1558-ND) · ✓ · O 30.10. Octopart names KYOCERA AVX as the manufacturer, but the DigiKey number belongs to the Nichicon part. Substitute Panasonic EEU-FR1E102L (€1.52) |
| C2 | 470 µF / 16 V, 105 °C | Nichicon **UHE1C471MPD** | 2 | €0.79 · 2 568 · [↗](https://www.digikey.de/de/products/result?keywords=493-1522-ND) · ✓ · O 30.10. |
| F1, F5 | Fuse 3.15 A time-delay | Littelfuse **02133.15MXP** | 4 | €1.56 · 2 912 · [↗](https://www.digikey.de/de/products/result?keywords=F3086-ND) · ✓ · O 30.10. |
| F4 | Fuse 4 A time-delay | Littelfuse **0213004.MXP** | 2 | €1.61 · 211 · [↗](https://www.digikey.de/de/products/result?keywords=F3594-ND) · ✓ · O 30.10. |
| F6 | Fuse 2 A time-delay | Littelfuse **0213002.MXP** | 2 | €1.56 · 3 799 · [↗](https://www.digikey.de/de/products/result?keywords=F3085-ND) · ✓ · O 30.10. |
| F6 | Fuse 1 A time-delay (after measurement) | Littelfuse **0213001.MXP** | 2 | €1.56 · 7 346 · [↗](https://www.digikey.de/de/products/result?keywords=F3084-ND) · ✓ · O 30.10. |
| F7 | Fuse 1 A fast-acting | Littelfuse **0217001.MXP** | 2 | €0.64 · 37 484 · [↗](https://www.digikey.de/de/products/result?keywords=F5929-ND) · ✓ · O 30.10. |
| F8 | Fuse 2.5 A fast-acting | Littelfuse **021702.5MXP** | 2 | [↗](https://www.digikey.de/de/products/result?keywords=F4639-ND) · not in the export, because the number in the parts list was wrong (02172.5MXP). Check stock in the cart, substitute 021702.5HXP (F2400-ND) |

Fuses: one each in the holder and one spare, at 3.15 A for two slots. Littelfuse 213 is time-delay, 217 fast-acting, both made of glass. The Mouser export ([`octopart/export_2026-10-30_mouser_d3.csv`](octopart/export_2026-10-30_mouser_d3.csv)) is only for comparison.

### Resistors

Only 47 Ω and 100 Ω with 1 W are ordered (table above). Which values are on hand and where from is in the [order list](order_list.md).

### Amazon or AZ-Delivery

What is ordered at Amazon and what to watch out for is in the [order list](order_list.md), section 2. Prices there estimated, check in the cart.

## Open items

- ~~**Pass 3, part 2 (30.10.):** Octopart export DigiKey checked. Replaced were parts that were too expensive (100 nF, socket 20-pin), a wrong number (2.5 A fast-acting) and some quantities. Checked in the user's cart (30.10.): 4162, 2.5 A fuse and socket 20-pin in stock, the Murata piezo not (replaced, E121). After uploading, F3086-ND was missing, the user added it by hand.~~ Done with the order ([order list](order_list.md)).
- **MKDS 3/2-5,08:** Octopart did not find the terminal because the search was by name. The order number is **1711725** (24 A). Caution, 1715721 is the MKDS 1,5/2-5,08 with only 17.5 A.
- ~~**Piezo:** The Murata PKM22EPPH4001-B0 (“Last Time Buy” until 31.03.2027) was not in stock in the DigiKey cart on 30.10., although the DigiKey list showed 5 566 pieces before. Same Sky CPT-2207-84T and Soberton PT-2207 were not available at the retailers of this order either. Ordered is the PUI Audio AT-2440-TWT-R, 2 pieces (E121).~~ Done (E121).
- ~~**DC barrel sockets X15, X16 (Switchcraft 721A):** Housing of plastic, but threaded sleeve and nut of metal. According to Switchcraft there are insulating washers of their own for insulated mounting, so the sleeve is probably connected to the negative contact. Harmless in a plastic enclosure, in a metal enclosure only with insulating washers (switched ground, E80). The enclosure material is still open.~~ Open question, is in [open_questions](../../project/open_questions.md) (“Enclosure material and DC barrel sockets X15, X16”).
- ~~**Encoder E33, source for private customers: RS Components (de.rs-online.com).** RS has recently been delivering to private customers too, only by guest order and credit card, with terms and conditions of its own for consumers (S 30.10., help page “Privatkunden”). RS carries the M45T as a single piece under **RS no. 241-2353** (241-2352 is the box of 10). **Ordered (30.10.) was the E33-VT6C2-M45T, RS 241-2358, €36.79 net, available 04.11.** (E120, 32 instead of 16 detents), together with fuse holders (893-0586) and covers (893-0596), shipping €14.95 net. Caution: RS describes the shaft as “6 mm, slotted”, Farnell and [encoder](../display_and_controls/encoder.md) as 4.5 mm square with threaded hole (type 45). Before ordering, check the manufacturer part number **E33-VT652-M45T** on the product page, not the shaft description. Farnell delivers only to businesses (€33.90 net, 30.10.). At the hobby shops (Reichelt, Berrybase, Eckstein, RobotShop EU, Botland) the web search on 30.10. gave no hit, in the shop itself this is not checked yet. don-audio.com (private customers) carries the E33-VT652-**M03T** (different shaft, see [encoder](../display_and_controls/encoder.md)), the M45T was not found there.~~ Done: ordered at RS ([order list](order_list.md), E120).
- ~~**Adafruit 4162:** Octopart matches the number to a wrong part. Ordered via DigiKey 1528-2891-ND, confirmed in the cart as VEML7700 (STEMMA QT) (N 30.10.).~~ Done with the order.
- **Conrad:** Does the Octopart price (net × 1.19) also apply to private customers? In the first pass **not checkable**: conrad.de blocks the automatic retrieval (bot detection, 30.10.). Do the comparison on MCP23017-E/SP (Conrad 651440, Octopart €3.61 net = €4.30 gross) once by hand in the browser. Until then the Conrad cells apply only with this reservation.
- **Berrybase, wrong ESP32 hit:** The search for the DevKitC at Berrybase also leads to a page with the **N32R16V** (32 MB flash, 16 MB octal PSRAM, 1.8 V flash, article number contradictory “ESP32S3N8R16”, €28.90, available). Do not order, wrong board (E108, E118).
- **Reichelt, wrong D4184 hit:** Reichelt carries only the bare MOSFET **AOD4184A** (DPAK, SMD, €0.43), not the module. No SMD wanted, so for M1–M3 still Amazon or AZ-Delivery.
- **Eckstein, wrong RTC:** At Eckstein, the search for an RTC with DS3231 or DS3232 leads to DFRobot **DFR0151 (DS1307)**. Not meant, chosen is the Adafruit 5188 (E119).
- **Eckstein “in Ihrem Lieferland nicht verfügbar”:** In the automatic retrieval all Eckstein pages show this notice, probably because no delivery country is chosen. What counts is the stock that the user has seen in the shop (N).
- **Reichelt GST220A12-R7B:** Manufacturer part number confirmed on the page, output “DIN 4-Pin”. Power cord (IEC C13) **not** included, ~~if none is on hand, order it along at the retailer of the power supply (at Reichelt e.g. NKSK 200 SW).~~ Ordered at Amazon ([order list](order_list.md)).
- ~~**Still open after pass 2:** Berrybase SEN0205, all cells at RobotShop EU and Botland. No longer needed since the order. Reichelt for ICs and small parts is dropped (rule from pass 3 on).~~ Dropped since the order.
- **No offer at any of the three distributors (pass 1):** Pololu D36V50F5, D36V50F6, U3V50F24 and the RTC planned at that time. Piezo and MKDS 3/2-5,08 see above.

## How the matrix is filled

- **DigiKey, Mouser, Conrad:** one Octopart export each, in which **only this one retailer** is allowed in the BOM tool (done 30.10.2026). Exports in [`octopart/`](octopart/), check them before entering with `python3 hardware_design/procurement/octopart/check_exports.py <Export>`. New parts first need a row in `type_checks.csv`. Upload [`parts_list.csv`](octopart/parts_list.csv) again before the next export: A BOM saved at Octopart before C5c (07.11.2026) still has the German columns “Menge” and “Hersteller-Teilenummer”, which `check_exports.py` no longer reads.
- **Right version in the shop:** On every shop page, read the columns “Risk of confusion” and “Price min/max” from `type_checks.csv` against it. Where the shop shows the manufacturer part number or EAN, it must match.
- **Berrybase, Eckstein, RobotShop EU, Botland:** only for the first table (modules) now, by Claude in passes, every cell via the opened shop page. Commit after every pass.
- **Small parts (from pass 3 on):** only DigiKey via the Octopart export. If a part fails, first the alternative in the parts list, then a retailer that is ordered from anyway.
- Mind the exact type: board N16R8 without “V” (E118), KPJX-PM-4S (no “-S”), 74**HCT**245, MKDS 3 = 1711725 (not 1715721), RTC 5188 (not 5189), encoder E33-VT6C2 (E120).
