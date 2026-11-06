# Paludarium

Ein smartes Nano-Paludarium: ein Steuergerät um ein DOOA System Terra 30, das Temperatur, Nachfüllen, CO2, Dünger und Nebel selbstständig regelt, mit eigener Web-App und Anbindung an Apple Home.

Wo das Projekt steht und was als Nächstes kommt: [`project/overview.md`](project/overview.md#where-the-project-stands), „Where the project stands“.

## Wo was liegt

| Ordner | Inhalt |
|---|---|
| [`project/`](project/) | Projektübersicht mit Leitprinzipien, dem System auf einen Blick und dem Stand, Glossar, Entscheidungen, offene Fragen, Projektplan, Review, Regeln für die Doku und Arbeiten mit Claude. **Einstieg: [`project/overview.md`](project/overview.md)** |
| [`hardware_design/`](hardware_design/) | Bauteile, Stromversorgung, Watchdog und Hauptschalter. [Verbindungstabelle](hardware_design/connection_table.md) (Pins, Leitungen, Bauteilwerte) mit dem daraus erzeugten interaktiven [Aufbauplan](hardware_design/assembly_plan/README.md), [Ausfallanalyse](hardware_design/failure_analysis.md). Später der Schaltplan. Der Einkauf liegt in [`procurement/`](hardware_design/procurement/): [Bestellliste](hardware_design/procurement/order_list.md), [Preismatrix](hardware_design/procurement/price_matrix.md) und Octopart-Exporte |
| [`software_design/`](software_design/) | Was die Software tun soll, nur das Konzept: Architektur, Firmware, Plattform, Apple Home |
| [`ux_design/`](ux_design/) | Bedienung am Gerät, Interaktionskonzept, Sounddesign, Alarme |
| [`industrial_design/`](industrial_design/) | Gehäuse und Kabelführung, Vorratstanks, das Becken |
| [`tools/`](tools/README.md) | Prüfskripte für das Repo, zuerst für die Übersetzung in Teil C: Zeilenvergleich, Begriffe aus dem Glossar, deutsche Reste, Links, Netzliste (E137) |
| [`archive/`](archive/) | Abgeschlossene Reviews, Vorbilder, Marktübersichten, Herleitungen. Nur lesen, wenn danach gefragt wird |
| [`log.md`](log.md) | Änderungsprotokoll: was sich wann geändert hat, das Neueste oben |

Was in einer Datei steht, zeigt die `description` oben in der Datei (Frontmatter, auf GitHub als kleine Tabelle über dem Text). Eine `index.md` pro Ordner gibt es nicht ([doc_rules](project/doc_rules.md#overview-without-indexmd), E132).

Die Ordner auf `_design` beschreiben den Entwurf: was gebaut wird und warum. Geplant, sobald die Umsetzung beginnt: der Code im Hauptordner `src/` (E133), darin:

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

Projektkontext und Arbeitsregeln für Claude Code stehen in [`CLAUDE.md`](CLAUDE.md), für die Arbeit in `hardware_design/` zusätzlich in [`hardware_design/CLAUDE.md`](hardware_design/CLAUDE.md).
