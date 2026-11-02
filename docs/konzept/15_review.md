# 15 · Review

*Angelegt am 22. Oktober 2026. Die Checklisten wachsen mit: Jedes Mal, wenn eine neue Art von Fehler auffällt, kommt sie dazu. Stand: 2. November 2026, Änderungen ab Umbau B1 im [Änderungsprotokoll](../../log.md). Davor 1. November 2026 (Umbau, Teil A abgeschlossen mit PR A4: Betrieb, Bedienung und Einstieg, neue Aufgaben in 08. Davor am selben Tag: PR A3: Ausfallanalyse auf den Stand E108–E123, Funde AA-01 bis AA-18 eingetragen. Davor am selben Tag: PR A2: Hardware-Konzept auf den Stand E108–E123 gebracht, Funde abgehakt. Davor am selben Tag: neu: Umbau, Teil A, PR A1 erledigt: E124, E65 und Nachträge in 07. Davor am selben Tag: AA-02 und AA-14 entschieden, E122, E123). Davor 31. Oktober 2026 (neu: Zweiter Blick auf die Ausfallanalyse, davor zwei Funde zum Prüfwerkzeug im Schlusscheck erledigt und neu: Schlusscheck der Bestellliste). Davor 30. Oktober 2026 (drei Funde zu den D4184-Modulen unter „Funde aus der Bestellung“, davor am selben Tag: Funde aus der Bestellung angelegt). Davor 29. Oktober 2026 (Schritt 4 erledigt, mit Lücken: Ausfallanalyse in der Breadboard-Phase. Review von PR #23, Abschnitt unten: Bedienhinweis zu E116, Anschlag bei E115, ATtiny stromlos umstecken (E114), Frage zu U13 in 08 abgehakt, V78. Davor: Schritt 4, zweiter Blick von außen: alle Baugruppen und die Bestellliste geprüft, Funde S4-01 bis S4-14, Rückfragen offen. Davor am selben Tag: Review von PR #20, Abschnitt unten: Board N8R8, CO2-Prüfung immer, Wartezeit des Watchdogs, Alarme erklären sich selbst, Wasser als Leiter, E102, E108, E110, E111, E113, V72. Davor 28.10.: Schritt 3 erledigt, für die ganze Verbindungstabelle: Funde unten, Entscheidungen E108–E112, Fälle aus E104 neu bewertet, veraltete Stellen für den Umbau notiert. Neu: wann Schritte wiederholt werden. Davor: Verweis auf V68 beim toten I²C-Bus. Davor: E104 ergänzt: Pflanzen zählen wie die Tiere, Nebler-Ausfälle neu bewerten. Davor: Weg zur Bestellung, E107: Schritt 3 zuerst für Prio 1 und 2, neuer Prüfpunkt „Ersetzte Teile“, Doku-Review in den Umbau des Repos verlegt, drei Funde zu veralteten Stellen. Davor: Obergrenze präzisiert und klemmendes Peltier, E105, E106. Davor: Schritt 2 erledigt: [Ausfallanalyse](../../hardware/ausfallanalyse.md), Funde daraus unten. Davor Schritt 1: [Verbindungstabelle](../../hardware/verbindungstabelle.md), Funde daraus unten, Funde zu Strom und Absicherung in 02, 03, 10 und 14 erledigt). Vorher 26.10.: README-Review, Funde zu 00 erledigt, Umzug ins Git-Repo vorgemerkt.*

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

**Erledigt am 28.10.2026, für die ganze Tabelle, mit Lücken** (alle Prio, Wunsch des Nutzers, Lücken in „[Grenzen dieses Durchgangs](../archiv/15_review_protokoll.md#grenzen-dieses-durchgangs-ehrliche-einordnung-28102026)“): Funde im Archiv in „[Funde aus Schritt 3](../archiv/15_review_protokoll.md#funde-aus-schritt-3-28102026)“, Entscheidungen E108–E112 in [07](07_entscheidungen.md). Die Kästchen bleiben leer, die Liste gilt für jeden weiteren Durchgang.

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

**Erledigt am 29.10.2026, mit Lücken:** Stand, Funde und Grenzen im Archiv in „[Schritt 4 · Zweiter Blick von außen (29.10.2026)](../archiv/15_review_protokoll.md#schritt-4--zweiter-blick-von-außen-29102026)“, Nachbesserungen in „[Review von PR #23](../archiv/15_review_protokoll.md#review-von-pr-23-29102026)“. Die Ausfallanalyse wurde dabei nicht systematisch geprüft. **Nachgeholt am 31.10.2026**, vor dem Breadboard: „[Zweiter Blick auf die Ausfallanalyse (31.10.2026)](../archiv/15_review_protokoll.md#zweiter-blick-auf-die-ausfallanalyse-31102026)“ im Archiv.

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

Die Checkliste für den Doku-Review steht in [00_README.md](00_README.md), „Regeln für die Doku“, direkt neben den Regeln, die sie prüft (E127).

---

## Protokolle und Funde

Die Funde und Protokolle der Reviews vom 22.10. bis 01.11.2026 stehen im [Archiv](../archiv/15_review_protokoll.md): Technik-Review Schritt 1 bis 4 mit den Grenzen jedes Durchgangs, die Reviews von PR #20 und #23, Bestellung und Schlusscheck, der zweite Blick auf die Ausfallanalyse (AA-01 bis AA-18), Umbau Teil A und der README-Review. Was daraus noch offen ist, steht in [08](08_offene_fragen_und_ideen.md), „Review“, neue Funde ebenfalls dort (Regel 8 in [00](00_README.md)).
