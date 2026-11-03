---
type: einstieg
status: aktuell
description: Dateiliste des Konzepts in docs/konzept/, bis alle Dateien nach der Zielstruktur umgezogen sind (E128).
updated: 2026-11-02
---
# Die Dokumente

| Datei | Inhalt |
|---|---|
| [getting_started/overview.md](../../getting_started/overview.md) | Worum es geht, Leitprinzipien, das System auf einen Blick, wo das Projekt steht |
| [getting_started/glossary.md](../../getting_started/glossary.md) | Die wichtigsten Fachbegriffe, kurz erklärt |
| [software/architecture.md](../../software/architecture.md) | Schichtenmodell, Kommunikation, wo Daten liegen |
| [industrial_design/enclosure.md](../../industrial_design/enclosure.md) | Gehäuse und Kabelführung (Hinweise) |
| [hardware/overview.md](../../hardware/overview.md) | Grundsätze, Komponenten, Systemschema, Pin-Bilanz, passive Schutzmaßnahmen |
| [hardware/power_supply.md](../../hardware/power_supply.md) | Netzteil, Strombedarf, Absicherung |
| [software/firmware/](../../software/firmware/index.md) | Regelung, Tagesrhythmus, Modi, Diagnosen, Sicherheit, Ausfallszenarien |
| [ux_design/](../../ux_design/index.md) | Lokale Bedienung, Calm Tech, Alarmstufen, Eskalation |
| [software/apple_home.md](../../software/apple_home.md) | Matter-Anbindung, Licht, Aufwach-Automation |
| [software/platform.md](../../software/platform.md) | Backend, Web-App, Benachrichtigungen, Kosten |
| [project/decisions.md](../../project/decisions.md) | **Was wir entschieden und was wir verworfen haben, mit Begründung** |
| [project/open_questions.md](../../project/open_questions.md) | Offene Fragen, Prüfpunkte für den Prototyp, Ideen für später |
| [hardware/sensors/](../../hardware/sensors/index.md) | Erkenntnisse und gewählte Modelle pro Sensor, warum es keine pH-Sonde gibt. Angesehene Modelle und das alte pH-Konzept im Archiv |
| [hardware/actuators/](../../hardware/actuators/index.md) | Erkenntnisse und gewählte Modelle pro Aktor (ATO-Pumpe, CO2-Anlage, Kühlung mit dem AQ-75C). Der Heizer steht in [heating](../../hardware/actuators/heating.md), die angesehenen Pumpen im Archiv |
| [industrial_design/refill_tanks.md](../../industrial_design/refill_tanks.md) | Drop-in-Tanks für Osmosewasser und Dünger: Nespresso-Ventil, Eigenbau aus Acrylglas, Stückliste |
| [industrial_design/aquarium.md](../../industrial_design/aquarium.md) | Vorhandene Hardware (DOOA System Terra 30, Mistflow, Sol Stand G): technische Daten und was sie fürs Konzept bedeuten |
| [hardware/display_and_controls/led_matrix.md](../../hardware/display_and_controls/led_matrix.md) | RGB-Matrix Houkem P1.25 64×32: Daten, Schnittstelle, Ansteuerung, Pegel, Stromverbrauch, Prüfliste nach Ankunft |
| [hardware/watchdog_main_switch.md](../../hardware/watchdog_main_switch.md) | Sicherheitsabschaltung: Hauptschalter (high-side) und Watchdog (ATtiny85), wer wann abschaltet, Verhalten nach Neustart |
| [project/review.md](../../project/review.md) | Review-Prozess: Technik-Review in vier Schritten mit der Checkliste nach Fehlerklassen und wann Schritte wiederholt werden, Verweis auf den Doku-Review. Protokolle und Funde im Archiv |
| [hardware/display_and_controls/encoder.md](../../hardware/display_and_controls/encoder.md) | Encoder: gewähltes Modell Elma E33, Datenblattwerte, Einbau, Anschluss |
| [hardware/display_and_controls/buzzer.md](../../hardware/display_and_controls/buzzer.md) | Tongeber: Piezo statt Lautsprecher, Lautstärke, 12-V-Stufe als Option |
| [project/project_plan.md](../../project/project_plan.md) | Projektplan: agiles Vorgehen, Prioritäten für Hardware und Software, Stufenplan Temperatur |
| [hardware/actuators/heating.md](../../hardware/actuators/heating.md) | Heizung: gewählter Heizer (Nissō Super Mini 20 W), Einbau, Sicherheit, mitgeliefertes Netzteil, Wärmebedarf. Marktübersicht und Selbstbau-Recherche im Archiv |
| [project/working_with_claude.md](../../project/working_with_claude.md) | Arbeiten mit Claude: eine Aufgabe pro Chat, Vorlage für Aufgaben mit Bedingung für „fertig“, Effort-Stufe, wo Claude arbeitet (Cloud oder lokal) |
| [project/doc_rules.md](../../project/doc_rules.md) | Regeln für die Doku: drei Arten von Inhalt, Frontmatter, `index.md`, Änderungsprotokoll, Checkliste für den Doku-Review |
| [`../../hardware/connection_table.md`](../../hardware/connection_table.md) | **Verbindungstabelle:** jede Leitung, Pinzuordnung von ESP32, MCP23017 und ATtiny, alle Bauteilwerte, Bauteillisten pro Baugruppe |
| [`../../hardware/failure_analysis.md`](../../hardware/failure_analysis.md) | **Ausfallanalyse:** jedes Bauteil mit Ausfallarten, Folgen, Erkennung und Schutz, gemeinsame Ursachen, Maßnahmen |
| [`../../hardware/assembly_plan/`](../../hardware/assembly_plan/README.md) | **Aufbauplan:** interaktiver Plan mit allen Bauteilen und Leitungen und eine maschinenlesbare Netzliste, beides automatisch aus der Verbindungstabelle erzeugt |
| [`../../archive/`](../../archive/index.md) | **Archiv:** abgeschlossene Reviews, Vorbilder, Marktübersichten, einmalige Herleitungen. Nur lesen, wenn danach gefragt wird (E127) |
| [`../../log.md`](../../log.md) | **Änderungsprotokoll:** was sich wann geändert hat, das Neueste oben (E127) |

**Wenn du dir eine Frage zum zweiten Mal stellst:** Zuerst in `project/decisions.md` nachsehen.
