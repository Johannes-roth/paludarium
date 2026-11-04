---
type: thema
status: aktuell
description: Stromversorgung mit dem externen Netzteil, Strombedarf der 12-V-Schiene und Absicherung jedes Zweigs mit Werten, Bauform und Zusammenspiel mit dem Netzteil.
updated: 2026-11-04
decisions: [E30, E48, E49, E73, E80, E81, E87, E103, E112]
---
# Stromversorgung

## Netzteil

### Warum extern

Ein offenes Industrienetzteil (z. B. Meanwell LRS-200-12) wäre das größte Bauteil im Gerät. Es hat blanke 230-V-Schraubklemmen und müsste berührungssicher eingebaut werden, was effektiv noch mehr Platz kostet. Ein geschlossenes Tischnetzteil („Laptop-Brick“) der Meanwell-GST-Serie bietet dieselbe Qualität:

- kein Gehäusebau, keine offene Netzspannung im Gerät
- liegt unsichtbar hinter dem Schrank, am Becken kommt nur ein dünnes 12-V-Kabel an
- im Defektfall ohne Werkzeug tauschbar

| Modell | Leistung | Maße (ca.) | Wann |
|---|---|---|---|
| GST160A12 | 12 V / 11,5 A | 168 × 62 × 36 mm (etwa halbes Volumen des LRS-200) | Nur mit Lastmanagement (Nebler ⟷ Peltier verriegelt) |
| **GST220A12 (gewählt)** | 12 V / 15 A | 200 × 98 × 39 mm | Ohne Lastmanagement, volle Reserve für alle Fälle |

**Nicht kleiner** als 160 W (etwa die ganz kompakten 100-W-Adapter): Das Peltier allein zieht 6,5 A, und ein dauerhaft an der Belastungsgrenze laufendes Netzteil wird heiß und altert schnell.

### Lastmanagement

Nicht nötig: Das GST220A12 trägt auch den ungünstigsten Fall (siehe „Strombedarf“ unten). Die Verriegelung Nebler ⟷ Peltier bleibt als Reserve in der Firmware (E30).

### Zu beachten

- **DC-Stecker und Buchse (E81):** Standardvariante **GST220A12-R7B**, 4-poliger Power-DIN-Stecker mit Verriegelung, Kabel 4 × 16 AWG (1 m), je zwei Adern pro Pol: Pin 1 und 4 Plus, Pin 2 und 3 Minus `[Datenblatt]`. Am Gerät die Einbaubuchse **Kycon KPJX-PM-4S** (7,5 A pro Kontakt, also 15 A pro Pol), von dort je Pol eine Ader 2,5 mm² zu den Schraubklemmen. Der Knubbel am Kabel vor dem Stecker ist ein Ferritkern gegen Funkstörungen und bleibt dran.
- **Minus liegt auf Schutzleiter:** Laut Datenblatt ist −V mit dem Schutzleiter (FG) des Netzsteckers verbunden. Die Masse des ganzen Geräts ist damit geerdet, die [Verbindungstabelle](connection_table.md) führt das beim Netz `GND`.
- **Verwechslungsschutz durch Beschriftung (E80):** CO2-Ventil, Nebler und Heizer enden alle in einem Hohlstecker, Mistflow und CO2-Ventil nachweislich im selben. Statt verschiedener Steckerformen werden Kabel und Anschlüsse am Gerät eindeutig beschriftet. Vertauscht würde z. B. das CO2-Ventil öffnen, sobald geheizt wird.
- **Kabellänge kurz halten bzw. Querschnitt ausreichend wählen**, damit bei 10 A kein nennenswerter Spannungsabfall entsteht.
- **Keine Hauptsicherung (E49):** Eingangsbuchse, Kabel bis zur Verteilung, Hauptschalter und Leiterbahnen bis zu den Zweigsicherungen werden deshalb für die Strombegrenzung des Netzteils ausgelegt, also für **20 A** (z. B. 2,5 mm², verlötet oder Schraubklemme, keine Stiftleiste). Die Sicherungen sitzen wie im Abschnitt „Absicherung“ beschrieben.
- **Überlastverhalten:** Das GST220A12 schaltet bei 105–135 % Last und bei Kurzschluss in den **Hiccup-Modus**: Es schaltet kurz ab und versucht es dann erneut. Es liefert also höchstens ca. 16–20 A. Folgen siehe „Absicherung“.

### Strombedarf (12-V-Schiene)

*Annahmen: Nebler hinter dem Hauptschalter (E46), Dosierpumpen DFR0523 (E36, E42), Matrix im 5-V-Kreis.*

Höchstwerte je Zweig, gemessen am 12-V-Eingang:

| Zweig | Last | Strom | Sicherung |
|---|---|---|---|
| F1 · 5-V-Kreis | ESP32 (Spitze 0,35 A beim Senden über WLAN), Matrix (Firmware deckelt auf 1 A, ungedeckelt bis 2 A, [led_matrix](display_and_controls/led_matrix.md)), Umwälzpumpe (0,6 A), Rest ca. 0,25 A (Sensoren, Pegelwandler, Watchdog, Piezo). Zusammen bei 5 V: üblich ca. 0,6 A, mit Deckel bis 2,2 A, ohne Deckel bis 3,2 A. Wirkungsgrad des Buck ca. 90 % | üblich 0,3 A, mit Deckel 1,0 A, ohne Deckel 1,5 A | 3 A |
| F2 · Peltier + Lüfter | AQ-75C (75 W laut Typenschild) + Noctua | 6,5 A | 10 A |
| F3 · Heizer | 1–2× Nissō Super Mini 20 W (E71) | 1,7 / 3,3 A | 5 A |
| F4 · Nebler | Mistflow 24 V / 1 A über Boost, mit Wandlerverlust ca. 27 W | 2,2 A | 4 A |
| F5 · Pumpen-Buck | DFR0523: Motor 5 W bei 6 V, Treiber bis 1,8 A (Datenblatt). Pro Pumpe üblich ca. 0,5 A, höchstens 1,0 A | eine 1,0 A, beide 2,0 A | 3,15 A |
| F6 · CO2-Ventil | geschätzt, gemessen wird mit der Prüfliste in [co2](actuators/co2.md) | 0,45 A | 2 A |

| Szenario | Was läuft gleichzeitig | Strom am Netzteil | davon durch den Hauptschalter |
|---|---|---|---|
| **Sommer, ungünstigster Fall** | Peltier, Nebler, CO2, beide Pumpen, 5-V-Kreis ohne Deckel | **ca. 12,7 A** (84 % von 15 A) | ca. 11,2 A |
| Sommer, üblich | Peltier, CO2, 5-V-Kreis mit Deckel, zeitweise Nebler | ca. 8,0 A, mit Nebler 10,2 A | ca. 7,0 / 9,2 A |
| Winter, ungünstigster Fall | 2 Heizer, Nebler, CO2, beide Pumpen, 5-V-Kreis ohne Deckel | ca. 9,5 A | ca. 8,0 A |

- **Heizer und Peltier laufen nie gleichzeitig** (Verriegelung, [control](../software/firmware/control.md)). Peltier-Heizen (Stufe 4) zieht so viel wie Kühlen.
- **Das Netzteil reicht ohne Lastmanagement:** Auch der ungünstigste Fall bleibt unter dem Nennstrom von 15 A (ca. 2,3 A Reserve) und erst recht unter der Überlastgrenze von 105 % (15,75 A). Er ist zudem unwahrscheinlich, denn beide Dosierpumpen laufen selten zur selben Zeit wie eine Nebelsession.
- **Hauptschalter (SUP53P06-20-E3, E112):** Bis Prio 4 fließen höchstens ca. 5 A, das sind ca. 0,7 W, ohne Kühlkörper ca. 40 K über der Gehäuseluft. Bei 11,2 A (ab Prio 6, warmes Bauteil ca. 30 mΩ) wären es ca. 3,7 W, das geht nur mit Kühlkörper. Vor Prio 6 neu entscheiden ([open_questions](../project/open_questions.md), [watchdog_main_switch](watchdog_main_switch.md)).
- **Die Kühlung kommt erst später, wird aber von Anfang an eingeplant:** Netzteil, Eingangsbuchse, Sicherungen (10-A-Platz) und Leitungen werden auf den vollen Ausbau ausgelegt.
- **Bestätigt durch die Typenschilder** ([mister](actuators/mister.md), [circulation_pump](actuators/circulation_pump.md), [cooling](actuators/cooling.md)): Mistflow 24 V / höchstens 1 A, Umwälzpumpe 5 V / höchstens 3 W, AQ-75C 75 W. Den Mistflow muss man nicht nachmessen (E73).
- **Gemessen wird mit den Prüflisten der Bauteile:** Strom der Matrix in [led_matrix](display_and_controls/led_matrix.md#prüfliste-am-modul), Spulenstrom des CO2-Ventils in [co2](actuators/co2.md#am-set-prüfen), Strom des Peltier in [cooling](actuators/cooling.md#plan).

## Absicherung

### Wozu

Der Hauptzweck ist **Brandschutz:** Bei einem Kurzschluss fließt so viel Strom, dass ein Kabel heiß wird und die Isolierung schmilzt. Die Sicherung trennt vorher. Sie schützt die Leitung **hinter** sich, deshalb ist es normal, dass alle Sicherungen an einem Ort sitzen.

Dass der Rest weiterläuft, ist ein Nebeneffekt. Er hilft bei Fehlern, die auf einen Zweig beschränkt sind: ein defektes Bauteil (MOSFET, Peltier, blockierter Pumpenmotor) oder ein nasses bzw. gequetschtes Kabel **außerhalb** des Gehäuses (CO2-Ventil, Pumpen, Heizer). Das gilt auch für die 5-V-Abgänge (E103): Umwälzpumpe und Matrix haben eigene Sicherungen (F7, F8), die Sensoren je 47 Ω in der Versorgung. So nimmt ein nasses Kabel dort nicht ESP32, Watchdog und Alarm mit. Läuft Wasser ins Gehäuse selbst, ist ohnehin alles betroffen.

### Reihenfolge

```
Eingangsbuchse (Leitungen bis hier und bis zu den Zweigsicherungen für 20 A)
   ├─ F1  3 A ──► 5-V-Buck (immer an: ESP32, Watchdog, Sensorik)
   │               ├─ F7 1 A F ──► U14 → D4184 (Pull-up = Grundzustand an, E58) ► Umwälzpumpe
   │               └─ F8 2,5 A F ► Matrix
   └─ Hauptschalter SUP53P06-20-E3
         ├─ F2 10 A ──► D4184 (Stufe 3), BTS7960 (ab Stufe 4) → Peltier + Lüfter
         ├─ F3  5 A ──► D4184 → Heizer (1–2×)
         ├─ F4  4 A ──► U13 → D4184 → Boost 24 V → Nebler
         ├─ F5  3 A ──► Pumpen-Buck → ATO / Dünger
         └─ F6  2 A ──► D4184 → CO2-Ventil
```

Die Zweigsicherungen müssen **hinter** dem Hauptschalter sitzen. Ein einzelner Schalter kann nicht mehrere getrennt abgesicherte Zweige schalten, ohne dass sie danach wieder zusammenlaufen. Der 5-V-Kreis bleibt immer an und bekommt seine Sicherung deshalb vor dem Hauptschalter. Es sind zwei Gruppen: F1 vor dem Hauptschalter, F2–F6 mit gemeinsamer Einspeisung dahinter. U13 und U14 sind die Strommesser (E109), sie sitzen hinter ihrer Sicherung.

**Keine Hauptsicherung (E49):** Eine Hauptsicherung (z. B. 15 A) an der Eingangsbuchse würde praktisch nie vor dem Netzteil auslösen und nur gegen ein Versagen seiner Schutzschaltung helfen. Feinsicherungen 5 × 20 mm gibt es nur bis etwa 10 A, und für eine einzige Sicherung ein zweites System einzuführen lohnt sich nicht. Stattdessen wird alles vor den Zweigsicherungen für 20 A ausgelegt. **Folge:** Wird später ein stärkeres Netzteil angeschlossen, muss eine Hauptsicherung nachgerüstet werden.

### Werte

| Sicherung | Zweig | Last | Wert | Auslastung |
|---|---|---|---|---|
| F1 | 5-V-Buck | üblich ca. 0,3 A, mit Matrix-Deckel bis 1,0 A, ohne Deckel bis 1,5 A | 3 A (bzw. 3,15 A) | bis 50 % |
| F2 | Peltier + Lüfter | 6,5 A | 10 A | 65 % |
| F3 | Heizer | 1,7 A (einer), 3,3 A (zwei) | 5 A | 33–67 % |
| F4 | Nebler | ca. 2,2 A | 4 A | 55 % |
| F5 | Pumpen-Buck | eine Pumpe bis 1,0 A, beide bis 2,0 A | 3 A (bzw. 3,15 A) | bis 67 % |
| F6 | CO2-Ventil | ca. 0,45 A | 2 A (nach Messung ggf. 1 A) | |
| F7 | Umwälzpumpe (5-V-Seite) | bis 0,6 A | 1 A flink | 60 % |
| F8 | Matrix (5-V-Seite) | gedeckelt 1 A, höchstens 2 A | 2,5 A flink | 40–80 % |

- **F1 hat 3 A:** Der Buck ist auf 5,5 A ausgelegt, bei voller Matrix plus Rest wären 2 A zu knapp.
- **3 A oder 3,15 A:** Feinsicherungen 5 × 20 mm gibt es in beiden Werten, im Sortiment meist 3,15 A. Beide passen für F1 und F5.
- **F4 hat 4 A statt 3 A** wegen des Einschaltstroms des Boost und des warmen Gehäuses. Gerechnet mit den vollen 1 A des Mistflow, eine Messung ist nicht nötig (E73).
- **Leitungen passend zur Sicherung davor:** 10 A mit 1,5 mm², 2–5 A mit 0,5–0,75 mm². Alles vor den Zweigsicherungen für 20 A (siehe oben).

### Bauform (E49)

- **Feinsicherungen 5 × 20 mm**, die kleinen Glasröhrchen, für alle acht Sicherungen. Ein einziges System, überall erhältlich (Reichelt, Conrad, Amazon, Baumarkt), Ersatz als Sortimentskasten. Bewusst kein Kfz-Flachsicherungssystem.
- **Träge** Varianten (Aufdruck „T“), weil Wandler, Boost und Motoren beim Einschalten kurz mehr Strom ziehen. Eine flinke Sicherung würde dabei grundlos auslösen.
- **Platinenhalter zum Einlöten, mit Schutzkappe**, damit nichts blank liegt. Die Sicherung selbst lässt sich ohne Werkzeug tauschen.
- **Raster:** Kein 5 × 20-Platinenhalter liegt exakt im 2,54-mm-Raster. Sie passen trotzdem, weil die Löcher etwas Spiel haben. Fotos von BLX-A-Haltern auf Lochraster ([BC Robotics](https://bc-robotics.com/shop/5mm-x-20mm-breadboard-fuse-holder/)) bestätigen das. Je kleiner die Abweichung, desto leichter sitzt der Halter.
- **Halter (E49): ein Typ für alle acht Plätze, 5 × 20 Printmontage, Rastermaß 15 mm, 10 A, mit Haube.** Bestellt ist der **Würth WR-FSH 696106003002** mit Haube 696122003001 (laut Würth 20 A nach UL, 6,3 A nach VDE, [Bestellliste](order_list.md)). Ersatz: [Wittko](https://wittko.eu/product-10-stueck-sicherungshalter-5x20mm-fuer-printmontage-rm-15-mm-10-a-250-v) (10 Stück wenige Euro). 15 mm liegt nur ca. 0,24 mm neben 6 Löchern (15,24 mm), die geringste Abweichung aller gefundenen Halter.
  - **Alternative:** **BLX-A** (Rastermaß 22,3 mm, ca. 0,56 mm neben 9 Löchern), mit einrastender Kappe, auf Lochraster erprobt. Angaben zur Belastbarkeit widersprechen sich: Hersteller XFCN (über LCSC) 10 A, BC Robotics 6 A.
  - **Zu 10 A:** Nach europäischer Norm gehen 5 × 20-Sicherungen nur bis 6,3 A, deshalb nennen Halter oft „10 A, VDE 6,3 A“. Die 10 A gelten nach UL. Für F2 (Peltier, ca. 6,5 A Dauerstrom) eine **10-A-Sicherung träge nach UL** (meist Keramik) nehmen. Ob der Halter dabei kühl bleibt, wird im Betrieb geprüft ([open_questions](../project/open_questions.md), „F2 im Betrieb prüfen“).
  - F2 wird erst gebraucht, wenn das Peltier kommt (vor dem Sommer).
- Ein Satz Ersatzsicherungen in allen Werten liegt im oder am Gerät.

### Zusammenspiel mit dem Netzteil (Hiccup-Modus)

Das GST220A12 liefert höchstens ca. 16–20 A und schaltet dann kurz ab (siehe „Netzteil“). Daraus folgt:

- **Kleine Zweige (F3–F6, F1):** Bei einem Kurzschluss fließt ein Vielfaches des Nennwerts, die Sicherung brennt sofort durch. Der Rest läuft weiter.
- **Peltier-Zweig (F2, 10 A):** Hier fließt nur das 1,5- bis 2-fache. Das Netzteil geht vermutlich in den Hiccup-Modus, bevor die Sicherung auslöst. Dann startet **das ganze Gerät** kurz neu, auch der 5-V-Kreis. Das ist harmlos, weil der Hauptschalter beim Neustart aus ist und sich das Netzteil erholt. Ein anderes Netzteil würde daran kaum etwas ändern.
- **Firmware:** Gibt der ESP32 nach dem Neustart wieder frei, kommt ein dauerhafter Kurzschluss zurück, und es entsteht eine Schleife, die der Watchdog nicht zählt. Der ESP32 muss sie selbst erkennen und nach einigen Versuchen sperren (E48, Ablauf in [watchdog_main_switch](watchdog_main_switch.md#sonderfall-neustart-durch-kurzschluss), Test in [open_questions](../project/open_questions.md)).

### Sanftes Einschalten des Hauptschalters

Hinter dem Hauptschalter hängen die Eingangskondensatoren von H-Brücke, Pumpen-Buck und Boost. Schaltet der Hauptschalter schlagartig ein, laden sie sich mit einem kräftigen Stromstoß auf, den das Netzteil für einen Kurzschluss halten könnte. Deshalb schaltet der Hauptschalter **langsam** ein (Kondensatoren am Gate, Anstieg ca. 16 V pro ms, E87). Ein Puffer-Elko (1000 µF) auf der 12-V-Schiene sitzt **vor** dem Hauptschalter. Erklärung in [watchdog_main_switch](watchdog_main_switch.md), Werte in der [Verbindungstabelle](connection_table.md).
