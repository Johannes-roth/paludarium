# CLAUDE.md

Projektkontext für Claude. Wird zu Beginn jeder Sitzung gelesen.

## Das Projekt

Steuergerät für ein Nano-Paludarium (DOOA System Terra 30) im Schlafzimmer. Es regelt Temperatur, Nachfüllen (ATO), CO2, Dünger und Nebel, hat eine eigene Plattform (Backend + Web-App) und eine Anbindung an Apple Home über Matter. Im Becken leben Garnelen: Fehler in der Regelung können Tiere töten.

Der Nutzer ist Einsteiger im Programmieren und baut das Projekt mit Claude („Vibe-Coding“). Erklärungen kurz und verständlich halten, Fachbegriffe beim ersten Auftreten erklären. Sprache in Gesprächen: **Deutsch**, auch über englische Inhalte. Doku und Commits vorerst Deutsch, ab Teil C des Umbaus Englisch (E125).

Wo das Projekt steht und was als Nächstes kommt: [overview](project/overview.md#where-the-project-stands), „Where the project stands“, und [project_plan](project/project_plan.md).

## Regeln, die nie gebrochen werden

Aus den Leitprinzipien in [`project/overview.md`](project/overview.md#the-guiding-principles):

1. **Lebenswichtiges läuft lokal.** Nichts, was die Tiere schützt, darf von WLAN, Apple Home oder dem Backend abhängen.
2. **Das Gerät hat das letzte Wort.** Befehle von außen sind Wünsche und werden gegen die eigenen Grenzen geprüft.
3. **Sichere Zustände in Hardware.** Ohne aktives Signal sind alle Lasten aus. Einzige Ausnahme: die Umwälzpumpe, ihr sicherer Zustand ist „an“ (E5, E58).
4. **Nach einem Fehler wird nichts nachgeholt** (E9).
5. **Calm Tech:** dunkel und still ist der Normalzustand.

Wer Firmware schreibt oder ändert, die Lasten schaltet, prüft sie gegen diese Regeln und gegen [`software_design/firmware/control.md`](software_design/firmware/control.md) („Interlocks and safety rules“) und [`software_design/firmware/safety.md`](software_design/firmware/safety.md) („Failure scenarios“). Im Zweifel nachfragen statt annehmen.

## Arbeitsweise

- **Vor größeren Änderungen einen kurzen Plan zeigen** und auf Zustimmung warten.
- **Kleine Schritte, aber jeder Schritt ganz.** Eine Funktion oder ein Umbauschritt pro PR, damit der Nutzer jeden einzeln prüfen kann. Innerhalb eines Schritts selbstständig arbeiten, bis er fertig ist, statt nach jedem Teil zu fragen (E126).
- **Jede Aufgabe hat eine Bedingung für „fertig“.** Nennt der Nutzer keine, zu Beginn eine prüfbare vorschlagen (z. B. Tests grün, `build.py` ohne Hinweise, Links funktionieren, erledigter Punkt aus [open_questions](project/open_questions.md) gelöscht).
- **Fertig heißt geprüft.** Erst prüfen, dann „fertig“ melden. Was sich nicht prüfen ließ, ausdrücklich nennen.
- **Nicht zu früh aufhören.** Offene Punkte als Checkliste führen. Nicht mit einer Zusammenfassung oder einer Ankündigung des nächsten Schritts enden, solange noch etwas offen ist und keine Frage an den Nutzer den Weg blockiert.
- **Wie der Nutzer Aufgaben stellt**, steht in [`project/working_with_claude.md`](project/working_with_claude.md).
- **Konzeptänderungen über einen eigenen Branch und Pull Request**, damit Kürzungen im Diff sichtbar sind. Nichts aus dem Konzept löschen, ohne es im PR zu nennen.
- **Doku-Regeln aus `project/doc_rules.md` einhalten:** jede Information an genau einem Ort, Entscheidungen mit E-Nummer in [decisions](project/decisions.md), offene Fragen nur in [open_questions](project/open_questions.md), jede Änderung mit einem Eintrag im Änderungsprotokoll [`log.md`](log.md) statt in Stand-Zeilen, Frontmatter pflegen (E127).
- **Veraltetes nicht nebenbei aufräumen.** Was beim Arbeiten an Veraltetem oder an Verstößen gegen die Doku-Regeln auffällt, in [open_questions](project/open_questions.md), „Review“, unter „Findings for the documentation review“ notieren (Regel 8 in [doc_rules](project/doc_rules.md)).
- **Nichts stillschweigend festlegen.** Frameworks und Build-Werkzeuge für Firmware, Backend und Web-App sind noch nicht festgelegt. Nicht stillschweigend festlegen, sondern vorschlagen und als Entscheidung in [decisions](project/decisions.md) eintragen lassen.
- Wenn Code eine Entscheidung trifft, die im Konzept fehlt: im Konzept nachtragen oder als offene Frage in [open_questions](project/open_questions.md) eintragen.
- **Keine Geheimnisse im Repo:** WLAN-Daten, Backend-Schlüssel, Matter-Pairing-Code gehören in eine `.env`-Datei oder eine andere Datei, die in `.gitignore` steht.

## Wo was steht

Was in einer Datei steht, zeigt ihre `description` im Frontmatter. Zuerst die Beschreibungen ansehen (z. B. `grep -r '^description:' hardware_design/`) und nur öffnen, was gebraucht wird. Die [README](README.md) führt zu allen Bereichen.

- **Einstieg ins Konzept:** [`project/overview.md`](project/overview.md): Leitprinzipien, Systemüberblick, wo das Projekt steht. Begriffe im [Glossar](project/glossary.md), Doku-Regeln in [`project/doc_rules.md`](project/doc_rules.md).
- **Entscheidungen:** [`project/decisions.md`](project/decisions.md). E-Nummern für Entscheidungen, V-Nummern für Verworfenes. **Bevor eine Frage neu diskutiert wird, hier nachsehen.**
- **Offene Fragen:** nur in [`project/open_questions.md`](project/open_questions.md).
- **Review-Funde:** in [`project/open_questions.md`](project/open_questions.md), „Review“, unter „Findings for the documentation review“. Ablauf und Checkliste des Technik-Reviews: [`project/review.md`](project/review.md). Protokolle abgeschlossener Reviews im Archiv ([`archive/`](archive/), nur lesen, wenn danach gefragt wird).
- **Projektplan (Reihenfolge, Prioritäten):** [`project/project_plan.md`](project/project_plan.md).
- **Hardware:** Wer in `hardware_design/` arbeitet, liest zuerst [`hardware_design/CLAUDE.md`](hardware_design/CLAUDE.md): was dort wo steht, wie `build.py` läuft und was bei Bestellungen gilt. Pins, Leitungen und Bauteilwerte stehen nur in [`hardware_design/connection_table.md`](hardware_design/connection_table.md). Wer Firmware schreibt, liest dort den Abschnitt „Firmware implications“. Der Einkauf (Bestellliste, Preismatrix, Octopart) liegt in [`hardware_design/procurement/`](hardware_design/procurement/).
- **Software (nur das Konzept):** [`software_design/`](software_design/): Architektur, Firmware in [`software_design/firmware/`](software_design/firmware/), Plattform, Apple Home. Der Code kommt in den Hauptordner `src/` (E133).
- **Bedienung und Alarme:** [`ux_design/`](ux_design/). **Gehäuse, Vorratstanks, Becken:** [`industrial_design/`](industrial_design/).
- **Übersetzungsschritte aus Teil C und ihr Review:** Ablauf in [`project/translation_steps.md`](project/translation_steps.md), Prüfskripte in [`tools/`](tools/README.md) (E137).
- **Änderungsprotokoll:** [`log.md`](log.md), das Neueste oben.
- **Archiv:** [`archive/`](archive/): abgeschlossene Reviews, Vorbilder, Marktübersichten, Herleitungen. **`archive/` nur lesen, wenn danach gefragt wird.**
- **Quellen:** als Link im Abschnitt „Quellen“ der Datei, die sie nutzt. Datenblätter und Anleitungen liegen nicht im Repo (E129).
