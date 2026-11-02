# Smartes Nano-Paludarium – Projektübersicht

*Stand: 2. November 2026. Neue Datei 20 (Arbeiten mit Claude, E126). Davor am selben Tag: „Wo das Projekt steht“: Umbau in Teil B bis D (E125). Davor 1. November 2026: „Wo das Projekt steht“: bestellt, Technik-Review abgeschlossen, Umbau Teil A erledigt. Davor 28.10.: „Wo das Projekt steht“: Weg zur Bestellung (E107). Davor: Aufbauplan ergänzt (`hardware/aufbauplan/`). Verbindungstabelle und Ausfallanalyse angelegt (`hardware/`), Schritte 1 und 2 des Technik-Reviews. Vorher 27.10.: Neue Dokumente 18 (Projektplan, E72) und 19 (Heizung), Heizer statt Heizpatrone (E71). Vorher 26.10.: Schichtenbild an E12/E59 angepasst, Projektstand und Begriffe ergänzt, Dokument 16 (Vorbilder für die Drehbedienung) aufgenommen. Encoder gewählt, neue Datei 17.*

## Worum es geht

Ein vollautomatisiertes Nano-Paludarium (Wasser- und Landteil) im Schlafzimmer. Es hält die Wassertemperatur bei ca. 22 °C, füllt verdunstetes Wasser nach (ATO), dosiert CO2 und Dünger und erzeugt Nebel. Es soll **allein zuverlässig funktionieren** und gleichzeitig ein **vernetztes Smart Device** sein: mit eigener Plattform für Logging, Protokoll und Erinnerungen und mit Anbindung an Apple Home.

Motivation: Auf dem Markt gibt es nur Einzellösungen (ATO hier, Dosierpumpe da), die nichts voneinander wissen. Dieses Gerät kennt alles gleichzeitig. Außerdem ist es ein Lernprojekt: Vibe-Coding, Hardware, 3D-Druck.

Das Gerät wird um ein vorhandenes Becken gebaut: **DOOA System Terra 30** (30 × 30 × 40 cm, ca. 10 L, Filter hinter der Rückwand) mit Mistflow-Nebler und Sol-Stand-G-Leuchte. Details in [12_bestand_dooa.md](12_bestand_dooa.md).

## Die Leitprinzipien

Diese Prinzipien stehen über allen Einzelentscheidungen. Wenn später eine neue Frage auftaucht, sollte die Antwort zu ihnen passen.

1. **Die Tiere hängen von nichts ab außer dem Gerät.** Alles Lebenswichtige läuft lokal. WLAN, Apple Home und Cloud bringen nur Komfort (*graceful degradation*).
2. **Das Gerät hat immer das letzte Wort.** Apple Home und Plattform äußern Wünsche, das Gerät prüft sie gegen seine eigenen Grenzen.
3. **Sichere Zustände werden in Hardware festgelegt**, nicht in Software. Für die gefährlichsten Fehler gibt es eine Barriere außerhalb der Firmware. Sicher heißt meist „aus“, bei der Umwälzpumpe als Lebenserhaltung aber „an“ (E5, E58).
4. **Nach einem Fehler wird nichts nachgeholt.** Neustart in einen definierten Zustand, dann normal weiter.
5. **Calm Tech.** Dunkel und still ist der Normalzustand. Das System wird nur so laut, wie es die Lage erfordert, und eskaliert schrittweise.
6. **So wenige Dienste wie möglich.** Jeder Account, jedes Abo und jeder Fremddienst ist eine zusätzliche Fehlerquelle.
7. **Reasonable bleiben.** Die realistischen Fehler abfangen, kein Atomkraftwerk bauen.

## Das System auf einen Blick

```
┌──────────────────────────────────────────────────────────────┐
│ SCHICHT 3 · CLOUD-PLATTFORM (Komfort, Gedächtnis)            │
│ Backend: Messwert-Historie, Ereignisprotokoll, Erinnerungen, │
│ Einstellungen, Wächter (Heartbeat), Push-Nachrichten         │
│ Web-App (PWA) auf iPhone & iPad                              │
└───────────────▲──────────────────────────────────────────────┘
                │ Gerät baut Verbindung von innen nach außen auf
┌───────────────┴──────────────────────────────────────────────┐
│ SCHICHT 2 · HEIMNETZ (Koordination, lokal)                   │
│ Apple TV als Home-Hub · Matter über WLAN                     │
│ iPhone-Aufwach-Automation · Matter-Steckdose (Beckenlicht)   │
└───────────────▲──────────────────────────────────────────────┘
                │ Matter
┌───────────────┴──────────────────────────────────────────────┐
│ SCHICHT 1 · GERÄT (Leben, autark)                            │
│ ESP32 · Regelung · Sicherheitsregeln · Diagnosen · RTC       │
│ LED-Matrix, Encoder mit Druckfunktion, Piezo                 │
│ Externer Watchdog + Hauptschalter · Thermostat im Heizer     │
└───────────────▲──────────────────────────────────────────────┘
                │ 12 V
        Externes Tischnetzteil (hinter dem Schrank)
```

Fällt Schicht 3 aus, fehlen Statistik und Erinnerungen. Fällt Schicht 2 aus, steuert man am Gerät selbst und das Licht schaltet nicht automatisch. Den Tieren passiert in keinem Fall etwas.

## Wo das Projekt steht

- **Konzept:** Die Hardware-Komponenten sind gewählt, die Teile für Prio 1–4 sind bestellt (31.10.2026, [Bestellliste](../../hardware/bestellliste.md)). Das Interaktionskonzept am Gerät steht (E59–E66).
- **Vorgehen:** agil in Stufen (E72). Reihenfolge und Prioritäten stehen in [18](18_projektplan.md), Heizen und Kühlen kommen zuletzt.
- **Technik-Review abgeschlossen** ([15](15_review.md)): [Verbindungstabelle](../../hardware/verbindungstabelle.md), [Ausfallanalyse](../../hardware/ausfallanalyse.md), Checkliste nach Fehlerklassen und zweiter Blick von außen. Teil A des Umbaus (Funde aus 15 in den Dateien abarbeiten) ist am 01.11.2026 erledigt.
- **Als Nächstes:** Aufbau auf dem Breadboard, beginnend mit dem Display ([18](18_projektplan.md)). Vor dem ersten Code: die offenen Vorschläge aus dem zweiten Blick entscheiden, Teil B des Umbaus (Struktur) und Teil D (Vorbereitung auf den Code), dazwischen Teil C (Übersetzung ins Englische, E125). Plan in [08](08_offene_fragen_und_ideen.md), „Review“ und „Umbau des Repos“.
- **Größte offene Entscheidung für die Umsetzung:** der Backend-Dienst ([06](06_plattform.md)). Alle übrigen offenen Fragen stehen in [08](08_offene_fragen_und_ideen.md).

## Die Dokumente

| Datei | Inhalt |
|---|---|
| [01_architektur.md](01_architektur.md) | Schichtenmodell, Kommunikation, wo Daten liegen |
| [02_hardware.md](02_hardware.md) | Komponenten, Netzteil, Füllstand, Schema |
| [03_firmware_und_betrieb.md](03_firmware_und_betrieb.md) | Regelung, Tagesrhythmus, Modi, Diagnosen, Sicherheit, Ausfallszenarien |
| [04_bedienung_und_alarme.md](04_bedienung_und_alarme.md) | Lokale Bedienung, Calm Tech, Alarmstufen, Eskalation |
| [05_apple_home.md](05_apple_home.md) | Matter-Anbindung, Licht, Aufwach-Automation |
| [06_plattform.md](06_plattform.md) | Backend, Web-App, Benachrichtigungen, Kosten |
| [07_entscheidungen.md](07_entscheidungen.md) | **Was wir entschieden und was wir verworfen haben, mit Begründung** |
| [08_offene_fragen_und_ideen.md](08_offene_fragen_und_ideen.md) | Offene Fragen, Prüfpunkte für den Prototyp, Ideen für später |
| [09_sensorik.md](09_sensorik.md) | Recherche-Erkenntnisse und angesehene Modelle pro Sensor, Archiv des veralteten pH-Konzepts |
| [10_aktorik.md](10_aktorik.md) | Recherche-Erkenntnisse und angesehene Modelle pro Aktor (Pumpen, später Ventil, Nebler, Peltier). Der Heizer steht in 19 |
| [11_vorratstanks.md](11_vorratstanks.md) | Drop-in-Tanks für Osmosewasser und Dünger: Nespresso-Ventil, Eigenbau aus Acrylglas, Stückliste |
| [12_bestand_dooa.md](12_bestand_dooa.md) | Vorhandene Hardware (DOOA System Terra 30, Mistflow, Sol Stand G): technische Daten und was sie fürs Konzept bedeuten |
| [13_led_matrix.md](13_led_matrix.md) | RGB-Matrix Houkem P1.25 64×32: Daten, Schnittstelle, Ansteuerung, Pegel, Stromverbrauch, Prüfliste nach Ankunft |
| [14_watchdog_hauptschalter.md](14_watchdog_hauptschalter.md) | Sicherheitsabschaltung: Hauptschalter (high-side) und Watchdog (ATtiny85), wer wann abschaltet, Verhalten nach Neustart |
| [15_review.md](15_review.md) | Review-Prozess: Technik-Review (Verbindungstabelle, Ausfallanalyse, Checkliste) und Doku-Review, gesammelte Funde |
| [16_vorbilder_drehbedienung.md](16_vorbilder_drehbedienung.md) | Vorbilder für die Drehbedienung: Nest-Thermostat (Menüarchitektur, Screens, Entwicklung), iPod, Apple Watch, Surface Dial, Abgleich mit E59–E67 |
| [17_encoder.md](17_encoder.md) | Encoder: gewähltes Modell Elma E33, Datenblattwerte, Einbau, Anschluss |
| [18_projektplan.md](18_projektplan.md) | Projektplan: agiles Vorgehen, Prioritäten für Hardware und Software, Stufenplan Temperatur |
| [19_heizung.md](19_heizung.md) | Heizung: gewählter Heizer (Nissō Super Mini 20 W), Einbau, Sicherheit, mitgeliefertes Netzteil, Wärmebedarf, Marktübersicht und Selbstbau-Recherche |
| [20_arbeiten_mit_claude.md](20_arbeiten_mit_claude.md) | Arbeiten mit Claude: eine Aufgabe pro Chat, Vorlage für Aufgaben mit Bedingung für „fertig“, Effort-Stufe, wo Claude arbeitet (Cloud oder lokal) |
| [`../../hardware/verbindungstabelle.md`](../../hardware/verbindungstabelle.md) | **Verbindungstabelle:** jede Leitung, Pinzuordnung von ESP32, MCP23017 und ATtiny, alle Bauteilwerte, Bauteillisten pro Baugruppe |
| [`../../hardware/ausfallanalyse.md`](../../hardware/ausfallanalyse.md) | **Ausfallanalyse:** jedes Bauteil mit Ausfallarten, Folgen, Erkennung und Schutz, gemeinsame Ursachen, Maßnahmen |
| [`../../hardware/aufbauplan/`](../../hardware/aufbauplan/README.md) | **Aufbauplan:** interaktiver Plan mit allen Bauteilen und Leitungen und eine maschinenlesbare Netzliste, beides automatisch aus der Verbindungstabelle erzeugt |
| `quellen/` | Unterlagen von außen: Herstelleranleitungen (DOOA), Datenblatt des Matrix-Treiberchips, Fotos |

**Wenn du dir eine Frage zum zweiten Mal stellst:** Zuerst in `07_entscheidungen.md` nachsehen.

## Regeln für die Doku

Das Konzept wächst organisch über viele Gespräche. Damit es übersichtlich bleibt (E47):

1. **Jede Information hat genau einen Ort.** Andere Dateien verlinken dorthin, statt zu wiederholen.
2. **Offene Fragen stehen nur in [08](08_offene_fragen_und_ideen.md)**, Prüfpunkte für den Prototyp ebenfalls. Themendateien verlinken dorthin.
3. **Entscheidungen stehen in [07](07_entscheidungen.md)** mit E-Nummer, Ablehnungen mit V-Nummer und Begründung. Themendateien beschreiben den aktuellen Stand und nennen die Nummern.
4. **Überholtes wird gelöscht oder klar als „verworfen“ markiert**, nicht stehen gelassen. Die Begründung steht in 07.
5. **Wird eine Themendatei zu lang oder ein Thema groß**, bekommt es eine eigene Datei mit fortlaufender Nummer und einen Eintrag in der Tabelle oben.
6. **Stand-Datum** oben in der Datei bei jeder größeren Änderung aktualisieren.
7. **Fachbegriffe** beim ersten Auftreten in einer Datei kurz erklären.
8. Funde, die gegen diese Regeln verstoßen, werden in [15](15_review.md) gesammelt und beim Doku-Review abgearbeitet.

## Begriffe

Die wichtigsten Fachbegriffe dieser Übersicht, kurz erklärt:

| Begriff | Bedeutung |
|---|---|
| ATO | *Auto Top-Off:* füllt verdunstetes Wasser automatisch aus einem Vorratstank nach |
| ESP32 | Kleiner, günstiger Mikrocontroller mit WLAN, das „Gehirn“ des Geräts |
| RTC | *Real-Time Clock:* Uhr mit eigener Batterie, läuft auch ohne Strom und Internet weiter |
| Matter | Offener Smart-Home-Standard, über den das Gerät mit Apple Home spricht |
| Home-Hub | Gerät, das Apple-Home-Automationen zu Hause ausführt, hier ein Apple TV |
| Watchdog | Kleiner Aufpasser-Chip: Meldet sich die Firmware nicht mehr, schaltet er die Lasten ab und startet neu |
| Hauptschalter | Elektronischer Schalter vor den kritischen Lasten, nur an, wenn ESP32 und Watchdog zustimmen |
| Thermostat im Heizer | Der Heizer schaltet sich bei ca. 26 °C selbst ab, ganz ohne unsere Software. Eine grobe zweite Grenze gegen zu warmes Wasser |
| Encoder | Drehknopf mit Rasten, hier auch drückbar, das einzige Bedienelement am Gerät |
| Piezo | Kleiner Tongeber für Bedienungstöne und Alarme |
| Backend | Server-Teil der Plattform: Datenbank, Logik, Push-Nachrichten |
| Web-App (PWA) | Webseite, die sich auf dem Home-Bildschirm wie eine App verhält |
| Heartbeat / Wächter | Das Gerät meldet sich regelmäßig; bleibt die Meldung aus, schlägt der Wächter im Backend Alarm |
