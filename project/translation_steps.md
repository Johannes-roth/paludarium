---
type: topic
status: current
description: "Ablauf für Claude bei jedem Übersetzungsschritt aus Teil C und beim Review danach: Regeln, Prüfung, Inhalt des PR, Bedingung für „fertig“."
decisions: [E125, E136, E137, E138]
---
# Übersetzungsschritte in Teil C

Diese Datei ist für Claude. Der Nutzer startet einen Schritt aus Teil C im [project_plan](project_plan.md#teil-c-übersetzung-ins-englische-e125) mit einer Zeile aus [working_with_claude](working_with_claude.md#vorlagen-für-teil-c-übersetzung), z. B. „Übersetzungsschritt C2b“ oder „Review C2b“. Hier steht, was Claude dann tut (E137). „Der Schritt“ ist im Folgenden der Schritt, den der Nutzer nennt.

## Für beide

- Repo in der Sandbox klonen, `CLAUDE.md` lesen, `main` fetchen.
- Den Token niemals in Dateien, Commits oder PR-Texte schreiben und nicht im Chat wiederholen.
- GitHub per REST-API ansprechen. GraphQL ist in den Sitzungen gesperrt, `gh pr …`-Befehle gehen deshalb oft nicht, `gh api repos/…` schon.
- Lesen:
  - in [decisions](decisions.md) E125, E136, E137 und E138
  - das [Glossar](glossary.md) ganz
  - den Schritt im [project_plan](project_plan.md#teil-c-übersetzung-ins-englische-e125), mit der Liste seiner Dateien und den Hinweisen dazu
  - [`tools/README.md`](../tools/README.md)
  - `hardware_design/CLAUDE.md`, wenn der Schritt Dateien dort hat

## Übersetzungsschritt

### 1. Vorbereiten

- **Voraussetzung:** Die Schritte vor diesem im project_plan sind gemerged, ebenso PRs mit Entscheidungen, die der Schritt braucht, und es ist kein PR für einen anderen Schritt aus Teil C offen. Wenn nicht, zuerst nachfragen.
- Zusätzlich lesen:
  - in [doc_rules](doc_rules.md) Regel 2 und „Frontmatter“
  - in [open_questions](open_questions.md) unter „Review“ die Funde für den Schritt
- Branch `claude/<schritt>-<kurzbeschreibung>`, z. B. `claude/c2b-ux-industrial`, nie direkt auf `main`.
- Früh einen Draft-PR öffnen:
  - Titel: `[Claude] Umbau <Schritt>: …`
  - Beschreibung: Checkliste der Arbeitsschritte, oben „Weiter mit Schritt N“
- Jeden Arbeitsschritt als eigenen Commit sofort pushen und im PR abhaken.

### 2. Umfang

Nur die Dateien, die der project_plan beim Schritt nennt. In anderen Dateien nur:
- Links und Verweise auf Abschnitte, deren Überschrift sich ändert
- Zitate aus den übersetzten Dateien, die dort jetzt englisch lauten (in C2c „Boot-Schleifen erkennen“ in der Ausfallanalyse)
- Links auf eine Datei, die der Schritt umbenennt (siehe unten)
- was der project_plan beim Schritt ausdrücklich nennt

Nicht tun:
- inhaltlich etwas ändern, kürzen, ergänzen oder verbessern
- andere Dateien übersetzen oder das Archiv anfassen
- Bezeichner, Netznamen oder Schlüssel ändern (C5)
- Dateinamen ändern. Ausnahme: Passt ein Dateiname nicht mehr zum englischen Begriff aus dem Glossar (in C2b `refill_tanks.md` zu „reservoir“), im PR fragen. Sagt der Nutzer ja: `git mv` als eigener Commit, alle Links im Repo nachziehen (in alten Einträgen von `log.md` nur das Link-Ziel), bei `check_all.py` `NEU=ALT` angeben
- in decisions mehr ändern als Verweise auf geänderte Abschnittsnamen
- die Prüfskripte ändern, damit ein Fund verschwindet
- **neue Funde in open_questions anlegen** (Ausnahme zu Regel 8 in [doc_rules](doc_rules.md)): Was beim Übersetzen auffällt, im Schritt beheben, wenn es klein ist und in den Umfang passt, sonst nur im PR unter „Funde“ nennen. Bestehende Funde für den Schritt abarbeiten und löschen, die Liste wird nicht länger

Scheint eine Datei zu schwierig für den Schritt (viele Sicherheitsaussagen, unklare Stellen), das im Chat sagen, bevor du weitermachst.

### 3. Regeln für die Übersetzung

- **Zeile für Zeile:** Jede deutsche Zeile wird genau eine englische Zeile. Überschriften bleiben Überschriften, Tabellen behalten die Zahl der Zellen, Listen bleiben Listen, Fettes bleibt fett.
- **Nur die Begriffe aus dem Glossar,** für einen deutschen Begriff immer derselbe englische. Fehlt ein Fachbegriff: im Glossar ergänzen (eigener Commit) und im PR nennen. Das gilt auch für eine Wortwahl aus „Nicht wörtlich übersetzt“, die in anderen Dateien wiederkommt (in C2b „Taste“ → „physical button“): Sie gehört ins Glossar, nicht nur in den PR. Scheint ein Begriff im Glossar falsch oder mehrdeutig: nicht still ändern, im PR fragen.
- **„Leitung“ hat drei Übersetzungen** (Glossar): Eine Zeile der Verbindungstabelle ist *connection*, auch in „Leitungen und Werte in der [Verbindungstabelle]“. Ein Kabel oder Draht ist *wiring* oder *wire*, z. B. „Leitungen für mindestens 7 A“. Zusammensetzungen bleiben übliches Englisch: *signal line*, *address line*, *positive line*. In C2e stand zuerst zweimal „Wiring in the connection table“.
- **Teile eines Herstellers** (z. B. die Teile des Terra 30): Namen wie in der englischen Anleitung des Herstellers, wenn es eine gibt (in C2b vom Nutzer so entschieden, z. B. „cascade spillway“, „flow rate controller“). Die Anleitung liegt nicht im Repo (E129), der Link steht unter „Quellen“. Ist sie nicht zu finden, die Wahl im PR nennen.
- **Schreibweise:** amerikanisches Englisch, Dezimalpunkt. Daten im Text TT.MM.JJJJ, `updated` und Überschriften in `log.md` JJJJ-MM-TT (E136). Währungszeichen vor der Zahl (€99, $25), die Zahl bleibt.
- **Unverändert bleiben:**
  - Zahlen und Einheiten
  - Kennzeichen (R12, GPIO15, X5)
  - E- und V-Nummern
  - Netznamen und alles in `Backticks`, außer den Herkunftskennzeichen am Ende einer Aussage (`[Hersteller]`, `[gemessen]` usw.): Sie werden übersetzt, die Wörter stehen im [Glossar](glossary.md#source-tags). `check_lines.py` meldet sie als Fund „code“, das gehört in den PR
  - Link-Ziele
  - Teilenummern von Herstellern, auch mit Komma (z. B. „MKDS 3/2-5,08“)
  - Aufschriften an den Buchsen (E80), sie ändern sich erst in C5
- **Texte der Oberfläche** (Buttons, Menüs, Meldungen auf der Matrix und in der Web-App, Namen in Apple Home, meist in Anführungszeichen): übersetzen, die Oberfläche ist englisch (E138). Jeden im PR unter „Texte der Oberfläche“ auflisten: Deutsch, Englisch, Zahl der Zeichen. Jedes Label danach im ganzen Repo suchen (außer `archive/`), auch ohne Anführungszeichen (in C2c fehlte „Erledigt“ aus einer Aufzählung „(Gesehen, Erledigt, …)“), Jedes Label kommt ins Glossar (wie „freigeben“ → “Re-enable”). Stellen in noch deutschen Dateien nur im PR nennen, kein Fund in open_questions: Der Schritt, in dem die Datei drankommt, findet das Label im Glossar. Nicht gemeint sind Namen von Abschnitten anderer Dateien (Verweise).
- **Frontmatter:** Die `description` wird mit übersetzt, die Werte von `type` und `status` nicht (das macht C2a).
- **Sicherheitsaussagen genau so stark lassen wie im Original:** muss, nie, nur, sofort, höchstens, mindestens, erst wenn. Nicht verändern:
  - Verneinungen, Bedingungen, Reihenfolgen, Grenzwerte
  - Richtungen: weiter, zurück, über, unter, steigt, fällt (in C2b fehlte einmal „weiter“: „entfernt sich weiter“ wurde „moves away“)
  - Unterbrechungen: aussetzen, Pause, durchgehend (in C2c wurde „setzt nie aus“ zuerst „never stops“, das lässt kurze Pausen zu, richtig ist „never pauses“)
  - High/Low, an/aus, offen/zu
  - sichere Zustände

  Nichts abschwächen, nichts verschärfen.
- **Mehrdeutige Wörter** nach dem Sinn übersetzen und im PR einzeln nennen. Beispiel aus C1: „gesperrt“ hieß dort „not enabled“, nicht „locked out“.
- **Fehler im Original** wörtlich übersetzen, nicht korrigieren. Im PR unter „Funde“ nennen, nicht in open_questions.
- **Ändert sich eine Überschrift:** alle Links mit diesem Anker im ganzen Repo nachziehen, ebenso Verweise in Worten. Diese auch ohne Anführungszeichen suchen: jeden alten Abschnittsnamen in Zeilen mit einem Link auf die Datei (in C2d fehlten zuerst „Siehe Pin-Bilanz in [overview]“ und „im Strombedarf ([power_supply])“). Auch kurze, allgemeine Namen wie „Elektrik“ oder „Plan“ suchen, sie gehen leicht unter (in C2e fehlte zuerst „Elektrik“ im project_plan). In noch deutschen Dateien bleibt der Satz deutsch, nur der Abschnittsname wird englisch. Ebenso Zitate des alten Wortlauts (siehe 2. Umfang).
- **Verweise auf Abschnitte noch deutscher Dateien:** Der Abschnittsname bleibt deutsch und steht in englischen Anführungszeichen, z. B. “Alarmseite” (wie in C2b und C2c). Im PR unter „Deutsch gelassen“ nennen.
- **Diagramme** (Text in Codeblöcken): Nach dem Übersetzen prüfen, dass Klammern, Pfeile und Beschriftungen noch unter dem stehen, worauf sie zeigen. `check_lines.py` prüft nur die Zahl der Zeilen.
- **Liest ein Skript Text aus der Datei** (z. B. `build.py` die Tabelle „Hardware“ im project_plan): so übersetzen, dass das Skript ihn weiter findet.

### 4. Commits

- englisch
- reine Übersetzung getrennt von allem anderen (Glossar, Links, Funde, Plan)
- jeden Commit, der nur übersetzt, in `.git-blame-ignore-revs` eintragen

### 5. Prüfen, bevor du „fertig“ meldest

```
python3 tools/check_all.py --base origin/main <alle Dateien des Schritts>
```

Jeder Fund wird behoben oder im PR mit Grund erklärt. Die Zusammenfassung des Skripts kommt in den PR.

Zeigt der PR denselben Stand wie der Branch? `gh api repos/Johannes-roth/paludarium/pulls/<N> --jq .head.sha` muss gleich `git rev-parse origin/<branch>` sein. In C2d blieb der PR nach Serverfehlern beim Pushen auf dem vorletzten Commit stehen. Wenn nicht gleich: PR schließen und wieder öffnen.

### 6. Abschluss

- erledigte Funde in open_questions löschen
- den Schritt im project_plan löschen und unter „Erledigt“ eintragen, ebenso in der Zeile „Umbau des Repos“ der Tabelle der Prioritäten oben
- ein englischer Satz in `log.md` (E136)
- PR-Beschreibung auf Deutsch, mit diesen Abschnitten:
  - „Gelöscht und wo der Inhalt steht“ (Regel 2 in doc_rules)
  - „Nicht wörtlich übersetzt“: Stelle, Original, Übersetzung, Grund
  - „Deutsch gelassen“: Verweise und Aufschriften an den Buchsen
  - „Texte der Oberfläche“
  - „Neue Begriffe im Glossar“
  - „Funde“
  - „Ergebnis der Prüfung“
  - „Nicht geprüft“
- Der PR bleibt ein Draft. Gemergt wird nach dem Review.

### Fertig ist der Schritt, wenn

- jede Datei, die der project_plan beim Schritt nennt, übersetzt ist
- `tools/check_all.py` für diese Dateien gelaufen ist und jeder Fund behoben oder im PR erklärt ist
- die PR-Beschreibung alle Abschnitte aus 6. hat
- project_plan, open_questions, `log.md` und `.git-blame-ignore-revs` nachgezogen sind, ohne neue Funde in open_questions
- der PR denselben Stand zeigt wie der Branch

Am Ende im Chat: was der Nutzer im Diff besonders ansehen soll, mit den Textstellen auf Deutsch und Englisch.

## Review

Immer in einem frischen Chat, ohne Vorwissen. Du kennst den PR nicht und sollst ihn nicht gut finden müssen: Such Fehler. Nichts ändern, nichts pushen, nichts mergen, bis der Nutzer es verlangt.

### 1. Vorbereiten

- Den offenen PR finden, dessen Titel den Schritt nennt (`gh api repos/Johannes-roth/paludarium/pulls`). Gibt es keinen oder mehrere: nachfragen.
- Den Branch des PR auschecken. Zeigt der PR denselben Stand wie der Branch (siehe 5. Prüfen)? Wenn nicht, ist das ein Fund a).
- Zusätzlich lesen:
  - den Abschnitt „Übersetzungsschritt“ oben: Das waren die Regeln für den PR
  - die PR-Beschreibung
- Den Schritt im project_plan auf `main` lesen, nicht auf dem Branch, denn dort ist er schon gelöscht.

### 2. Prüfungen selbst wiederholen, den Ergebnissen im PR nicht trauen

- `python3 tools/check_all.py --base origin/main <Dateien des Schritts>`
- Ist jeder Fund behoben oder im PR erklärt, und stimmt die Erklärung?
- **Umfang:** `git diff --stat origin/main...HEAD`. Hat sich etwas außerhalb des Schritts geändert, das die Regeln oben nicht erlauben?
- Enthält ein Commit aus `.git-blame-ignore-revs` mehr als Übersetzung?

### 3. Jede geänderte Zeile Deutsch gegen Englisch lesen

```
python3 tools/side_by_side.py --base origin/main <Dateien des Schritts> --context 1
```

Achte besonders auf:
- **Sicherheitsaussagen:**
  - muss/nie/nur/sofort/erst wenn
  - Verneinungen, Bedingungen, Reihenfolgen, Grenzwerte, Richtungen
  - High/Low, an/aus, offen/zu, sichere Zustände
- **Begriffe:** genau der aus dem Glossar, überall derselbe, keine falschen Freunde. Zum Beispiel ist „eventuell“ nicht „eventually“, „Netzteil“ ist „power supply“, „Versorgung“ ist „supply“.
- Sätze, die gut klingen, aber etwas anderes sagen als das Original
- **Ausgelassenes:** Halbsätze, Klammern, Beispiele, Einschränkungen
- deutsche Reste und Texte der Oberfläche
- **Verweise** auf Abschnitte anderer Dateien: Stimmen Name und Anker?
- **Diagramme:** Stehen Klammern, Pfeile und Beschriftungen wie im Original?

### 4. Die Listen im PR nachprüfen

- **„Nicht wörtlich übersetzt“:** Ist jede Abweichung richtig begründet?
- **„Texte der Oberfläche“:** Fehlt ein Text? Nennt der Fund alle Stellen in noch deutschen Dateien? Ist jedes Label kurz genug für die Matrix (etwa 10–12 Zeichen pro Zeile, [device_use](../ux_design/device_use.md))?
- **Funde:** Stimmt jeder Fund? Ist in open_questions kein neuer Fund dazugekommen?
- **Glossar:** Sind neue Begriffe eindeutig und stoßen sie nicht mit bestehenden zusammen? Steht jede Wortwahl, die wiederkommt, im Glossar?

### 5. Ergebnis im Chat, auf Deutsch

- Urteil: mergen ja oder nein
- eine Tabelle: jede Bedingung aus „Fertig ist der Schritt, wenn“ und das Ergebnis
- jeder Fund mit Datei, Zeile, Deutsch, Englisch, warum falsch und Vorschlag. Sortiert nach:
  - a) muss vor dem Merge behoben werden
  - b) sollte behoben werden
  - c) kann bleiben (nur nennen, kein Fund in open_questions)
- was du nicht prüfen konntest
- ob diese Datei etwas klarer sagen sollte, damit der Fehler beim nächsten Schritt nicht wieder passiert

Sagt der Nutzer danach „einarbeiten“, arbeitest du die Funde in den PR ein:
- auf dem Branch des PR
- alle Funde a) bis c), soweit sie in den Umfang passen. Nichts in open_questions eintragen
- `tools/check_all.py` noch einmal laufen lassen
- die PR-Beschreibung um „Nach dem Review ergänzt“ erweitern

Zum Mergen erinnern: „Create a merge commit“, nicht „Squash“, sonst stimmen die Hashes in `.git-blame-ignore-revs` nicht.
