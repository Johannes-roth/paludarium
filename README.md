# Paludarium

Ein smartes Nano-Paludarium: ein Steuergerät um ein DOOA System Terra 30, das Temperatur, Nachfüllen, CO2, Dünger und Nebel selbstständig regelt, mit eigener Web-App und Anbindung an Apple Home.

Das Konzept steht, der Technik-Review ist abgeschlossen, und die Teile für die ersten Ausbaustufen sind bestellt. Als Nächstes kommt der Aufbau auf dem Breadboard. Wo das Projekt genau steht: [`00_README.md`](docs/konzept/00_README.md), „Wo das Projekt steht“.

## Wo was liegt

| Ordner | Inhalt |
|---|---|
| [`docs/konzept/`](docs/konzept/00_README.md) | Das Konzept. **Einstieg: [`00_README.md`](docs/konzept/00_README.md)** |
| [`docs/quellen/`](docs/quellen/) | Herstelleranleitungen, Datenblätter, Fotos |
| [`hardware/`](hardware/verbindungstabelle.md) | [Verbindungstabelle](hardware/verbindungstabelle.md) (Pins, Leitungen, Bauteilwerte) und [Ausfallanalyse](hardware/ausfallanalyse.md), daraus erzeugt der interaktive [Aufbauplan](hardware/aufbauplan/README.md). Später Schaltplan und Gehäuse |

Geplant, sobald die Umsetzung beginnt:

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

Projektkontext und Arbeitsregeln für Claude Code stehen in [`CLAUDE.md`](CLAUDE.md).
