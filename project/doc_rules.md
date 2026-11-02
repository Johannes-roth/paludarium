---
type: thema
status: aktuell
description: Regeln für die Doku mit den drei Arten von Inhalt, allgemeinen Regeln, Frontmatter, index.md, Änderungsprotokoll und der Checkliste für den Doku-Review.
updated: 2026-11-02
decisions: [E47, E127, E128, E129]
---
# Regeln für die Doku

Das Konzept wächst organisch über viele Gespräche. Damit es übersichtlich bleibt und niemand (auch Claude nicht) jedes Mal alles lesen muss, gelten diese Regeln (E47, E127).

## Drei Arten von Inhalt

| Art | Wo | Was hineingehört |
|---|---|---|
| **Aktueller Stand** | Themendateien in `docs/konzept/` und `hardware/`, offene Fragen in [open_questions](open_questions.md) | Was gebaut wird und wie es funktioniert, so wie es heute gilt. Keine Sätze wie „vorher X, geändert am …“: Wie es dazu kam, steht in [decisions](decisions.md), im [Änderungsprotokoll](../log.md) und im Git-Verlauf |
| **Entscheidungen** | nur [decisions](decisions.md) | E-Nummern für Entscheidungen, V-Nummern für Verworfenes, jeweils mit Begründung. Eine ersetzte oder geänderte Entscheidung bleibt stehen und bekommt am Anfang fett „Ersetzt durch E….“ bzw. „Geändert durch E…:“, dahinter in wenigen Worten, was jetzt gilt. Die neuere nennt die ältere („Ändert E…“). In V-Einträgen heißt die gewählte Alternative „Stattdessen E…“. **07 ist kein Archiv:** Die Entscheidungen werden beim Coden gebraucht |
| **Archiv** | nur [`docs/archiv/`](../docs/archiv/index.md) | Abgeschlossenes, das nur noch als Herleitung nützt: abgeschlossene Reviews, Vorbilder, Marktübersichten, einmalige Rechnungen, veraltete Konzepte |

**Für das Archiv gilt außerdem:**
- **Nur lesen, wenn jemand ausdrücklich danach fragt.** Das Archiv ist keine Quelle für den aktuellen Stand. Widerspricht es einer Themendatei oder [decisions](decisions.md), gelten diese.
- Archivierte Dateien werden nicht mehr gepflegt, nur Links werden repariert. Sie bleiben deutsch (E125).
- Wo im aktuellen Stand etwas ins Archiv wandert, bleibt dort ein Satz mit Link ins Archiv.
- Offene Fragen aus einer archivierten Datei stehen vorher in [open_questions](open_questions.md).
- Wer archiviert, verschiebt: Die Datei behält ihren Namen und bekommt `status: archiv` (siehe „Frontmatter“). Im PR wird jede verschobene Stelle genannt.

## Allgemeine Regeln

1. **Jede Information hat genau einen Ort.** Andere Dateien verlinken dorthin, statt zu wiederholen. Einzige gewollte Wiederholung: Die `description` aus dem Frontmatter steht auch in der `index.md` des Ordners.
2. **Offene Fragen stehen nur in [open_questions](open_questions.md)**, Prüfpunkte für den Prototyp ebenfalls. Themendateien verlinken dorthin.
3. **Entscheidungen stehen in [decisions](decisions.md)** mit E-Nummer, Ablehnungen mit V-Nummer und Begründung. Themendateien beschreiben den aktuellen Stand und nennen die Nummern.
4. **Überholtes wird gelöscht, ins Archiv verschoben oder klar als „verworfen“ markiert**, nicht stehen gelassen. Gelöscht wird, was nichts mehr erklärt (es bleibt im Git-Verlauf). Ins Archiv kommt, was als Herleitung noch nützt. Die Begründung steht in [decisions](decisions.md).
5. **Wird eine Themendatei zu lang oder ein Thema groß**, bekommt es eine eigene Datei im passenden Bereich, mit einem englischen Namen ohne Nummer in snake_case (E128), und einen Eintrag in der `index.md` des Ordners (in `docs/konzept/` bis zum Umzug die Tabelle „Die Dokumente“ in [00](../docs/konzept/00_README.md)).
6. **Jede inhaltliche Änderung** bekommt einen Eintrag im [Änderungsprotokoll](../log.md), und in den geänderten Dateien wird `updated` im Frontmatter angepasst. Lange Stand-Zeilen oben in den Dateien gibt es nicht mehr.
7. **Fachbegriffe** beim ersten Auftreten in einer Datei kurz erklären.
8. Funde, die gegen diese Regeln verstoßen, werden in [open_questions](open_questions.md), „Review“, unter „Funde für den Doku-Review“ gesammelt und beim Doku-Review abgearbeitet. Protokolle abgeschlossener Reviews liegen im [Archiv](../docs/archiv/index.md).
9. **Unterlagen von außen** (Anleitungen, Datenblätter, Fotos) liegen nicht im Repo. Die Datei, die sie nutzt, nennt sie im Abschnitt „Quellen“ mit Link und hält die Werte fest, auf die wir uns verlassen (E129).

**Übergang, bis Teil B des Umbaus fertig ist:** Dateien ohne Frontmatter behalten ihre alte Stand-Zeile, bis B5 sie umstellt. Seit B4a sind das nur noch Dateien in `hardware/`, in `docs/konzept/` hat keine Datei mehr eine Stand-Zeile (im Archiv können alte stehen bleiben, es wird nicht gepflegt). Sie wird nicht mehr verlängert. Bei der ersten Änderung kommt vorne „Änderungen ab Umbau B1 im Änderungsprotokoll“ dazu, die alte Kette dahinter beginnt mit „Davor“ und ihrem Datum. Bei jeder weiteren Änderung wird nur das Datum vorne angepasst. Die Änderung selbst steht im Änderungsprotokoll.

## Konventionen

Die Konventionen folgen dem Vorbild des **Open Knowledge Format** (OKF, Version 0.2, ein offenes Format von Google Cloud, das Wissen als Ordner mit Markdown-Dateien ablegt, die Menschen und KI gleichermaßen lesen). Übernommen sind drei Ideen: Frontmatter, `index.md` und `log.md`. Formal eingeführt ist OKF nicht (V79).

### Frontmatter

Das **Frontmatter** ist ein kurzer Block ganz oben in der Datei, zwischen zwei Zeilen `---`, in **YAML** (einer einfachen Schreibweise „Schlüssel: Wert“). GitHub zeigt ihn als kleine Tabelle über dem Text. Claude kann damit Dateien finden und einordnen, ohne sie ganz zu lesen.

**Wo:** in jeder Markdown-Datei unter `docs/` und `hardware/`. Ausgenommen sind `index.md`, `log.md`, alle `CLAUDE.md` und die README im Hauptordner. [00](../docs/konzept/00_README.md) hat es seit Umbau B1, das Archiv seit B2, [decisions](decisions.md) seit B3, die übrigen Dateien in `docs/konzept/` seit B4a. Die Dateien in `hardware/` bekommen es in B5.

| Feld | Pflicht | Erlaubte Werte | Bedeutung |
|---|---|---|---|
| `type` | ja | `einstieg`, `thema`, `entscheidungen`, `offene-fragen`, `anforderungen`, `recherche`, `review` | Art der Datei, siehe unten |
| `status` | ja | `aktuell`, `archiv` | `archiv` genau dann, wenn die Datei in `docs/archiv/` liegt |
| `description` | ja | ein Satz | Was in der Datei steht. Wird wörtlich in die `index.md` des Ordners übernommen. Enthält der Satz einen Doppelpunkt, steht er in Anführungszeichen |
| `updated` | ja | Datum als JJJJ-MM-TT | Letzte inhaltliche Änderung. Reine Link- oder Tippfehlerkorrekturen zählen nicht |
| `decisions` | nein | Liste von E-Nummern, z. B. `[E43, E45]` | Die E-Nummern, die die Datei hauptsächlich beschreibt oder umsetzt, höchstens etwa zehn. Nicht jede Erwähnung. In [decisions](decisions.md) entfällt das Feld |

Die Werte von `type`:
- `einstieg`: Einstieg und Überblick, z. B. [overview](../getting_started/overview.md) und [glossary](../getting_started/glossary.md).
- `thema`: aktueller Stand eines Themas, z. B. [project_plan](project_plan.md), [working_with_claude](working_with_claude.md), diese Datei, Verbindungstabelle, Ausfallanalyse, Bestellliste und die Themendateien, die noch in `docs/konzept/` liegen.
- `entscheidungen`: nur [decisions](decisions.md).
- `offene-fragen`: nur [open_questions](open_questions.md).
- `anforderungen`: Anforderungen an eine Komponente (ab Umbau Teil D).
- `recherche`: Marktübersichten, Vorbilder, Herleitungen, meist im Archiv.
- `review`: Verfahren und Protokolle von Reviews, z. B. [review](review.md) (Verfahren) und sein Protokoll im Archiv.

Die Schlüssel sind englisch wie bei OKF, die Werte deutsch. In Teil C werden die Werte über das Glossar mit übersetzt (E125). Neue Felder oder Werte nur mit Eintrag in [decisions](decisions.md). Kein `title` (er steht in der Überschrift, Regel 1) und keine `tags`.

Beispiel für eine Themendatei, nach dem Umzug `hardware/watchdog_main_switch.md` (die echten Werte stehen bis dahin in [watchdog_main_switch](../hardware/watchdog_main_switch.md)):

```yaml
---
type: thema
status: aktuell
description: Sicherheitsabschaltung mit Hauptschalter (high-side) und externem Watchdog (ATtiny85), wer wann abschaltet und was nach einem Neustart passiert.
updated: 2026-11-01
decisions: [E43, E45, E74, E75, E101, E111, E112]
---
# Watchdog und Hauptschalter
```

Ein zweites Beispiel steht ganz oben in dieser Datei.

### `index.md` pro Ordner

Jeder Ordner unter `docs/` und `hardware/` mit mehr als einer Markdown-Datei bekommt eine `index.md`. Sie zeigt, was im Ordner liegt, damit man nur öffnet, was man braucht. Ordner, die mit einer eigenen README beginnen (z. B. `hardware/assembly_plan/`), brauchen keine. Den Hauptordner erschließt die README.

Was hineinkommt:
- eine Überschrift und ein Satz zum Zweck des Ordners, im Archiv dazu die Regel „nur lesen, wenn danach gefragt wird“
- Gruppen mit Zwischenüberschrift, darin pro Datei eine Zeile: Link mit Titel, Gedankenstrich, `description` aus dem Frontmatter
- Unterordner ebenso, mit Link auf ihre `index.md`
- kein Frontmatter, kein Stand-Datum, keine Inhalte

Wer eine Datei anlegt, verschiebt oder ihre `description` ändert, passt die `index.md` im selben PR an.

```markdown
# Projekt

Wie das Projekt geführt wird: Entscheidungen, offene Fragen, Projektplan, Review, Regeln für die Doku und Arbeiten mit Claude.

## Entscheidungen und offene Fragen

- [Entscheidungen](decisions.md) – Was entschieden (E-Nummern) und was verworfen wurde (V-Nummern), …
- [Offene Fragen und Ideen](open_questions.md) – …

## Plan und Arbeitsweise

- [Regeln für die Doku](doc_rules.md) – Regeln für die Doku mit den drei Arten von Inhalt, …
```

Die erste `index.md` ist die des [Archivs](../docs/archiv/index.md). Für `docs/konzept/` ersetzt sie in B6 die Tabelle „Die Dokumente“ in [00](../docs/konzept/00_README.md).

### Änderungsprotokoll (`log.md`)

Es gibt **eine** `log.md` für die ganze Doku und die Hardware-Unterlagen, im Hauptordner: [`log.md`](../log.md). Sie ersetzt die langen Stand-Zeilen. Eine pro Ordner wäre doppelt, weil die meisten Änderungen mehrere Ordner berühren (V80). Code-Ordner aus Teil D können eine eigene bekommen, wenn sie sie brauchen.

Format eines Eintrags:
- Das Datum steht als Überschrift (`## JJJJ-MM-TT`), das Neueste oben, auch innerhalb eines Tages.
- Ein Punkt pro PR, Änderungen ohne PR bekommen je einen eigenen Punkt.
- Der Punkt beginnt mit einem fetten Wort: **Neu**, **Geändert**, **Entschieden**, **Archiviert** oder **Gelöscht**. Bei mehreren Arten das wichtigste.
- Danach in Klammern die PR-Nummer, dann in höchstens drei Zeilen, was sich geändert hat, mit den betroffenen Dateien als Links (relativ zum Hauptordner) und den E- und V-Nummern. Einzelheiten stehen im PR.
- Einträge werden später nicht umgeschrieben, nur PR-Nummern und Links werden nachgetragen.

Muster (Platzhalter in spitzen Klammern):

```markdown
## <JJJJ-MM-TT>

- **Entschieden** (PR #<Nummer>): <Worum es geht> (E<Nummer>) in [decisions](project/decisions.md), Folgen in [power_supply](hardware/power_supply.md), offene Punkte in [open_questions](project/open_questions.md).
- **Geändert** (PR #<Nummer>): …
```

## Checkliste für den Doku-Review

Der Doku-Review prüft, ob die Regeln oben eingehalten werden. Die Checkliste wächst mit: Fällt eine neue Art von Fehler auf, kommt sie hier dazu.

- [ ] **Widersprüche:** Sagen zwei Dateien zum selben Thema etwas anderes?
- [ ] **Veraltetes:** Stehen Aussagen drin, die durch spätere Entscheidungen überholt sind? („wird noch gewählt“ bei gewählten Teilen, Kaufhinweise nach dem Kauf, Rechnungen mit alten Annahmen)
- [ ] **Doppeltes:** Steht dieselbe Information an mehreren Orten, statt zu verlinken?
- [ ] **Offene Fragen außerhalb von open_questions:** Jede offene Frage gehört nach [open_questions](open_questions.md), andere Dateien verlinken dorthin.
- [ ] **Entscheidungen ohne Eintrag in [decisions](decisions.md):** Jede Entscheidung hat eine E-Nummer, jede Ablehnung eine V-Nummer. Ersetzte Entscheidungen sind als solche markiert.
- [ ] **Tote Verweise:** Zeigen alle Links und Nummern (E, V, Dateien) auf etwas, das existiert und passt?
- [ ] **Datum:** Ist `updated` im Frontmatter (bis Teil B fertig ist: die Stand-Zeile) bei geänderten Dateien aktuell?
- [ ] **Verständlichkeit:** Kann jemand Neues jede Datei verstehen, ohne die Gespräche zu kennen? Werden Fachbegriffe beim ersten Auftreten erklärt?
- [ ] **Geschichte im aktuellen Stand:** Stehen in Themendateien noch Sätze wie „vorher X, geändert am …“? Sie gehören ins Änderungsprotokoll oder weg.
- [ ] **Frontmatter:** Hat jede Datei die Pflichtfelder mit erlaubten Werten? Passen `description` und `decisions` zum Inhalt?
- [ ] **`index.md`:** Steht jede Datei des Ordners darin, mit ihrer aktuellen `description`?
- [ ] **Änderungsprotokoll:** Hat jede Änderung seit Umbau B1 einen Eintrag in [`log.md`](../log.md)?
- [ ] **Archiv:** Verweist der aktuelle Stand nur mit einem Satz und Link ins Archiv? Stützt sich keine Themendatei auf das Archiv als Quelle?
