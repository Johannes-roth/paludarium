# Änderungsprotokoll

Was sich in der Doku und den Hardware-Unterlagen wann geändert hat, das Neueste oben. Regeln und Format stehen in [00](docs/konzept/00_README.md), „Regeln für die Doku“ (E127). Warum etwas entschieden wurde, steht in [07](docs/konzept/07_entscheidungen.md), jede Zeile im Einzelnen im Git-Verlauf.

Die Einträge vor Umbau B1 stammen aus den alten Stand-Zeilen. Bisher ist nur die Stand-Zeile von [00](docs/konzept/00_README.md) übernommen, die übrigen folgen im Umbau B3 bis B5.

## 2026-11-02

- **Archiviert** (PR #40, Umbau B2): Nach [`docs/archiv/`](docs/archiv/index.md) verschoben: [16](docs/archiv/16_vorbilder_drehbedienung.md) ganz, Protokolle und Funde aus [15](docs/konzept/15_review.md) (das Verfahren bleibt dort), angesehene Modelle aus [09](docs/konzept/09_sensorik.md), [10](docs/konzept/10_aktorik.md) und [19](docs/konzept/19_heizung.md), das alte pH-Konzept. Offene Punkte aus 15 vollständig in [08](docs/konzept/08_offene_fragen_und_ideen.md), „Review“, dort auch der neue Ort für Review-Funde (Regel 8 in [00](docs/konzept/00_README.md), [CLAUDE.md](CLAUDE.md), [18](docs/konzept/18_projektplan.md)). E127.
- **Geändert** (PR #39, Umbau B1): Neue Regeln für die Doku in [00](docs/konzept/00_README.md): drei Arten von Inhalt, Frontmatter (zuerst nur in 00), `index.md` pro Ordner, dieses Änderungsprotokoll, Checkliste für den Doku-Review (aus [15](docs/konzept/15_review.md) verschoben). Neu [`docs/archiv/`](docs/archiv/index.md), E127, V79 und V80 in [07](docs/konzept/07_entscheidungen.md). B1 in [08](docs/konzept/08_offene_fragen_und_ideen.md) abgehakt, Verweise in [18](docs/konzept/18_projektplan.md) und [CLAUDE.md](CLAUDE.md) angepasst.
- **Neu** (PR #38): [00](docs/konzept/00_README.md): neue Datei [20](docs/konzept/20_arbeiten_mit_claude.md) (Arbeiten mit Claude, E126) in die Dateiliste aufgenommen.
- **Geändert** (PR #37): [00](docs/konzept/00_README.md), „Wo das Projekt steht“: Umbau in Teil B bis D (E125).

## 2026-11-01

- **Geändert** (PR #36, Umbau A4): [00](docs/konzept/00_README.md), „Wo das Projekt steht“: bestellt, Technik-Review abgeschlossen, Umbau Teil A erledigt.

## 2026-10-28

- **Geändert** (PR #16): [00](docs/konzept/00_README.md), „Wo das Projekt steht“: Weg zur Bestellung (E107).
- **Neu** (PR #14): [00](docs/konzept/00_README.md): [Aufbauplan](hardware/aufbauplan/README.md) in die Dateiliste aufgenommen.
- **Neu** (PR #13): [00](docs/konzept/00_README.md): [Ausfallanalyse](hardware/ausfallanalyse.md) angelegt, Schritt 2 des Technik-Reviews.
- **Neu** (PR #11): [00](docs/konzept/00_README.md): [Verbindungstabelle](hardware/verbindungstabelle.md) angelegt, Schritt 1 des Technik-Reviews.

## 2026-10-27

- **Neu** (PR #4): [00](docs/konzept/00_README.md): neue Dateien [18](docs/konzept/18_projektplan.md) (Projektplan, E72) und [19](docs/konzept/19_heizung.md) (Heizung), Heizer statt Heizpatrone (E71).

## 2026-10-26

- **Neu** (PR #2): [00](docs/konzept/00_README.md): Encoder gewählt, neue Datei [17](docs/konzept/17_encoder.md).
- **Neu** (PR #1): [00](docs/konzept/00_README.md): Datei [16](docs/archiv/16_vorbilder_drehbedienung.md) (Vorbilder für die Drehbedienung) aufgenommen.
- **Geändert** (ohne PR, Übernahme aus dem claude.ai-Projekt, Tag `stand-2026-10-26`): [00](docs/konzept/00_README.md): Schichtenbild an E12 und E59 angepasst, Projektstand und Begriffe ergänzt.
