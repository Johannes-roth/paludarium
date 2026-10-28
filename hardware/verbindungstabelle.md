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
