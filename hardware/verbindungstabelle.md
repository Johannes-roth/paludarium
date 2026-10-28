# Verbindungstabelle

*Stand: 28. Oktober 2026. Neu angelegt: Schritt 1 des Technik-Reviews ([15](../docs/konzept/15_review.md)), mit den Schaltplan-Werten aus E86–E98 ([07](../docs/konzept/07_entscheidungen.md)).*

Hier steht **jede Leitung des Geräts** im Zielbild: woher, wohin, was sie führt, auf welche Masse sie sich bezieht und wie sie aufgebaut wird. Auch Leitungen, die erst in einer späteren Stufe gebraucht werden, stehen schon drin. So sind Pins, Sicherungsplätze und Leitungen reserviert, und später muss nichts umverdrahtet werden ([18](../docs/konzept/18_projektplan.md)). Die Tabelle ist die Vorstufe zum Schaltplan in KiCad und die Grundlage für die Bestellliste.

**Diese Datei ist der einzige Ort für Pinzuordnung und Bauteilwerte.** Das Konzept erklärt das Warum ([02](../docs/konzept/02_hardware.md), [14](../docs/konzept/14_watchdog_hauptschalter.md)) und verlinkt hierher. Offene Prüfpunkte am Prototyp stehen in [08](../docs/konzept/08_offene_fragen_und_ideen.md).

## Lesehilfe

| Spalte | Bedeutung |
|---|---|
| Nr. | Kennung der Leitung, z. B. A03. Der Buchstabe ist die Baugruppe |
| Von, Nach | Bauteil und Anschluss. Kennzeichen wie R3 oder Q1 stehen in der Bauteilliste unter jeder Baugruppe |
| Signal / Strom | Was die Leitung führt, bei Lasten der höchste Dauerstrom |
| Spannung | Höchste Spannung, die im Betrieb anliegt |
| Bezug | Auf welche Masse sich die Spannung bezieht. Fast überall GND. Bei Lasten hinter einem D4184 ist der Minuspol **geschaltet** (siehe Netze) |
| Ausführung | Stiftleiste (Signale, unter ca. 3 A), Schraubklemme 5,08 mm (Leistung), Draht (verlötet) oder Steckverbinder (E49). „Breadboard“ steht nur dort, wo der erste Aufbau anders aussieht als die Platine |
| Prio | Hardware-Priorität aus [18](../docs/konzept/18_projektplan.md), in der die Leitung gebraucht wird (1–6). „Option“: vorbereitet, nur bei Bedarf bestückt. „Reserve“: frei gehalten |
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
| `+5V` | 5-V-Kreis, immer an | U1 (D36V50F5) | F1 |
| `+3V3` | 3,3 V für ESP32, MCP23017 und Sensoren | Regler auf dem DevKitC | F1 |
| `+3V3_WD` | 3,3 V nur für den Watchdog (E74) | U3 (MCP1702) | F1 |
| `+6V_P` | 6 V für die beiden Dosierpumpen | U12 (D36V50F6) | F5 |
| `+24V_NEB` | 24 V für den Nebler | U11 (U3V50F24) | F4 |
| `GND` | gemeinsame Masse. **Über das Netzteil mit dem Schutzleiter verbunden**, das ganze Gerät ist damit geerdet ([02](../docs/konzept/02_hardware.md)) | X2 Minus | – |
| `CO2−`, `NEB_GND`, `HEIZ−`, `PELT−`, `UWP−` | **geschaltete Minuspole** hinter einem D4184 (CO2-Ventil, Boost samt Nebler, Heizer, Peltier in Stufe 3, Umwälzpumpe). Im ausgeschalteten Zustand liegen sie bei ca. +12 V bzw. +5 V gegenüber GND | OUT− des D4184 | – |

**Regel für geschaltete Minuspole:** Sie dürfen nirgends GND berühren, auch nicht über ein Metallgehäuse, eine Buchse, eine Befestigungsschraube oder den Schirm eines Kabels. Sonst ist der D4184 überbrückt, und die Last läuft immer ([02](../docs/konzept/02_hardware.md)). Deshalb Einbaubuchsen aus Kunststoff.

**Masse als Stern (E86):** Die Minusklemme von X2 ist der Sternpunkt. Die Leistungsmasse (Lastzweige, D4184, Wandler) und die Signalmasse (ESP32, MCP23017, Sensoren über den 5-V-Buck) laufen getrennt zu diesem Punkt. So fließt der Strom des Peltier nicht durch die Masseleitung der Sensoren.

---

## A · Versorgung und Absicherung

Vom Netzteil bis zu den Sicherungen. Alles vor den Zweigsicherungen F2–F6 ist für 20 A ausgelegt (E49). Reihenfolge und Werte der Sicherungen: „Absicherung“ in [02](../docs/konzept/02_hardware.md) (E48).

**Leistungspfade als Draht (E86):** Die Kupferbahnen der EPLZON-Platinen sind für Signale gedacht, eine Belastbarkeit ist nicht angegeben. Jede Verbindung über ca. 1 A läuft deshalb als Draht im Querschnitt der Leitung, direkt von Lötpunkt zu Lötpunkt verlötet (an Klemme, Sicherungshalter, Hauptschalter), nicht über die Bahnen.

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| A01 | Netzteil GST220A12-R7B | X1 Einbaubuchse KPJX-PM-4S | 12 V, bis 15 A (Fehlerfall 20 A) | 12 V (11,4–12,6 V) | GND | Power-DIN-Stecker, verriegelt (E81) | 1 | Pin 1 und 4 Plus, Pin 2 und 3 Minus. Minus = Schutzleiter |
| A02 | X1 Pin 1 + 4 | X2 Plus | `+12V_IN`, 20 A | 12 V | GND | Draht 2,5 mm² (W1), an X1 gelötet, an X2 geschraubt | 1 | Beide Plus-Kontakte von X1 an der Buchse verbinden, dann eine Ader |
| A03 | X1 Pin 2 + 3 | X2 Minus (Sternpunkt) | `GND`, 20 A | – | – | Draht 2,5 mm² (W1) | 1 | wie A02 |
| A04 | X2 Plus | C1 Plus | Puffer | 12 V | GND | Beinchen direkt an X2 | 2 | Puffer-Elko **vor** dem Hauptschalter (E48, E87). Fängt den Ladestrom der Kondensatoren hinter Q1 ab. Für den Display-Test (Prio 1) nicht nötig |
| A05 | X2 Plus | F1 Eingang | `+12V_IN`, bis 1,5 A | 12 V | GND | Draht 2,5 mm², kurz | 1 | Liegt **vor** F1 und ist damit nicht abgesichert: Querschnitt für 20 A (E49) |
| A06 | F1 Ausgang | U1 VIN | `+12V_F1`, bis 1,5 A | 12 V | GND | Draht 0,75 mm² auf Stiftleiste des Pololu | 1 | D36V50F5: Header-Pin 3 A, Strom 12-V-seitig höchstens ca. 1,5 A |
| A07 | U1 GND | X2 Minus | Signalmasse | – | – | Draht 0,75 mm² | 1 | eigene Ader zum Sternpunkt |
| A08 | U1 VOUT (beide Pins) | `+5V`-Verteilung, C2 | 5 V, bis 3,2 A | 5 V | GND | Draht 0,75 mm², beide VOUT-Pins benutzen (je 3 A) | 1 | EN offen lassen: intern 100 kΩ nach VIN, Wandler immer an. PG unbenutzt |
| A09 | `+5V`-Verteilung | ESP32 Pin J1-21 (5V) | 5 V, bis 0,45 A | 5 V | GND | Stiftleiste (Buchsenleiste für das DevKitC) | 1 | Das DevKitC hat Schottky-Dioden zwischen USB und 5V: USB-Kabel darf bei laufendem Gerät stecken |
| A10 | ESP32 Pin J1-1, J1-2 (3V3) | `+3V3`-Verteilung | 3,3 V, Zusatzlast ca. 0,1 A | 3,3 V | GND | Stiftleiste | 1 | Regler auf dem DevKitC (SGM2212). Versorgt MCP23017, RTC, Lichtsensor, EZO-EC, DS18B20, Leckagesensor, Pull-ups |
| A11 | X2 Plus | Q1 Source (Pin 3) | `+12V_IN`, bis 11,2 A (20 A Fehler) | 12 V | GND | Draht 2,5 mm², ans Beinchen gelötet | 2 | Hauptschalter siehe Baugruppe B |
| A12 | Q1 Drain (Pin 2, Metallfahne) | Verteilung zu F2–F6 | `+12V_SW`, bis 11,2 A (20 A Fehler) | 12 V | GND | Draht 2,5 mm², ein Strang an allen fünf Haltern entlang | 2 | Die Fahne liegt an `+12V_SW` und darf nichts berühren (E77) |
| A13 | `+12V_SW` | F2 Eingang | Peltier und Lüfter | 12 V | GND | Draht 2,5 mm² | 6 | Halter mit Prio 2 einlöten, Sicherung 10 A T (UL, Keramik) erst mit dem Peltier (Stufe 3) |
| A14 | `+12V_SW` | F3 Eingang | Heizer | 12 V | GND | Draht 2,5 mm² | 6 | Halter Prio 2, Sicherung 5 A T mit Stufe 2 |
| A15 | `+12V_SW` | F4 Eingang | Nebler | 12 V | GND | Draht 2,5 mm² | 3 | Halter Prio 2, Sicherung 4 A T |
| A16 | `+12V_SW` | F5 Eingang | Pumpen-Buck | 12 V | GND | Draht 2,5 mm² | 4 | Halter Prio 2, Sicherung 3,15 A T |
| A17 | `+12V_SW` | F6 Eingang | CO2-Ventil | 12 V | GND | Draht 2,5 mm² | 2 | Sicherung 2 A T |
| A18 | X2 Minus | Leistungsmasse (Strang an den Lastanschlüssen entlang) | `GND`, bis 11,2 A | – | – | Draht 2,5 mm² | 2 | Rückleiter aller Lastzweige. Getrennt von der Signalmasse A07 bis zum Sternpunkt |
| A19 | `+5V`-Verteilung | C2 | Puffer 5-V-Kreis | 5 V | GND | Beinchen | 1 | gegen Einbrüche durch Matrix, WLAN und Umwälzpumpe |

Die Ausgänge der Sicherungen F2–F6 und die Lasten dahinter stehen in Baugruppe G.

**Für den ersten Display-Test (Prio 1)** reicht statt Netzteil und Buck auch ein Labornetzteil oder ein 5-V-Netzteil mit mindestens 3 A direkt an `+5V`. Das DevKitC hängt dann zusätzlich am USB-Anschluss, das ist wegen seiner Dioden erlaubt (A09).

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
| – | Sicherungshalter (6×) | 5 × 20 Printmontage RM 15 mm, 10 A, mit Haube | THT | 1 (F1), 2 (F2–F6) | E49. Alle sechs Plätze mit Prio 2 einlöten |
| U1 | Buck 12 → 5 V | Pololu D36V50F5 (5,5 A) | Modul, Stiftleiste | 1 | |
| C2 | Elko 5-V-Kreis | 470 µF / 16 V, 105 °C | radial | 1 | E86 |
| – | Litze | 1,5 mm² und 0,75 mm² | – | 1 | |

---

## B · Hauptschalter und Watchdog

Aufbau und Begründung in [14](../docs/konzept/14_watchdog_hauptschalter.md). Hier die Leitungen und Werte (E87, E88).

**So arbeitet die Schaltung:** R1 hält das Gate von Q1 auf Source-Potenzial, Q1 ist aus. Nur wenn Q2 (ESP32) **und** Q3 (Watchdog) leiten, zieht die Kette das Gate über R2 nach unten. R1 und R2 teilen die 12 V: Am Gate liegen dann ca. −9,8 V gegenüber Source (erlaubt −16 V, E77), Q1 ist voll an.

**Sanftes Einschalten (E87):** C3 zwischen Gate und Drain bremst den Anstieg der Ausgangsspannung auf ca. 16 V pro Millisekunde, die Kondensatoren hinter Q1 laden sich also in knapp 1 ms statt in Mikrosekunden. C4 zwischen Gate und Source sorgt dafür, dass Q1 beim Einstecken des Netzteils nicht kurz einschaltet (ohne C4 würde C3 das Gate beim Spannungssprung mitziehen). Folge von C4: Q1 schaltet ca. 3 ms nach der Freigabe ein und ca. 45 ms nach dem Wegnehmen der Freigabe aus. Beides ist für den Zweck egal. Beim Ausschalten durchläuft Q1 ca. 8 ms lang den Übergang zwischen an und aus, die Wärme dabei ist gering (unter 0,2 J bei 11 A). Der Puffer-Elko C1 vor Q1 (A04) liefert den Ladestrom, das Netzteil sieht ihn kaum.

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| B01 | Q1 Gate (Pin 1) | Q1 Source über R1 (10 kΩ) | Pull-up, aus ohne Signal | 12 V | `+12V_IN` | verlötet | 2 | Sicherer Zustand: aus (E43) |
| B02 | Q1 Gate | Q1 Source über C4 (3,3 µF) | hält das Gate beim Einstecken | 12 V | `+12V_IN` | verlötet, kurz an Q1 | 2 | Keramik X7R, 50 V |
| B03 | Q1 Gate | Q1 Drain über C3 (220 nF) | sanfte Einschaltflanke | 12 V | GND | verlötet, kurz an Q1 | 2 | Folie, 100 V |
| B04 | Q1 Gate | R2 (2,2 kΩ) → Q2 Kollektor | Gate-Strom, ca. 1 mA | 12 V | GND | verlötet | 2 | |
| B05 | Q2 Emitter | Q3 Kollektor | Reihenschaltung = UND | < 1 V | GND | verlötet | 2 | Q2 oben (ESP32), Q3 unten (Watchdog) |
| B06 | Q3 Emitter | GND (Signalmasse) | | – | – | verlötet | 2 | |
| B07 | ESP32 GPIO15 | Q2 Basis über R3 (10 kΩ) | Freigabe ESP32, High = an | 3,3 V | GND | Stiftleiste | 2 | R4 (100 kΩ) Basis → GND. GPIO15 hat beim Start keinen Pull-up und keinen Puls (E89) |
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

### Bauteile B

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| Q1 | Hauptschalter | Infineon IPP120P04P4L-03 | TO-220 | 2 | E77. Pin 1 Gate, 2 Drain (Fahne), 3 Source |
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
| – | IC-Sockel | 8-polig | DIP | 2 | |
| U3 | Regler Watchdog | MCP1702-3302E/TO | TO-92 | 2 | E74. Pin 1 GND, 2 VIN, 3 VOUT |
| C5 | Abblockkondensator | 100 nF / 50 V, Keramik | radial | 2 | |
| C6, C7 | Regler-Kondensatoren | 1 µF / 50 V, Keramik X7R | radial | 2 | laut Datenblatt mindestens 1 µF am Ausgang |
| X3 | ISP-Steckleiste | Stiftleiste 2 × 3, 2,54 mm | THT | Option | E85 |

---

## C · ESP32 und MCP23017

### Regeln für die Pinwahl (E89)

Aus dem Datenblatt des ESP32-S3 (Tabelle 2-1: Zustand der Pins beim Reset, Tabelle 2-2: kurze Pulse beim Einschalten) und dem Schaltplan des DevKitC-1 v1.1:

- **Nicht nutzbar:** GPIO19/20 (USB zum Programmieren), **GPIO38** (RGB-LED auf dem Board, bei v1.0 des Boards ist es GPIO48) und **GPIO44** (Empfangsleitung von UART0, wird vom USB-UART-Wandler auf dem Board aktiv getrieben). Damit bleiben **32 Pins**, nicht 34 wie bisher in der Pin-Bilanz gerechnet.
- **Strapping-Pins** GPIO0, 3, 45, 46, dazu **GPIO43** (gibt beim Booten Text aus) und **GPIO18** (kurzer High-Puls beim Einschalten): nur für die Farbdaten der Matrix. Die gehen in hochohmige Eingänge der 74HCT245 und ziehen nichts. Solange OE die Matrix dunkel hält, ist ihr Zucken unsichtbar.
- **Lasten, Hauptschalter, Lebenszeichen:** nur Pins ohne Pull-up beim Reset und ohne High-Puls. GPIO1–14 und 17 haben beim Einschalten einen Low-Puls von ca. 60 µs. Das ist für eine Last mit Pull-down harmlos, Low heißt ohnehin aus.
- **GPIO39** hat nach dem Reset einen schwachen Pull-up. Er bekommt deshalb einen Eingang, der ohnehin einen Pull-up hat (Lüfter-Tacho).
- **Eingänge mit Pull-up** nie an GPIO0, 45, 46: Ein hängender Bus oder ein gedrückter Taster könnte den Bootmodus verstellen.

Der ESP32 wird **nur über die USB-Buchse „USB“** (GPIO19/20, natives USB) programmiert und ausgelesen, nicht über die Buchse „UART“: GPIO43 ist von der Matrix belegt.

### ESP32-S3-DevKitC-1, Pinbelegung

**Prüfen beim Auspacken:** Revision des Boards. Bei v1.0 sitzt die RGB-LED an GPIO48: Dann tauschen GPIO38 und GPIO48 die Rollen (Matrix D an GPIO38, GPIO48 bleibt frei).

| Pin | Name | Belegung | Nr. | Prio |
|---|---|---|---|---|
| J1-1, J1-2 | 3V3 | `+3V3`-Verteilung | A10 | 1 |
| J1-3 | RST (EN) | Reset vom Watchdog (Q4), MCP23017 RESET | B13, C06 | 2 |
| J1-4 | GPIO4 | ATO-Pumpe, Schalter (Q10) | G21 | 4 |
| J1-5 | GPIO5 | Dünger-Pumpe, Schalter (Q12) | G27 | 4 |
| J1-6 | GPIO6 | ATO-Pumpe, Servo-Signal | G23 | 4 |
| J1-7 | GPIO7 | Dünger-Pumpe, Servo-Signal | G29 | 4 |
| J1-8 | GPIO15 | Hauptschalter-Freigabe (Q2) | B07 | 2 |
| J1-9 | GPIO16 | Lebenszeichen an den Watchdog | B10 | 2 |
| J1-10 | GPIO17 | Piezo (Q5) | E08 | 2 |
| J1-11 | GPIO18 | Matrix B2 | D06 | 1 |
| J1-12 | GPIO8 | I²C SDA | C02 | 2 |
| J1-13 | GPIO3 | Matrix R2 | D04 | 1 |
| J1-14 | GPIO46 | Matrix G2 | D05 | 1 |
| J1-15 | GPIO9 | I²C SCL | C03 | 2 |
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
| J3-5 | GPIO2 | MCP23017 INTA | C05 | 2 |
| J3-6 | GPIO42 | Matrix CLK | D12 | 1 |
| J3-7 | GPIO41 | Matrix LAT | D13 | 1 |
| J3-8 | GPIO40 | Matrix OE | D14 | 1 |
| J3-9 | GPIO39 | Lüfter Tacho | G42 | 6 |
| J3-10 | GPIO38 | **RGB-LED des Boards**, nicht belegt | – | – |
| J3-11 | GPIO37 | Matrix A | D07 | 1 |
| J3-12 | GPIO36 | Matrix B | D08 | 1 |
| J3-13 | GPIO35 | Matrix C | D09 | 1 |
| J3-14 | GPIO0 | Matrix G1 | D02 | 1 |
| J3-15 | GPIO45 | Matrix B1 | D03 | 1 |
| J3-16 | GPIO48 | Matrix D | D10 | 1 |
| J3-17 | GPIO47 | Matrix E | D11 | 1 |
| J3-18 | GPIO21 | Heizer-Gate (M4) | G33 | 6 |
| J3-19 | GPIO20 | USB D+ | – | – |
| J3-20 | GPIO19 | USB D− | – | – |
| J3-21, J3-22 | G | GND | – | 1 |

**Bilanz:** 32 von 32 nutzbaren Pins belegt, davon 14 für die Matrix. **Reserve:** Braucht der Zeilentreiber RT5960 nach dem Matrix-Test nur drei der fünf Adressleitungen ([13](../docs/konzept/13_led_matrix.md)), werden zwei Pins frei. Die Adressleitungen liegen alle auf gleichwertigen Pins (GPIO35–37, 47, 48), sie lassen sich nach dem Test so ordnen, dass **GPIO47 und GPIO48** frei werden: beide ohne Puls beim Start, also für Lasten geeignet (erster Kandidat: zweites Heizer-Gate, E97). Weitere Reserve: Die Leitung MCP23017 INTA (GPIO2) ist eine Bequemlichkeit, der ESP32 kann den Expander auch abfragen. Reicht das nicht, kommt ein zweiter MCP23017 an denselben Bus (Adresse 0x21).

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
| 27 | GPA6 | – | frei | – | – | Reserve |
| 28 | GPA7 | nur Ausgang | Piezo 12-V-Stufe (Q7) | R35 → 5-V-Stufe | E11 | Option |
| 1 | GPB0 | Eingang | Füllstand 1 (Arbeitsniveau), High = nass | Pull-up → „nass“ | F10 | 4 |
| 2 | GPB1 | Eingang | Füllstand 2 (Überfüllschutz), High = nass | Pull-up → „nass“ | F11 | 4 |
| 3 | GPB2 | Eingang | Leckagesensor, High = nass | interner Pull-up → „nass“ | F12 | 4 |
| 4 | GPB3 | Eingang | Watchdog-Rückmeldung, High = gibt frei | R8 → „gesperrt“ | B09 | 2 |
| 5 | GPB4 | Eingang | Reserve Taste 1 (E59) | – | – | Reserve |
| 6 | GPB5 | Eingang | Reserve Taste 2 | – | – | Reserve |
| 7 | GPB6 | – | frei | – | – | Reserve |
| 8 | GPB7 | nur Ausgang | Sperre aufheben → ATtiny PB0 | R15 → nichts | B11 | 2 |

**Bilanz:** 12 von 16 belegt (mit der Piezo-Option 13), 2 frei, 2 für Tasten reserviert.

### Leitungen C

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| C01 | `+3V3` | U5 VDD (Pin 9) | Versorgung MCP23017 | 3,3 V | GND | verlötet | 2 | E83. C8 (100 nF) direkt an Pin 9/10. VSS (Pin 10) an GND |
| C02 | ESP32 GPIO8 | I²C SDA: U5 Pin 13, RTC, Lichtsensor, EZO-EC | Daten, 100 kHz | 3,3 V | GND | Stiftleiste, verlötet | 2 | R18 (4,7 kΩ) → `+3V3` |
| C03 | ESP32 GPIO9 | I²C SCL: U5 Pin 12, RTC, Lichtsensor, EZO-EC | Takt, 100 kHz | 3,3 V | GND | Stiftleiste, verlötet | 2 | R19 (4,7 kΩ) → `+3V3`. Zusammen mit den Pull-ups der Module ca. 1,5–2,5 kΩ, unter 3 mA: in Ordnung |
| C04 | U5 A0, A1, A2 (Pins 15–17) | GND | Adresse 0x20 | – | – | verlötet | 2 | Adressen am Bus: MCP23017 0x20, VEML7700 0x10, EZO-EC 0x64, DS3232 0x68 |
| C05 | U5 INTA (Pin 20) | ESP32 GPIO2 | Interrupt, Low = Änderung | 3,3 V | GND | Stiftleiste | 2 | In der Firmware Open-Drain und MIRROR setzen (beide Ports auf INTA). R17 (10 kΩ) → `+3V3`. INTB (Pin 19) offen |
| C06 | U5 RESET (Pin 18) | ESP32 EN (J1-3) | Reset gemeinsam mit dem ESP32 | 3,3 V | GND | verlötet | 2 | Setzt den MCP zurück, wenn EN Low ist (Einschalten, Watchdog). **Ein Software-Neustart des ESP32 setzt ihn nicht zurück**, siehe „Folgen für die Firmware“ |

### Bauteile C

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| U4 | Controller | Espressif ESP32-S3-DevKitC-1-N8R2 | Modul | 1 | E41. Revision prüfen (GPIO38/48) |
| – | Buchsenleiste | 1 × 22, 2,54 mm (2×) | THT | 1 | ESP32 gesteckt, tauschbar |
| U5 | I/O-Erweiterung | MCP23017-E/SP | DIP-28 (schmal, 7,62 mm) im Sockel | 2 | E83 |
| – | IC-Sockel | 28-polig, schmal | DIP | 2 | |
| C8 | Abblockkondensator | 100 nF / 50 V, Keramik | radial | 2 | |
| R17 | Pull-up INTA | 10 kΩ | 0,25 W | 2 | |
| R18, R19 | I²C-Pull-ups | 4,7 kΩ | 0,25 W | 2 | |

---

## D · Matrix

HUB75 über zwei Pegelwandler 74HCT245 (E38, [13](../docs/konzept/13_led_matrix.md)): Sie erkennen die 3,3 V des ESP32 sicher als High und geben 5 V aus. Beide arbeiten fest in eine Richtung (A → B) und sind immer freigegeben. **Die Matrix ist noch nicht getestet:** Eingeplant sind alle fünf Adressleitungen A–E. Bedeutung von A–E auf diesem Panel (vermutlich DIN, LCK, BK des Zeilentreibers) klärt die Prüfliste in [13](../docs/konzept/13_led_matrix.md).

**Sicherer Zustand (E90):** R20 zieht OE vor dem Pegelwandler auf High. Solange der ESP32 nicht aktiv treibt (Start, Absturz, Reset), bleibt die Matrix dunkel, und keine Zeile kann mit voller Last stehen bleiben ([13](../docs/konzept/13_led_matrix.md)). Deshalb liegt OE auf einem normalen Pin (GPIO40) und nicht auf einem Strapping-Pin: GPIO45/46 brauchen beim Start Low und vertragen keinen Pull-up.

**HUB75-Pin 8 prüfen (E90):** Auf manchen Panels ist Pin 8 nicht E, sondern GND. Dann würde der Pegelwandler gegen Masse treiben. Deshalb geht E über den Jumper JP1, der erst gesteckt wird, wenn Pin 8 am Panel mit dem Durchgangsprüfer gegen GND gemessen ist ([13](../docs/konzept/13_led_matrix.md)).

**Ausführung (E90):** Auf dem Breadboard der **Adafruit IDC Breakout Helper 2x8** (Produkt 2104): Die Buchse sitzt über der Mittelrille, das Flachbandkabel wird oben aufgesteckt. Auf der Platine ein **Wannenstecker 2 × 8** (gerade, 2,54 mm, z. B. WSL 16G). Die Nase des Wannensteckers sorgt dafür, dass das Kabel nur richtig herum passt. Flachbandkabel 16-polig mit zwei Pfostenbuchsen, Pin 1 am Panel ist mit „MARK“ markiert. Kabel möglichst kurz halten (unter ca. 50 cm).

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| D01 | ESP32 GPIO43 | U6 A1 (Pin 2) → B1 (Pin 18) → HUB75 Pin 1 | R1 (Rot, obere Hälfte) | 3,3 V → 5 V | GND | Stiftleiste, verlötet, Flachbandkabel | 1 | UART0-TX: zuckt beim Booten, harmlos bei OE aus |
| D02 | ESP32 GPIO0 | U6 A2 (3) → B2 (17) → HUB75 Pin 2 | G1 | 3,3 V → 5 V | GND | wie D01 | 1 | Strapping-Pin, Boot-Taster des Boards. Kein Pull-down an dieser Leitung |
| D03 | ESP32 GPIO45 | U6 A3 (4) → B3 (16) → HUB75 Pin 3 | B1 | 3,3 V → 5 V | GND | wie D01 | 1 | Strapping-Pin, muss beim Start Low sein: **kein Pull-up** |
| D04 | ESP32 GPIO3 | U6 A4 (5) → B4 (15) → HUB75 Pin 5 | R2 (untere Hälfte) | 3,3 V → 5 V | GND | wie D01 | 1 | Strapping-Pin |
| D05 | ESP32 GPIO46 | U6 A5 (6) → B5 (14) → HUB75 Pin 6 | G2 | 3,3 V → 5 V | GND | wie D01 | 1 | Strapping-Pin, kein Pull-up |
| D06 | ESP32 GPIO18 | U6 A6 (7) → B6 (13) → HUB75 Pin 7 | B2 | 3,3 V → 5 V | GND | wie D01 | 1 | High-Puls beim Einschalten, hier harmlos |
| D07 | ESP32 GPIO37 | U7 A1 (2) → B1 (18) → HUB75 Pin 9 | A | 3,3 V → 5 V | GND | wie D01 | 1 | |
| D08 | ESP32 GPIO36 | U7 A2 (3) → B2 (17) → HUB75 Pin 10 | B | 3,3 V → 5 V | GND | wie D01 | 1 | |
| D09 | ESP32 GPIO35 | U7 A3 (4) → B3 (16) → HUB75 Pin 11 | C | 3,3 V → 5 V | GND | wie D01 | 1 | Frei, weil das Modul N8R2 Quad-PSRAM hat (E41) |
| D10 | ESP32 GPIO48 | U7 A4 (5) → B4 (15) → HUB75 Pin 12 | D | 3,3 V → 5 V | GND | wie D01 | 1 | Wird nach dem Test vielleicht Reserve |
| D11 | ESP32 GPIO47 | U7 A5 (6) → B5 (14) → JP1 → HUB75 Pin 8 | E | 3,3 V → 5 V | GND | wie D01, JP1: Stiftleiste 1 × 2 mit Jumper | 1 | JP1 erst nach Messung stecken. Wird nach dem Test vielleicht Reserve |
| D12 | ESP32 GPIO42 | U6 A7 (8) → B7 (12) → HUB75 Pin 13 | CLK (Takt) | 3,3 V → 5 V | GND | wie D01 | 1 | Schnellste Leitung. Bei Bildfehlern 33 Ω in Reihe am Ausgang ergänzen |
| D13 | ESP32 GPIO41 | U6 A8 (9) → B8 (11) → HUB75 Pin 14 | LAT (Übernahme) | 3,3 V → 5 V | GND | wie D01 | 1 | |
| D14 | ESP32 GPIO40 | U7 A6 (7) → B6 (13) → HUB75 Pin 15 | OE (Low = Matrix leuchtet) | 3,3 V → 5 V | GND | wie D01 | 1 | R20 (10 kΩ) von U7 Pin 7 nach `+3V3`: ohne Signal dunkel |
| D15 | HUB75 Pin 4, 16 | GND | Masse der Signale | – | – | Flachbandkabel, Wannenstecker | 1 | Pin 8 nur dann GND, wenn die Messung es zeigt (dann JP1 offen lassen) |
| D16 | U7 A7, A8 (Pins 8, 9) | GND | unbenutzte Eingänge | – | – | verlötet | 1 | CMOS-Eingänge nie offen lassen. Die zugehörigen Ausgänge bleiben frei |
| D17 | `+5V` | U6, U7 VCC (Pin 20) | Versorgung Pegelwandler | 5 V | GND | verlötet | 1 | GND an Pin 10. C9, C10 (100 nF) je direkt an Pin 20/10 |
| D18 | `+5V` / GND | U6, U7 DIR (Pin 1) an `+5V`, OE̅ (Pin 19) an GND | Richtung A → B, immer an | 5 V | GND | verlötet | 1 | |
| D19 | `+5V`-Verteilung | X5 → Matrix POWER1 (VCC, GND) | Matrix, bis 2 A (Firmware deckelt auf 1 A) | 5 V | GND | Schraubklemme 2-polig 5,08 mm, Kabel 0,75 mm² | 1 | Direkt vom Buck, nicht über das DevKitC ([13](../docs/konzept/13_led_matrix.md)). Gegenstecker POWER1 am Panel bestimmen, ein Stromkabel liegt meist bei |

### Bauteile D

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| U6, U7 | Pegelwandler | 74HCT245 (HCT, nicht HC) | DIP-20 im Sockel | 1 | E38 |
| – | IC-Sockel | 20-polig | DIP | 1 | |
| C9, C10 | Abblockkondensator | 100 nF / 50 V, Keramik | radial | 1 | |
| R20 | Pull-up OE | 10 kΩ | 0,25 W | 1 | |
| JP1 | Jumper E | Stiftleiste 1 × 2 und Jumper | THT | 1 | |
| X4 | HUB75-Anschluss | Breadboard: Adafruit IDC Breakout Helper 2x8 (2104). Platine: Wannenstecker 2 × 8, gerade, 2,54 mm (z. B. WSL 16G) | THT | 1 | E90 |
| W2 | Flachbandkabel | 16-polig, zwei Pfostenbuchsen 2 × 8 | – | 1 | Liegt dem Panel meist bei. Für den Einbau ggf. passend lang neu konfektionieren |
| X5 | Matrix-Strom | Schraubklemme 2-polig, 5,08 mm | THT | 1 | |

---

## E · Bedienung

**Encoder (E91, [17](../docs/konzept/17_encoder.md)):** Werte wie in 17, jetzt bestätigt. Pull-up 10 kΩ nahe am Kabeleingang, dann 10 kΩ in Reihe und 10 nF nach GND direkt am ESP32 (Zeitkonstante 0,1 ms). Auf dem Breadboard ein KY-040-Modul (+ an `+3V3`, nicht an 5 V): Es hat eigene 10-kΩ-Pull-ups an CLK und DT, parallel zu R21/R22 ergibt das 5 kΩ, das schadet nicht.

**Piezo (E91, E85):** Q5 schaltet den Piezo gegen Masse. Weil ein Piezo elektrisch ein Kondensator ist, entlädt R30 ihn in jeder Pause, sonst bliebe er geladen und würde leise. R29 begrenzt den Ladestrom beim Einschalten. D1 sitzt immer im 5-V-Pfad. In der 5-V-Variante kostet er nur 0,3 V, für die 12-V-Option ist er dann schon da. Die **12-V-Option** schaltet über Q6 die 12 V **hinter F1** dazu (vor dem Hauptschalter, also auch bei offenem Hauptschalter laut). R31 begrenzt den Strom bei einem Kurzschluss im Piezo-Kabel auf ca. 0,1 A, damit F1 und damit der ganze 5-V-Kreis nicht betroffen sind.

| Nr. | Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Prio | Bemerkung |
|---|---|---|---|---|---|---|---|---|
| E01 | X6 GND | GND | Masse Encoder (C und ein S) | – | – | Stiftleiste 4-polig (GND, A, B, SW), Kabel zum Trägerplatinchen | 2 | |
| E02 | Encoder A | X6 → GPIO10 über R24 (10 kΩ) | Quadratur A, aktiv Low | 3,3 V | GND | Stiftleiste | 2 | R21 (10 kΩ) an X6 → `+3V3`, C11 (10 nF) an GPIO10 → GND. Auswertung über PCNT |
| E03 | Encoder B | X6 → GPIO11 über R25 (10 kΩ) | Quadratur B, aktiv Low | 3,3 V | GND | Stiftleiste | 2 | R22, C12 wie E02 |
| E04 | Encoder Taster | X6 → GPIO12 über R26 (10 kΩ) | Druck, aktiv Low | 3,3 V | GND | Stiftleiste | 2 | R23, C13 wie E02. Auslösen bei fallender Flanke (E59) |
| E05 | `+3V3` | KY-040 „+“ | nur Breadboard | 3,3 V | GND | Breadboard | 2 | Der Elma E33 ist passiv und braucht keine Versorgung (E68) |
| E06 | `+5V` | D1 Anode, D1 Kathode → LS1 Plus | Versorgung Piezo | 5 V | GND | verlötet, X24 Stiftleiste 2-polig zum Piezo | 2 | |
| E07 | LS1 Minus | R29 (100 Ω) → Q5 Kollektor | Piezo-Strom, Spitzen bis ca. 50 mA | 5 V | GND | verlötet, X24 | 2 | R30 (1 kΩ) direkt parallel zum Piezo (Plus–Minus) |
| E08 | ESP32 GPIO17 | Q5 Basis über R27 (4,7 kΩ) | PWM, Lautstärke über das Tastverhältnis | 3,3 V | GND | Stiftleiste | 2 | R28 (100 kΩ) Basis → GND. Q5 Emitter an GND |
| E09 | `+12V_F1` | R31 (100 Ω) → Q6 Emitter, Q6 Kollektor → LS1 Plus | 12-V-Stufe für Alarme | 12 V | GND | verlötet | Option | R33 (10 kΩ) Q6 Basis–Emitter: ohne Signal aus. D1 sperrt den Weg zurück in den 5-V-Kreis |
| E10 | Q7 Kollektor | R32 (10 kΩ) → Q6 Basis | Ansteuerung Q6 | 12 V | GND | verlötet | Option | Q7 Emitter an GND |
| E11 | MCP23017 GPA7 | Q7 Basis über R34 (10 kΩ) | 12-V-Stufe ein | 3,3 V | GND | verlötet | Option | R35 (100 kΩ) Basis → GND |

### Bauteile E

| Kennz. | Bauteil | Wert / Typ | Bauform | Prio | Hinweis |
|---|---|---|---|---|---|
| – | Encoder Breadboard | KY-040-Modul (EC11) | Modul | 2 | [17](../docs/konzept/17_encoder.md) |
| – | Encoder Gehäuse | Elma E33-VT652-M45T auf Lochraster-Trägerplatinchen ca. 2 × 2 cm, Stiftleiste 4-polig gewinkelt | THT | 2 (vor dem Gehäusebau) | E68 |
| X6 | Encoder-Anschluss | Stiftleiste 1 × 4, 2,54 mm | THT | 2 | |
| R21–R26 | Pull-ups, Reihenwiderstände | 10 kΩ | 0,25 W | 2 | |
| C11–C13 | Filter | 10 nF / 50 V, Keramik | radial | 2 | |
| LS1 | Piezo | Murata PKM22EPPH4001-B0 | THT | 2 | E12 |
| X24 | Piezo-Anschluss | Stiftleiste 1 × 2 | THT | 2 | |
| Q5 | Piezo-Treiber | BC547 | TO-92 | 2 | E85 |
| R27 | Basiswiderstand | 4,7 kΩ | 0,25 W | 2 | |
| R28 | Basis-Pull-down | 100 kΩ | 0,25 W | 2 | |
| R29 | Ladestrombegrenzung | 100 Ω | 0,25 W | 2 | |
| R30 | Entladewiderstand | 1 kΩ | 0,25 W | 2 | |
| D1 | Schottky-Diode | 1N5819 | DO-41 | 2 | E85 |
| Q6 | 12-V-Schalter | BC557 | TO-92 | Option | E85, mitbestellen |
| Q7 | Ansteuerung Q6 | BC547 | TO-92 | Option | |
| R31 | Strombegrenzung 12 V | 100 Ω | 0,25 W | Option | |
| R32, R33, R34 | | 10 kΩ | 0,25 W | Option | |
| R35 | Basis-Pull-down | 100 kΩ | 0,25 W | Option | |
