# 15 · Review

*Angelegt am 22. Oktober 2026. Die Checklisten wachsen mit: Jedes Mal, wenn eine neue Art von Fehler auffällt, kommt sie hier dazu. Stand: 26. Oktober 2026 (README-Review, Funde zu 00 erledigt, Umzug ins Git-Repo vorgemerkt).*

Zwei Arten von Review:

1. **Technik-Review:** Passen die Bauteile zusammen? Was passiert, wenn eines ausfällt?
2. **Doku-Review:** Ist das Konzept widerspruchsfrei, aktuell und verständlich?

Wann: Der **große Technik-Review** findet statt, wenn alle Hardware-Komponenten stehen. Der **Doku-Review** bei jedem Meilenstein (z. B. Hardware vollständig, vor dem Breadboard, vor dem Gehäuse). Beide am besten mit frischem Blick, also von jemandem ohne Vorwissen aus den Gesprächen: ein separater Claude-Durchgang und, wo möglich, Menschen mit Erfahrung (z. B. das Forum mikrocontroller.net).

---

## Teil 1 · Technik-Review

### Warum

Viele Fehler entstehen an den **Schnittstellen zwischen Teilen**: Jedes Teil ist für sich richtig, nur zusammen passt es nicht. Beim Lesen einer Bauteilliste fallen sie nicht auf. Beispiele aus den Gesprächen vom 22. und 23.10.2026:

- Ein Hauptschalter auf der Masse-Seite hätte im Notfall Ströme über die Signalleitungen in den ESP32 geschickt ([14](14_watchdog_hauptschalter.md)).
- Das Systemschema zeigte den Sicherungsblock **vor** dem Hauptschalter. Dann hätte ein einzelner Schalter mehrere getrennt abgesicherte Zweige schalten müssen, was nicht geht ([02](02_hardware.md), E48).
- Die 10-A-Sicherung im Peltier-Zweig löst bei einem Kurzschluss vermutlich nicht aus, weil das Netzteil vorher selbst abschaltet. Erst das Datenblatt des Netzteils hat das gezeigt ([02](02_hardware.md), E48).
- Der Wartungsmodus sollte laut [03](03_firmware_und_betrieb.md) „alle Pumpen“ stoppen, die Umwälzpumpe hing laut [02](02_hardware.md) aber ungeschaltet am 5-V-Kreis. Beim Wasserwechsel wäre sie trocken gelaufen (E58). Fiel erst auf, als Bedienkonzept und Hardware nebeneinander gelesen wurden.

### Schritt 1 · Schaltplan statt Bauteilliste

Jede Leitung wird gezeichnet: woher, wohin, welche Spannung, auf welche Masse bezogen. Zuerst als **Verbindungstabelle**, später als Schaltplan (KiCad, kostenlos). Das ist ohnehin der Schritt vor dem Breadboard.

| Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Bemerkung |
|---|---|---|---|---|---|---|
| *Beispiel:* ESP32 GPIOx | BC547 Nr. 1, Basis (über 10 kΩ) | Freigabe Hauptschalter | 3,3 V | GND | Stiftleiste | Pull-down an der Basis |
| *Beispiel:* Hauptschalter | F2 (10 A) | 12 V, bis 10 A | 12 V | GND | Schraubklemme 5,08 mm | Leitung 1,5 mm² |

Die Spalte **Ausführung** legt pro Verbindung fest, wie sie auf den EPLZON-Platinen umgesetzt wird: Stiftleiste (Signale, unter ca. 3 A), Schraubklemme 5,08 mm (Leistungspfade) oder verlötet (E49, [02](02_hardware.md)).

### Schritt 2 · Ausfallanalyse pro Bauteil (vereinfachte FMEA)

Eine Zeile pro Bauteil. Steht bei einer gefährlichen Folge in der Spalte „Wer merkt es?“ **„niemand“**, ist eine Lücke gefunden.

| Bauteil | Wie kann es ausfallen? | Was passiert im Becken? | Wer merkt es? | Was schützt? |
|---|---|---|---|---|
| *Beispiel:* D4184 Heizer | Legiert durch (leitet dauerhaft) | Heizt ohne Ende | Firmware (Temperatur steigt) | Hauptschalter, fester Thermostat im Heizer (grob, bis ca. 28,5 °C) |
| *Beispiel:* Peltier-Zweig | Kurzschluss | Ganzes Gerät startet neu, Netzteil schaltet kurz ab | Firmware (Neustart nach Freigabe, E48) | Hauptschalter beim Neustart aus, Sperre nach N Versuchen |

Ausfallarten, die man für jedes Teil durchgeht: bleibt aus · bleibt an · liefert falsche Werte · hängt · Versorgung fehlt · Kabel ab oder Wackelkontakt · Kurzschluss.

### Schritt 3 · Checkliste nach Fehlerklassen

Für jede Verbindung und jeden Betriebszustand:

- [ ] **Masse und Rückströme:** Wird irgendwo eine Masse geschaltet? Wohin fließt der Strom, wenn ein Teil stromlos ist, aber noch Signalleitungen hat?
- [ ] **Zustandswechsel:** Was passiert beim Einschalten, Booten, Absturz, Reset, Abschalten, Firmware-Update? Was tun die Pins in jeder dieser Phasen?
- [ ] **Sicherer Zustand pro Last:** Ist „aus“ wirklich für jede Last der sichere Zustand? Lebenserhaltung (z. B. Umwälzpumpe, E58) kann die Ausnahme sein.
- [ ] **Betriebsmodi gegen Hardware:** Kann die Hardware alles, was ein Modus verspricht (z. B. „Wartung stoppt alle Pumpen“)? Hat jede Last, die ein Modus schalten soll, einen Schalter?
- [ ] **Spannungspegel:** 3,3 V gegen 5 V gegen 12 V. Erkennt jeder Eingang den Pegel sicher? Verträgt jeder Eingang die höchste Spannung, die anliegen kann?
- [ ] **Offene Eingänge:** Was passiert, wenn ein Eingang offen hängt (Pin hochohmig, Kabel ab)? Ist der Zustand dann sicher?
- [ ] **Einschaltströme und Spannungseinbrüche:** Motoren, Kondensatoren, Peltier. Kann ein Anlaufstrom den ESP32 zurücksetzen? Kann der Ladestrom der Kondensatoren hinter einem Schalter das Netzteil abschalten lassen (sanftes Einschalten, E48)?
- [ ] **Strombelastbarkeit:** Stecker, Buchsenleisten (meist nur 3 A), Leitungen, Leiterbahnen, Sicherungshalter (manche nur 6,3 A). Alles **vor** den Zweigsicherungen muss den Höchststrom des Netzteils aushalten (20 A, E49).
- [ ] **Reihenfolge von Schaltern und Sicherungen:** Sitzt jede Sicherung so, dass sie wirklich nur ihren Zweig schützt? Kann ein gemeinsamer Schalter dahinter überhaupt noch getrennte Zweige schalten?
- [ ] **Auslösen der Sicherungen:** Fließt bei einem Kurzschluss genug Strom, damit die Sicherung auslöst, bevor das Netzteil selbst abschaltet (Hiccup-Modus)? Was passiert sonst mit dem Rest des Geräts?
- [ ] **Neustart-Schleifen:** Kann ein Fehler das Gerät immer wieder neu starten lassen, ohne dass jemand mitzählt (Watchdog, Kurzschluss, Absturz beim Einschalten einer Last)?
- [ ] **Wärme:** Was wird warm? Ist Luft da? Kühlkörper nötig?
- [ ] **Feuchte, Nebel, Kondensat:** Wo kann Wasser hin? Läuft Kondensat von der Elektronik weg?
- [ ] **Verwechselbare Stecker:** Kann man etwas falsch herum oder an die falsche Buchse stecken?
- [ ] **Störungen:** Motoren, Ultraschall, WLAN, PWM neben empfindlichen Sensorleitungen?
- [ ] **Unabhängigkeit der Schutzschichten:** Hängen zwei Schutzschichten heimlich vom selben Bauteil ab (gleiche Versorgung, gleicher Bus, gleiche Firmware)?
- [ ] **Datenblatt der Versorgung:** Wie verhält sich das Netzteil bei Überlast und Kurzschluss? Passt das zu Sicherungen und Firmware?
- [ ] **Lieferbarkeit:** Läuft ein Bauteil aus? Gibt es einen Ersatztyp? SMD vermeiden. Ist es einfach zu kaufen (E49)?

### Schritt 4 · Zweiter Blick von außen

Jemand, der nicht am Konzept mitgeschrieben hat, prüft Verbindungstabelle und Ausfallanalyse.

---

## Teil 2 · Doku-Review

### Regeln

Die Regeln für die Doku stehen in [00_README.md](00_README.md) (Abschnitt „Regeln für die Doku“). Der Review prüft, ob sie eingehalten werden.

### Checkliste

- [ ] **Widersprüche:** Sagen zwei Dateien zum selben Thema etwas anderes?
- [ ] **Veraltetes:** Stehen Aussagen drin, die durch spätere Entscheidungen überholt sind? („wird noch gewählt“ bei gewählten Teilen, Kaufhinweise nach dem Kauf, Rechnungen mit alten Annahmen)
- [ ] **Doppeltes:** Steht dieselbe Information an mehreren Orten, statt zu verlinken?
- [ ] **Offene Fragen außerhalb von 08:** Jede offene Frage gehört nach [08](08_offene_fragen_und_ideen.md), andere Dateien verlinken dorthin.
- [ ] **Entscheidungen ohne Eintrag in 07:** Jede Entscheidung hat eine E-Nummer, jede Ablehnung eine V-Nummer.
- [ ] **Tote Verweise:** Zeigen alle Links und Nummern (E, V, Dateien) auf etwas, das existiert und passt?
- [ ] **Stand-Datum:** Ist es bei geänderten Dateien aktuell?
- [ ] **Verständlichkeit:** Kann jemand Neues jede Datei verstehen, ohne die Gespräche zu kennen? Werden Fachbegriffe beim ersten Auftreten erklärt?

### Erste Funde (22.10.2026, noch nicht bearbeitet)

Beim Lesen aufgefallen, bewusst nicht nebenbei aufgeräumt:

| Datei | Fund | Art |
|---|---|---|
| [02](02_hardware.md) | Abschnitt „Lastmanagement“ beschreibt ausführlich die Verriegelung für das GST160A12, obwohl das GST220A12 gewählt ist | Veraltet |
| [02](02_hardware.md) | Bei den Strom-Szenarien: „Beim Festlegen des Netzteils neu rechnen“, das Netzteil ist festgelegt | Veraltet |
| [02](02_hardware.md), [08](08_offene_fragen_und_ideen.md) | Die Frage zur Rolle der ATO-Sensoren steht als ⚠️-Hinweis in 02 und noch einmal in 08 | Doppelt, offene Frage außerhalb von 08 |
| [02](02_hardware.md) | „Beim Kauf prüfen“ bei den Füllstandssensoren, obwohl der SEN0205 gewählt und beide Punkte (5 V, Spannungsteiler) erledigt sind | Veraltet |
| [00](00_README.md) | Das Schichtenbild nennt „Status-LED“ und „Tasten“, beide sind seit E12 (22.10.2026) entfallen bzw. offen. **Erledigt am 26.10.2026** | Veraltet |
| [02](02_hardware.md) | Die Strom-Szenarien rechnen noch mit 2× 12-V-Peristaltik statt DFR0523 | Veraltet |
| [10](10_aktorik.md) | Abschnitt CO2, „Elektrik“: „eigene 2-A-Flachsicherung“. Seit E49 Feinsicherung 5 × 20 mm, träge (F6) | Veraltet |
| [10](10_aktorik.md) | Abschnitt Kühlung, „Elektrik“: „10-A-Flachsicherung“. Seit E49 Feinsicherung 5 × 20 mm, träge (F2) | Veraltet |
| [10](10_aktorik.md) | Die Sicherungswerte stehen in 10 noch einmal, statt auf „Absicherung“ in [02](02_hardware.md) zu verweisen | Doppelt |

### Weitere Funde (23.10.2026, noch nicht bearbeitet)

Beim Einarbeiten von E56–E58 aufgefallen:

| Datei | Fund | Art |
|---|---|---|
| [02](02_hardware.md) | Zeile „I/O-Erweiterung“ nennt das Gate der Dünger-Pumpe am MCP23017, Pin-Bilanz und E41 führen es direkt am ESP32 | Widerspruch |
| [03](03_firmware_und_betrieb.md) | „Verriegelungen und Sicherheitsregeln“ beschreibt die Verriegelung Nebler ⟷ Peltier als nötig für die Netzteil-Dimensionierung. Seit E29/E30 nur noch Reserve | Veraltet |
| [14](14_watchdog_hauptschalter.md) | Das Schaubild nennt die Umwälzpumpe pauschal „dauerhaft an“. Seit E58 hängt sie über ein eigenes D4184 (Grundzustand an, in der Wartung aus) | Veraltet |

### Weitere Funde (26.10.2026, noch nicht bearbeitet)

Beim Einarbeiten des Interaktionskonzepts (E59–E66) aufgefallen:

| Datei | Fund | Art |
|---|---|---|
| [03](03_firmware_und_betrieb.md), [04](04_bedienung_und_alarme.md) | Laut 03 (Modi) stoppt die Wartung „Alarme“, also alle. Laut 04 (Quittieren) unterdrückt sie „die passenden Alarme“. Wichtig für die Frage, ob ein Leck-Alarm während Wartung und Bauteiltest durchkommt ([08](08_offene_fragen_und_ideen.md)) | Widerspruch |
| [13](13_led_matrix.md) | Abschnitt „Helligkeit und Calm Tech“: „Farbe ergänzt die Status-LED, ersetzt sie aber nicht“. Die Status-LED ist seit E12 (22.10.2026) entfallen | Veraltet |
| [00](00_README.md) | Zum Fund vom 22.10.: Die Frage „Tasten“ ist seit E59 entschieden (keine Tasten). **Erledigt am 26.10.2026** | Veraltet |

### README-Review (26.10.2026)

Die Einleitung [00](00_README.md) einzeln durchgesehen.

**Gleich erledigt:**

| Fund | Art | Änderung |
|---|---|---|
| Stand-Datum 22.10., Inhalt reicht bis 26.10. | Veraltet | Datum aktualisiert |
| Schichtenbild mit Status-LED und Tasten (siehe Funde oben) | Veraltet | Jetzt „LED-Matrix, Encoder mit Druckfunktion, Piezo“ |
| `quellen/` als „Original-Anleitungen des Herstellers als PDF“, enthält aber auch das Datenblatt DP5125D und ein Foto | Ungenau | Beschreibung angepasst |
| Matter, RTC, PWA, Heartbeat, Watchdog, Encoder, Piezo ohne Erklärung | Verständlichkeit (Regel 7) | Abschnitt „Begriffe“ am Ende |
| Prinzip 3 („sichere Zustände in Hardware“) ohne die Ausnahme Umwälzpumpe | Missverständlich | Halbsatz mit Verweis auf E5, E58 |
| Kein Hinweis, wo das Projekt steht | Verständlichkeit | Abschnitt „Wo das Projekt steht“ |

**Vorgemerkt für den Doku-Review:**

| Datei | Fund | Art |
|---|---|---|
| [00](00_README.md), alle | **Umzug ins Git-Repo:** Das README wird zur Einleitung von `docs/konzept/`. Im Hauptordner braucht es ein eigenes kurzes Repo-README und eine `CLAUDE.md` (Projektkontext für Claude Code). Dateilinks prüfen, wenn sich Pfade ändern. Danach gilt das Repo als einziger Ort der Doku (Regel 1), die Kopien im claude.ai-Projekt werden entfernt oder nur noch aus dem Repo gespiegelt | Umzug |
| [05](05_apple_home.md) | Der Matter-Pairing-Code soll „im Doku-Repo“ stehen. Gilt nur, solange das Repo privat ist. Pairing-Code und Zugangsdaten fürs Backend besser in einer `.env`-Datei, die per `.gitignore` nicht ins Repo kommt | Sicherheit |
| [06](06_plattform.md), [08](08_offene_fragen_und_ideen.md) | Die Backend-Wahl steht in 06 als „Noch offen“. Prüfen, ob sie auch in 08 steht (Regel 2) | Offene Frage außerhalb von 08 |
| [01](01_architektur.md) | Kein Stand-Datum (Regel 6) | Fehlt |
| [00](00_README.md) | Das Glossar „Begriffe“ erklärt die Begriffe am Ende statt beim ersten Auftreten (Regel 7). Klären, ob ein Glossar für die Übersicht als Ausnahme gelten soll oder ob Regel 7 ein Glossar ausdrücklich erlaubt | Regel |
