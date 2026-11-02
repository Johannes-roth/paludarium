# 14 · Watchdog und Hauptschalter

*Stand: 1. November 2026. Umbau, Teil A ([15](../archiv/15_review_protokoll.md)): SUP53P06-20-E3 statt IPP120P04P4L-03 (E112), Watchdog mit 3 s bis zum Wegfall der Freigabe und Neustart erst nach ca. 30 s, Lebenszeichen setzt nie aus (E111), Flashen über USB ohne ATtiny (E114), Strommesser im Schaubild (E109), Peltier in Stufe 3 über D4184 (E97). Davor 28.10.: Abschaltgründe um Obergrenze und klemmendes Peltier ergänzt (E105, E106). Davor: Rückmeldung des Hauptschalters und Selbsttest (E101, nach dem Review nur beim Start), I²C-Fehler als Abschaltgrund präzisiert ([Ausfallanalyse](../../hardware/ausfallanalyse.md)). Davor am selben Tag: Werte der Schaltung und sanftes Einschalten (E87), Pinbelegung des ATtiny (E88), Dosierpumpen jetzt high-side (E96); Werte und Leitungen in der [Verbindungstabelle](../../hardware/verbindungstabelle.md), Baugruppe B. Vorher 27.10.: BC547 statt 2N7000 (E82). Programmer Arduino Uno (E85). Hauptschalter jetzt Infineon IPP120P04P4L-03 ohne Kühlkörper (E77). Versorgung des Watchdogs und Verbindungen zum ESP32 ergänzt (E74, E75). Vorher 22.10.2026: Ergebnis des Gesprächs vom 22.10.2026. Entscheidungen: E43–E46, E48 und E49 in [07](07_entscheidungen.md).*

## Wozu

Die Firmware kann hängen, abstürzen oder fehlerhaft sein, und ein MOSFET kann durchlegieren (dauerhaft leiten). Für beide Fälle gibt es eine Barriere außerhalb der Firmware (Leitprinzip 3):

- Der **Hauptschalter** sitzt vor allen kritischen Lasten. Öffnet er, ist alles Gefährliche auf einmal stromlos.
- Der **Watchdog** ist eine Totmannschaltung. Bleibt das Lebenszeichen des ESP32 aus, öffnet er den Hauptschalter und startet den ESP32 neu.

## Aufbau

```
     ESP32 ──── Lebenszeichen (Puls) ──────────────────────►┐
     ESP32 ◄─── Reset (EN), über BC547 ─────────────────────┤
  MCP23017 ──── Sperre aufheben (festes Muster) ───────────►├── Watchdog ATtiny85
  MCP23017 ◄─── Rückmeldung: gibt der Watchdog frei? ───────┤   (eigener 3,3-V-Regler)
     │                                                      │
     │ Freigabe (GPIO des ESP32)                   Freigabe │
     ▼                                                      ▼
[BC547 Nr. 1] ──────────── in Reihe ──────────── [BC547 Nr. 2]
                                       │ ziehen das Gate nach unten = EIN
                                       ▼
12-V-Schiene (20 A) ──► Hauptschalter SUP53P06-20-E3 (P-Kanal, high-side, Pull-up am Gate = AUS)
                                       │
                                       ├─► F2 10 A → D4184 (Stufe 3) bzw. H-Brücke BTS7960 (ab Stufe 4) → Peltier
                                       ├─► F6 2 A  → D4184 → CO2-Ventil
                                       ├─► F5 3 A  → Pumpen-Buck → P-MOSFET → ATO / Dünger
                                       ├─► F3 5 A  → D4184 → Heizer
                                       └─► F4 4 A  → U13 (Strommessung) → D4184 → Boost 24 V → Nebler

NICHT hinter dem Hauptschalter: F1 3 A → 5-V-Buck → ESP32, Watchdog, Sensorik, Matrix (immer an),
                                               Umwälzpumpe über F7, U14 (Strommessung) und D4184 (Grundzustand an, in der Wartung aus, E58)
```

Jede kritische Last hat damit **zwei Schalter in Reihe**: den gemeinsamen Hauptschalter und ihren eigenen (ein D4184, bei den Dosierpumpen ein P-MOSFET, E96). Sie läuft nur, wenn beide eingeschaltet sind. Ein durchlegierter Schalter lässt sich so trotzdem abschalten.

Die Zweigsicherungen F2–F6 sitzen **hinter** dem Hauptschalter, F1 davor (E48). Eine Hauptsicherung gibt es nicht (E49). Werte, Bauform und Begründung: Abschnitt „Absicherung“ in [02](02_hardware.md).

## Hauptschalter: P-Kanal-MOSFET auf der Plus-Seite

### Warum high-side

Ein Schalter kann auf der Plus-Seite vor der Last sitzen (**high-side**) oder auf der Masse-Seite nach der Last (**low-side**). Die D4184 der einzelnen Lasten sind low-side, das bleibt so. Ausnahme sind die Dosierpumpen: Aus demselben Grund wie unten haben sie eigene High-side-Schalter (E96).

Für den Hauptschalter geht low-side nicht: Er würde die Masse von H-Brücke, Pumpen-Buck und Pumpen abtrennen. Diese Teile haben Signalleitungen zum ESP32 (Steuerleitungen der H-Brücke, Servo-Signal der DFR0523). Der Strom würde sich dann einen Rückweg über diese Signalleitungen suchen, und das ausgerechnet im Notfall. High-side trennt das Plus, die gemeinsame Masse bleibt erhalten („Alle Massen sind verbunden“, [02](02_hardware.md)).

### Bauteile

| Teil | Auswahl | Hinweise |
|---|---|---|
| Schalter | **Vishay SUP53P06-20-E3** (P-Kanal-MOSFET, TO-220, bedrahtet, 60 V, max. 19,5 mΩ bei −10 V und 25 mΩ bei −4,5 V am Gate, Gate ±20 V, Sperrschicht höchstens 150 °C) (E112). Vorher Infineon IPP120P04P4L-03 (E77), der ist abgekündigt | Lieferbar. Beinchen im 2,54-mm-Raster: 1 Gate, 2 Drain (Fahne), 3 Source, am Teil bestätigen. Am Gate liegen im eingeschalteten Zustand ca. −10 V, bei der Überspannungsgrenze des Netzteils bis ca. −13 V, erlaubt sind ±20 V |
| Kühlung | **Kein Kühlkörper bis Prio 4** (E112) | Bis ca. 5 A ca. 0,7 W Verlust, ca. 40 K über der Luft im Gehäuse. Ab Prio 6 (Heizer, Peltier, bis ca. 11 A) wären es über 3 W, das geht nur mit Kühlkörper oder einem anderen Typ: vor Prio 6 neu entscheiden ([08](08_offene_fragen_und_ideen.md)). Die frühere Rechnung (ca. 0,35–0,5 W bei 10 A) galt für den IPP120P04P4L-03. Die Metallfahne mit dem Loch gehört zum Gehäuse des Bauteils und liegt am geschalteten 12-V-Ausgang: Sie darf nichts Leitendes berühren |
| Fail-safe | Pull-up-Widerstand vom Gate nach Source (+12 V), 10 kΩ (E87) | Ohne aktives Signal ist der Schalter **aus** |
| UND-Verknüpfung | **2× BC547** (NPN-Bipolartransistor, TO-92) in Reihe zwischen Gate und Masse, über 2,2 kΩ am Gate, je mit Basiswiderstand 10 kΩ und Pull-down an der Basis 100 kΩ (E82, E87) | Einer vom ESP32 gesteuert, einer vom Watchdog. Nur wenn beide leiten, wird das Gate nach unten gezogen und der Schalter ist **ein**. Mit dem Teiler aus 10 kΩ und 2,2 kΩ liegen dann ca. −9,8 V zwischen Gate und Source, dort gilt etwa der Datenblattwert bei −10 V (19,5 mΩ). Ein Bipolartransistor schaltet über einen kleinen Strom in die Basis und leitet schon ab ca. 0,7 V, an 3,3 V also sicher. Der 2N7000 war dafür zu knapp (V61) |
| Sanftes Einschalten | 220 nF zwischen Gate und Drain, 3,3 µF zwischen Gate und Source (E87) | Siehe unten |

**Kurzschlussschutz:** Den übernehmen die Sicherungen. Das Stück zwischen Eingangsbuchse und Zweigsicherungen, also auch der Hauptschalter selbst, hat keine eigene Sicherung (E49). Es ist durch die Strombegrenzung des Netzteils geschützt (Hiccup-Modus, höchstens ca. 16–20 A) und wird deshalb für **20 A** ausgelegt. Im Hiccup-Modus des Netzteils fließt der Strom ohnehin nur stoßweise. Ob der SUP53P06-20-E3 dabei und beim Einschalten in einen Kurzschluss im sicheren Arbeitsbereich bleibt, ist nur abgeschätzt, nicht am Diagramm im Datenblatt geprüft (AA-04 in [15](../archiv/15_review_protokoll.md), Test in [08](08_offene_fragen_und_ideen.md)). Auch die Anschlüsse des Hauptschalters entsprechend ausführen: verlötet oder Schraubklemme, keine Stiftleiste ([02](02_hardware.md)).

**Strom:** Bis Prio 4 höchstens ca. 5 A. Ab Prio 6 im Sommer üblich ca. 7–9 A (Peltier und Heizer laufen nie gleichzeitig), im ungünstigsten Fall ca. 11,2 A (Strombedarf in [02](02_hardware.md)). **Nicht über Buchsenleisten führen** (die sind meist nur für 3 A ausgelegt), sondern verlöten oder Schraubklemmen verwenden.

### Sanftes Einschalten

Hinter dem Hauptschalter hängen die Eingangskondensatoren von H-Brücke, Pumpen-Buck und Boost. Schaltet der Hauptschalter schlagartig ein, laden sie sich mit einem kräftigen Stromstoß auf. Das Netzteil könnte das für einen Kurzschluss halten und kurz abschalten, dann startet das ganze Gerät neu. Deshalb wird die Einschaltflanke verlangsamt (E87):

- **Kondensator zwischen Gate und Drain (220 nF).** Das eigentliche Umschalten passiert, während das Gate auf einer festen Spannung verharrt (Miller-Plateau), und dauert ohne Hilfe nur Mikrosekunden. Ein Kondensator nur zwischen Gate und Source würde daran nichts ändern. Der Kondensator zum Drain bremst genau diesen Schritt: Die Ausgangsspannung steigt mit ca. 16 V pro ms, die Kondensatoren dahinter laden sich in knapp 1 ms.
- **Kondensator zwischen Gate und Source (3,3 µF).** Wird das laufende Netzteil eingesteckt, springt die Source auf 12 V. Ohne diesen Kondensator würde der erste das Gate festhalten, und der Hauptschalter würde einige Millisekunden leiten. Mit ihm bleiben weniger als 1 V zwischen Gate und Source, der Schalter bleibt aus.
- **Folgen:** Einschalten ca. 3 ms nach der Freigabe, Ausschalten ca. 45 ms nach dem Wegnehmen der Freigabe. Beides ist für den Zweck egal. Beim Ausschalten ist der MOSFET ca. 8 ms im Übergang, die Wärme dabei ist gering.
- **Puffer-Elko (1000 µF / 25 V)** auf der 12-V-Schiene **vor** dem Hauptschalter. Er liefert den Ladestrom, das Netzteil sieht ihn kaum.

Werte und Leitungen in der [Verbindungstabelle](../../hardware/verbindungstabelle.md), Baugruppe B. Ob das Netzteil beim Einschalten mit allen Lasten ruhig bleibt, prüft der Prototyp ([08](08_offene_fragen_und_ideen.md)).

### Rückmeldung und Selbsttest (E101)

Fällt einer der Schalter still aus (Q1 oder ein BC547 durchlegiert, der Pull-up am Gate offen), merkt es zunächst niemand. Jede Last hat dann nur noch einen Schalter, und erst der zweite Fehler wäre gefährlich. Deshalb meldet ein Spannungsteiler dem MCP23017, ob hinter dem Hauptschalter Spannung ist. Bei jedem Start prüft die Firmware jede Stufe einzeln, bevor sie Lasten einschaltet. Von Hand lässt sich der Test im Bauteiltest auslösen (Neustart, dann Test). Ein regelmäßiger Test im Betrieb ginge nicht ohne Neustart, denn der Watchdog lässt sich nur abschalten, indem der ESP32 keine Lebenszeichen mehr schickt. Die fünf Schritte stehen in der [Ausfallanalyse](../../hardware/ausfallanalyse.md) (MA3). Voraussetzung: Der Watchdog gibt erst frei, wenn er Lebenszeichen bekommt.

## Watchdog: ATtiny85

Ein kleiner Mikrocontroller (DIP-8, im **IC-Sockel**), der nur eine Aufgabe hat: aufpassen.

| Aufgabe | Umsetzung |
|---|---|
| Lebenszeichen prüfen | Nur **Wechsel** am Eingang zählen. Ein festhängender Pin gilt nicht als „lebt“ |
| Nach dem Start | Die Freigabe gibt er erst, wenn Lebenszeichen kommen (E101). Nach **jedem** Neustart muss das erste innerhalb von ca. 3 s da sein, sonst zählt der Neustart für die Sperre (E111). Regelschleife und Lebenszeichen starten deshalb vor WLAN und Matter ([Verbindungstabelle](../../hardware/verbindungstabelle.md), „Folgen für die Firmware“). Vorher war hier eine frei wählbare Schonfrist (ca. 30 s) und danach ca. 1 s Wartezeit vorgesehen |
| Bei Ausbleiben | Nach ca. **3 s** ohne Lebenszeichen nimmt er **sofort** die Freigabe für den Hauptschalter weg. Den ESP32 startet er über **EN** erst nach ca. **30 s** ohne Lebenszeichen neu. Kommen die Lebenszeichen vorher wieder, gibt er wieder frei, ohne Neustart. Jeder Ausfall zählt für die Sperre (E111) |
| Im Normalbetrieb | Das Lebenszeichen setzt **nie** aus, jede Pause ist ein Fehler. Die Firmware schreibt den Speicher in kleinen Stücken, Speicher und WLAN blockieren die Regelung nicht (E111) |
| Neustart-Schleife verhindern | Eingriffe selbst zählen. Nach N Eingriffen in einem Zeitraum bleibt der Hauptschalter gesperrt (siehe unten). Die Sperre übersteht einen Stromausfall (E75) |
| Pegel | Läuft an 3,3 V aus einem eigenen Regler (E74) und versteht den ESP32 direkt |

### Versorgung (E74)

Der ATtiny bekommt einen **eigenen kleinen 3,3-V-Regler**: **MCP1702-3302E/TO** (TO-92, bedrahtet, 250 mA, Eingang 2,7–13,2 V), mit je einem Kondensator am Ein- und Ausgang. Gespeist wird er aus dem immer laufenden 5-V-Kreis. Der ATtiny selbst braucht nur wenige Milliampere.

**Warum nicht der 3,3-V-Regler auf dem DevKitC**, an dem der ESP32 hängt: Bricht der ESP32 seine eigene Versorgung ein (z. B. eine Brownout-Schleife beim Start des WLAN), würde der ATtiny jedes Mal mit neu starten und seinen Eingriffszähler vergessen. Genau die Schleife, die E45 verhindern soll, würde nie gezählt. Mit eigenem Regler läuft er weiter, sieht das ausbleibende Lebenszeichen und sperrt nach N Eingriffen. Die Eingangsgrenze von 13,2 V ist ein Puffer, falls ein defekter 5-V-Buck die 12 V durchreicht (V54).

### Fällt seine Versorgung aus, ist der Hauptschalter aus

Das hängt nicht am Regler, sondern an vier Details der Schaltung (E74):

| Detail | Wozu |
|---|---|
| **Pull-down an der Basis von BC547 Nr. 2** | Ein stromloser ATtiny gibt nichts aus, sein Pin ist offen. Der Pull-down (Widerstand nach Masse) zieht die Basis auf 0 V, der BC547 sperrt, der Pull-up am Hauptschalter schaltet aus |
| **Widerstand in jeder Leitung zum ATtiny** (Größenordnung 10 kΩ) | Jeder Eingang hat innen Schutzdioden zur Versorgung. Ohne Widerstand könnte ein High-Pegel vom ESP32 oder MCP23017 den stromlosen ATtiny darüber halb versorgen („Rückwärts-Speisung“), und er liefe unkontrolliert an |
| **Reset des ESP32 (EN) über einen BC547** (E82) | Der ATtiny kann EN damit nur aktiv nach unten ziehen. Direkt verbunden würde ein stromloser ATtiny EN über seine Schutzdiode auf ca. 0,6 V ziehen, und der ESP32 hinge dauerhaft im Reset: Lasten aus, aber auch kein Alarm und keine Anzeige |
| **Brown-out-Erkennung (BOD) auf 2,7 V** | Eine Einstellung im ATtiny (Fuse), die einmal beim Programmieren gesetzt wird, kein Code. Fällt die Spannung unter 2,7 V, hält er sich selbst im Reset. Im Reset sind alle Pins offen, und der Pull-down greift. Deckt auch „Versorgung wackelt“ ab, nicht nur „ganz weg“ |

### Verbindungen zum ESP32 (E74, E75)

| Richtung | Leitung | Was passiert |
|---|---|---|
| ESP32 → Watchdog | **Lebenszeichen** (GPIO des ESP32) | Pulse aus der Regelschleife, siehe oben |
| Watchdog → ESP32 | **Reset (EN)** über BC547 | Neustart des ESP32 nach einem Eingriff |
| Watchdog → ESP32 | **Rückmeldung:** Die Freigabe-Leitung des ATtiny wird über einen Eingang am MCP23017 mitgelesen, abgegriffen **vor** dem Basiswiderstand von BC547 Nr. 2 (an der Basis selbst liegen beim Einschalten nur ca. 0,7 V, E82) | Läuft der ESP32, schickt seit einigen Sekunden Lebenszeichen, und der Watchdog gibt trotzdem nicht frei, ist er **gesperrt** oder **stromlos bzw. fehlt**. Das Gerät zeigt beides als Sperre an (Sperrseite, Web-App, E53). In beiden Fällen muss jemand hinsehen |
| ESP32 → Watchdog | **Sperre aufheben:** Ausgang am MCP23017 zu einem Eingang am ATtiny, mit Pull-down | Der ATtiny hebt die Sperre nur bei einem **festen Muster** auf (Größenordnung: 3 s durchgehend an). Ein abstürzender ESP32 oder ein MCP23017 im Reset (alle Pins offen) erzeugt es nicht. Ausgelöst vom Button „Freigeben“ am Encoder (E53). Gibt der Watchdog danach immer noch nicht frei, ist er stromlos oder defekt, und das Gerät sagt das |

Damit sind 4 der 5 freien Pins des ATtiny belegt. Der sechste Pin bleibt Reset, sonst ließe er sich nicht mehr über die ISP-Steckleiste programmieren. **Belegung (E88):** PB3 Freigabe, PB4 Reset des ESP32, PB2 Lebenszeichen, PB0 Sperre aufheben, PB1 frei. Die beiden Ausgänge liegen auf Pins, die die ISP nicht benutzt. Jeder Eingang des ATtiny hat einen Pull-down (100 kΩ), damit ein ESP32 im Reset sauber Low liefert und keine Störungen als Lebenszeichen zählen.

**Sperre dauerhaft gespeichert (E75):** Der ATtiny legt die Sperre im **EEPROM** ab, einem kleinen Speicher, der ohne Strom erhalten bleibt. Ein Stromausfall hebt sie nicht auf, nur „Freigeben“ am Gerät. Geschrieben wird nur beim Sperren und Freigeben, das schont den Speicher. Der Zähler der Eingriffe darf bei einem Stromausfall verloren gehen.

**Programmierung:** Mit dem vorhandenen **Arduino Uno** als Programmer („Arduino as ISP“, E85). Der Uno arbeitet mit 5 V, deshalb wird der ATtiny dafür **aus dem Sockel genommen** und auf einem Breadboard programmiert, nicht in der Schaltung. Die **6-polige ISP-Steckleiste** bleibt als Option für später. Im Betrieb ist kein Programmer angeschlossen.

**Flashen des ESP32 über USB (E114):** Vorher den ATtiny stromlos aus dem Sockel ziehen und danach stromlos wieder einstecken. Sonst setzt er den ESP32 nach ca. 30 s zurück, der Flashvorgang bricht ab, und jeder Vorgang zählt für die Sperre. Ohne ATtiny ist das Gerät sicher, der Hauptschalter bleibt aus. Reihenfolge in der [Verbindungstabelle](../../hardware/verbindungstabelle.md), Baugruppe B. Updates über WLAN betrifft das nicht, deshalb kommen Lebenszeichen und WLAN-Update früh in die Firmware ([18](18_projektplan.md)).

**Grundsatz: Der Watchdog ist vom ESP32 aus nicht programmierbar.** Sonst könnte ein Fehler im ESP32 auch den Watchdog verändern. Außerdem könnte der ESP32 beim Booten den Reset-Pin des ATtiny festhalten und den Watchdog genau dann stilllegen, wenn er gebraucht wird.

**Abgrenzung zu V7** (zweiter Mikrocontroller als Aufpasser, verworfen): Der ATtiny hat keine eigenen Sensoren und keine eigenen Grenzwerte. Er prüft nur, ob der ESP32 lebt. Sein Programm ist wenige Dutzend Zeilen lang und ändert sich praktisch nie.

## Wer schaltet ab

| Wer | Wann öffnet er den Hauptschalter? |
|---|---|
| **ESP32** | Wenn er selbst merkt, dass etwas nicht stimmt, aber noch normal arbeitet. Kandidaten: Temperaturfühler widersprechen sich, I²C-Bus hängt (Ausgänge des MCP23017 eingefroren, Ablauf in der [Ausfallanalyse](../../hardware/ausfallanalyse.md), MA1), Wasserstand unplausibel, eine Rückmeldung passt nicht (E101, E102), das Wasser ist über der Obergrenze, während nicht gekühlt wird (E105), das Peltier läuft ungewollt (E106). Der ESP32 bleibt dabei wach, misst weiter und gibt Alarm. Den MCP23017 kann er nur über den Watchdog zurücksetzen, indem er absichtlich keine Lebenszeichen mehr schickt |
| **Watchdog** | Wenn der ESP32 gar nicht mehr arbeitet (abgestürzt, hängt), nach ca. 3 s ohne Lebenszeichen (E111) |
| **Netzteil** (indirekt) | Bei einem Kurzschluss, den die Zweigsicherung nicht schnell genug trennt (vor allem Peltier-Zweig): Das Netzteil schaltet kurz ab, der ESP32 startet neu, der Hauptschalter ist dabei aus |

Einer von beiden genügt zum Abschalten. Zum Einschalten müssen ESP32 und Watchdog zustimmen.

## Verhalten nach einem Neustart (E45)

1. ESP32 hängt, Lebenszeichen bleibt aus.
2. Nach ca. 3 s nimmt der Watchdog die Freigabe weg, alles Kritische ist aus. Der Ausfall zählt (E111).
3. Kommen die Lebenszeichen innerhalb von ca. 30 s wieder, gibt er wieder frei, ohne Neustart. Sonst startet er den ESP32 über EN neu, damit auch den MCP23017.
4. ESP32 bootet, schickt nach spätestens ca. 3 s Lebenszeichen, liest die Sensoren, prüft sie (Selbsttest, E101) und gibt erst dann den Hauptschalter frei.

Vor E111 nahm der Watchdog die Freigabe weg und startete den ESP32 sofort neu. Der späte Neustart verträgt sich mit dem Rollback nach Updates: Eine neue Firmware wird erst verworfen, wenn sie wirklich hängt (E111).

**Regel:** Nach einem Eingriff wird automatisch wieder freigegeben, aber nur begrenzt oft. Nach N Eingriffen in einem Zeitraum bleibt der Hauptschalter gesperrt, bis ein Mensch freigibt, auch über einen Stromausfall hinweg (E75).

**Eskalation:**
- Jeder Eingriff des Watchdogs, auch ohne Neustart (E111), ist ein **digitaler Hinweis** (App, Protokoll).
- Wiederholt er sich ohne Reaktion, wird daraus ein **Alarm**.
- Nach N Eingriffen: Sperre und Alarm.

**Warum nicht immer automatisch?** Ein Fehler, der den ESP32 z. B. bei jedem Einschalten der Heizung abstürzen lässt, würde sonst eine Schleife erzeugen: alle paar Minuten Heizung an, Absturz, aus, Neustart.
**Warum nicht nie automatisch?** Ein einziger Ausrutscher im Urlaub würde das Becken sonst tagelang ohne Heizung lassen.

### Sonderfall: Neustart durch Kurzschluss

Bleibt ein Kurzschluss hinter dem Hauptschalter bestehen (z. B. im Peltier-Zweig, dessen 10-A-Sicherung vor dem Netzteil nicht auslöst), entsteht eine ähnliche Schleife: Freigabe, Kurzschluss, Netzteil schaltet ab, ESP32 startet neu, Freigabe. Der Watchdog zählt das nicht, weil er den Neustart nicht ausgelöst hat. Der ESP32 muss es selbst erkennen (E48):

- Vor dem Freigeben im Flash vermerken „Freigabe läuft“, nach einigen Sekunden stabilen Betriebs wieder löschen.
- Steht der Vermerk beim Booten noch da und war der Grund ein Spannungseinbruch, war es vermutlich ein Kurzschluss. Mitzählen und nach N Versuchen sperren, mit Alarm, wie bei E45.
- Optional die Lasten nach der Freigabe nacheinander einschalten, dann lässt sich der betroffene Zweig benennen.

## Offene Fragen und Tests

Stehen gesammelt in [08](08_offene_fragen_und_ideen.md) (Abschnitte „Watchdog und Hauptschalter“, „Firmware und Betrieb“ und „Früh am Prototyp testen“).

## Verworfene Bauteile (Details in [07](07_entscheidungen.md))

- **DS1232** (Watchdog-IC, DIP): Keine längere Wartezeit nach dem Start. Der ESP32 müsste spätestens 500 ms nach dem Reset ein Lebenszeichen geben, sonst Neustart-Schleife (V29).
- **MAX813L** (Watchdog-IC, DIP): Braucht bei 5 V mindestens 3,5 V als High-Signal, und ein offener Eingang schaltet den Watchdog ab (V29).
- **MAX6303** (Watchdog-IC, DIP): Lange Startphase nur über einen Umweg, bei dem sich der Watchdog bei offenem Eingang abschaltet. Für den Einstieg zu fehleranfällig (V29).
- **D4184 als Hauptschalter:** Nur low-side (V30).
- **Infineon BTS50085** („intelligenter“ High-side-Schalter, TO-220-7): Auslaufmodell, Beinchen im 1,27-mm-Raster. Moderne Nachfolger gibt es nur als SMD oder auf teuren Evaluation-Boards (ca. 100 €) (V30).
- **IRF4905 mit Kühlkörper:** Ursprüngliche Wahl. Bei ca. 10 A 2–3 W Wärme, braucht einen isoliert montierten Kühlkörper (V56).
- **Infineon IPP120P04P4L-03:** Wahl vom 27.10.2026 (E77), abgekündigt, ersetzt durch den SUP53P06-20-E3 (E112). Weitere geprüfte Typen in E112 und V71.
- **ATtiny vom ESP32 aus programmieren:** Watchdog wäre nicht mehr unabhängig (V31).
