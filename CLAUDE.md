# CLAUDE.md

Projektkontext für Claude. Wird zu Beginn jeder Sitzung gelesen.

## Das Projekt

Steuergerät für ein Nano-Paludarium (DOOA System Terra 30) im Schlafzimmer. Es regelt Temperatur, Nachfüllen (ATO), CO2, Dünger und Nebel, hat eine eigene Plattform (Backend + Web-App) und eine Anbindung an Apple Home über Matter. Im Becken leben Garnelen: Fehler in der Regelung können Tiere töten.

Der Nutzer ist Einsteiger im Programmieren und baut das Projekt mit Claude („Vibe-Coding“). Erklärungen kurz und verständlich halten, Fachbegriffe beim ersten Auftreten erklären. Sprache in Gesprächen: **Deutsch**, auch über englische Inhalte. Doku und Commits vorerst Deutsch, ab Teil C des Umbaus Englisch (E125).

## Stand

Konzept weitgehend fertig, Technik-Review abgeschlossen (Protokoll im Archiv: [`docs/archiv/15_review_protokoll.md`](docs/archiv/15_review_protokoll.md)). Ziel ist, schnell bestellen zu können (E107, Abschnitt „Weg zur Bestellung“ in [project_plan](project/project_plan.md)): Verbindungstabelle, Ausfallanalyse, Checkliste nach Fehlerklassen und zweiter Blick von außen sind erledigt (Schritte 1 bis 4, Schritte 3 und 4 mit Lücken, offen in [open_questions](project/open_questions.md), „Review“). Der zweite Blick auf die Ausfallanalyse ist am 31.10.2026 nachgeholt (Funde AA-01 bis AA-18 im Archiv, offene Vorschläge in [open_questions](project/open_questions.md)). Prio 1–4 ist **bestellt** (DigiKey, Amazon, Eckstein, RS; gemeldet am 31.10.2026, nach einem Schlusscheck, Protokoll im Archiv). Was bestellt wurde, was beim Auspacken zu prüfen ist und was aus der Werkstatt kommen soll, steht in [`hardware/order_list.md`](hardware/order_list.md) (Preise und Lager in der Preismatrix, `hardware/price_matrix.md`). Als Nächstes: Breadboard-Aufbau. Der Doku-Review ist in einen Umbau des Repos verlegt, in zwei Teilen: **Teil A** (Funde aus dem Review in den bestehenden Dateien abarbeiten) ist am 01.11.2026 erledigt, **Teil B** (neue Struktur, Archiv, kürzere Stand-Zeilen, alte Branches, Doku-Review mit der Checkliste) folgt vor dem ersten Code, danach Teil C (Übersetzung, E125) und Teil D (Vorbereitung auf den Code). Plan in [open_questions](project/open_questions.md), „Umbau des Repos“. Veraltetes in der Doku bis dahin nur in [open_questions](project/open_questions.md), „Review“, unter „Funde für den Doku-Review“ notieren, nicht nebenbei aufräumen. Ebenfalls vor dem ersten Code: die offenen Vorschläge aus dem zweiten Blick entscheiden ([open_questions](project/open_questions.md), „Review“). Noch kein Code im Repo. Umsetzung agil in Stufen (E72), Reihenfolge und Prioritäten in [`project/project_plan.md`](project/project_plan.md).

## Wo was steht

- **Einstieg ins Konzept:** [`getting_started/overview.md`](getting_started/overview.md): Leitprinzipien, Systemüberblick. Dateiliste in [`docs/konzept/00_README.md`](docs/konzept/00_README.md), Doku-Regeln in [`project/doc_rules.md`](project/doc_rules.md).
- **Entscheidungen:** [`project/decisions.md`](project/decisions.md). E-Nummern für Entscheidungen, V-Nummern für Verworfenes. **Bevor eine Frage neu diskutiert wird, hier nachsehen.**
- **Offene Fragen:** nur in [`project/open_questions.md`](project/open_questions.md).
- **Review-Funde:** in [`project/open_questions.md`](project/open_questions.md), „Review“, unter „Funde für den Doku-Review“. Ablauf und Checkliste des Technik-Reviews: [`project/review.md`](project/review.md). Protokolle abgeschlossener Reviews im Archiv ([`docs/archiv/`](docs/archiv/index.md), nur lesen, wenn danach gefragt wird).
- **Pins, Leitungen, Bauteilwerte:** nur in [`hardware/connection_table.md`](hardware/connection_table.md). Wer Firmware schreibt, liest dort den Abschnitt „Folgen für die Firmware“.
- **Aufbauplan und maschinenlesbare Netzliste:** [`hardware/assembly_plan/`](hardware/assembly_plan/README.md), erzeugt aus der Verbindungstabelle. Nach jeder Änderung an der Tabelle `python3 hardware/assembly_plan/build.py` laufen lassen und die erzeugten Dateien mit committen. Meldet das Skript Hinweise, sind das Unstimmigkeiten in der Tabelle.
- **Was passiert, wenn ein Bauteil ausfällt:** [`hardware/failure_analysis.md`](hardware/failure_analysis.md).
- **Was bestellt wird (Prio 1–4):** [`hardware/order_list.md`](hardware/order_list.md), erzeugt von Hand aus den Bauteillisten der Verbindungstabelle.
- **Preismatrix (Module bei jedem Händler, Kleinteile seit Durchgang 3 nur bei DigiKey, wird in Durchgängen gefüllt):** [`hardware/price_matrix.md`](hardware/price_matrix.md). Arbeitsweise steht unten in der Datei. Prüfregeln für jede Zeile, Octopart-Exporte und Prüfskript in [`hardware/octopart/`](hardware/octopart/).
- **Projektplan (Reihenfolge, Prioritäten):** [`project/project_plan.md`](project/project_plan.md).
- **Quellen:** als Link im Abschnitt „Quellen“ der Datei, die sie nutzt. Datenblätter und Anleitungen liegen nicht im Repo (E129).

## Technischer Rahmen (Kurzfassung, Details im Konzept)

- Controller: ESP32-S3-DevKitC-1, vorerst Nachbau N16R8 (E118, kein Original lieferbar; Pinzuordnung wie N8R8, E108) mit MCP23017 als I/O-Erweiterung, zwei I²C-Busse (E4, E41, E108). Firmware muss selbst ein Matter-Gerät über WLAN sein (E22).
- Externer Watchdog: ATtiny85, eigenes kleines Programm, **nicht** vom ESP32 aus programmierbar (E44, V31).
- Hauptschalter Vishay SUP53P06-20-E3 (ohne Kühlkörper bis ca. 5 A, vor Prio 6 neu entscheiden) high-side, nur ein, wenn ESP32 **und** Watchdog zustimmen (E43, E112).
- Anzeige: RGB-Matrix 64 × 32 (HUB75, Schieberegister-Zeilentreiber), Bedienung nur über einen Drehencoder mit Druck, Elma E33 auf der Oberseite, bestellt als VT6C2 mit 32 Rasten (E38, E59–E68, E120, Details in [encoder](hardware/display_and_controls/encoder.md)).
- Plattform: Backend-as-a-Service, Web-App (PWA) zuerst. **Welcher Backend-Dienst, ist noch offen** ([platform](software/platform.md), [open_questions](project/open_questions.md)).
- Frameworks und Build-Werkzeuge für Firmware, Backend und Web-App sind noch nicht festgelegt. Nicht stillschweigend festlegen, sondern vorschlagen und als Entscheidung in [decisions](project/decisions.md) eintragen lassen.

## Regeln, die nie gebrochen werden

Aus den Leitprinzipien in `getting_started/overview.md`:

1. **Lebenswichtiges läuft lokal.** Nichts, was die Tiere schützt, darf von WLAN, Apple Home oder dem Backend abhängen.
2. **Das Gerät hat das letzte Wort.** Befehle von außen sind Wünsche und werden gegen die eigenen Grenzen geprüft.
3. **Sichere Zustände in Hardware.** Ohne aktives Signal sind alle Lasten aus. Einzige Ausnahme: die Umwälzpumpe, ihr sicherer Zustand ist „an“ (E5, E58).
4. **Nach einem Fehler wird nichts nachgeholt** (E9).
5. **Calm Tech:** dunkel und still ist der Normalzustand.

Wer Firmware schreibt oder ändert, die Lasten schaltet, prüft sie gegen diese Regeln und gegen [`software/firmware/control.md`](software/firmware/control.md) (Verriegelungen) und [`software/firmware/safety.md`](software/firmware/safety.md) (Ausfallszenarien). Im Zweifel nachfragen statt annehmen.

## Arbeitsweise

- **Vor größeren Änderungen einen kurzen Plan zeigen** und auf Zustimmung warten.
- **Kleine Schritte, aber jeder Schritt ganz.** Eine Funktion oder ein Umbauschritt pro PR, damit der Nutzer jeden einzeln prüfen kann. Innerhalb eines Schritts selbstständig arbeiten, bis er fertig ist, statt nach jedem Teil zu fragen (E126).
- **Jede Aufgabe hat eine Bedingung für „fertig“.** Nennt der Nutzer keine, zu Beginn eine prüfbare vorschlagen (z. B. Tests grün, `build.py` ohne Hinweise, Links funktionieren, Punkt in [open_questions](project/open_questions.md) abgehakt).
- **Fertig heißt geprüft.** Erst prüfen, dann „fertig“ melden. Was sich nicht prüfen ließ, ausdrücklich nennen.
- **Nicht zu früh aufhören.** Offene Punkte als Checkliste führen. Nicht mit einer Zusammenfassung oder einer Ankündigung des nächsten Schritts enden, solange noch etwas offen ist und keine Frage an den Nutzer den Weg blockiert.
- **Wie der Nutzer Aufgaben stellt**, steht in [`project/working_with_claude.md`](project/working_with_claude.md).
- **Konzeptänderungen über einen eigenen Branch und Pull Request**, damit Kürzungen im Diff sichtbar sind. Nichts aus dem Konzept löschen, ohne es im PR zu nennen.
- **Doku-Regeln aus `project/doc_rules.md` einhalten:** jede Information an genau einem Ort, Entscheidungen mit E-Nummer in [decisions](project/decisions.md), offene Fragen nur in [open_questions](project/open_questions.md), jede Änderung mit einem Eintrag im Änderungsprotokoll [`log.md`](log.md) statt in Stand-Zeilen, Frontmatter pflegen (E127).
- Wenn Code eine Entscheidung trifft, die im Konzept fehlt: im Konzept nachtragen oder als offene Frage in [open_questions](project/open_questions.md) eintragen.
- **Bestellungen:** „vorhanden“ oder „liegt bei“ gilt erst, wenn der Nutzer nachgesehen hat. Vor jeder Bestellung den Abschnitt „Damit nichts fehlt“ in der Bestellliste durchgehen. Ein Teil kommt erst ins Konzept, wenn es bei mindestens zwei Händlern für Privatkunden lieferbar ist und nicht ausläuft.
- **Keine Geheimnisse im Repo:** WLAN-Daten, Backend-Schlüssel, Matter-Pairing-Code gehören in eine `.env`-Datei oder eine andere Datei, die in `.gitignore` steht.
