---
type: thema
status: aktuell
description: Projektplan mit agilem Vorgehen, Weg zur Bestellung, Plan für den Umbau des Repos, Prioritäten für Hardware und Software und Stufenplan für die Temperatur.
decisions: [E72, E97, E107, E114, E117, E125, E132, E134]
---
# Projektplan

## Vorgehen

Das Projekt wird **agil** umgesetzt (E72): nicht mit dem perfekten Endzustand anfangen, sondern früh etwas Lauffähiges bauen und es Schritt für Schritt erweitern.

- **Das Konzept ([project](./), [hardware_design](../hardware_design/), [software_design](../software_design/), [ux_design](../ux_design/) und [industrial_design](../industrial_design/)) beschreibt das Zielbild.** Dieses Dokument legt nur die **Reihenfolge** fest.
- **Was billig ist, wird gleich für den Endausbau ausgelegt:** Netzteil, Sicherungsplätze und Leitungen ([power_supply](../hardware_design/power_supply.md)). So muss später nichts neu verkabelt werden.
- **Die Leitprinzipien gelten in jeder Stufe** ([overview](overview.md)). Sobald das Gerät eine Last schaltet, die den Tieren schaden kann, gelten dafür die sicheren Zustände und Verriegelungen aus [control](../software_design/firmware/control.md) und [safety](../software_design/firmware/safety.md), auch wenn die Einstellungen noch im Code stehen.
- **Teure Importe kommen spät:** Der Peltier-Kühler (Taiwan oder Singapur) und der Heizer (Japan oder USA) sind teuer in der Einfuhr. Heizen und Kühlen kommen deshalb zuletzt, nach eigenem Stufenplan (siehe unten).
- Offene Fragen zum Plan stehen wie alle offenen Fragen in [open_questions](open_questions.md).
- **Welche Leitung zu welcher Priorität gehört**, zeigt die Spalte „Prio“ der [Verbindungstabelle](../hardware_design/connection_table.md). Daraus entsteht die Bestellliste.

## Weg zur Bestellung

Ziel: Hardware-Prüfung abschließen und Teile bestellen, ohne Umwege (E107).

| Schritt | Was | Stand |
|---|---|---|
| 1 | Technik-Review Schritt 1 und 2: Verbindungstabelle, Ausfallanalyse ([review](review.md)) | erledigt |
| 2 | Technik-Review Schritt 3: Checkliste nach Fehlerklassen gegen die [Verbindungstabelle](../hardware_design/connection_table.md), **zuerst für Prio 1 und 2** | erledigt, für die ganze Tabelle, **mit Lücken** (siehe „Grenzen dieses Durchgangs“ im [Archiv](../archive/15_review_protokoll.md#grenzen-dieses-durchgangs-ehrliche-einordnung-28102026)). Funde und „Review von PR #20“ im [Archiv](../archive/15_review_protokoll.md), Entscheidungen E108–E112 |
| 3 | Technik-Review Schritt 4: zweiter Blick von außen (frischer Claude-Durchgang ohne Vorwissen). Besonders die Prüfklassen ansehen, die in Schritt 3 nach der Unterbrechung nicht wiederholt wurden ([Archiv](../archive/15_review_protokoll.md#grenzen-dieses-durchgangs-ehrliche-einordnung-28102026), „Grenzen dieses Durchgangs“) | erledigt, **mit Lücken**: Verbindungstabelle (Prio 1–4 gründlich, Prio 5 und 6 überflogen) und Bestellliste geprüft. Die Ausfallanalyse hat ein eigener zweiter Blick geprüft: kein Fund der Klasse „hoch“, Funde AA-01 bis AA-18, offene Vorschläge in [open_questions](open_questions.md). Funde S4-01 bis S4-14, „Review von PR #23“ und „Zweiter Blick auf die Ausfallanalyse“ im [Archiv](../archive/15_review_protokoll.md) |
| 4 | Bestellliste aus der Spalte „Prio“ der Verbindungstabelle, dann bestellen | erledigt: [Bestellliste](../hardware_design/procurement/order_list.md) für Prio 1–4, Schlusscheck und Warenkörbe geprüft („Schlusscheck der Bestellliste“ im [Archiv](../archive/15_review_protokoll.md)). **Bestellt** (gemeldet am 31.10.2026). Was nicht bestellt wurde und aus der Werkstatt kommen soll, steht in der Bestellliste |
| 5 | Breadboard nach den Prioritäten unten | **als Nächstes**, sobald die Teile da sind. Vorher die Abschnitte „Beim Auspacken prüfen“ und „Nicht bestellt, aus der Werkstatt“ der Bestellliste |
| 6 | **Umbau des Repos** mit Doku-Review, vor dem ersten Code ([unten](#umbau-des-repos-e107)) | **Teil A erledigt** (PRs #33–#36): Funde aus dem [Review](../archive/15_review_protokoll.md) in den bestehenden Dateien abgearbeitet. **Offen:** Teil B (neue Struktur, Archiv, kürzere Stand-Zeilen, Doku-Review mit der Checkliste aus [doc_rules](doc_rules.md)), danach Teil C (Übersetzung ins Englische, E125). Plan mit allen Schritten [unten](#umbau-des-repos-e107) |
| 7 | **Offene Vorschläge aus dem zweiten Blick entscheiden**, vor dem ersten Code, der Lasten schaltet (welche offen sind: [open_questions](open_questions.md), „Review“). Danach die [Ausfallanalyse](../hardware_design/failure_analysis.md) nachziehen | offen, kann parallel zu Teil B laufen |
| 8 | **Vorbereitung auf den Code** (Umbau, Teil D): Anforderungen sammeln, Grundentscheidungen (Frameworks, Backend, Tests), Repo für Claude Code einrichten, Gerüst zum Prüfen ([unten](#teil-d-vorbereitung-auf-den-code)) | offen, nach Teil B. Teil C muss dafür nicht ganz fertig sein |

- **Bestellt wird aus der Verbindungstabelle.** Sie ist der aktuelle Stand der Hardware. Veraltete Sätze in anderen Dateien ändern nichts an der Bestellung.

## Umbau des Repos (E107)

Nach der Bestellung, vor dem ersten Code. Das Repo ist organisch gewachsen und hat viele Zwecke gleichzeitig. Es soll für Menschen verständlich bleiben und für Claude Code effizient sein, ohne dass jedes Mal alles gelesen wird.

Vier Teile: A die Funde aus dem Technik-Review, B die neue Struktur, C die Übersetzung ins Englische (E125), D die Vorbereitung auf den Code. **Jeder Teil läuft in mehreren kleinen PRs nacheinander.** Ein erledigter Schritt wird hier gelöscht, seine PR-Nummer kommt in die Zeile „Erledigt“. Was er geändert hat, steht in [log.md](../log.md). Entscheidungen, die ein Schritt braucht, stehen in [open_questions](open_questions.md) (E134).

**Erledigt:** Teil A, Funde aus dem Technik-Review (PR #33 bis #36), und Teil B, neue Struktur und Doku-Review (PR #39 bis #65).

### Teil C: Übersetzung ins Englische (E125)

Der aktuelle Stand wird übersetzt, das Archiv bleibt deutsch. Ab Teil C werden die Dateien auf Englisch gepflegt.
- **C1 · Glossar, Verbindungstabelle und Aufbauplan zuerst.** Glossar Deutsch–Englisch für alle Fachbegriffe (z. B. Hauptschalter, Lebenszeichen, Umwälzpumpe), damit Gespräche auf Deutsch eindeutig zu den englischen Texten passen. Dann die Verbindungstabelle und die Texte im Aufbauplan (`template.html`, `build.py`). Den Aufbauplan will der Nutzer bei Fragen zum Aufbau weitergeben können.
- **C2 · Konzept.** Die Themendateien. Ihre englischen Namen haben sie schon seit B4d (E128).
- **C3 · Entscheidungen** ([decisions](decisions.md)). E- und V-Nummern bleiben gleich.
- **C4 · Rest und Einstieg.** Ausfallanalyse, Bestellliste, README, CLAUDE.md. CLAUDE.md bekommt die Sprachregel aus E125.

Teil C muss nicht ganz fertig sein, bevor Teil D beginnt. C1 sollte zuerst kommen.

### Teil D: Vorbereitung auf den Code

Alles, was hier neu entsteht, ist gleich englisch (E125).
- **D1 · Anforderungen sammeln,** eine Datei pro Komponente: Firmware, Watchdog, Backend, Web-App, Apple Home. Wo sie liegen, ist offen ([open_questions](open_questions.md), „Ort der Anforderungen“). Bisher stehen die Anforderungen verstreut: in [platform](../software_design/platform.md) („Was die Plattform können muss“), [firmware](../software_design/firmware/), [ux_design](../ux_design/), in den E-Nummern, in „Folgen für die Firmware“ der Verbindungstabelle und in den AA-Vorschlägen. Jede Anforderung bekommt:
  - eine ID
  - einen Muss-Satz
  - einen Link zur E-Nummer
  - ein prüfbares Kriterium „gilt als erfüllt, wenn …“
  - eine Stufe aus diesem Plan

  Die Sicherheitsanforderungen kommen zuerst, abgeleitet aus den Leitprinzipien und der Ausfallanalyse. Offene Werte (Grenzwerte, Zeiten) verweisen auf ihren Punkt in [open_questions](open_questions.md).
- **D2 · Grundentscheidungen** als Vorschlag mit E-Nummer in [decisions](decisions.md): Framework und Build-Werkzeug für Firmware und Watchdog, Backend-Dienst, Web-Framework, wie getestet wird. Die Fragen stehen in [open_questions](open_questions.md) unter „Vorbereitung auf den Code“, der Backend-Dienst unter „Plattform“.
- **D3 · Repo für Claude Code einrichten:**
  - der Hauptordner `src/` für den Code (E133), darin `firmware/`, `watchdog/`, `backend/`, `web/`, `shared/`, jeweils mit eigener `CLAUDE.md` (Befehle für Bauen, Testen, Flashen, Link auf das Konzept unter `software_design/`)
  - path-scoped Rules unter `.claude/rules/`, z. B. die Sicherheitsregeln für alles unter `src/firmware/` und `src/watchdog/`
  - ein Hook, der nach jeder Änderung an der Verbindungstabelle `build.py` ausführt
  - wenige eigene Skills, z. B. „Entscheidung eintragen“ und „Sicherheitsprüfung gegen die Leitprinzipien“
  - ein Review-Subagent ohne Vorwissen, der den „zweiten Blick von außen“ zur Routine macht
  - **Aufgaben als GitHub Issues** (E134): Labels für die Bereiche und Milestones für die Prioritäten und Stufen anlegen. Die Aufgaben aus [open_questions](open_questions.md) werden Issues, ebenso die Prüflisten der Bauteile, auf die dort „Früh am Prototyp testen“ verweist. Ergebnisse kommen danach in die Datei des Themas, open_questions behält die offenen Entscheidungen.
- **D4 · Gerüst zum Prüfen:**
  - Logik (Regelung, Alarmstufen, Zustandsautomaten) getrennt von der Hardware, mit Unit-Tests auf dem Rechner
  - ein festes Format für die Ausgaben auf der seriellen Konsole, damit Claude sie am Breadboard lesen kann
  - CI auf GitHub, die bei jedem PR baut und testet
  - die Nachrichtenformate in `shared/` als Schema, bevor Gerät, Backend und Web-App sie einzeln erfinden

## Prioritäten

### Hardware

| Prio | Aufgabe | Hinweis |
|---|---|---|
| 1 | Display testen | Lieferung aus China ist angekommen. Prüfliste in [led_matrix](../hardware_design/display_and_controls/led_matrix.md) |
| 2 | Drehencoder → einfache Bedienung am Gerät (MVP)<br>CO2-Steuerung | Encoder: gleich der Elma E33 auf seinem Trägerplatinchen, auch auf dem Breadboard (E117, [encoder](../hardware_design/display_and_controls/encoder.md))<br>CO2: Magnetventil über D4184 ([co2](../hardware_design/actuators/co2.md)). **Das Ventil ist die erste Last, die den Tieren schaden kann:** Hauptschalter, Watchdog, MCP23017, RTC und die Sicherungshalter gehören deshalb schon zu Prio 2 |
| 3 | Vorhandene Hardware integrieren: Umwälzpumpe und Nebler | [circulation_pump](../hardware_design/actuators/circulation_pump.md), [mister](../hardware_design/actuators/mister.md) |
| 4 | Füllstand und Dosieranlage (ATO, Dünger)<br>Temperatur messen | Füllstand und Dosierung: [water_level](../hardware_design/sensors/water_level.md), [dosing_pumps](../hardware_design/actuators/dosing_pumps.md), [refill_tanks](../industrial_design/refill_tanks.md)<br>Temperatur: 2× DS18B20 ([temperature](../hardware_design/sensors/temperature.md)), nur messen und anzeigen, noch nicht regeln |
| 5 | Leitwert messen | Atlas EZO-EC ([conductivity](../hardware_design/sensors/conductivity.md)) |
| 6 | Temperatur regeln | Nach dem Stufenplan unten |

### Software

| Prio | Aufgabe | Hinweis |
|---|---|---|
| 1 | Hardware zum Laufen bringen, Einstellungen direkt im Code | z. B. die CO2-Dauer vorerst als feste Werte im Code. **Zuerst** Lebenszeichen an den Watchdog und Update über WLAN (E114). Bis dahin vor jedem Flashen über USB den ATtiny stromlos ziehen ([watchdog_main_switch](../hardware_design/watchdog_main_switch.md)) |
| 2 | Bedienung am Gerät (HMI) | Interaktionskonzept in [interaction_concept](../ux_design/interaction_concept.md) |
| 3 | Frontend funktional, dazu das Backend | Backend-Dienst noch offen ([platform](../software_design/platform.md)) |
| 4 | Anbindung an Apple Home | [apple_home](../software_design/apple_home.md) |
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
- **Ergebnis:** Hält er das Becken auch an kalten Tagen und nach einem Wasserwechsel in vernünftiger Zeit, reicht **ein** Nissō. Sonst werden es zwei. Die Abschätzung in [heating](../hardware_design/actuators/heating.md) erwartet ca. 10–13 W Bedarf im Dauerbetrieb.

### Stufe 2: Nissō einbauen

- 1 oder 2 Nissō Super Mini 20 W (oder baugleich MINEHO), je nach Ergebnis von Stufe 1. Am besten zwei bestellen, der zweite ist sonst der Ersatz.
- **Setzt „Temperatur regeln“ voraus (Hardware-Prio 6):** Ohne Gerät würde der Nissō auf seine festen 26 °C heizen, das ist für die Caridina (die Garnelen im Becken) zu warm. Das Gerät schaltet ihn deshalb über D4184 und regelt auf ca. 22 °C.
- Ab hier gelten die Verriegelungen aus [control](../software_design/firmware/control.md): Heizen nur bei Wasserstand „OK“, Sperre bei widersprüchlichen Fühlern, Einschaltdauer mitschreiben.

### Stufe 3: Kühler umbauen und einsetzen

- Den AQ-75C nach dem Umbauplan in [cooling](../hardware_design/actuators/cooling.md#plan) umbauen: vorher einmal original als Referenz betreiben, Original-Steuerung raus, Noctua-Lüfter rein, Kälteblock und Kühlkörper ins eigene Gehäuse.
- **Noch ohne H-Brücke, also nur Kühlen.** Das Peltier wird in einer Richtung ein- und ausgeschaltet, über ein D4184 an F2 (E97). Ob 3,3 V am Gate reichen, ist offen ([open_questions](open_questions.md)).
- Der Kühler kühlt im Sommer, die Nissō heizen im Winter. Beide arbeiten im Wechsel und nie gleichzeitig.
- Lüfterregelung, Kühlkörperfühler und Tacho-Überwachung gehören schon zu dieser Stufe ([cooling](../hardware_design/actuators/cooling.md), „Elektrik“).

### Stufe 4: Heizen per Umpolen (optional)

- H-Brücke (BTS7960) einbauen und Heizen durch Umpolen testen ([cooling](../hardware_design/actuators/cooling.md#heizen-durch-umpolen)).
- **Reicht die Heizleistung, können die Nissō wieder raus.** Dann gibt es ein Bauteil weniger im Becken.
- **Vermutlich das riskanteste Thema im Projekt:**
  - Es gibt keine Herstellerfreigabe für den Heizbetrieb.
  - Der Kühlkörper kann beschlagen, direkt neben der Elektronik.
  - Vor allem: **Das Peltier hat keinen eigenen Thermostat.** Bleibt es im Heizbetrieb hängen, bringt es mehr Wärme ins Wasser als die 75 W, die es aufnimmt, und nur Firmware und Hauptschalter halten es auf (V6). Bei den Nissō greift zusätzlich ihr fester Thermostat (E71).
  - Fallen die Nissō weg, fällt deshalb auch diese zweite Grenze weg. Das bei der Entscheidung nach Stufe 4 mit abwägen.
  - DYT nennt für einen Eigenumbau mit Heizen zwei Bedingungen: robuster Übertemperaturschutz und genug Strömung an den Rohren ([cooling](../hardware_design/actuators/cooling.md#heizen-durch-umpolen)). Offene Punkte dazu in [open_questions](open_questions.md).
