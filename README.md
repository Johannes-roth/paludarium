# Paludarium

Ein smartes Nano-Paludarium: ein Steuergerät um ein DOOA System Terra 30, das Temperatur, Nachfüllen, CO2, Dünger und Nebel selbstständig regelt, mit eigener Web-App und Anbindung an Apple Home.

Das Konzept steht, der Technik-Review ist abgeschlossen, und die Teile für die ersten Ausbaustufen sind bestellt. Als Nächstes kommt der Aufbau auf dem Breadboard. Wo das Projekt genau steht: [`getting_started/overview.md`](getting_started/overview.md), „Wo das Projekt steht“.

## Wo was liegt

| Ordner | Inhalt |
|---|---|
| [`getting_started/`](getting_started/index.md) | Projektübersicht mit Leitprinzipien, dem System auf einen Blick und dem Stand, dazu die Begriffe. **Einstieg: [`getting_started/overview.md`](getting_started/overview.md)** |
| [`project/`](project/index.md) | Entscheidungen, offene Fragen, Projektplan, Review, Regeln für die Doku und Arbeiten mit Claude |
| [`hardware/`](hardware/index.md) | Bauteile, Stromversorgung, Watchdog und Hauptschalter, Bestellung. [Verbindungstabelle](hardware/connection_table.md) (Pins, Leitungen, Bauteilwerte) und [Ausfallanalyse](hardware/failure_analysis.md), daraus erzeugt der interaktive [Aufbauplan](hardware/assembly_plan/README.md). Später der Schaltplan |
| [`software/`](software/index.md) | Was die Software tun soll, nur das Konzept: Architektur, Firmware, Plattform, Apple Home |
| [`ux_design/`](ux_design/index.md) | Bedienung am Gerät, Interaktionskonzept, Sounddesign, Alarme |
| [`industrial_design/`](industrial_design/index.md) | Gehäuse und Kabelführung, Vorratstanks, das Becken |
| [`archive/`](archive/index.md) | Abgeschlossene Reviews, Vorbilder, Marktübersichten, Herleitungen. Nur lesen, wenn danach gefragt wird |
| [`log.md`](log.md) | Änderungsprotokoll: was sich wann geändert hat, das Neueste oben |

Jeder Ordner hat eine `index.md` mit einem Satz zu jeder Datei.

Geplant, sobald die Umsetzung beginnt: ein eigener Hauptordner für den Code (E128, Name in Teil D des Umbaus), darin:

| Ordner | Inhalt |
|---|---|
| `firmware/` | Firmware für den ESP32-S3 |
| `watchdog/` | Programm für den ATtiny85 (externer Watchdog) |
| `backend/` | Backend der Plattform |
| `web/` | Web-App (PWA) |
| `shared/` | Schnittstellen zwischen Gerät, Backend und Web-App (Nachrichtenformate, API) |

## Versionen

- Der Tag **`stand-2026-10-26`** markiert das Konzept, wie es am 26.10.2026 aus dem claude.ai-Projekt ins Repo kam. Wer wissen will, was sich seitdem geändert hat, zum Beispiel durch den Review, vergleicht mit diesem Stand.
- Größere Änderungen am Konzept laufen über einen eigenen Branch und einen Pull Request, damit jede Kürzung vor dem Zusammenführen sichtbar ist.

## Für Claude

Projektkontext und Arbeitsregeln für Claude Code stehen in [`CLAUDE.md`](CLAUDE.md), für die Arbeit in `hardware/` zusätzlich in [`hardware/CLAUDE.md`](hardware/CLAUDE.md).
