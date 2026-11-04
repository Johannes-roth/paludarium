---
type: thema
status: aktuell
description: Leitwert (EC) mit dem Atlas Scientific Mini Conductivity K 1.0 Kit, die Erkenntnisse dazu und warum es nur eine Sonde gibt.
updated: 2026-11-04
decisions: [E35, E69]
---
# Leitwert (EC)

## Erkenntnisse

- **Driftet kaum**, weil ihm die Referenzelektrode fehlt. Braucht nur gelegentliche Reinigung. Die Alterungssorge betrifft praktisch nur pH.
- **Zellkonstante K=1** ist richtig für Süßwasser (Leitungswasser, Aquakultur). K=10 ist für Meerwasser und Sole gedacht.
- **Laborsonden sind nicht für den Dauerbetrieb gedacht:** Laut DFRobot-Guide wird die Platinschwarz-Schicht beschädigt, wenn sie lange untergetaucht bleiben. Für 24/7 im Becken braucht es eine **Industriesonde**.
- **Temperaturkompensation ist Pflicht:** Der Leitwert hängt stark von der Temperatur ab. Entweder hat die Sonde einen eigenen Fühler, oder die Firmware rechnet mit den DS18B20-Werten.
- Der Leitwert ist **nicht sicherheitskritisch:** Kein Aktor hängt davon ab, er dient nur der Wasserwechsel-Erinnerung und Trends.
- **Galvanische Trennung** (Sensor und Controller ohne leitende Verbindung, das Signal läuft z. B. über einen Optokoppler): Eine gegenseitige Störung von Leitwert und pH gibt es nicht, weil es keine pH-Sonde und nur eine EC-Sonde gibt (E33, E35). Der Grund ist ein anderer: Pumpe, Heizer, Nebler und später die Rohre des AQ-75C hängen im selben Wasser an der gemeinsamen Masse (E43). Kleine Leckströme oder Störungen über die Masse könnten die Werte verfälschen. Das isolierte Carrier Board von Atlas löst das ohne Zusatzaufwand.
- **Großer Messbereich ist kein Nachteil:** Das EZO-EC misst digital mit automatischer Bereichswahl, die Genauigkeit bezieht sich auf den Messwert. Bei 500 µS/cm sind ±2 % etwa ±10 µS/cm. Das eigene Beckenwasser liegt bei ca. 200–1000 µS/cm, nicht darunter.

## Gewählt: Atlas Scientific Mini Conductivity K 1.0 Kit (E69)

[Mini Conductivity K 1.0 Kit](https://atlas-scientific.com/kits/mini-conductivity-k-1-0-kit/), Stand 26. Oktober 2026. Werte der Sonde aus dem Datenblatt (Mini Conductivity Probe K 1.0, Gen 3):

| Eigenschaft | Wert | Bedeutung für uns |
|---|---|---|
| Lieferumfang | EZO-EC-Schaltung, Mini-Leitwertsonde K 1.0, 3-m-SMA-Verlängerungskabel, elektrisch isoliertes EZO-Carrier-Board | Alles dabei, kein Zusatzbaustein. SMA ist ein verschraubbarer Koaxialstecker |
| Messbereich | 5–200.000 µS/cm | Deckt das eigene Wasser (ca. 200–1000 µS/cm) sicher ab |
| Genauigkeit | ±2 % vom Messwert | Bei 500 µS/cm etwa ±10 µS/cm, für Trends mehr als genug |
| Sonde | Graphit-Elektroden, Lebensdauer ca. 10 Jahre | |
| Dauerbetrieb | Laut Datenblatt dauerhaft vollständig in Süß- oder Salzwasser tauchbar, bis zum SMA-Stecker. Der Stecker selbst muss trocken bleiben (auf der Kit-Seite fehlt dieser Hinweis) | Passt für 24/7 im Becken. Steckverbindungen trocken führen ([enclosure](../../industrial_design/enclosure.md)) |
| Temperatur | Kein eingebauter Fühler | Kompensation über DS18B20 Nr. 1, ersatzweise Nr. 2 (E70). Die Firmware schickt den Wert per Befehl ([control](../../software/firmware/control.md)) |
| Schnittstelle | I²C, Standardadresse 0x64 (beim Aufbau prüfen), alternativ UART | Fertiger Wert, keine Umrechnung in der Firmware (E34). Am zweiten I²C-Bus (E108), kein Adresskonflikt mit den anderen Modulen dort. **Kommt im UART-Modus** und wird vor dem Anschluss an den Bus einmal auf I²C umgestellt ([Verbindungstabelle](../connection_table.md), F06) |
| Versorgung | **3,3 V** | Die I²C-Pegel des EZO-Boards folgen seiner Versorgung, und der ESP32 verträgt kein 5 V an den Pins |
| Galvanische Trennung | Durch das isolierte Carrier Board | Schützt vor Störungen über die gemeinsame Masse (siehe Erkenntnisse) |
| Kalibrierung | Speichert das EZO-Board selbst. Zwei Punkte nahe am eigenen Bereich, z. B. 1413 µS/cm und optional 447 µS/cm | Geführt in der Web-App (E54). Eine Kalibrierlösung ist vorhanden ([Bestellliste](../order_list.md), „Schon vorhanden“) |
| Preis | ca. 200 € bei sensorsandprobes.com (Niederlande) | Ob die MwSt. enthalten ist, im Checkout prüfen |

**Ersatzlösung,** falls das Atlas-Kit nicht mehr lieferbar ist: SEN0451 + ADS1115-Modul DFR0553 + Analog-Isolator DFR0504 (Preise und Hinweis zur 5,0-V-Versorgung des Isolators in V49). Das PT1000 der Sonde muss dabei nicht genutzt werden.

Die verworfene DFRobot-Lösung (V49), die angesehenen EC-Sensoren und der Vergleich zwischen Atlas und DFRobot stehen im [Archiv](../../archive/09_sensorik_recherche.md#leitwert-ec).

## Entscheidung: nur eine EC-Sonde (E35)

Es gibt **eine** Sonde, nicht zwei:
- Aus Geld- und Platzgründen geht nur eine.
- Der Leitwert ist nicht sicherheitskritisch, kein Aktor hängt daran. Redundanz lohnt sich vor allem bei der Temperatur.
- Die Sonde driftet kaum.
- Zwei EC-Sonden im selben Wasser könnten sich gegenseitig stören (beide schicken Wechselstrom durchs Wasser).

Plausibilität stattdessen: Ein unmöglich schneller Sprung wird erkannt (Plausibilitätsregel), und der Trend lässt sich ab und zu mit einem günstigen Handmessgerät gegenprüfen.
