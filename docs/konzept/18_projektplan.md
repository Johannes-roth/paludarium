# 18 · Projektplan

*Stand: 2. November 2026. Änderungen ab Umbau B1 im [Änderungsprotokoll](../../log.md). Davor 2. November 2026: Schritt 6: Umbau jetzt in Teil B, C (Übersetzung, E125) und D, neu Schritt 8 (Vorbereitung auf den Code). Davor 1. November 2026: Umbau, Teil A erledigt, Schritt 7 neu (Vorschläge aus dem zweiten Blick), Reihenfolge für die Firmware nach E114. Davor 31.10.: Lücke aus dem Technik-Review Schritt 4 nachgeholt: zweiter Blick auf die Ausfallanalyse. Davor am selben Tag: Schritt 4 erledigt: Prio 1–4 bestellt bei DigiKey, Amazon, Eckstein und RS, nach einem Schlusscheck der Bestellliste ([15](../archiv/15_review_protokoll.md)). Als Nächstes: Breadboard. Davor 30.10.: Prio 2: Encoder E33 gleich auf dem Breadboard, kein KY-040 (E117). Davor 29.10.: Schritt 4 erledigt, mit Lücken (Ausfallanalyse folgt in der Breadboard-Phase), als Nächstes wird bestellt (PR #23). Davor: Schritt 3 als „erledigt, mit Lücken“ markiert, Hinweis für Schritt 4 (Review von PR #20). Davor 28.10.: Weg zur Bestellung: Schritt 3 des Reviews erledigt (ganze Tabelle), Bestellliste Prio 1–4 angelegt. Davor: Stufe 4: Bedingungen von DYT für das Heizen verlinkt. Davor: Neu: Abschnitt „Weg zur Bestellung“ und Umbau des Repos (E107). Stufe 3: Schalter des Peltier ist entschieden (E97). Davor: Hinweis zu Prio 2 (Hauptschalter und Watchdog mit dem CO2-Ventil), Verweis auf die Prio-Spalte der Verbindungstabelle. Vorher 27.10.: Neu angelegt (E72): agiles Vorgehen, Prioritäten für Hardware und Software, Stufenplan Temperatur. Prioritäten fortlaufend nummeriert, Stufe 3 präzisiert.*

## Vorgehen

Das Projekt wird **agil** umgesetzt (E72): nicht mit dem perfekten Endzustand anfangen, sondern früh etwas Lauffähiges bauen und es Schritt für Schritt erweitern.

- **Das Konzept (00–17) beschreibt das Zielbild.** Dieses Dokument legt nur die **Reihenfolge** fest.
- **Was billig ist, wird gleich für den Endausbau ausgelegt:** Netzteil, Sicherungsplätze und Leitungen ([02](02_hardware.md)). So muss später nichts neu verkabelt werden.
- **Die Leitprinzipien gelten in jeder Stufe** ([00](00_README.md)). Sobald das Gerät eine Last schaltet, die den Tieren schaden kann, gelten dafür die sicheren Zustände und Verriegelungen aus [03](03_firmware_und_betrieb.md), auch wenn die Einstellungen noch im Code stehen.
- **Teure Importe kommen spät:** Der Peltier-Kühler (Taiwan oder Singapur) und der Heizer (Japan oder USA) sind teuer in der Einfuhr. Heizen und Kühlen kommen deshalb zuletzt, nach eigenem Stufenplan (siehe unten).
- Offene Fragen zum Plan stehen wie alle offenen Fragen in [08](08_offene_fragen_und_ideen.md).
- **Welche Leitung zu welcher Priorität gehört**, zeigt die Spalte „Prio“ der [Verbindungstabelle](../../hardware/verbindungstabelle.md). Daraus entsteht die Bestellliste.

## Weg zur Bestellung

Ziel: Hardware-Prüfung abschließen und Teile bestellen, ohne Umwege (E107).

| Schritt | Was | Stand |
|---|---|---|
| 1 | Technik-Review Schritt 1 und 2: Verbindungstabelle, Ausfallanalyse ([15](15_review.md)) | erledigt 28.10.2026 |
| 2 | Technik-Review Schritt 3: Checkliste nach Fehlerklassen gegen die [Verbindungstabelle](../../hardware/verbindungstabelle.md), **zuerst für Prio 1 und 2** | erledigt 28.10.2026, **mit Lücken** (siehe „Grenzen dieses Durchgangs“ im [Archiv](../archiv/15_review_protokoll.md#grenzen-dieses-durchgangs-ehrliche-einordnung-28102026)), für die ganze Tabelle (Funde in [15](../archiv/15_review_protokoll.md), E108–E112). Der PR wurde am 29.10.2026 geprüft (15, „Review von PR #20“) |
| 3 | Technik-Review Schritt 4: zweiter Blick von außen (frischer Claude-Durchgang ohne Vorwissen). Besonders die Prüfklassen ansehen, die in Schritt 3 nach der Unterbrechung nicht wiederholt wurden ([Archiv](../archiv/15_review_protokoll.md#grenzen-dieses-durchgangs-ehrliche-einordnung-28102026), „Grenzen dieses Durchgangs“) | erledigt 29.10.2026, **mit Lücken**: Verbindungstabelle (Prio 1–4 gründlich, Prio 5 und 6 überflogen) und Bestellliste geprüft, die Ausfallanalyse nicht systematisch. **Nachgeholt am 31.10.2026**, vor dem Breadboard: kein Fund der Klasse „hoch“, 18 Funde AA-01 bis AA-18 ([15](../archiv/15_review_protokoll.md), „Zweiter Blick auf die Ausfallanalyse“), offene Vorschläge in [08](08_offene_fragen_und_ideen.md). Funde S4-01 bis S4-14 und „Review von PR #23“ in [15](../archiv/15_review_protokoll.md) |
| 4 | Bestellliste aus der Spalte „Prio“ der Verbindungstabelle, dann bestellen | Liste für Prio 1–4 angelegt 28.10.2026 ([hardware/bestellliste.md](../../hardware/bestellliste.md)), in Schritt 4 ergänzt. Schlusscheck und Warenkörbe geprüft ([15](../archiv/15_review_protokoll.md), „Schlusscheck der Bestellliste“). **Bestellt** (gemeldet am 31.10.2026). Was nicht bestellt wurde und aus der Werkstatt kommen soll, steht in der Bestellliste |
| 5 | Breadboard nach den Prioritäten unten | **als Nächstes**, sobald die Teile da sind. Vorher die Abschnitte „Beim Auspacken prüfen“ und „Nicht bestellt, aus der Werkstatt“ der Bestellliste |
| 6 | **Umbau des Repos** mit Doku-Review, vor dem ersten Code ([08](08_offene_fragen_und_ideen.md), „Umbau des Repos“) | **Teil A erledigt** am 01.11.2026 (PRs #33–#36): Funde aus [15](../archiv/15_review_protokoll.md) in den bestehenden Dateien abgearbeitet. **Offen:** Teil B (neue Struktur, Archiv, kürzere Stand-Zeilen, alte Branches, Doku-Review mit der Checkliste aus [00](00_README.md)), danach Teil C (Übersetzung ins Englische, E125). Plan mit allen Schritten in [08](08_offene_fragen_und_ideen.md), „Umbau des Repos“ |
| 7 | **Vorschläge aus dem zweiten Blick entscheiden** (AA-01 bis AA-17), vor dem ersten Code, der Lasten schaltet ([08](08_offene_fragen_und_ideen.md), „Review“). Danach die [Ausfallanalyse](../../hardware/ausfallanalyse.md) nachziehen | offen, kann parallel zu Teil B laufen |
| 8 | **Vorbereitung auf den Code** (Umbau, Teil D): Anforderungen sammeln, Grundentscheidungen (Frameworks, Backend, Tests), Repo für Claude Code einrichten, Gerüst zum Prüfen ([08](08_offene_fragen_und_ideen.md), „Umbau des Repos“) | offen, nach Teil B. Teil C muss dafür nicht ganz fertig sein |

- **Bestellt wird aus der Verbindungstabelle.** Sie ist der aktuelle Stand der Hardware. Veraltete Sätze in anderen Dateien ändern nichts an der Bestellung.
- **Der Doku-Review wartet bis zum Umbau.** Der Umbau schreibt die Doku ohnehin um, vorher aufzuräumen wäre doppelte Arbeit. Funde, die beim Prüfen auffallen, werden nur in [08](08_offene_fragen_und_ideen.md), „Review“, unter „Funde für den Doku-Review“ notiert.

## Prioritäten

### Hardware

| Prio | Aufgabe | Hinweis |
|---|---|---|
| 1 | Display testen | Lieferung aus China ist angekommen. Prüfliste in [13](13_led_matrix.md) |
| 2 | Drehencoder → einfache Bedienung am Gerät (MVP)<br>CO2-Steuerung | Encoder: gleich der Elma E33 auf seinem Trägerplatinchen, auch auf dem Breadboard (E117, [17](17_encoder.md))<br>CO2: Magnetventil über D4184 ([10](10_aktorik.md#co2-anlage)). **Das Ventil ist die erste Last, die den Tieren schaden kann:** Hauptschalter, Watchdog, MCP23017, RTC und die Sicherungshalter gehören deshalb schon zu Prio 2 |
| 3 | Vorhandene Hardware integrieren: Umwälzpumpe und Nebler | [12](12_bestand_dooa.md) |
| 4 | Füllstand und Dosieranlage (ATO, Dünger)<br>Temperatur messen | Füllstand und Dosierung: [02](02_hardware.md), [10](10_aktorik.md), [11](11_vorratstanks.md)<br>Temperatur: 2× DS18B20 ([09](09_sensorik.md)), nur messen und anzeigen, noch nicht regeln |
| 5 | Leitwert messen | Atlas EZO-EC ([09](09_sensorik.md)) |
| 6 | Temperatur regeln | Nach dem Stufenplan unten |

### Software

| Prio | Aufgabe | Hinweis |
|---|---|---|
| 1 | Hardware zum Laufen bringen, Einstellungen direkt im Code | z. B. die CO2-Dauer vorerst als feste Werte im Code. **Zuerst** Lebenszeichen an den Watchdog und Update über WLAN (E114). Bis dahin vor jedem Flashen über USB den ATtiny stromlos ziehen ([14](14_watchdog_hauptschalter.md)) |
| 2 | Bedienung am Gerät (HMI) | Interaktionskonzept in [04](04_bedienung_und_alarme.md) |
| 3 | Frontend funktional, dazu das Backend | Backend-Dienst noch offen ([06](06_plattform.md)) |
| 4 | Anbindung an Apple Home | [05](05_apple_home.md) |
| 5 | Design des Frontends | |

## Stufenplan Temperatur

| Stufe | Kühlen | Heizen | Was sie klärt |
|---|---|---|---|
| **1** | keins | ein normaler, günstiger 20-W-Heizer (230 V, ca. 10 €), unabhängig vom Gerät | Reichen 20 W? |
| **2** | keins | 1 oder 2 Nissō Super Mini 20 W, vom Gerät geschaltet (E71) | Heizen im Zielbild |
| **3** | Peltier-Kühler (AQ-75C) umgebaut, nur Kühlen | Nissō, im Wechsel mit dem Kühler | Kühlen im Sommer |
| **4** | Peltier mit H-Brücke | Peltier-Heizen durch Umpolen, testen | Ersetzt Peltier-Heizen die Nissō? |

### Stufe 1: Test mit einem günstigen Heizer

- Ein normaler 230-V-Aquarienheizer mit ca. 20 W, möglichst einstellbar. Er hängt **nicht** am Gerät, sondern regelt sich selbst.
- Er sitzt dort, wo später die Nissō sitzen (Durchgang zwischen K1 und K2), sofern er hineinpasst.
- **Messen:** Wassertemperatur mit einem Thermometer, ab Hardware-Prio 4 auch mit den DS18B20 des Geräts. Hilfreich ist ein Zwischenstecker mit Verbrauchsmessung: Verbrauch pro Tag geteilt durch 24 Stunden ergibt den mittleren Wärmebedarf in Watt.
- **Ergebnis:** Hält er das Becken auch an kalten Tagen und nach einem Wasserwechsel in vernünftiger Zeit, reicht **ein** Nissō. Sonst werden es zwei. Die Abschätzung in [19](19_heizung.md) erwartet ca. 10–13 W Bedarf im Dauerbetrieb.

### Stufe 2: Nissō einbauen

- 1 oder 2 Nissō Super Mini 20 W (oder baugleich MINEHO), je nach Ergebnis von Stufe 1. Am besten zwei bestellen, der zweite ist sonst der Ersatz.
- **Setzt „Temperatur regeln“ voraus (Hardware-Prio 6):** Ohne Gerät würde der Nissō auf seine festen 26 °C heizen, das ist für die Caridina zu warm. Das Gerät schaltet ihn deshalb über D4184 und regelt auf ca. 22 °C.
- Ab hier gelten die Verriegelungen aus [03](03_firmware_und_betrieb.md): Heizen nur bei Wasserstand „OK“, Sperre bei widersprüchlichen Fühlern, Einschaltdauer mitschreiben.

### Stufe 3: Kühler umbauen und einsetzen

- Den AQ-75C nach dem Umbauplan in [10](10_aktorik.md#plan) umbauen: vorher einmal original als Referenz betreiben, Original-Steuerung raus, Noctua-Lüfter rein, Kälteblock und Kühlkörper ins eigene Gehäuse.
- **Noch ohne H-Brücke, also nur Kühlen.** Das Peltier wird in einer Richtung ein- und ausgeschaltet, über ein D4184 an F2 (E97). Ob 3,3 V am Gate reichen, ist offen ([08](08_offene_fragen_und_ideen.md)).
- Der Kühler kühlt im Sommer, die Nissō heizen im Winter. Beide arbeiten im Wechsel und nie gleichzeitig.
- Lüfterregelung, Kühlkörperfühler und Tacho-Überwachung gehören schon zu dieser Stufe ([10](10_aktorik.md), Abschnitt Kühlung, „Elektrik“).

### Stufe 4: Heizen per Umpolen (optional)

- H-Brücke (BTS7960) einbauen und Heizen durch Umpolen testen ([10](10_aktorik.md#heizen-durch-umpolen)).
- **Reicht die Heizleistung, können die Nissō wieder raus.** Dann gibt es ein Bauteil weniger im Becken.
- **Vermutlich das riskanteste Thema im Projekt:**
  - Es gibt keine Herstellerfreigabe für den Heizbetrieb.
  - Der Kühlkörper kann beschlagen, direkt neben der Elektronik.
  - Vor allem: **Das Peltier hat keinen eigenen Thermostat.** Bleibt es im Heizbetrieb hängen, bringt es mehr Wärme ins Wasser als die 75 W, die es aufnimmt, und nur Firmware und Hauptschalter halten es auf. Bei den Nissō greift zusätzlich ihr fester Thermostat (V6).
  - Fallen die Nissō weg, fällt deshalb auch diese zweite Grenze weg. Das bei der Entscheidung nach Stufe 4 mit abwägen.
  - DYT nennt für einen Eigenumbau mit Heizen zwei Bedingungen: robuster Übertemperaturschutz und genug Strömung an den Rohren ([10](10_aktorik.md#heizen-durch-umpolen)). Offene Punkte dazu in [08](08_offene_fragen_und_ideen.md).
