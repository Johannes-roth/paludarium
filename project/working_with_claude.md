---
type: thema
status: aktuell
description: "Wie der Nutzer Claude Aufgaben stellt: eine Aufgabe pro Chat, Vorlage mit Bedingung für „fertig“, die zwei Zeilen für Übersetzungsschritt und Review in Teil C, Effort-Stufe und wo Claude arbeitet."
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

Pro Schritt aus Teil C im [project_plan](project_plan.md#teil-c-übersetzung-ins-englische-e125) zwei Chats. Du ersetzt nur `C2b` durch den Schritt. Was Claude dann tut, steht in [translation_steps](translation_steps.md) (E137).

**1. Chat, der Schritt selbst.** Modell wie beim Schritt im project_plan, Effort „high“:

```
Übersetzungsschritt C2b. Arbeite nach project/translation_steps.md.
```

**2. Chat, das Review,** erst wenn der PR aus dem 1. Chat offen ist. Immer ein frischer Chat, Opus, Effort „high“:

```
Review C2b. Arbeite nach project/translation_steps.md.
```

Findet das Review etwas, schreibst du im Review-Chat: „Arbeite die Funde ein.“ Danach mergen, mit „Create a merge commit“.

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
