# 02 · Hardware

*Stand: 28. Oktober 2026. Steckerregel ergänzt (E99). Aus der Ausfallanalyse ([hardware/ausfallanalyse.md](../../hardware/ausfallanalyse.md)): F7 und F8 (flink) für Umwälzpumpe und Matrix (E103), Rückmeldungen am MCP23017 (E101, E102), zweiter I²C-Bus als erste Verwendung freier Pins (E100). Davor am selben Tag: Verbindungstabelle angelegt ([hardware/verbindungstabelle.md](../../hardware/verbindungstabelle.md)): Pinzuordnung und alle Werte stehen jetzt dort (E86–E98), die Pin-Bilanz hier ist nur noch eine Zusammenfassung. Strom-Szenarien neu gerechnet, Abschnitt Lastmanagement gekürzt. Dosierpumpen high-side (E96), Umwälzpumpe mit Pull-up auf 5 V (E95), Füllstand mit Schottky-Diode (E92), Lichtsensor-Modul (E93). Vorher 27.10.: Bauform „Rucksack“ hinter dem Becken (E78), Leckagesensor Adafruit 4965 im Rucksackboden (E79), Hinweise zum Gehäuse angepasst. Hauptschalter: IPP120P04P4L-03 ohne Kühlkörper statt IRF4905 (E77). Watchdog mit eigenem 3,3-V-Regler (E74), zwei Pins am MCP23017 für Rückmeldung und Freigabe des Watchdogs (E75). Boost-Wandler gewählt: Pololu U3V50F24 (E73, V53), Hinweis zur geschalteten Masse der D4184-Lasten. Heizung: fertiger 12-V-Heizer statt selbst gebauter Heizpatrone (E71, V51, V52), Details jetzt in [19](19_heizung.md). Verwechslungsschutz der Ausgänge durch Beschriftung (E80). Netzteil-Anschluss R7B mit Einbaubuchse KPJX-PM-4S (E81). BC547 statt 2N7000 (E82). MCP23017 an 3,3 V (E83). RTC DFR0821 mit DS3232, Freilaufdiode 1N4007 (E84). Piezo zunächst an 5 V (E85). Vorher 26.10.: Encoder auf der Oberseite des Gehäuses (E67), Modell gewählt (E68). Leitwertsensor Atlas (E69), externer ADC entfällt, Temperatur nur zweifach (E70).*

## Grundsätze

- **Keine beweglichen Teile, keine mechanischen Relais.** Alle Lasten werden über MOSFETs geschaltet: kein Klackern, kein Kontaktverschleiß. Einzige bewegte Komponente ist der drehzahlgeregelte Lüfter.
- **Redundanz dort, wo sie sinnvoll ist.** Die Temperatur wird doppelt gemessen (2× DS18B20, E70). Widersprechen sich die Sensoren, geht das System in einen sicheren Zustand. Der Leitwert wird nur **einmal** gemessen, er ist nicht sicherheitskritisch (E35). Beim Wasserstand gibt es stattdessen zwei Pegelpunkte plus Laufzeitwächter (siehe unten). **pH wird nicht im Gerät gemessen**, sondern wöchentlich manuell (siehe [09_sensorik.md](09_sensorik.md)).
- **Sensoren digital anbinden, bevorzugt I²C.** Kein Modbus/RS485, analoge Ausgänge nur mit externem ADC (siehe [09](09_sensorik.md)).
- **Eine Spannungsquelle für alles.** Ein externes 12-V-Tischnetzteil, Nebenspannungen per DC-DC-Wandler im Gerät. Am Becken kommt nur ein 12-V-Kabel an, keine Netzspannung im Gerät.
- **Peltier mit H-Brücke** kühlt im Sommer und heizt im Winter. Bei kleiner Temperaturdifferenz (Raum ca. 18 °C, Becken 22 °C) arbeitet es beim Heizen als Wärmepumpe mit Wirkungsgrad über 1.
- **Sichere Grundzustände in Hardware.** Jedes MOSFET-Gate hat einen Pull-down-Widerstand, bei den D4184-Modulen direkt an der Eingangsklemme (E94). Solange der Controller nichts aktiv sagt (Boot, Absturz, Reset), sind alle Lasten aus. Lasten nur an Pins, die beim Booten nicht nach High zucken und keinen Pull-up haben (keine Strapping- oder UART-Pins, E89). **Einzige Ausnahme: die Umwälzpumpe.** Ihr Gate hat einen Pull-up auf 5 V, ohne aktives Signal läuft sie (E58, E95).
- **Sicherer Zustand pro Aktor:** Heizung aus · CO2-Ventil zu · ATO- und Dünger-Pumpe aus · Nebler aus · **Umwälzpumpe an** (am immer laufenden 5-V-Kreis vor dem Hauptschalter, läuft auch ohne Controller; nur die Wartung schaltet sie aktiv ab, E58).
- **Externer Watchdog + Hauptschalter** vor allen kritischen Lasten und dem Nebler (E43–E46). Details in [14_watchdog_hauptschalter.md](14_watchdog_hauptschalter.md).
- **Jeder Zweig einzeln abgesichert**, die Zweigsicherungen sitzen hinter dem Hauptschalter (E48, siehe Abschnitt „Absicherung“).
- **Schutz gegen Wasser durch die Konstruktion (E78):** Die Elektronik sitzt im Rucksack neben dem Becken und teilweise unter der Wasserlinie. Dichte Brücke, Rinne, Pumpen ganz unten, Schlitze im Boden (siehe „Gehäuse und Kabelführung“), dazu der Leckagesensor im Rucksackboden (E79). Kabel mit Tropfschlaufen.

## Komponenten

| Komponente | Auswahl | Begründung |
|---|---|---|
| Netzteil | **Meanwell GST220A12-R7B** (12 V / 15 A, Stecker und Buchse E81), externes Tischnetzteil (entschieden 22.10.2026, E29) | Geschlossener Block mit Kaltgerätekabel und DC-Stecker: kein Gehäusebau, keine offene Netzspannung, liegt unsichtbar hinter dem Schrank. Volle Reserve ohne Lastmanagement, auch für die noch unbekannte Last der Matrix. Schützt sich bei Überlast und Kurzschluss selbst (Hiccup-Modus). Details siehe unten |
| Controller | **ESP32-S3-DevKitC-1-N8R2** (Modul ESP32-S3-WROOM-1-N8R2: 8 MB Flash, 2 MB PSRAM, beides Quad-SPI), E4, E41 | Firmware muss selbst Matter-Gerät sein. 8 MB Flash reichen für Matter mit zwei OTA-Partitionen, 2 MB PSRAM als Reserve. **Quad statt Octal:** GPIO35–37 bleiben frei, Pins sind der eigentliche Engpass (siehe Pin-Bilanz). Keine SD-Karte, Hardware-Watchdog, Neustart in unter einer Sekunde, zwei Kerne, parallele DMA-Ausgabe für die LED-Matrix |
| Externer Watchdog | **ATtiny85** (DIP-8, im IC-Sockel), mit eigener ISP-Steckleiste (gewählt 22.10.2026, E44) und **eigenem 3,3-V-Regler MCP1702-3302E/TO** am 5-V-Kreis (E74) | Totmannschaltung: Bleibt das Lebenszeichen des ESP32 aus, nimmt er die Freigabe für den Hauptschalter weg und startet den ESP32 neu. Frei wählbare Schonfrist nach dem Start, zählt nur Pulse, zählt Neustarts selbst. Vom ESP32 aus nicht programmierbar. Details in [14](14_watchdog_hauptschalter.md) |
| Hauptschalter | **Infineon IPP120P04P4L-03** (P-Kanal-MOSFET, TO-220) auf der **Plus-Seite** (high-side), ohne Kühlkörper, Pull-up am Gate, eingeschaltet über **2× BC547 in Reihe** (gewählt 22.10.2026, E43, Typ seit 27.10.2026, E77, Transistoren E82) | Standardmäßig aus (fail-safe), nur ein, wenn ESP32 **und** Watchdog zustimmen. Zwei Schalter in Reihe (Hauptschalter + Schalter der Last) → schützt auch gegen einen durchlegierten MOSFET. High-side, damit die gemeinsame Masse erhalten bleibt. Schaltet **sanft** ein (E87, siehe „Absicherung“). Details in [14](14_watchdog_hauptschalter.md), Werte in der [Verbindungstabelle](../../hardware/verbindungstabelle.md) |
| RTC | **DFRobot Fermion DFR0821 mit DS3232** (E84, vorher DS3231 gewählt 22.10.2026): I²C, temperaturkompensierter Quarz (±3,5 ppm über −40 bis 85 °C), 22,5 × 21 mm, Knopfzelle **CR1220** (nicht im Lieferumfang), **Versorgung 3,3 V** (die Pull-ups des Moduls hängen an seiner Versorgung, E83) | Zeitstempel und Zeitpläne auch ohne Netz. Zusätzlich **236 Byte Speicher, den die Knopfzelle erhält**: nutzt sich nicht ab wie Flash und übersteht Stromausfälle, z. B. für den Wartungszustand und den Vermerk „Freigabe läuft“ ([08](08_offene_fragen_und_ideen.md)). Keine Ladeschaltung laut Schaltplan, die Knopfzelle hängt nur an VBAT. Software wie DS3231 |
| Sicherungen | **8 Feinsicherungen 5 × 20 mm, träge („T“), nur F7 und F8 flink („F“, E103)**, in Platinenhaltern mit Schutzkappe (E48, E49): F1 5-V-Kreis 3 A vor dem Hauptschalter, F2–F6 je Zweig dahinter, F7 und F8 auf der 5-V-Seite für Umwälzpumpe und Matrix (E103). **Keine Hauptsicherung** (das Netzteil begrenzt selbst). Halter: ein Typ für alle, **5 × 20 Printmontage RM 15 mm, 10 A, mit Haube** (Alternative BLX-A) | Hauptzweck ist Brandschutz: Ein Kurzschluss soll kein Kabel überhitzen. Nebeneffekt: Ein Fehler in einem Zweig (defektes Bauteil, nasses oder gequetschtes Kabel außerhalb des Gehäuses) legt nicht das ganze Gerät lahm. Werte und Reihenfolge im Abschnitt „Absicherung“ |
| H-Brücke | BTS7960-Modul (43 A) | Polaritätsumkehr für das Peltier des AQ-75C; stark überdimensioniert = kalt und langlebig |
| MOSFET-Module | D4184 (15 A, Logic-Level), **Bauform mit zwei MOSFETs ohne Optokoppler** (E94), dazu je ein 10-kΩ-Pull-down an der Eingangsklemme | Schaltet bei 3,3-V-GPIO durch, lautlos, verschleißfrei, ein Ersatzteiltyp. Für CO2, Nebler, Heizer, das Peltier in Stufe 3 (E97) und die **Umwälzpumpe** (dort mit Pull-up auf 5 V statt Pull-down, E95). **Nicht** für den Hauptschalter und nicht für die Dosierpumpen: D4184 schalten nur auf der Masse-Seite, und beide haben Signalleitungen ([14](14_watchdog_hauptschalter.md), E96) |
| Buck-Wandler | 12 V → 5 V, **5,5 A**, **Pololu D36V50F5** (gewählt 22.10.2026) (ca. 25 × 25 mm, 7 g) | ESP32, Sensorik, Umwälzpumpe, LED-Matrix. Reserve für die Matrix, deren Verbrauch noch unbekannt ist. Kleiner als viele 3-A-Module. Stabile 5 V für saubere Messwerte |
| Boost-Wandler | 12 V → 24 V fest, **Pololu U3V50F24** (gewählt 27.10.2026, E73) (48 × 15 × 10,5 mm, 7,5 g) | Nur für den Nebler; eingangsseitig per D4184 geschaltet. Schafft bei 12 V Eingang rund 2 A, der Mistflow braucht höchstens 1 A (Original-Netzteil 24 V / 1 A, [12](12_bestand_dooa.md)): doppelte Reserve, bleibt kühl. **ENABLE bleibt unbeschaltet:** Darüber abgeschaltet, gibt der Wandler die Eingangsspannung an den Ausgang durch, der Nebler bekäme dann ca. 11 V. Deshalb wird eingangsseitig geschaltet |
| Nebler | **DOOA Mistflow** (vorhanden), 24 V DC, max. 1 A | Ultraschall, sitzt in Filterkammer 1. Wird vom Boost versorgt, sein eigenes Netzteil entfällt. Eigener Trockenlaufschutz, erwärmt das Wasser leicht, Schwingplatte ist Verschleißteil. Details in [12](12_bestand_dooa.md) |
| Kühlung/Heizung | **DYT AQ-75C** (Peltier-Chiller, 12 V / 75 W), **umgebaut** (E40): Original-Steuerung raus, Peltier direkt an der H-Brücke, Mechanik ins eigene Gehäuse. Kommt erst vor dem Sommer, Phase 1 startet ohne | Kälte über 4 Edelstahlrohre direkt im Beckenwasser (Filterkammer 2), kein Schlauch, keine Pumpe. Details in [10](10_aktorik.md) |
| Heizer | **1–2× Nissō NEW Protect Auto Super Mini 20 W** oder baugleich MINEHO (E71): 12 V DC, 20 W (ca. 1,7 A), fester Thermostat 26 °C ± 2,5 °C, im Durchgang zwischen Filterkammer 1 und 2 | Fertiger Aquarienheizer, läuft direkt an 12 V, keine selbst gebaute Abdichtung. Eigener Thermostat als grobe zweite Grenze. Details, Einbau und Sicherheitsauflagen in [19](19_heizung.md) |
| Lüfter | Noctua, ersetzt den Originallüfter des AQ-75C. Bei 120 mm: **NF-A12x25 PWM** (Größe beim Öffnen prüfen) | Bei 600–800 U/min praktisch unhörbar, PWM über Hardware-PWM des ESP32. Drehzahlsignal (Tacho) wird überwacht |
| Temperatur | 2× DS18B20, wasserdicht, **DFRobot KIT0021** (gewählt 22.10.2026) (Edelstahl 6 × 35 mm, 90 cm, ca. 7,50 $) | **Jeder an einem eigenen GPIO**, damit ein Busfehler nicht beide Werte kostet. Einmaliger Offset-Abgleich bei Inbetriebnahme. Nr. 1 liefert auch die Temperaturkompensation für den Leitwert. An verschiedenen Stellen montiert (E70). Details in [09](09_sensorik.md) |
| Leitwert | **1×** (E35), **Atlas Mini Conductivity K 1.0 Kit** (E69): EZO-EC auf isoliertem Carrier Board, Mini-Sonde K 1.0, ca. 200 € | Dauerbetrieb laut Datenblatt, fertige Werte über I²C, galvanisch getrennt. Versorgung **3,3 V** (I²C-Pegel des ESP32). Details in [09](09_sensorik.md) |
| Kühlkörperfühler | DS18B20 am Kühlkörper des AQ-75C | Regelgröße für den Lüfter, Abschaltung bei Übertemperatur, im Heizbetrieb Schutz vor Kondensat am Kühlkörper ([10](10_aktorik.md)). Ein eventuell vorhandener Thermoschalter des Originals bleibt in Serie |
| I/O-Erweiterung | **MCP23017** (I²C, 16 Ein-/Ausgänge), **an 3,3 V** aus dem Regler des DevKitC, alle Pull-ups an seinen Pins auf 3,3 V (E83) | Die ESP32-Pins reichen sonst nicht (siehe Pin-Bilanz). Nimmt langsame Signale auf: Gates von CO2, Nebler und Peltier (Stufe 3), Abschalten der Umwälzpumpe, die Steuerleitungen der H-Brücke, Füllstand, Leck und den Watchdog. **Fail-safe:** Nach Reset sind alle Pins Eingänge (hochohmig), die Pull-downs halten die Gates aus. Ausnahme Umwälzpumpe: Ihr Pull-up hält sie an (E58, E95). Reset-Pin hängt am Reset des ESP32. Heizer, ATO- und Dünger-Pumpe bleiben direkt am ESP32 (E41). Belegung in der [Verbindungstabelle](../../hardware/verbindungstabelle.md) (E89) |
| pH | **Nicht im Gerät** | Elektrode ist ein Verschleißteil, auf das man sich nicht verlassen kann → wöchentlich mit externem Messgerät (E33, [09](09_sensorik.md)) |
| Füllstand (ATO) | **2× DFRobot SEN0205** (Gravity, Sensorkopf FS-IR02, ±0,5 mm, Polycarbonat), entschieden 22.10.2026 | Kein beweglicher Teil, nichts zu kalibrieren, digitales Signal. **Nur 5 V Versorgung**, Ausgang im Wasser High (über 4,6 V), in Luft Low → je eine Schottky-Diode und ein Pull-up auf 3,3 V, ein abgefallenes Kabel liest „nass“ (E92). Beschattet montieren, Fremdlicht stört. Rolle der zwei Sensoren offen ([08](08_offene_fragen_und_ideen.md)). Details und verworfener Ultraschall in [09](09_sensorik.md) |
| Leckagesensor | **1× Adafruit Simple Water Detection Sensor with Digital Output (4965)** im Boden des Rucksacks (E79), unter den Pumpen, am MCP23017. Ineinander verzahnte Leiterbahnen an einem Transistor, 3–5 V, Ausgang **aktiv High** (nass = High). Versorgung 3,3 V, interner Pull-up des MCP23017 an | Reagiert auf einen Tropfen, auch bei wenig leitendem Osmosewasser. Abgerissenes Signalkabel = Alarm statt Stille (setzt voraus, dass der Sensor trocken kräftig nach GND zieht, am Teil messen), abgerissene Versorgung bleibt stumm, deshalb im Bauteiltest prüfen ([08](08_offene_fragen_und_ideen.md)). Dort sammelt sich alles, was im Gerät ausläuft. Reaktion in [03](03_firmware_und_betrieb.md). Unter dem Becken und am Tankplatz kein verkabelter Sensor (V58), unter dem Becken optional ein Apple-Home-Sensor ([05](05_apple_home.md)) |
| Pumpen | Umwälzung: **Jiayaocheng JYC-D1022** (im Handel „flintronic D1“, Amazon; vorhanden, ersetzt die DOOA-Pumpe, 5 V, 1–3 W, max. 150 L/h, [12](12_bestand_dooa.md)), am 5-V-Kreis **über ein eigenes D4184 mit Pull-up am Gate** (E58). **ATO und Dünger: je eine DFRobot Gravity Digital Peristaltic Pump DFR0523** (E36, E42). Beide an einem gemeinsamen Pumpen-Buck 12 → 5–6 V (**Pololu D36V50F6**, 6 V / 5,5 A, ca. 25 × 25 mm, gewählt 22.10.2026: Die DFR0523 nimmt 5–6 V, ihr Motor ist auf 6 V ausgelegt), **jede Pumpe mit eigenem P-Kanal-MOSFET in der Plus-Leitung** (IPP120P04P4L-03, wie der Hauptschalter, E96) | **Umwälzpumpe:** Lebenserhaltung, deshalb Grundzustand „an“ und vor dem Hauptschalter. Abgeschaltet wird sie nur aktiv im Wartungsmodus, damit sie beim Wasserwechsel nicht trocken läuft. Low-side ist unkritisch, weil sie keine Signalleitung hat. **DFR0523:** Integrierter Treiber, Servo-Signal an je einem GPIO, BPT-Schlauch. High-side geschaltet, weil Signal und Masse am selben Stecker liegen: Eine abgetrennte Masse würde Strom über die Servo-Leitung zurückschicken (E96). Menge zeitbasiert, beim Dünger auf die verwendete Drehzahl kalibrieren. Ein Pumpentyp, ein Ersatzschlauch. Der Buck schafft beide gleichzeitig (2 × 1,8 A). Entkoppelt montieren. Details in [10](10_aktorik.md) |
| CO2-Anlage | **Mini-Einweg-Set mit 12-V-Magnetventil** (bestellt 10/2026): 16-g-Kartuschen (3/8"-24 UNF), Druckminderer mit Nadelventil, Manometer (Flaschendruck, psi), Blasenzähler, separates Rückschlagventil | Klein und unauffällig neben dem 30-cm-Becken, Kartuschen als Massenartikel günstig. Ventilkabel endet in einem Hohlstecker 5,5 × 2,1 mm (gemessen, gleicher Typ wie beim Mistflow), am Gerät eine passende, verwechslungssichere Ausgangsbuchse. Das beiliegende Netzteil wird nicht verwendet. Details in [10](10_aktorik.md) |
| Vorratstanks | 2× Drop-in-Tank aus Acrylglas (Osmosewasser, Dünger) mit Bodenventil aus Nespresso-Ersatzteilen (E37), Standort offen ([08](08_offene_fragen_und_ideen.md)) | Blind herausheben und einsetzen, schließt tropffrei ohne Verriegelung. Details in [11](11_vorratstanks.md) |
| Freilaufdioden | **1N4007** (E84) am CO2-Ventil (an der Ausgangsbuchse im Gerät, Kathode an +12 V) | Induktive Lasten erzeugen beim Abschalten Spannungsspitzen. Die beiden DFR0523 brauchen keine (Treiber integriert) |
| LED-Matrix | **RGB, Houkem P1.25 64 × 32** (E38, bestellt), Revision V1.1 mit **HUB75**. Platine 80 × 60 mm, sichtbare Fläche 80 × 40 mm, Spaltentreiber DP5125F, Zeilentreiber RT5960 (Schieberegister), 1/64 Scan, 5 V über steckbare Buchse | Lokale Anzeige, nur aktiv bei Meldungen oder Bedienung. Zeilen werden per Schieberegister statt Adressdecoder gewählt, deshalb läuft eine Standard-Library voraussichtlich nicht ohne Anpassung. Details in [13](13_led_matrix.md) |
| Pegelwandler | **2× 74HCT245** zwischen ESP32 und Matrix (16 Kanäle: 14 für die Matrix, 2 frei) | Die Treiber auf der Matrix brauchen bei 5 V mindestens 3,5 V als High, der ESP32 liefert 3,3 V. Ob der Eingangspuffer der Matrix (DP2450) 3,3 V sicher erkennt, ist nicht dokumentiert ([13](13_led_matrix.md)). |
| Umgebungslichtsensor | **VEML7700** (I²C, keine zusätzlichen Pins), Modul **Adafruit 4162** an 3,3 V (E93), **unsichtbar hinter der weißen Gehäusewand** wie die Matrix | Automatisches Dimmen der Matrix; prüft nebenbei, ob das Beckenlicht wirklich an ist. Sehr empfindlich, misst deshalb auch hinter dem Diffusor noch. Die Wand schluckt einen festen Anteil des Lichts, das wird einmal kalibriert. **Optisch von der Matrix trennen** (schwarzer Steg oder Schaumstoff), sonst misst er die eigene Anzeige. Zusätzlich misst die Firmware nur, wenn die Matrix dunkel ist |
| Bedienelemente | **Elma E33-VT652-M45T** (gewählt 26.10.2026, E68): mechanischer Encoder mit Taster, 16 Rasten, IP68, auf Trägerplatinchen, auf der Oberseite des Gehäuses (E67). Keine Tasten (E12, E59), Pins für 1–2 Tasten bleiben am MCP23017 reserviert. Details: [17_encoder.md](17_encoder.md) | Drehen bewegt den Fokus, kurz drücken löst aus, kein langer Druck (E59–E61). Pull-ups und RC-Filter auf der Hauptplatine, Auswertung über den Hardware-Zähler (PCNT). Begründung der Modellwahl in E68 |
| Tongeber | **Piezo Murata PKM22EPPH4001-B0** (gewählt 22.10.2026, kein Lautsprecher): passiver Piezo ohne eingebaute Elektronik, Ø 22 × 8,2 mm, Resonanz 4 kHz, 87 dB typisch bei nur ±1,5 V in 10 cm, bis ±15 V belastbar | Passiv, also beliebige Töne, Melodien und Klangfolgen per PWM. Markenbauteil mit Gehäuse und definierter Kennlinie. Betrieb über einen **BC547** (E82, E85) mit Entladewiderstand, weil der Piezo eine Kapazität ist. **Zunächst nur 5 V** (E85), Lautstärke über das Tastverhältnis. **12-V-Stufe als Option:** BC557 schaltet 12 V dazu, Schottky-Diode 1N5819 trennt den 5-V-Pfad, Steuerpin am MCP23017 reserviert. Teile werden mitbestellt, eingebaut nur, wenn der Alarm im Gehäuse zu leise ist oder schlecht klingt. Die 12 V dann **vor** dem Hauptschalter abgreifen (hinter F1, über 100 Ω, E91), damit der Alarm auch bei offenem Hauptschalter laut ist. Weniger Spannung macht ihn leiser, ohne den Klang zu verändern. Am lautesten um 4 kHz, unter ca. 1 kHz leise |

Die **Beckenbeleuchtung** ist nicht Teil des Geräts: Die vorhandene DOOA Sol Stand G hängt mit ihrem Steckernetzteil an einer Matter-Steckdose (siehe [05](05_apple_home.md)). Das Netzteil ist ein LED-Treiber (18–24 V, 0,8 A, vermutlich Konstantstrom), an der Leuchte kommt Gleichspannung an (siehe [12](12_bestand_dooa.md)).

**Becken:** DOOA System Terra 30, ca. 10 L, Filter mit drei Kammern hinter der Rückwand. Laut Hersteller darf es nicht verändert werden (kein Bohren). Sensoren, Heizer und Schläuche werden deshalb in die Filterkammern gelegt oder geklemmt, Schläuche laufen durch die vorhandene Rohröffnung in der Seitenscheibe. Details und Folgen in [12](12_bestand_dooa.md).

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
- **Minus liegt auf Schutzleiter:** Laut Datenblatt ist −V mit dem Schutzleiter (FG) des Netzsteckers verbunden. Die Masse des ganzen Geräts ist damit geerdet. Im Technik-Review in der Verbindungstabelle berücksichtigen ([15](15_review.md)).
- **Verwechslungsschutz durch Beschriftung (E80):** CO2-Ventil, Nebler und Heizer enden alle in einem Hohlstecker, Mistflow und CO2-Ventil nachweislich im selben. Statt verschiedener Steckerformen werden Kabel und Anschlüsse am Gerät eindeutig beschriftet. Vertauscht würde z. B. das CO2-Ventil öffnen, sobald geheizt wird. Gleiches gilt für die Eingangsbuchse, falls sie ebenfalls ein Hohlstecker wird.
- **Kabellänge kurz halten bzw. Querschnitt ausreichend wählen**, damit bei 10 A kein nennenswerter Spannungsabfall entsteht.
- **Keine Hauptsicherung (E49):** Eingangsbuchse, Kabel bis zur Verteilung, Hauptschalter und Leiterbahnen bis zu den Zweigsicherungen werden deshalb für die Strombegrenzung des Netzteils ausgelegt, also für **20 A** (z. B. 2,5 mm², verlötet oder Schraubklemme, keine Stiftleiste). Die Sicherungen sitzen wie im Abschnitt „Absicherung“ beschrieben.
- **Überlastverhalten:** Das GST220A12 schaltet bei 105–135 % Last und bei Kurzschluss in den **Hiccup-Modus**: Es schaltet kurz ab und versucht es dann erneut. Es liefert also höchstens ca. 16–20 A. Folgen siehe „Absicherung“.

### Strombedarf (12-V-Schiene)

*Neu gerechnet am 28.10.2026: Nebler hinter dem Hauptschalter (E46), DFR0523 statt 12-V-Peristaltik (E36, E42), Matrix im 5-V-Kreis.*

Höchstwerte je Zweig, gemessen am 12-V-Eingang:

| Zweig | Last | Strom | Sicherung |
|---|---|---|---|
| F1 · 5-V-Kreis | ESP32 (Spitze 0,35 A beim Senden über WLAN), Matrix (Firmware deckelt auf 1 A, ungedeckelt bis 2 A, [13](13_led_matrix.md)), Umwälzpumpe (0,6 A), Rest ca. 0,25 A (Sensoren, Pegelwandler, Watchdog, Piezo). Zusammen bei 5 V: üblich ca. 0,6 A, mit Deckel bis 2,2 A, ohne Deckel bis 3,2 A. Wirkungsgrad des Buck ca. 90 % | üblich 0,3 A, mit Deckel 1,0 A, ohne Deckel 1,5 A | 3 A |
| F2 · Peltier + Lüfter | AQ-75C (75 W laut Typenschild) + Noctua | 6,5 A | 10 A |
| F3 · Heizer | 1–2× Nissō Super Mini 20 W (E71) | 1,7 / 3,3 A | 5 A |
| F4 · Nebler | Mistflow 24 V / 1 A über Boost, mit Wandlerverlust ca. 27 W | 2,2 A | 4 A |
| F5 · Pumpen-Buck | DFR0523: Motor 5 W bei 6 V, Treiber bis 1,8 A (Datenblatt). Pro Pumpe üblich ca. 0,5 A, höchstens 1,0 A | eine 1,0 A, beide 2,0 A | 3,15 A |
| F6 · CO2-Ventil | geschätzt, nach Ankunft messen | 0,45 A | 2 A |

| Szenario | Was läuft gleichzeitig | Strom am Netzteil | davon durch den Hauptschalter |
|---|---|---|---|
| **Sommer, ungünstigster Fall** | Peltier, Nebler, CO2, beide Pumpen, 5-V-Kreis ohne Deckel | **ca. 12,7 A** (84 % von 15 A) | ca. 11,2 A |
| Sommer, üblich | Peltier, CO2, 5-V-Kreis mit Deckel, zeitweise Nebler | ca. 8,0 A, mit Nebler 10,2 A | ca. 7,0 / 9,2 A |
| Winter, ungünstigster Fall | 2 Heizer, Nebler, CO2, beide Pumpen, 5-V-Kreis ohne Deckel | ca. 9,5 A | ca. 8,0 A |

- **Heizer und Peltier laufen nie gleichzeitig** (Verriegelung, [03](03_firmware_und_betrieb.md)). Peltier-Heizen (Stufe 4) zieht so viel wie Kühlen.
- **Das Netzteil reicht ohne Lastmanagement:** Auch der ungünstigste Fall bleibt unter dem Nennstrom von 15 A (ca. 2,3 A Reserve) und erst recht unter der Überlastgrenze von 105 % (15,75 A). Er ist zudem unwahrscheinlich, denn beide Dosierpumpen laufen selten zur selben Zeit wie eine Nebelsession.
- **Hauptschalter:** Bei 11,2 A und warmem Bauteil (ca. 4,4 mΩ) ca. 0,55 W, ohne Kühlkörper ca. 35 K über der Gehäuseluft. Im üblichen Betrieb (7–9 A) deutlich weniger (E77, [14](14_watchdog_hauptschalter.md)).
- **Die Kühlung kommt erst später, wird aber von Anfang an eingeplant:** Netzteil, Eingangsbuchse, Sicherungen (10-A-Platz) und Leitungen werden auf den vollen Ausbau ausgelegt.
- **Bestätigt durch die Typenschilder** ([12](12_bestand_dooa.md)): Mistflow 24 V / höchstens 1 A, Umwälzpumpe 5 V / höchstens 3 W, AQ-75C 75 W. Den Mistflow muss man nicht nachmessen (E73).
- **Zu messen:** Matrix bei vollem Weiß, typischer Anzeige und kleinster Helligkeit ([13](13_led_matrix.md)), Spulenstrom des CO2-Ventils, Strom des Peltier nach Ankunft des AQ-75C.

## Absicherung

*Stand: 22. Oktober 2026 (E48, E49).*

### Wozu

Der Hauptzweck ist **Brandschutz:** Bei einem Kurzschluss fließt so viel Strom, dass ein Kabel heiß wird und die Isolierung schmilzt. Die Sicherung trennt vorher. Sie schützt die Leitung **hinter** sich, deshalb ist es normal, dass alle Sicherungen an einem Ort sitzen.

Dass der Rest weiterläuft, ist ein Nebeneffekt. Er hilft bei Fehlern, die auf einen Zweig beschränkt sind: ein defektes Bauteil (MOSFET, Peltier, blockierter Pumpenmotor) oder ein nasses bzw. gequetschtes Kabel **außerhalb** des Gehäuses (CO2-Ventil, Pumpen, Heizer). Seit E103 gilt das auch für die 5-V-Abgänge: Umwälzpumpe und Matrix haben eigene Sicherungen (F7, F8), die Sensoren je 47 Ω in der Versorgung. Vorher hätte ein nasses Kabel dort ESP32, Watchdog und Alarm mitgenommen. Läuft Wasser ins Gehäuse selbst, ist ohnehin alles betroffen.

### Reihenfolge

```
Eingangsbuchse (Leitungen bis hier und bis zu den Zweigsicherungen für 20 A)
   ├─ F1  3 A ──► 5-V-Buck (immer an: ESP32, Watchdog, Sensorik)
   │               ├─ F7 1 A F ──► D4184 (Pull-up = Grundzustand an, E58) ► Umwälzpumpe
   │               └─ F8 2,5 A F ► Matrix
   └─ Hauptschalter IPP120P04P4L-03
         ├─ F2 10 A ──► BTS7960 → Peltier + Lüfter
         ├─ F3  5 A ──► D4184 → Heizer (1–2×)
         ├─ F4  4 A ──► D4184 → Boost 24 V → Nebler
         ├─ F5  3 A ──► Pumpen-Buck → ATO / Dünger
         └─ F6  2 A ──► D4184 → CO2-Ventil
```

Die Zweigsicherungen müssen **hinter** dem Hauptschalter sitzen. Ein einzelner Schalter kann nicht mehrere getrennt abgesicherte Zweige schalten, ohne dass sie danach wieder zusammenlaufen. Der 5-V-Kreis bleibt immer an und bekommt seine Sicherung deshalb vor dem Hauptschalter. Es sind zwei Gruppen: F1 vor dem Hauptschalter, F2–F6 mit gemeinsamer Einspeisung dahinter.

**Keine Hauptsicherung (E49):** Ursprünglich war eine Hauptsicherung F0 (15 A) an der Eingangsbuchse geplant. Sie hätte praktisch nie vor dem Netzteil ausgelöst und nur gegen ein Versagen seiner Schutzschaltung geholfen. Feinsicherungen 5 × 20 mm gibt es nur bis etwa 10 A, und für eine einzige Sicherung ein zweites System einzuführen lohnt sich nicht. Stattdessen wird alles vor den Zweigsicherungen für 20 A ausgelegt. **Folge:** Wird später ein stärkeres Netzteil angeschlossen, muss eine Hauptsicherung nachgerüstet werden.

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

- **F1 von 2 auf 3 A** angehoben: Der Buck ist auf 5,5 A ausgelegt, bei voller Matrix plus Rest wäre 2 A zu knapp.
- **3 A oder 3,15 A:** Feinsicherungen 5 × 20 mm gibt es in beiden Werten, im Sortiment meist 3,15 A. Beide passen für F1 und F5.
- **F4 von 3 auf 4 A** angehoben: Einschaltstrom des Boost und warmes Gehäuse. Gerechnet mit den vollen 1 A des Mistflow, eine Messung ist nicht nötig (E73).
- **Leitungen passend zur Sicherung davor:** 10 A mit 1,5 mm², 2–5 A mit 0,5–0,75 mm². Alles vor den Zweigsicherungen für 20 A (siehe oben).

### Bauform (E49)

- **Feinsicherungen 5 × 20 mm**, die kleinen Glasröhrchen, für alle acht Sicherungen. Ein einziges System, überall erhältlich (Reichelt, Conrad, Amazon, Baumarkt), Ersatz als Sortimentskasten. Bewusst kein Kfz-Flachsicherungssystem.
- **Träge** Varianten (Aufdruck „T“), weil Wandler, Boost und Motoren beim Einschalten kurz mehr Strom ziehen. Eine flinke Sicherung würde dabei grundlos auslösen.
- **Platinenhalter zum Einlöten, mit Schutzkappe**, damit nichts blank liegt. Die Sicherung selbst lässt sich ohne Werkzeug tauschen.
- **Raster:** Kein 5 × 20-Platinenhalter liegt exakt im 2,54-mm-Raster. Sie passen trotzdem, weil die Löcher etwas Spiel haben. Fotos von BLX-A-Haltern auf Lochraster ([BC Robotics](https://bc-robotics.com/shop/5mm-x-20mm-breadboard-fuse-holder/)) bestätigen das. Je kleiner die Abweichung, desto leichter sitzt der Halter.
- **Halter (gewählt 22.10.2026, E49): ein Typ für alle sechs Plätze, 5 × 20 Printmontage, Rastermaß 15 mm, 10 A, mit Haube** (z. B. [Wittko](https://wittko.eu/product-10-stueck-sicherungshalter-5x20mm-fuer-printmontage-rm-15-mm-10-a-250-v), 10 Stück wenige Euro). 15 mm liegt nur ca. 0,24 mm neben 6 Löchern (15,24 mm), die geringste Abweichung aller gefundenen Halter.
  - **Alternative:** **BLX-A** (Rastermaß 22,3 mm, ca. 0,56 mm neben 9 Löchern), mit einrastender Kappe, auf Lochraster erprobt. Angaben zur Belastbarkeit widersprechen sich: Hersteller XFCN (über LCSC) 10 A, BC Robotics 6 A.
  - **Zu 10 A:** Nach europäischer Norm gehen 5 × 20-Sicherungen nur bis 6,3 A, deshalb nennen Halter oft „10 A, VDE 6,3 A“. Die 10 A gelten nach UL. Für F2 (Peltier, ca. 6,5 A Dauerstrom) eine **10-A-Sicherung träge nach UL** (meist Keramik) nehmen und den Strom nach Ankunft des AQ-75C messen. Ist der Halter dort spürbar warm, auf einen Markenhalter mit 10 A wechseln (Kandidat Schurter OGN, Beinchen leicht biegen).
  - F2 wird erst gebraucht, wenn das Peltier kommt (vor dem Sommer).
- Ein Satz Ersatzsicherungen in allen Werten liegt im oder am Gerät.

### Zusammenspiel mit dem Netzteil (Hiccup-Modus)

Das GST220A12 liefert höchstens ca. 16–20 A und schaltet dann kurz ab (siehe „Netzteil“). Daraus folgt:

- **Kleine Zweige (F3–F6, F1):** Bei einem Kurzschluss fließt ein Vielfaches des Nennwerts, die Sicherung brennt sofort durch. Der Rest läuft weiter.
- **Peltier-Zweig (F2, 10 A):** Hier fließt nur das 1,5- bis 2-fache. Das Netzteil geht vermutlich in den Hiccup-Modus, bevor die Sicherung auslöst. Dann startet **das ganze Gerät** kurz neu, auch der 5-V-Kreis. Das ist harmlos, weil der Hauptschalter beim Neustart aus ist und sich das Netzteil erholt. Ein anderes Netzteil würde daran kaum etwas ändern.
- **Firmware:** Gibt der ESP32 nach dem Neustart wieder frei, kommt ein dauerhafter Kurzschluss zurück, und es entsteht eine Schleife, die der Watchdog nicht zählt. Der ESP32 muss sie selbst erkennen und nach einigen Versuchen sperren (offener Punkt in [08](08_offene_fragen_und_ideen.md)).

### Sanftes Einschalten des Hauptschalters

Hinter dem Hauptschalter hängen die Eingangskondensatoren von H-Brücke, Pumpen-Buck und Boost. Schaltet der Hauptschalter schlagartig ein, laden sie sich mit einem kräftigen Stromstoß auf, den das Netzteil für einen Kurzschluss halten könnte. Deshalb schaltet der Hauptschalter **langsam** ein (Kondensatoren am Gate, Anstieg ca. 16 V pro ms, E87). Ein Puffer-Elko (1000 µF) auf der 12-V-Schiene sitzt **vor** dem Hauptschalter. Erklärung in [14](14_watchdog_hauptschalter.md), Werte in der [Verbindungstabelle](../../hardware/verbindungstabelle.md).

## Füllstand und ATO

### Prinzip der optischen Sensoren

Kleine Kunststoff- oder Edelstahlkörper (etwa daumennagelgroß, mit M8/M12-Gewinde oder Klebehalter) mit transparenter Prismenspitze. Innen sitzen eine IR-LED und ein Fototransistor. Ist die Spitze in Luft, wird das Licht intern reflektiert; taucht sie ins Wasser, bricht es hinaus und das Signal kippt digital um.

**Gewählt ist der SEN0205** (siehe Komponenten): 5 V Versorgung, Ausgang im Wasser High. Er hängt über eine Schottky-Diode mit Pull-up am MCP23017, ein abgefallenes Kabel liest „nass“ (E92, [Verbindungstabelle](../../hardware/verbindungstabelle.md)).

### Anordnung: zwei Pegelpunkte statt zwei gleicher Sensoren

| Sensor | Höhe | Funktion |
|---|---|---|
| **Sensor 1** | Arbeitsniveau | Meldet „Wasser gesunken“ → Peristaltikpumpe läuft, bis der Sensor wieder nass ist |
| **Sensor 2** | Etwas höher | **Überfüllschutz.** Wird er jemals nass, ist etwas schiefgelaufen → Pumpe hart aus, Alarm |

Dazu kommen in Software eine **maximale Pumplaufzeit pro Nachfüllvorgang und pro Tag** und physikalisch der **begrenzte Vorratsbehälter**. Für die sicherheitskritische Richtung (Überfüllen) gibt es damit vier unabhängige Schichten: Arbeitssensor, Überfüllsensor, Laufzeitwächter, Vorratsvolumen.

> ⚠️ **Offen seit 18.10.2026:** Die Pumpen-Recherche ([10](10_aktorik.md)) nutzt die zwei Sensoren als Start (unten) und Stopp (oben, 3 mm höher, ca. 180 ml dazwischen). Das passt nicht zur Anordnung oben, in der Sensor 2 ein eigener Überfüllschutz ist. Optionen siehe [08](08_offene_fragen_und_ideen.md).

**Aus der Pumpen-Recherche:** Die Sensoren sitzen in einem **Beruhigungsrohr** (gegen Wellen), Signale werden 10–30 s entprellt.

**Einbauort:** Naheliegend sind die Filterkammern des Terra 30 (K2 oder K3). Unter dem Filterdeckel ist es dunkel (kein Fremdlicht) und ruhiger als im vorderen Becken. K1 meiden, dort spritzt der Mistflow. Der Pegel muss außerdem zum Mistflow passen: Dessen Sensor soll ca. 1 cm unter der Oberfläche liegen, und die Pumpe muss immer unter Wasser bleiben ([12](12_bestand_dooa.md)).

### Wartung: Biofilm auf der Prismenspitze

Algen oder Biofilm können irgendwann „dauerhaft nass“ vortäuschen. Dann füllt das System nie nach und der Pegel sinkt unbemerkt. Gegenmittel:
- Die Spitze einmal im Monat bei der wöchentlichen pH-Messung kurz mitwischen.
- Plausibilitätsregel in Software: **„Seit X Tagen kein einziger Nachfüllvorgang → Warnung“**. Bei einem offenen Becken mit Nebler ist „keine Verdunstung“ physikalisch unmöglich.

## Systemschema

```
230 V ──► Meanwell GST (extern, hinter dem Schrank)
                │  12-V-Kabel
                ▼
          Eingangsbuchse ──────────────┬──► F1 3 A ──► Buck 12→5 V (dauerhaft an) ──► ESP32, Sensorik,
                                       │                Matrix, LEDs, RTC, Watchdog (ATtiny85),
                                       │                D4184 (Pull-up = an, E58) ► Umwälzpumpe
                                       │
   ┌──── Hauptschalter IPP120P04P4L-03 (high-side, nur ein wenn ESP32 UND Watchdog zustimmen) ┐
   │                                                                                         │
   ├─► F2 10 A ─► BTS7960 H-Brücke ──────► Peltier (AQ-75C) + Noctua                        │
   ├─► F6 2 A ──► D4184 ─────────────────► CO2-Magnetventil (+ Freilaufdiode)               │  kritische
   ├─► F5 3 A ──► Buck 12→6 V ──┬─ P-MOSFET ► ATO-Pumpe DFR0523 (Servo-Signal)            │  Lasten
   │                             └─ P-MOSFET ► Dünger-Pumpe DFR0523 (Servo-Signal)          │  + Nebler
   ├─► F3 5 A ──► D4184 ─────────────────► Heizer 1–2× 20 W (eigener Thermostat 26 °C)       │
   └─► F4 4 A ──► D4184 + Boost 24 V ────► Nebler                                           │
   ─────────────────────────────────────────────────────────────────────────────────────────┘
```

Alle Schaltglieder werden vom ESP32 angesteuert, direkt oder über den MCP23017 (Zuordnung in der [Verbindungstabelle](../../hardware/verbindungstabelle.md)). **Alle Massen (GND) von Netzteil, Wandlern, Controller und Lasten sind verbunden**, sternförmig an der Einspeisung (E86). Ausnahme sind die Lasten hinter einem D4184: Er schaltet auf der Masse-Seite (low-side), ihr Minuspol ist also **geschaltet**. Er darf keine zweite Verbindung zu GND haben, sonst wird der Schalter überbrückt und die Last läuft immer. Deshalb sitzen die Ausgangsbuchsen (z. B. Nebler, CO2-Ventil) isoliert in Kunststoff, nicht in einem Metallteil, das an GND hängt. Beim Nebler gilt das für den ganzen Boost samt Mistflow, denn Ein- und Ausgangsmasse des Boost sind dieselbe. Im ausgeschalteten Zustand liegen beide Pole einer solchen Last bei ca. +12 V gegenüber GND. Das ist normal und harmlos. Der Buck-Wandler läuft dauerhaft, damit der Controller nie stromlos ist. Aufbau von Hauptschalter und Watchdog im Detail: [14](14_watchdog_hauptschalter.md).

## Pin-Bilanz (ESP32-S3-WROOM-1-N8R2)

*Stand: 28. Oktober 2026. Die genaue Zuordnung jedes Pins steht in der [Verbindungstabelle](../../hardware/verbindungstabelle.md), Baugruppe C (E89). Hier nur die Bilanz und die Begründung der Aufteilung.*

**Verfügbar:** GPIO0–21 und GPIO35–48, zusammen 36 Pins. Davon fallen auf dem DevKitC vier weg: GPIO19/20 (USB zum Programmieren), GPIO38 (RGB-LED des Boards, bei v1.0 GPIO48) und GPIO44 (Empfangsleitung von UART0, vom USB-UART-Wandler getrieben). Es bleiben **32**. Die frühere Rechnung mit 34 Pins hatte RGB-LED und UART-Empfang übersehen ([15](15_review.md)).

**Nicht jeder Pin taugt für alles:** Strapping-Pins (0, 3, 45, 46) legen beim Start den Bootmodus fest, GPIO43 gibt beim Booten Text aus, GPIO18 zuckt beim Einschalten kurz auf High, GPIO39 hat nach dem Reset einen Pull-up. Diese Pins bekommen nur die Farbdaten der Matrix (gehen in hochohmige 74HCT245-Eingänge) bzw. einen Eingang mit Pull-up. Lasten nur an sicheren Pins (E5, E89).

| Direkt am ESP32 | Pins |
|---|---|
| Matrix HUB75 (6 Farbe, 5 Adresse, CLK, LAT, OE) | 14 |
| Encoder (A, B, Druck) | 3 |
| Hauptschalter-Freigabe, Watchdog-Lebenszeichen | 2 |
| Heizer-Gate (eines für beide Heizer, E97) | 1 |
| ATO-Pumpe und Dünger-Pumpe: je Schalter + Servo-Signal | 4 |
| Lüfter (PWM, Tacho) | 2 |
| Piezo (PWM) | 1 |
| 1-Wire Bus 1 und 2 | 2 |
| I²C (EZO-EC, MCP23017, RTC, Lichtsensor) | 2 |
| MCP23017 Interrupt | 1 |
| **Summe** | **32 von 32** |

**Am MCP23017:** Gates von CO2, Nebler und Peltier (Stufe 3, derselbe Pin wird in Stufe 4 RPWM), Abschalten der Umwälzpumpe (E95), H-Brücke (LPWM, Enable), 2× Füllstand, Leck, Watchdog (Rückmeldung, Sperre aufheben, E75), Lautstärkestufe des Piezos (Option, E85), Rückmeldungen von Hauptschalter und CO2-Schalter (E101, E102). Zusammen **14 von 16** (mit der Piezo-Option 15), 2 für Tasten reserviert (E59).

**Begründung der Aufteilung:**
- **Ohne I/O-Erweiterung reicht es nicht:** Über 40 Signale stehen 32 Pins gegenüber, und alle ESP32-S3-Module haben dieselbe Pinzahl. Ein größerer Speicher hilft hier nicht.
- **Was direkt bleibt:** alles mit PWM oder Timing (Matrix, Lüfter, Tongeber, Servo, Encoder) und die Lasten, die bei einem hängenden I²C-Bus am gefährlichsten wären (Heizer, ATO, Dünger).
- **Was über den Expander läuft:** Langsames. Das Peltier wird nur ein- und ausgeschaltet (V20), die H-Brücke braucht also kein PWM. Die Umwälzpumpe ebenfalls: Bei ihr ist ein hängender Bus sogar harmlos, weil der Ausgang im letzten Zustand bleibt, im Normalbetrieb also „an“ (E58).
- **Risiko:** Hängt der I²C-Bus, bleiben die Expander-Ausgänge im letzten Zustand. Die Firmware erkennt I²C-Fehler und öffnet den Hauptschalter. Hängt der ESP32 selbst, greift der Watchdog.
- **Fühler:** DS18B20 Nr. 2 und der Kühlkörperfühler teilen sich einen Bus. Fällt er aus, bleibt nur DS18B20 Nr. 1, und das Heizen wird gesperrt ([03](03_firmware_und_betrieb.md)).
- **Reserve:** Gerechnet ist mit allen fünf Adressleitungen der Matrix. Braucht der Zeilentreiber RT5960 nur drei ([13](13_led_matrix.md)), werden GPIO47 und GPIO48 frei. Sie bekommen zuerst einen zweiten I²C-Bus, damit der MCP23017 einen Bus für sich allein hat (E100). Darüber hinaus: zweiter MCP23017 am selben Bus (Adresse 0x21), oder die Interrupt-Leitung des MCP23017 aufgeben und den Expander abfragen.

## Gehäuse und Kabelführung (Hinweise)

Das Gehäuse wird iterativ gestaltet. Hier stehen nur die Randbedingungen, die beim Entwurf zu beachten sind.

- **Bauform „Rucksack“ (E78):** Ein Gehäuse hinten am Becken nach dem Vorbild des AQ-75C, von vorne kaum zu sehen. Von oben nach unten: **Brücke** über der Beckenkante mit Matrix und Encoder, **Kühlkörper** mit Lüfter, darunter Platinen und CO2-Anlage, **ganz unten die Pumpen**. Die Rohre des AQ-75C hängen von der Brücke in Filterkammer 2 ([10](10_aktorik.md)).
- **Brücke als Durchführung:** Rohre, Sensorkabel, Schläuche und Nebler-Kabel gehen gebündelt von oben ins Wasser. Was an ihnen herunterläuft, tropft ins Becken. Die Unterseite der Brücke liegt aber direkt über der Wasseroberfläche im Nebel: Jede Öffnung dort mit Kabelverschraubung oder Tülle abdichten.
- **Feuchte:** Der Mistflow in K1 nebelt direkt daneben. Elektronik gegen Nebel schützen, Lüfter nicht aus dem Nebelbereich ansaugen lassen.
- **Kondensat:** Die Kaltseite des Peltier-Moduls beschlägt im Kühlbetrieb, im Heizbetrieb der Kühlkörper ([10](10_aktorik.md)). Kaltseite isolieren. Unter dem Kühlkörper eine **Rinne**, die Tropfen an der Technik vorbei nach außen leitet. Die Firmware kann Kondensat im Heizbetrieb über den Kühlkörperfühler vermeiden, im Kühlbetrieb nur auf Kosten der Kühlleistung. Deshalb ist die Rinne Pflicht.
- **Pumpen ganz unten, Schlitze im Boden:** Löst sich ein Schlauch, läuft die Flüssigkeit nicht über andere Bauteile und sammelt sich nicht im Gehäuse. Der Leckagesensor sitzt darunter vor den Schlitzen (E79).
- **Druckschlauch nach oben:** Von den Pumpen geht der Schlauch an der Technik vorbei zur Brücke. Verstopft der Auslass, baut die Peristaltikpumpe Druck auf, und der Schlauch springt am ehesten an einer Verbindungsstelle ab. Im aufsteigenden Teil keine Verbindungsstellen über der Elektronik, den Schlauch am besten in einem eigenen Kanal an der Rückwand führen.
- **Luftführung:** Im Kühlbetrieb gibt der Kühlkörper weit über 75 W Wärme ab. Abluft weg vom Becken und weg von der Elektronik. Warme Luft steigt zur Brücke mit Matrix und Encoder. Die Zuluft kann vorher an den Wandlern vorbeistreichen und sie mitkühlen.
- **Warme Teile:** CO2-Spule, Wandler, H-Brücke, Hauptschalter (ohne Kühlkörper, wird nur lauwarm, E77). Nicht ohne Luft einschließen.
- **Öffnungen:** Keine sichtbaren Fenster. Matrix und Lichtsensor sitzen innen hinter der dünnen weißen Wand (Spritzwasserschutz, Diffusor). Lichtsensor dort optisch von der Matrix abschotten. Schallöffnung für den Piezo (klein, nicht nach oben, damit kein Wasser hineinläuft), Durchbruch für den Encoder auf der **Oberseite** des Gehäuses, also der Brücke (E67, E78). Gegen Tropfwasser von oben hat der Encoder eine Achs- und Frontplattendichtung (IP68, E68). Maße des Durchbruchs, Wandstärke und Dichtung in [17](17_encoder.md).
- **Halt am Becken:** Klemmung über die Kante wie beim Original-AQ-75C. Nicht bohren, nicht kleben ([12](12_bestand_dooa.md)). Gewicht und Hebel auf das 5-mm-Glas beachten.
- **Schläuche:** CO2, ATO und Dünger durch die Brücke (E78).
- **Sensorkabel:** 2× DS18B20, EC-Sonde mit 3-m-SMA-Verlängerung, 2× Füllstand. SMA-Steckverbindungen trocken führen (im Gehäuse oder sicher oberhalb von Wasser und Nebel). Von oben in die Filterkammern führen, mit Tropfschlaufen, Durchführungen im Gehäuse per Kabelverschraubung.
- **Aufbau auf Steckplatinen (EPLZON, Lochraster 2,54 mm):** Alle Bauteile leben auf diesen Platinen. Module werden nach Möglichkeit **gesteckt statt gelötet**, damit man sie einfach tauschen kann.
  - **Signale und kleine Ströme** (unter ca. 3 A): über Stiftleisten und Buchsenleisten im 2,54-mm-Raster.
  - **Leistungspfade** (über ca. 3 A): **nicht** über Stift- oder Buchsenleisten, die sind meist nur für 3 A ausgelegt. Stattdessen **Schraubklemmen im Raster 5,08 mm** (genau zwei Löcher der Platine). Betrifft die 12-V-Eingangsseite (20 A), Hauptschalter, Verteilung zu den Sicherungen, H-Brücke/Peltier, Heizer und die Eingänge der Wandler. Ein Modul bleibt trotzdem tauschbar: Schrauben lösen, Stiftleiste für die Signale abziehen.
  - **Leistungspfade als Draht** (E86): Für die Kupferbahnen der Platinen ist keine Belastbarkeit angegeben. Alles über ca. 1 A läuft als Draht im Querschnitt der Leitung, direkt von Lötpunkt zu Lötpunkt.
  - Welche Verbindung wie ausgeführt wird, steht in der [Verbindungstabelle](../../hardware/verbindungstabelle.md).
- **Steckverbinder** kommen aus dem eigenen Werkstattbestand.
- **Steckerregel (E99):** Erst mit den mitgelieferten Kabeln aufbauen und testen, danach jedes Kabel, das dauerhaft von der Platine abgeht und unter ca. 3 A führt, auf **JST-XH** umrüsten. An gekauften Teilen wird nichts abgeschnitten. Welcher Anschluss was bekommt: Abschnitt „Stecker“ in der [Verbindungstabelle](../../hardware/verbindungstabelle.md).
- **Steckbare Bauteile:** DIP-Chips (ATtiny85) im IC-Sockel, damit sie sich tauschen und separat programmieren lassen. Sicherungen in Haltern, damit sie sich ohne Löten tauschen lassen.

## Passive Schutzmaßnahmen

| Maßnahme | Schützt vor |
|---|---|
| Fester Thermostat im Heizer (26 °C ± 2,5 °C, E71) | Zu warmes Wasser durch einen Firmwarefehler oder einen durchlegierten MOSFET. Grob: im ungünstigsten Fall erst bei 28,5 °C. Gilt nicht für das Peltier-Heizen |
| ATO-Vorratsbehälter kleiner als der freie Platz im Becken | Überschwemmung, selbst bei dauerhaft laufender Pumpe. **Achtung:** Bei ca. 595 cm² Wasserfläche (gemessen) fasst 1 cm freie Höhe knapp 600 ml, und das Becken ist bis 2 mm unter die Kante befüllbar. Der Puffer entsteht nur durch einen tiefer gelegten Arbeitspegel und begrenzt den Vorrat auf wenige Tage (siehe [10](10_aktorik.md), [12](12_bestand_dooa.md)). Der maßgefertigte Drop-in-Tank lässt sich genau auf dieses Volumen abstimmen ([11](11_vorratstanks.md)) |
| Tankventil schließt beim Abheben selbst | Tropfen und Auslaufen beim Auffüllen der Vorräte ([11](11_vorratstanks.md)) |
| CO2-Nadelventil konservativ eingestellt | Tödliche CO2-Dosis, selbst bei dauerhaft offenem Magnetventil (am Becken ausprobieren). Ohne pH-Messung im Gerät die wichtigste CO2-Barriere |
| Rückschlagventil in der CO2-Leitung, nah am Becken | Rücklauf von Beckenwasser in Blasenzähler, Magnetventil und Druckminderer bei leerer Kartusche oder geschlossenem Ventil |
| Sicherungen pro Zweig (E48) | Überhitzte Kabel und Brand bei Kurzschluss. Nebeneffekt: Ein Fehler in einem kleinen Zweig legt nicht das ganze System lahm. Beim Peltier-Zweig startet das Gerät stattdessen kurz neu (siehe „Absicherung“) |
| Netzteil außerhalb des Geräts | Keine Netzspannung in der Nähe des Wassers |
| Elektronik über der Wasserlinie, Tropfschlaufen | Wasser in der Elektronik |
