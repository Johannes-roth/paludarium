---
type: thema
status: aktuell
description: "Wie der Nutzer Claude Aufgaben stellt: eine Aufgabe pro Chat, Vorlage mit Bedingung für „fertig“, Vorlagen für Übersetzungsschritt und Review in Teil C, Effort-Stufe und wo Claude arbeitet."
decisions: [E126, E137]
---
# Arbeiten mit Claude

Diese Datei ist für den Nutzer: wie man Claude eine Aufgabe gibt, damit das Ergebnis stimmt und nicht nachgearbeitet werden muss. Die Regeln, an die sich Claude selbst hält, stehen kurz in der [`CLAUDE.md`](../CLAUDE.md) unter „Arbeitsweise“. Warum es diese Regeln gibt, steht in E126 in [decisions](decisions.md).

## Eine Aufgabe, ein Chat

- **Pro Aufgabe ein neuer Chat**, zum Beispiel ein Schritt des Umbaus oder eine Funktion der Firmware. Ein langer Chat schleppt alten Kontext mit, Claude verwechselt dann leichter alte und neue Stände.
- **Reviews immer in einem frischen Chat**, ohne Vorwissen. Wer etwas selbst geschrieben hat, übersieht die eigenen Fehler (wie beim „zweiten Blick von außen“ in [review](review.md)).
- Was zwischen zwei Chats weitergegeben werden muss, gehört ins Repo (meist in [open_questions](open_questions.md)), nicht nur in den Chat.

## Vorlage für eine Aufgabe

Claude arbeitet am besten, wenn die **ganze Aufgabe** auf einmal kommt, mit einer klaren Bedingung, wann sie fertig ist. Dann plant Claude die Schritte selbst und arbeitet durch, statt nach jedem Schritt zu fragen.

```
Ziel: [Was am Ende anders sein soll und warum.]

Lies zuerst: [Dateien und Abschnitte, z. B. „project_plan, Umbau des Repos“, E-Nummern.]

Aufgabe:
1. [...]
2. [...]

Nicht tun: [Was ausdrücklich nicht dazugehört, z. B. „keine Dateinamen ändern“.]

Arbeitsweise: [z. B. „Erst einen kurzen Plan zeigen und auf Zustimmung warten.“
Branch claude/..., ein PR.]

Fertig ist die Aufgabe, wenn: [prüfbare Liste, z. B. PR offen, Tests grün,
build.py ohne Hinweise, alle Links funktionieren, erledigter Punkt aus open_questions gelöscht.]
```

**Gute Bedingungen für „fertig“** kann man nachprüfen: „Tests laufen grün“, „`build.py` meldet keine Hinweise“, „jede Anforderung hat ein Prüfkriterium“. Schlecht sind Bedingungen wie „sieht gut aus“ oder „ist ordentlich“.

## Vorlagen für Teil C (Übersetzung)

Für jeden Übersetzungsschritt aus Teil C im [project_plan](project_plan.md#teil-c-übersetzung-ins-englische-e125) zwei Chats: erst der Schritt mit der ersten Vorlage, dann in einem **frischen Chat** das Review mit der zweiten. Gemergt wird erst nach dem Review (E137). Welches Modell ein Schritt braucht, steht im project_plan beim Schritt. Für beide Vorlagen reicht die Effort-Stufe „high“.

Ausfüllen muss man nur, was in eckigen Klammern steht: den Schritt (z. B. C2b) und den vorherigen PR. Welche Dateien zum Schritt gehören, steht im project_plan. Die Vorlagen bleiben deutsch, auch wenn diese Datei übersetzt wird (E137).

Findet das Review etwas, reicht im selben Review-Chat: „Arbeite die Funde a) und b) in den PR ein.“

### Übersetzungsschritt

```
Arbeitsweise:
- Repo in der Sandbox klonen und CLAUDE.md lesen.
- Änderungen nur auf einem Branch claude/<schritt>-<kurzbeschreibung>, nie direkt
  auf main. Push und PR per GitHub-API, PR-Titel beginnt mit [Claude].
- Den Token niemals in Dateien, Commits oder PR-Texte schreiben und nicht im Chat
  wiederholen.
- Früh einen Draft-PR mit einer Checkliste der Schritte öffnen, jeden Schritt als
  eigenen Commit sofort pushen und im PR abhaken, oben „Weiter mit Schritt N“.

Voraussetzung: PR #[…] ist gemerged. Wenn nicht, zuerst nachfragen.

Ziel: Umbau [C2b] aus project/project_plan.md, Teil C: die Dateien dieses Schritts
ins Englische übersetzen (E125, E136, E137).

1. Lesen:
   - CLAUDE.md, dazu hardware_design/CLAUDE.md, wenn der Schritt Dateien dort hat
   - in project/project_plan.md Teil C, vor allem [C2b] mit der Liste der Dateien
   - in project/decisions.md E125, E136 und E137
   - in project/doc_rules.md Regel 2 und „Frontmatter“
   - project/glossary.md ganz
   - in project/open_questions.md unter „Review“ die Funde für [C2b], dazu
     „Sprache der Oberfläche“
   - tools/README.md

2. Umfang: nur die Dateien, die project_plan bei [C2b] nennt. In anderen Dateien
   nur Links und Verweise auf Abschnitte, deren Überschrift sich ändert, und was
   project_plan bei [C2b] ausdrücklich nennt.
   Nicht tun:
   - inhaltlich etwas ändern, kürzen, ergänzen oder verbessern
   - andere Dateien übersetzen oder das Archiv anfassen
   - Dateinamen, Bezeichner, Netznamen oder Schlüssel ändern (C5)
   - in decisions mehr ändern als Verweise auf geänderte Abschnittsnamen
   - die Prüfskripte ändern, damit ein Fund verschwindet
   Scheint eine Datei für diesen Schritt zu schwierig (viele Sicherheitsaussagen,
   unklare Stellen), das im Chat sagen, bevor du weitermachst.

3. Regeln für die Übersetzung:
   - Zeile für Zeile: Jede deutsche Zeile wird genau eine englische Zeile.
     Überschriften bleiben Überschriften, Tabellen behalten die Zahl der Zellen,
     Listen bleiben Listen, Fettes bleibt fett.
   - Nur die Begriffe aus dem Glossar, für einen deutschen Begriff immer derselbe
     englische. Fehlt ein Fachbegriff: im Glossar ergänzen (eigener Commit) und
     im PR nennen. Scheint ein Begriff im Glossar falsch oder mehrdeutig: nicht
     still ändern, im PR fragen.
   - Amerikanisches Englisch, Dezimalpunkt. Daten im Text TT.MM.JJJJ, `updated`
     und Überschriften in log.md JJJJ-MM-TT (E136).
   - Unverändert bleiben: Zahlen und Einheiten, Kennzeichen (R12, GPIO15, X5),
     E- und V-Nummern, Netznamen, alles in `Backticks`, Link-Ziele, Teilenummern
     von Herstellern (auch mit Komma, z. B. „MKDS 3/2-5,08“), Aufschriften am
     Gerät (E80).
   - Texte, die Gerät oder App anzeigen sollen (Buttons, Menüs, Meldungen in
     Anführungszeichen): so, wie es open_questions unter „Sprache der Oberfläche“
     sagt. Ist das noch offen: deutsch lassen und im PR auflisten.
   - Die description im Frontmatter wird mit übersetzt, die Werte von type und
     status nicht (C2a).
   - Sicherheitsaussagen genau so stark lassen wie im Original: muss, nie, nur,
     sofort, höchstens, mindestens, erst wenn. Verneinungen, Bedingungen,
     Reihenfolgen, Grenzwerte, High/Low, an/aus, offen/zu und sichere Zustände
     nicht verändern. Nichts abschwächen, nichts verschärfen.
   - Mehrdeutige Wörter nach dem Sinn übersetzen und im PR einzeln nennen
     (Beispiel aus C1: „gesperrt“ hieß dort „not enabled“, nicht „locked out“).
   - Fehler im Original wörtlich übersetzen, nicht korrigieren. Als Fund in
     open_questions unter „Funde für den Doku-Review“ notieren und im PR nennen.
   - Ändert sich eine Überschrift: alle Links mit diesem Anker im ganzen Repo
     nachziehen, ebenso Verweise in Worten. In noch deutschen Dateien bleibt der
     Satz deutsch, nur der Abschnittsname wird englisch.
   - Liest ein Skript Text aus der Datei (z. B. build.py die Tabelle „Hardware“
     im project_plan): so übersetzen, dass das Skript ihn weiter findet.

4. Commits:
   - englisch
   - reine Übersetzung getrennt von allem anderen (Glossar, Links, Funde, Plan)
   - jeden Commit, der nur übersetzt, in .git-blame-ignore-revs eintragen

5. Prüfen, bevor du „fertig“ meldest:
   python3 tools/check_all.py --base origin/main <alle übersetzten Dateien>
   Jeder Fund wird behoben oder im PR mit Grund erklärt. Die Zusammenfassung des
   Skripts kommt in den PR.

6. Abschluss:
   - erledigte Funde löschen
   - [C2b] im project_plan löschen und unter „Erledigt“ eintragen
   - ein englischer Satz in log.md (E136)
   - PR-Beschreibung auf Deutsch, mit den Abschnitten:
     „Gelöscht und wo der Inhalt steht“ (Regel 2 in doc_rules),
     „Nicht wörtlich übersetzt“ (Stelle, Original, Übersetzung, Grund),
     „Deutsch gelassen“ (Texte in Anführungszeichen und Verweise),
     „Neue Begriffe im Glossar“, „Funde“, „Ergebnis der Prüfung“, „Nicht geprüft“
   - der PR bleibt ein Draft, gemergt wird nach dem Review

Fertig ist es, wenn:
- tools/check_all.py für alle Dateien des Schritts gelaufen ist und jeder Fund
  behoben oder im PR erklärt ist
- jede Datei aus project_plan bei [C2b] übersetzt ist
- die PR-Beschreibung alle Abschnitte aus Schritt 6 hat
- project_plan, open_questions, log.md und .git-blame-ignore-revs nachgezogen sind

Am Ende im Chat: was ich im Diff besonders ansehen soll, mit den Textstellen auf
Deutsch und Englisch.
```

### Review eines Übersetzungsschritts

Immer in einem frischen Chat, mit Opus.

```
Review von PR #[…] (Umbau [C2b], Übersetzung ins Englische). Du kennst den PR nicht
und sollst ihn nicht gut finden müssen: Such Fehler.

Arbeitsweise: Repo in der Sandbox klonen, CLAUDE.md lesen, den PR-Branch auschecken,
main fetchen. Nichts ändern, nichts pushen, nichts mergen, bis ich es verlange.
Den Token niemals in Dateien, Commits oder PR-Texte schreiben und nicht im Chat
wiederholen.

1. Lesen:
   - in project/decisions.md E125, E136 und E137
   - project/glossary.md
   - in project/working_with_claude.md die Vorlage „Übersetzungsschritt“: Das
     waren die Regeln für den PR
   - in project/project_plan.md den Schritt [C2b] (auf main, mit der Liste der
     Dateien)
   - die PR-Beschreibung

2. Prüfungen selbst wiederholen, den Ergebnissen im PR nicht trauen:
   - python3 tools/check_all.py --base origin/main <Dateien des Schritts>
   - Ist jeder Fund behoben oder im PR erklärt, und stimmt die Erklärung?
   - Umfang: git diff --stat origin/main...HEAD. Hat sich etwas außerhalb des
     Schritts geändert, das die Vorlage nicht erlaubt?
   - Enthält ein Commit aus .git-blame-ignore-revs mehr als Übersetzung?

3. Jede geänderte Zeile Deutsch gegen Englisch lesen:
   python3 tools/side_by_side.py --base origin/main <Dateien> --context 1
   Achte besonders auf:
   - Sicherheitsaussagen: muss/nie/nur/sofort/erst wenn, Verneinungen,
     Bedingungen, Reihenfolgen, Grenzwerte, High/Low, an/aus, offen/zu,
     sichere Zustände
   - Begriffe: genau der aus dem Glossar, überall derselbe, keine falschen
     Freunde (z. B. „eventuell“ ist nicht „eventually“, „Netzteil“ ist
     „power supply“, „Versorgung“ ist „supply“)
   - Sätze, die gut klingen, aber etwas anderes sagen als das Original
   - Ausgelassenes: Halbsätze, Klammern, Beispiele, Einschränkungen
   - deutsche Reste und Texte der Oberfläche
   - Verweise auf Abschnitte anderer Dateien: Stimmen Name und Anker?

4. Die Listen im PR nachprüfen:
   - „Nicht wörtlich übersetzt“: Ist jede Abweichung richtig begründet?
   - Funde: Stimmt jeder Fund, und steht er schon so auf main?
   - Glossar: Sind neue Begriffe eindeutig und stoßen sie nicht mit
     bestehenden zusammen?

5. Ergebnis im Chat, auf Deutsch:
   - Urteil: mergen ja/nein
   - Tabelle: jede Bedingung für „fertig“ aus der Vorlage und das Ergebnis
   - jeder Fund mit Datei, Zeile, Deutsch, Englisch, warum falsch, Vorschlag,
     sortiert nach: a) muss vor dem Merge behoben werden, b) sollte behoben
     werden, c) kann als Fund in open_questions
   - was du nicht prüfen konntest
   - ob die Vorlage „Übersetzungsschritt“ etwas klarer sagen sollte, damit der
     Fehler beim nächsten Schritt nicht wieder passiert

Danach sage ich, ob du die Funde in den PR einarbeiten sollst. Beim Mergen:
„Create a merge commit“, nicht „Squash“, sonst stimmen die Hashes in
.git-blame-ignore-revs nicht.
```

## Wenn Claude zu früh aufhört

Endet Claude mit einer Zusammenfassung, obwohl noch etwas offen ist, reicht eine kurze Antwort, die die offenen Punkte nennt: „Mach weiter mit Punkt 4 und 5.“ Mehr als zwei- oder dreimal nachschieben lohnt sich nicht. Hängt die Aufgabe dann noch, lieber in einem neuen Chat mit einer genaueren Aufgabe neu anfangen.

## Wie gründlich Claude nachdenkt

- **„Denk gründlich nach“ in den Prompt zu schreiben bringt wenig.** Wie viel Claude nachdenkt, stellt man über die Effort-Stufe ein, in Claude Code über das Modell- bzw. Effort-Menü.
- **Normalerweise reicht „medium“**, die Voreinstellung bei Claude Opus 5.5.
- **Höher („high“ oder „xhigh“) für Arbeit, bei der Fehler teuer sind:** Firmware, die Lasten schaltet, Sicherheitsprüfungen, Reviews der Ausfallanalyse.

## Wo Claude arbeitet

- **In der Cloud** (claude.ai bzw. Claude Code im Browser): für Doku, Konzept, Backend, Web-App und alles, was keine Hardware braucht. Das Repo kommt von GitHub, Änderungen gehen per PR zurück.
- **Lokal** (Claude Code in der Desktop-App oder in VS Code): sobald das Board am USB hängt. Nur dort kann Claude flashen und die Ausgaben der seriellen Konsole lesen. Vor jedem Flashen über USB den ATtiny stromlos ziehen (E114).
- **Kein weiteres KI-Werkzeug** wie Cursor (E126).
