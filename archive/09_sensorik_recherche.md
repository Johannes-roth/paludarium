---
type: recherche
status: archiv
description: Angesehene Sensoren aus der Recherche zu 09 (pH-Sensoren vor E33, Ultraschall-Füllstand, EC-Sensoren mit dem Vergleich Atlas gegen DFRobot, Temperaturfühler), herausgelöst im Umbau B2.
updated: 2026-11-02
decisions: [E31, E33, E34, E35, E69, E70]
---
# 09 · Sensorik: angesehene Sensoren (Recherche)

> Herausgelöst aus [09](../../hardware/sensors/index.md) im Umbau B2 (02.11.2026), der Text ist unverändert, nur Links sind angepasst. Was davon noch gilt (Erkenntnisse, gewählte Sensoren, die Ersatzlösung für das EC-Kit), steht weiter in 09. Archiv: nur lesen, wenn danach gefragt wird.

## pH-Wert

### Angesehene pH-Sensoren

> Durch E33 nicht mehr aktuell, bleibt zur Nachvollziehbarkeit stehen. Preise: Shop-Preise in USD ohne Versand und Zoll, Stand 18. Oktober 2026.

| Modell | Schnittstelle | Versorgung | Sonde | Preis | Notiz |
|---|---|---|---|---|---|
| [DFRobot Gravity 7/24 Industrial Analog pH Meter Kit V2 (SEN0169-V2)](https://www.dfrobot.com/product-2069.html) | Analog, 0–3 V | 3,3–5,5 V | Industriesonde für Dauerbetrieb, BNC, 5 m Kabel, ±0,1 pH. Lebensdauer im Dauerbetrieb > 0,5 Jahre | 64,90 $ | Analog → ESP32-ADC ungenau. Wandlerboard muss trocken und isoliert montiert sein |
| [DFRobot RS485 Modbus Water Quality pH Sensor (SEN0708)](https://www.dfrobot.com/product-3101.html) | RS485, Modbus-RTU | 10–30 V | Integriertes IP68-Gehäuse mit Temperaturkompensation, ±0,15 pH | 129 $ | Vermutlich zu groß fürs Nano-Becken, Modbus unnötig |
| [Seeed Studio Industrial pH Sensor S-pH-01A V2.0](https://www.seeedstudio.com/RS485-pH-Sensor-S-pH-01A-p-4632.html) | RS485 Modbus-RTU und 0–2 V analog | – | Industriebauform IP68, Temperaturkompensation | 139 $ | Wie oben: Modbus, Industriebauform |
| [Atlas Scientific pH Kit (KIT-101P)](https://atlas-scientific.com/kits/ph-kit/) | EZO-Board, I²C oder UART | – | Gen 3 Lab Grade, Doppelkammer Ag/AgCl. Elektrisch isoliertes Carrier Board und Kalibrierlösungen dabei | 174,99 $ | Passte am besten zum Konzept (I²C, Isolator dabei) |
| [Atlas Scientific Surveyor Analog pH Kit (KIT-103P)](https://atlas-scientific.com/kits/surveyor-analog-ph-kit/) | Analog | – | Consumer Grade, Doppelkammer Ag/AgCl | 89,99 $ | Günstig, aber analog |

Von Atlas Scientific gibt es außerdem einzelne Sonden und Boards ohne Kit.

## Füllstand

### Verworfen: Ultraschall (V23)

Angesehen: [DFRobot URM14 (SEN0358)](https://www.dfrobot.com/product-2173.html), Industrie-Ultraschallsensor, ca. 1 mm Auflösung, 99 $.

Reizvoll wäre ein **kontinuierlicher Pegel** statt zwei Schaltpunkten (Verdunstung in ml pro Tag, Leckerkennung). Trotzdem verworfen:
- **RS485/Modbus und 7–15 V Versorgung:** widerspricht E34.
- **Mindestabstand 10 cm** (Messbereich 10–150 cm): Der Sensor müsste mindestens 10 cm über der Wasseroberfläche hängen. Im Nano-Becken mit Deckel und Landteil kaum unterzubringen.
- **Nebel und Kondensat:** Ein Nebler erzeugt genau die feuchte, tropfende Luft, in der Ultraschall unzuverlässig wird. Tropfen auf dem Schallwandler verfälschen die Messung.
- **Pflanzen, Schwimmblätter, Wellen** an der Oberfläche stören das Echo.
- **Preis:** Etwa das 15-Fache eines optischen Sensors.

Für Verdunstung und Leckerkennung reicht die Zahl und Dauer der Nachfüllvorgänge: Die Pumpe dosiert über die Laufzeit, die nachgefüllte Menge ist also ungefähr bekannt (DC-Motor, zeitbasiert kalibriert, siehe [10](../../hardware/actuators/dosing_pumps.md)). Zwischen Start- und Stopp-Sensor liegt außerdem ein festes Volumen (ca. 180 ml).

## Leitwert (EC)

### Verworfen: DFRobot SEN0451 (V49)

War bis 26.10.2026 Favorit: [Gravity: Industrial Analog EC Meter Kit (K=1, IP68)](https://www.dfrobot.com/product-2565.html), ausdrücklich für Dauerbetrieb, PT1000 integriert, 199 $.
- Analoger Ausgang 0–3 V: braucht einen externen ADC (z. B. ADS1115) und für die galvanische Trennung einen Analog-Isolator, der exakt 5,0 V braucht.
- Messbereich 1–2200 µS/cm, praxistauglich 100–2000 µS/cm.
- Mit ADC und Isolator ca. 241 € statt ca. 200 €.

Begründung in V49 ([07](../../project/decisions.md)).

### Angesehene EC-Sensoren

| Modell | Schnittstelle | Sonde | Temperatur | Preis | Notiz |
|---|---|---|---|---|---|
| [DFRobot SEN0451](https://www.dfrobot.com/product-2565.html) | Analog 0–3 V | Industrie, K=1, IP68 | PT1000 integriert | 199 $ | Verworfen (V49). Braucht externen ADC |
| [Seeed Industrial EC & TDS Sensor](https://www.seeedstudio.com/EC-RS485-p-4848.html) | RS485/Modbus und 0–2 V analog | Industrie, IP68 | Kompensation eingebaut | 139 $ | Modbus unnötig (E34). Messbereich auf der Seite nicht angegeben |
| [Atlas Scientific Mini Conductivity K 1.0 Kit](https://atlas-scientific.com/kits/mini-conductivity-k-1-0-kit/) | EZO-Board, I²C oder UART | Mini-Sonde K=1,0, 5–200.000 µS/cm | Extern | 199,99 $ | **Gewählt (E69).** Natives I²C, **isoliertes Carrier Board dabei**. Dauerbetrieb laut Datenblatt bestätigt |
| [Atlas Scientific Conductivity K 1.0 Kit](https://atlas-scientific.com/kits/conductivity-k-1-0-kit/) | EZO-Board, I²C oder UART | Sonde K=1,0, 5–200.000 µS/cm | Extern | 229,99 $ | Wie oben, größere Sonde |

Weitere DFRobot-Modelle laut [DFRobot-Auswahlguide](https://www.dfrobot.com/blog-19290.html): DFR0300 (Labor, K=1, nicht für Dauerbetrieb), DFR0300-H (Labor, K=10), SEN0706 und SEN0707 (Industrie, RS485/Modbus).

### Ergebnis: Atlas statt DFRobot

- **Preis inkl. MwSt.:** Atlas ca. 200 €, DFRobot mit ADC und Isolator ca. 241 €.
- **Schnittstelle:** Atlas liefert fertige Werte über I²C (E34), DFRobot nur analog.
- **Trennung:** bei Atlas eingebaut, bei DFRobot ein Zusatzboard, das exakte 5,0 V braucht. Der 5-V-Kreis schwankt aber durch Matrix und Pumpe.
- **Dauerbetrieb:** im Atlas-Datenblatt bestätigt, damit ist die offene Frage aus dem Vergleich geklärt.

Entschieden in E69, verworfen in V49 ([07](../../project/decisions.md)).

## Temperatur

### Kandidat: 2× DFRobot DS18B20

Bleibt beim DS18B20. Kandidaten (Stand 18. Oktober 2026):

| Modell | Bauform | Genauigkeit | Kabel | Preis | Notiz |
|---|---|---|---|---|---|
| [DFRobot Gravity Waterproof DS18B20 Kit (KIT0021)](https://www.dfrobot.com/product-1354.html) | Edelstahlhülse 6 × 35 mm | ±0,5 °C (−10 bis +85 °C) | 90 cm | 7,50 $ inkl. Adapter mit Pull-up | **Favorit:** Maße bekannt, passt auch neben die Heizhülse |
| [DFRobot Waterproof SMD DS18B20 (SEN0511)](https://www.dfrobot.com/product-2481.html) | Bauform auf der Seite nicht angegeben | ±0,5 °C (laut Datenblatt) | 1 m Silikonkabel | 6,90 $ | Silikonkabel ist flexibler. Maße prüfen |
| [Seeed One Wire Temperature Sensor DS18B20](https://www.seeedstudio.com/One-Wire-Temperature-Sensor-p-1235.html) | Wasserdicht, Maße nicht angegeben | Nicht angegeben | 2 m | 8,99 $ | Kein Vorteil, Kabel unnötig lang |
| [Seeed PT1000 Temperature Sensor](https://www.seeedstudio.com/PT1000-Temperature-Sensor-p-5827.html) | Edelstahl, −50 bis 300 °C | Nicht angegeben | Nicht angegeben | 9,90 $ | Nackte Sonde, braucht eigene Auswertung |
| [Atlas Scientific Surveyor Analog Temperature Kit (KIT-304)](https://atlas-scientific.com/kits/surveyor-rtd-analog-kit/) | Klasse-B-Platin-RTD (PT1000) | ±0,3 °C (bei 0 °C) | – | 29,99 $ | Analog. Bei 22 °C kaum genauer als DS18B20, ein dritter Wert wird nicht gebraucht (E70) |
