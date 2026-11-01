# 09 · Sensorik

Hier stehen die Erkenntnisse aus den Recherchen zu den einzelnen Sensoren: was wir gelernt haben, welche Modelle angesehen wurden und welche Entscheidungen daraus folgen. Die kompakte Bauteilliste bleibt in [02_hardware.md](02_hardware.md), hier steht das **Warum** und die Details.

## Übersicht: Was das Gerät misst

*Stand: 1. November 2026. Umbau, Teil A ([15](15_review.md)): zwei I²C-Busse (E108) und Strommessung (E109) ergänzt. Davor 28.10.: Füllstand: Schottky-Diode und Pull-up statt Spannungsteiler (E92), Lichtsensor-Modul (E93), Übersicht aktualisiert. Vorher 26.10.: Leitwertsensor gewählt (E69), Temperatur nur zweifach (E70).*

| Messgröße | Im Gerät? | Wie | Details |
|---|---|---|---|
| Wassertemperatur | Ja, 2× (E70) | DS18B20 wasserdicht, je eigener GPIO, DFRobot KIT0021 | [unten](#temperatur) |
| Leitwert (EC) | Ja, **1×** (E35) | Atlas Mini Conductivity K 1.0 Kit (E69), I²C, galvanisch getrennt | [unten](#leitwert-ec) |
| Füllstand | Ja, 2 Pegelpunkte | 2× optischer Sensor DFRobot SEN0205 (gewählt 22.10.2026) | [unten](#füllstand) |
| Leckage | Ja, 1× (E79) | Adafruit 4965 im Boden des Rucksacks | [02](02_hardware.md) |
| Umgebungslicht | Ja | VEML7700, Modul Adafruit 4162 (E93) | [02](02_hardware.md) |
| Lüfterdrehzahl | Ja | Tacho-Signal des Noctua | [02](02_hardware.md) |
| Kühlkörpertemperatur | Ja (ab Stufe 3) | DS18B20 am Kühlkörper, am 1-Wire-Bus von Nr. 2 (entschieden 22.10.2026) | [02](02_hardware.md) |
| Strom von Nebler und Umwälzpumpe | Ja, 2× (E109) | INA219-Module (Adafruit 904) in den Zuleitungen, U13 und U14 | [02](02_hardware.md) |
| **pH** | **Nein** | **Wöchentlich manuell mit externem Messgerät**, Wert als Eintrag auf der Plattform | [unten](#ph-wert) |

## Schnittstelle: I²C statt Modbus/RS485 (E34)

- **RS485 mit Modbus-RTU** ist für Industrie, Landwirtschaft und lange Kabelwege gedacht. Sensoren dieser Klasse brauchen typischerweise eine eigene Versorgung (z. B. 10–30 V beim DFRobot SEN0708) und einen RS485-Transceiver am Controller. Am Nano-Becken mit Kabelwegen von wenigen Zentimetern bringt das nichts.
- **I²C** geht direkt an den ESP32, mehrere Sensoren teilen sich zwei Leitungen, und gängige Sensorboards (z. B. Atlas Scientific EZO) unterstützen es.
- **Zwei I²C-Busse (E108):** Am ersten hängt nur der MCP23017 mit den Sicherheitssignalen (Füllstand, Leck, Watchdog, Lastschalter). Am zweiten hängen RTC, Lichtsensor, EZO-EC und die beiden Strommesser. Ein hängendes Modul am zweiten Bus kann so die Sicherheitssignale nicht blockieren (E100). Adressen am zweiten Bus: Lichtsensor 0x10, Strommesser 0x40 und 0x41, EZO-EC 0x64, RTC 0x68 ([Verbindungstabelle](../../hardware/verbindungstabelle.md), C04).
- **Analoge Ausgänge** meiden: Der ADC des ESP32 ist ungenau (siehe V2 in [07](07_entscheidungen.md)). Wenn ein Sensor nur analog kann, dann nur mit externem ADC.

## pH-Wert

### Erkenntnis: Die pH-Elektrode ist ein Verschleißteil

Eine pH-Elektrode wird **sicher kaputtgehen**. Die Qualität entscheidet nur, wie oft man kalibrieren muss und wann sie ersetzt werden muss.

**Warum sie altert:** Eine pH-Elektrode besteht aus zwei Halbzellen, der Messelektrode (dünne Glasmembran) und der Referenzelektrode (meist Silber/Silberchlorid in KCl-Elektrolyt, mit einem Diaphragma zum Wasser hin). Gemessen wird die Spannung zwischen beiden. Die Glasmembran wird mit der Zeit träger, der eigentliche Schwachpunkt ist aber fast immer die **Referenzseite**: Das Diaphragma verstopft durch Biofilm, Proteine oder Ausfällungen, und der Elektrolyt verdünnt sich oder wird verunreinigt. In nährstoffreichem, biologisch aktivem Aquarienwasser ist genau das das Hauptproblem.

**Was Kalibrieren leistet:** Es korrigiert den **Offset** (Spannung bei pH 7, ideal 0 mV) und die **Steilheit** (theoretisch 59,16 mV pro pH-Einheit bei 25 °C). Es korrigiert **nicht**: träge Ansprechzeit, verrauschte Werte, Nichtlinearität an den Skalenenden und vor allem nichts in der Zeit *zwischen* zwei Kalibrierungen.

**Gesundheitszustand ablesen:** Offset und Steilheit aus der Kalibrierung *sind* der Zustand der Elektrode.

| Steilheit | Zustand |
|---|---|
| 95–102 % | Neu / gesund |
| 85–95 % | Brauchbar, öfter kalibrieren |
| < 85 % | Ersatz beschaffen |
| < 80 % | Unbrauchbar |

Ein Offset über ±30 mV bei pH 7 deutet auf ein Problem der Referenz hin, selbst wenn die Steilheit noch gut ist.

**Bauarten unterscheiden sich:**
- **Einfach- vs. Doppelkammer-Referenz** (single/double junction): Doppelkammer ist deutlich robuster gegen Vergiftung durch Sulfide und Proteine, im Aquarium ein echter Vorteil.
- **Diaphragma:** Keramik ist Standard, verstopft aber am ehesten. PTFE oder offene Diaphragmen sind unempfindlicher gegen Schmutz, teils aber driftanfälliger.
- **Gelgefüllt vs. nachfüllbar:** Gel ist wartungsfrei, aber Verschleißteil im Wortsinn. Nachfüllbare halten länger, brauchen frisches KCl und aufrechte Einbaulage.
- **ISFET/Feststoff:** Ohne Glasmembran, robust, trocken lagerbar, driften aber trotzdem über die Referenz und sind teurer.

**Realistische Lebensdauer im Aquarium:** gelgefüllte Standardelektrode 6–12 Monate, ordentliche Industriesonde mit Doppelkammer-Referenz eher 18–24 Monate. DFRobot gibt für seine Industriesonde im Dauerbetrieb mehr als ein halbes Jahr an, je nach Wasserqualität.

### Konsequenz: keine pH-Sonde im Gerät (E33)

**pH wird einmal pro Woche manuell mit einem externen Messgerät gemessen.** Der Wert wird als manueller Eintrag auf der Plattform erfasst.

Begründung:
- Eine Dauersonde ist teuer (Kits ca. 65–175 $, im Konzept sogar doppelt plus Isolatorboards) und muss alle 6–24 Monate ersetzt werden.
- Man kann sich trotzdem nicht auf sie verlassen: Um unbemerkte Drift zu erkennen, müsste man ohnehin regelmäßig von Hand gegenprüfen. Dann kann die Handmessung auch gleich die Messung sein.
- Weniger Bauteile im Wasser, keine galvanische Trennung pH ⟷ Leitwert, weniger Kalibrieraufwand.
- Passt zu „Reasonable bleiben“: Der pH-Wert ändert sich in einem eingefahrenen Becken langsam.

### Was die Erkenntnisse für das Handmessgerät bedeuten

Das Handmessgerät hat dieselbe Art Elektrode und altert genauso. Deshalb:
- **Kalibrierwerte mitschreiben** (Steilheit und Offset mit Datum, sofern das Gerät sie anzeigt), z. B. als Eintrag auf der Plattform. Elektroden sterben nicht plötzlich, man sieht die Verschlechterung Monate im Voraus.
- **Gelegentlicher Einpunkt-Check** mit pH-7-Puffer: nicht kalibrieren, nur ablesen.
- **Unabhängige Gegenprobe:** Mit einem KH-Tropfentest lässt sich aus pH und KH der CO2-Gehalt berechnen. Das kann die Plattform übernehmen und ergibt gleichzeitig eine Plausibilitätsprüfung.
- Beim Kauf auf **Doppelkammer-Referenz** und eine **tauschbare Elektrode** achten.

### Folgen für den Rest des Konzepts

| Bereich | Vorher | Jetzt |
|---|---|---|
| CO2-Dosierung | Implizit mit pH als Rückmeldung | **Rein zeitgesteuert**, Menge über das Nadelventil. Keine Rückkopplung |
| Diagnose „CO2-Flasche leer“ | pH sinkt trotz offenem Ventil nicht | **Entfällt auf dem Gerät.** Ersatz offen (siehe [08](08_offene_fragen_und_ideen.md)) |
| Diagnose „CO2-Ventil undicht“ | pH sinkt trotz geschlossenem Ventil | **Entfällt auf dem Gerät** |
| Ausfall „CO2-Ventil bleibt offen“ | Nadelventil, Hauptschalter, pH-Abfall als Indiz | Nur noch **Nadelventil und Hauptschalter**. Die konservative Einstellung des Nadelventils wird damit noch wichtiger |
| Langzeit-Diagnose | Elektrodendrift | Verlauf der wöchentlichen Handmessungen, langsamer Indikator für CO2- oder KH-Änderungen |
| Galvanische Trennung | pH und Leitwert stören sich | Entfällt für pH. Ob das Leitwert-Board trotzdem isoliert werden sollte, ist offen |
| Wartungsanker | Monatlicher pH-Check | Wöchentliche pH-Messung |

**Bewusst akzeptiert:** Das Gerät merkt nicht mehr selbst, wenn die CO2-Flasche leer ist oder zu viel CO2 ins Wasser geht. Eine leere Flasche ist für die Tiere ungefährlich. Gegen Überdosierung schützt weiterhin die passive Drossel (Ebene 3).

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

### Entscheidung: der Klassiker, zwei optische Sensoren auf verschiedenen Höhen (E31)

Arbeitsniveau + Überfüllschutz, dazu Laufzeitgrenzen. Anordnung und Logik stehen in [02](02_hardware.md) und [03](03_firmware_und_betrieb.md). Bewährt, billig, digital, nichts zu kalibrieren. Alternativen, die eher experimentell sind, werden nicht weiter verfolgt.

### Kandidat: DFRobot SEN0205

[Gravity: Photoelectric High Accuracy Liquid Level Sensor (SEN0205, Typ FS-IR02)](https://www.dfrobot.com/product-1470.html), Stand 18. Oktober 2026:

| Eigenschaft | Wert | Bedeutung für uns |
|---|---|---|
| Prinzip | Optisch (Prisma, IR), keine beweglichen Teile | Passt zu „keine beweglichen Teile“ |
| Versorgung | 5 V | Betrieb an 5 V (entschieden 22.10.2026) |
| Ausgang | Digital-Pegel: low < 0,1 V, high > 4,6 V (bei 5 V), bis 12 mA. **Im Wasser High, in Luft Low** | Nicht direkt an 3,3-V-Eingänge. Anpassung über Schottky-Diode und Pull-up, ein abgefallenes Kabel liest dann „nass“ (E92, [Verbindungstabelle](../../hardware/verbindungstabelle.md)) |
| Genauigkeit | ±0,5 mm Schaltpunkt | Mehr als genug |
| Bauform | 28 × 28 mm, PC-Gehäuse, 45 cm Kabel, Wandlerboard dabei | Halterung selbst drucken |
| Temperatur | −25 bis 105 °C | Unkritisch |
| Lebensdauer | Laut Hersteller 50.000 h | Rund 5,7 Jahre Dauerbetrieb |
| Preis | 6,90 $ | Zwei Stück plus Ersatz kosten fast nichts |

**Zu beachten:**
- **Fremdlicht:** Der Hersteller warnt vor hellem Licht und direkter Sonne. Die Beckenleuchte strahlt direkt aufs Wasser → Sensoren beschattet montieren, z. B. in der Filterkammer oder hinter der Rückwand. Am Prototyp mit Licht an und aus testen.
- **Biofilm** auf dem Prisma: siehe [02](02_hardware.md) (Plausibilitätsregel, monatlich abwischen).
- **Spritzwasser und Kondensat** an der Spitze könnten „nass“ vortäuschen, vor allem beim Überfüllsensor über der Wasserlinie bei laufendem Nebler. Am Prototyp prüfen.

### Verworfen: Ultraschall (V23)

Angesehen: [DFRobot URM14 (SEN0358)](https://www.dfrobot.com/product-2173.html), Industrie-Ultraschallsensor, ca. 1 mm Auflösung, 99 $.

Reizvoll wäre ein **kontinuierlicher Pegel** statt zwei Schaltpunkten (Verdunstung in ml pro Tag, Leckerkennung). Trotzdem verworfen:
- **RS485/Modbus und 7–15 V Versorgung:** widerspricht E34.
- **Mindestabstand 10 cm** (Messbereich 10–150 cm): Der Sensor müsste mindestens 10 cm über der Wasseroberfläche hängen. Im Nano-Becken mit Deckel und Landteil kaum unterzubringen.
- **Nebel und Kondensat:** Ein Nebler erzeugt genau die feuchte, tropfende Luft, in der Ultraschall unzuverlässig wird. Tropfen auf dem Schallwandler verfälschen die Messung.
- **Pflanzen, Schwimmblätter, Wellen** an der Oberfläche stören das Echo.
- **Preis:** Etwa das 15-Fache eines optischen Sensors.

Für Verdunstung und Leckerkennung reicht die Zahl und Dauer der Nachfüllvorgänge: Die Pumpe dosiert über die Laufzeit, die nachgefüllte Menge ist also ungefähr bekannt (DC-Motor, zeitbasiert kalibriert, siehe [10](10_aktorik.md)). Zwischen Start- und Stopp-Sensor liegt außerdem ein festes Volumen (ca. 180 ml).

## Leitwert (EC)

### Erkenntnisse

- **Driftet kaum**, weil ihm die Referenzelektrode fehlt. Braucht nur gelegentliche Reinigung. Die Alterungssorge betrifft praktisch nur pH.
- **Zellkonstante K=1** ist richtig für Süßwasser (Leitungswasser, Aquakultur). K=10 ist für Meerwasser und Sole gedacht.
- **Laborsonden sind nicht für den Dauerbetrieb gedacht:** Laut DFRobot-Guide wird die Platinschwarz-Schicht beschädigt, wenn sie lange untergetaucht bleiben. Für 24/7 im Becken braucht es eine **Industriesonde**.
- **Temperaturkompensation ist Pflicht:** Der Leitwert hängt stark von der Temperatur ab. Entweder hat die Sonde einen eigenen Fühler, oder die Firmware rechnet mit den DS18B20-Werten.
- Der Leitwert ist **nicht sicherheitskritisch:** Kein Aktor hängt davon ab, er dient nur der Wasserwechsel-Erinnerung und Trends.
- **Galvanische Trennung** (Sensor und Controller ohne leitende Verbindung, das Signal läuft z. B. über einen Optokoppler): Der ursprüngliche Hauptgrund, die gegenseitige Störung von Leitwert und pH (siehe [Archiv](#archiv-ursprüngliches-ph-konzept)), ist seit E33 und E35 entfallen. Es bleibt ein schwächerer Grund: Pumpe, Heizer, Nebler und später die Rohre des AQ-75C hängen im selben Wasser an der gemeinsamen Masse (E43). Kleine Leckströme oder Störungen über die Masse könnten die Werte verfälschen. Das isolierte Carrier Board von Atlas löst das ohne Zusatzaufwand.
- **Großer Messbereich ist kein Nachteil:** Das EZO-EC misst digital mit automatischer Bereichswahl, die Genauigkeit bezieht sich auf den Messwert. Bei 500 µS/cm sind ±2 % etwa ±10 µS/cm. Das eigene Beckenwasser liegt bei ca. 200–1000 µS/cm, nicht darunter.

### Gewählt: Atlas Scientific Mini Conductivity K 1.0 Kit (E69)

[Mini Conductivity K 1.0 Kit](https://atlas-scientific.com/kits/mini-conductivity-k-1-0-kit/), Stand 26. Oktober 2026. Werte der Sonde aus dem Datenblatt (Mini Conductivity Probe K 1.0, Gen 3):

| Eigenschaft | Wert | Bedeutung für uns |
|---|---|---|
| Lieferumfang | EZO-EC-Schaltung, Mini-Leitwertsonde K 1.0, 3-m-SMA-Verlängerungskabel, elektrisch isoliertes EZO-Carrier-Board | Alles dabei, kein Zusatzbaustein. SMA ist ein verschraubbarer Koaxialstecker |
| Messbereich | 5–200.000 µS/cm | Deckt das eigene Wasser (ca. 200–1000 µS/cm) sicher ab |
| Genauigkeit | ±2 % vom Messwert | Bei 500 µS/cm etwa ±10 µS/cm, für Trends mehr als genug |
| Sonde | Graphit-Elektroden, Lebensdauer ca. 10 Jahre | |
| Dauerbetrieb | Laut Datenblatt dauerhaft vollständig in Süß- oder Salzwasser tauchbar, bis zum SMA-Stecker. Der Stecker selbst muss trocken bleiben (auf der Kit-Seite fehlt dieser Hinweis) | Passt für 24/7 im Becken. Steckverbindungen trocken führen ([02](02_hardware.md)) |
| Temperatur | Kein eingebauter Fühler | Kompensation über DS18B20 Nr. 1, ersatzweise Nr. 2 (E70). Die Firmware schickt den Wert per Befehl ([03](03_firmware_und_betrieb.md)) |
| Schnittstelle | I²C, Standardadresse 0x64 (beim Aufbau prüfen), alternativ UART | Fertiger Wert, keine Umrechnung in der Firmware (E34). Am zweiten I²C-Bus (E108), kein Adresskonflikt mit den anderen Modulen dort. **Kommt im UART-Modus** und wird vor dem Anschluss an den Bus einmal auf I²C umgestellt ([Verbindungstabelle](../../hardware/verbindungstabelle.md), F06) |
| Versorgung | **3,3 V** | Die I²C-Pegel des EZO-Boards folgen seiner Versorgung, und der ESP32 verträgt kein 5 V an den Pins |
| Galvanische Trennung | Durch das isolierte Carrier Board | Schützt vor Störungen über die gemeinsame Masse (siehe Erkenntnisse) |
| Kalibrierung | Speichert das EZO-Board selbst. Zwei Punkte nahe am eigenen Bereich, z. B. 1413 µS/cm und optional 447 µS/cm | Geführt in der Web-App (E54). Welche Lösungen beiliegen: [08](08_offene_fragen_und_ideen.md) |
| Preis | ca. 200 € bei sensorsandprobes.com (Niederlande) | Ob die MwSt. enthalten ist, im Checkout prüfen |

### Verworfen: DFRobot SEN0451 (V49)

War bis 26.10.2026 Favorit: [Gravity: Industrial Analog EC Meter Kit (K=1, IP68)](https://www.dfrobot.com/product-2565.html), ausdrücklich für Dauerbetrieb, PT1000 integriert, 199 $.
- Analoger Ausgang 0–3 V: braucht einen externen ADC (z. B. ADS1115) und für die galvanische Trennung einen Analog-Isolator, der exakt 5,0 V braucht.
- Messbereich 1–2200 µS/cm, praxistauglich 100–2000 µS/cm.
- Mit ADC und Isolator ca. 241 € statt ca. 200 €.

**Ersatzlösung,** falls das Atlas-Kit nicht mehr lieferbar ist: SEN0451 + ADS1115-Modul DFR0553 + Analog-Isolator DFR0504 (Preise und Hinweis zur 5,0-V-Versorgung des Isolators in V49). Das PT1000 der Sonde muss dabei nicht genutzt werden.

Begründung in V49 ([07](07_entscheidungen.md)).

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

Entschieden in E69, verworfen in V49 ([07](07_entscheidungen.md)).

### Entscheidung: nur eine EC-Sonde (E35)

Ursprünglich waren 2× Leitwert vorgesehen. Entschieden für **eine** Sonde:
- Aus Geld- und Platzgründen geht nur eine.
- Der Leitwert ist nicht sicherheitskritisch, kein Aktor hängt daran. Redundanz lohnt sich vor allem bei der Temperatur.
- Die Sonde driftet kaum.
- Zwei EC-Sonden im selben Wasser könnten sich gegenseitig stören (beide schicken Wechselstrom durchs Wasser).

Plausibilität stattdessen: Ein unmöglich schneller Sprung wird erkannt (Plausibilitätsregel), und der Trend lässt sich ab und zu mit einem günstigen Handmessgerät gegenprüfen.

## Temperatur

### Erkenntnisse

- **±0,5 °C beim DS18B20 klingt schlecht, ist aber unkritisch.** Es ist die *Worst-Case*-Toleranz des Chips über den Bereich −10 bis +85 °C. Für die Tiere ist es egal, ob das Becken 22,0 oder 22,4 °C hat. Wichtig sind **Stabilität und Wiederholbarkeit**, und die sind gut. Auflösung: 0,0625 °C bei 12 bit.
- **Der eigentliche Haken:** Die Sicherheitsregel sperrt das Heizen, wenn sich die Fühler um mehr als ca. 1 °C widersprechen. Zwei DS18B20, die je ±0,5 °C danebenliegen, dürfen sich laut Datenblatt aber um bis zu 1,0 °C unterscheiden. Das gäbe Fehlauslösungen. **Lösung:** einmaliger **Offset-Abgleich bei der Inbetriebnahme** (alle Fühler zusammen in dasselbe Wasser, Abweichungen als Korrektur speichern). Danach liegen sie typischerweise wenige Hundertstel auseinander.
- **PT1000 ist bei 22 °C kaum genauer.** Klasse B nach IEC 60751 heißt ±(0,3 + 0,005 · T) °C, bei 22 °C also etwa ±0,41 °C. Die ±0,3 °C von Atlas gelten bei 0 °C. Dazu braucht ein PT1000 eine analoge Auswertung und einen ADC-Kanal.
- **Gemeinsamer 1-Wire-Bus ist ein gemeinsamer Fehlerpunkt:** Hängen beide DS18B20 am selben GPIO, legt ein Kurzschluss oder ein defekter Fühler den Bus lahm und damit beide Werte. Abhilfe: jeder DS18B20 an einem **eigenen GPIO**.
- **Nur ein Messprinzip, gemeinsame Fehler abfangen (E70):** Beide Fühler sind DS18B20 an derselben Versorgung. Nach einem Spannungseinbruch meldet ein DS18B20 genau 85,0 °C (Startwert seines Registers), bei Lesefehlern −127 °C, im ungünstigen Fall beide gleichzeitig. Dann wären sie sich einig, und die Regelung hielte ein normales Becken für zu heiß und würde eventuell kühlen. Deshalb verwirft die Firmware genau diese Werte und jede Messung mit falscher Prüfsumme (CRC) ([03](03_firmware_und_betrieb.md)). Gegen gemeinsames Herausrutschen hilft die getrennte Montage (siehe Ergebnis).
- **Gefälschte DS18B20** sind bei Billigsonden verbreitet und teils ungenauer. Bei bekannten Händlern kaufen.

### Kandidat: 2× DFRobot DS18B20

Bleibt beim DS18B20. Kandidaten (Stand 18. Oktober 2026):

| Modell | Bauform | Genauigkeit | Kabel | Preis | Notiz |
|---|---|---|---|---|---|
| [DFRobot Gravity Waterproof DS18B20 Kit (KIT0021)](https://www.dfrobot.com/product-1354.html) | Edelstahlhülse 6 × 35 mm | ±0,5 °C (−10 bis +85 °C) | 90 cm | 7,50 $ inkl. Adapter mit Pull-up | **Favorit:** Maße bekannt, passt auch neben die Heizhülse |
| [DFRobot Waterproof SMD DS18B20 (SEN0511)](https://www.dfrobot.com/product-2481.html) | Bauform auf der Seite nicht angegeben | ±0,5 °C (laut Datenblatt) | 1 m Silikonkabel | 6,90 $ | Silikonkabel ist flexibler. Maße prüfen |
| [Seeed One Wire Temperature Sensor DS18B20](https://www.seeedstudio.com/One-Wire-Temperature-Sensor-p-1235.html) | Wasserdicht, Maße nicht angegeben | Nicht angegeben | 2 m | 8,99 $ | Kein Vorteil, Kabel unnötig lang |
| [Seeed PT1000 Temperature Sensor](https://www.seeedstudio.com/PT1000-Temperature-Sensor-p-5827.html) | Edelstahl, −50 bis 300 °C | Nicht angegeben | Nicht angegeben | 9,90 $ | Nackte Sonde, braucht eigene Auswertung |
| [Atlas Scientific Surveyor Analog Temperature Kit (KIT-304)](https://atlas-scientific.com/kits/surveyor-rtd-analog-kit/) | Klasse-B-Platin-RTD (PT1000) | ±0,3 °C (bei 0 °C) | – | 29,99 $ | Analog. Bei 22 °C kaum genauer als DS18B20, ein dritter Wert wird nicht gebraucht (E70) |

### Ergebnis

| Fühler | Prinzip | Anschluss | Rolle |
|---|---|---|---|
| DS18B20 Nr. 1 | Digital, 1-Wire | Eigener GPIO | Regelung, Temperaturkompensation EC |
| DS18B20 Nr. 2 | Digital, 1-Wire | Eigener GPIO | Redundanz |

Kein dritter Wert, keine 2-aus-3-Logik: Bei Widerspruch oder Ausfall wird das Heizen gesperrt (E70, V50).

**Montage:** Beide Fühler an **verschiedenen Stellen**, beide sicher unter dem niedrigsten Wasserstand (unter dem ATO-Startpunkt). Sonst messen sie gemeinsam Luft, wenn sie zusammen herausrutschen. Nicht direkt neben die Rohre oder den Heizer ([10](10_aktorik.md)). Konkrete Orte und der Vergleich mit einem Referenzthermometer vor dem Einbau: [08](08_offene_fragen_und_ideen.md).

## Archiv: ursprüngliches pH-Konzept

> ⚠️ **VERALTET seit 18. Oktober 2026** durch E33 (keine pH-Sonde im Gerät). Die Textstellen wurden aus den jeweiligen Dokumenten hierher verschoben, damit sie dort nicht stören. Sie gelten nicht mehr und stehen nur zur Nachvollziehbarkeit hier.

**Aus [01_architektur.md](01_architektur.md), Tabelle „Diagnosen“:**
- Kurzfristig, Beispiele: „CO2-Flasche leer, ATO-Timeout, Heizung wirkt nicht“
- Langfristig, Beispiele: „Verdunstungsmuster, Leitwerttrend, Elektrodendrift, Verbrauchsprognosen“

**Aus [02_hardware.md](02_hardware.md):**
- Grundsätze: „Temperatur, Leitwert und pH werden doppelt gemessen. Widersprechen sich zwei Sensoren, geht das System in einen sicheren Zustand.“
- Komponenten:

  | Komponente | Auswahl | Begründung |
  |---|---|---|
  | pH / Leitwert | je 2×, I²C-Boards oder Atlas Scientific EZO mit Isolatorboards | Galvanische Trennung nötig, da die Leitwertmessung die pH-Messung stört; alternativ zeitversetzter Betrieb |

- Wartung Füllstandssensoren: „Die Spitze beim monatlichen pH-Check kurz mitwischen.“

**Aus [03_firmware_und_betrieb.md](03_firmware_und_betrieb.md):**
- Diagnosen kurzfristig:

  | Beobachtung | Mögliche Diagnose | Hinweis |
  |---|---|---|
  | CO2-Ventil lange offen, pH sinkt nicht | CO2-Flasche leer | pH reagiert verzögert → großzügiges Zeitfenster |
  | pH sinkt, obwohl CO2-Ventil zu | Ventil undicht oder Zersetzung im Becken | |

- Diagnosen langfristig:

  | Beobachtung | Mögliche Diagnose | Hinweis |
  |---|---|---|
  | pH-Elektrode driftet | Kalibrierung oder Austausch fällig | |

- Ausfallszenario „CO2-Ventil bleibt offen“, Schutz: „Gedrosselter Durchfluss, Hauptschalter, pH-Abfall als Indiz“
- Regelmäßige Wartung: „Monatlich (beim pH-Check): Prismenspitzen der Füllstandssensoren kurz abwischen“ und „Nach Bedarf: Peristaltikpumpen kalibrieren, pH-Elektroden kalibrieren“

**Aus [04_bedienung_und_alarme.md](04_bedienung_und_alarme.md), Alarmstufen:**
- Erinnerung, Beispiele: „Wasserwechsel fällig, Elektrode kalibrieren“
- Warnung, Beispiele: „Becken wird zu warm, pH driftet, Vorrat wird knapp“

**Aus [06_plattform.md](06_plattform.md):**
- „Langzeit-Diagnosen (Verdunstung, Trends, Verbrauch, Elektrodendrift)“

**Aus [08_offene_fragen_und_ideen.md](08_offene_fragen_und_ideen.md):**
- Firmware: „Zeitfenster der Diagnosen (z. B. wie lange ohne pH-Änderung bis ‚CO2-Flasche leer‘)“
- Früh am Prototyp testen: „Wie schnell reagiert der pH auf CO2 im konkreten Becken? (Für das Diagnose-Zeitfenster.)“
