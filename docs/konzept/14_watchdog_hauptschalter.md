# 14 · Watchdog und Hauptschalter

*Stand: 22. Oktober 2026. Ergebnis des Gesprächs vom 22.10.2026. Entscheidungen: E43–E46, E48 und E49 in [07](07_entscheidungen.md).*

## Wozu

Die Firmware kann hängen, abstürzen oder fehlerhaft sein, und ein MOSFET kann durchlegieren (dauerhaft leiten). Für beide Fälle gibt es eine Barriere außerhalb der Firmware (Leitprinzip 3):

- Der **Hauptschalter** sitzt vor allen kritischen Lasten. Öffnet er, ist alles Gefährliche auf einmal stromlos.
- Der **Watchdog** ist eine Totmannschaltung. Bleibt das Lebenszeichen des ESP32 aus, öffnet er den Hauptschalter und startet den ESP32 neu.

## Aufbau

```
                    ┌──────────── Lebenszeichen (Puls) ────────────┐
                    │                                               ▼
                 ESP32 ◄──────── Reset (EN) ─────────────────── Watchdog ATtiny85
                    │                                               │
           Freigabe │                                     Freigabe  │
                    ▼                                               ▼
              [2N7000 Nr. 1] ──── in Reihe ──── [2N7000 Nr. 2]
                                       │ zieht das Gate nach unten = EIN
                                       ▼
12-V-Schiene (20 A) ──► Hauptschalter IRF4905 (P-Kanal, high-side, Pull-up am Gate = AUS)
                                       │
                                       ├─► F2 10 A → H-Brücke BTS7960 → Peltier
                                       ├─► F6 2 A  → D4184 → CO2-Ventil
                                       ├─► F5 3 A  → Pumpen-Buck → D4184 → ATO / Dünger
                                       ├─► F3 5 A  → D4184 → Heizpatrone
                                       └─► F4 4 A  → D4184 → Boost 24 V → Nebler

Dauerhaft an, NICHT hinter dem Hauptschalter: F1 3 A → 5-V-Buck → ESP32, Watchdog, Sensorik, Umwälzpumpe, Matrix
```

Jede kritische Last hat damit **zwei Schalter in Reihe**: den gemeinsamen Hauptschalter und ihren eigenen D4184. Sie läuft nur, wenn beide eingeschaltet sind. Ein durchlegierter D4184 lässt sich so trotzdem abschalten.

Die Zweigsicherungen F2–F6 sitzen **hinter** dem Hauptschalter, F1 davor (E48). Eine Hauptsicherung gibt es nicht (E49). Werte, Bauform und Begründung: Abschnitt „Absicherung“ in [02](02_hardware.md).

## Hauptschalter: P-Kanal-MOSFET auf der Plus-Seite

### Warum high-side

Ein Schalter kann auf der Plus-Seite vor der Last sitzen (**high-side**) oder auf der Masse-Seite nach der Last (**low-side**). Die D4184 der einzelnen Lasten sind low-side, das bleibt so.

Für den Hauptschalter geht low-side nicht: Er würde die Masse von H-Brücke, Pumpen-Buck und Pumpen abtrennen. Diese Teile haben Signalleitungen zum ESP32 (Steuerleitungen der H-Brücke, Servo-Signal der DFR0523). Der Strom würde sich dann einen Rückweg über diese Signalleitungen suchen, und das ausgerechnet im Notfall. High-side trennt das Plus, die gemeinsame Masse bleibt erhalten („Alle Massen sind verbunden“, [02](02_hardware.md)).

### Bauteile

| Teil | Auswahl | Hinweise |
|---|---|---|
| Schalter | **IRF4905** (P-Kanal-MOSFET, TO-220, 55 V, max. 20 mΩ, Gate bis ±20 V) | Standardtyp, aktiv, gut lieferbar. Beinchen im 2,54-mm-Raster |
| Kühlung | Kleiner Aufsteck-Kühlkörper | Bei 8–10 A ca. 1–2 W Verlust. Ob ein Typ mit kleinerem Widerstand den Kühlkörper überflüssig macht, wird beim Schaltplan geprüft |
| Fail-safe | Pull-up-Widerstand vom Gate nach +12 V | Ohne aktives Signal ist der Schalter **aus** |
| UND-Verknüpfung | **2× 2N7000** (TO-92) in Reihe zwischen Gate und Masse | Einer vom ESP32 gesteuert, einer vom Watchdog. Nur wenn beide leiten, wird das Gate nach unten gezogen und der Schalter ist **ein** |
| Sanftes Einschalten | Widerstand und Kondensator am Gate (einige Millisekunden) | Siehe unten |

**Kurzschlussschutz:** Den übernehmen die Sicherungen. Das Stück zwischen Eingangsbuchse und Zweigsicherungen, also auch der Hauptschalter selbst, hat keine eigene Sicherung (E49). Es ist durch die Strombegrenzung des Netzteils geschützt (Hiccup-Modus, höchstens ca. 16–20 A) und wird deshalb für **20 A** ausgelegt. Das hält der IRF4905 problemlos aus. Auch die Anschlüsse des Hauptschalters entsprechend ausführen: verlötet oder Schraubklemme, keine Stiftleiste ([02](02_hardware.md)).

**Strom:** Im Sommer real ca. 7–8 A (Peltier und Heizpatrone laufen nie gleichzeitig), mit Nebler im ungünstigsten Fall ca. 10 A. **Nicht über Buchsenleisten führen** (die sind meist nur für 3 A ausgelegt), sondern verlöten oder Schraubklemmen verwenden.

### Sanftes Einschalten

Hinter dem Hauptschalter hängen die Eingangskondensatoren von H-Brücke, Pumpen-Buck und Boost. Schaltet der IRF4905 schlagartig ein, laden sie sich mit einem kräftigen Stromstoß auf. Das Netzteil könnte das für einen Kurzschluss halten und kurz abschalten, dann startet das ganze Gerät neu. Deshalb wird die Einschaltflanke mit einem Widerstand und einem Kondensator am Gate auf einige Millisekunden verlangsamt. Ausschalten darf schnell bleiben. Ein größerer Puffer-Elko auf der 12-V-Schiene sitzt **vor** dem Hauptschalter. Werte folgen im Schaltplan.

## Watchdog: ATtiny85

Ein kleiner Mikrocontroller (DIP-8, im **IC-Sockel**), der nur eine Aufgabe hat: aufpassen.

| Aufgabe | Umsetzung |
|---|---|
| Lebenszeichen prüfen | Nur **Wechsel** am Eingang zählen. Ein festhängender Pin gilt nicht als „lebt“ |
| Schonfrist nach dem Start | Frei wählbar (Größenordnung 30 s), danach kurze Wartezeit (Größenordnung 1 s). Die Bootzeit des ESP32 schwankt, z. B. nach einem Firmware-Update |
| Bei Ausbleiben | Freigabe für den Hauptschalter wegnehmen und ESP32 über **EN** neu starten |
| Neustart-Schleife verhindern | Eingriffe selbst zählen. Nach N Eingriffen in einem Zeitraum bleibt der Hauptschalter gesperrt (siehe unten) |
| Pegel | Läuft an 3,3 V und versteht den ESP32 direkt |

**Programmierung:** Einmalig beim Aufbau über eine eigene **6-polige ISP-Steckleiste** mit einem USB-Programmer (z. B. USBasp) oder einem Arduino. Im Betrieb ist kein Programmer angeschlossen.

**Grundsatz: Der Watchdog ist vom ESP32 aus nicht programmierbar.** Sonst könnte ein Fehler im ESP32 auch den Watchdog verändern. Außerdem könnte der ESP32 beim Booten den Reset-Pin des ATtiny festhalten und den Watchdog genau dann stilllegen, wenn er gebraucht wird.

**Abgrenzung zu V7** (zweiter Mikrocontroller als Aufpasser, verworfen): Der ATtiny hat keine eigenen Sensoren und keine eigenen Grenzwerte. Er prüft nur, ob der ESP32 lebt. Sein Programm ist wenige Dutzend Zeilen lang und ändert sich praktisch nie.

## Wer schaltet ab

| Wer | Wann öffnet er den Hauptschalter? |
|---|---|
| **ESP32** | Wenn er selbst merkt, dass etwas nicht stimmt, aber noch normal arbeitet. Kandidaten: Temperaturfühler widersprechen sich, I²C-Bus hängt (Ausgänge des MCP23017 eingefroren), Wasserstand unplausibel. Der ESP32 bleibt dabei wach, misst weiter und gibt Alarm |
| **Watchdog** | Wenn der ESP32 gar nicht mehr arbeitet (abgestürzt, hängt) |
| **Netzteil** (indirekt) | Bei einem Kurzschluss, den die Zweigsicherung nicht schnell genug trennt (vor allem Peltier-Zweig): Das Netzteil schaltet kurz ab, der ESP32 startet neu, der Hauptschalter ist dabei aus |

Einer von beiden genügt zum Abschalten. Zum Einschalten müssen ESP32 und Watchdog zustimmen.

## Verhalten nach einem Neustart (E45)

1. ESP32 hängt, Lebenszeichen bleibt aus.
2. Watchdog nimmt die Freigabe weg, alles Kritische ist aus.
3. Watchdog startet den ESP32 neu.
4. ESP32 bootet, liest die Sensoren, prüft sie und gibt erst dann den Hauptschalter frei.

**Regel:** Nach einem Eingriff wird automatisch wieder freigegeben, aber nur begrenzt oft. Nach N Eingriffen in einem Zeitraum bleibt der Hauptschalter gesperrt, bis ein Mensch freigibt.

**Eskalation:**
- Jeder Neustart durch den Watchdog ist ein **digitaler Hinweis** (App, Protokoll).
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
- **ATtiny vom ESP32 aus programmieren:** Watchdog wäre nicht mehr unabhängig (V31).
