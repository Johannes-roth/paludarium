# 15 · Review

*Angelegt am 22. Oktober 2026. Die Checklisten wachsen mit: Jedes Mal, wenn eine neue Art von Fehler auffällt, kommt sie hier dazu. Stand: 28. Oktober 2026 (Verweis auf V68 beim toten I²C-Bus. Davor: E104 ergänzt: Pflanzen zählen wie die Tiere, Nebler-Ausfälle neu bewerten. Davor: Weg zur Bestellung, E107: Schritt 3 zuerst für Prio 1 und 2, neuer Prüfpunkt „Ersetzte Teile“, Doku-Review in den Umbau des Repos verlegt, drei Funde zu veralteten Stellen. Davor: Obergrenze präzisiert und klemmendes Peltier, E105, E106. Davor: Schritt 2 erledigt: [Ausfallanalyse](../../hardware/ausfallanalyse.md), Funde daraus unten. Davor Schritt 1: [Verbindungstabelle](../../hardware/verbindungstabelle.md), Funde daraus unten, Funde zu Strom und Absicherung in 02, 03, 10 und 14 erledigt). Vorher 26.10.: README-Review, Funde zu 00 erledigt, Umzug ins Git-Repo vorgemerkt.*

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
| [02](02_hardware.md), [08](08_offene_fragen_und_ideen.md) | Die Frage zur Rolle der ATO-Sensoren steht als ⚠️-Hinweis in 02 und noch einmal in 08 | Doppelt, offene Frage außerhalb von 08 |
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
| [03](03_firmware_und_betrieb.md), [04](04_bedienung_und_alarme.md) | Laut 03 (Modi) stoppt die Wartung „Alarme“, also alle. Laut 04 (Quittieren) unterdrückt sie „die passenden Alarme“. Wichtig für die Frage, ob ein Leck-Alarm während Wartung und Bauteiltest durchkommt ([08](08_offene_fragen_und_ideen.md)) | Widerspruch |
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
| [12](12_bestand_dooa.md) | Steht die Umwälzpumpe (Motor, Kabel, Sicherung), merkt es niemand | Sicherer Zustand pro Last | Offen, Idee Stromsensor ([08](08_offene_fragen_und_ideen.md)) |
| [04](04_bedienung_und_alarme.md), E65 | Der Bauteiltest zeigt beim Nebler die „Luftfeuchte“ an. Einen Feuchtesensor gibt es im Gerät nicht | Widerspruch | Offen, Doku-Review |

### Neu zu bewerten nach der Ergänzung von E104 (28.10.2026)

Die Ausfallanalyse hat einen stehenden Nebler als harmlos bewertet. Seit E104 zählen die Pflanzen wie die Tiere. Diese Zeilen in Schritt 3 neu bewerten, mit der Regel „so einfach wie möglich“:

| Datei | Fund | Klasse | Stand |
|---|---|---|---|
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), FA08 | Sicherung des Nebler-Zweigs löst aus: „Nebler: niemand“ merkt es, bewertet als harmlos | Sicherer Zustand pro Last | Offen, Schritt 3 |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), MA1 | I²C-Bus bleibt tot: Hauptschalter bleibt aus, damit auch der Nebler, bis jemand nachsieht (z. B. Urlaub). **Früher schon einmal überlegt:** Ein Notbetrieb wurde mit V68 verworfen, die Begründung („übersteht der Besatz einige Tage“) bedachte nur die Tiere. Zweiter Bus: E100. Beides mit neuem Maßstab neu abwägen | Sicherer Zustand pro Last | Offen, Schritt 3 |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), FF09 | Leckagesensor meldet nass ohne Leck: Nebler steht, akzeptiert (E79) | Sicherer Zustand pro Last | Offen, Schritt 3 |
| alle | Weitere Fälle, in denen der Nebler steht, ohne dass jemand es merkt (Wandler, Nebler selbst, Kabel) | Sicherer Zustand pro Last | Offen, Schritt 3 |

**Maßstab (Schätzung des Nutzers, 28.10.2026):** Die Pflanzen halten ohne Nebel etwa **einen halben bis einen ganzen Tag** durch. Ein stehender Nebler muss also innerhalb weniger Stunden bemerkt werden und jemanden erreichen, auch nachts und im Urlaub. Ein Fall, der „bis jemand nachsieht“ wartet, reicht nicht.

### Veraltete Stellen nach ersetzten Teilen (28.10.2026)

Bei einer Stichprobe zur Frage „A wurde wegen B gewählt, B ist inzwischen C“ aufgefallen. Alle nur Doku, kein technischer Konflikt. Daraus entstand der Prüfpunkt „Ersetzte Teile“ in Schritt 3.

| Datei | Fund | Art | Stand |
|---|---|---|---|
| [03](03_firmware_und_betrieb.md) | „Sommer: Kühlen“ beschreibt das Kühlen über die H-Brücke. In Stufe 3 schaltet ein D4184 das Peltier, die H-Brücke kommt erst in Stufe 4 (E97) | Veraltet | Offen, Doku-Review beim Umbau |
| [07](07_entscheidungen.md), E8 | Nennt die RTC DS3231 ohne Hinweis auf E84 (DFR0821 mit DS3232). Harmlos, der Chip ist kompatibel | Veraltet | Offen, Doku-Review beim Umbau |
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

### Folgen der Pin-8-Messung (28.10.2026)

HUB75-Pin 8 ist GND (E90). Dabei aufgefallen, noch nicht bearbeitet, damit der Umbau-PR sie mitnimmt.

| Datei | Fund | Art | Stand |
|---|---|---|---|
| [02](02_hardware.md), Abschnitt „Reserve“ | „Gerechnet ist mit allen fünf Adressleitungen“. E (GPIO47) ist jetzt sicher frei, offen sind nur A–D, also GPIO48 | Veraltet | Offen, Doku-Review beim Umbau |
| [13](13_led_matrix.md), „Ressourcen am S3“ | Nennt „5 Adresse“. E entfällt, und der RT5960 braucht nach Datenblatt vermutlich nur drei Leitungen | Veraltet | Offen, Doku-Review beim Umbau |
| [Ausfallanalyse](../../hardware/ausfallanalyse.md), FD04 | Maßnahme „JP1 erst nach Messung“. Die Messung ist erfolgt, JP1 bleibt offen | Veraltet | Offen, Doku-Review beim Umbau |
| [Verbindungstabelle](../../hardware/verbindungstabelle.md), D11 | GPIO47 hängt weiter an U7 A5, dessen Ausgang B5 auf den offenen JP1 führt. Wird GPIO47 als Reserve genutzt (zweiter I²C-Bus, E100), liegt U7 A5 an dieser Leitung. Vermutlich harmlos, solange JP1 offen bleibt | Zu prüfen | Offen, beim Umbau auf Reserve klären, ob D11 entfällt |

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
