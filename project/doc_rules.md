---
type: topic
status: current
description: Regeln für die Doku mit den drei Arten von Inhalt, allgemeinen Regeln, Frontmatter, dem Überblick ohne index.md, Änderungsprotokoll und der Checkliste für den Doku-Review.
decisions: [E47, E127, E128, E129, E132, E133, E134, E136]
---
# Regeln für die Doku

Das Konzept wächst organisch über viele Gespräche. Damit es übersichtlich bleibt und niemand (auch Claude nicht) jedes Mal alles lesen muss, gelten diese Regeln (E47, E127).

## Drei Arten von Inhalt

| Art | Wo | Was hineingehört |
|---|---|---|
| **Aktueller Stand** | Themendateien in den Bereichen (`project/`, `hardware_design/`, `software_design/`, `ux_design/`, `industrial_design/`, E128, E133), offene Fragen in [open_questions](open_questions.md) | Was gebaut wird und wie es funktioniert, so wie es heute gilt. Keine Sätze wie „vorher X, geändert am …“: Wie es dazu kam, steht in [decisions](decisions.md), im [Änderungsprotokoll](../log.md) und im Git-Verlauf |
| **Entscheidungen** | nur [decisions](decisions.md) | E-Nummern für Entscheidungen, V-Nummern für Verworfenes, jeweils mit Begründung. Eine ersetzte oder geänderte Entscheidung, auch ein V-Eintrag, bleibt stehen und bekommt am Anfang fett „Ersetzt durch E….“ bzw. „Geändert durch E…:“, dahinter in wenigen Worten, was jetzt gilt. Die neuere nennt die ältere („Ändert E…“ bzw. „Ändert V…“). Gibt es zu einem V-Eintrag eine gewählte Alternative, nennt er sie am Ende mit „Stattdessen E…“. **decisions ist kein Archiv:** Die Entscheidungen werden beim Coden gebraucht |
| **Archiv** | nur [`archive/`](../archive/) | Abgeschlossenes, das nur noch als Herleitung nützt: abgeschlossene Reviews, Vorbilder, Marktübersichten, einmalige Rechnungen, veraltete Konzepte |

**Für das Archiv gilt außerdem:**
- **Nur lesen, wenn jemand ausdrücklich danach fragt.** Das Archiv ist keine Quelle für den aktuellen Stand. Widerspricht es einer Themendatei oder [decisions](decisions.md), gelten diese.
- Archivierte Dateien werden nicht mehr gepflegt, nur Links werden repariert. Sie bleiben deutsch (E125).
- Wo im aktuellen Stand etwas ins Archiv wandert, bleibt dort ein Satz mit Link ins Archiv.
- Offene Fragen aus einer archivierten Datei stehen vorher in [open_questions](open_questions.md).
- Wer archiviert, verschiebt: Die Datei behält ihren Namen und bekommt `status: archiv` (siehe „Frontmatter“). Im PR wird jede verschobene Stelle genannt.

## Allgemeine Regeln

1. **Jede Information hat genau einen Ort.** Andere Dateien verlinken dorthin, statt zu wiederholen.
2. **Offene Fragen stehen nur in [open_questions](open_questions.md)**, Themendateien verlinken dorthin. **Prüfpunkte für den Prototyp:** Tests am ganzen Gerät stehen direkt in open_questions unter „Früh am Prototyp testen“. Eine Prüfliste, die zu einem Bauteil gehört (was beim Auspacken, beim Öffnen oder am Modul zu prüfen ist), steht bei seiner Erklärung in der Datei des Bauteils, für alle Teile einer Bestellung in der [Bestellliste](../hardware_design/procurement/order_list.md) unter „Beim Auspacken prüfen“. open_questions hat für jede solche Prüfliste genau eine Zeile mit Link. Kein Prüfpunkt steht an zwei Orten. **Erledigtes wird in open_questions sofort gelöscht**, sobald sein Inhalt an seinem Ort steht: in [decisions](decisions.md), in der Themendatei oder im [Änderungsprotokoll](../log.md), auch Teilschritte und Funde eines Schritts, der noch läuft (E132). Wer löscht, nennt im PR für jeden Punkt, wo sein Inhalt steht. Ab Teil D stehen Aufgaben als GitHub Issues, open_questions behält die offenen Entscheidungen (E134).
3. **Entscheidungen stehen in [decisions](decisions.md)** mit E-Nummer, Ablehnungen mit V-Nummer und Begründung. Themendateien beschreiben den aktuellen Stand und nennen die Nummern.
4. **Überholtes wird gelöscht, ins Archiv verschoben oder klar als „verworfen“ markiert**, nicht stehen gelassen. Gelöscht wird, was nichts mehr erklärt (es bleibt im Git-Verlauf). Ins Archiv kommt, was als Herleitung noch nützt. Die Begründung steht in [decisions](decisions.md).
5. **Wird eine Themendatei zu lang oder ein Thema groß**, bekommt es eine eigene Datei im passenden Bereich, mit einem englischen Namen ohne Nummer in snake_case (klein geschrieben, Wörter mit Unterstrich verbunden, z. B. `order_list.md`, E128), und Frontmatter mit einer `description` (siehe „Frontmatter“).
6. **Jede inhaltliche Änderung** bekommt einen Eintrag im [Änderungsprotokoll](../log.md). Wann sich eine Datei geändert hat, zeigt Git (`git log -1 -- <Datei>`). Ein Datum im Frontmatter (`updated`) hat nur die [Verbindungstabelle](../hardware_design/connection_table.md), weil `build.py` es als Stand in den Aufbauplan schreibt (E132). Lange Stand-Zeilen oben in den Dateien gibt es nicht mehr.
7. **Fachbegriffe** beim ersten Auftreten in einer Datei kurz erklären. Das [Glossar](glossary.md) sammelt die wichtigsten Begriffe zum Nachschlagen (ab Teil C Deutsch–Englisch, E125), ersetzt die Erklärung in der Datei aber nicht.
8. Funde, die gegen diese Regeln verstoßen, werden in [open_questions](open_questions.md), „Review“, unter „Funde für den Doku-Review“ gesammelt und beim Doku-Review abgearbeitet. Protokolle abgeschlossener Reviews liegen im [Archiv](../archive/).
9. **Unterlagen von außen** (Anleitungen, Datenblätter, Fotos) liegen nicht im Repo. Die Datei, die sie nutzt, nennt sie im Abschnitt „Quellen“ mit Link und hält die Werte fest, auf die wir uns verlassen (E129).

## Konventionen

Die Konventionen folgen dem Vorbild des **Open Knowledge Format** (OKF, Version 0.2, ein offenes Format von Google Cloud, das Wissen als Ordner mit Markdown-Dateien ablegt, die Menschen und KI gleichermaßen lesen). Übernommen sind zwei Ideen: Frontmatter und `log.md`. Formal eingeführt ist OKF nicht (V79), auf die `index.md` pro Ordner verzichtet das Repo (E132).

### Frontmatter

Das **Frontmatter** ist ein kurzer Block ganz oben in der Datei, zwischen zwei Zeilen `---`, in **YAML** (einer einfachen Schreibweise „Schlüssel: Wert“). GitHub zeigt ihn als kleine Tabelle über dem Text. Claude kann damit Dateien finden und einordnen, ohne sie ganz zu lesen.

**Wo:** in jeder Markdown-Datei in den Bereichen und in `archive/`. Ausgenommen sind `log.md`, alle `CLAUDE.md` und die README im Hauptordner.

| Feld | Pflicht | Erlaubte Werte | Bedeutung |
|---|---|---|---|
| `type` | ja | `einstieg`, `thema`, `entscheidungen`, `offene-fragen`, `anforderungen`, `recherche`, `review` | Art der Datei, siehe unten |
| `status` | ja | `aktuell`, `archiv` | `archiv` genau dann, wenn die Datei in `archive/` liegt |
| `description` | ja | ein Satz | Was in der Datei steht, damit man ohne Öffnen entscheiden kann, ob man sie braucht (siehe „Überblick ohne `index.md`“). Enthält der Satz einen Doppelpunkt, steht er in Anführungszeichen |
| `updated` | nur in der [Verbindungstabelle](../hardware_design/connection_table.md) | Datum als JJJJ-MM-TT | Letzte inhaltliche Änderung der Tabelle, `build.py` zeigt es als Stand im Aufbauplan. Reine Link- oder Tippfehlerkorrekturen zählen nicht. Andere Dateien haben kein `updated`, ihr Datum zeigt Git (E132) |
| `decisions` | nein | Liste von E-Nummern, z. B. `[E43, E45]` | Die E-Nummern, die die Datei hauptsächlich beschreibt oder umsetzt, höchstens etwa zehn. Nicht jede Erwähnung. In [decisions](decisions.md) entfällt das Feld |

Die Werte von `type`:
- `einstieg`: Einstieg und Überblick, z. B. [overview](overview.md) und [glossary](glossary.md).
- `thema`: aktueller Stand eines Themas, z. B. [project_plan](project_plan.md), [working_with_claude](working_with_claude.md), diese Datei, Verbindungstabelle, Ausfallanalyse, Bestellliste und die übrigen Themendateien in den Bereichen.
- `entscheidungen`: nur [decisions](decisions.md).
- `offene-fragen`: nur [open_questions](open_questions.md).
- `anforderungen`: Anforderungen an eine Komponente (ab Umbau Teil D).
- `recherche`: Marktübersichten, Vorbilder, Herleitungen, meist im Archiv.
- `review`: Verfahren und Protokolle von Reviews, z. B. [review](review.md) (Verfahren) und sein Protokoll im Archiv.

Die Schlüssel sind englisch wie bei OKF, die Werte noch deutsch. Zu Beginn von C2 werden die Werte in allen Dateien auf einmal übersetzt, nach der Zuordnung im [Glossar](glossary.md) (E136). Neue Felder oder Werte nur mit Eintrag in [decisions](decisions.md). Kein `title` (er steht in der Überschrift, Regel 1) und keine `tags`.

Beispiel für eine Themendatei, `hardware_design/watchdog_main_switch.md` (die echten Werte stehen in [watchdog_main_switch](../hardware_design/watchdog_main_switch.md)):

```yaml
---
type: thema
status: aktuell
description: Sicherheitsabschaltung mit Hauptschalter (high-side) und externem Watchdog (ATtiny85), wer wann abschaltet und was nach einem Neustart passiert.
decisions: [E43, E45, E74, E75, E101, E111, E112]
---
# Watchdog und Hauptschalter
```

Ein zweites Beispiel steht ganz oben in dieser Datei.

### Überblick ohne `index.md`

Eine `index.md` pro Ordner gibt es nicht (E132). Was in einer Datei steht, zeigt ihre `description` im Frontmatter. Die [README](../README.md) ist die Landkarte für Menschen: Sie nennt jeden Bereich mit einem Satz und die Einstiegsdateien. Claude holt die Übersicht über einen Ordner mit einem Befehl, z. B. `grep -r '^description:' hardware_design/`, und öffnet dann nur, was gebraucht wird. Wer einen Bereich anlegt, umbenennt oder verschiebt, passt die README im selben PR an.

### Änderungsprotokoll (`log.md`)

Es gibt **eine** `log.md` für die ganze Doku und die Hardware-Unterlagen, im Hauptordner: [`log.md`](../log.md). Sie ersetzt die langen Stand-Zeilen. Eine pro Ordner wäre doppelt, weil die meisten Änderungen mehrere Ordner berühren (V80). Code-Ordner aus Teil D können eine eigene bekommen, wenn sie sie brauchen.

Format eines Eintrags:
- Das Datum steht als Überschrift (`## JJJJ-MM-TT`), das Neueste oben, auch innerhalb eines Tages.
- Ein Punkt pro PR, Änderungen ohne PR bekommen je einen eigenen Punkt.
- Der Punkt beginnt mit einem fetten Wort: **New**, **Changed**, **Decided**, **Archived** oder **Deleted**. Bei mehreren Arten das wichtigste. Einträge sind ab Umbau C1 englisch, ältere bleiben deutsch und beginnen mit **Neu**, **Geändert**, **Entschieden**, **Archiviert** oder **Gelöscht** (E136).
- Danach in Klammern die PR-Nummer, dann **ein Satz**, was sich geändert hat, mit den wichtigsten Dateien als Links (relativ zum Hauptordner) und den E- und V-Nummern (E132). Einzelheiten stehen im PR.
- Einträge werden später nicht umgeschrieben, nur PR-Nummern und Links werden nachgetragen.

Muster (Platzhalter in spitzen Klammern):

```markdown
## <JJJJ-MM-TT>

- **Decided** (PR #<number>): <what it is about> (E<number>) in [decisions](project/decisions.md), consequences in [power_supply](hardware_design/power_supply.md), open points in [open_questions](project/open_questions.md).
- **Changed** (PR #<number>): …
```

## Checkliste für den Doku-Review

Der Doku-Review prüft, ob die Regeln oben eingehalten werden. Die Checkliste wächst mit: Fällt eine neue Art von Fehler auf, kommt sie hier dazu.

- [ ] **Widersprüche:** Sagen zwei Dateien zum selben Thema etwas anderes?
- [ ] **Veraltetes:** Stehen Aussagen drin, die durch spätere Entscheidungen überholt sind? („wird noch gewählt“ bei gewählten Teilen, Kaufhinweise nach dem Kauf, Rechnungen mit alten Annahmen, Zeitbezüge wie „nach Ankunft“, „Phase 1“ oder „nach dem Umzug“, wenn es so weit ist)
- [ ] **Doppeltes:** Steht dieselbe Information an mehreren Orten, statt zu verlinken? (z. B. die Begründung eines V-Eintrags noch einmal in der Themendatei, dieselben Messpunkte in mehreren Dateien, die Daten eines Geräts auch in der Datei des Beckens)
- [ ] **Offene Fragen außerhalb von open_questions:** Jede offene Frage gehört nach [open_questions](open_questions.md), andere Dateien verlinken dorthin.
- [ ] **Erledigtes in open_questions:** Steht dort noch etwas Erledigtes, z. B. abgehakt, durchgestrichen, schon gekauft oder entschieden (Regel 2)?
- [ ] **Entscheidungen ohne Eintrag in [decisions](decisions.md):** Jede Entscheidung hat eine E-Nummer, jede Ablehnung eine V-Nummer, auch Arbeitsregeln in einer `CLAUDE.md` oder einer Themendatei (z. B. Regeln für Bestellungen). Ersetzte Entscheidungen sind als solche markiert, und zwar in beide Richtungen: „Geändert durch E…“ bzw. „Ersetzt durch E…“ bei der älteren, „Ändert E…“ bei der neueren (Form oben unter „Drei Arten von Inhalt“).
- [ ] **Tote Verweise:** Zeigen alle Links und Nummern (E, V, Dateien) auf etwas, das existiert und passt?
- [ ] **Verweise in Worten:** Gibt es den Abschnitt oder Punkt, den ein Verweis mit seinem Namen nennt (z. B. der Abschnitt „ATO“ in [open_questions](open_questions.md) oder „siehe oben“), und steht dort, was der Verweis verspricht? Ein Link-Skript prüft nur Ziele und Anker.
- [ ] **Nach Teilen, Verschieben oder Löschen:** Passen Überschrift und Einleitung noch zur Datei, und stimmen Bezüge wie „im Rest des Dokuments“, „oben“ oder „unten“? Erklärt jede Datei ihre Kürzel selbst? Bleibt keine Überschrift ohne Inhalt stehen?
- [ ] **Datum:** Ist `updated` in der Verbindungstabelle aktuell, und hat keine andere Datei ein `updated`?
- [ ] **Aussagen über das Repo:** Stimmen Sätze über Ordner, Dateien, Skripte und die Arbeitsweise (was es gibt, was woraus erzeugt wird, wie Erledigtes behandelt wird) mit dem Repo und den Regeln überein, auch in den `CLAUDE.md` und den Vorlagen in [working_with_claude](working_with_claude.md)?
- [ ] **Quellen:** Nennt jede Datei, die sich auf Unterlagen von außen stützt, sie im Abschnitt „Quellen“ (Regel 9), und stimmen Herkunftsangaben wie „vom Nutzer fotografiert“ oder „gemessen“?
- [ ] **Dateinamen:** Folgen die Namen Regel 5 (englisch, snake_case, ohne Nummer), auch bei Skripten und Tabellen?
- [ ] **Verständlichkeit:** Kann jemand Neues jede Datei verstehen, ohne die Gespräche zu kennen? Werden Fachbegriffe beim ersten Auftreten erklärt?
- [ ] **Geschichte im aktuellen Stand:** Stehen in Themendateien noch Sätze wie „vorher X, geändert am …“? Sie gehören ins Änderungsprotokoll oder weg.
- [ ] **Frontmatter:** Hat jede Datei die Pflichtfelder mit erlaubten Werten? Passen `description` und `decisions` zum Inhalt?
- [ ] **README:** Führt die README zu jedem Bereich, und passt ihr Satz zu jedem Bereich noch zum Inhalt? Gibt es keine `index.md`?
- [ ] **Änderungsprotokoll:** Hat jede Änderung seit Umbau B1 einen Eintrag in [`log.md`](../log.md)?
- [ ] **Archiv:** Verweist der aktuelle Stand nur mit einem Satz und Link ins Archiv? Stützt sich keine Themendatei auf das Archiv als Quelle?
