---
type: einstieg
status: aktuell
description: Einstieg ins Konzept mit Leitprinzipien, Systemüberblick, Stand des Projekts, Dateiliste und Regeln für die Doku.
updated: 2026-11-02
decisions: [E1, E2, E5, E6, E9, E14, E25, E47, E58, E127, E129]
---
# Smartes Nano-Paludarium – Projektübersicht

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
- **Technik-Review abgeschlossen** ([Protokoll im Archiv](../archiv/15_review_protokoll.md)): [Verbindungstabelle](../../hardware/verbindungstabelle.md), [Ausfallanalyse](../../hardware/ausfallanalyse.md), Checkliste nach Fehlerklassen und zweiter Blick von außen. Teil A des Umbaus (Funde aus 15 in den Dateien abarbeiten) ist am 01.11.2026 erledigt.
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
| [09_sensorik.md](09_sensorik.md) | Erkenntnisse und gewählte Modelle pro Sensor, warum es keine pH-Sonde gibt. Angesehene Modelle und das alte pH-Konzept im Archiv |
| [10_aktorik.md](10_aktorik.md) | Erkenntnisse und gewählte Modelle pro Aktor (ATO-Pumpe, CO2-Anlage, Kühlung mit dem AQ-75C). Der Heizer steht in 19, die angesehenen Pumpen im Archiv |
| [11_vorratstanks.md](11_vorratstanks.md) | Drop-in-Tanks für Osmosewasser und Dünger: Nespresso-Ventil, Eigenbau aus Acrylglas, Stückliste |
| [12_bestand_dooa.md](12_bestand_dooa.md) | Vorhandene Hardware (DOOA System Terra 30, Mistflow, Sol Stand G): technische Daten und was sie fürs Konzept bedeuten |
| [13_led_matrix.md](13_led_matrix.md) | RGB-Matrix Houkem P1.25 64×32: Daten, Schnittstelle, Ansteuerung, Pegel, Stromverbrauch, Prüfliste nach Ankunft |
| [14_watchdog_hauptschalter.md](14_watchdog_hauptschalter.md) | Sicherheitsabschaltung: Hauptschalter (high-side) und Watchdog (ATtiny85), wer wann abschaltet, Verhalten nach Neustart |
| [15_review.md](15_review.md) | Review-Prozess: Technik-Review in vier Schritten mit der Checkliste nach Fehlerklassen und wann Schritte wiederholt werden, Verweis auf den Doku-Review. Protokolle und Funde im Archiv |
| [17_encoder.md](17_encoder.md) | Encoder: gewähltes Modell Elma E33, Datenblattwerte, Einbau, Anschluss |
| [18_projektplan.md](18_projektplan.md) | Projektplan: agiles Vorgehen, Prioritäten für Hardware und Software, Stufenplan Temperatur |
| [19_heizung.md](19_heizung.md) | Heizung: gewählter Heizer (Nissō Super Mini 20 W), Einbau, Sicherheit, mitgeliefertes Netzteil, Wärmebedarf. Marktübersicht und Selbstbau-Recherche im Archiv |
| [20_arbeiten_mit_claude.md](20_arbeiten_mit_claude.md) | Arbeiten mit Claude: eine Aufgabe pro Chat, Vorlage für Aufgaben mit Bedingung für „fertig“, Effort-Stufe, wo Claude arbeitet (Cloud oder lokal) |
| [`../../hardware/verbindungstabelle.md`](../../hardware/verbindungstabelle.md) | **Verbindungstabelle:** jede Leitung, Pinzuordnung von ESP32, MCP23017 und ATtiny, alle Bauteilwerte, Bauteillisten pro Baugruppe |
| [`../../hardware/ausfallanalyse.md`](../../hardware/ausfallanalyse.md) | **Ausfallanalyse:** jedes Bauteil mit Ausfallarten, Folgen, Erkennung und Schutz, gemeinsame Ursachen, Maßnahmen |
| [`../../hardware/aufbauplan/`](../../hardware/aufbauplan/README.md) | **Aufbauplan:** interaktiver Plan mit allen Bauteilen und Leitungen und eine maschinenlesbare Netzliste, beides automatisch aus der Verbindungstabelle erzeugt |
| [`../archiv/`](../archiv/index.md) | **Archiv:** abgeschlossene Reviews, Vorbilder, Marktübersichten, einmalige Herleitungen. Nur lesen, wenn danach gefragt wird (E127) |
| [`../../log.md`](../../log.md) | **Änderungsprotokoll:** was sich wann geändert hat, das Neueste oben (E127) |

**Wenn du dir eine Frage zum zweiten Mal stellst:** Zuerst in `07_entscheidungen.md` nachsehen.

## Regeln für die Doku

Das Konzept wächst organisch über viele Gespräche. Damit es übersichtlich bleibt und niemand (auch Claude nicht) jedes Mal alles lesen muss, gelten diese Regeln (E47, E127).

### Drei Arten von Inhalt

| Art | Wo | Was hineingehört |
|---|---|---|
| **Aktueller Stand** | Themendateien in `docs/konzept/` und `hardware/`, offene Fragen in [08](08_offene_fragen_und_ideen.md) | Was gebaut wird und wie es funktioniert, so wie es heute gilt. Keine Sätze wie „vorher X, geändert am …“: Wie es dazu kam, steht in 07, im [Änderungsprotokoll](../../log.md) und im Git-Verlauf |
| **Entscheidungen** | nur [07](07_entscheidungen.md) | E-Nummern für Entscheidungen, V-Nummern für Verworfenes, jeweils mit Begründung. Eine ersetzte oder geänderte Entscheidung bleibt stehen und bekommt am Anfang fett „Ersetzt durch E….“ bzw. „Geändert durch E…:“, dahinter in wenigen Worten, was jetzt gilt. Die neuere nennt die ältere („Ändert E…“). In V-Einträgen heißt die gewählte Alternative „Stattdessen E…“. **07 ist kein Archiv:** Die Entscheidungen werden beim Coden gebraucht |
| **Archiv** | nur [`docs/archiv/`](../archiv/index.md) | Abgeschlossenes, das nur noch als Herleitung nützt: abgeschlossene Reviews, Vorbilder, Marktübersichten, einmalige Rechnungen, veraltete Konzepte |

**Für das Archiv gilt außerdem:**
- **Nur lesen, wenn jemand ausdrücklich danach fragt.** Das Archiv ist keine Quelle für den aktuellen Stand. Widerspricht es einer Themendatei oder 07, gelten diese.
- Archivierte Dateien werden nicht mehr gepflegt, nur Links werden repariert. Sie bleiben deutsch (E125).
- Wo im aktuellen Stand etwas ins Archiv wandert, bleibt dort ein Satz mit Link ins Archiv.
- Offene Fragen aus einer archivierten Datei stehen vorher in 08.
- Wer archiviert, verschiebt: Die Datei behält ihren Namen und bekommt `status: archiv` (siehe „Frontmatter“). Im PR wird jede verschobene Stelle genannt.

### Allgemeine Regeln

1. **Jede Information hat genau einen Ort.** Andere Dateien verlinken dorthin, statt zu wiederholen. Einzige gewollte Wiederholung: Die `description` aus dem Frontmatter steht auch in der `index.md` des Ordners.
2. **Offene Fragen stehen nur in [08](08_offene_fragen_und_ideen.md)**, Prüfpunkte für den Prototyp ebenfalls. Themendateien verlinken dorthin.
3. **Entscheidungen stehen in [07](07_entscheidungen.md)** mit E-Nummer, Ablehnungen mit V-Nummer und Begründung. Themendateien beschreiben den aktuellen Stand und nennen die Nummern.
4. **Überholtes wird gelöscht, ins Archiv verschoben oder klar als „verworfen“ markiert**, nicht stehen gelassen. Gelöscht wird, was nichts mehr erklärt (es bleibt im Git-Verlauf). Ins Archiv kommt, was als Herleitung noch nützt. Die Begründung steht in 07.
5. **Wird eine Themendatei zu lang oder ein Thema groß**, bekommt es eine eigene Datei mit fortlaufender Nummer und einen Eintrag in der Dateiliste des Ordners (hier bis zum Umbau B6 die Tabelle oben, danach die `index.md`).
6. **Jede inhaltliche Änderung** bekommt einen Eintrag im [Änderungsprotokoll](../../log.md), und in den geänderten Dateien wird `updated` im Frontmatter angepasst. Lange Stand-Zeilen oben in den Dateien gibt es nicht mehr.
7. **Fachbegriffe** beim ersten Auftreten in einer Datei kurz erklären.
8. Funde, die gegen diese Regeln verstoßen, werden in [08](08_offene_fragen_und_ideen.md), „Review“, unter „Funde für den Doku-Review“ gesammelt und beim Doku-Review abgearbeitet. Protokolle abgeschlossener Reviews liegen im [Archiv](../archiv/index.md).
9. **Unterlagen von außen** (Anleitungen, Datenblätter, Fotos) liegen nicht im Repo. Die Datei, die sie nutzt, nennt sie im Abschnitt „Quellen“ mit Link und hält die Werte fest, auf die wir uns verlassen (E129).

**Übergang, bis Teil B des Umbaus fertig ist:** Dateien ohne Frontmatter behalten ihre alte Stand-Zeile, bis B5 sie umstellt. Seit B4a sind das nur noch Dateien in `hardware/`, in `docs/konzept/` hat keine Datei mehr eine Stand-Zeile (im Archiv können alte stehen bleiben, es wird nicht gepflegt). Sie wird nicht mehr verlängert. Bei der ersten Änderung kommt vorne „Änderungen ab Umbau B1 im Änderungsprotokoll“ dazu, die alte Kette dahinter beginnt mit „Davor“ und ihrem Datum. Bei jeder weiteren Änderung wird nur das Datum vorne angepasst. Die Änderung selbst steht im Änderungsprotokoll.

### Konventionen

Die Konventionen folgen dem Vorbild des **Open Knowledge Format** (OKF, Version 0.2, ein offenes Format von Google Cloud, das Wissen als Ordner mit Markdown-Dateien ablegt, die Menschen und KI gleichermaßen lesen). Übernommen sind drei Ideen: Frontmatter, `index.md` und `log.md`. Formal eingeführt ist OKF nicht (V79).

#### Frontmatter

Das **Frontmatter** ist ein kurzer Block ganz oben in der Datei, zwischen zwei Zeilen `---`, in **YAML** (einer einfachen Schreibweise „Schlüssel: Wert“). GitHub zeigt ihn als kleine Tabelle über dem Text. Claude kann damit Dateien finden und einordnen, ohne sie ganz zu lesen.

**Wo:** in jeder Markdown-Datei unter `docs/` und `hardware/`. Ausgenommen sind `index.md`, `log.md`, alle `CLAUDE.md` und die README im Hauptordner. Diese Datei hat es seit Umbau B1, das Archiv seit B2, 07 seit B3, die übrigen Dateien in `docs/konzept/` seit B4a. Die Dateien in `hardware/` bekommen es in B5.

| Feld | Pflicht | Erlaubte Werte | Bedeutung |
|---|---|---|---|
| `type` | ja | `einstieg`, `thema`, `entscheidungen`, `offene-fragen`, `anforderungen`, `recherche`, `review` | Art der Datei, siehe unten |
| `status` | ja | `aktuell`, `archiv` | `archiv` genau dann, wenn die Datei in `docs/archiv/` liegt |
| `description` | ja | ein Satz | Was in der Datei steht. Wird wörtlich in die `index.md` des Ordners übernommen. Enthält der Satz einen Doppelpunkt, steht er in Anführungszeichen |
| `updated` | ja | Datum als JJJJ-MM-TT | Letzte inhaltliche Änderung. Reine Link- oder Tippfehlerkorrekturen zählen nicht |
| `decisions` | nein | Liste von E-Nummern, z. B. `[E43, E45]` | Die E-Nummern, die die Datei hauptsächlich beschreibt oder umsetzt, höchstens etwa zehn. Nicht jede Erwähnung. In 07 entfällt das Feld |

Die Werte von `type`:
- `einstieg`: Einstieg und Überblick (diese Datei).
- `thema`: aktueller Stand eines Themas, z. B. 01–06, 09–14, 17–20, Verbindungstabelle, Ausfallanalyse, Bestellliste.
- `entscheidungen`: nur 07.
- `offene-fragen`: nur 08.
- `anforderungen`: Anforderungen an eine Komponente (ab Umbau Teil D).
- `recherche`: Marktübersichten, Vorbilder, Herleitungen, meist im Archiv.
- `review`: Verfahren und Protokolle von Reviews, z. B. 15 (Verfahren) und sein Protokoll im Archiv.

Die Schlüssel sind englisch wie bei OKF, die Werte deutsch. In Teil C werden die Werte über das Glossar mit übersetzt (E125). Neue Felder oder Werte nur mit Eintrag in 07. Kein `title` (er steht in der Überschrift, Regel 1) und keine `tags`.

Beispiel für eine Themendatei (die echten Werte stehen in [14](14_watchdog_hauptschalter.md)):

```yaml
---
type: thema
status: aktuell
description: Sicherheitsabschaltung mit Hauptschalter (high-side) und externem Watchdog (ATtiny85), wer wann abschaltet und was nach einem Neustart passiert.
updated: 2026-11-01
decisions: [E43, E45, E74, E75, E101, E111, E112]
---
# 14 · Watchdog und Hauptschalter
```

Ein zweites Beispiel steht ganz oben in dieser Datei.

#### `index.md` pro Ordner

Jeder Ordner unter `docs/` und `hardware/` mit mehr als einer Markdown-Datei bekommt eine `index.md`. Sie zeigt, was im Ordner liegt, damit man nur öffnet, was man braucht. Ordner, die mit einer eigenen README beginnen (z. B. `hardware/aufbauplan/`), brauchen keine. Den Hauptordner erschließt die README.

Was hineinkommt:
- eine Überschrift und ein Satz zum Zweck des Ordners, im Archiv dazu die Regel „nur lesen, wenn danach gefragt wird“
- Gruppen mit Zwischenüberschrift, darin pro Datei eine Zeile: Link mit Titel, Gedankenstrich, `description` aus dem Frontmatter
- Unterordner ebenso, mit Link auf ihre `index.md`
- kein Frontmatter, kein Stand-Datum, keine Inhalte

Wer eine Datei anlegt, verschiebt oder ihre `description` ändert, passt die `index.md` im selben PR an.

```markdown
# Konzept

Das Konzept des Geräts: aktueller Stand, Entscheidungen und offene Fragen.

## Einstieg und Entscheidungen

- [00 · Projektübersicht](00_README.md) – Einstieg ins Konzept mit Leitprinzipien, …
- [07 · Entscheidungen](07_entscheidungen.md) – …

## Themen

- [14 · Watchdog und Hauptschalter](14_watchdog_hauptschalter.md) – Sicherheitsabschaltung mit …
```

Die erste `index.md` ist die des [Archivs](../archiv/index.md). Für `docs/konzept/` ersetzt sie in B6 die Tabelle „Die Dokumente“ oben.

#### Änderungsprotokoll (`log.md`)

Es gibt **eine** `log.md` für die ganze Doku und die Hardware-Unterlagen, im Hauptordner: [`log.md`](../../log.md). Sie ersetzt die langen Stand-Zeilen. Eine pro Ordner wäre doppelt, weil die meisten Änderungen mehrere Ordner berühren (V80). Code-Ordner aus Teil D können eine eigene bekommen, wenn sie sie brauchen.

Format eines Eintrags:
- Das Datum steht als Überschrift (`## JJJJ-MM-TT`), das Neueste oben, auch innerhalb eines Tages.
- Ein Punkt pro PR, Änderungen ohne PR bekommen je einen eigenen Punkt.
- Der Punkt beginnt mit einem fetten Wort: **Neu**, **Geändert**, **Entschieden**, **Archiviert** oder **Gelöscht**. Bei mehreren Arten das wichtigste.
- Danach in Klammern die PR-Nummer, dann in höchstens drei Zeilen, was sich geändert hat, mit den betroffenen Dateien als Links (relativ zum Hauptordner) und den E- und V-Nummern. Einzelheiten stehen im PR.
- Einträge werden später nicht umgeschrieben, nur PR-Nummern und Links werden nachgetragen.

Muster (Platzhalter in spitzen Klammern):

```markdown
## <JJJJ-MM-TT>

- **Entschieden** (PR #<Nummer>): <Worum es geht> (E<Nummer>) in [07](docs/konzept/07_entscheidungen.md), Folgen in [02](docs/konzept/02_hardware.md), offene Punkte in [08](docs/konzept/08_offene_fragen_und_ideen.md).
- **Geändert** (PR #<Nummer>): …
```

### Checkliste für den Doku-Review

Der Doku-Review prüft, ob die Regeln oben eingehalten werden. Die Checkliste wächst mit: Fällt eine neue Art von Fehler auf, kommt sie hier dazu.

- [ ] **Widersprüche:** Sagen zwei Dateien zum selben Thema etwas anderes?
- [ ] **Veraltetes:** Stehen Aussagen drin, die durch spätere Entscheidungen überholt sind? („wird noch gewählt“ bei gewählten Teilen, Kaufhinweise nach dem Kauf, Rechnungen mit alten Annahmen)
- [ ] **Doppeltes:** Steht dieselbe Information an mehreren Orten, statt zu verlinken?
- [ ] **Offene Fragen außerhalb von 08:** Jede offene Frage gehört nach [08](08_offene_fragen_und_ideen.md), andere Dateien verlinken dorthin.
- [ ] **Entscheidungen ohne Eintrag in 07:** Jede Entscheidung hat eine E-Nummer, jede Ablehnung eine V-Nummer. Ersetzte Entscheidungen sind als solche markiert.
- [ ] **Tote Verweise:** Zeigen alle Links und Nummern (E, V, Dateien) auf etwas, das existiert und passt?
- [ ] **Datum:** Ist `updated` im Frontmatter (bis Teil B fertig ist: die Stand-Zeile) bei geänderten Dateien aktuell?
- [ ] **Verständlichkeit:** Kann jemand Neues jede Datei verstehen, ohne die Gespräche zu kennen? Werden Fachbegriffe beim ersten Auftreten erklärt?
- [ ] **Geschichte im aktuellen Stand:** Stehen in Themendateien noch Sätze wie „vorher X, geändert am …“? Sie gehören ins Änderungsprotokoll oder weg.
- [ ] **Frontmatter:** Hat jede Datei die Pflichtfelder mit erlaubten Werten? Passen `description` und `decisions` zum Inhalt?
- [ ] **`index.md`:** Steht jede Datei des Ordners darin, mit ihrer aktuellen `description`?
- [ ] **Änderungsprotokoll:** Hat jede Änderung seit Umbau B1 einen Eintrag in [`log.md`](../../log.md)?
- [ ] **Archiv:** Verweist der aktuelle Stand nur mit einem Satz und Link ins Archiv? Stützt sich keine Themendatei auf das Archiv als Quelle?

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
