# Änderungsprotokoll

Was sich in der Doku und den Hardware-Unterlagen wann geändert hat, das Neueste oben. Regeln und Format stehen in [00](docs/konzept/00_README.md), „Regeln für die Doku“ (E127). Warum etwas entschieden wurde, steht in [07](docs/konzept/07_entscheidungen.md), jede Zeile im Einzelnen im Git-Verlauf.

Die Einträge vor Umbau B1 stammen aus den alten Stand-Zeilen. Bisher sind die Stand-Zeilen von [00](docs/konzept/00_README.md) und [07](docs/konzept/07_entscheidungen.md) übernommen, die übrigen folgen im Umbau B4 und B5. Ein Punkt pro PR, bei einem PR über zwei Tage ein Punkt pro Tag.

## 2026-11-02

- **Geändert** (PR #B3NR, Umbau B3): [07](docs/konzept/07_entscheidungen.md) hat Frontmatter, seine Stand-Zeile steht jetzt hier. Ersetzte und geänderte Entscheidungen tragen am Anfang „Ersetzt durch E…“ bzw. „Geändert durch E…“, die neueren nennen die älteren, V-Einträge enden mit „Stattdessen E…“ (Form in [00](docs/konzept/00_README.md)). Begründung von E127 korrigiert, B3 und der Fund zu E127 in [08](docs/konzept/08_offene_fragen_und_ideen.md) abgehakt, neue Funde dort.
- **Archiviert** (PR #40, Umbau B2): Nach [`docs/archiv/`](docs/archiv/index.md) verschoben: [16](docs/archiv/16_vorbilder_drehbedienung.md) ganz, Protokolle und Funde aus [15](docs/konzept/15_review.md) (das Verfahren bleibt dort), angesehene Modelle aus [09](docs/konzept/09_sensorik.md), [10](docs/konzept/10_aktorik.md) und [19](docs/konzept/19_heizung.md), das alte pH-Konzept. Offene Punkte aus 15 vollständig in [08](docs/konzept/08_offene_fragen_und_ideen.md), „Review“, dort auch der neue Ort für Review-Funde (Regel 8 in [00](docs/konzept/00_README.md), [CLAUDE.md](CLAUDE.md), [18](docs/konzept/18_projektplan.md)). E127.
- **Geändert** (PR #39, Umbau B1): Neue Regeln für die Doku in [00](docs/konzept/00_README.md): drei Arten von Inhalt, Frontmatter (zuerst nur in 00), `index.md` pro Ordner, dieses Änderungsprotokoll, Checkliste für den Doku-Review (aus [15](docs/konzept/15_review.md) verschoben). Neu [`docs/archiv/`](docs/archiv/index.md), E127, V79 und V80 in [07](docs/konzept/07_entscheidungen.md). B1 in [08](docs/konzept/08_offene_fragen_und_ideen.md) abgehakt, Verweise in [18](docs/konzept/18_projektplan.md) und [CLAUDE.md](CLAUDE.md) angepasst.
- **Entschieden** (PR #38): Arbeitsweise mit Claude Code (E126) in [07](docs/konzept/07_entscheidungen.md): Bedingung für „fertig“, ganze Schritte, Werkzeuge. [00](docs/konzept/00_README.md): neue Datei [20](docs/konzept/20_arbeiten_mit_claude.md) (Arbeiten mit Claude) in die Dateiliste aufgenommen.
- **Entschieden** (PR #37): Inhalte des Repos auf Englisch, Gespräche auf Deutsch, Übersetzung als Teil C des Umbaus (E125) in [07](docs/konzept/07_entscheidungen.md). [00](docs/konzept/00_README.md), „Wo das Projekt steht“: Umbau in Teil B bis D.

## 2026-11-01

- **Geändert** (PR #36, Umbau A4): [00](docs/konzept/00_README.md), „Wo das Projekt steht“: bestellt, Technik-Review abgeschlossen, Umbau Teil A erledigt.
- **Entschieden** (PR #33, Umbau A1): Funde aus dem Review ([Archiv](docs/archiv/15_review_protokoll.md)) in [07](docs/konzept/07_entscheidungen.md): neu E124 (Wartung unterdrückt nur die passenden Alarme, ein Leck kommt immer durch), E65: Nebler im Bauteiltest ohne Messwert, Nachträge in E8, E41, E49, E77, E89, E90 und E99.
- **Entschieden** (PR #32): Aus dem zweiten Blick auf die Ausfallanalyse ([Archiv](docs/archiv/15_review_protokoll.md), AA-02, AA-14) in [07](docs/konzept/07_entscheidungen.md): E122 (Steuerleitung der D4184 einadrig) und E123 (Stiftleiste des INA219 mit Hinweis).

## 2026-10-31

- **Entschieden** (PR #30): Bei der Bestellung (Schlusscheck der Bestellliste, [Archiv](docs/archiv/15_review_protokoll.md)) in [07](docs/konzept/07_entscheidungen.md): E120 (Encoder E33-VT6C2 mit 32 Rasten), E121 (Piezo PUI Audio AT-2440-TWT-R), Nachtrag zu E118 (Board mit Antennenbuchse), Hinweise in E12, E68 und E91.

## 2026-10-30

- **Entschieden** (PR #28): [07](docs/konzept/07_entscheidungen.md): E118 (Board vorerst als Nachbau N16R8, kein Original lieferbar) und E119 (RTC Adafruit DS3231 statt DFR0821), Nachtrag zu V72.
- **Entschieden** (PR #24): [07](docs/konzept/07_entscheidungen.md): E117 (Encoder Elma E33 gleich mit der ersten Bestellung, auch auf dem Breadboard), Entscheidung vom 28.10.2026, nachgetragen.

## 2026-10-29

- **Entschieden** (PR #23): Schritt 4 des Technik-Reviews ([Archiv](docs/archiv/15_review_protokoll.md)) in [07](docs/konzept/07_entscheidungen.md): neu E114 (Flashen über USB nur ohne ATtiny, Lebenszeichen und WLAN-Update früh in der Firmware), E115 (Überstrom am Nebler schaltet ihn ab), E116 (Matrix ohne 3,3 V, Restrisiko akzeptiert), V73–V77, Hinweis in E109. Im Review von PR #23 danach: Bedienhinweis zu E116 lässt die Umwälzpumpe laufen, in E115 zählt der Anschlag des Messbereichs als Überstrom und die Begründung ist korrigiert (5-A-Grenze von U11 nur beim Hochsetzen), E114 ATtiny nur stromlos umstecken, neu V78.
- **Entschieden** (PR #20, zweiter Tag): Review von PR #20 ([Archiv](docs/archiv/15_review_protokoll.md), „Review von PR #20“) in [07](docs/konzept/07_entscheidungen.md): Board nur noch N8R8 (E108, neu V72), CO2-Rückmeldung wird immer geprüft (E102, E110), Watchdog: Lebenszeichen setzt nie aus, 3 s bis die Freigabe wegfällt (E111), Leck-Seite mit „Nebler stoppen“ (E110), neu E113: Alarme erklären sich selbst.

## 2026-10-28

- **Entschieden** (PR #20, erster Tag): Schritt 3 des Technik-Reviews ([Archiv](docs/archiv/15_review_protokoll.md)) in [07](docs/konzept/07_entscheidungen.md): neu E108 (Board N16R8 oder N8R8, neue Pinzuordnung, zweiter I²C-Bus fest), E109 (Strommessung Nebler und Umwälzpumpe), E110 (Abschaltungen nehmen den Nebler nicht unnötig mit), E111 (Watchdog startet erst nach ca. 30 s neu), E112 (SUP53P06-20-E3 statt des abgekündigten IPP120P04P4L-03), V70, V71. Kurze Hinweise in E41, E43, E44, E45, E59, E77, E79, E89, E90, E96, E97, E100, E101, E102, V68 (neu bewertet).
- **Geändert** (PR #19): [07](docs/konzept/07_entscheidungen.md): E90 ergänzt, HUB75-Pin 8 gemessen, ist GND.
- **Geändert** (PR #17): [07](docs/konzept/07_entscheidungen.md): E104 ergänzt, Pflanzen zählen wie die Tiere.
- **Entschieden** (PR #16): Weg zur Bestellung, Doku-Review beim Umbau des Repos (E107) in [07](docs/konzept/07_entscheidungen.md). [00](docs/konzept/00_README.md), „Wo das Projekt steht“: Weg zur Bestellung.
- **Neu** (PR #14): [00](docs/konzept/00_README.md): [Aufbauplan](hardware/aufbauplan/README.md) in die Dateiliste aufgenommen.
- **Entschieden** (PR #13): [Ausfallanalyse](hardware/ausfallanalyse.md) angelegt, Schritt 2 des Technik-Reviews, in [00](docs/konzept/00_README.md) aufgenommen. Daraus in [07](docs/konzept/07_entscheidungen.md): E100–E103 (zweiter I²C-Bus als erste Verwendung freier Pins, Rückmeldung des Hauptschalters mit Selbsttest, Rückmeldung des CO2-Schalters, Absicherung der Abgänge nach außen), alle von Claude gewählt, E48 und E97 angepasst, V67 (Pumpen-Buck über EN schalten, in der alten Stand-Zeile bei E86–E98 genannt). Review der Ausfallanalyse mit dem Nutzer: E100–E103 bestätigt und vereinfacht, neue Regel für Maßnahmen (E104), feste Obergrenze der Wassertemperatur (E105), Notbetrieb und Schutzdiode verworfen (V68, V69). Danach präzisiert: Obergrenze schaltet den Hauptschalter nicht aus, solange gekühlt wird, und sperrt den Nebler nie (E105), neu E106 (klemmendes Peltier über den Kühlkörperfühler), CO2-Prüfung klarer formuliert (E102).
- **Entschieden** (PR #12): [07](docs/konzept/07_entscheidungen.md): Steckerregel (E99): erst mit mitgelieferten Kabeln aufbauen, nach den Tests abgehende Kabel auf JST-XH, an gekauften Teilen nichts abschneiden (V66). E95 angepasst: Umwälzpumpe mit JST-XH statt Schraubklemme.
- **Entschieden** (PR #11): [Verbindungstabelle](hardware/verbindungstabelle.md) angelegt, Schritt 1 des Technik-Reviews, in [00](docs/konzept/00_README.md) aufgenommen. Daraus in [07](docs/konzept/07_entscheidungen.md) E86–E98, alle von Claude gewählt, Bestätigung im PR: Leistungspfade und Masse (E86), Hauptschalter-Beschaltung und sanftes Einschalten (E87), ATtiny-Pins (E88), Pinzuordnung (E89), Matrix-Anschluss (E90), Encoder und Piezo (E91), Füllstand mit Schottky-Diode (E92, V62), Lichtsensor-Modul (E93), Pull-down an den D4184 (E94), Umwälzpumpe mit Pull-up auf 5 V (E95, V63), Dosierpumpen high-side (E96, V64), ein Heizer-Gate und Peltier in Stufe 3 (E97, V65), Lüfter (E98). E42, E58, E83 und E85 angepasst.

## 2026-10-27

- **Entschieden** (PR #10): [07](docs/konzept/07_entscheidungen.md): Verwechslungsschutz der 12-V-Ausgänge durch Beschriftung (E80), Netzteil-Anschluss GST220A12-R7B mit Einbaubuchse KPJX-PM-4S (E81, V59, V60), BC547 statt 2N7000 (E82, V61; E43, E74 und E77 angepasst), MCP23017 an 3,3 V, Pull-ups auf 3,3 V (E83), RTC DFR0821 (DS3232) und Freilaufdiode 1N4007 (E84), Piezo zunächst an 5 V, 12-V-Stufe als Option, Arduino Uno als Programmer (E85). Zusammengeführt am 28.10.2026.
- **Entschieden** (PR #9): [07](docs/konzept/07_entscheidungen.md): Bauform „Rucksack“ hinter dem Becken, die Elektronik liegt nicht mehr über der Wasserlinie (E78). Ein Leckagesensor im Boden des Rucksacks, Adafruit 4965, gezielte Reaktion statt Hauptschalter (E79, V57, V58).
- **Entschieden** (PR #8): [07](docs/konzept/07_entscheidungen.md): Hauptschalter Infineon IPP120P04P4L-03 ohne Kühlkörper statt IRF4905 mit Kühlkörper (E77, V56), E43 angepasst.
- **Entschieden** (PR #7): [07](docs/konzept/07_entscheidungen.md): Umwälzpumpe flintronic D1 (JYC-D1022) statt der DOOA-Originalpumpe (E76). Fehlte in der alten Stand-Zeile, nachgetragen aus dem Git-Verlauf.
- **Entschieden** (PR #6): [07](docs/konzept/07_entscheidungen.md): eigene Versorgung des Watchdogs und Schutzbeschaltung (E74, V54), Rückmeldung und Freigabe zwischen Watchdog und ESP32, Sperre übersteht Stromausfall (E75, V55).
- **Entschieden** (PR #5): [07](docs/konzept/07_entscheidungen.md): Boost-Wandler Pololu U3V50F24 (E73, V53).
- **Entschieden** (PR #4): [07](docs/konzept/07_entscheidungen.md): fertiger 12-V-Heizer statt selbst gebauter Heizpatrone (E71, V51, V52), V6 und V20 angepasst, Umsetzung in Stufen (E72). [00](docs/konzept/00_README.md): neue Dateien [18](docs/konzept/18_projektplan.md) (Projektplan) und [19](docs/konzept/19_heizung.md) (Heizung), Heizer statt Heizpatrone.

## 2026-10-26

- **Entschieden** (PR #3): [07](docs/konzept/07_entscheidungen.md): Leitwertsensor Atlas (E69), Temperatur nur zweifach (E70), V49, V50.
- **Entschieden** (PR #2): Encoder Elma E33 gewählt (E68, V47, V48) in [07](docs/konzept/07_entscheidungen.md). [00](docs/konzept/00_README.md): neue Datei [17](docs/konzept/17_encoder.md).
- **Entschieden** (PR #1): Encoder oben (E67) in [07](docs/konzept/07_entscheidungen.md). [00](docs/konzept/00_README.md): Datei [16](docs/archiv/16_vorbilder_drehbedienung.md) (Vorbilder für die Drehbedienung) aufgenommen.
- **Entschieden** (ohne PR, Übernahme aus dem claude.ai-Projekt, Tag `stand-2026-10-26`): Interaktionskonzept am Gerät in [07](docs/konzept/07_entscheidungen.md) (E59–E66, V41–V46), E12, E56 und E57 angepasst. [00](docs/konzept/00_README.md): Schichtenbild an E12 und E59 angepasst, Projektstand und Begriffe ergänzt.
