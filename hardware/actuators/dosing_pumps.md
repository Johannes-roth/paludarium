---
type: thema
status: aktuell
description: ATO-Pumpe und Dünger-Pumpe DFRobot DFR0523 mit Anforderung, Lautstärke, Wahl, Umsetzung und den offenen Widersprüchen zur Recherche.
updated: 2026-11-03
decisions: [E36, E42, E96, E108, E112]
---
# ATO-Pumpe (Nachfüllen)

Hier stehen die Erkenntnisse aus den Recherchen zu den Aktoren (Pumpen, Ventile, Nebler, Peltier): was wir gelernt haben, welche Modelle gewählt sind und welche Entscheidungen daraus folgen. Die angesehenen Pumpen stehen im [Archiv](../../docs/archiv/10_aktorik_recherche.md). Die kompakte Bauteilliste bleibt in [hardware/overview.md](../overview.md), die Sensoren stehen in [hardware/sensors/](../sensors/index.md). Der Heizer hat eine eigene Datei: [hardware/actuators/heating.md](heating.md).

## Anforderung

| Größe | Wert |
|---|---|
| Wasserfläche | Vorderes Becken innen 29 × 20,5 cm ≈ **595 cm²** (gemessen). Dazu die Filterkammern, abzüglich allem, was durch die Oberfläche ragt (siehe [aquarium](../../industrial_design/aquarium.md)) |
| Abstand der Füllstandssensoren | 3 mm = 0,3 cm |
| **Volumen zwischen den Sensoren** | **ca. 180 ml** |
| Verdunstung (**Annahme**, noch nicht gemessen) | ca. 2 l pro Woche ≈ 285 ml pro Tag |
| Daraus | ca. 1–3 Füllvorgänge pro Tag, unter 10 Minuten Laufzeit pro Tag |

- Für das Volumen pro Millimeter Pegel zählt nur die **Wasserfläche** auf Höhe der Sensoren. Bodengrund und Hardscape unter Wasser verdrängen zwar Volumen, ändern daran aber nichts. Weniger wird es nur durch Steine, Äste oder Landteil, die durch die Oberfläche ragen. Mehr wird es durch die Filterkammern, die mit dem vorderen Becken verbunden sind. **Vor Inbetriebnahme einmal von Hand mit Messbecher prüfen.**
- Die Verdunstung von 2 l pro Woche entspricht knapp 5 mm Pegel pro Tag. Das ist eher hoch angesetzt (Nebler, offenes Becken). Im Betrieb messen, die Plattform lernt den echten Wert ohnehin (siehe [diagnostics](../../software/firmware/diagnostics.md)).
- Weitere Anforderungen: Steuerung über den ESP32 (kein Fertiggerät), möglichst leise (Schlafzimmer), möglichst kompakt.

## Erkenntnis: Lautstärke

- **Herstellerangaben sind nicht vergleichbar.** Messabstand, Drehzahl und Untergrund werden nicht angegeben. Beispiel: Whadda Mini „< 40 dB“, Kamoer KPCS200 „≤ 60 dB“. Das wäre rechnerisch Faktor 100 in der Schallleistung, ist aber sehr wahrscheinlich ein Artefakt der Messverfahren.
- **Schrittmotoren sind nicht automatisch leise.** Rastgeräusche, Resonanzen und je nach Treiber Chopper-Pfeifen (A4988 deutlich schlechter als TMC2209).
- **Die lauteste Quelle ist oft gar nicht der Motor,** sondern das Quetschen und Aufspringen des Schlauchs. Bei drei Rollen und 40 U/min ergibt das ein niederfrequentes Klacken, das kein Motorwechsel beseitigt.
- **Wirksamster Hebel: Entkopplung.** Pumpe nicht direkt auf Möbelholz schrauben, sondern auf Sorbothane oder Moosgummi oder in eine gedämmte Box. Der Unterschied ist meist größer als der zwischen den Motorkonzepten.
- **Zweiter Hebel: langsam fahren.** Die langsamste Einstellung wählen, die die Menge in akzeptabler Zeit schafft.

Der Vergleich zwischen DC-Getriebemotor und Schrittmotor und die angesehenen Pumpen (V24) stehen im [Archiv](../../docs/archiv/10_aktorik_recherche.md).

## Entscheidung: DFRobot Gravity DFR0523 (E36)

Vermutlich eine Kamoer NKP mit aufgesetzter Steuerplatine. Hörprobe: [Video ab ca. 8:50](https://youtu.be/UEL9NR2Z5BY?si=3E7uF7G9SHNlNVuG&t=534).

1. **Einfachste Ansteuerung.** Der Treiber sitzt auf der Pumpe. Protokoll wie ein Servo: 50 Hz, 500–1400 µs vorwärts (500 µs = maximal), 1400–1600 µs Stopp, 1600–2500 µs rückwärts. Ein GPIO plus `ESP32Servo`, kein Treiberboard, kein Vref, keine Verpolungsfalle.
2. **Passende Fördermenge.** Mindestens 45 ml/min, also ca. 4 Minuten für 180 ml. Schnell genug, ohne Überschwing-Risiko.
3. **Stufenlos regelbar.** Der wichtigste Lärm-Hebel (langsam fahren) bleibt verfügbar, obwohl es ein DC-Motor ist.
4. **BPT-Schlauch ab Werk** (Bio-Pharmaceutical Tubing). Deutlich ermüdungsfester als Silikon (Herstellerangaben andernorts: 1000 h statt 200 h). Bei ca. 50 h Laufzeit pro Jahr praktisch kein limitierender Faktor. Außerdem gasdichter als Silikon → weniger Algen im stehenden Vorratswasser.
5. **Drei Rollen, geringe Pulsation:** konstruktiv günstig für ruhigen Lauf (Video-Eindruck, mit Vorbehalt).
6. **Preis-Leistung:** ein Drittel der Schrittmotor-Variante bei deutlich weniger Integrationsaufwand.

**Bewusst in Kauf genommen:** Die Fördermenge ist nicht zählbar. Dosiert wird zeitbasiert, die Füllstandssensoren bleiben die maßgebliche Referenz. Der Restmengen-Zähler (siehe [diagnostics](../../software/firmware/diagnostics.md)) wird dadurch ungenauer. Optional absicherbar durch eine **Wägezelle (HX711) unter dem Vorratsbehälter**, die gleichzeitig vor einem leeren Kanister warnt.

## Umsetzung im Konzept

**Elektrik**
- Versorgung 5–6 V, mindestens 2 A (Pumpe ca. 5 W). Treiber: 1,8 A Dauer, 2,5 A Spitze, < 1 mA Ruhestrom.
- **Eigener Buck-Wandler 12 → 6 V für beide Pumpen (Pololu D36V50F6), hinter dem Hauptschalter.** Jede Pumpe hat zusätzlich einen eigenen Schalter in der **Plus-Leitung** (P-Kanal-MOSFET SUP53P06-20-E3, E96, E112). Den Schalter steuert der MCP23017, das Servo-Signal kommt direkt vom ESP32 (E108). Eine Pumpe läuft also nur, wenn beide Signale stimmen. Gründe:
  - Am 5-V-Buck hängen schon ESP32, Sensorik, Umwälzpumpe und Matrix. 1,8 A dauernd und 2,5 A Spitze passen da nicht mehr dazu.
  - Die ATO-Pumpe ist eine **kritische Last** (Überschwemmung). Sie muss stromlos werden können, wenn Watchdog oder Firmware es verlangen, statt sich nur auf ein Stopp-Signal zu verlassen (Prinzip „sichere Zustände in Hardware“, E5).
  - **Plus statt Masse schalten:** Signal und Masse liegen am selben Stecker. Würde die Masse abgetrennt, flösse Strom über die Servo-Leitung in den ESP32 (V64).
- Elko 1000 µF am Ausgang des Pumpen-Buck gegen Spannungseinbruch beim Anlauf.
- Masse von Pumpe und ESP32 bleibt immer verbunden. Anschluss Gravity PH2.0-3P, Adapterkabel liegt bei. Leitungen und Werte in der [Verbindungstabelle](../connection_table.md), Baugruppe G.
- Keine Freilaufdiode nötig, der Treiber ist integriert.
- **Firmware sendet nie Pulse im Rückwärtsbereich** (> 1600 µs) und begrenzt den Wert hart. Rückwärts würde Beckenwasser in den Vorratsbehälter pumpen.

**Kalibrierung**
- Bei ca. 1150–1200 µs starten, mit dem beiliegenden Messzylinder ml/min ermitteln, die langsamste akzeptable Einstellung wählen.
- Schlauchinhalt einrechnen: 1 m mit 3 mm Innendurchmesser ≈ 7 ml Nachlauf.

**Steuerlogik** (aus der Recherche, ans Konzept angepasst)
- **Entprellung über Zeit:** Auslösen erst nach 10–30 s durchgehendem Signal (gegen Wellen). Zusätzlich ein **Beruhigungsrohr** um die Sensoren.
- **Plausibilität:** unterer Sensor trocken, oberer nass = Defekt → Pumpe sperren.
- **Timeout** pro Füllvorgang ca. das Doppelte der Kalibrierzeit (ca. 8 min), danach **Fehlerzustand mit manuellem Reset** (am Gerät oder über die Plattform).
- **Sperrzeit** von mindestens 15 Minuten zwischen zwei Füllvorgängen.
- **Kein Nachfüllen in der Nachtruhe.** Statt fester Uhrzeit (22–8 Uhr per NTP, wie in der Recherche) gilt der Nachtruhe-Modus des Geräts, Zeit aus der RTC (E8, offline). 180 ml Puffer decken die Nacht ab.

**Mechanik**
- Pumpe entkoppelt montieren (Moosgummi oder Sorbothane), Schläuche und Kabel nicht straff spannen.
- Einhausung möglich, da die Einschaltdauer minimal ist und keine Kühlung nötig ist.

**Wartung**
- BPT-Schlauch im Pumpenkopf jährlich sichtprüfen. Bei dauerhafter Abflachung oder nachlassender Fördermenge tauschen. Ersatz auf Vorrat halten.
- Der mitgelieferte Silikonschlauch ist für Zu- und Ableitung gedacht, nicht als Ersatz für den Pumpenkopf.

## Dünger-Pumpe: ebenfalls DFR0523 (E42)

Ein Pumpentyp, ein Ersatzschlauch, dieselbe Ansteuerung. Für die kleinen Mengen (wenige ml) wird sie bei langsamer Drehzahl kalibriert. Beide Pumpen hängen an einem gemeinsamen Buck, jede mit eigenem Schalter, damit jede einzeln stromlos werden kann ([hardware/overview](../overview.md)). Der Schalter ist ein P-Kanal-MOSFET in der Plus-Leitung (E96).

## Widersprüche zwischen Recherche und Konzept (offen)

**1. Bedeutung der zwei Füllstandssensoren.** Die Recherche nutzt die Sensoren als **Start** (unten) und **Stopp** (oben, 3 mm höher), dazwischen 180 ml. Das Konzept (E31) nutzt Sensor 1 für Start *und* Stopp und Sensor 2 als **eigenen Überfüllschutz**. Beides geht nicht mit zwei Sensoren. Optionen in [open_questions](../../project/open_questions.md).

**2. Größe des Vorratsbehälters.** Der passive Schutz „Vorrat kleiner als der freie Platz im Becken“ begrenzt den Behälter stark. Bei ca. 595 cm² Wasserfläche fasst jeder Zentimeter freie Höhe nur knapp 600 ml. Wie viel Platz frei bleibt, hängt vom Arbeitspegel ab: Das Becken lässt sich bis 2 mm unter die Kante füllen (siehe [aquarium](../../industrial_design/aquarium.md)). Liegt der Arbeitspegel 1 cm darunter, darf der RO-Tank nur ca. 0,6 l fassen, das reicht bei 285 ml pro Tag etwa 2 Tage. Ein größerer Kanister hebelt diese Schutzschicht aus.
