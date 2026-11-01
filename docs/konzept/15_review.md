# 15 · Review

*Angelegt am 22. Oktober 2026. Die Checklisten wachsen mit: Jedes Mal, wenn eine neue Art von Fehler auffällt, kommt sie hier dazu. Stand: 1. November 2026 (Umbau, Teil A abgeschlossen mit PR A4: Betrieb, Bedienung und Einstieg, neue Aufgaben in 08. Davor am selben Tag: PR A3: Ausfallanalyse auf den Stand E108–E123, Funde AA-01 bis AA-18 eingetragen. Davor am selben Tag: PR A2: Hardware-Konzept auf den Stand E108–E123 gebracht, Funde abgehakt. Davor am selben Tag: neu: Umbau, Teil A, PR A1 erledigt: E124, E65 und Nachträge in 07. Davor am selben Tag: AA-02 und AA-14 entschieden, E122, E123). Davor 31. Oktober 2026 (neu: Zweiter Blick auf die Ausfallanalyse, davor zwei Funde zum Prüfwerkzeug im Schlusscheck erledigt und neu: Schlusscheck der Bestellliste). Davor 30. Oktober 2026 (drei Funde zu den D4184-Modulen unter „Funde aus der Bestellung“, davor am selben Tag: Funde aus der Bestellung angelegt). Davor 29. Oktober 2026 (Schritt 4 erledigt, mit Lücken: Ausfallanalyse in der Breadboard-Phase. Review von PR #23, Abschnitt unten: Bedienhinweis zu E116, Anschlag bei E115, ATtiny stromlos umstecken (E114), Frage zu U13 in 08 abgehakt, V78. Davor: Schritt 4, zweiter Blick von außen: alle Baugruppen und die Bestellliste geprüft, Funde S4-01 bis S4-14, Rückfragen offen. Davor am selben Tag: Review von PR #20, Abschnitt unten: Board N8R8, CO2-Prüfung immer, Wartezeit des Watchdogs, Alarme erklären sich selbst, Wasser als Leiter, E102, E108, E110, E111, E113, V72. Davor 28.10.: Schritt 3 erledigt, für die ganze Verbindungstabelle: Funde unten, Entscheidungen E108–E112, Fälle aus E104 neu bewertet, veraltete Stellen für den Umbau notiert. Neu: wann Schritte wiederholt werden. Davor: Verweis auf V68 beim toten I²C-Bus. Davor: E104 ergänzt: Pflanzen zählen wie die Tiere, Nebler-Ausfälle neu bewerten. Davor: Weg zur Bestellung, E107: Schritt 3 zuerst für Prio 1 und 2, neuer Prüfpunkt „Ersetzte Teile“, Doku-Review in den Umbau des Repos verlegt, drei Funde zu veralteten Stellen. Davor: Obergrenze präzisiert und klemmendes Peltier, E105, E106. Davor: Schritt 2 erledigt: [Ausfallanalyse](../../hardware/ausfallanalyse.md), Funde daraus unten. Davor Schritt 1: [Verbindungstabelle](../../hardware/verbindungstabelle.md), Funde daraus unten, Funde zu Strom und Absicherung in 02, 03, 10 und 14 erledigt). Vorher 26.10.: README-Review, Funde zu 00 erledigt, Umzug ins Git-Repo vorgemerkt.*

Zwei Arten von Review:

1. **Technik-Review:** Passen die Bauteile zusammen? Was passiert, wenn eines ausfällt?
2. **Doku-Review:** Ist das Konzept widerspruchsfrei, aktuell und verständlich?

Wann: Der **große Technik-Review** findet statt, wenn alle Hardware-Komponenten stehen. Der **Doku-Review** bei jedem Meilenstein (z. B. Hardware vollständig, vor dem Breadboard, vor dem Gehäuse). **Seit E107:** Der Doku-Review findet beim Umbau des Repos statt, nach der Bestellung und vor dem ersten Code ([18](18_projektplan.md)). Beide am besten mit frischem Blick, also von jemandem ohne Vorwissen aus den Gesprächen: ein separater Claude-Durchgang und, wo möglich, Menschen mit Erfahrung (z. B. das Forum mikrocontroller.net).

---

## Teil 1 · Technik-Review

### Warum

Viele Fehler entstehen an den **Schnittstellen zwischen Teilen**: Jedes Teil ist für sich richtig, nur zusammen passt es nicht. Beim Lesen einer Bauteilliste fallen sie nicht auf. Beispiele aus den Gesprächen vom 22. und 23.10.2026:

- Ein Hauptschalter auf der Masse-Seite hätte im Notfall Ströme über die Signalleitungen in den ESP32 geschickt ([14](14_watchdog_hauptschalter.md)).
- Das Systemschema zeigte den Sicherungsblock **vor** dem Hauptschalter. Dann hätte ein einzelner Schalter mehrere getrennt abgesicherte Zweige schalten müssen, was nicht geht ([02](02_hardware.md), E48).
- Die 10-A-Sicherung im Peltier-Zweig löst bei einem Kurzschluss vermutlich nicht aus, weil das Netzteil vorher selbst abschaltet. Erst das Datenblatt des Netzteils hat das gezeigt ([02](02_hardware.md), E48).
- Der Wartungsmodus sollte laut [03](03_firmware_und_betrieb.md) „alle Pumpen“ stoppen, die Umwälzpumpe hing laut [02](02_hardware.md) aber ungeschaltet am 5-V-Kreis. Beim Wasserwechsel wäre sie trocken gelaufen (E58). Fiel erst auf, als Bedienkonzept und Hardware nebeneinander gelesen wurden.

### Schritt 1 · Schaltplan statt Bauteilliste

Jede Leitung wird gezeichnet: woher, wohin, welche Spannung, auf welche Masse bezogen. Zuerst als **Verbindungstabelle**, später als Schaltplan (KiCad, kostenlos). Das ist ohnehin der Schritt vor dem Breadboard. **Erledigt am 28.10.2026:** [hardware/verbindungstabelle.md](../../hardware/verbindungstabelle.md), mit einer zusätzlichen Spalte „Prio“ (Hardware-Priorität aus [18](18_projektplan.md)).

| Von | Nach | Signal / Strom | Spannung | Bezug | Ausführung | Bemerkung |
|---|---|---|---|---|---|---|
| *Beispiel:* ESP32 GPIOx | BC547 Nr. 1, Basis (über 10 kΩ) | Freigabe Hauptschalter | 3,3 V | GND | Stiftleiste | Pull-down an der Basis |
| *Beispiel:* Hauptschalter | F2 (10 A) | 12 V, bis 10 A | 12 V | GND | Schraubklemme 5,08 mm | Leitung 1,5 mm² |

Die Spalte **Ausführung** legt pro Verbindung fest, wie sie auf den EPLZON-Platinen umgesetzt wird: Stiftleiste (Signale, unter ca. 3 A), Schraubklemme 5,08 mm (Leistungspfade) oder verlötet (E49, [02](02_hardware.md)).

### Schritt 2 · Ausfallanalyse pro Bauteil (vereinfachte FMEA)

Eine Zeile pro Bauteil. Steht bei einer gefährlichen Folge in der Spalte „Wer merkt es?“ **„niemand“**, ist eine Lücke gefunden.

**Nicht jede Lücke braucht neue Hardware (E104).** Neue Teile nur, wenn ohne sie ein Fehler die Tiere oder die Pflanzen gefährden kann (Pflanzen ohne Nebel gehen schnell ein), den niemand bemerkt, und wenn wenige einfache Teile reichen. Sonst eine einfache Regel in der Firmware oder ein bewusst akzeptiertes Restrisiko. Das gilt für alle weiteren Schritte des Reviews.

| Bauteil | Wie kann es ausfallen? | Was passiert im Becken? | Wer merkt es? | Was schützt? |
|---|---|---|---|---|
| *Beispiel:* D4184 Heizer | Legiert durch (leitet dauerhaft) | Heizt ohne Ende | Firmware (Temperatur steigt) | Hauptschalter, fester Thermostat im Heizer (grob, bis ca. 28,5 °C) |
| *Beispiel:* Peltier-Zweig | Kurzschluss | Ganzes Gerät startet neu, Netzteil schaltet kurz ab | Firmware (Neustart nach Freigabe, E48) | Hauptschalter beim Neustart aus, Sperre nach N Versuchen |

Ausfallarten, die man für jedes Teil durchgeht: bleibt aus · bleibt an · liefert falsche Werte · hängt · Versorgung fehlt · Kabel ab oder Wackelkontakt · Kurzschluss.

**Erledigt am 28.10.2026:** [hardware/ausfallanalyse.md](../../hardware/ausfallanalyse.md), mit einer Spalte „Bewertung“ und einem Abschnitt „Gemeinsame Ursachen“. Im Review mit dem Nutzer am selben Tag vereinfacht (E104, E105, V68, V69).

### Schritt 3 · Checkliste nach Fehlerklassen

Für jede Verbindung und jeden Betriebszustand. Grundlage ist die [Verbindungstabelle](../../hardware/verbindungstabelle.md), **zuerst die Leitungen und Teile mit Prio 1 und 2**, denn die werden zuerst bestellt (E107).

**Erledigt am 28.10.2026, für die ganze Tabelle, mit Lücken** (alle Prio, Wunsch des Nutzers, Lücken in „Grenzen dieses Durchgangs“): Funde unten in „Funde aus Schritt 3“, Entscheidungen E108–E112 in [07](07_entscheidungen.md). Die Kästchen bleiben leer, die Liste gilt für jeden weiteren Durchgang.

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
- [ ] **Ersetzte Teile:** Wurde ein Teil ersetzt (in [07](07_entscheidungen.md) „statt“, „vorher“, „geändert“), war ein anderes Teil vielleicht wegen des alten gewählt (Spannung, Strom, Pins, Platz). Passt es zum neuen noch?
- [ ] **Lieferbarkeit:** Läuft ein Bauteil aus? Gibt es einen Ersatztyp? SMD vermeiden. Ist es einfach zu kaufen (E49)?

### Schritt 4 · Zweiter Blick von außen

Jemand, der nicht am Konzept mitgeschrieben hat, prüft Verbindungstabelle und Ausfallanalyse.

**Erledigt am 29.10.2026, mit Lücken:** Stand, Funde und Grenzen unten in „Schritt 4 · Zweiter Blick von außen (29.10.2026)“, Nachbesserungen in „Review von PR #23“. Die Ausfallanalyse wurde dabei nicht systematisch geprüft. **Nachgeholt am 31.10.2026**, vor dem Breadboard: „Zweiter Blick auf die Ausfallanalyse (31.10.2026)“ unten.

### Wann Schritte wiederholt werden

Frage des Nutzers vom 28.10.2026: Was ist zu tun, wenn später ein Teil dazukommt oder ersetzt wird?

- **Gleichwertiger Ersatz** (gleiche Aufgabe, anderer Typ): Datenblätter vergleichen (Spannung, Strom, Pegel, Pins, Wärme), den Prüfpunkt „Ersetzte Teile“ durchgehen, die Verbindungstabelle anpassen und `build.py` laufen lassen.
- **Neues Teil oder neue Funktion:** Schritte 1 bis 3 für den betroffenen Bereich, also Leitungen in der Verbindungstabelle, Zeilen in der Ausfallanalyse und die Checkliste. Schritt 4 nur, wenn die Änderung nach dem zweiten Blick kommt und eine Funktion dazukommt.
- In beiden Fällen danach die [Bestellliste](../../hardware/bestellliste.md) nachziehen.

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
| [02](02_hardware.md) | Abschnitt „Lastmanagement“ beschreibt ausführlich die Verriegelung für das GST160A12, obwohl das GST220A12 gewählt ist. **Erledigt am 28.10.2026** | Veraltet |
| [02](02_hardware.md) | Bei den Strom-Szenarien: „Beim Festlegen des Netzteils neu rechnen“, das Netzteil ist festgelegt. **Erledigt am 28.10.2026** | Veraltet |
| [02](02_hardware.md), [08](08_offene_fragen_und_ideen.md) | Die Frage zur Rolle der ATO-Sensoren steht als ⚠️-Hinweis in 02 und noch einmal in 08. **Erledigt am 01.11.2026** (A2): in 02 nur noch ein Verweis auf 08 | Doppelt, offene Frage außerhalb von 08 |
| [02](02_hardware.md) | „Beim Kauf prüfen“ bei den Füllstandssensoren, obwohl der SEN0205 gewählt und beide Punkte (5 V, Spannungsteiler) erledigt sind. **Erledigt am 28.10.2026** (Spannungsteiler seitdem durch E92 ersetzt) | Veraltet |
| [00](00_README.md) | Das Schichtenbild nennt „Status-LED“ und „Tasten“, beide sind seit E12 (22.10.2026) entfallen bzw. offen. **Erledigt am 26.10.2026** | Veraltet |
| [02](02_hardware.md) | Die Strom-Szenarien rechnen noch mit 2× 12-V-Peristaltik statt DFR0523. **Erledigt am 28.10.2026** | Veraltet |
| [10](10_aktorik.md) | Abschnitt CO2, „Elektrik“: „eigene 2-A-Flachsicherung“. Seit E49 Feinsicherung 5 × 20 mm, träge (F6). **Erledigt am 28.10.2026** | Veraltet |
| [10](10_aktorik.md) | Abschnitt Kühlung, „Elektrik“: „10-A-Flachsicherung“. Seit E49 Feinsicherung 5 × 20 mm, träge (F2). **Erledigt am 28.10.2026** | Veraltet |
| [10](10_aktorik.md) | Die Sicherungswerte stehen in 10 noch einmal, statt auf „Absicherung“ in [02](02_hardware.md) zu verweisen. **Erledigt am 28.10.2026** | Doppelt |

### Weitere Funde (23.10.2026, noch nicht bearbeitet)

Beim Einarbeiten von E56–E58 aufgefallen:

| Datei | Fund | Art |
|---|---|---|
| [02](02_hardware.md) | Zeile „I/O-Erweiterung“ nennt das Gate der Dünger-Pumpe am MCP23017, Pin-Bilanz und E41 führen es direkt am ESP32. **Erledigt am 28.10.2026** | Widerspruch |
| [03](03_firmware_und_betrieb.md) | „Verriegelungen und Sicherheitsregeln“ beschreibt die Verriegelung Nebler ⟷ Peltier als nötig für die Netzteil-Dimensionierung. Seit E29/E30 nur noch Reserve. **Erledigt am 28.10.2026** | Veraltet |
| [14](14_watchdog_hauptschalter.md) | Das Schaubild nennt die Umwälzpumpe pauschal „dauerhaft an“. Seit E58 hängt sie über ein eigenes D4184 (Grundzustand an, in der Wartung aus). **Erledigt am 28.10.2026** | Veraltet |

### Weitere Funde (26.10.2026, noch nicht bearbeitet)

Beim Einarbeiten des Interaktionskonzepts (E59–E66) aufgefallen:

| Datei | Fund | Art |
|---|---|---|
| [03](03_firmware_und_betrieb.md), [04](04_bedienung_und_alarme.md) | Laut 03 (Modi) stoppt die Wartung „Alarme“, also alle. Laut 04 (Quittieren) unterdrückt sie „die passenden Alarme“. Wichtig für die Frage, ob ein Leck-Alarm während Wartung und Bauteiltest durchkommt ([08](08_offene_fragen_und_ideen.md)). **Entschieden am 01.11.2026** (E124): nur die passenden, ein Leck und Fehler am Gerät kommen immer durch. 03 und 04 erledigt am 01.11.2026 (A4) | Widerspruch |
| [13](13_led_matrix.md) | Abschnitt „Helligkeit und Calm Tech“: „Farbe ergänzt die Status-LED, ersetzt sie aber nicht“. Die Status-LED ist seit E12 (22.10.2026) entfallen. **Erledigt am 28.10.2026** | Veraltet |
| [00](00_README.md) | Zum Fund vom 22.10.: Die Frage „Tasten“ ist seit E59 entschieden (keine Tasten). **Erledigt am 26.10.2026** | Veraltet |

### Funde aus der Ausfallanalyse (28.10.2026)

Lücken, bei denen ohne Maßnahme niemand einen gefährlichen Fehler bemerkt hätte. Details und Nummern in der [Ausfallanalyse](../../hardware/ausfallanalyse.md).

| Datei | Fund | Klasse | Stand |
|---|---|---|---|
| [02](02_hardware.md), [14](14_watchdog_hauptschalter.md) | **I²C-Bus als gemeinsamer Engpass** (Hinweis des Nutzers): Hängt er, frieren die Ausgänge des MCP23017 ein (offenes CO2-Ventil bleibt offen), Füllstand und Leck sind unlesbar, der ESP32 kann den Expander nicht selbst zurücksetzen, und der Watchdog merkt nichts | Unabhängigkeit der Schutzschichten | Gelöst: Ablauf für die Firmware (MA1), zweiter Bus sobald Pins frei (E100) |
| [14](14_watchdog_hauptschalter.md) | Ein durchlegierter Hauptschalter, ein durchlegierter BC547 oder ein offener Gate-Pull-up ist still, die zweite Schicht fehlt dann unbemerkt | Unabhängigkeit der Schutzschichten | Gelöst: Rückmeldung und Selbsttest (E101) |
| [10](10_aktorik.md), [03](03_firmware_und_betrieb.md) | Ein durchlegierter CO2-Schalter leitet nachts CO2 ein, ohne dass das Gerät es merkt | Sicherer Zustand pro Last | Gelöst: Rückmeldung des CO2-Schalters (E102) |
| [02](02_hardware.md) | Ein klemmender Ausgang des MCP23017 wirkt wie ein durchlegierter Schalter | Sicherer Zustand pro Last | Gelöst: Ausgänge zurücklesen (Firmware, MA6) |
| [02](02_hardware.md) | Die 5-V- und 3,3-V-Abgänge nach außen hatten keine eigene Sicherung: Ein nasses Kabel an Pumpe, Matrix oder Sensor hätte ESP32, Watchdog und Alarm mitgenommen. Die Aussage in 02, ein nasses Kabel lege nicht das ganze Gerät lahm, galt nur für die 12-V-Zweige | Feuchte, Strombelastbarkeit | Gelöst: F7, F8, 47 Ω (E103) |
| [03](03_firmware_und_betrieb.md) | Mit falscher Uhrzeit (Knopfzelle leer) startet der Tag über die Fallback-Uhrzeit zur falschen Zeit, CO2 kann nachts laufen | Zustandswechsel | Gelöst: Regel für die Firmware (MA7) |
| [03](03_firmware_und_betrieb.md) | Ein dauernd laufender Nebler bringt bis zu 24 W Wärme ins Wasser, mehr als der Heizer | Wärme | Gelöst: Obergrenze 27 °C (E105, MA8) |
| [07](07_entscheidungen.md), E105 | Die Obergrenze schaltete „egal warum“ den Hauptschalter ab. Ab Stufe 3 hängt der Kühler dahinter: An einem heißen Tag hätte sie genau ihn abgeschaltet. Ohne Kühler hätte bei einer Hitzewelle tagelang das Nachfüllen gestanden. Außerdem hätte sie den Nebler gesperrt, den die Pflanzen brauchen | Sicherer Zustand pro Last, Betriebsmodi gegen Hardware | Gelöst: nicht abschalten, solange gekühlt wird, nach einer Stunde wieder an, wenn das Zimmer die Ursache ist, Nebler nie gesperrt (E105) |
| [08](08_offene_fragen_und_ideen.md), FG20 | Ein klemmender Peltier-Schalter kühlt das Wasser dauernd ab, die Obergrenze fängt das nicht | Sicherer Zustand pro Last | Gelöst: Kühlkörperfühler, Lüfter nach dem Nachlauf aus (E106) |
| [12](12_bestand_dooa.md) | Steht die Umwälzpumpe (Motor, Kabel, Sicherung), merkt es niemand | Sicherer Zustand pro Last | Gelöst: Strommessung (E109), am 28.10.2026 in Schritt 3 |
| [04](04_bedienung_und_alarme.md), E65 | Der Bauteiltest zeigt beim Nebler die „Luftfeuchte“ an. Einen Feuchtesensor gibt es im Gerät nicht | Widerspruch | Entschieden am 01.11.2026: kein Wert, man schaut hin (E65 korrigiert). 04 erledigt am 01.11.2026 (A4), dort auch die Seite „Luftfeuchte“ aus dem Karussell entfernt (Nutzer) |

### Neu zu bewerten nach der Ergänzung von E104 (28.10.2026)

Die Ausfallanalyse hat einen stehenden Nebler als harmlos bewertet. Seit E104 zählen die Pflanzen wie die Tiere. Diese Zeilen in Schritt 3 neu bewerten, mit der Regel „so einfach wie möglich“:

| Datei | Fund | Klasse | Stand |
|---|---|---|---|
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), FA08 | Sicherung des Nebler-Zweigs löst aus: „Nebler: niemand“ merkt es, bewertet als harmlos | Sicherer Zustand pro Last | Gelöst: Strommessung am Nebler (E109) |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), MA1 | I²C-Bus bleibt tot: Hauptschalter bleibt aus, damit auch der Nebler, bis jemand nachsieht (z. B. Urlaub). **Früher schon einmal überlegt:** Ein Notbetrieb wurde mit V68 verworfen, die Begründung („übersteht der Besatz einige Tage“) bedachte nur die Tiere. Zweiter Bus: E100. Beides mit neuem Maßstab neu abwägen | Sicherer Zustand pro Last | Neu abgewogen: Notbetrieb bleibt verworfen, mit neuer Begründung (V68). Der zweite Bus ist fest (E108), am ersten hängt nur noch der MCP23017. Ist er tot, lässt sich der Nebler ohnehin nicht schalten. Der Ausfall löst sofort Alarm aus |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), FF09 | Leckagesensor meldet nass ohne Leck: Nebler steht, akzeptiert (E79) | Sicherer Zustand pro Last | Gelöst: Ein Leck stoppt den Nebler nicht mehr (E110) |
| alle | Weitere Fälle, in denen der Nebler steht, ohne dass jemand es merkt (Wandler, Nebler selbst, Kabel) | Sicherer Zustand pro Last | Gelöst: Strommessung (E109) für Boost, Nebler, Kabel, Schalter M2 (auch FG07). Abschaltungen durch das Gerät nehmen den Nebler nicht mehr unnötig mit (E110). Offen: Vorrat der ATO im Urlaub, ein leerer Vorrat lässt den Pegel sinken, dann schaltet sich der Mistflow selbst ab ([08](08_offene_fragen_und_ideen.md)) |

**Maßstab (Schätzung des Nutzers, 28.10.2026):** Die Pflanzen halten ohne Nebel etwa **einen halben bis einen ganzen Tag** durch. Ein stehender Nebler muss also innerhalb weniger Stunden bemerkt werden und jemanden erreichen, auch nachts und im Urlaub. Ein Fall, der „bis jemand nachsieht“ wartet, reicht nicht.

**Erledigt am 28.10.2026** in Schritt 3, siehe Spalte „Stand“.

### Veraltete Stellen nach ersetzten Teilen (28.10.2026)

Bei einer Stichprobe zur Frage „A wurde wegen B gewählt, B ist inzwischen C“ aufgefallen. Alle nur Doku, kein technischer Konflikt. Daraus entstand der Prüfpunkt „Ersetzte Teile“ in Schritt 3.

| Datei | Fund | Art | Stand |
|---|---|---|---|
| [03](03_firmware_und_betrieb.md) | „Sommer: Kühlen“ beschreibt das Kühlen über die H-Brücke. In Stufe 3 schaltet ein D4184 das Peltier, die H-Brücke kommt erst in Stufe 4 (E97) | Veraltet | Erledigt am 01.11.2026 (A4) |
| [07](07_entscheidungen.md), E8 | Nennt die RTC DS3231 ohne Hinweis auf E84 (DFR0821 mit DS3232). Harmlos, der Chip ist kompatibel | Veraltet | Erledigt am 01.11.2026 (Hinweis auf E84 und E119) |
| [18](18_projektplan.md) | Stufe 3: „Mit welchem Schalter, ist offen“, entschieden mit E97 | Veraltet | Erledigt am 28.10.2026 |

### Funde aus der Verbindungstabelle (28.10.2026)

Beim Ausfüllen der [Verbindungstabelle](../../hardware/verbindungstabelle.md) aufgefallen. Die Spalte „Klasse“ nennt den Punkt der Checkliste oben.

| Datei | Fund | Klasse | Stand |
|---|---|---|---|
| [02](02_hardware.md), E42 | Die D4184 der Dosierpumpen schalten deren Masse ab. Die DFR0523 haben aber eine Signalleitung zum ESP32: Der Strom hätte sich den Rückweg über die Servo-Leitung gesucht, genau das Problem, wegen dem der Hauptschalter high-side ist ([14](14_watchdog_hauptschalter.md)) | Masse und Rückströme | Gelöst: P-MOSFET in der Plus-Leitung (E96, V64) |
| [02](02_hardware.md), E58, E83 | Der Pull-up der Umwälzpumpe hing an 3,3 V. Fällt der 3,3-V-Regler aus, hat er keine Spannung, und die Pumpe steht. E83 nahm das Gegenteil an | Sicherer Zustand pro Last, Unabhängigkeit | Gelöst: Pull-up auf 5 V, Abschalten über BC547 (E95, V63) |
| [02](02_hardware.md) | Der Spannungsteiler am SEN0205 zieht den Eingang nach GND. Ein abgefallenes Kabel hätte „trocken“ gemeldet: ATO pumpt, Überfüllschutz stumm | Offene Eingänge | Gelöst: Schottky-Diode und Pull-up, Kabelbruch = nass (E92, V62) |
| [02](02_hardware.md) | Die Pin-Bilanz rechnete mit 34 Pins. Auf dem DevKitC hängen aber die RGB-LED an GPIO38 (bei v1.0 GPIO48) und der USB-UART-Wandler an GPIO44. Es bleiben 32, alle belegt, Reserve erst nach dem Matrix-Test | Lieferbarkeit/Datenblatt, Zustandswechsel | Gelöst: Pinzuordnung E89 |
| [02](02_hardware.md) | Laut Datenblatt haben GPIO0, 43, 44 beim Reset einen Pull-up, GPIO39 danach, und GPIO18 einen High-Puls beim Einschalten. Ein Pull-up an einer Basis-Leitung hätte den BC547 des Hauptschalters beim Booten eingeschaltet | Zustandswechsel | Gelöst: solche Pins nur für Matrix-Daten und Eingänge mit Pull-up (E89) |
| [02](02_hardware.md) | Am MCP23017 können GPA7 und GPB7 laut aktuellem Datenblatt nur Ausgang sein | Datenblatt | Gelöst: dort nur Ausgänge (E89) |
| [02](02_hardware.md), [14](14_watchdog_hauptschalter.md) | Ein Kondensator nur zwischen Gate und Source hätte das Einschalten nicht gebremst (das Umschalten läuft im Miller-Plateau). Ein Kondensator nur zwischen Gate und Drain hätte Q1 beim Einstecken des laufenden Netzteils kurz eingeschaltet | Einschaltströme, Zustandswechsel | Gelöst: beide Kondensatoren, Werte E87. Am Prototyp prüfen ([08](08_offene_fragen_und_ideen.md)) |
| [02](02_hardware.md) | Für die Bahnen der EPLZON-Platinen ist keine Strombelastbarkeit angegeben. Die 20 A vor den Zweigsicherungen dürfen nicht über sie laufen | Strombelastbarkeit | Gelöst: Leistungspfade als Draht (E86) |
| [02](02_hardware.md) | Die Leitung von der Einspeisung zu F1 liegt vor F1, ist also nicht abgesichert und muss ebenfalls 20 A tragen | Reihenfolge von Schaltern und Sicherungen | Gelöst: 2,5 mm², kurz (A05) |
| [02](02_hardware.md), E85 | Die 12-V-Option des Piezos sollte „vor dem Hauptschalter“ abgreifen. Ein Abgriff direkt an der Einspeisung wäre ungesichert | Reihenfolge von Schaltern und Sicherungen | Gelöst: hinter F1 über 100 Ω (E91) |
| [10](10_aktorik.md) | Der Lüfter hat PWM- und Tacho-Leitung zum ESP32. Hinge seine Masse am Schalter des Peltier, flösse sein Strom bei ausgeschaltetem Peltier über diese Leitungen. Außerdem zieht der Lüfter PWM intern auf bis zu 5 V | Masse und Rückströme, Spannungspegel | Gelöst: Masse fest an GND, PWM über BC547 (E98) |
| [13](13_led_matrix.md) | Auf manchen HUB75-Panels ist Pin 8 GND statt E. Der Pegelwandler würde dann gegen Masse treiben | Verwechselbare Stecker, Spannungspegel | Gelöst: E über Jumper, erst nach Messung (E90). Gemessen am 28.10.2026: Pin 8 ist GND, JP1 bleibt offen |
| [02](02_hardware.md) | „D4184“ heißen zwei verschiedene Module, eines mit Optokoppler, das erst ab ca. 6 V Lastspannung arbeitet (für die 5-V-Umwälzpumpe ungeeignet). Ob die gemeinte Bauform einen Pull-down hat, war nicht zu klären | Lieferbarkeit, Offene Eingänge | Gelöst: Bauform festgelegt, eigener Pull-down an jedem Modul (E94). Messen beim Kauf ([08](08_offene_fragen_und_ideen.md)) |
| [02](02_hardware.md), E79 | Die Kabelbruch-Erkennung des Leckagesensors über den internen Pull-up setzt voraus, dass der Sensor trocken kräftig nach GND zieht. Ein Schaltplan des Moduls war nicht zu finden | Offene Eingänge | Offen: am Teil messen ([08](08_offene_fragen_und_ideen.md)) |
| [10](10_aktorik.md) | Ob die DFR0523 ein 3,3-V-Servo-Signal sicher erkennen, ist nicht dokumentiert | Spannungspegel | Offen: am Breadboard prüfen, Ausweichlösung in [08](08_offene_fragen_und_ideen.md) |
| [10](10_aktorik.md) | Das D4184-Modul ist bei 4,5 V am Gate spezifiziert. Für das Peltier in Stufe 3 (6,5 A) sind 3,3 V vom MCP23017 knapp | Spannungspegel, Wärme | Offen bis Stufe 3 ([08](08_offene_fragen_und_ideen.md)) |
| [14](14_watchdog_hauptschalter.md) | Der Reset des MCP23017 hängt an EN. Ein Software-Neustart des ESP32 zieht EN nicht, die Ausgänge des Expanders bleiben dann auf dem alten Wert | Zustandswechsel | Für die Firmware festgehalten (Verbindungstabelle, „Folgen für die Firmware“, [08](08_offene_fragen_und_ideen.md)) |
| [09](09_sensorik.md) | Das EZO-EC kommt im UART-Modus und muss für I²C einmal umgestellt werden | Inbetriebnahme | Prüfpunkt in [08](08_offene_fragen_und_ideen.md) |
| [12](12_bestand_dooa.md) | Der USB-Stecker der Umwälzpumpe passt nicht durch eine Kabelverschraubung, und ein Metallgehäuse an der geschalteten Masse könnte den D4184 überbrücken | Feuchte, Masse | Gelöst: Stecker ab, JST-XH (E95, E99) |
| [18](18_projektplan.md) | Mit dem CO2-Ventil (Prio 2) kommt die erste Last, die den Tieren schaden kann. Hauptschalter und Watchdog gehören deshalb schon zu Prio 2, nicht erst zu den Heizern | Betriebsmodi gegen Hardware | Gelöst: Spalte Prio in der Verbindungstabelle, Hinweis in 18 |
| [02](02_hardware.md) | Das Modul des Lichtsensors fehlte in der Bauteilliste | Lieferbarkeit | Gelöst: Adafruit 4162 (E93) |
| [13](13_led_matrix.md) | „13 GPIOs“ für die Matrix, die Pin-Bilanz rechnet 14 (6 Farbe, 5 Adresse, CLK, LAT, OE) | Widerspruch | Erledigt am 28.10.2026 |

### Funde aus Schritt 3 (28.10.2026)

Die Checkliste nach Fehlerklassen gegen die ganze [Verbindungstabelle](../../hardware/verbindungstabelle.md), alle Prio. Technische Korrekturen stehen dort, Entscheidungen in [07](07_entscheidungen.md). Die Fälle aus E104 stehen oben in „Neu zu bewerten“.

| Datei | Fund | Klasse | Stand |
|---|---|---|---|
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), U4, E41 | Das gewählte Board ESP32-S3-DevKitC-1-N8R2 ist in Deutschland und der EU kaum noch als Original zu bekommen. Die lieferbaren N8R8 und N16R8 haben Octal-PSRAM, es belegt GPIO35–37, dort lagen die Adressleitungen A–C der Matrix | Lieferbarkeit | Gelöst: N8R8 mit neuer Pinzuordnung (bis zum Review von PR #20 „N16R8 oder N8R8“, V72). Adressleitung E entfällt (Pin 8 ist GND), drei statt vier Adressleitungen, zweiter I²C-Bus fest, INTA entfällt, Pumpenschalter am MCP23017 (E108, V70) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), C02–C08 | Seit E108 hängt am ersten I²C-Bus nur der MCP23017. RTC, Lichtsensor, EZO-EC und die Strommesser können die Sicherheitssignale nicht mehr blockieren, das Ziel von E100 ist von Anfang an erreicht | Unabhängigkeit der Schutzschichten | Gelöst (E108) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), Baugruppe C | Bei Varianten mit „V“ (z. B. N32R16V) laufen GPIO47/48 mit 1,8 V, dort liegen jetzt Adressleitungen. Bei Revision v1.0 sitzt die RGB-LED an GPIO48 | Spannungspegel, Lieferbarkeit | Prüfen beim Auspacken, Notlösung beschrieben (D10) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), Q1, Q9, Q11, E77, E96 | Der IPP120P04P4L-03 ist abgekündigt (Mouser, RS, TME) | Lieferbarkeit | Gelöst: SUP53P06-20-E3 (E112, V71) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), Q1, E77 | Ersetztes Teil: Der Verzicht auf den Kühlkörper hing am sehr kleinen Widerstand des IPP120P04P4L-03. Mit dem SUP53P06-20-E3 reicht es nur bis ca. 5 A. Geprüft und in Ordnung: Das sanfte Einschalten (E87) bestimmen die externen Kondensatoren, nicht der Typ, die Schwellspannung liegt wie vorher bei mindestens 1 V. Q9 und Q11 mit ca. −5,5 V am Gate: Logic Level, 25 mΩ | Ersetzte Teile, Wärme | Bis Prio 4 gelöst. Vor Prio 6 offen ([08](08_offene_fragen_und_ideen.md)) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), A01 | Das Netzteil schaltet bei Überspannung erst zwischen 12,6 und 16,2 V ab. Bis dahin liegen bis ca. −13 V am Gate von Q1, der SUP53P06-20-E3 verträgt ±20 V. Die übrigen 12-V-Teile vertragen das ebenfalls | Datenblatt der Versorgung, Spannungspegel | Geprüft, in A01 eingetragen. Beantwortet den Punkt „Überspannungsschutz des Netzteils“ in [08](08_offene_fragen_und_ideen.md) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), A09 | Steckt nur USB (Netzteil aus), speist das DevKitC über seine Diode den ganzen 5-V-Kreis: Matrix, Sensoren und Watchdog hängen dann am USB-Anschluss des Computers | Masse und Rückströme, Zustandswechsel | Bauhinweis: nur mit eingestecktem Netzteil programmieren, auf dem Breadboard die 5 V zuerst einschalten |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), Prio 1 | Der Strom der Matrix (bis 2 A) darf nicht über die Schienen des Breadboards laufen | Strombelastbarkeit | Hinweis bei Prio 1 |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), D14 | Wird das DevKitC unter Strom gezogen oder gesteckt, fehlen kurz die 3,3 V für den Pull-up an OE, und eine Zeile der Matrix kann mit den letzten Daten statisch leuchten | Zustandswechsel | Bauhinweis: DevKitC nur stromlos stecken und ziehen |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), D10, D11 | Eingänge des Pegelwandlers, die nicht mehr gebraucht werden (früher E, ggf. D) | Offene Eingänge | an GND |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), E06–E09 | Ein Kurzschluss im Piezo-Kabel (X24) lag ohne Begrenzung am 5-V-Kreis, wie die anderen Abgänge vor E103 | Strombelastbarkeit, Feuchte | Gelöst: R29 in die Plus-Leitung vor X24, begrenzt auf ca. 50 mA, mit der 12-V-Option ca. 60 mA. R29 und R31 mit 0,6 W |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), G23, G29 | Mit 1 kΩ in Reihe und 10 kΩ nach GND kamen an der Pumpe nur ca. 3,0 V Servo-Signal an | Spannungspegel | Gelöst: R48, R54 mit 100 kΩ, ca. 3,27 V. Ob die Pumpe das sicher erkennt, prüft das Breadboard ([08](08_offene_fragen_und_ideen.md)) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), Netze | Über das Beckenwasser sind alle Teile im Wasser leitend verbunden. Hätte eines eine Verbindung zu GND, würde es geschaltete Massen (Umwälzpumpe) überbrücken und Strom durchs Wasser leiten | Masse und Rückströme, Feuchte | Regel in den Netzen der Verbindungstabelle, am Prototyp messen ([08](08_offene_fragen_und_ideen.md)) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), Stecker | Lose Dupont-Buchsen im Erstaufbau lassen sich verdreht oder am falschen Anschluss aufstecken. Die drei 2-poligen XH-Anschlüsse sind untereinander verwechselbar | Verwechselbare Stecker | Gelöst: 3-polig immer Signal, Plus, Minus (Plus in der Mitte), 4-polig GND an Pin 1, X10 und X11 gleich belegt, XH beschriften |
| Bestellliste | Hohlbuchsen aus Metall (z. B. Reichelt HEBL 21) würden über ihr Gehäuse die geschaltete Masse von CO2, Nebler oder Heizer mit anderen Teilen verbinden | Masse und Rückströme | Nur Kunststoffbuchsen in der [Bestellliste](../../hardware/bestellliste.md) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), F06 | Das EZO-EC kommt im UART-Modus und sendet dann auf SDA. Am zweiten Bus würde es RTC, Lichtsensor und Strommesser stören | Zustandswechsel | Hinweis: erst nach dem Umstellen an den Bus hängen |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), MCP23017 | Vor Prio 4 sind GPB0–GPB2 ohne Sensor. Offene Eingänge lesen zufällig, mit Pull-up dauernd „nass“ bzw. Leck | Offene Eingänge | Gelöst: interne Pull-ups (lesen „nass“, ATO pumpt nicht), Funktionen ohne Hardware in der Konfiguration aus |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), C07, C08 | Am zweiten Bus hängen das 40-cm-Kabel zum Lichtsensor über dem Nebel und die Strommesser nahe an Lastleitungen | Störungen | Unkritisch bei 100 kHz und den parallelen Pull-ups (ca. 1,5–2,5 kΩ). Stört es doch, fallen nur Messungen aus, das meldet die Firmware. Der MCP23017 ist nicht betroffen (E108) |
| [14](14_watchdog_hauptschalter.md), Verbindungstabelle „Folgen für die Firmware“ | Ein sofortiger Neustart durch den Watchdog verträgt sich schlecht mit dem Rollback nach Updates: Eine kurze Pause einer guten neuen Firmware hätte sie verworfen | Zustandswechsel, Neustart-Schleifen | Gelöst: Freigabe sofort weg, Neustart erst nach ca. 30 s, jeder Ausfall zählt für E45, damit der späte Neustart keine Schleife verdeckt (E111) |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), MA3 | Selbsttest fehlgeschlagen: „Lasten gesperrt“. Wegen einer fehlenden Schutzschicht hätten Heizer und Nebler gestanden | Sicherer Zustand pro Last | Gelöst: Alarm, der Betrieb läuft weiter (E110) |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), MA4 | Passt die CO2-Rückmeldung nicht, ging der Hauptschalter auch in der CO2-Zeit aus, obwohl das Ventil dann ohnehin offen ist, und mit ihm Nebler und Heizer | Sicherer Zustand pro Last | Gelöst: Hauptschalter aus nur außerhalb der CO2-Zeit (E110) |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), FG07, FG09 | Boost des Neblers aus oder Umwälzpumpe steht: niemand merkt es | Sicherer Zustand pro Last | Gelöst: Strommessung (E109) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), G07, U13 | Kurzschluss hinter U13 (Nebler-Zweig): Bis F4 (4 A träge) auslöst, fließt der volle Kurzschlussstrom durch den Shunt des Strommessers, bis ca. 16–20 A (Grenze des Netzteils), also ca. 25–40 W für Bruchteile einer Sekunde bis einige Sekunden. Der Shunt auf solchen Modulen ist für ca. 1–2 W gebaut und brennt dann vermutlich vor F4 durch. Das fällt auf (Nebler steht, Messung fehlt), aber ob dabei etwas heiß wird oder qualmt, ist nicht geprüft. Bei U14 begrenzt der 5-V-Wandler den Strom auf wenige Ampere, F7 ist flink, dort unkritisch | Auslösen der Sicherungen, Wärme | **Entschieden** am 29.10.2026 (E115, Schritt 4, S4-12) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), U13, U14 | Neue Teile: Was passiert, wenn ein Strommesser selbst ausfällt? Siehe Tabelle unten | Ausfallanalyse für neue Teile | Jeder Ausfall fällt auf, keiner schaltet eine Last ein. Zeilen beim Umbau in die Ausfallanalyse übernehmen. Erledigt am 01.11.2026 (A3): FG27–FG32 |

Ohne neuen Fund: Betriebsmodi gegen Hardware (jede Last, die ein Modus schaltet, hat einen Schalter, die Strommesser zeigen zusätzlich, ob er wirkt), Einschaltströme (das sanfte Einschalten bestimmen die externen Kondensatoren, der Shunt im Nebler-Zweig bremst den Anlauf eher), Reihenfolge von Schaltern und Sicherungen (die Strommesser sitzen hinter F4 bzw. F7). Diese vier Klassen wurden nach der zweiten Unterbrechung noch einmal gezielt für die neuen Teile durchgegangen, dabei kam der Fund zum Shunt von U13 dazu (siehe „Grenzen dieses Durchgangs“ unten).

**Ausfallarten der Strommesser U13, U14 (E109):**

| Ausfall | Was passiert? | Wer merkt es? |
|---|---|---|
| Modul antwortet nicht | Last läuft weiter, nur die Messung fehlt | Firmware, Alarm |
| Shunt unterbrochen | Last steht | Firmware (kein Strom, Spannung fehlt), Alarm |
| zeigt falsche Werte | Fehlalarm oder übersehener Stillstand | Firmware: Wert ändert sich beim Ein- und Ausschalten nicht, Strom bei ausgeschalteter Last. Bauteiltest |
| hält den zweiten Bus fest | RTC, Lichtsensor, EZO-EC und beide Messungen unlesbar | Firmware, Alarm. MCP23017 und Lasten unberührt (E108) |
| Kurzschluss auf dem Modul (Feuchte) | F4 bzw. F7 löst aus, die Last steht | Firmware (keine Antwort oder kein Strom), Alarm |

### Grenzen dieses Durchgangs (ehrliche Einordnung, 28.10.2026)

Schritt 3 wurde zweimal unterbrochen, weil Claude an Nutzungsgrenzen kam. Was dadurch nicht oder nur teilweise geschah:

**Erste Unterbrechung (nachmittags, Grenze für Webabrufe):** Mitten in der Recherche zu Bauteilen und Preisen ging kein Seitenabruf mehr. Die Recherche lief danach weiter, die Einzelergebnisse (welche Preise und Lagerbestände geprüft waren) gingen aber bei der zweiten Unterbrechung verloren. Erhalten sind: Abkündigung des IPP120P04P4L-03 (Mouser, RS, TME), Preise und Lieferbarkeit der Alternativen (E112, V71, SUP53P06-20-E3 ca. 3,70 € bei Mouser, lieferbar), die Hohlbuchse HEBL 21 von Reichelt ist aus Metall.

**Zweite Unterbrechung (abends, der Gesprächsverlauf wurde gekürzt und zusammengefasst, danach Wochengrenze für Webabrufe bis 31.10.2026, 5 Uhr):**

- **Bestellliste:** Preise und Lieferbarkeit sind **nicht** geprüft, mit Ausnahme des SUP53P06-20-E3. Alle anderen Preise sind Schätzungen, die Links meist Suchseiten der Händler. Vor dem Bestellen im Warenkorb prüfen, oder Claude prüft es nach dem 31.10. nach ([Bestellliste](../../hardware/bestellliste.md)).
- **Funde oben:** Die Tabelle „Funde aus Schritt 3“ ist aus den Änderungen in der Verbindungstabelle und der Zusammenfassung des Gesprächs nachgebaut, nicht aus den ursprünglichen Notizen. Einzelne Funde aus dem ersten Teil des Durchgangs können fehlen oder anders formuliert sein. Die technischen Korrekturen selbst stehen vollständig in der Verbindungstabelle.
- **Begründungen in 07:** Die Entscheidungen E108–E112 hat der Nutzer bestätigt. Die Begründungstexte, besonders bei E111 (Watchdog und Rollback) und bei der neuen Begründung zu V68, sind nach der Unterbrechung aus dem vereinbarten Ergebnis neu geschrieben.
- **„Ohne neuen Fund“:** Diese Aussage beruhte zuerst auf dem Durchgang vor der Unterbrechung. Für die neuen Teile wurden die betroffenen Klassen danach noch einmal gezielt geprüft, dabei kam der Fund zum Shunt von U13 dazu. Die übrigen Klassen wurden nach der Unterbrechung nicht Zeile für Zeile wiederholt.
- **Ausfallanalyse:** Die Zeilen für U13 und U14 stehen nur hier (Tabelle oben), nicht in der [Ausfallanalyse](../../hardware/ausfallanalyse.md). Das ist Absicht (Korrekturen nur in der Verbindungstabelle), muss aber beim Umbau nachgetragen werden. **Erledigt am 01.11.2026 (A3).**
- **Zweiter Blick von außen (Schritt 4)** fehlt noch und soll gerade solche Lücken finden.

### Offene Prüfungen für die neu gewählten Teile (28.10.2026)

| Teil | Geprüft | Noch offen |
|---|---|---|
| **SUP53P06-20-E3** (Q1, Q9, Q11, E112) | Datenblatt: Gate ±20 V, Schwelle −1 bis −3 V, 19,5 mΩ bei −10 V, 25 mΩ bei −4,5 V, Gate-Ladung ca. 76 nC. Sanftes Einschalten (E87) bleibt gleich | Sicherer Arbeitsbereich (SOA) beim langsamen Aus- und Einschalten nicht gegen das Diagramm im Datenblatt geprüft (Schätzung: unkritisch, ca. 8 ms Übergang). Wärme ohne Kühlkörper nur gerechnet, messen bei Prio 4 ([08](08_offene_fragen_und_ideen.md)). Pinbelegung am Teil bestätigen (G, D mit Fahne, S). Vor Prio 6 neu entscheiden ([08](08_offene_fragen_und_ideen.md)) |
| **ESP32-S3-DevKitC-1-N8R8** (U4, E108) | Octal-PSRAM belegt GPIO35–37, neue Pinzuordnung nach den Regeln aus E89 (kein Pull-up, kein High-Puls an Lasten), Varianten mit „V“ ausgeschlossen | Strombedarf am 3,3-V-Regler des Boards nicht neu gerechnet (Octal-PSRAM und zwei Strommesser kommen dazu, erwartet wenige mA). Verhalten der neuen Pins beim Booten am Teil messen ([08](08_offene_fragen_und_ideen.md)). Ob der RT5960 mit drei Adressleitungen auskommt, zeigt erst der Matrix-Test |
| **INA219-Modul** (U13, U14, E109) | Messbereich (3,2 A, 26 V) passt zu Nebler (bis 2,2 A, 12 V) und Pumpe (0,6 A, 5 V). Adressen 0x40/0x41. Ausfallarten (Tabelle oben) | ~~**Kurzschluss hinter U13**~~ (entschieden 29.10.2026, E115). Kein bestimmtes Modul festgelegt: Belastbarkeit des Shunts, Lötbrücken für die Adresse und die Pull-ups auf dem Modul je nach Hersteller verschieden. Mit allen Modul-Pull-ups sollte der zweite Bus unter 3 mA bleiben, am gewählten Modul nachrechnen. Ob sich der Strom des Mistflow beim Trockenlauf ändert ([08](08_offene_fragen_und_ideen.md)) |
| **R29, R48, R54** (neue Werte) | Rechnung im Review (ca. 50 mA bzw. 3,27 V) | Ob die DFR0523 3,27 V sicher erkennen, am Breadboard ([08](08_offene_fragen_und_ideen.md)) |

**Stand 01.11.2026 (Umbau, Teil A):** Die offenen Punkte der Tabelle stehen als Tests in [08](08_offene_fragen_und_ideen.md): Wärme und Pinbelegung von Q1, sicherer Arbeitsbereich (AA-04), Q1 vor Prio 6, Pins beim Booten, drei Adressleitungen, Pull-ups am zweiten Bus, Strom des Mistflow beim Trockenlauf, Servo-Signal der DFR0523. Das INA219-Modul ist inzwischen festgelegt (Adafruit 904, E115), das Board ist seit E118 der Nachbau N16R8.

### Veraltete Stellen nach Schritt 3 (28.10.2026)

Durch E108–E112 überholt. Nur notiert, aufgeräumt wird beim Umbau des Repos (E107).

| Datei | Fund | Art | Stand |
|---|---|---|---|
| [02](02_hardware.md) | Controller-Zeile (N8R2, „Quad statt Octal“), Pin-Bilanz (36 bzw. 32 Pins, Reserve, zweiter Bus erst nach dem Matrix-Test), Hauptschalter und Dosierpumpen mit IPP120P04P4L-03, beide Schaubilder | Veraltet (E108, E112) | Erledigt am 01.11.2026 (A2) |
| [03](03_firmware_und_betrieb.md), Ausfallszenarien | „Wasser im Gerät“: Leck stoppt auch den Nebler | Veraltet (E110) | Erledigt am 01.11.2026 (A4) |
| [09](09_sensorik.md) | Nur ein I²C-Bus beschrieben, Strommesser fehlen | Veraltet (E108, E109) | Erledigt am 01.11.2026 (A2) |
| [10](10_aktorik.md) | Dosierpumpen: Schalter am ESP32 und Typ IPP120P04P4L-03. Umwälzpumpe und Nebler ohne Strommessung | Veraltet (E108, E109, E112) | Erledigt am 01.11.2026 (A2). Umwälzpumpe und Nebler beschreibt 10 nicht, die Strommessung steht in 02, 09 und 12 |
| [13](13_led_matrix.md) | Zuordnung der Adressleitungen zu GPIO35–37 und GPIO47/48 als Reserve | Veraltet (E108) | Erledigt am 01.11.2026 (A2) |
| [14](14_watchdog_hauptschalter.md) | Schaubild und Tabelle mit IPP120P04P4L-03, „Bei Ausbleiben“ ohne die 30 s bis zum Neustart, Ablauf „Verhalten nach einem Neustart“ | Veraltet (E111, E112) | Erledigt am 01.11.2026 (A2) |
| [07](07_entscheidungen.md), E77 | Begründung nennt „2× 2N7000“, seit E82 BC547 | Veraltet | Erledigt am 01.11.2026 |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md) | FA08, FG07, FG09, MA10 (Strommessung), FF09 (Leck), MA2 (zweiter Bus), MA3 (Lasten gesperrt), MA4 (CO2), FC10 (INTA), FB-Zeilen mit dem alten Typ. Zeilen für U13 und U14 fehlen | Veraltet (E108–E112) | Erledigt am 01.11.2026 (A3). Keine FB-Zeile nannte den Typ, nichts zu ändern |
| [hardware/aufbauplan/README.md](../../hardware/aufbauplan/README.md) | Beispiel „ESP32 GPIO4 → Q10“, Q10 hängt jetzt am MCP23017 | Veraltet (E108) | Erledigt am 01.11.2026 (A3) |

### Review von PR #20 (29.10.2026)

Schritt 3 wurde zweimal unterbrochen (siehe „Grenzen dieses Durchgangs“), deshalb hat ein eigener Claude-Durchgang den PR geprüft, bevor er zusammengeführt wird. Geprüft wurden die Änderungen des PR, nachgeschlagen in Datenblättern und bei den Herstellern, nicht Schritt 3 für jede Leitung neu. Die Entscheidungen hat der Nutzer im Gespräch Punkt für Punkt bestätigt.

| Datei | Fund | Klasse | Stand |
|---|---|---|---|
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), U4, E108 | Ein „Original-N16R8“ steht nicht in Espressifs Bestelltabelle für das DevKitC-1. Angebote unter diesem Namen sind meist Nachbauten, deren 5-V-Pin, RGB-LED, Regler und Reset-Beschaltung abweichen können. Das widerspricht V70 | Lieferbarkeit, Ersetzte Teile | Gelöst: nur N8R8, bei DigiKey (E108, V72) |
| [07](07_entscheidungen.md), E102, E110 | Nach E110 schaltete ein CO2-Fehler die CO2-Funktion aus, und nach E102 gab es bei ausgeschalteter CO2-Funktion nur einen Hinweis. Damit wäre gerade die Prüfung für die Nacht entfallen: Ein klemmender Schalter hätte die ganze Nacht CO2 eingeleitet | Widerspruch, Sicherer Zustand pro Last | Gelöst: Die Prüfung läuft immer, das Kabel bleibt beim Flaschenwechsel stecken (E102, E110) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), G48 | „Bestromt“ zeigen drei Fälle: Schalter durchlegiert, Kabel ab oder Spule offen, F6 ausgelöst. Auch die beiden harmlosen schalten nachts den Hauptschalter und damit Heizer und Nebler ab | Sicherer Zustand pro Last | Bewusst akzeptiert (E102, E104) |
| [07](07_entscheidungen.md), E110 | Über 27 °C sperrt E105 das CO2, beim Kühlen bleibt der Hauptschalter aber an. Klemmt dann der Schalter, läuft CO2 bis zum Ende der CO2-Zeit | Sicherer Zustand pro Last | Bewusst akzeptiert, Nadelventil begrenzt (E110) |
| [07](07_entscheidungen.md), E108, [13](13_led_matrix.md) | E108 rechnet mit drei Adressleitungen. Die Mail des Herstellers (PR #22, nach dem Abzweig von PR #20 zusammengeführt) nennt vier | Widerspruch | Für die Bestellung egal. Klärt der Display-Test (Prio 1). Mit vier kommt D auf GPIO38, die RGB-LED wird abgeklebt, am Board wird nichts aufgetrennt (D10) |
| [07](07_entscheidungen.md), E111 | Begründung widersprüchlich: Der späte Neustart sollte normale kurze Pausen abfangen, aber jede Pause schaltet die Lasten ab und zählt für die Sperre. Wären solche Pausen normal, sperrte sich das Gerät nach N harmlosen Pausen selbst. Die Wartezeit bis zum Wegfall der Freigabe stand nirgends | Widerspruch, Neustart-Schleifen | Gelöst: Lebenszeichen setzt im Normalbetrieb nie aus, Startwert 3 s, Messung beim Update ([08](08_offene_fragen_und_ideen.md)) |
| [07](07_entscheidungen.md), E110 | Leck stoppt den Nebler nicht mehr. Kondensat aus dem Nebel an der Brücke könnte aber selbst die Wasserquelle sein ([02](02_hardware.md)) | Sicherer Zustand pro Last | E110 bleibt, die Leck-Seite bekommt „Nebler stoppen“ |
| alle | Viele Alarme mit verschiedenen Reaktionen, ohne Regel, wie sie dem Nutzer erklärt werden. Ein Fehler kann mehrere Folgealarme auslösen | Verständlichkeit | Gelöst: E113, Alarmkatalog als Aufgabe in [08](08_offene_fragen_und_ideen.md) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), Netze | Liste der Teile für die Messung „Wasser als Leiter“: Es fehlen der Mistflow (Wassersensor und Schwingplatte im Wasser) und der Heizer. Grund für die Messung ist auch Gleichstrom durchs Wasser, der Metall aus Hülsen und Kontakten löst | Masse und Rückströme, Feuchte | Gelöst: Prüfpunkt in [08](08_offene_fragen_und_ideen.md) und Regel in den Netzen ergänzt |
| [18](18_projektplan.md), [08](08_offene_fragen_und_ideen.md), CLAUDE.md | Schritt 3 steht als „erledigt“, laut „Grenzen dieses Durchgangs“ wurden nach der Unterbrechung nicht alle Klassen wiederholt | Widerspruch | Gelöst: „erledigt, mit Lücken“, Hinweis für Schritt 4 in [18](18_projektplan.md) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), C07, C08 | Am zweiten I²C-Bus kommen im ungünstigsten Fall, wenn jedes Modul eigene Pull-ups mitbringt, ca. 1,2 kΩ zusammen (knapp 3 mA). R73, R74 erst nach Messung bestücken? | Strombelastbarkeit | Gelöst: mitbestellen, erst nach Messung einlöten (C07) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), D15 | HUB75-Pin 8 ist GND, hängt auf der Platine aber an nichts. Mit GND verbunden gäbe er dem schnellen Takt einen weiteren Rückweg | Störungen | Gelöst: an GND (D15) |
| [Bestellliste](../../hardware/bestellliste.md), X4 | Der Wannenstecker 2 × 8 für die Platine (Prio 1) fehlt in der Bestellliste | Lieferbarkeit | Gelöst: bei Reichelt ergänzt |

**Bestätigt:** Die Werte des SUP53P06-20-E3 stimmen mit dem Datenblatt (Schwelle −1 bis −3 V, 25 mΩ bei −4,5 V, Gate-Ladung 76 nC). Vishay nennt ohne Kühlkörper höchstens 40 K/W, die Rechnung mit 62 K/W liegt also auf der sicheren Seite. Der Fund zum Shunt von U13 stimmt: Adafruit gibt ihn mit 2 W an, bei 16–20 A wäre es das 13- bis 20-Fache. Pinbilanz 29 von 29, `build.py` erzeugt dieselben Dateien und meldet keine Hinweise. Die Bestellliste deckt alle Teile mit Prio 1–4 ab, X4 ist ergänzt.

**Veraltet durch dieses Review, für den Umbau:**

| Datei | Fund | Art | Stand |
|---|---|---|---|
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), MA4 | Prüfung nur bei eingeschalteter CO2-Funktion, sonst Hinweis | Veraltet (E102) | Erledigt am 01.11.2026 (A3) |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), FA08, FG04, FG05 | Ausgelöste F6 beim CO2: „niemand“, „harmlos“. Seit MA4 erkennt die Firmware sie, schaltet nachts aber den Hauptschalter ab (G48) | Veraltet (E102) | Erledigt am 01.11.2026 (A3) |
| [13](13_led_matrix.md), „Widerspruch bei A–D“, „Reverse Engineering am Modul“ | „GPIO47 frei“, „ob GPIO48 Reserve wird“: Seit E108 tragen beide Adressleitungen. Test mit dem Leonardo: wird jetzt beim Display-Test mit dem ESP32 geklärt | Veraltet (E108) | Erledigt am 01.11.2026 (A2) |
| [14](14_watchdog_hauptschalter.md) | Wartezeit von 3 s bis zum Wegfall der Freigabe fehlt, Regel „Lebenszeichen setzt nie aus“ fehlt | Veraltet (E111) | Erledigt am 01.11.2026 (A2) |

### Folgen der Pin-8-Messung (28.10.2026)

HUB75-Pin 8 ist GND (E90). Dabei aufgefallen, noch nicht bearbeitet, damit der Umbau-PR sie mitnimmt.

| Datei | Fund | Art | Stand |
|---|---|---|---|
| [02](02_hardware.md), Abschnitt „Reserve“ | „Gerechnet ist mit allen fünf Adressleitungen“. E (GPIO47) ist jetzt sicher frei, offen sind nur A–D, also GPIO48 | Veraltet | Erledigt am 01.11.2026 (A2), nach E108 neu geschrieben |
| [13](13_led_matrix.md), „Ressourcen am S3“ | Nennt „5 Adresse“. E entfällt, und der RT5960 braucht nach Datenblatt vermutlich nur drei Leitungen | Veraltet | Erledigt am 01.11.2026 (A2) |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), FD04 | Maßnahme „JP1 erst nach Messung“. Die Messung ist erfolgt, JP1 bleibt offen | Veraltet | Erledigt am 01.11.2026 (A3), seit E108 entfällt JP1 ganz |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), D11 | GPIO47 hängt weiter an U7 A5, dessen Ausgang B5 auf den offenen JP1 führt. Wird GPIO47 als Reserve genutzt (zweiter I²C-Bus, E100), liegt U7 A5 an dieser Leitung. Vermutlich harmlos, solange JP1 offen bleibt | Zu prüfen | Erledigt am 28.10.2026 (E108): GPIO47 trägt jetzt die Adressleitung A über U7 A1, U7 A5 liegt an GND, JP1 entfällt |

### Schritt 4 · Zweiter Blick von außen (29.10.2026)

Ein Claude-Durchgang ohne Kenntnis der bisherigen Gespräche prüft die [Verbindungstabelle](../../hardware/verbindungstabelle.md) gegen die Checkliste aus Teil 1, Schritt 3, zuerst alles mit Prio 1–4, Baugruppe für Baugruppe (A bis G), danach den Rest, am Ende die [Bestellliste](../../hardware/bestellliste.md). Fundlisten in 15 und Begründungen in 07 werden zu einer Baugruppe erst nach der eigenen Prüfung gelesen. Branch `claude/review-schritt4`.

**Stand (damit ein neuer Chat weitermachen kann):**

| Baugruppe | Prio 1–4 | Rest | Bemerkung |
|---|---|---|---|
| A | geprüft | – (alles Prio 1–4, F2/F3 nur Werte) | 1 neuer Fund (S4-01, umgesetzt), 2 bestätigt |
| B | geprüft | – (alles Prio 2 oder Option) | 1 neuer Fund (S4-04, entschieden E114), 1 Hinweis (S4-05) |
| C | geprüft | Prio 6 (GPIO1, 21, 39) nur Pinzustand | 1 Fund (S4-06), in der Tabelle korrigiert. Offener Prüfpunkt „Strombedarf am 3,3-V-Regler“ erledigt (unten) |
| D | geprüft | D10 (Option) mitgeprüft | 2 neue Hinweise (S4-07, S4-08), S4-08 in der Tabelle ergänzt, S4-07 entschieden (E116) |
| E | geprüft | Q6, Q7, R31–R35 (Option) mitgeprüft | ohne Fund |
| F | geprüft | F06 (EZO-EC, Prio 5) und F09 (Prio 6) nur Leitungen | 1 Fund (S4-09), Messkriterium in F12 ergänzt |
| G | geprüft | kurz geprüft (M4–M6, Lüfter, Heizer): nur Bekanntes aus [08](08_offene_fragen_und_ideen.md) | 2 neue Funde (S4-10, S4-11), Beitrag zur offenen Frage U13 (S4-12). S4-11 als Prüfpunkt in G14 ergänzt, S4-10 umgesetzt, S4-12 entschieden (E115) |
| Bestellliste | geprüft | – | Mengen und Typen stimmen, 2 Lücken (S4-13, S4-14). **Auf Wunsch des Nutzers in der Bestellliste ergänzt** (29.10.2026), dazu der Hinweis zu U13 (E115). Aufgabe „Aufbauplan: nicht übers Steckbrett markieren“ in [08](08_offene_fragen_und_ideen.md) |

**Funde:**

| Nr. | Baugruppe | Fund | Schwere | Stand |
|---|---|---|---|---|
| S4-01 | A (A07, A08, D19, G19) | **Rückströme des 5-V-Kreises:** Die Lasten am 5-V-Kreis (Matrix bis 2 A, Umwälzpumpe 0,6 A, ESP32) führen ihren Strom über die GND-Pins von U1 zurück, zusammen bis ca. 3,2 A. Ein Header-Pin des Pololu trägt 3 A, deshalb nutzt A08 beide VOUT-Pins. Für GND steht das nirgends, und für den Minus von X5 (Matrix, D19) ist kein Draht angegeben: Er liefe sonst über die Bahnen der Lochrasterplatine (E86: über ca. 1 A als Draht) | Hinweis | **Umgesetzt** (Nutzer, 29.10.2026, Anwendung von E86, keine neue E-Nummer): A07 beide GND-Pins, D19 Minus von X5 als Draht 0,75 mm² an U1 GND |
| S4-02 | A (F7, F8, E103) | **Ob F7 und F8 auslösen, ist nicht belegt.** Pololu nennt für den D36V50F5 nur „over-current and short-circuit protection“, keinen Strom, dazu einen Unterspannungsschutz am Ausgang. Bei vielen Wandlern führt der in einen Hiccup-Betrieb mit wenig mittlerem Strom. Dann löst eine flinke Sicherung womöglich gar nicht aus, und der 5-V-Kreis bricht immer wieder ein: ESP32, Watchdog und Piezo sind aus, im Gerät merkt es niemand, nur der Wächter in der Cloud. Der Test steht schon in [08](08_offene_fragen_und_ideen.md) („Kurzschluss an einem Abgang nach außen“), es fehlt nur, was dann zu tun ist | Mittel (bekannt) | Bestätigt. Test vor dem Einbau ins Becken. Plan B noch offen, erst nach dem Test entscheiden (E104) |
| S4-03 | A (X1, Netze) | X1 trägt 15 A (7,5 A pro Kontakt), nicht 20 A. Das ist in E81 bewusst so entschieden, der Stecker am Netzteil hat dieselbe Grenze. Die Tabelle „Netze“ sagt bei `+12V_IN` pauschal „für 20 A ausgelegt“ | Hinweis | Bestätigt, kein Handlungsbedarf |
| S4-04 | B (B10, B13, E111) | **Entwickeln und Flashen mit eingestecktem Watchdog.** Solange die Firmware noch keine Lebenszeichen schickt (erste Schritte am Breadboard ab Prio 2), im Download-Modus beim Flashen über USB und beim Debuggen setzt der ATtiny den ESP32 nach ca. 30 s über EN zurück. Jeder dieser Eingriffe zählt für die Sperre nach N Eingriffen (E45). Ein Flashvorgang kann so abbrechen, und für einen Einsteiger sieht es aus wie ein Fehler in der Firmware. Steht nirgends. Updates über WLAN betrifft das nicht | Mittel (Aufbau, nicht Sicherheit) | **Entschieden** (E114, V73, V74): ATtiny vor jedem Flashen über USB ziehen, Lebenszeichen und WLAN-Update früh in der Firmware. Bauhinweis in Baugruppe B, Reihenfolge in „Folgen für die Firmware“. Für den Umbau: in [14](14_watchdog_hauptschalter.md) und [18](18_projektplan.md) darauf verweisen (14 und 18 erledigt am 01.11.2026) |
| S4-05 | B (Q1, E112) | Der SUP53P06-20-E3 verträgt höchstens **150 °C** in der Sperrschicht, der alte IPP120P04P4L-03 175 °C. Bis Prio 4 reicht das auch im Fehlerfall (Rechnung unten), für die Entscheidung vor Prio 6 muss mit 150 °C gerechnet werden | Hinweis | Für die Entscheidung vor Prio 6 ([08](08_offene_fragen_und_ideen.md)) |
| S4-06 | C (B07, Regeln für die Pinwahl, E89) | GPIO15 und GPIO16 haben beim Einschalten doch einen **Low-Puls von ca. 60 µs** (im Datenblatt heißen sie XTAL_32K_P/N, Tabelle 2-2, und Hardware Design Guidelines). B07 sagte „kein Puls“. Harmlos: Low heißt Hauptschalter aus, und an PB2 des ATtiny ist Low ohnehin der Ruhezustand | Hinweis | **Korrigiert** in B07 und den Regeln für die Pinwahl (Faktenkorrektur ohne Änderung am Aufbau). E89 in 07 nennt den Puls nicht, für den Umbau (erledigt am 01.11.2026) |
| S4-07 | D (D14, Ausfallanalyse „3,3-V-Regler aus“) | **Fällt der 3,3-V-Regler aus, leuchtet die Matrix.** R20 hängt an `+3V3`. Ohne 3,3 V liegt diese Leitung nahe 0 V (ESP32, MCP23017 und Sensoren hängen unversorgt daran) und zieht OE nach unten statt nach oben. Die Pegelwandler laufen an 5 V weiter, die Matrix ist also freigegeben und zeigt eine Zeile dauerhaft mit zufälligen oder den letzten Daten, bis zu ca. 2 A (bei mehr löst F8 aus). Für die Tiere ungefährlich, die Umwälzpumpe läuft (E95). Aber Licht im Schlafzimmer, eine Zeile mit vielfacher Helligkeit, und der Ausfall bleibt im Gerät stumm (Piezo hängt am ESP32). Die Ausfallanalyse bewertet „3,3-V-Regler aus“ als ok, ohne die Matrix. Abhilfe ginge nur mit zusätzlicher Schaltung | Hinweis | **Entschieden** (E116, V77): bewusst akzeptiert, auch mit dem Risiko, dass das Panel bei längerem Leuchten Schaden nimmt (1/64-Scan). Bedienhinweis bei D14 |
| S4-08 | D (Ausführung) | Das Panel hat zwei HUB75-Stecker (IN rechts, OUT links, [13](13_led_matrix.md)). Steckt das Kabel in OUT, treiben die 74HCT245 gegen Ausgänge des Panels. Die Tabelle nannte nur „MARK“ für Pin 1 | Hinweis | **Ergänzt** als Bauhinweis in Baugruppe D |
| S4-09 | F (F12, E79) | **Leckagesensor: Nass-Pegel nicht gesichert.** Bekannt war nur die Frage, ob der Sensor trocken kräftig genug nach GND zieht ([08](08_offene_fragen_und_ideen.md), Widerstand S–GND unter ca. 10 kΩ). Die Gegenrichtung fehlt: Der MCP23017 erkennt High erst sicher ab 0,8 × VDD = 2,64 V (Schmitt-Trigger). Adafruit beschreibt einen „leicht vorgespannten Transistor“, dessen Ausgangsspannung mit der Wassermenge schwankt. Ist es ein Emitterfolger, kommt er an 3,3 V (über R71) auf höchstens ca. 2,6 V. Beide Bedingungen ziehen in entgegengesetzte Richtungen: Ein kräftiger Pull-down auf dem Modul senkt auch den Nass-Pegel. Dann würde ein Tropfen womöglich nicht erkannt, der Test mit dem nassen Finger (viel Wasser) aber bestehen. Das Datenblatt von Adafruit ist nur ein Bild und war nicht lesbar | Mittel | Messkriterien in F12 ergänzt (trocken unter 0,66 V, nass über 2,64 V an GPB2). Was bei Nichterfüllen geschieht, erst nach der Messung entscheiden (E104). Für 08 beim Umbau: den Tropfen-Test (Prüfpunkt „Osmosewasser und Kondensat“) mit Spannungsmessung an GPB2 verbinden (erledigt am 01.11.2026, A4) |
| S4-10 | G (G20, G26, G32, E86) | **Masse der Dosierpumpen.** G26/G32 führen den Minus von X18/X19 „über die Stiftleiste an GND“. Über diesen Minus fließt der Motorstrom zurück, bis 1,8 A, beim Anlauf bis 2,5 A, getaktet vom Treiber der Pumpe. Landet er auf der Signalmasse der Platine, läuft er über deren Bahnen und die Signalmasse (A07) zum Sternpunkt, also genau dort, wo E86 ihn nicht haben will (Stern, über ca. 1 A als Draht). U12 GND liegt an der Leistungsmasse (G20) | Mittel | **Umgesetzt** (Nutzer, 29.10.2026, zusammen mit S4-01): G26/G32 Minus von X18/X19 als Draht 0,75 mm² direkt an U12 GND. Die Servo-Leitung bezieht sich dann auf dieselbe Masse, der Unterschied zur Masse des ESP32 bleibt bei wenigen Millivolt |
| S4-11 | G (G14, F7, E103) | **Flinke F7 und der Anlaufstrom der Umwälzpumpe.** F7 ist mit 1 A flink gewählt, damit sie bei einem Kurzschluss hinter dem 5-V-Wandler schnell auslöst. Den Anlaufstrom der JYC-D1022 (5 V, 1–3 W) kennt niemand. Wiederholte Stromstöße ermüden eine flinke Sicherung, sie kann dann irgendwann beim Einschalten auslösen. U14 meldet das (Alarm), die Pumpe steht aber bis zum Tausch | Hinweis | **Ergänzt** als Prüfpunkt in G14 (50-mal schalten am Breadboard). Für 08 beim Umbau (erledigt am 01.11.2026, A4) |
| S4-12 | G (G07, U13, E109) | **Beitrag zur offenen Frage „Kurzschluss hinter U13“** (vor Prio 3, bremst die Bestellung von U13/U14). (1) Ein harter Kurzschluss bringt das Netzteil in den Hiccup, das Gerät startet neu, Q1 bleibt aus, und nach N Versuchen sperrt E48. Der Shunt sieht also nur wenige kurze Stromstöße (bei 20 A ca. 40 W für einige Millisekunden), die ein 2-W-Widerstand meist übersteht. Ob F4 vorher auslöst, ist unwichtig, denn Q1 trennt danach. (2) Kritischer ist eine **Überlast** zwischen ca. 3,2 und 5 A, z. B. ein defekter Mistflow: U11 begrenzt seinen Eingangsstrom auf ca. 5 A (Pololu), F4 (4 A träge) löst dabei nie aus, der Shunt (0,1 Ω, 2 W) heizt sich dauerhaft mit bis zu 2,5 W auf, und der INA219 zeigt nur noch „über 3,2 A“. Laut E109 meldet die Messung nur, sie schaltet nichts ab | Mittel | **Entschieden** (E115, V75, V76): Überstrom über ca. 3 A länger als ca. 5 s schaltet den Nebler ab, Alarm. Harter Kurzschluss akzeptiert. U13/U14 können wie geplant bestellt werden. Ursprünglicher Vorschlag: Bei anhaltendem Überstrom (über ca. 3 A länger als einige Sekunden) schaltet die Firmware den Nebler aus und gibt Alarm. Ein defekter Nebler befeuchtet ohnehin nicht, E105 („Nebler nie sperren“) gilt für die Temperatur-Obergrenze. Ergänzt im Review von PR #23: Die 5-A-Grenze von U11 gilt nur, solange er hochsetzt, Begründung in E115 korrigiert, der Anschlag zählt als Überstrom. Zweite Stufe verworfen (V78) |
| S4-13 | Bestellliste, F (Leckagesensor, X14, E99) | **Der Adafruit 4965 hat keinen JST-PH-Stecker**, sondern eine 3-polige Stiftleiste 2,54 mm: In Adafruits Anleitung werden Buchsen-Kabel direkt auf die Pins des Sensors gesteckt. Tabelle (Bauteile F, Stecker X14) und E99 gingen von JST PH aus. Für den Erstaufbau braucht es ein Kabel Buchse–Buchse (X14 und Sensor sind beide Stiftleisten), in der Bestellliste steht gar kein Kabel | Hinweis | **Korrigiert** in Bauteile F, Stecker X14 und dem Hinweis zur Bestellliste in der Tabelle. In der Bestellliste ergänzt: 3 Kabel Buchse–Buchse (Dupont), ca. 30–50 cm. Beim Auspacken prüfen. E99 in 07 nennt JST PH am 4965: für den Umbau (erledigt am 01.11.2026) |
| S4-14 | Bestellliste, E (Encoder) | Bauteile E nennt für das Trägerplatinchen des Elma E33 eine **gewinkelte** Stiftleiste 4-polig. Die Bestellliste führt nur gerade Stiftleisten | Hinweis | **In der Bestellliste ergänzt:** eine gewinkelte Stiftleiste 1 × 40, 2,54 mm (kann warten) |

**Ohne Fund geprüft:**

- **A (Prio 1–4):** Netzteil nach dem aktuellen Datenblatt (meanwell.com, Fassung 2026-04-03): 12 V ±5 % (11,4–12,6 V), Überlast bei 105–135 % der Leistung mit Hiccup, Überspannung bei 105–135 % (12,6–16,2 V), −V am Schutzleiter, Pinbelegung R7B (1 und 4 Plus, 2 und 3 Minus), Anstiegszeit 50 ms, Kabel 16 AWG. Gate von Q1 bei 16,2 V: −13,3 V (erlaubt ±20 V). Strombudget nachgerechnet: 12,7 A am Netzteil, 11,2 A durch Q1. F1 (3,15 A T) trägt höchstens ca. 1,6 A (3,2 A bei 5 V, 11,4 V, 88 %). D36V50F5: EN mit 100 kΩ nach VIN (offen = an), 3 A pro Header-Pin, Eingang bis 50 V, Verpolschutz bis 40 V, Soft-Start. Querschnitte A02–A18 passen zu den Strömen. C1 (25 V) liegt über der Überspannungsgrenze. Einschalten, Abschalten und USB ohne Netzteil (A09) wie beschrieben.

- **B (Prio 2):** Q1 nach Datenblatt (Vishay, Rev. C 2020): Pins 1 G, 2 D (Fahne), 3 S, Gate ±20 V, Schwelle −1 bis −3 V, 19,5 mΩ bei −10 V, Sperrschicht höchstens 150 °C. Gate über R1/R2: −9,6 bis −10,3 V (bei 16,2 V Überspannung −13,3 V), Gate-Strom ca. 1 mA, Basisstrom von Q2/Q3 ca. 0,25 mA (sicher gesättigt). Q2 an, Q3 aus: kein Strompfad. Beim Einstecken teilen C3/C4 einen Sprung auf ca. −0,75 V am Gate, unter der Schwelle. Einschalten nach ca. 2,8 ms, Flanke ca. 16 V/ms, Ausschalten nach ca. 36 ms plus 7,5 ms Übergang, dabei ca. 0,17 J bei 11 A, im sicheren Arbeitsbereich. Wärme bei 4,7 A ca. 0,6 W, ca. 35 K bei 62 K/W. **Fehlerfall bis Prio 4:** U11 begrenzt seinen Eingangsstrom auf ca. 5 A (Pololu, gilt nur, solange er hochsetzt, siehe „Review von PR #23“: darüber begrenzt E115 die Dauer auf ca. 5 s), mit beiden Pumpen und CO2 also höchstens ca. 7,5 A durch Q1, ca. 1,5 W, Sperrschicht ca. 135 °C bei 40 °C Gehäuseluft, knapp unter 150 °C. Ein harter Kurzschluss löst F4 oder den Hiccup aus, bevor Q1 heiß wird. Pegel: B09 3,0 V an GPB3, B10 3,0 V an PB2 (ATtiny erkennt ab 0,6 × VCC = 2,0 V), B20 3,1–3,4 V an GPB6. Bei 16,2 V Überspannung 4,4 V an GPB6, über VDD + 0,6 V, der Klemmstrom bleibt mit ca. 70 µA weit unter den erlaubten 20 mA (gilt ebenso für G48). Reset über Q4/R11 zieht EN auf ca. 0,1 V. ATtiny stromlos oder im Reset: R6 und R10 halten Q3 und Q4 aus, GPB3 liest „gesperrt“. MCP1702 nach Datenblatt: TO-92 Pin 1 GND, 2 VIN, 3 VOUT, Eingang bis 13,2 V, stabil ab 1 µF. Selbsttest Schritt 5: Die Kondensatoren hinter Q1 entladen sich über U12 und den Teiler in deutlich unter 10 s.

- **C (Prio 1–4):** Schaltplan DevKitC v1.1 (Espressif, 30.11.2022): Regler SGM2212-3.3 (800 mA), zwei Schottky-Dioden 1N5819HW von den USB-Buchsen auf 5 V (A09 stimmt; Espressif nennt die drei Versorgungsarten „mutually exclusive“, die Dioden verhindern aber die Rückspeisung in den USB-Anschluss), EN mit 10 kΩ und 1 µF, Pinbelegung J1/J3 wie in der Tabelle. **Strombedarf am 3,3-V-Regler** (offener Prüfpunkt oben): ESP32-S3 beim Senden bis 340 mA (Datenblatt Tabelle 5-7) plus Octal-PSRAM, dazu ca. 30 mA an externen 3,3-V-Lasten, im Fehlerfall bis 4 × 70 mA (nasse Fühlerkabel über 47 Ω): unter ca. 0,7 A, der SGM2212 reicht. Pinzustände nach Datenblatt v2.2, Tabelle 2-1: GPIO40 (OE) ohne Pull beim Reset, R20 hält OE also hoch. GPIO39 Pull-up nur, solange EFUSE_DIS_PAD_JTAG nicht gebrannt ist. GPIO45/46 Pull-down, GPIO0, 43, 44 Pull-up, GPIO47/48 ohne Puls. ESP32-Eingänge: High ab 0,75 × VDD, interne Pulls ca. 45 kΩ, Ausgänge High mindestens 2,64 V (genug für 74HCT245 und BC547). MCP23017 (Datenblatt DS20001952): GPIO Low bis 0,2 × VDD, High ab 0,8 × VDD, RESET ebenso, höchstens 25 mA pro Ausgang, Klemmstrom ±20 mA, GPA7/GPB7 nur Ausgang. Reset über EN: R11 entlädt die 1 µF auf dem Board mit höchstens 15 mA. Offene Eingänge am MCP haben alle einen Pull (intern oder R8, R36/R37, R64, R66). Pull-ups am zweiten I²C-Bus im ungünstigsten Fall ca. 1,4 kΩ, unter 3 mA.

- **D (Prio 1):** Pinbelegung 74HCT245 (1 DIR, 2–9 A1–A8, 10 GND, 11–18 B8–B1, 19 OE̅, 20 VCC) und Zuordnung A → B in D01–D14 stimmen, DIR an 5 V heißt A → B, OE̅ an GND heißt immer frei. HUB75-Belegung (1 R1, 2 G1, 3 B1, 4 GND, 5 R2, 6 G2, 7 B2, 8 GND, 9–12 A–D, 13 CLK, 14 LAT, 15 OE, 16 GND) passt zu den Leitungen. HCT erkennt 3,3 V sicher (High ab 2,0 V), die Ausgänge des ESP32 liefern mindestens 2,64 V. Alle unbenutzten Eingänge von U7 liegen an GND (D11, D16, D10 falls D nicht gebraucht). Beim Einschalten folgt `+3V3` dem 5-V-Kreis innerhalb von Millisekunden, OE ist also hoch, bevor das Panel arbeitet. Reset durch den Watchdog: GPIO40 hochohmig, R20 hält OE hoch. Strapping-Pins an Eingängen der 74HCT245 ziehen nichts. Matrix-Strom über JST-XH (3 A) und AWG 22 bei 2 A ungedeckelt in Ordnung.

- **E (Prio 2, Option):** Piezo nach Murata: 12 nF ±30 %, höchstens ±15 V, 4 kHz. Laden über R29 in ca. 1,2 µs, Entladen über R30 in ca. 12 µs, beides weit unter einer halben Periode (125 µs). Spitzenstrom ca. 47 mA, Q5 mit ca. 0,55 mA Basisstrom ausreichend gesättigt. Kurzschluss am Piezo-Kabel: 47 mA (5 V) bzw. 58 mA (12-V-Option), R29/R31 je höchstens 0,34 W bei 0,6 W. 12-V-Option: Q6 mit ca. 1,1 mA Basisstrom, D1 (40 V) sperrt den Rückweg in den 5-V-Kreis, Q5 sperrt bis 45 V. Encoder: Zeitkonstanten 0,1 ms (fallend) und 0,2 ms (steigend), Pegel über R21/R24 sicher, der Low-Puls von GPIO10–12 beim Einschalten ist harmlos. Den Elma E33 nicht nachgeprüft (passiver Encoder).
- **F (Prio 2–4):** SEN0205 nach DFRobot: 5 V, Ausgang bis 12 mA, Low unter 0,1 V, High über 4,6 V. Mit R67/R68 (47 Ω) sinkt die Versorgung um ca. 1 V, laut Hersteller läuft der Sensor auch an 3,3 V. Low kommt über BAT85 (bei 0,33 mA ca. 0,3 V) mit höchstens ca. 0,4 V an GPB0/1 an, erkannt wird bis 0,66 V. High sperrt die Diode. Kurzschluss im Sensorkabel: 0,53 W in R67/R68 (1 W). DS18B20: 47 Ω kosten bei 1,5 mA Wandlungsstrom ca. 70 mV, Kurzschluss 0,23 W in 0,6 W. Lichtsensor und RTC an 3,3 V mit eigenen Pull-ups, Adressen 0x10 und 0x68 ohne Konflikt am zweiten Bus.

- **G (Prio 2–4):** D4184-Modul mit AOD4184A (Alpha & Omega): Schwelle 1,7–2,6 V, unter 9,5 mΩ bei 4,5 V, laut Kennlinie bei 3,3 V am Gate typisch voll durchgeschaltet. CO2 (0,45 A) und Nebler (2,2 A) auch im ungünstigsten Fall weit unter 0,5 W pro Modul. Der Strom von R38/R39 (0,33 mA) belastet den MCP23017 nicht. M3: Q8 zieht TRIG gegen R40 auf ca. 0,1 V (5 mA), ohne Signal 5 V über R40 (E95). CO2-Rückmeldung G48: 3,1–3,4 V bei geschlossenem Ventil, Low bei offenem, bei abgezogenem Ventil oder Hauptschalter aus, Freilaufdiode D4 richtig gepolt. U11: Schaltgrenze 5 A, bei 12 V Eingang reicht das für den Mistflow (24 V, 1 A, ca. 2,2 A Eingang). Beim Einschalten von M2 laden sich die Ausgangskondensatoren von U11 über Spule und Diode, kurz und weit unter dem, was F4 auslöst. Dosierpumpen: Gate von Q9/Q11 bei −5,45 V (Datenblattwert gilt ab −4,5 V), 1,8 A machen ca. 0,1 W. U12 (5,5 A) trägt beide Pumpen (3,6 A, Anlauf 5 A), F5 sieht ca. 2 A. Ein ESP32-Neustart setzt per EN auch den MCP zurück, Q10/Q12 gehen aus. U14: höchstens 0,1 W im Shunt (F7 1 A).
- **Rest (Prio 5, 6):** Lüfter (G41, G42): offener Kollektor an 25 kHz unkritisch, Tacho-Filter 0,47 ms bei höchstens ca. 100 Hz in Ordnung. Peltier mit 3,3 V am Gate (G37), H-Brücke mit 5-V-Eingängen (G40, das IBT-2-Modul hat meist einen 74HC-Puffer an 5 V, der 3,3 V nicht sicher erkennt) und Q1 vor Prio 6 stehen schon in [08](08_offene_fragen_und_ideen.md). EZO-EC (F06) nur die Leitungen geprüft.

- **Bestellliste:** Alle Bauteile mit Prio 1–4 und „Option“ aus den Bauteillisten A–G per Skript gezogen und gegen die Liste gelegt. Vollständig bis auf S4-13 und S4-14. Mengen nachgezählt: 10 kΩ 29 Stück, 100 kΩ 13, 1 kΩ 6, 4,7 kΩ 5, 27 kΩ 2, 47 Ω 4 (0,6 W) und 2 (1 W), 100 Ω 2, BC547 8 von 20, 100 nF 6 von 20, Sicherungshalter 8 von 10, Sockel 2/3/2. Typen stimmen mit der Tabelle (HCT, DIP-Bauformen, N8R8, SUP53P06-20-E3, flinke F7/F8). Preise und Lieferbarkeit gehören nicht zu diesem Schritt.

**Datenblätter, die nicht abgerufen werden konnten:**

- Meanwell GST220A: Der Link in der Tabelle (meanwellaustralia.com.au) ließ sich mit dem Werkzeug nicht direkt öffnen. Gelesen wurde die aktuelle Fassung auf meanwell.com, gleiche Werte.
- Kycon KPJX-PM-4S: kein Datenblatt des Herstellers gefunden, nur Händlerangaben (RS, Jameco: 7,5 A pro Kontakt).
- Pololu D36V50F5: Produktseite gelesen, einen Kurzschlussstrom nennt Pololu nicht (S4-02).
- ESP32-S3: Datenblatt v2.2 und Hardware Design Guidelines gelesen (Link der Tabelle führt auf dieselbe Datei).
- Adafruit 4965: Das „Datasheet“ auf adafruit.com ist nur ein Bild, nicht lesbar (S4-09).
- AOD4184A: Datenblatt von Alpha & Omega (Rev. 0, 2009) gelesen. Welche MOSFETs auf den gekauften D4184-Modulen sitzen, zeigt erst das Teil.
- 74HCT245: Datenblatt nicht abgerufen, Standardwerte (High ab 2,0 V bei 5 V).
- ATtiny85 und BC547: Datenblätter nicht abgerufen, Werte aus Kenntnis (ATtiny85: 0–10 MHz ab 2,7 V, Eingang High ab 0,6 × VCC; BC547 im TO-92: C-B-E). Die Pinbelegung jedes BC547 steht ohnehin als Prüfpunkt in der Tabelle.

**Grenzen dieses Durchgangs (ehrlich, 29.10.2026):**

- **Gründlich gerechnet:** Spannungen, Ströme, Pegel, Wärme, Einschalten, Absturz und Reset für alle Leitungen mit Prio 1–4. Dabei die Klassen, die in Schritt 3 nicht Zeile für Zeile wiederholt wurden: Zustandswechsel, Spannungspegel, offene Eingänge, Strombelastbarkeit, Auslösen der Sicherungen, Masse und Rückströme, Wärme, Datenblatt der Versorgung, ersetzte Teile (Q1).
- **Nur grob:** Störungen (keine Rechnung zu Leitungslängen und Takt), Feuchte und Kondensat (Geometrie des Rucksacks nicht angesehen), verwechselbare Stecker (nur HUB75, X1, XH), sicherer Arbeitsbereich von Q1 (Schätzung statt Ablesen im Diagramm), Wärme im geschlossenen Gehäuse (keine Gehäusetemperatur bekannt, gerechnet mit 40 °C).
- **Nicht geprüft:** Prio 5 und 6 nur überflogen, Preise und Lieferbarkeit (nicht Teil dieses Schritts, nur nebenbei: SUP53P06-20-E3 bei Farnell vorrätig), Doku-Review. Die **Ausfallanalyse** gehört laut Teil 1 zu Schritt 4, sie wurde nur dort angefasst, wo ein Widerspruch zur Tabelle auffiel (S4-07, FD02). Nachholen in der Breadboard-Phase ([08](08_offene_fragen_und_ideen.md)), ergänzt im Review von PR #23.
- **Datenblätter nur aus Händlerangaben oder gar nicht:** siehe Liste oben, außerdem nicht geöffnet: DFR0821, DFR0523 (Servo-Eingang), Adapter des KIT0021, INA219 selbst (Werte aus Adafruit und Schritt 3), BAT85, Phoenix MKDS, Sicherungshalter von Wittko, die Seiten zu den D4184-Modulen (ProtoSupplies, Codrey). Vom U3V50F24 nur Händlerseiten (Schaltgrenze 5 A).

**Veraltetes in anderen Dateien (nur notiert, für den Umbau):**
- [README](../../README.md): „Das Projekt steht kurz vor dem großen Review.“ Der Technik-Review ist seit 29.10.2026 abgeschlossen, als Nächstes wird bestellt (ergänzt im Review von PR #23). **Erledigt am 01.11.2026 (A4).**
- [03](03_firmware_und_betrieb.md), „Bewusst akzeptiertes Restrisiko“, und [04](04_bedienung_und_alarme.md): E116 nachtragen (Matrix ohne 3,3 V, Bedienhinweis „Zeile steht hell: Gerät kurz vom Strom trennen, X5 abziehen, wieder einstecken, die Pumpe läuft weiter“). In der [Ausfallanalyse](../../hardware/ausfallanalyse.md) beim „3,3-V-Regler aus“ ergänzen. **Ausfallanalyse erledigt am 01.11.2026 (A3)**, 03 und 04 am 01.11.2026 (A4).
- [08](08_offene_fragen_und_ideen.md), „Kurzschluss hinter dem Strommesser des Neblers“: entschieden (E115), abgehakt im Review von PR #23.
- [14](14_watchdog_hauptschalter.md), [18](18_projektplan.md): auf E114 verweisen (ATtiny vor dem Flashen über USB ziehen, Lebenszeichen und WLAN-Update früh). **14 erledigt am 01.11.2026 (A2)**, 18 am 01.11.2026 (A4).
- [07](07_entscheidungen.md), E99: „JST PH am Adafruit 4965“, der Sensor hat eine Stiftleiste (S4-13). **Erledigt am 01.11.2026.**
- [02](02_hardware.md), „Strombedarf“: „Hauptschalter: Bei 11,2 A und warmem Bauteil (ca. 4,4 mΩ) ca. 0,55 W“ gilt für den alten IPP120P04P4L-03. Mit dem SUP53P06-20-E3 sind es ca. 3,7 W (vor Prio 6 neu entscheiden, S4-05). **Erledigt am 01.11.2026 (A2).**

- [Ausfallanalyse](../../hardware/ausfallanalyse.md), FD02: „Watchdog (Neustart nach ca. 1 s)“. Seit E111 fällt die Freigabe nach ca. 3 s weg, der Neustart kommt erst nach ca. 30 s. Hängt der ESP32 mit OE aktiv auf Low, kann eine Zeile also bis zu ca. 30 s leuchten (die Watchdogs in ESP-IDF starten bei den meisten Hängern früher neu). **Erledigt am 01.11.2026 (A3).**
- [Ausfallanalyse](../../hardware/ausfallanalyse.md), „3,3-V-Regler des DevKitC aus“: Folge für die Matrix fehlt (S4-07). **Erledigt am 01.11.2026 (A3)**, dazu die neue Zeile FD05.

### Review von PR #23 (29.10.2026)

Ein eigener Claude-Durchgang hat die Änderungen von PR #23 (Schritt 4) geprüft, vor allem E114–E116, V73–V77 und die Verbindungstabelle. Geprüft wurden die Änderungen des PR, nicht Schritt 4 für jede Leitung neu. Die Entscheidungen hat der Nutzer im Gespräch Punkt für Punkt bestätigt.

| Datei | Fund | Klasse | Stand |
|---|---|---|---|
| [07](07_entscheidungen.md), E116, [Verbindungstabelle](../../hardware/verbindungstabelle.md), D14 | Der Bedienhinweis „Gerät vom Strom trennen“ stoppt auch die Umwälzpumpe, und zwar genau bei dem Ausfall, für den E95 sie weiterlaufen lässt (3,3-V-Regler aus). E116 begründet die Ungefährlichkeit selbst mit der laufenden Pumpe. Widerspricht Regel 3 | Widerspruch, Sicherer Zustand pro Last | Gelöst: Gerät kurz trennen, X5 abziehen, wieder einstecken. Die Pumpe läuft weiter |
| [07](07_entscheidungen.md), E115, S4-12 | Die Begründung nahm an, U11 begrenze seinen Eingangsstrom immer auf ca. 5 A. Das gilt nur, solange er hochsetzt: Eingang und Ausgang sind über Spule und Diode verbunden. Bricht die Ausgangsspannung unter 12 V ein, fließen z. B. 6–8 A, F4 hält das Minuten. Der INA219 zeigt dann nur seinen Höchstwert, und nach E109 hätte die Firmware ihn als unsinnigen Wert eines defekten Moduls deuten können. Auch die Rechnung zu Q1 im Fehlerfall (Schritt 4, B) stützte sich auf die 5 A | Strombelastbarkeit, Auslösen der Sicherungen | Gelöst: Anschlag zählt als Überstrom (E115, Folgen für die Firmware), Begründung und Rechnung korrigiert. Vorgeschlagene zweite Stufe (Hauptschalter aus, wenn M2 nicht trennt) verworfen (V78) |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), Bauhinweis Flashen (B), E114 | Der Bauhinweis sagt nicht, dass der ATtiny nur stromlos gezogen und gesteckt wird, anders als beim DevKitC (D14). Zusammen mit A09 (flashen nur mit Netzteil) fehlt die Reihenfolge. Die 3 s bis zum ersten Lebenszeichen standen nur für den Neustart nach einem Update, sie gelten für jeden Neustart | Zustandswechsel, Verwechselbare Stecker, Neustart-Schleifen | Gelöst: Reihenfolge im Bauhinweis, „jeder Neustart“ in den Folgen für die Firmware, Sockel mit gedrehten Kontakten (Bauteile B, Bestellliste) |
| [08](08_offene_fragen_und_ideen.md), [Bestellliste](../../hardware/bestellliste.md) | „Kurzschluss hinter dem Strommesser des Neblers“ stand in 08 weiter als offen, die Bestellliste sagte schon „entschieden (E115)“. Weil 08 der einzige Ort für offene Fragen ist und der PR die Frage selbst entscheidet, gehört das Abhaken in diesen PR, nicht in den Umbau | Widerspruch | Gelöst: in 08 abgehakt |

**Bestätigt:** Nichts aus dem Konzept gekürzt (wortweiser Vergleich, alles Entfernte ist umformuliert oder als Korrektur genannt). `build.py` erzeugt dieselben Dateien und meldet keine Hinweise. S4-13 stimmt: Adafruit gibt die Maße des 4965 mit Stiftleiste an und schließt ihn in der eigenen Anleitung über ein Kabel mit Buchsen an. V73 ist gut begründet: Ein vergessener ATtiny fällt sofort auf (Hauptschalter bleibt aus), eine vergessene offene Steckbrücke nicht. V75 stimmt: Beim 1,25-Fachen des Nennstroms löst keine Feinsicherung aus.

### Funde aus der Bestellung (30.10.2026)

Beim Zusammenstellen der Bestellung aufgefallen. Neue Fehlerklassen, Gegenmaßnahmen stehen in der [Bestellliste](../../hardware/bestellliste.md), Abschnitt „Damit nichts fehlt“.

| Fund | Fehlerklasse | Stand |
|---|---|---|
| HUB75-Flachbandkabel stand als „liegt dem Panel meist bei“ unter „vorhanden“, lag aber nicht bei | **Ungeprüfte Annahme „vorhanden“ oder „liegt bei“** | Kabel bestellt. Regel: „vorhanden“ nur nach Nachsehen durch den Nutzer |
| Kaltgerätekabel für das Netzteil fehlte auf jeder Liste | **Zubehör, das nicht zum Lieferumfang gehört** | Bestellt. Regel: für jedes Gerät mit Stecker die Gegenseite klären |
| Board (N8R8) und RTC (DFR0821) nach der Auswahl nicht mehr lieferbar, Piezo läuft aus, Adafruit 2104 nirgends lieferbar | **Lieferbarkeit und Lebenszyklus nicht geprüft** | E118, E119, Piezo in 08, Adapter selbst gebaut. Regel: vor dem Festlegen Lebenszyklus und Lager bei mindestens zwei Händlern für Privatkunden prüfen |
| Einspeiseklemme bei Octopart nicht gefunden (Suche über den Namen), 2,5-A-Sicherung mit falscher Nummer, Lichtsensor 4162 falsch zugeordnet | **Teilenummer statt Name, Zuordnung nicht geprüft** | Korrigiert, `pruefen.py` meldet Fehlzuordnungen |
| Das D4184-Modul stand seit dem Review „bei Amazon“ in der Liste, ein Angebot hatte niemand ausgesucht. Unter „D4184“ finden sich vor allem die Module mit Optokoppler, die gemeinte Bauform heißt im Handel „Dual MOSFET 15A 400W“ oder „XY-MOS“ | **Gattungsname statt geprüftem Angebot** | Angebot gewählt und an den Produktfotos geprüft ([Bestellliste](../../hardware/bestellliste.md), Abschnitt 2), Prüfregel in `typpruefung.csv` geschärft. Regel 9 in „Damit nichts fehlt“ |
| Bewertungen bei Amazon: Die Module schalten an 3,3 V nicht voll durch. Rechnung G (Schritt 3) ging von 3,3 V am Gate aus. Im ungünstigsten Fall liefert ein ESP32-Ausgang nur 2,64 V (Abschnitt C), der MCP23017 unter Last ebenfalls etwas weniger, und die Schwelle des AOD4184A liegt bis 2,6 V: auf dem Papier kein Abstand. Gemessen ist es für unsere Ströme unkritisch: [ProtoSupplies](https://protosupplies.com/product/high-power-dual-mosfet-switch-module/) misst am selben Modul bei 3 V am Gate und 5 A 38 °C (Raum 22 °C, ohne Luftstrom), rät an 3,3-V-Logik zu weniger als 10 A und weist auf Streuung hin. Bei uns bis Prio 4 höchstens 2,2 A (Nebler) | **Typwerte statt ungünstigstem Fall** | Für Prio 2–4 unkritisch. Test jedes Moduls unter Last mit 3,3 V in [08](08_offene_fragen_und_ideen.md), Reservemodule für Ausreißer. Peltier (6,5 A) bleibt offen in 08 |
| Laut Produktfoto sitzen auf dem Modul ein 10-kΩ-Widerstand (R1, Aufdruck 103, vermutlich Pull-down am Gate) und eine Status-LED mit 1,2 kΩ (R2, Aufdruck 122), vermutlich am Eingang. Rechnung G ging von 0,33 mA Last am MCP-Ausgang und 5 V an TRIG der Umwälzpumpe aus. Mit LED: bis ca. 2 mA pro Ausgang (erlaubt 25 mA) und an M3 ca. 3,4–3,8 V an TRIG (R40 gegen R1 und LED, je nach LED-Farbe) | **Bauteile auf einem fertigen Modul nicht mitgerechnet** | Unkritisch: TRIG bleibt über der 3-V-Grenze aus 08, für 0,6 A Pumpenstrom reicht das. Messen in 08 (Widerstand TRIG–GND, Spannung an TRIG). E94 in der Verbindungstabelle („ob ein Pull-down auf dem Modul sitzt, ließ sich nicht klären“) beim Umbau nachziehen (E107). Erledigt am 01.11.2026 (A3) |

#### Veraltete Stellen nach E118 und E119 (30.10.2026)

Nur notiert, aufgeräumt wird beim Umbau des Repos (E107).

| Datei | Fund | Art | Stand |
|---|---|---|---|
| [02](02_hardware.md) | RTC-Zeile nennt DFR0821 mit DS3232 und den Zusatzspeicher | Veraltet (E119) | Erledigt am 01.11.2026 (A2) |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md) | FF11 und MA7 nennen den Merker „im DS3232“, gilt gleich für den DS3231 | Veraltet (E119), harmlos | Erledigt am 01.11.2026 (A3) |

### Schlusscheck der Bestellliste (30. und 31.10.2026)

Unabhängiger Schlusscheck vor der Bestellung, im Auftrag des Nutzers, als hätte ein anderer die Liste geschrieben. Per Skript: Vollständigkeit aller Kennzeichen mit Prio 1–4 oder „Option“ aus `aufbauplan/verbindungen.json` (154 Bauteile, 11 sonstige Teile, 9 Kabel), Warenkorb-Datei gegen die DigiKey-Tabelle (41 von 41 Zeilen gleich), Warenkorb gegen den Octopart-Export, Fundstellen für DFR0821, 2104 und N8R8. Danach die Warenkörbe des Nutzers (DigiKey als Export, RS, Eckstein und Amazon als Screenshots) gegen die Liste. Mengen, Werte und die verwechselbaren Typen der Liste stimmten. Die Funde lagen am Rand:

| Fund | Fehlerklasse | Stand |
|---|---|---|
| Sicherungshalter und Hauben hatten keinen festen Händler („DigiKey oder RS“) und standen in keiner Upload-Datei. Der Zeilen-Check hätte ihr Fehlen nicht bemerkt, ohne sie kein F1 und F8 im ersten Test | **Teil ohne festen Bezugsweg** | Bei RS bestellt (Halter 893-0586, Haube 893-0596) |
| Im RS-Warenkorb lag der Encoder E33-VT6C2 (32 Rasten) statt der VT652 | **Fast gleich heißende Variante** | Vom Nutzer bewusst behalten (E120) |
| Nach dem Hochladen fehlte im DigiKey-Warenkorb die Zeile F3086-ND (3,15 A träge für F1 und F5), obwohl auf Lager | **Upload unvollständig** | Von Hand ergänzt, Regel 7 der Bestellliste ergänzt |
| Murata-Piezo im Warenkorb nicht auf Lager, Same Sky CPT-2207-84T und Soberton PT-2207 bei diesen Händlern auch nicht | **Lieferbarkeit und Lebenszyklus** | PUI Audio AT-2440-TWT-R (E121) |
| Das JST-XH-Set bei Amazon enthält Stiftleisten, Gehäuse und lose Kontakte, aber keine vorgecrimpten Kabel | **Set-Inhalt nicht am Foto geprüft** | XH-Crimpzange oder fertige Kabel aus der Werkstatt (Bestellliste, „Nicht bestellt“), neue Regel 10 |
| Das Board bei Amazon ist die Variante mit Antennenbuchse, E118 rechnete mit der Antenne auf der Platine. Laut Angebotsfoto wählt eine Lötbrücke am Modul zwischen Platine und Buchse. Die Fotos zeigen außerdem **zwei verschiedene Boards**: 44 Pins in der Reihenfolge des Originals (RGB-LED an GPIO48) und 42 Pins in anderer Reihenfolge | **Variante, Angebotsfotos nicht einheitlich** | Nachtrag zu E118, Prüfpunkte (1), (2) und (4) in der Verbindungstabelle, Baugruppe C |
| Beim D4184 wurde ein 16er-Pack aus einem anderen Angebot bestellt als das in PR #29 an den Fotos geprüfte (B0GXDLXPW4) | **Geprüftes Angebot nicht das bestellte** | Vom Nutzer korrigiert (31.10.2026): das geprüfte 8er-Pack nachbestellt, das 16er-Pack geht zurück |
| Fehlten auf der Liste: PH2.0-Kabel (verlangt im Abschnitt „Stecker“ der Verbindungstabelle), Elko 10 µF für „Arduino as ISP“ (nur Annahme „Starter-Kit“), Vorratstanks für Prio 4 | **Fehlendes Teil** | PH2.0 und Tanks unter „Später“, Elko aus der Werkstatt |
| Annahmen ohne Nachsehen: welche Werte das Widerstands-Sortiment hat, CO2-Set als „bestellt“ unter „vorhanden“, Mistflow, Pumpe und Uno ohne Datum, Werkzeug nur teilweise abgefragt (Bohrer, Seitenschneider, Breadboard-Größe), USB-Kabel des Uno | **Ungeprüfte Annahme „vorhanden“** | In der Bestellliste als „aus der Werkstatt, nachsehen“ oder „Datum fehlt“ markiert |
| Preismatrix, `stueckliste.csv` und `typpruefung.csv` verlangten noch das Original-N8R8 und führten N16R8 als Verwechslung, die Preismatrix nannte DFR0821 und 2104 als offen | **Veraltet nach E118, E119** | Korrigiert |
| Bestellliste: „vier Zeilen aus der Websuche“ (es waren sechs), Bedarf 47 Ω und 100 Ω mit 6 statt 8 | **Zählfehler** | Korrigiert |
| Die Liste „kabel“ im Aufbauplan wird von Hand in `layout.json` gepflegt und ist unvollständig: PSU → X1, X6, X7, X8, X10, X11, X12 und X13 fehlen. Die Kabeltabelle der Bestellliste ist vollständiger als ihre Referenz | **Prüfwerkzeug unvollständig** | Erledigt 31.10.2026: `build.py` leitet die Kabel aus allen Verbindungen von einem Anschluss X… zu einem Teil außerhalb ab (im Layout „extern“ oder „am_kabel“) und meldet Anschlüsse aus „Stecker“ ohne Kabel |
| In `verbindungen.json` haben R38, R39, R55 und R56 alle Prio „2“: Die Tabellenzeile „2, 3, 6, 6“ liefert nur den ersten Wert | **Prüfwerkzeug** | Erledigt 31.10.2026: Stehen in einer Zeile so viele Prio-Werte wie Kennzeichen, bekommt jedes seinen Wert |
| Regel „zwei Händler für Privatkunden“: RTC 5188 nur bei DigiKey geprüft, E33-M45T nur bei RS | **Lieferbarkeit** | Zur Kenntnis, keine Änderung |

**Nicht geprüft:** Lager und Preise außerhalb der Warenkörbe des Nutzers, die RS-Nummern, die Angaben zum Würth-Halter (RM 15, 20 A nach UL, 6,3 A nach VDE, passende Haube), der Inhalt der Amazon-Sets über die Fotos hinaus, ob die Lötstifte von Einspeiseklemme und Sicherungshaltern ins Lochraster passen, das Raster des HUB75-Steckers am Panel, ob 2,5 mm² in die Lötkelche von X1 passt, Pins und Pull-ups der RTC 5188. Die Schaltung selbst wurde nicht neu bewertet, nur die Typen gegen die Tabelle.

#### Veraltete Stellen nach E120, E121 und aus dem Schlusscheck (31.10.2026)

Nur notiert, aufgeräumt wird beim Umbau des Repos (E107). Was eine E-Nummer berührt, ist ein Vorschlag für 07.

| Datei | Fund | Art | Stand |
|---|---|---|---|
| [02](02_hardware.md) | Bedienelemente: E33-VT652 mit 16 Rasten. Tongeber: Murata PKM22, dazu „87 dB bei ±1,5 V“ (DigiKey nennt 75 dB bei 1,5 V) | Veraltet (E120, E121) | Erledigt am 01.11.2026 (A2) |
| [04](04_bedienung_und_alarme.md) | „Elma E33 mit 16 Rasten“, „Gewählt ist der Murata PKM22EPPH4001-B0“ | Veraltet (E120, E121) | Erledigt am 01.11.2026 (A4) |
| [17](17_encoder.md) | Auf die VT652 ausgelegt: Bestellschlüssel, „32 Rasten wären zu fein“, Firmware-Hinweis „4 Flanken pro Raste“ | Veraltet (E120). Für die Firmware gilt die Verbindungstabelle, „Folgen für die Firmware“ | Erledigt am 01.11.2026 (A2) |
| [07](07_entscheidungen.md), E41 | „Board seit E108: -N8R8“ ohne Hinweis auf E118 | Veraltet (E118) | Erledigt am 01.11.2026 |
| [07](07_entscheidungen.md), E49 | „ein Typ für alle sechs Plätze“, seit E103 sind es acht | Veraltet (E103) | Erledigt am 01.11.2026 |
| [07](07_entscheidungen.md), E90 | Breadboard noch mit Adafruit 2104. Der selbstgebaute Adapter (30.10.) steht nur in der Verbindungstabelle, ohne E-Nummer | Entscheidung ohne E-Nummer | Erledigt am 01.11.2026 (Nachtrag in E90) |
| [07](07_entscheidungen.md), E99 | „JST PH am Adafruit 4965“, laut Verbindungstabelle (Schritt 4) eine Stiftleiste | Widerspruch | Korrigiert am 01.11.2026 (Stiftleiste laut Adafruit), beim Auspacken bestätigen |
| [08](08_offene_fragen_und_ideen.md), „Konkretes S3-Modul“ | nennt -N8R8 als letzten Stand | Veraltet (E118) | Erledigt am 01.11.2026 (A4) |
| [12](12_bestand_dooa.md) | CO2 „noch nicht gekauft“, laut [10](10_aktorik.md) war der Stecker am 27.10. schon gemessen | Widerspruch | Erledigt am 01.11.2026 (A2): Set vorhanden, vom Nutzer nachgesehen. Auch in 10 und der Bestellliste |

### Zweiter Blick auf die Ausfallanalyse (31.10.2026)

Die Lücke aus Schritt 4 wurde auf Wunsch des Nutzers vorgezogen und nicht erst in der Breadboard-Phase geprüft. Ein Claude-Durchgang ohne Kenntnis der bisherigen Gespräche hat die [Ausfallanalyse](../../hardware/ausfallanalyse.md) (Stand 28.10.) gegen die [Verbindungstabelle](../../hardware/verbindungstabelle.md) (Stand 31.10.) geprüft. Grundlage waren die Checkliste aus Teil 1, Schritt 2 und 3, und zwar Baugruppe für Baugruppe, Prio 1–4 gründlich und Prio 5–6 kurz. Besonders geprüft wurden die bisher nur grob behandelten Klassen Störungen, Feuchte, Wärme im Gehäuse und der sichere Arbeitsbereich von Q1. Fundlisten in 15 und Begründungen in 07 wurden erst nach der eigenen Prüfung gelesen. Die Kernannahmen der wichtigsten Funde (E111: 3 s ohne Lebenszeichen, Gate-Beschaltung von Q1, Adafruit 904 als INA219) wurden danach gegen Tabelle und 07 nachgeprüft.

**Ergebnis:** Es gibt **keinen Fund der Klasse „hoch“**, also keinen Fehler, der Tiere oder Pflanzen gefährdet und den niemand bemerkt. Neu sind 18 Funde, davon 7 „mittel“. Für keinen davon werden neue Teile vorgeschlagen (E104), alles lässt sich mit Firmware-Regeln, Bauhinweisen oder Prüfpunkten lösen. Die Ausfallanalyse ist an vielen Stellen veraltet, vor allem durch E108–E115. Das meiste davon steht schon weiter oben in 15.

**Ein Werkzeug, das schon da ist:** U13 (INA219 am Nebler) misst neben dem Strom auch die Busspannung an VIN−, also `+12V_SW` hinter F4. Das gilt auch, wenn der Nebler aus ist. Ab Prio 3 hat die Firmware damit eine echte Spannungsmessung hinter dem Hauptschalter, nicht nur das Ja/Nein von GPB6. Dass der INA219 an VIN− misst, ist aus dem Gedächtnis und noch nicht am Datenblatt geprüft. Mehrere Vorschläge nutzen das (AA-01, AA-03, AA-07).

Schwere: **hoch** = Tiere oder Pflanzen gefährdet und niemand merkt es · **mittel** = Schaden oder Gefahr möglich, aber bemerkt oder erst mit einem zweiten Fehler · **niedrig** = harmlos oder redaktionell. Die Vorschläge sind noch nicht entschieden ([08](08_offene_fragen_und_ideen.md), „Review“). Die Messungen stehen in 08 unter „Früh am Prototyp testen“.

| Nr. | Bauteil | Fund | Fehlerklasse | Schwere | Vorschlag | Stand |
|---|---|---|---|---|---|---|
| AA-01 | F3–F6 (FA02, FA08, FG04) | Die AA nimmt an, dass eine kleine Zweigsicherung bei einem Kurzschluss auslöst und der Rest weiterläuft. Das Netzteil liefert aber nur ca. 16–20 A und geht dann in den *Hiccup* (abschalten, neu versuchen). Träge Sicherungen brauchen beim 4- bis 10-fachen Nennstrom ca. 10 ms bis 3 s (IEC 60127-2, aus dem Gedächtnis), C1 hilft kaum. Geht das Netzteil zuerst aus, sperrt E48 nach N Versuchen den Hauptschalter. Dann stehen wegen eines nassen CO2-Kabels auch Nebler, ATO und Heizer, bis jemand am Gerät freigibt (Urlaub: Pflanzen). Bisher nur für F2 (E48) und F4 (E115) betrachtet | Auslösen der Sicherungen, Datenblatt der Versorgung | mittel | Ungefährlicher Test am Netzteil allein (08). Danach entscheiden: F5/F6 flink (gleicher Halter) oder bewusst akzeptieren. Firmware: Busspannung von U13 zeigt eine durchgebrannte F4 direkt | offen, Test. AA-Zeilen FA02, FA08, FG04 ergänzt (A3), Vorschlag offen |
| AA-02 | Steuerkabel der D4184 (G03, G09, G16, G33, G37) | Am D4184 ist die Masse des Steuereingangs mit VIN− verbunden. Führt das Steuerkabel auch GND (üblich bei zweiadrigen Dupont-Kabeln), fließt ein Teil des Laststroms über Steuerader und Signalmasse, also gegen den Stern (E86). Löst sich VIN− oder der Strang A18, fließt **der ganze Laststrom** (Nebler 2,2 A, später Peltier 6,5 A) über die dünne Ader: Die Last läuft weiter, die Ader wird heiß, niemand merkt es. Die Tabelle legt nicht fest, ob die Steuerkabel ein- oder zweiadrig sind | Masse und Rückströme | mittel (Brandgefahr) | Bauhinweis in der Verbindungstabelle: Steuerkabel **einadrig** (nur TRIG), die GND-Klemme des Steuereingangs nicht mit der Signalmasse verbinden. Zeile „Leistungsmasse lose“ in der AA. Messen (08) | entschieden: E122 (einadrig), umgesetzt in der Verbindungstabelle. AA-Zeile FG33 (A3) |
| AA-03 | Q1 (FB07, FB09) | **Q1 kann dauerhaft halb leiten** (*linearer Betrieb*: Der Transistor wirkt wie ein Widerstand und wird heiß). Mögliche Ursachen: (a) Die Freigabe flackert, etwa durch einen verschlissenen ATtiny-Sockel (wird vor jedem Programmieren umgesteckt, E114). C4 mittelt dann das Gate, bei 5–10 % Ein-Anteil liegt Ugs bei ca. −2 bis −4 V, genau an der Schwelle. (b) PWM auf GPIO15 durch einen Firmware-Fehler. (c) Bestückungsfehler: BC547 verdreht, R2 falsch. (d) C3 kurz: Q1 regelt sich auf Uds ≈ Schwelle und lässt sich über GPIO15 nicht mehr abschalten. (e) R1 offen. Bei 2–5 A sind das 5–14 W, ohne Kühlkörper ist Q1 in Sekunden bis Minuten über 150 °C. MA3 merkt es nicht, GPB6 zeigt trotzdem „an“. FB09 („ok mit MA3“) stimmt seit E110 nicht mehr | Sicherer Arbeitsbereich, Wärme | mittel | Firmware ab Prio 3: Busspannung von U13 unter ca. 10,5 V bei eingeschaltetem Hauptschalter → GPIO15 aus, alle Lastschalter einzeln aus, Alarm „Hauptschalter defekt“. GPB3 flackert → GPIO15 aus. GPIO15 nur als einfacher Ausgang, nie PWM. Ugs und Uds von Q1, Q9, Q11 messen (08). FB09 neu bewerten | offen. AA-Zeilen FB09, FB19 (A3), Vorschlag offen |
| AA-04 | Q1, sicherer Arbeitsbereich (*SOA*) | Abschätzung, weil das Diagramm im Datenblatt nicht lesbar war: Normales Einschalten (wenige mJ), Wiedereinschalten mit laufenden Lasten nach E111 (einige 10 mJ), Ausschalten (ca. 0,2–0,3 J, Boost und Buck ziehen bei sinkender Spannung mehr Strom) und Einschalten in einen Kurzschluss (ca. 0,1–0,3 J pro Versuch) liegen vermutlich im sicheren Bereich | Sicherer Arbeitsbereich | niedrig (ungeprüft) | N der Kurzschluss-Schleife (E48) klein halten (2–3). Test: 20-mal die Freigabe unter Last wegnehmen, dann die Fahne fühlen (08). FB03 ergänzen | offen, ergänzt „Offene Prüfungen für die neu gewählten Teile“. AA-Zeile FB03 (A3), Vorschlag offen |
| AA-05 | Selbsttest MA3, Q3 (FB05, FB12, E101) | Schritte 1 und 2 des Selbsttests brauchen „Watchdog gibt nicht frei“. Nach einem Software-Neustart (Update über WLAN, schneller Absturz, Brownout) fehlen die Lebenszeichen aber kürzer als 3 s, die Freigabe bleibt an (E111). Dann laufen nur Schritte 3–5. „Q3 durchlegiert“ bliebe so womöglich monatelang unbemerkt. E101 („damit ist auch der Watchdog geprüft“) und FB05 stimmen so nicht | Unabhängigkeit der Schutzschichten | mittel (zweiter Fehler nötig) | Firmware: Schritte 1–2 nur, wenn GPB3 „gibt nicht frei“ zeigt, sonst Hinweis „Selbsttest unvollständig“. Im Bauteiltest die Lebenszeichen absichtlich ca. 3 s anhalten, nach jedem Update und z. B. monatlich in der Wartung. Zählt als Eingriff (E45) | offen. AA-Zeilen FB05, FB12 und MA3 (A3), Vorschlag offen |
| AA-06 | Q4 (FB17) | FB17 nennt den Test im Bauteiltest (MA3). Der prüft nur `+12V_SW`, nicht den Reset über Q4 | Richtigkeit | niedrig | Bauteiltest: Vermerk in NVS, Lebenszeichen länger als 30 s anhalten, nach dem Neustart nachsehen. AA korrigieren | AA korrigiert (FB17, A3), Vorschlag für den Test offen |
| AA-07 | Rückmeldeteiler R63/R64/C16 (GPB6), R65/R66/C17 (GPA6) | Keine Zeilen in der AA. GPA6 wird in beide Richtungen geprüft (ok). Ist R63 offen oder C16 kurz, liest GPB6 immer Low. Wird GPB6 zur Einschaltbedingung („Folgen für die Firmware“, E111), blieben Nebler und Pumpen wegen eines Widerstands dauerhaft aus | Offene Eingänge | niedrig | Firmware: GPB6 ist Diagnose, keine Einschaltbedingung. Widerspricht GPB6 der Busspannung von U13: Alarm „Rückmeldung defekt“, die Lasten laufen weiter. AA ergänzen | offen. AA-Zeilen FB20, FG34 (A3), Vorschlag offen |
| AA-08 | Lebenszeichen (B10, PB2) | Hängt die CPU, laufen DMA (HUB75) und LEDC (Piezo auf GPIO17, Pin neben GPIO16) weiter. *Übersprechen* auf dem Lochraster könnte Flanken erzeugen, die der ATtiny als Lebenszeichen zählt. GPIO15/16 sind außerdem die Pins des 32-kHz-Quarzes: Schaltet die Firmware den RTC-Takt auf „externer Quarz“, schwingen sie dauernd | Störungen, Unabhängigkeit der Schutzschichten | niedrig | ATtiny zählt nur Pulse mit plausibler Länge und plausiblem Abstand. RTC-Takt in der Firmware intern. GPIO16 → R12 nicht parallel zu Matrix- und Piezo-Leitungen führen. Beim Einfrier-Test Matrix und Piezo laufen lassen (08) | offen. AA-Zeile FB21 (A3), Vorschlag offen |
| AA-09 | ESP32 (FC02, FC05, E45, E74, E111) | **Der Watchdog zählt schnelle Absturz-Schleifen nicht.** Seit E111 greift er nach 3 s ohne Lebenszeichen. Ein Absturz mit sofortigem Neustart (*Panic*) oder ein *Brownout* (Reset durch Spannungseinbruch) ist schneller wieder da. Gerade die Schleife aus E45 und die Brownout-Schleife (E74) sieht der ATtiny also nicht. Zählen kann nur die Firmware, also das Teil, das abstürzt. FC02 und FC05 stimmen nicht mehr | Neustart-Schleifen, Unabhängigkeit der Schutzschichten | mittel | Firmware-Konfiguration: bei Panic **anhalten statt neu starten** (ESP-IDF, Name der Option noch zu prüfen). Dann übernimmt der ATtiny: Freigabe nach 3 s weg, Neustart nach 30 s, Zählung nach E45. Preis: Nach einem Absturz bleiben die Lasten bis zu 3 s an. Brownouts zählt die Firmware früh beim Start über den Reset-Grund. Test mit absichtlichem Panic (08) | offen. AA-Zeilen FC02, FC05 (A3), Vorschlag offen |
| AA-10 | Board-Nachbau (E118) | Keine Zeilen für die Eigenheiten des Nachbaus: Lötbrücke USB–5V geschlossen, anderer 3,3-V-Regler (womöglich AMS1117), Antenne auf „extern“ ohne Antenne, womöglich ein 32-kHz-Quarz an GPIO15/16 (AA-08). Die Prüfpunkte stehen in der Verbindungstabelle, Baugruppe C | Ersetzte Teile | niedrig | AA-Zeilen mit Verweis auf Baugruppe C. Temperatur des 3,3-V-Reglers nach 1 h WLAN im Gehäuse fühlen (08) | AA-Zeile FC11 (A3), Test offen |
| AA-11 | Zweiter I²C-Bus | Der Abschnitt „I²C-Bus“ der AA beschreibt noch einen Bus (vor E108). Bus 2 ist eine eigene gemeinsame Ursache: Ein Hänger (Kondensat am 40-cm-Kabel zum Lichtsensor, Übersprechen vom HUB75-Kabel) nimmt RTC, U13 und U14 gleichzeitig weg. Bemerkt wird das (E109), geschützt ist dann nur über F4. MA1 (Bus freimachen) gilt nur für Bus 1 | Unabhängigkeit der Schutzschichten, Störungen | niedrig | Firmware: Bus freimachen und Fehlerzähler auch für Bus 2. I²C-Kabel nicht im Bündel mit dem HUB75-Kabel, Adern verdrillt. I²C-Fehler unter Last zählen (08). AA-Abschnitt neu schreiben | offen. AA-Abschnitt „I²C-Busse“ neu, FC12 (A3), Vorschlag offen |
| AA-12 | W2, X4 (HUB75-Adapter) | Flachbandkabel ab oder Wackelkontakt: OE am Panel hängt offen, Zustand unbekannt. Für die Tiere ungefährlich, Licht im Schlafzimmer | Kabel ab | niedrig | Beim Display-Test stromlos abziehen, dann einschalten (08). AA-Zeile | offen, Test. AA-Zeile FD06 (A3), Test offen |
| AA-13 | Füllstand (R67/R68, X12/X13) | Fehlt nur die Versorgung des Sensors (47 Ω offen, VCC-Ader ab), ist unklar, was der Ausgang tut. Liest Sensor 2 dann „trocken“, fehlt der Überfüllschutz still. Der vorhandene Test zieht nur das Signalkabel ab | Versorgung fehlt | niedrig | Nur VCC abziehen und GPB0/GPB1 lesen (08). Interne Pull-ups an GPB0/GPB1 eingeschaltet lassen (Reserve zu R36/R37). AA-Zeile | offen, Test. AA-Zeile FF14 (A3), Test offen |
| AA-14 | U13, U14 (Adafruit 904) | Auf dem Modul liegen VIN+ und VIN− auch an der 6-poligen Stiftleiste, direkt neben SDA (Pinfolge aus dem Gedächtnis, am Teil prüfen). Wird die ganze Leiste eingelötet, liegen 12 V im Raster 2,54 mm neben dem I²C-Bus. Eine Lötbrücke oder ein versetzter Stecker bringt 12 V auf SDA: ESP32, RTC, Lichtsensor und U14 können sterben | Verwechselbare Stecker, Spannungspegel | mittel | Bauhinweis: VIN+ und VIN− der Stiftleiste nicht in die Platine führen (nicht einlöten oder abkneifen), Laststrom nur über die Schraubklemme. Vor dem ersten Einschalten Durchgang prüfen (08) | entschieden: E123 (Hinweis statt Weglassen, Nutzer), umgesetzt in der Verbindungstabelle. AA-Zeile FG32 (A3) |
| AA-15 | Wasser als Leiter | Die AA hat keine Zeile dafür, obwohl der Fehler still ist. Bekannt sind Regel und Messung vor dem Einbau (08). **Neu:** Bei ausgeschaltetem Nebler liegt `NEB_GND` auf ca. 12 V. Fließt Strom übers Wasser nach GND, läuft er durch U13. Eine Schwelle von wenigen mA für „Strom bei ausgeschalteter Last“ (E109) erkennt so einen Leckpfad am Mistflow, bei der Umwälzpumpe in der Wartung über U14 | Masse und Rückströme, Feuchte | mittel (Ergänzung) | AA-Zeile „Isolationsfehler im Wasser“. Firmware: Schwelle an U13 im Bereich weniger mA. Ruhestrom messen (08) | offen. AA-Abschnitt „Wasser als Leiter“ (A3), Vorschlag offen |
| AA-16 | Wärme im Gehäuse, Prio 1–4 | Bis Prio 6 gibt es keinen Lüfter. Im Rucksack sitzen CO2-Spule (ca. 5 W über die CO2-Zeit), Boost (ca. 3 W in Nebelsessions), U1, Q1, Shunt und ESP32, zusammen tagsüber grob 8–12 W. Ein Teil davon kann über die Rückwand ins Becken gehen und rückt im Sommer die Obergrenze von 27 °C (E105) näher | Wärme | niedrig | Gehäuseluft und Feuchte über einen CO2-Tag mit Nebel messen, Deckel zu (08). Über ca. 45 °C Lüftungsschlitze | offen, Test. AA-Abschnitt „Wärme und Feuchte“ (A3), Test offen |
| AA-17 | Feuchte auf der Hauptplatine | Hochohmige Eingänge (GPB2 Leck, GPB3, PB0/PB2 am ATtiny) sind empfindlich für *Kriechströme* über einen Feuchtefilm. Ein Film nach GND verdeckt ein echtes Leck, einer nach 3,3 V meldet eines. Benachbarte Klemmen mit 12 V Unterschied am D4184 können mit der Zeit überbrückt werden | Feuchte, Kondensat | niedrig | Firmware: Leck-Signal entprellen (z. B. 2–5 s stabil). Nach dem Breadboard Schutzlack erwägen (Material, nach E104) | offen. AA-Abschnitt „Wärme und Feuchte“ (A3), Vorschlag offen |
| AA-18 | redaktionell | Veraltet und noch nicht in 15: FC01 und MA1 Schritt 3 (Watchdog „nach ca. 1 s“, seit E111 3 s/30 s), FB01 „in jeder Wartung“ gegen MA3 „nur beim Start“, FA03 „im Datenblatt nachlesen“ (erledigt, A01), FF13 (seit E108 Bus 2), FG06/FG08/FG10 ohne U13/U14, Schlussliste und „Nächster Schritt“, FB03 und FA02 „vor allem Peltier-Zweig“ (AA-01). Ohne Zeile, aber harmlos oder schon erkannt: C2, C14, C4 offen, D4 offen, Q8, R40/R42, Piezo-Kabel kurz, X15/X16 vertauscht, Sockel und Buchsenleisten | Veraltet, Widerspruch | niedrig | Beim Umbau des Repos in die AA übernehmen (E107) | Erledigt am 01.11.2026 (A3), neue Zeilen FA12, FB22, FC13, FE05, FG35–FG38 |

**Schon bekannt und nicht doppelt gezählt:** veraltete AA-Zeilen zu Strommessung, Leck, zweitem Bus, MA3 und MA4 („Veraltete Stellen nach Schritt 3“, „Review von PR #20“), FD02 und FD04 (Schritt 4, „Folgen der Pin-8-Messung“), Merker im DS3232 („Veraltete Stellen nach E118 und E119“), CO2-Fehler schalten nachts den Hauptschalter ab (E102, E110, bewusst akzeptiert), F7/F8 (S4-02), Q1 ohne Kühlkörper (E112, S4-05), SOA nicht am Diagramm geprüft („Offene Prüfungen für die neu gewählten Teile“), Kurzschluss hinter U13 (E115, S4-12), Störungen auf Bus 2 (Schritt 3), Wasser als Leiter (Schritt 3, 08), Rückströme als Draht (S4-01, S4-10), Pegel des Leckagesensors (S4-09), D4184 an 3,3 V („Funde aus der Bestellung“), Anlaufstrom der Umwälzpumpe (S4-11), ATtiny nur stromlos umstecken (E114).

**Grenzen dieses Durchgangs:**
- **SOA von Q1:** nicht am Diagramm abgelesen. Gelesen wurde nur der Text einer älteren Händlerkopie des Datenblatts, die aktuelle Fassung bei Vishay war nicht abrufbar. AA-04 ist eine Abschätzung nach typischen TO-220-Werten. Bestätigt aus der Kopie: 60 V, ±20 V am Gate, 19,5 mΩ bei −10 V, Schwelle −1 bis −3 V, Sperrschicht höchstens 150 °C, höchstens 40 K/W zur Luft auf FR4 (die Tabelle rechnet mit 62 K/W, liegt also auf der sicheren Seite).
- **Datenblatt des Netzteils:** nicht abrufbar. AA-01 bleibt eine begründete Vermutung, bis der Test gemacht ist.
- **Aus dem Gedächtnis, ungeprüft:** Auslösezeiten träger Sicherungen, Pinfolge des Adafruit 904, Busspannung des INA219 an VIN−, Namen der ESP-IDF-Optionen.
- **Nur qualitativ:** Störungen, Feuchte und Wärme. Geometrie des Rucksacks und Kabelwege sind nicht bekannt.
- **Prio 5–6:** nur kurz angesehen, nichts Neues außer dem bekannten Punkt „Q1 vor Prio 6“.
- Keine Messung, keine Simulation. Die Firmware-Regeln sind Vorschläge und brauchen eine Entscheidung (07).

### Umbau, Teil A: Funde abarbeiten (ab 01.11.2026)

Der Umbau des Repos (E107) ist in zwei Teile geteilt (Nutzer, 01.11.2026). **Teil A** arbeitet die Funde aus 15 in den bestehenden Dateien ab, ohne die Struktur zu ändern. **Teil B** baut danach die Struktur um (aktueller Stand, Entscheidungen, Archiv), kürzt die Stand-Zeilen und räumt alte Branches auf ([08](08_offene_fragen_und_ideen.md), „Umbau des Repos“). Teil A läuft in vier PRs nacheinander. Wer einen Fund erledigt, trägt das in der Spalte „Stand“ oben ein. **Teil A ist mit A4 abgeschlossen.** Was dabei an neuen Aufgaben entstand, steht in [08](08_offene_fragen_und_ideen.md): die offenen Vorschläge aus dem zweiten Blick und danach das Nachziehen der Ausfallanalyse („Review“), die Frage zum „Notbetrieb“ bei flackerndem Strom („Firmware und Betrieb“) und neue Tests („Früh am Prototyp testen“). Noch nicht abgehakte Funde oben, die keinem PR zugeordnet waren, sind Messungen und Tests (stehen in 08) oder gehören zu Teil B.

| PR | Inhalt | Stand |
|---|---|---|
| A1 | Entscheidungen in [07](07_entscheidungen.md): neu E124 (Wartung und Alarme), E65 (Nebler im Bauteiltest), Nachträge in E8, E41, E49, E77, E89, E90, E99. Frage „Bauteiltest und Alarme“ in [08](08_offene_fragen_und_ideen.md) abgehakt | umgesetzt am 01.11.2026 (PR #33) |
| A2 | Hardware-Konzept auf den Stand E108–E123: [02](02_hardware.md), [09](09_sensorik.md), [10](10_aktorik.md), [12](12_bestand_dooa.md), [13](13_led_matrix.md), [14](14_watchdog_hauptschalter.md), [17](17_encoder.md), dazu das CO2-Set in der [Bestellliste](../../hardware/bestellliste.md) | umgesetzt am 01.11.2026 (PR #34) |
| A3 | [Ausfallanalyse](../../hardware/ausfallanalyse.md), dazu E94 in der Verbindungstabelle und das Beispiel im [Aufbauplan](../../hardware/aufbauplan/README.md) | umgesetzt am 01.11.2026 (PR #35) |
| A4 | Betrieb, Bedienung, Einstieg: [03](03_firmware_und_betrieb.md), [04](04_bedienung_und_alarme.md), [05](05_apple_home.md), [06](06_plattform.md), [01](01_architektur.md), [00](00_README.md), README, [18](18_projektplan.md), [08](08_offene_fragen_und_ideen.md), CLAUDE.md. Neue Aufgaben aus Teil A in 08 eingetragen | umgesetzt am 01.11.2026 (PR #36) |

**Nicht in Teil A:** die offenen Firmware-Vorschläge aus dem zweiten Blick (AA-01, AA-03, AA-05, AA-07 bis AA-09, AA-11, AA-13, AA-15, AA-17). Das sind Entscheidungen, keine Korrekturen an der Doku, sie bekommen einen eigenen Durchgang vor dem ersten Code ([08](08_offene_fragen_und_ideen.md), „Review“). Ebenso die Messungen und Tests in 08, die Glossar-Frage zu 00 und die Datenblätter (Teil B).

**Neu beim Abarbeiten aufgefallen** (gleich mit erledigt):

| Datei | Fund | Art | Stand |
|---|---|---|---|
| [07](07_entscheidungen.md), E89 | Begründung: „Werden nach dem Matrix-Test zwei Adressleitungen frei, sind es GPIO47 und GPIO48“. Seit E108 tragen beide Adressleitungen | Veraltet (E108) | Erledigt am 01.11.2026 (A1) |
| [02](02_hardware.md), [04](04_bedienung_und_alarme.md) | „Pins für 1–2 Tasten bleiben am MCP23017 reserviert“. Seit E108 tragen sie die Pumpenschalter, Tasten bräuchten einen zweiten MCP23017 | Veraltet (E108) | 02 erledigt am 01.11.2026 (A2), 04 am 01.11.2026 (A4) |
| [02](02_hardware.md), [14](14_watchdog_hauptschalter.md) | Peltier in Grundsätzen, Komponenten und Schaubildern nur mit H-Brücke. In Stufe 3 schaltet ein D4184 (E97) | Ersetzte Teile | Erledigt am 01.11.2026 (A2) |
| [02](02_hardware.md), [14](14_watchdog_hauptschalter.md) | Die Strommesser U13 und U14 fehlten in Komponenten und Schaubildern | Veraltet (E109) | Erledigt am 01.11.2026 (A2) |
| [02](02_hardware.md) | Pegelwandler „14 für die Matrix, 2 frei“, seit E108 sind es 12 | Veraltet (E108) | Erledigt am 01.11.2026 (A2) |
| [02](02_hardware.md) | D4184-Module „schalten bei 3,3-V-GPIO durch“. Laut „Funde aus der Bestellung“ ist das im ungünstigsten Fall knapp, Test unter Last in 08 | Typwerte statt ungünstigstem Fall | Erledigt am 01.11.2026 (A2) |
| [02](02_hardware.md) | Watchdog-Zeile „frei wählbare Schonfrist“, Gehäuse „Hauptschalter wird nur lauwarm (E77)“ | Veraltet (E111, E112) | Erledigt am 01.11.2026 (A2) |
| [10](10_aktorik.md) | Dünger-Pumpe „jede mit eigenem D4184“, seit E96 ein P-MOSFET. CO2: Stand „noch nicht angekommen“, die Rückmeldung (E102) fehlte | Veraltet (E96, E102) | Erledigt am 01.11.2026 (A2) |
| [13](13_led_matrix.md) | „Sicherer Zustand bei Absturz“ ohne den späten Neustart (E111) und ohne den Ausfall des 3,3-V-Reglers (E116) | Veraltet (E111, E116) | Erledigt am 01.11.2026 (A2) |
| [14](14_watchdog_hauptschalter.md) | Kühlung und Kurzschlussschutz mit den Werten des IPP120P04P4L-03. Der sichere Arbeitsbereich des neuen Typs ist nur abgeschätzt (AA-04) | Ersetzte Teile | Erledigt am 01.11.2026 (A2), mit Hinweis auf AA-04 |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), MA3 | Begründung „Nur beim Start“: Der Watchdog starte den ESP32 neu, sobald die Lebenszeichen ausbleiben. Seit E111 erst nach ca. 30 s, jeder Ausfall zählt aber für die Sperre. Außerdem läuft der Test „von Hand im Bauteiltest“ über einen Software-Neustart, genau dabei fehlen die Schritte 1 und 2 (AA-05) | Veraltet (E111), Widerspruch | Begründung korrigiert am 01.11.2026 (A3), AA-05 bleibt offen |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), „Ergebnis auf einen Blick“ | Nebler steht, Überlast am Nebler und Strom über die Steuerader fehlten als gefundene Lücken (E109, E115, E122) | Veraltet | Erledigt am 01.11.2026 (A3), MA13–MA16 neu |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), „D4184-Module (E94)“ | „Jedes Modul bekommt einen eigenen Pull-down“, M3 hat laut G16 keinen (Pull-up, E95) | Widerspruch | Erledigt am 01.11.2026 (A3): „jedes Modul außer M3“ |
| [03](03_firmware_und_betrieb.md) | ⚠️-Kasten zur Rolle der Füllstandssensoren, die Frage steht vollständig in 08 | Doppelt, offene Frage außerhalb von 08 | Erledigt am 01.11.2026 (A4), nur noch Verweis |
| [03](03_firmware_und_betrieb.md), Diagnosen | „Rückmeldung passt nicht → Hauptschalter aus“. Seit E110 läuft der Betrieb nach einem fehlgeschlagenen Selbsttest weiter, beim CO2 geht der Hauptschalter in der CO2-Zeit erst zu deren Ende aus | Veraltet (E110) | Erledigt am 01.11.2026 (A4) |
| [03](03_firmware_und_betrieb.md) | Watchdog-Abschnitt und Ausfallszenario „Firmware hängt“ ohne die Zeiten aus E111. Strommessung fehlte bei den Diagnosen (E109, E115). Restrisiken E102 (CO2-Rückmeldung nachts) und E116 fehlten | Veraltet | Erledigt am 01.11.2026 (A4) |
| [03](03_firmware_und_betrieb.md), Ausfallszenarien | „Flackernder Strom → Notbetrieb“. Einen Notbetrieb beschreibt das Konzept nirgends, beim toten I²C-Bus ist er verworfen (V68) | Unklar | Frage in [08](08_offene_fragen_und_ideen.md), „Firmware und Betrieb“. In 03 als offen markiert |
| [04](04_bedienung_und_alarme.md) | „Zu prüfen: Was zeigt die Matrix, wenn die Firmware hängt?“ stand in 04 statt in 08 | Offene Frage außerhalb von 08 | Erledigt am 01.11.2026 (A4): als Test in 08, in 04 ein Verweis |
| [04](04_bedienung_und_alarme.md) | Piezo „Scheibe ca. 20 mm“, der PUI hat 24 mm (E121) | Veraltet (E121) | Erledigt am 01.11.2026 (A4) |
| [08](08_offene_fragen_und_ideen.md) | „Werte für den Watchdog“ nannte noch eine Schonfrist nach dem Start (E111). In der Liste der Vorschläge aus dem zweiten Blick fehlten AA-04 und AA-06. Der Test des Hauptschalters nannte zuerst den IPP120P04P4L-03 | Veraltet, Lücke | Erledigt am 01.11.2026 (A4) |
| [00](00_README.md), [18](18_projektplan.md), CLAUDE.md | „Als Nächstes: Weg zur Bestellung“ bzw. Umbau ohne Teil A und B. In 18 fehlte der Schritt „Vorschläge aus dem zweiten Blick entscheiden“ | Veraltet | Erledigt am 01.11.2026 (A4), in 18 als Schritt 7 |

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
| [00](00_README.md), alle | **Umzug ins Git-Repo:** Das README wird zur Einleitung von `docs/konzept/`. Im Hauptordner braucht es ein eigenes kurzes Repo-README und eine `CLAUDE.md` (Projektkontext für Claude Code). Dateilinks prüfen, wenn sich Pfade ändern. Danach gilt das Repo als einziger Ort der Doku (Regel 1), die Kopien im claude.ai-Projekt werden entfernt oder nur noch aus dem Repo gespiegelt. **Erledigt** (geprüft am 01.11.2026, A4): Repo-README und `CLAUDE.md` gibt es, das claude.ai-Projekt hat keine eigenen Dokumente mehr und spiegelt das Repo | Umzug |
| [05](05_apple_home.md) | Der Matter-Pairing-Code soll „im Doku-Repo“ stehen. Gilt nur, solange das Repo privat ist. Pairing-Code und Zugangsdaten fürs Backend besser in einer `.env`-Datei, die per `.gitignore` nicht ins Repo kommt. **Erledigt am 01.11.2026 (A4)** | Sicherheit |
| [06](06_plattform.md), [08](08_offene_fragen_und_ideen.md) | Die Backend-Wahl steht in 06 als „Noch offen“. Prüfen, ob sie auch in 08 steht (Regel 2). **Erledigt am 01.11.2026 (A4):** steht in 08, 06 verweist dorthin | Offene Frage außerhalb von 08 |
| [01](01_architektur.md) | Kein Stand-Datum (Regel 6). **Erledigt am 01.11.2026 (A4)** | Fehlt |
| [00](00_README.md) | Das Glossar „Begriffe“ erklärt die Begriffe am Ende statt beim ersten Auftreten (Regel 7). Klären, ob ein Glossar für die Übersicht als Ausnahme gelten soll oder ob Regel 7 ein Glossar ausdrücklich erlaubt. Für Teil B des Umbaus vorgemerkt | Regel |
