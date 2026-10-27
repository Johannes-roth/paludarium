# 10 · Aktorik

Hier stehen die Erkenntnisse aus den Recherchen zu den Aktoren (Pumpen, Ventile, Nebler, Peltier, Heizer): was wir gelernt haben, welche Modelle angesehen wurden und welche Entscheidungen daraus folgen. Die kompakte Bauteilliste bleibt in [02_hardware.md](02_hardware.md), die Sensoren stehen in [09_sensorik.md](09_sensorik.md).

## ATO-Pumpe (Nachfüllen)

*Stand: 18. Oktober 2026, Beckenmaße ergänzt am 19. Oktober 2026*

### Anforderung

| Größe | Wert |
|---|---|
| Wasserfläche | Vorderes Becken innen 29 × 20,5 cm ≈ **595 cm²** (gemessen). Dazu die Filterkammern, abzüglich allem, was durch die Oberfläche ragt (siehe [12](12_bestand_dooa.md)) |
| Abstand der Füllstandssensoren | 3 mm = 0,3 cm |
| **Volumen zwischen den Sensoren** | **ca. 180 ml** |
| Verdunstung (**Annahme**, noch nicht gemessen) | ca. 2 l pro Woche ≈ 285 ml pro Tag |
| Daraus | ca. 1–3 Füllvorgänge pro Tag, unter 10 Minuten Laufzeit pro Tag |

- Für das Volumen pro Millimeter Pegel zählt nur die **Wasserfläche** auf Höhe der Sensoren. Bodengrund und Hardscape unter Wasser verdrängen zwar Volumen, ändern daran aber nichts. Weniger wird es nur durch Steine, Äste oder Landteil, die durch die Oberfläche ragen. Mehr wird es durch die Filterkammern, die mit dem vorderen Becken verbunden sind. **Vor Inbetriebnahme einmal von Hand mit Messbecher prüfen.**
- Die Verdunstung von 2 l pro Woche entspricht knapp 5 mm Pegel pro Tag. Das ist eher hoch angesetzt (Nebler, offenes Becken). Im Betrieb messen, die Plattform lernt den echten Wert ohnehin (siehe [03](03_firmware_und_betrieb.md)).
- Weitere Anforderungen: Steuerung über den ESP32 (kein Fertiggerät), möglichst leise (Schlafzimmer), möglichst kompakt.

### Erkenntnis: DC-Motor oder Schrittmotor?

| | DC-Getriebemotor | Schrittmotor |
|---|---|---|
| Drehzahl bestimmt durch | Spannung und Last (variabel) | Taktfrequenz (exakt vorgegeben) |
| Getriebe | Zwingend nötig | Entfällt, Direktantrieb |
| Verschleiß | Bürsten und Getriebe | Nur Lager |
| Fördermenge | Zeitbasiert geschätzt | In Schritten **zählbar** |
| Ansteuerung | MOSFET oder PWM | Treiberboard (z. B. TMC2209) |
| Geräuschquellen | Getriebe, Bürsten, Kommutierung | Rastmoment, Magnetostriktion, Chopper-Pfeifen des Treibers |

Der wichtigste Unterschied ist **nicht die Lautstärke, sondern die Kontrolle:** Beim Schrittmotor entspricht eine Schrittzahl einem Volumen. Beim DC-Motor schwankt die Menge mit Spannung, Temperatur, Schlauchalterung und Förderhöhe.

### Erkenntnis: Lautstärke

- **Herstellerangaben sind nicht vergleichbar.** Messabstand, Drehzahl und Untergrund werden nicht angegeben. Beispiel: Whadda Mini „< 40 dB“, Kamoer KPCS200 „≤ 60 dB“. Das wäre rechnerisch Faktor 100 in der Schallleistung, ist aber sehr wahrscheinlich ein Artefakt der Messverfahren.
- **Schrittmotoren sind nicht automatisch leise.** Rastgeräusche, Resonanzen und je nach Treiber Chopper-Pfeifen (A4988 deutlich schlechter als TMC2209).
- **Die lauteste Quelle ist oft gar nicht der Motor,** sondern das Quetschen und Aufspringen des Schlauchs. Bei drei Rollen und 40 U/min ergibt das ein niederfrequentes Klacken, das kein Motorwechsel beseitigt.
- **Wirksamster Hebel: Entkopplung.** Pumpe nicht direkt auf Möbelholz schrauben, sondern auf Sorbothane oder Moosgummi oder in eine gedämmte Box. Der Unterschied ist meist größer als der zwischen den Motorkonzepten.
- **Zweiter Hebel: langsam fahren.** Die langsamste Einstellung wählen, die die Menge in akzeptabler Zeit schafft.

### Angesehene Pumpen

| Option | Preis | Ansteuerung ESP32 | Vorteile | Nachteile |
|---|---|---|---|---|
| **DFRobot Gravity Digital Peristaltic Pump (DFR0523)** | 23,50 € | 1 GPIO, Servo-/PPM-Signal | Treiber integriert, stufenlos regelbar, BPT-Schlauch ab Werk, Messzylinder dabei, günstig, kompakt (Treiber 27,4 × 28,7 mm) | DC-Motor → Menge nur zeitbasiert. 5–6 V / 2 A Versorgung nötig |
| Kamoer KCM + TMC2209 | ca. 60 € | STEP/DIR/EN, Treiber-Setup | Direktantrieb, Menge zählbar, Drehzahl frei wählbar (Resonanzen umgehbar), sanftes Anfahren | Aufwand: Treiber, Vref einstellen, 12 V. Ca. 450 g. Schlauch separat |
| Kamoer KFS-ST | 70,69 € | Wie oben | Wie KCM, kompakter | 24 V nötig, teuerste Eigenbau-Variante |
| Funduino 12 V, 60–150 ml/min | 15,65 € | MOSFET (300–350 mA) | Sehr günstig, trivial anzusteuern, gut fürs Prototyping | Silikonschlauch (kürzere Standzeit), PWM brummt oft, keine Feinregelung |
| Fertige Dosierpumpen (Kamoer X1 ca. 77 €, D-D P1-STP) | ab 77 € | **Nicht möglich** | Hochwertig, leise, kalibriert | Eigene App, nicht vom ESP32 auslösbar → Anforderung verfehlt |
| Fertige ATO-Systeme (z. B. aquaniveau 2.0) | – | Nicht nötig | Zwei-Sensor-Logik fertig verdrahtet | Kein Eigenbau, keine Integration (siehe V19) |

### Entscheidung: DFRobot Gravity DFR0523 (E36)

Vermutlich eine Kamoer NKP mit aufgesetzter Steuerplatine. Hörprobe: [Video ab ca. 8:50](https://youtu.be/UEL9NR2Z5BY?si=3E7uF7G9SHNlNVuG&t=534).

1. **Einfachste Ansteuerung.** Der Treiber sitzt auf der Pumpe. Protokoll wie ein Servo: 50 Hz, 500–1400 µs vorwärts (500 µs = maximal), 1400–1600 µs Stopp, 1600–2500 µs rückwärts. Ein GPIO plus `ESP32Servo`, kein Treiberboard, kein Vref, keine Verpolungsfalle.
2. **Passende Fördermenge.** Mindestens 45 ml/min, also ca. 4 Minuten für 180 ml. Schnell genug, ohne Überschwing-Risiko.
3. **Stufenlos regelbar.** Der wichtigste Lärm-Hebel (langsam fahren) bleibt verfügbar, obwohl es ein DC-Motor ist.
4. **BPT-Schlauch ab Werk** (Bio-Pharmaceutical Tubing). Deutlich ermüdungsfester als Silikon (Herstellerangaben andernorts: 1000 h statt 200 h). Bei ca. 50 h Laufzeit pro Jahr praktisch kein limitierender Faktor. Außerdem gasdichter als Silikon → weniger Algen im stehenden Vorratswasser.
5. **Drei Rollen, geringe Pulsation:** konstruktiv günstig für ruhigen Lauf (Video-Eindruck, mit Vorbehalt).
6. **Preis-Leistung:** ein Drittel der Schrittmotor-Variante bei deutlich weniger Integrationsaufwand.

**Bewusst in Kauf genommen:** Die Fördermenge ist nicht zählbar. Dosiert wird zeitbasiert, die Füllstandssensoren bleiben die maßgebliche Referenz. Der Restmengen-Zähler (siehe [03](03_firmware_und_betrieb.md)) wird dadurch ungenauer. Optional absicherbar durch eine **Wägezelle (HX711) unter dem Vorratsbehälter**, die gleichzeitig vor einem leeren Kanister warnt.

### Umsetzung im Konzept

**Elektrik**
- Versorgung 5–6 V, mindestens 2 A (Pumpe ca. 5 W). Treiber: 1,8 A Dauer, 2,5 A Spitze, < 1 mA Ruhestrom.
- **Eigener Buck-Wandler 12 → 5–6 V für die Pumpe, hinter dem Hauptschalter und eingangsseitig per D4184 geschaltet** (wie der Boost beim Nebler). Gründe:
  - Am vorhandenen 3-A-Buck hängen schon ESP32, Sensorik, Umwälzpumpe und Matrix. 1,8 A dauernd und 2,5 A Spitze passen da nicht mehr dazu.
  - Die ATO-Pumpe ist eine **kritische Last** (Überschwemmung). Sie muss stromlos werden können, wenn Watchdog oder Firmware es verlangen, statt sich nur auf ein Stopp-Signal zu verlassen (Prinzip „sichere Zustände in Hardware“, E5).
- Elko 470–1000 µF nahe der Pumpe gegen Spannungseinbruch beim Anlauf.
- Massen von Pumpe und ESP32 verbinden. Anschluss Gravity PH2.0-3P, Adapterkabel liegt bei.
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

### Widersprüche zum bisherigen Konzept (offen)

**1. Bedeutung der zwei Füllstandssensoren.** Die Recherche nutzt die Sensoren als **Start** (unten) und **Stopp** (oben, 3 mm höher), dazwischen 180 ml. Das bisherige Konzept (E31) nutzt Sensor 1 für Start *und* Stopp und Sensor 2 als **eigenen Überfüllschutz**. Beides geht nicht mit zwei Sensoren. Optionen in [08](08_offene_fragen_und_ideen.md).

**2. Größe des Vorratsbehälters.** Der passive Schutz „Vorrat kleiner als der freie Platz im Becken“ begrenzt den Behälter stark. Bei ca. 595 cm² Wasserfläche fasst jeder Zentimeter freie Höhe nur knapp 600 ml. Wie viel Platz frei bleibt, hängt vom Arbeitspegel ab: Das Becken lässt sich bis 2 mm unter die Kante füllen (siehe [12](12_bestand_dooa.md)). Liegt der Arbeitspegel 1 cm darunter, darf der RO-Tank nur ca. 0,6 l fassen, das reicht bei 285 ml pro Tag etwa 2 Tage. Ein größerer Kanister hebelt diese Schutzschicht aus.

**3. Dünger-Pumpe.** ~~Offen~~ Entschieden am 22.10.2026: **ebenfalls DFR0523** (E42). Ein Pumpentyp, ein Ersatzschlauch, dieselbe Ansteuerung. Für die kleinen Mengen (wenige ml) wird sie bei langsamer Drehzahl kalibriert. Beide Pumpen hängen an einem gemeinsamen Buck, jede mit eigenem D4184, damit jede einzeln stromlos werden kann ([02](02_hardware.md)).

## CO2-Anlage

*Stand: 22. Oktober 2026, bestellt, noch nicht angekommen*

### Bestellte Teile

| Teil | Details |
|---|---|
| Set | Mini-Einweg-CO2-Set (AliExpress, Aufdruck „WYIN AQUA“), Aluminium, grau, **Variante mit Magnetventil** |
| Kartuschen | Einweg **16 g**, Gewinde **3/8"-24 UNF** (Fahrradstandard), stehen in einer Hülse auf dem Standfuß |
| Druckminderer | Mit Nadelventil (Rändelknopf seitlich) |
| Manometer | Analog, psi. Zeigt den **Flaschendruck**, nicht den Arbeitsdruck |
| Blasenzähler | Aufgesteckt, Schnellsteckanschlüsse für den Schlauch |
| Magnetventil | **12 V DC**, Anschlusskabel mit **Hohlstecker-Buchse** (vermutlich 5,5 × 2,1 mm, prüfen) |
| Rückschlagventil | Separat vorhanden |
| Netzteil | 12-V-Steckernetzteil (EU). **Wird im Gerät nicht verwendet**, nur für Tests am Tisch |

### Gaskette

```
Kartusche ─► Druckminderer (Manometer: Flaschendruck) ─► Nadelventil ─► Magnetventil
          ─► Blasenzähler ─► Schlauch ─► Rückschlagventil (nah am Becken) ─► Diffusor
```

- Die Reihenfolge von Nadel- und Magnetventil gibt das Set vor. Funktional ist sie egal.
- **Rückschlagventil:** außerhalb des Wassers, möglichst nah am Becken, Pfeil in Richtung Becken. Verhindert, dass bei leerer Kartusche oder geschlossenem Magnetventil Wasser in Blasenzähler, Ventil und Regler zurückläuft.
- Schlauch durch die vorhandene Rohröffnung in der Seitenscheibe, das Becken wird nicht verändert ([12](12_bestand_dooa.md)). Diffusor in die Strömung der Umwälzpumpe.
- **Kartusche nicht vorzeitig wechseln:** Beim Einschrauben wird sie angestochen. Eine halb volle Kartusche lässt sich nicht herausnehmen, ohne den Rest abzulassen.

### Elektrik

- Zweig wie in [02](02_hardware.md): 12-V-Schiene → Hauptschalter → **D4184** → Magnetventil, eigene **2-A-Flachsicherung**. Das Gate hat einen Pull-down, das Ventil ist also bei Boot, Absturz und Reset zu (E5).
- **Ventilkabel nicht abschneiden.** Am Gehäuse eine passende Einbaubuchse vorsehen, dann bleibt das Ventil tauschbar und lässt sich mit dem beiliegenden Netzteil auch einzeln testen.
- **Verwechslungsschutz:** Ist die 12-V-Eingangsbuchse des Geräts ebenfalls ein 5,5er-Hohlstecker, kann man das Netzteil versehentlich auf den Ventilausgang stecken. Deshalb für den Ventilausgang eine andere Größe oder Steckerform wählen, mindestens aber beide Buchsen eindeutig beschriften.
- **Polarität:** Die Spule ist unpolarisiert, die Freilaufdiode nicht. Belegung des beiliegenden Netzteils messen, üblich ist Mitte = Plus, und die Einbaubuchse genauso belegen.
- **Freilaufdiode** (z. B. 1N4007 oder Schottky 1N5819) parallel zur Ausgangsbuchse im Gerät, **Kathode an +12 V**.
- **Strom:** Im Strombudget mit ca. 5 W / 0,45 A geschätzt. Echten Wert messen, bei solchen Ventilen meist 0,2–0,5 A. Für den D4184 unkritisch.
- **Wärme:** Die Spule wird im Dauerbetrieb über die Fotoperiode spürbar warm. Das ist normal. Nicht ohne Luft einhausen.

### Steuerlogik

- **Rein zeitgesteuert** (E33), keine Rückmeldung über pH.
- **CO2 startet mit dem Tagesbeginn, kein Vorlauf.** Aus ca. 1 h vor Licht aus. Nachts nie.
- Hintergrund: Die Faustregel aus der Aquaristik ist CO2 ca. 1 h vor Licht an, weil sich die Konzentration erst aufbauen muss. Der Tagesbeginn folgt aber dem Aufwachen (E18, E19), das Gerät kennt den Zeitpunkt also erst mit dem Ereignis. Ein Vorlauf würde die Logik verkomplizieren und bringt hier wenig: Bei 7–8 L ist die Zielkonzentration schnell erreicht (eher 30 min), und die emersen Pflanzen sind davon gar nicht betroffen. **Bewusst in Kauf genommen:** In der ersten halben Stunde Licht ist noch wenig CO2 im Wasser. Bei Algenproblemen neu bewerten.
- **Die Garnelen (Caridina) haben Vorrang vor dem Pflanzenwachstum.** Sie reagieren empfindlich auf zu viel CO2 und auf pH-Schwankungen. Deshalb: niedrig dosieren (Easy), Oberflächenbewegung nicht reduzieren, kein CO2 über Nacht. Warnzeichen: Garnelen sammeln sich an der Oberfläche oder werden träge → Ventil zu, Nadelventil zurückdrehen.
- **Sicherer Zustand: Ventil zu.** Nach Fehlern wird nichts nachgeholt (E9).
- Die wichtigste Barriere gegen Überdosis bleibt das **konservativ eingestellte Nadelventil**: Die Einstellung muss auch bei dauerhaft offenem Magnetventil unbedenklich sein (E7, [08](08_offene_fragen_und_ideen.md)).

### Kartuschen und Laufzeit

Grundlage: Tropica-Tabelle für 10 L, umgerechnet auf 16 g (16 / 95 = 0,168) und korrigiert auf ca. 7–8 L reales Wasservolumen (+25–30 %).

| Bedarf | CO2 im Wasser | Blasen/min | 16 g (10 L) | **16 g (real)** |
|---|---|---|---|---|
| Easy | 3 mg/L | 1 | ca. 100 Tage | **ca. 135 Tage** |
| Medium | 10 mg/L | 4 | ca. 30 Tage | **ca. 40 Tage** |
| Advanced | 25 mg/L | 9 | ca. 13 Tage | **ca. 17 Tage** |

- Die Tabelle gilt für vollständig submerse Bepflanzung. **Emerse Pflanzen im Terra holen ihr CO2 aus der Luft**, der reale Bedarf liegt eher darunter. Start mit Easy bis Medium, nachjustieren über den wöchentlichen pH-Wert (E33).
- Kosten: 16-g-Kartuschen im Mehrfachpack ca. 0,80–1,20 € pro Stück (ca. 6 ct/g), etwa halb so teuer pro Gramm wie 95-g-Kartuschen.
- **95 g brauchen 5/8" UNF.** Ein Wechsel auf die großen Kartuschen setzt den passenden Adapter voraus, und die Hülse fasst höchstens 40 × 180 mm.

### Restmenge und Überwachung

- Das Manometer zeigt den Flaschendruck. Solange flüssiges CO2 in der Kartusche ist, bleibt er bei Raumtemperatur annähernd konstant (Dampfdruck, ca. 57 bar ≈ 830 psi bei 20 °C) und fällt erst **kurz vor leer** steil ab. Als Vorwarnung taugt er also kaum.
- **Keine elektronische Drucküberwachung mit diesem Set:** kein freier G1/4-Anschluss, nur Push-in-Fittings. Ein Drucksensor ginge nur über ein T-Stück im Schlauch und würde ohnehin nicht die Blasenrate messen.
- **Idee:** Wägezelle (HX711) unter dem Standfuß. Liefert die Restmenge in Gramm statt eines Drucks, der bis kurz vor Schluss konstant bleibt. Bei 16 g Inhalt muss die Auflösung aber gut sein, und Schlauchzug verfälscht die Messung.
- **Idee:** Optische Blasenzählung (IR-LED und Fototransistor am Blasenzähler). Ersetzt den Blasenzähler nicht, sondern automatisiert ihn. „Ventil offen, keine Blasen“ wäre die Diagnose „Kartusche leer“ (Muster E10).

### Bei Ankunft prüfen

- [ ] Hohlstecker: 5,5 × 2,1 oder 5,5 × 2,5 mm? (Mit bekanntem 2,1-mm-Stecker testen: wackelt er, ist es 2,5.)
- [ ] Polarität des beiliegenden Netzteils messen.
- [ ] Spulenstrom messen, Erwärmung nach mehreren Stunden Dauerbetrieb.
- [ ] Schlauchmaß der Schnellsteckanschlüsse (vermutlich 4/6 mm) und Anschluss des Rückschlagventils.
- [ ] Liegt ein 5/8-UNF-Adapter bei?
- [ ] Alle Verbindungen mit Seifenwasser auf Dichtigkeit prüfen.
- [ ] Schließt das Magnetventil sauber (keine Blasen im Zähler bei geschlossenem Ventil)?

## Kühlung und Peltier-Heizen: DYT AQ-75C (umgebaut)

*Stand: 26. Oktober 2026 (Antworten von DYT und Zensui eingearbeitet). Noch nicht bestellt, kommt erst vor dem Sommer. Phase 1 startet ohne Kühlung, Netzteil, Sicherung, Leitungen und Gehäuse werden aber von Anfang an dafür ausgelegt.*

### Das Gerät

| Eigenschaft | Wert |
|---|---|
| Hersteller | Dun Yu Technology Co., Ltd. (**DYT**), Taiwan, dunyutech.com |
| Modell | **AQ-75C** „Snap on! Aquarium Chiller“ `[Typenschild]` |
| Japanischer Name | **KAKErU (カケル)**, vertrieben von Zensui (ゼンスイ株式会社), Japan. Dem Anschein nach dasselbe Gerät unter anderer Marke: ebenfalls 75 W, Peltier, Anhängegerät für kleine Becken, ähnliche Maße (22 × 10 × 22,5 cm, 1,3 kg) `[Zensui]`. Japanische Produktseite: zensui.co.jp/products/cooler/kakeru.html |
| Versorgung | **12 V DC, 75 W** `[Typenschild]`, also ca. 6,3 A |
| Original-Netzteil | KSPOWER KS150DU-1201000, 12 V / 10 A, Hohlstecker Mitte Plus `[Typenschild]`. Wird nicht verwendet |
| Prinzip | Hängt über die Beckenkante. Die Kaltseite des Peltier-Elements kühlt **4 Edelstahlrohre, die direkt ins Beckenwasser tauchen**. Kein Schlauch nach außen, keine zusätzliche Pumpe, das Wasser bleibt im Becken |
| Warmseite | Rippenkühlkörper mit Lüfter (ca. 120 mm, hinter Gitter mit Staubfilter), Lüftungsschlitze an den Seiten |
| Bedienung original | 7-Segment-Anzeige, 3 Tasten (Solltemperatur), Buchse für einen Temperaturfühler im Becken |
| Anschlüsse | Hohlstecker 12 V DC, darüber eine kleinere Rundbuchse für den Fühler |
| Einsatzbereich | Laut Hersteller für Becken unter 30 L, Süß- und Salzwasser |
| Laufzeit | Auslegungsregel: Kühler soll **innerhalb von 2 Stunden** abschalten, ideal im Sommer innerhalb 1 Stunde. Keine Schutzabschaltung `[Zensui, Mail]`. Details unter Kühlleistung |
| Heizfunktion | **Keine.** Nur Kühlen, eine Heizversion ist nicht geplant `[DYT, Mail]` `[Zensui, Mail]`. Details unter „Heizen durch Umpolen“ |
| Kontakt | DYT: Michael Wang, michael_wang@dunyutech.com, antwortet auf Englisch. Zensui: Kontaktformular auf zensui.co.jp, Kategorie „その他“, antwortet auf Japanisch. Beide haben am 26.10.2026 geantwortet |
| Bezug | Singapur ca. 156 €, Taiwan ca. 130 € (Stand 08/2026, plus Versand, Zoll, Einfuhrumsatzsteuer). Die Taiwan-Version wird mit 110-V-Netzteil geliefert. **Das ist für uns egal**, weil wir es ohnehin nicht nutzen |

### Kühlleistung

*Stand: 22. Oktober 2026. Zwei Herstellerangaben zum selben Gerät, keine eigenen Messungen. Die Absenkung ist immer relativ zur Raumtemperatur zu verstehen: Das Gerät kühlt nicht auf eine feste Temperatur, sondern um eine Differenz, die von Wassermenge und Raumtemperatur abhängt `[Shop-Hinweise DYT]`.*

**Angabe von DYT (Datenblatt, AQ-75C)**

| Wassermenge | Absenkung |
|---|---|
| 10 L | 8 °C |
| 20 L | 6 °C |
| 30 L | 4 °C |

Bezugsbedingungen (Raumtemperatur, Abdeckung, Umwälzung) sind im Datenblatt nicht angegeben. Das Datenblatt nennt 30 L als Obergrenze für das 75-W-Modell.

**Angabe von Zensui (KAKErU)**: höchste erreichbare Wassertemperatur, jeweils mit Abdeckung. In Klammern die daraus berechnete Absenkung.

| Raumtemperatur | Becken (B × T × H) | Mit Tauchpumpe oder Innenfilter | Mit Außenfilter (1 L Inhalt) |
|---|---|---|---|
| 30 °C | 30 × 18 × 24 cm | 22 °C (−8 °C) | 24 °C (−6 °C) |
| 30 °C | 30 × 30 × 30 cm | 23 °C (−7 °C) | 25 °C (−5 °C) |
| 30 °C | 45 × 30 × 30 cm | 24 °C (−6 °C) | 26 °C (−4 °C) |
| 35 °C | 30 × 18 × 24 cm | 27 °C (−8 °C) | 29 °C (−6 °C) |
| 35 °C | 30 × 30 × 30 cm | 28 °C (−7 °C) | 30 °C (−5 °C) |
| 35 °C | 45 × 30 × 30 cm | 29 °C (−6 °C) | 31 °C (−4 °C) |

- Zensui nennt die Werte **Richtwerte, keine Garantie.** Einbausituation und gleichzeitig laufende Geräte können die Leistung verändern. Ab 45 cm Beckenbreite empfiehlt Zensui stärkere Kühler (Serien ZC, ZR, ZTK).
- **Die beiden Quellen passen nicht ganz zusammen.** Ein Becken 45 × 30 × 30 cm fasst nominal ca. 40 L. Zensui gibt dafür 6 °C Absenkung an, DYT nennt bei 30 L nur 4 °C. Für die Planung gelten die vorsichtigeren DYT-Werte.
- **Das eigene Becken** hat ca. 7–8 L reales Wasservolumen (siehe CO2-Anlage) und liegt damit unter der kleinsten Tabellenzeile (10 L: 8 °C). Dass es dort mindestens so gut kühlt, ist nur eine Extrapolation. Deshalb die Referenzmessung vor dem Umbau (siehe Plan, Schritt 1).
- Laut DYT sinkt die Leistung, wenn hinter dem Lüfter etwas die Luft blockiert oder die Rohre weniger tief eintauchen. Beides ist beim eigenen Gehäuse zu beachten.

**Laufzeit am Stück** `[Zensui, Mail 26.10.2026]`

- Die Produktseite verlangt, die Solltemperatur so zu wählen, dass der Kühler nicht länger als 2 Stunden ohne Pause läuft. Laut Mail gilt das **für alle Zensui-Kühler**, nicht nur für das KAKErU, also auch für Kompressorgeräte.
- **Grund:** Ab 2 Stunden Laufzeit wird die Belastung für das Gerät groß.
- **Es ist eine Auslegungsregel, keine Abschaltung.** Eine Schutzvorrichtung gibt es nicht, das Gerät läuft weiter. Gemeint ist: Den Kühler so wählen, dass er das Wasser in höchstens 2 Stunden auf die Solltemperatur bringt.
- **Ideal:** Im Sommer kühlt er innerhalb 1 Stunde herunter und schaltet ab.
- Im DYT-Material und in den Shop-Hinweisen steht diese Regel nicht.
- **Für das eigene Becken** (7–8 L, unter der kleinsten Tabellenzeile) ist die Regel vermutlich leicht einzuhalten. Bei der Referenzmessung (Plan, Schritt 1) die Laufzeit pro Kühlzyklus an einem warmen Tag mitschreiben.
- Was die eigene Firmware damit macht, ist offen ([08](08_offene_fragen_und_ideen.md)).

### Plan

1. **Vor dem Zerlegen einmal original betreiben:** Am Becken laufen lassen und als Referenz festhalten, wie weit es unter Raumtemperatur kühlt, wie laut es ist und wie viel Strom es zieht.
2. **Original-Steuerung ausbauen** (Platine mit Anzeige, Tasten und Fühlereingang). Die Anzeige und der Fühler entfallen, das übernehmen Matrix und DS18B20.
3. **Peltier-Element direkt an die BTS7960-H-Brücke**: Kühlen und Heizen durch Umpolen. Laut Stufenplan kommt die H-Brücke erst in Stufe 4. In Stufe 3 läuft das umgebaute Gerät zunächst nur als Kühler ([18](18_projektplan.md)).
4. **Lüfter gegen einen Noctua tauschen** (bei 120 mm: NF-A12x25 PWM), per PWM vom ESP32 geregelt, Drehzahl (Tacho) überwacht.
5. **Kälteblock mit Rohren, Peltier und Kühlkörper in ein eigenes Gehäuse** einbauen, zusammen mit der restlichen Elektronik.

Reverse Engineering ist im eigentlichen Sinn nicht nötig: Die Original-Steuerung wird ersetzt, nicht nachgebaut. Herausfinden müssen wir nur, was an Peltier, Lüfter und eventuellen Schutzbauteilen hängt.

### Beim Öffnen herausfinden

- [ ] **Peltier-Element:** Typ (Aufdruck auf der Kante, z. B. TEC1-12706), ein oder zwei Elemente, Nennstrom, maximale Spannung.
- [ ] **Wie die Original-Steuerung schaltet:** Relais oder MOSFET, nur Ein/Aus oder PWM. Am besten vor dem Zerlegen im Betrieb messen (Spannung am Peltier, Strom).
- [x] ~~**Begrenzt die Original-Steuerung die Laufzeit?**~~ Nein. Laut Zensui gibt es keine Schutzvorrichtung, das Gerät läuft durch (Mail 26.10.2026).
- [ ] **Lüfter:** Größe und Tiefe, Anschluss (2-, 3- oder 4-polig), Spannung. Passt ein NF-A12x25 (120 × 25 mm) in den Rahmen?
- [ ] **Weitere Sensoren oder Schutzbauteile:** Thermoschalter am Kühlkörper, NTC am Kälteblock? **Einen vorhandenen Thermoschalter behalten** und in Serie schalten.
- [ ] **Aufbau der Kaltseite:** Wie ist das Peltier zwischen Kühlkörper und Rohrblock geklemmt? Wärmeleitpaste, Isolierung, Abdichtung gegen Kondensat.
- [ ] **Wie tief tauchen die Rohre ein,** und wie viel davon muss unter Wasser sein?

### Elektrik

- **BTS7960** an der 12-V-Schiene hinter dem Hauptschalter, **10-A-Flachsicherung**, Leitungen für mindestens 7 A dauernd. 75 W laut Typenschild bestätigen die bisher angesetzten 6,5 A für Peltier und Lüfter ([02](02_hardware.md)).
- **Peltier nur Ein/Aus mit Hysterese, nicht per PWM dimmen** (V20). Schnelle Thermozyklen verschleißen das Element.
- **Vor jedem Richtungswechsel eine Pause** von einigen Minuten. Abruptes Umpolen kehrt das Temperaturgefälle schlagartig um und belastet die Lötstellen im Element.
- **Laufzeit am Stück:** Die Original-Steuerung begrenzt sie nicht, die 2 Stunden sind eine Auslegungsregel (siehe Kühlleistung). Ob die eigene Firmware die Laufzeit überwacht, warnt oder pausiert, ist offen ([08](08_offene_fragen_und_ideen.md)).
- **Lüfter läuft, solange das Peltier an ist**, in beiden Richtungen, und läuft danach kurz nach. Regelgröße ist die Kühlkörpertemperatur.
- **Kühlkörperfühler:** ein DS18B20 am Kühlkörper. Liefert die Regelgröße für den Lüfter und schaltet bei Übertemperatur ab (z. B. Lüfter ausgefallen). Erkennt im Heizbetrieb außerdem einen zu kalten Kühlkörper (Kondensat, siehe unten).
- **Diagnose:** Peltier an, Tacho meldet Stillstand → sofort aus. Peltier an, Wassertemperatur bewegt sich nicht in der erwarteten Richtung → Warnung (Muster E10).

### Heizen durch Umpolen

Elektrisch kann jedes Peltier-Element umgepolt werden. Dann werden die Rohre warm und der Kühlkörper kalt. Bei kleiner Temperaturdifferenz (Raum ca. 18 °C, Becken 22 °C) pumpt es mehr Wärme ins Wasser, als es elektrisch aufnimmt.

**Was die Hersteller sagen** (Mails vom 26.10.2026):

- **DYT:** In der frühen Entwicklung war der Chiller als **kombiniertes Kühl- und Heizgerät** geplant. Daher stammt die technische Zeichnung auf dem DYT-Instagram mit zwei Anzeige-LEDs „COOLING“ und „HEATING“, laut DYT eine der allerersten Entwurfsskizzen. Verkauft wird nur die Kühlversion mit einer LED. **Gründe für das Streichen:** Die Sicherheitszertifizierung ist von Land zu Land unterschiedlich, und die Heizfunktion hätte Mehrkosten verursacht, obwohl es günstige Heizstäbe gibt.
- **Zensui:** Das KAKErU ist ein reines Kühlgerät. Eine Version mit Kühlen und Heizen ist nicht beschlossen.
- **Bedeutung für uns:** Die Gründe sind Zertifizierung und Kosten, nicht die Technik. Das spricht nicht gegen das Heizen per Umpolen. Eine Freigabe des Herstellers gibt es aber nicht, der Heizbetrieb läuft auf eigene Verantwortung. Die Rolle: Der Heizer (E71) ist der primäre Winterheizer, Peltier-Heizen der Backup-Pfad ([03](03_firmware_und_betrieb.md)). Ob Peltier-Heizen den Heizer später ganz ersetzt, klärt Stufe 4 des Stufenplans ([18](18_projektplan.md)).

**Zu prüfen:** Der Kühlkörper zieht im Heizbetrieb Wärme aus der Raumluft und wird dabei kälter als der Raum. Fällt er unter den Taupunkt, kondensiert Wasser an den Rippen, direkt neben der Elektronik. Bei den kleinen Leistungen im Winter vermutlich unkritisch, aber messen. Gegenmittel: Heizen per Peltier nur, solange der Kühlkörperfühler über einem Mindestwert bleibt. Sonst übernimmt der Heizer, der ohnehin der primäre Winterheizer ist ([02](02_hardware.md)).

### Mechanik und Einbauort

- **Rohre in Filterkammer 2.** Dort liegen laut Hersteller drei Schwämme, der oberste ist der Grobfilter ([12](12_bestand_dooa.md)). Offen: Passen die vier Rohre daneben, oder müssen Schwämme gekürzt oder umsortiert werden? K2 war auch für die Füllstandssensoren im Gespräch. Das wird eng. Der Heizer sitzt im Durchgang zwischen K1 und K2 (E71).
- **Temperaturfühler nicht direkt neben die Rohre** und nicht neben den Heizer, sonst messen sie die lokale Kälte oder Wärme statt der Beckentemperatur.
- **Kondensat im Kühlbetrieb:** Der Rohrblock und die Rohre oberhalb der Wasserlinie sind kalt und beschlagen. Das Kondensat muss ins Becken zurücklaufen, nie in Richtung Elektronik. Kaltseite isolieren (das Original hat dort eine schwarze Schaumstoffplatte).
- **Das eigene Gehäuse sitzt damit direkt über dem Filter.** Daraus folgt:
  - Elektronik oberhalb der Kaltseite und getrennt von ihr, Kabel mit Tropfschlaufen.
  - **Der Mistflow in K1 nebelt direkt daneben.** Die Ansaugluft des Lüfters darf nicht aus dem Nebelbereich kommen, und die Elektronik braucht Schutz vor Feuchte.
  - **Abluft:** Im Kühlbetrieb gibt der Kühlkörper die Wärme des Wassers plus die 75 W elektrisch ab. Diese warme Luft nicht über das Becken oder durch die Elektronik blasen. Umgekehrt kann derselbe Luftstrom die Wandler mitkühlen, wenn er vorher an ihnen vorbeigeht.
- **Halt am Becken:** Das Original klemmt sich über die Kante („Snap on“). Das passt zur Regel, das Becken nicht zu bohren oder zu bekleben. Die Klemmung im eigenen Gehäuse übernehmen. Gewicht und Hebel auf das 5-mm-Glas beachten.

## Heizer

*Stand: 27. Oktober 2026. Recherche zu fertigen Heizern mit Kleinspannung und zu Heizelementen für den Selbstbau. Ergebnis: E71, V51, V52. Gewähltes Modell und Einbau in [02](02_hardware.md#heizer).*

### Anforderung

- **12 V** (unser Netzteil), zusammen ca. 20–40 W.
- **Passt in den Durchgang** zwischen Filterkammer 1 und 2 (gemessen 200 × 75 × 60 mm) und lässt sich von oben durch den Schacht einführen.
- **Für Dauerbetrieb unter Wasser gemacht.** Keine selbst gebaute Hülse oder Abdichtung (V51).
- **Nur garnelenverträgliche Materialien im Wasser:** Edelstahl (316 besser als 304), Glas, Silikon, PTFE, Kunststoffe für Aquarien. **Kein Kupfer, Messing oder Nickel.**

### Wärmebedarf (Abschätzung)

Bisher gab es keine Rechnung, die 30 W der früheren Heizpatrone waren gesetzt. Grobe Abschätzung für Wasser 22 °C bei ca. 18 °C Raumtemperatur (4 °C Unterschied):

| Posten | Rechnung | Ergebnis |
|---|---|---|
| Verlust über Glas und nasse Außenflächen | ca. 0,15 m² × ca. 8 W pro m² und Grad × 4 °C | ca. 5 W |
| **Verdunstung** | Annahme 285 ml pro Tag ([oben](#ato-pumpe-nachfüllen), noch nicht gemessen). Jedes verdunstete Gramm nimmt ca. 2,45 kJ mit | ca. 8 W |
| Abwärme der Umwälzpumpe | 1–3 W landen im Wasser | ca. −2 W |
| **Bedarf im Dauerbetrieb** | | **ca. 10–13 W**, realistische Spanne 8–25 W |

- **Verdunstung ist der größte Posten.** Die Kaskade über die nassen Matten und der Nebler treiben sie hoch. Ein geschlossenes Würfelbecken mit 8 L verliert deutlich weniger.
- **Das gleicht sich aus:** Der Nissō ist für 26 °C gebaut, seine Angabe „bis ca. 8 L“ gilt vermutlich für 8–10 °C über Raumtemperatur. Wir brauchen nur ca. 4 °C, und der Wärmeverlust wächst ungefähr mit diesem Unterschied. Ein Heizer mit 20 W hat damit grob die doppelte Reserve.
- **Knapp wird es nach dem Wasserwechsel:** 2,5 L Leitungswasser mit 15 °C bringen ein Defizit von ca. 73 kJ. Mit einem Heizer bleiben nach Abzug der Verluste ca. 8 W übrig, das Aufholen dauert etwa 2,5 Stunden. Mit zwei Heizern etwa 45 Minuten.
- **Und in kalten Nächten:** Bei 15 °C im Raum (z. B. Fenster offen) steigt der Bedarf auf ca. 18–20 W. Ein Heizer läuft dann an der Grenze.
- **Messen statt rechnen:** Stufe 1 des Stufenplans ([18](18_projektplan.md)) prüft die Leistung mit einem günstigen 20-W-Heizer. Später schreibt die Firmware die Einschaltdauer mit ([03](03_firmware_und_betrieb.md)): Läuft ein 20-W-Heizer die Hälfte der Zeit, verliert das Becken 10 W.

### Fertige Heizer mit Kleinspannung

Echte Kleinspannungs-Heizer aus der Aquaristik sind selten. Fast alle kleinen Heizer laufen mit Netzspannung.

| Modell | Spannung | Leistung | Thermostat | Bewertung |
|---|---|---|---|---|
| **Nissō NEW Protect Auto Super Mini** (NHA-110, Marukan Nissō) | 12 V DC | 20 W | fest 26 °C ± 2,5 °C | **Gewählt (E71).** Keramik, ABS, für bis ca. 8 L. Nur in Japan erhältlich, ca. 4.000 ¥ |
| **MINEHO** 12-V-Heizer | 12 V DC | 20 W | ? | Gleiche Werbeaussagen wie der Nissō („Papier entzündet sich nicht“), vermutlich baugleich. Nur in den USA (eBay, ca. 25 $) |
| Nissō Micro Disc Heater (2017) | „DC“, Spannung unbekannt | 10 / 20 W | fest 26 °C | Keramikscheibe statt Stab. Ob es ihn noch gibt, ist unklar |
| Aqua Medic Micro Heater | 5 V USB | 10 W | einstellbar 18–34 °C | In Deutschland erhältlich. Laut Anleitung misst der eingebaute Fühler ungenau. Ob er den Sollwert ohne Strom behält, ist unbekannt |
| Buce Plant Micro Aquarium Heater | 5 V USB | 10 / 20 W | einstellbar | Sieht dem Aqua Medic sehr ähnlich, USA. Kunden berichten: schwach, Anzeige ungenau, bleibt manchmal hängen |
| Castle Dawn USB Heater | 5 V USB | 15 W | fest 26 °C | Braucht 3 A am USB-Anschluss, Großbritannien |
| YukiHalu und Noname-Modelle | 5 V USB | 10 W | einstellbar | Behält laut Händler den Sollwert ohne Strom. Qualität unklar |

- **Nicht nutzbar:** die japanischen Mini-Heizer von GEX, Evaris (Everlis), Tetra Japan und Kotobuki. Sie laufen mit 100 V Wechselspannung. Die europäischen Nano-Heizer (z. B. Eheim Jäger 25 W, Dennerle, Fluval) laufen mit 230 V.
- **Feste Thermostate sind ungenau:** Bei einem Evaris-Heizer berichtet ein Kunde, dass er nur gut 24 °C statt der angegebenen 25,5–27 °C erreicht. Für uns unkritisch, solange die eigene Grenze über unserer Solltemperatur liegt.
- **USB-Heizer als Rückfalloption:** zwei à 10 W an einem eigenen 5-V-Wandler **hinter** dem Hauptschalter. Nicht am vorhandenen 5-V-Kreis: Der liegt vor dem Hauptschalter und ist durch die Matrix schon belastet.
- **Eigener Versuch vor dem Projekt:** Ein Aqua Medic Micro an einem Anker-Netzteil mit 2,4 A pro Anschluss, in einem Eimer mit kaltem Wasser, war nach 10 Minuten von Hand gefühlt nicht warm. Das beweist keinen Defekt: Bei 10 W ist die Oberfläche in kaltem Wasser nur ca. 10–15 °C wärmer als das Wasser und fühlt sich kühler an als die Hand. Das Gerät ist zurückgegeben.

### Selbstbau: angesehene Heizelemente

| Bereich | Beispiele | Ergebnis |
|---|---|---|
| Aquaristik-Bodenheizkabel | **Dennerle Eco-Line ThermoTronic** (12 V, 10 / 20 W, Silikon), **JBL ProTemp b III** (10–60 W, Silikon, 3,6–9 m Heizleiter; Händler nennen 12 V oder 24 V) | Für Dauerbetrieb unter Wasser gemacht, wenige Watt pro Meter, trocken nur warm statt glühend. **Passt aber nicht in den Durchgang** (V52) |
| 3D-Druck-Heizpatronen | 12 V / 30–40 W, Ø 6 mm (bisheriger Plan) | Ohne Abdichtung, bräuchte eine selbst gebaute Hülse (V51) |
| Industrie-Heizpatronen | hotset hotrod, Türk+Hillinger | Feuchtigkeitsschutz bis IP67 als Option, Anschlüsse vergossen. 12 V nur als Sonderanfertigung, und IP67 heißt nur kurzzeitiges Untertauchen. Wieder eine Hülse nötig (V51) |
| Lehrmittel | Findel Immersion Heater 12 V / 50 W, Edelstahlrohr 150 × 11 mm, unten 70 mm beheizt, für Kalorimeter | Fast eine fertige Hülse, aber ob er dauerhaft im Wasser bleiben darf, ist nicht angegeben. Oberes Ende müsste trocken bleiben |
| Camping, Wohnmobil | Kanister-Heizstäbe 12 V / 75–100 W, Reise-Tauchsieder 150 W | Viel zu stark, nicht für Dauerbetrieb |
| Solar- und Industrie-Tauchheizer | Dernord und ähnliche, 12/24 V | Ab ca. 50–100 W, meist 300–900 W, Noname, Schutzart unklar |
| Terrarium, Landwirtschaft | Terrarien-Heizkabel, Frostschutzkabel 24 V für Tränken | Terrarienkabel meist 230 V, Frostschutzkabel für Rohre statt für Wasser |

**Rechnung zum Heizkabel im Durchgang** (V52): Angenommen ein 20-W-Kabel mit 4,9 m Heizleiter und ca. 5 mm Durchmesser (nicht belegt).
- **Auf ein Rohr gewickelt:** Ein Rohr mit 40 mm Durchmesser passt mit Kabel in 60 mm. Eine Windung ist ca. 14 cm lang, also ca. 35 Windungen. Windung an Windung sind das ca. 175 mm, ohne Platz für Wasser zwischen den Windungen. Mit 5 mm Abstand ca. 350 mm, das passt nicht.
- **Flach in Bahnen gelegt:** In 70 mm Breite passen bei 10 mm Abstand etwa 7 Bahnen à 18 cm, rund 1,3 m pro Lage. Für 4,9 m braucht es vier Lagen.
- Dazu kommen zwei Anschlusskabel à ca. 2 m. Für 30–40 W doppelt so viel Kabel.

### Quellen

- Nissō Super Mini 20 W: [Marukan](https://page.mkgr.jp/product/13294/), [Monotaro](https://www.monotaro.com/g/07048475/), [Aqua Tailors](https://aquatailors.jp/SHOP/443000122000.html)
- [MINEHO 12 V / 20 W (Amazon USA)](https://www.amazon.com/MINEHO-Aquarium-Heater%EF%BC%9ALow-Covering-Ultrathin/dp/B08LKN39RS)
- [Nissō Micro Disc Heater (Reef Builders)](https://reefbuilders.com/2017/03/06/nisso-micro-disc-heater-for-the-smallest-of-tanks)
- [Aqua Medic Micro Heater (Reef Builders)](https://reefbuilders.com/2023/02/06/aqua-medics-micro-heater-is-the-best-small-heater-weve-seen), [Buce Plant Micro Aquarium Heater](https://buceplant.com/products/micro-aquarium-heater), [Castle Dawn 15 W](https://www.castledawnaquatics.com/products/nano-desktop-aquarium-15w-heater-with-thermostat-up-to-30-litre)
- [Evaris Preset Auto Heater 20 (Rakuten)](https://item.rakuten.co.jp/chanet/44453/), [Übersicht kleiner Heizer (my-best)](https://my-best.com/21516)
- [Dennerle Eco-Line ThermoTronic (Aquasabi)](https://www.aquasabi.de/Dennerle-Eco-Line-ThermoTronic_1), [JBL ProTemp b III (Aquasabi)](https://aquasabi.com/JBL-ProTemp-b-III)
- [hotset hotrod (Datenblatt)](https://www.hotset.com/wp-content/uploads/2021/01/hotrod_202009_DE.pdf), [Findel Immersion Heater 12 V / 50 W](https://www.findel-international.com/product/fe00000974)
