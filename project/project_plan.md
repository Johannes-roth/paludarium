---
type: thema
status: aktuell
description: Projektplan mit agilem Vorgehen, Weg zur Bestellung, Plan für den Umbau des Repos, Prioritäten für Hardware und Software und Stufenplan für die Temperatur.
decisions: [E72, E97, E107, E114, E117, E125, E132, E134, E135, E136, E137]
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

**Erledigt sind die Schritte 1 bis 4:** der Technik-Review in vier Schritten, mit Lücken (Protokoll im [Archiv](../archive/15_review_protokoll.md), was er nicht oder nur grob geprüft hat, in [open_questions](open_questions.md), „Review“), und die Bestellung von Prio 1–4 am 31.10.2026 ([Bestellliste](../hardware_design/procurement/order_list.md)).

| Schritt | Was | Stand |
|---|---|---|
| 5 | Breadboard nach den Prioritäten unten | **als Nächstes**, sobald die Teile da sind. Vorher die Abschnitte „Beim Auspacken prüfen“ und „Nicht bestellt, aus der Werkstatt“ der Bestellliste. Hardware-Tests dürfen schon vor Teil D laufen (E135) |
| 6 | **Umbau des Repos**, Teil A bis C ([unten](#umbau-des-repos-e107)) | **Teil A, Teil B und C1 erledigt.** Offen: der Rest von Teil C (Übersetzung ins Englische, E125) |
| 7 | **Offene Vorschläge aus dem zweiten Blick entscheiden**, vor dem ersten Code, der Lasten schaltet (welche offen sind: [open_questions](open_questions.md), „Review“). Danach die [Ausfallanalyse](../hardware_design/failure_analysis.md) nachziehen | offen, kann parallel zum Umbau laufen |
| 8 | **Vorbereitung auf den Code**, Teil D des Umbaus ([unten](#teil-d-vorbereitung-auf-den-code)) | offen |

- **Bestellt wird aus der Verbindungstabelle.** Sie ist der aktuelle Stand der Hardware. Veraltete Sätze in anderen Dateien ändern nichts an der Bestellung.

## Umbau des Repos (E107)

Nach der Bestellung, vor dem ersten Code. Das Repo ist organisch gewachsen und hat viele Zwecke gleichzeitig. Es soll für Menschen verständlich bleiben und für Claude Code effizient sein, ohne dass jedes Mal alles gelesen wird.

Vier Teile: A die Funde aus dem Technik-Review, B die neue Struktur, C die Übersetzung ins Englische (E125), D die Vorbereitung auf den Code. **Jeder Teil läuft in mehreren kleinen PRs nacheinander.** Ein erledigter Schritt wird hier gelöscht, seine PR-Nummer kommt in die Zeile „Erledigt“. Was er geändert hat, steht in [log.md](../log.md). Entscheidungen, die ein Schritt braucht, stehen in [open_questions](open_questions.md) (E134).

**Erledigt:** Teil A, Funde aus dem Technik-Review (PR #33 bis #36), Teil B, neue Struktur und Doku-Review (PR #39 bis #65), aus Teil C der Schritt C1, Glossar, Verbindungstabelle und Aufbauplan (PR #66), und die Vorbereitung für den Rest von Teil C: Prüfskripte, Ablauf und Vorlagen (PR #67, #68).

### Teil C: Übersetzung ins Englische (E125)

Der aktuelle Stand wird übersetzt, das Archiv bleibt deutsch. Ab Teil C werden die Dateien auf Englisch gepflegt. Die Begriffe stehen im [Glossar](glossary.md), Schreibweise und Sprache von `log.md` in E136. Übersetzt wird Zeile für Zeile, damit GitHub in der Ansicht „Split“ Deutsch und Englisch nebeneinander zeigt. Jeder Commit, der nur übersetzt, kommt in `.git-blame-ignore-revs` im Hauptordner, damit `git blame` ihn überspringt.
Jeder Schritt ist ein eigener PR und läuft nach dem Ablauf in [translation_steps](translation_steps.md). Vor dem Merge kommt ein Review in einem frischen Chat. Beides startet der Nutzer mit einer Zeile aus [working_with_claude](working_with_claude.md#vorlagen-für-teil-c-übersetzung). Die Prüfskripte liegen in [`tools/`](../tools/README.md) (E137). In Klammern steht das Modell für den Schritt (E137): **Sonnet** für Übersetzungen ohne Sicherheitsbezug, **Opus** für Begründungen, Sicherheit und Code. Das Review läuft immer mit Opus.
- **C2 · Konzept.** Die Themendateien. Ihre englischen Namen haben sie schon seit B4d (E128).
  - **C2a · Frontmatter-Werte** (Sonnet): die Werte von `type` und `status` in allen Dateien auf einmal umstellen, nach der Zuordnung im Glossar (E136). Sonst nichts.
  - **C2b · [`ux_design/`](../ux_design/) und [`industrial_design/`](../industrial_design/)** (Sonnet, ca. 7.000 Wörter). Der Probelauf für den Ablauf: Findet das Review hier viel, [translation_steps](translation_steps.md) nachschärfen, bevor es weitergeht. Davor klären: Sprache der Oberfläche ([open_questions](open_questions.md), „Sprache der Oberfläche“).
  - **C2c · [`software_design/`](../software_design/)** (Sonnet, ca. 6.000 Wörter).
  - **C2d · `hardware_design/`, Teil 1** (Sonnet, ca. 12.000 Wörter): [overview](../hardware_design/overview.md), [power_supply](../hardware_design/power_supply.md), [watchdog_main_switch](../hardware_design/watchdog_main_switch.md), [`sensors/`](../hardware_design/sensors/). Danach die Verweise der [Verbindungstabelle](../hardware_design/connection_table.md) auf „Absicherung“ und „Strombedarf“ in power_supply nachziehen.
  - **C2e · `hardware_design/`, Teil 2** (Sonnet, ca. 11.000 Wörter): [`actuators/`](../hardware_design/actuators/), [`display_and_controls/`](../hardware_design/display_and_controls/).
  - **C2f · `project/`, Teil 1** (Sonnet, ca. 7.000 Wörter): [overview](overview.md), [doc_rules](doc_rules.md), [review](review.md), [working_with_claude](working_with_claude.md), [translation_steps](translation_steps.md) und dieser Plan. `build.py` liest aus diesem Plan unter „Prioritäten“ die Tabelle „Hardware“ mit den Namen der Prioritäten: Überschrift und Tabelle so übersetzen, dass `build.py` sie findet, danach den Aufbauplan neu erzeugen. Die Vorlagen in working_with_claude bleiben deutsch (E137).
  - **C2g · [open_questions](open_questions.md)** (Sonnet, ca. 8.000 Wörter). Danach den Verweis der Verbindungstabelle auf „Früh am Prototyp testen“ nachziehen.
- **C3 · Entscheidungen** ([decisions](decisions.md), Opus). E- und V-Nummern bleiben gleich. In drei PRs: **C3a** E1–E100 (ca. 10.000 Wörter), **C3b** E101 bis zur letzten E-Nummer (ca. 8.000 Wörter), **C3c** die V-Nummern (ca. 7.000 Wörter).
- **C4 · Rest und Einstieg.**
  - **C4a · [Ausfallanalyse](../hardware_design/failure_analysis.md)** (Opus, ca. 8.000 Wörter).
  - **C4b · [`procurement/`](../hardware_design/procurement/)** (Sonnet, ca. 7.000 Wörter): Bestellliste, Preismatrix, dazu Texte und Spalten in `octopart/`, soweit `check_exports.py` sie nicht liest.
  - **C4c · Einstieg** (Opus): [README](../README.md), [`CLAUDE.md`](../CLAUDE.md), [`hardware_design/CLAUDE.md`](../hardware_design/CLAUDE.md), Überschrift und Einleitung von [`log.md`](../log.md) (E136). CLAUDE.md bekommt die Sprachregel aus E125. Die CLAUDE.md steuert jede Sitzung, deshalb Opus und ein besonders genaues Review.
- **C5 · Bezeichner** (Opus, Nutzer, 04.11.2026, E136). Was noch deutsche Wörter oder Kürzel trägt, an das Glossar anpassen: die Schlüssel in `connections.json` und `layout.json`, die Namen in `build.py`, `template.html` und `route.py` (z. B. `leitungen`, `extern`, `STECKBRETT_A`), die Kürzel der Bauteile im Layout (`UWP`, `HEIZ`, `DUENG`) und die Netznamen (`+24V_NEB`, `NEB_GND`, `HEIZ−`, `UWP−`). Die Netznamen stehen auch in [decisions](decisions.md), deshalb nach C3. Ob die Aufschriften an den Buchsen („NEBEL 24 V“, „HEIZER“, E80) englisch werden, ist eine eigene Entscheidung.

Teil C muss nicht ganz fertig sein, bevor Teil D beginnt.

### Teil D: Vorbereitung auf den Code

Alles, was hier neu entsteht, ist gleich englisch (E125).
- **D1 · Anforderungen sammeln,** eine Datei pro Komponente: Firmware, Watchdog, Backend, Web-App, Apple Home. Wo sie liegen, ist offen ([open_questions](open_questions.md), „Ort der Anforderungen“). Bisher stehen die Anforderungen verstreut: in [platform](../software_design/platform.md) („Was die Plattform können muss“), [firmware](../software_design/firmware/), [ux_design](../ux_design/), in den E-Nummern, in „Firmware implications“ der Verbindungstabelle und in den AA-Vorschlägen. Jede Anforderung bekommt:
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
| 3 | Vorhandene Hardware integrieren: Umwälzpumpe und Nebler | [circulation_pump](../hardware_design/actuators/circulation_pump.md), [fogger](../hardware_design/actuators/fogger.md) |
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
