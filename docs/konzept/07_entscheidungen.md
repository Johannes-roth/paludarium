# 07 · Entscheidungen

*Stand: 28. Oktober 2026. Review der Ausfallanalyse mit dem Nutzer: E100–E103 bestätigt und vereinfacht, neue Regel für Maßnahmen (E104), feste Obergrenze der Wassertemperatur (E105), Notbetrieb und Schutzdiode verworfen (V68, V69). Davor am selben Tag: E99: Steckerregel, erst mit mitgelieferten Kabeln aufbauen, nach den Tests abgehende Kabel auf JST-XH, an gekauften Teilen nichts abschneiden (V66). E95 angepasst: Umwälzpumpe mit JST-XH statt Schraubklemme. Davor: E100–E103 aus der [Ausfallanalyse](../../hardware/ausfallanalyse.md) (von Claude gewählt, Bestätigung im PR): zweiter I²C-Bus als erste Verwendung freier Pins (E100), Rückmeldung des Hauptschalters mit Selbsttest (E101), Rückmeldung des CO2-Schalters (E102), Absicherung der Abgänge nach außen (E103). E48 und E97 angepasst. Davor am selben Tag: E86–E98 aus der Verbindungstabelle ([hardware/verbindungstabelle.md](../../hardware/verbindungstabelle.md)), alle von Claude gewählt, Bestätigung im PR: Leistungspfade und Masse (E86), Hauptschalter-Beschaltung und sanftes Einschalten (E87), ATtiny-Pins (E88), Pinzuordnung (E89), Matrix-Anschluss (E90), Encoder und Piezo (E91), Füllstand mit Schottky-Diode (E92, V62), Lichtsensor-Modul (E93), Pull-down an den D4184 (E94), Umwälzpumpe mit Pull-up auf 5 V (E95, V63), Dosierpumpen high-side (E96, V64, V67), ein Heizer-Gate und Peltier in Stufe 3 (E97, V65), Lüfter (E98). E42, E58, E83 und E85 angepasst. Vorher 27.10.: E85: Piezo zunächst an 5 V, 12-V-Stufe als Option, Arduino Uno als Programmer. E84: RTC DFR0821 (DS3232), Freilaufdiode 1N4007. E83: MCP23017 an 3,3 V, Pull-ups auf 3,3 V. E82: BC547 statt 2N7000 (V61), E43, E74 und E77 angepasst. E81: Netzteil-Anschluss GST220A12-R7B mit Einbaubuchse KPJX-PM-4S (V59, V60). E80: Verwechslungsschutz der 12-V-Ausgänge durch Beschriftung. E78: Bauform „Rucksack“ hinter dem Becken, die Elektronik liegt nicht mehr über der Wasserlinie. E79: ein Leckagesensor im Boden des Rucksacks (Adafruit 4965), gezielte Reaktion statt Hauptschalter (V57, V58). E77: Hauptschalter Infineon IPP120P04P4L-03 ohne Kühlkörper statt IRF4905 mit Kühlkörper (V56), E43 angepasst. E74: eigene Versorgung des Watchdogs und Schutzbeschaltung (V54). E75: Rückmeldung und Freigabe zwischen Watchdog und ESP32, Sperre übersteht Stromausfall (V55). E73: Boost-Wandler Pololu U3V50F24 (V53). E71: fertiger 12-V-Heizer statt selbst gebauter Heizpatrone (V51, V52), V6 und V20 angepasst. E72: Umsetzung in Stufen, Projektplan in [18](18_projektplan.md). Vorher 26.10.: Interaktionskonzept am Gerät ergänzt (E59–E66, V41–V46), E12, E56 und E57 angepasst. E67: Encoder oben. E68: Encoder Elma E33 gewählt (V47, V48). E69: Leitwertsensor Atlas, E70: Temperatur nur zweifach (V49, V50).*

Hier steht, was entschieden wurde und vor allem **wogegen** und **warum**. Bevor eine Frage neu diskutiert wird: hier nachsehen. Eine Entscheidung darf natürlich wieder geöffnet werden, aber dann mit neuen Argumenten.

## Getroffene Entscheidungen

| # | Entscheidung | Kurzbegründung |
|---|---|---|
| E1 | Drei Schichten: Gerät autark, Heimnetz, Cloud | Lebenswichtiges darf von nichts abhängen |
| E2 | Das Gerät hat das letzte Wort über alle Befehle von außen | Schützt vor Bugs und Fehlbedienung |
| E3 | Gerät verbindet sich von innen nach außen zur Cloud | Sicher, funktioniert in jedem Heimnetz |
| E4 | **ESP32-S3** als Controller (entschieden 22.10.2026, vorher „C6 oder S3“) | Zwei Kerne (Anzeige und Regelung getrennt von WLAN/Matter), mehr GPIOs für die vielen Anschlüsse auf sicheren Pins, optional PSRAM als Reserve für Matter, bewährte parallele DMA-Ausgabe für die LED-Matrix (E38). Siehe V1–V3, V27 |
| E5 | Sichere Grundzustände in Hardware (Pull-downs, sichere Pins). **Ausnahme Umwälzpumpe:** Ihr sicherer Zustand ist „an“, deshalb Pull-up (E58, ergänzt 23.10.2026) | Gilt für jeden Controller |
| E6 | Externer Watchdog + Hauptschalter in Reihe vor kritischen Lasten. Ausführung: E43–E46, [14](14_watchdog_hauptschalter.md) | Hängende Firmware, durchlegierter MOSFET |
| E7 | Passive Schutzmaßnahmen: fester Thermostat im Heizer (seit E71, vorher Thermosicherung an der Heizpatrone), begrenzter ATO-Vorrat, gedrosseltes CO2 | Funktionieren ohne Strom und Logik |
| E8 | RTC mit Batterie im Gerät (**DS3231**, gewählt 22.10.2026) | Zeitstempel und Zeitpläne offline |
| E9 | Nach Fehlern nichts nachholen | Verhindert Überdosierung |
| E10 | Diagnosen nach dem Muster „Aktion → erwartete Wirkung → Zeitfenster“ | Größter Mehrwert gegenüber Einzellösungen |
| E11 | Kurzfristige Diagnosen auf dem Gerät, langfristige in der Cloud | Offline-Fähigkeit vs. Bedarf an Historie |
| E12 | LED-Matrix (ein paar atmende Pixel als Lebenszeichen, **keine eigene Status-LED**, geändert 22.10.2026) + **ein Encoder mit Druckfunktion, keine Tasten** (geändert 22.10.2026, bestätigt 24.10.2026 mit E59) + **passiver Piezo Murata PKM22EPPH4001-B0** (kein Lautsprecher) | Lesbar, reduziert, Calm Tech. Tasten neben Encoder und Matrix passen nicht ins Design. Das Interaktionskonzept steht in E59–E66. Pins für 1–2 Tasten bleiben am MCP23017 reserviert |
| E13 | Matrix leuchtet nur bei Meldungen oder Bedienung | Schlafzimmer |
| E14 | Calm Tech als übergeordnetes Designprinzip | Schlafzimmer, Alarmmüdigkeit vermeiden |
| E15 | Eskalation: erst Push, ohne Reaktion lokal immer lauter | Leise und persönlich zuerst; deckt auch Push-Ausfall ab |
| E16 | **Quittieren heißt „bekannt, solange es nicht schlimmer wird“** (geändert 23.10.2026, vorher kurzer Snooze mit Wiederholung). Neue Eskalation erst, wenn die nächste Stufe erreicht ist oder der Wert sich um einen festen Betrag weiter verschlechtert (z. B. 1 °C). Erinnerung selten und je nach Schwere (Warnung höchstens am nächsten Morgen, Alarm nach einigen Stunden). Kein eigenes Stummschalten | Quittieren behebt die Ursache nicht, aber manches lässt sich nicht sofort ändern (z. B. Hochsommer). Ein Alarm alle 30 Minuten hilft dann niemandem. Für längere Ruhe bei der Arbeit am Becken gibt es den Wartungsmodus. Siehe V34 und [04](04_bedienung_und_alarme.md) |
| E17 | Wartungsmodus und alle manuellen Eingriffe mit Ablaufzeit | Man vergisst es sonst |
| E18 | **Tagesbeginn folgt dem Aufwachen, mit Fallback-Uhrzeit. Kein Zeitfenster**, stattdessen lässt sich der Tagesstart **zurücksetzen** (Web-App, zusätzlich Apple Home). Das Gerät wartet dann wieder auf das Aufwach-Signal oder die Fallback-Uhrzeit (geändert 23.10.2026) | Komfort, ohne Tiere zu gefährden. Ein einstellbares Zeitfenster wäre eine weitere Einstellung, die man verstehen muss. Ein versehentlicher Start (z. B. um 5 Uhr) lässt sich einfacher rückgängig machen. Siehe V37 |
| E19 | Nur ein Ereignis („Tag beginnt“) von außen, Gerät berechnet den Rest | Weniger Signale, weniger Fehler |
| E20 | Apple Home als technische Schnittstelle; Modi statt Bauteile freigeben | Apple Home kennt nur Standard-Gerätetypen; Sicherheit |
| E21 | Licht bleibt an der Matter-Steckdose; Gerät steuert über Sensor + Apple-Home-Automation | Vorhandene 230-V-Leuchte |
| E22 | Matter über WLAN | WLAN wird ohnehin gebraucht |
| E23 | Eigene Cloud-Plattform mit Backend-as-a-Service | Kein Heimserver vorhanden, siehe V4 |
| E24 | Web-App zuerst, native App später | Schneller, günstiger, Backend bleibt |
| E25 | So wenige Dienste wie möglich | Jeder Dienst ist eine Fehlerquelle |
| E26 | Wächter zunächst intern im Backend | Weniger Dienste; extern als optionaler Ausbau |
| E27 | **Probealarm nur manuell** über einen Button in der Web-App: Testalarm über alle Kanäle, die Web-App zeigt, welcher funktioniert hat. Kein automatischer Test, nichts am Gerät (geändert 23.10.2026, vorher monatlich automatisch) | Ein Test, der von selbst losgeht, ist Stress und widerspricht Calm Tech und „Reasonable bleiben“. Stille Ausfälle sind zum Teil schon abgedeckt: Der Wächter merkt ein verstummtes Gerät, jede echte Push-Nachricht beweist den Weg. Siehe V33 |
| E28 | MOSFETs statt Relais, ein 12-V-Netzteil, Peltier mit H-Brücke, fertiger 12-V-Heizer als primärer Winterheizer (geändert 27.10.2026, vorher selbst gebaute Heizpatrone, siehe E71), Peltier nicht per PWM dimmen | Lautlos, verschleißfrei, Kleinspannung; siehe [02](02_hardware.md), [03](03_firmware_und_betrieb.md) |
| E29 | Externes, geschlossenes Tischnetzteil statt Einbaunetzteil: **Meanwell GST220A12** (12 V / 15 A, gewählt 22.10.2026) | Größtes Bauteil fällt aus dem Gerät, keine offene Netzspannung, kein Gehäusebau |
| E30 | Verriegelung Nebler ⟷ Peltier. **Seit E29 mit GST220A12 nicht mehr nötig**, bleibt als Reserve in der Firmware | Senkt die Spitzenlast auf ca. 8,5 A; Temperatur bleibt dank Trägheit des Wassers in der Hysterese |
| E31 | ATO mit zwei optischen Sensoren auf verschiedenen Höhen: Arbeitsniveau + Überfüllschutz, dazu Laufzeitgrenzen pro Vorgang und Tag | Zwei Pegelpunkte plus Laufzeitwächter sind sinnvoller als zwei Sensoren, die dasselbe messen |
| E32 | Plausibilitätsregel „X Tage kein Nachfüllen → Warnung“ und monatliches Reinigen der Sensorspitzen | Biofilm kann „dauerhaft nass“ vortäuschen |
| E33 | **Keine pH-Sonde im Gerät.** pH wird wöchentlich manuell mit einem externen Messgerät gemessen und auf der Plattform eingetragen. CO2 läuft rein zeitgesteuert | pH-Elektroden sind Verschleißteile (6–24 Monate), teuer und driften unbemerkt. Man müsste ohnehin manuell gegenprüfen. Siehe V21 und [09](09_sensorik.md) |
| E34 | Sensoren über I²C anbinden, kein Modbus/RS485 | Modbus ist für Industrie und lange Kabelwege gedacht, braucht eigene Versorgung und Transceiver. Am Nano-Becken unnötig. Siehe V22 |
| E35 | Leitwert nur **einmal** messen (statt 2×) | Geld und Platz. Nicht sicherheitskritisch, driftet kaum, zwei Sonden im selben Wasser könnten sich stören. Siehe [09](09_sensorik.md) |
| E36 | ATO-Pumpe: **DFRobot Gravity Digital Peristaltic Pump DFR0523**, an eigenem Buck hinter dem Hauptschalter | Treiber integriert (ein GPIO, Servo-Signal), stufenlos langsam fahrbar, BPT-Schlauch, günstig. Nachteil: Menge nur zeitbasiert. Siehe V24 und [10](10_aktorik.md) |
| E37 | Vorratstanks (Osmosewasser und Dünger) als **schlanke Drop-in-Tanks aus Acrylglas mit dem Tankventil einer Nespresso-Maschine** (Krups-Ersatzteile) | Blind herausheben und einsetzen, tropffrei ohne Verriegelung, Teile ab Werk aufeinander abgestimmt und günstig. Siehe V25, V26 und [11](11_vorratstanks.md) |
| E38 | LED-Matrix: **RGB, Houkem P1.25 64 × 32** (bestellt 10/2026), angesteuert vom ESP32 über Pegelwandler (74HCT245) | Feines Raster (1,25 mm) auf kleiner Fläche (80 × 40 mm), Farbe kann den Status ergänzen. 1/64 Scan gibt moderate Helligkeit, passend fürs Schlafzimmer. Nachteil: keine fertige Library, Ansteuerung wird selbst geschrieben. Siehe [13](13_led_matrix.md) |
| E39 | CO2: **Mini-Einweg-Set mit 16-g-Kartuschen (3/8" UNF) und 12-V-Magnetventil** (bestellt 10/2026), separates Rückschlagventil. CO2 startet **mit dem Tagesbeginn ohne Vorlauf**, aus ca. 1 h vor Licht aus, nachts nie. Niedrig dosieren, die Garnelen haben Vorrang | Klein und unauffällig neben dem 30-cm-Becken, Kartuschen günstig. Ein Vorlauf vor dem Licht bräuchte die Weckzeit vorab und bringt im kleinen Becken mit emersem Anteil wenig. Siehe [10](10_aktorik.md) |
| E40 | Kühlung: **DYT AQ-75C** (Peltier-Chiller, 12 V / 75 W), **umgebaut**: Original-Steuerung raus, Peltier über die H-Brücke vom ESP32, Originallüfter durch Noctua ersetzt, Mechanik ins eigene Gehäuse. Kommt erst vor dem Sommer, wird aber von Anfang an eingeplant | Kälte über vier Edelstahlrohre direkt im Beckenwasser: kein Schlauch nach außen, keine zusätzliche Pumpe, fertige und auf kleine Becken abgestimmte Mechanik. Siehe V28 und [10](10_aktorik.md) |
| E41 | Controller-Board: **ESP32-S3-DevKitC-1-N8R2** (8 MB Flash, 2 MB PSRAM, beides Quad-SPI) plus **I/O-Erweiterung MCP23017** für langsame Signale | Pins sind der Engpass, nicht der Speicher. Quad-PSRAM lässt GPIO35–37 frei, 8 MB reichen für Matter mit OTA. Alle S3-Module haben dieselbe Pinzahl, deshalb der Expander. Heizer, ATO und Dünger bleiben direkt am ESP32. Siehe Pin-Bilanz in [02](02_hardware.md) |
| E42 | Dünger-Pumpe: **ebenfalls DFR0523**. Beide Pumpen an einem gemeinsamen Buck, jede mit eigenem Schalter (seit E96 ein P-Kanal-MOSFET in der Plus-Leitung statt D4184, geändert 28.10.2026) | Ein Pumpentyp, ein Ersatzteil, dieselbe Ansteuerung. Kleine Mengen werden bei langsamer Drehzahl kalibriert. Siehe [10](10_aktorik.md) |
| E43 | Hauptschalter: **P-Kanal-MOSFET auf der Plus-Seite (high-side)**, Typ seit E77 Infineon IPP120P04P4L-03 ohne Kühlkörper (geändert 27.10.2026). Pull-up am Gate (ohne Signal aus), eingeschaltet über **2× BC547 in Reihe** (Typ seit E82, vorher 2N7000): einer vom ESP32, einer vom Watchdog (entschieden 22.10.2026) | High-side, weil ein Schalter auf der Masse-Seite Rückströme über die Signalleitungen (H-Brücke, Servo-Signale) in den ESP32 schicken würde. Die Reihenschaltung der beiden kleinen Transistoren ist die UND-Verknüpfung in Hardware. Standardtyp, aktiv, bedrahtet, kein SMD. Kurzschlussschutz übernehmen die Sicherungen (E48). Siehe V30 und [14](14_watchdog_hauptschalter.md) |
| E44 | Externer Watchdog: **ATtiny85** (DIP-8 im IC-Sockel) mit eigenem kleinen Programm. Frei wählbare Schonfrist nach dem Start, zählt nur Pulse, zählt Neustarts selbst. Programmierung einmalig über eine **eigene ISP-Steckleiste**, **nicht vom ESP32 aus** (entschieden 22.10.2026) | Die Bootzeit des ESP32 schwankt (z. B. nach einem Firmware-Update). Fertige DIP-Watchdog-ICs haben entweder keine lange Startphase oder schalten sich bei offenem Eingang ab. Der ATtiny ist aktiv lieferbar und bedrahtet. Abgrenzung zu V7: keine eigenen Sensoren, keine eigenen Grenzwerte, nur „lebt der ESP32?“. Siehe V29, V31 und [14](14_watchdog_hauptschalter.md) |
| E45 | Nach einem Watchdog-Eingriff **automatisch wieder freigeben, aber begrenzt**: nach N Eingriffen in einem Zeitraum bleibt der Hauptschalter gesperrt, bis ein Mensch freigibt (am Gerät, E53). Eskalation: jeder Neustart ein digitaler Hinweis, wiederholt ohne Reaktion ein Alarm, Sperre mit Alarm (entschieden 22.10.2026) | Immer automatisch erlaubt Neustart-Schleifen (z. B. Absturz bei jedem Einschalten der Heizung). Nie automatisch ließe das Becken nach einem einzigen Ausrutscher im Urlaub tagelang ohne Heizung. Siehe [14](14_watchdog_hauptschalter.md) |
| E46 | **Nebler hinter den Hauptschalter** (entschieden 22.10.2026) | Sein Gate hängt am MCP23017. Hängt der I²C-Bus, öffnet der ESP32 den Hauptschalter, und das wirkt nur auf Lasten dahinter. Sonst liefe der Nebler im eingefrorenen Zustand weiter (Wassererwärmung, Nebel an der Elektronik, ATO-Vorrat leer). Mehrlast ca. 2,2 A, im Rahmen |
| E47 | **Review-Prozess** in zwei Teilen: Technik-Review (Verbindungstabelle, Ausfallanalyse, Checkliste nach Fehlerklassen, zweiter Blick von außen) und Doku-Review. Regeln für die Doku im README (entschieden 22.10.2026) | Viele Fehler entstehen an den Schnittstellen zwischen Teilen und fallen beim Lesen einer Bauteilliste nicht auf. Das organisch wachsende Konzept braucht feste Regeln gegen Widersprüche und Veraltetes. Siehe [15](15_review.md) |
| E48 | **Absicherung:** F1 (3 A) für den immer laufenden 5-V-Kreis **vor** dem Hauptschalter, die Zweigsicherungen F2–F6 **hinter** dem Hauptschalter: Peltier 10 A, Heizer 5 A, Nebler 4 A, Pumpen-Buck 3 A, CO2 2 A. Hauptschalter schaltet sanft ein. Firmware erkennt Neustart-Schleifen durch Kurzschluss selbst (entschieden 22.10.2026). Ergänzt am 28.10.2026 um F7 und F8 auf der 5-V-Seite für Umwälzpumpe und Matrix (E103) | Ein einzelner Hauptschalter kann keine getrennt abgesicherten Zweige schalten, also müssen die Zweigsicherungen dahinter sitzen. Hauptzweck der Sicherungen ist Brandschutz (Kabel), dass der Rest weiterläuft ist ein Nebeneffekt. Das GST220A12 begrenzt bei Kurzschluss selbst (Hiccup-Modus), deshalb löst F2 dort vermutlich nicht vor dem Netzteil aus und das Gerät startet kurz neu. Harmlos, aber die Firmware muss die Schleife erkennen. Siehe „Absicherung“ in [02](02_hardware.md) und [14](14_watchdog_hauptschalter.md) |
| E49 | **Bauform der Sicherungen:** ein einziges System, **Feinsicherungen 5 × 20 mm, träge**, in eingelöteten Platinenhaltern mit Schutzkappe. Halter: **ein Typ für alle sechs Plätze, 5 × 20 Printmontage, Rastermaß 15 mm, 10 A, mit Haube** (Alternative BLX-A). **Keine Hauptsicherung:** alles vor den Zweigsicherungen wird für 20 A ausgelegt. Leistungspfade über ca. 3 A laufen über **Schraubklemmen (5,08 mm)**, nicht über Stiftleisten (entschieden 22.10.2026) | Kein Kfz-Teil gewünscht. 5 × 20 mm ist der Standard in der Elektronik, überall erhältlich, Sicherung ohne Werkzeug tauschbar. Träge, weil Wandler und Motoren beim Einschalten kurz mehr ziehen. Eine Hauptsicherung (15 A) gibt es in 5 × 20 mm praktisch nicht, und sie hätte ohnehin kaum vor dem Netzteil ausgelöst. Folge: Bei einem stärkeren Netzteil muss sie nachgerüstet werden. Kein 5 × 20-Halter liegt exakt im 2,54-mm-Raster, alle passen über das Spiel der Löcher (Fotos von BLX-A auf Lochraster). RM 15 mm weicht mit ca. 0,24 mm am wenigsten ab und ist für 10 A (UL) ausgelegt, damit reicht ein Haltertyp auch für den Peltier-Zweig. Siehe V32 und „Absicherung“ in [02](02_hardware.md) |
| E50 | **Wo man was bedient** (entschieden 23.10.2026, präzisiert am selben Tag: vorher hieß es, alles vom Gerät gehe auch in der Web-App). **Apple Home ↔ Web-App:** Was man in Apple Home auslösen oder einstellen kann, geht immer auch in der Web-App. Apple Home ist nie der einzige Weg und liefert nur, was die Web-App nicht kann: Signale aus dem Apple-Ökosystem (Schlafrhythmus, Aufwachen) und die Verbindung zur Smart-Steckdose der Lampe. Die **Einrichtung** (Matter-Kopplung, WLAN) über Apple Home ist in Ordnung. **Gerät ↔ Web-App:** Was ohne Davorstehen sinnvoll ist, geht auch in der Web-App. Was nur Sinn ergibt, wenn man davorsteht und hinsieht, gibt es **nur am Gerät**: Watchdog-Sperre aufheben (E53) und Bauteiltest (E51) | Es soll nicht ausfransen: Man soll nicht zwischen Apple Home und Web-App wechseln müssen. Das Gerät ist dagegen keine zweite App, sondern der Ort, an dem man steht. Weil man das Handy am Becken meist dabeihat, schadet eine Funktion zusätzlich in der Web-App selten. Nur am Gerät lohnt sich nur dort, wo das Hinsehen der eigentliche Zweck ist. Ergänzt E20. Siehe [05](05_apple_home.md), [06](06_plattform.md) |
| E51 | **Funktionsumfang am Gerät:** Status, Info-Seite (Verbindungen, Firmware-Version, Uptime, letzter Neustartgrund, Fehlercode), Alarme und Fehler ablesen und quittieren, Aktionen mit eingebautem Schutz (z. B. Nebel, nachfüllen, düngen) und laufende Aktionen stoppen (E57), Wartungsmodus mit Verlängern und Beenden (E56), Bauteiltest nur im Wartungsmodus und nur am Gerät (E50), Watchdog-Sperre aufheben, ATO-Fehler freigeben (entschieden 23.10.2026, ergänzt am selben Tag) | Am Gerät nur, was man vor Ort braucht. Jeder Menüpunkt weniger macht den Encoder einfacher. Rohes Schalten einzelner Bauteile soll nicht zwei Dreher entfernt sein, daher nur im Wartungsmodus. Was bewusst fehlt: V36, V39. Siehe [04](04_bedienung_und_alarme.md) |
| E52 | **Grenzwerte frei in der Web-App einstellbar**, pro Messwert: Stufen, was als „schlimmer“ zählt, Erinnerungszeiten. **Keine festen Schranken in der Firmware.** Das Gerät speichert eine Kopie, weil die Eskalation lokal läuft. Die Schutzabschaltungen (Hauptschalter bei Trockenlauf, widersprüchlichen Fühlern usw.) sind davon unberührt, das sind keine Alarmgrenzen (entschieden 23.10.2026) | Das Gerät ist für den eigenen Gebrauch. Bevormundende Software wäre eine Verkomplizierung ohne Nutzen. Siehe V35 |
| E53 | **Freigaben:** Die **Watchdog-Sperre** (E45, E48) lässt sich **nur am Gerät** aufheben, die Web-App zeigt nur an, dass gesperrt ist, warum, und dass man am Encoder freigeben muss. Ein **ATO-Fehler** (Timeout) lässt sich **am Gerät und in der Web-App** freigeben (entschieden 23.10.2026) | Eine Sperre aus der Ferne aufzuheben, könnte einen Kurzschluss wieder einschalten, ohne dass jemand danebensteht. Am Gerät sieht man, ob etwas qualmt, tropft oder riecht. Ein ATO-Timeout bedeutet dagegen meist Tank leer oder Sensor verschmutzt |
| E54 | **Kalibrierung komplett in der Web-App** (Pumpen: ml/min mit Messzylinder; Leitwert: Sonde in Kalibrierlösung). Die Web-App führt Schritt für Schritt, das Gerät führt nur aus („Pumpe 60 s laufen lassen“, „aktuellen Leitwert als Referenz übernehmen“). Beim Start schaltet die Web-App automatisch den Wartungsmodus ein (entschieden 23.10.2026) | Mengen per Encoder einzugeben ist fummelig, auf 64 × 32 Pixeln lässt sich ein Ablauf kaum erklären, und man macht es so selten, dass man ihn jedes Mal vergessen hat. Das Handy hat man am Becken sowieso dabei. Nachteil: ohne Internet keine Kalibrierung, bei etwa einmal im Jahr vertretbar |
| E55 | **Einträge auf dem Handy statt am Gerät:** Beim Beenden des Wartungsmodus kommt eine Push-Nachricht, in der Web-App trägt man ein, was gemacht wurde (Wasserwechsel, Sensoren gereinigt, Tank aufgefüllt usw.). Einen Tankwechsel ohne Wartungsmodus trägt man in der Web-App ein. **Das Gerät erkennt keinen Tankwechsel** (entschieden 23.10.2026) | Am Gerät würde es zu kompliziert. Die Einträge landen direkt im Ereignisprotokoll. Vergisst man den Eintrag, warnt das Gerät höchstens zu früh, dass ein Tank leer wird. Siehe V38 |
| E56 | **Ablauf des Wartungsmodus mit Vorwarnung:** 2 Minuten vor dem Ende kommt ein sanfter Ton, und die Wartungsseite zeigt den Countdown mit den Buttons „+30 min“ und „Beenden“. **Nichts ist vorausgewählt** (E62): Man dreht auf den gewünschten Button und drückt. Wer gerade eine andere Seite bedient, wird nicht dorthin geholt (E63). Ohne Reaktion endet die Wartung wie geplant. Verlängern geht beliebig oft, jedes Mal mit neuer Vorwarnung. **Der Vorwarnton kommt immer**, auch wenn die Bedienungstöne abgeschaltet sind oder Nachtruhe ist. Verlängern und Beenden gehen auch in der Web-App (entschieden 23.10.2026, geändert 24.10.2026: kein Popup mehr, keine Vorauswahl) | Ohne Vorwarnung endet die Wartung womöglich mitten im Wasserwechsel: Die ATO pumpt in ein halb leeres Becken, Alarme kommen zurück, der Nebler startet. Die Ablaufzeit als Schutz gegen Vergessen (E17) bleibt erhalten. Der Ton gehört zur bewusst gestarteten Wartung, nicht zu den Bedienungstönen. Die frühere Vorauswahl von „+30 min“ entfällt, weil die Vorwarnung von selbst erscheint. Siehe V41 und [04](04_bedienung_und_alarme.md) |
| E57 | **Laufende Aktion stoppen:** Solange eine Aktion läuft, gibt es dafür eine eigene Seite im Karussell mit Restzeit und dem Button „Stoppen“ (E60, E61). Gilt für manuell ausgelöste Aktionen und für eine **laufende automatische Nebelsession**. Diese eine Session entfällt dann, die nächste kommt normal. Nicht für Heizen, Kühlen, ATO und CO2, dafür gibt es den Wartungsmodus. Abgebrochene Mengen werden nicht nachgeholt (E9). Stoppen geht auch in der Web-App (entschieden 23.10.2026, geändert 24.10.2026: Seite statt Popup, kein Vorrang des Alarms beim Drücken) | Typischer Fall: Man steht vor dem Becken, fotografiert, und die geplante Nebelsession startet. Ein versehentliches Stoppen wäre harmlos, das Gerät kehrt zur Automatik zurück. Der frühere Vorrang (ein Druck quittiert zuerst einen Alarm) entfällt, weil jeder Druck nur noch auf den beschrifteten Button der sichtbaren Seite wirkt (E61). Siehe V41 und [04](04_bedienung_und_alarme.md) |
| E58 | **Umwälzpumpe schaltbar, Grundzustand an:** Die JYC-D1022 bekommt einen eigenen **D4184** (low-side) und bleibt am immer laufenden 5-V-Kreis **vor dem Hauptschalter** (F1). Am Gate sitzt ein **Pull-up statt eines Pull-downs** (seit E95 auf 5 V, abgeschaltet über einen BC547, geändert 28.10.2026; vorher auf 3,3 V, E83): Ohne aktives Signal (Boot, Absturz, Reset des MCP23017) läuft sie. Abgeschaltet wird sie nur aktiv, durch den Wartungsmodus. Das Gate hängt am **MCP23017** (entschieden 23.10.2026) | Bisher lief sie ungeschaltet, die Wartung konnte sie gar nicht stoppen, und beim Wasserwechsel wäre sie trocken gelaufen. Von Hand abstecken hieße, das Gehäuse zu öffnen. Anders als die übrigen Lasten ist sie Lebenserhaltung (Sauerstoff, Filterbakterien), ihr sicherer Zustand ist deshalb „an“. Hinter dem Hauptschalter stünde die Umwälzung bei einer Watchdog-Sperre womöglich tagelang still. Low-side ist hier unkritisch, weil die Pumpe keine Signalleitung hat. Am MCP23017, weil die ESP32-Pins knapp sind und ein langsames Signal reicht. Hängt der I²C-Bus, bleibt der letzte Zustand, im Normalbetrieb also an. **Bewusst akzeptiert:** Hängt die Firmware mitten im Wasserwechsel, kann die Pumpe nach dem Neustart kurz anlaufen. Ausnahme von E5. Siehe V40 und [02](02_hardware.md) |
| E59 | **Encoder allein, zwei Gesten:** Drehen und kurz drücken. **Keine Tasten, kein langer Druck.** Zurück geht über einen Eintrag „Zurück“ am linken Anschlag oder durch Weggehen (Zeitablauf, E64). Der lange Druck bleibt als Reserve unbelegt, die Pins für 1–2 Tasten bleiben am MCP23017 reserviert (entschieden 24.10.2026) | Bei höchstens zwei Ebenen ist Zurück selten und kurz, meistens geht man einfach weg. Ein langer Druck für jeden Schritt zurück wäre nervig. Als Notausgang nach Hause spart er bei flacher Navigation kaum etwas, und man sieht ihm nicht an, dass es ihn gibt. Ohne langen Druck kann ein Druck schon beim Herunterdrücken reagieren statt erst beim Loslassen. Vorbild Nest-Thermostat. Das erste iDrive zeigt, dass ein einzelner Knopf erst bei tiefen, breiten Menüs an Grenzen stößt. Siehe V42, V43 und [04](04_bedienung_und_alarme.md) |
| E60 | **Eine Sache pro Seite, Karussell mit Anschlägen:** Ebene 1 ist ein Karussell. Links stehen die Seiten, die nur bei Bedarf erscheinen (Alarm oder Warnung, Watchdog-Sperre, ATO-Fehler, Wartung aktiv, Aktion läuft), dann die Statusseiten der Messwerte, **ganz rechts immer das Menü**. Ebene 2 sind das Menü und der Bauteiltest. Jede Reihe hat **Anschläge statt eines Kreislaufs**, eine Raste ist ein Schritt. Eine **Paginierung** zeigt beim Drehen die Position, Sonderseiten mit farbigem Punkt (entschieden 24.10.2026) | Vorbild Nest: kein Dashboard, immer nur eine Sache. Listen sind auf 32 px Höhe schlecht lesbar, aber nicht verboten. Mit Anschlag kann man blind bedienen und Rasten zählen: kräftig nach links heißt immer das Wichtigste bzw. „Zurück“, kräftig nach rechts im Karussell immer Menü, egal wie viele Sonderseiten gerade da sind. Im Kreis weiß man ohne Hinsehen nie, wo man ist. Siehe V44 und [04](04_bedienung_und_alarme.md) |
| E61 | **Drehen bewegt den Fokus, Drücken löst aus:** Seiten und Buttons bilden eine Kette wie die Tab-Reihenfolge im Web. Ein Druck löst nur den Button aus, der gerade den Fokus hat. **Was ein Druck bewirkt, steht immer als Text auf der Matrix.** Hat eine Seite den Fokus und kein Button, tut ein Druck nichts. **Keine Popups:** Buttons stehen direkt auf der Seite, die sichere Option ist „nichts tun“ (weiterdrehen oder weggehen). **Funktionen stehen an ihrem Objekt:** Freigeben auf der Fehlerseite, Verlängern, Beenden und Bauteiltest auf der Wartungsseite, Stoppen auf der Aktionsseite. Das Menü ändert sich dadurch nie (entschieden 24.10.2026) | Bisher hing die Bedeutung eines Drucks unsichtbar vom Systemzustand ab (Alarm vor Aktion vor Menü). Dann stoppt ein Druck den Nebel, während die Matrix die Temperatur zeigt, und ins Menü kommt man nicht, solange eine Aktion läuft. Ein Popup ist auf 64 × 32 Pixeln nicht als Overlay zu erkennen. Menüpunkte, die je nach Lage erscheinen, verschieben die übrigen Einträge und zerstören das Muskelgedächtnis. Siehe V41, V45 und [04](04_bedienung_und_alarme.md) |
| E62 | **Vorauswahl nur nach eigener Eingabe:** Ist ein Bildschirm die direkte Folge deiner Eingabe (Menü geöffnet, Unterseite aufgerufen), hat sein erster echter Eintrag den Fokus. Alles, was von selbst erscheint oder auf das man erst zugeht (Aufwecken, Alarm, Vorwarnung der Wartung, automatische Nebelsession), kommt **ohne Auswahl**. **Die erste Eingabe im Dunkeln weckt nur.** „Zurück“ steht links vom ersten Eintrag, hat beim Öffnen aber nie den Fokus (entschieden 24.10.2026) | Im Bedienfluss ist die Aufmerksamkeit schon da, dann spart die Vorauswahl einen Schritt (so auch beim Nest Hub). Wer erst herantritt, womöglich panisch oder im Halbschlaf, soll mit einem Druck nichts auslösen, was er noch nicht gelesen hat. Im Dunkeln steht kein Text auf der Matrix, also darf ein Druck dort nichts tun. **Preis:** Quittieren ist nicht mehr ein einzelner Druck, sondern drehen und drücken. Siehe V41 und [04](04_bedienung_und_alarme.md) |
| E63 | **Nie wegreißen:** Erscheint ein Alarm oder die Vorwarnung der Wartung, während man bedient, bleibt die Anzeige auf der aktuellen Seite. Ton und Paginierung zeigen, dass etwas los ist, der Weg dorthin ist immer „kräftig nach links“. Wer nicht bedient, sieht beim Aufwecken die wichtigste Seite zuerst. **Quittieren** geht über einen beschrifteten Button auf der Alarmseite (Arbeitstitel „Gesehen“, wie in der Web-App). Er beendet nur Ton und Eskalation (E16), **die Information bleibt auf der Seite**, bis der Wert wieder normal ist (entschieden 24.10.2026) | Ein Overlay ist auf 64 × 32 Pixeln nicht als solches erkennbar, und ein Sprung auf eine andere Seite ohne Zustimmung verwirrt. Sekunden zählen nie: Alles, was schnell gehen muss, erledigt das Gerät selbst (Hauptschalter, Watchdog, Laufzeitgrenzen, E6, E7). „Alarm beenden“ wäre als Label falsch, weil Quittieren das Problem nicht beendet. Siehe V46 und [04](04_bedienung_und_alarme.md) |
| E64 | **Zuhause und Zeitablauf:** Nach einer Weile ohne Eingabe kehrt das Gerät nach Hause zurück. Zuhause ist normalerweise der dunkle Ruhezustand, **während der Wartung die Wartungsseite**: Die Anzeige geht dann nicht in den Ruhezustand. Die laufende Wartung ist **auf jeder Seite und im Ruhezustand sichtbar** (Darstellung offen, [08](08_offene_fragen_und_ideen.md)). Wer die Wartungsseite verlässt, beendet die Wartung nicht (entschieden 24.10.2026) | Am Gerät heißt Bedienen meist: aufwecken, draufschauen, weggehen. Die meisten Wege zurück erledigt der Zeitablauf. Die Wartung unterdrückt Alarme. Wer vergisst, dass sie läuft, verlässt sich auf eine Überwachung, die gerade aus ist |
| E65 | **Bauteiltest als Seiten:** erreichbar über „Test“ auf der Wartungsseite. Eine Seite pro Bauteil, mit dem Sensor, an dem man die Wirkung sieht (Heizer und Peltier: Wassertemperatur, Nebler: Luftfeuchte, ATO-Pumpe: Füllstandssensor). **Wer die Seite verlässt, schaltet das Bauteil aus**, es läuft also höchstens das Bauteil der sichtbaren Seite. Der Test endet spätestens mit dem Wartungsmodus (entschieden 24.10.2026) | Ein Bauteil roh einzuschalten ergibt nur Sinn, wenn man sieht, was passiert (E50). Nichts soll roh weiterlaufen, das man nicht mehr sieht. Die Wirkung auf derselben Seite ist eine Handversion des Diagnosemusters (E10) und passt zu „eine Sache pro Seite“ |
| E66 | **Töne als Navigationshilfe:** ein Ton pro Raste beim Blättern, ein anderer am Anschlag, ein Klick beim Auslösen. Sie zählen zu den Bedienungstönen, folgen also der Nachtruhe und sind abschaltbar (entschieden 24.10.2026) | Der Encoder hat keinen fühlbaren Anschlag, der Ton ersetzt ihn. Der Piezo klingt mit kurzen Tonfolgen am besten. Vorbild: der Klick des iPod-Rads |
| E67 | **Encoder auf der Oberseite des Gehäuses.** Die Drehachse steht damit senkrecht (entschieden 26.10.2026) | Folgen: Der Finger bewegt sich beim Drehen waagerecht, das passt zum waagerechten Karussell (Vorbild Apple Watch: Bewegung auf dem Screen folgt der Fingerbewegung, [16](16_vorbilder_drehbedienung.md)). Tropfwasser von oben beim Durchbruch beachten ([02](02_hardware.md)). Welche Drehrichtung „weiter“ bedeutet, wird am Prototyp getestet ([08](08_offene_fragen_und_ideen.md)) |
| E68 | **Encoder: Elma E33-VT652-M45T.** Mechanisch, 16 Rasten bei 16 PPR, Rastmoment 1,5 Ncm, Taster 6 N, Achs- und Frontplattendichtung IP68, kurze Edelstahlachse (Typ 45, 5 mm). Auf ein Trägerplatinchen aus Lochraster gelötet, 4-polige Stiftleiste (GND, A, B, SW). Für den Breadboard-Aufbau ein günstiges Encoder-Modul (entschieden 26.10.2026) | Erfüllt alle Anforderungen aus E59/E60: eine Raste = ein voller Signalzyklus, 22,5° pro Raste lassen sich blind zählen, Taster prellt unter 2 ms. IP68 gegen den Nebel des Mistflow und gegen Tropfwasser von oben, denn der Encoder sitzt auf der Oberseite (E67). Vergoldete Kontakte. Passiv, direkt an 3,3 V. 1,5 statt 2,5 Ncm, weil der Knopf klein wird (1–2 cm) und sich stramme Rasten dann grob anfühlen. Kurze Achse passt unter einen Knopf von höchstens 10 mm Höhe. Teuer (ca. 40 €), aber in der Klasse „abgedichtet, mit Taster, klein, einzeln lieferbar“ die günstigste gefundene Lösung. Siehe V47, V48 und [17](17_encoder.md) |
| E69 | **Leitwert: Atlas Scientific Mini Conductivity K 1.0 Kit** (EZO-EC auf isoliertem Carrier Board, Mini-Sonde K 1.0, dauerhaft tauchbar). Versorgung 3,3 V, Anschluss über I²C (entschieden 26.10.2026) | Günstiger als die DFRobot-Lösung (ca. 200 € statt ca. 241 €), fertige Werte über I²C (E34), galvanische Trennung eingebaut, keine Anforderung an exakt 5 V, Messbereich deckt 200–1000 µS/cm sicher ab. Siehe V49, [09](09_sensorik.md) |
| E70 | **Temperatur nur zweifach:** 2× DS18B20, je an einem eigenen GPIO. Kein dritter Wert, keine 2-aus-3-Logik. Bei Widerspruch oder Ausfall wird das Heizen gesperrt (wie bisher, [03](03_firmware_und_betrieb.md)). Die Temperaturkompensation des Leitwerts nutzt Nr. 1, ersatzweise Nr. 2 (entschieden 26.10.2026) | Ein dritter Wert ist Overkill („Reasonable bleiben“), der Leitwert braucht keinen eigenen Fühler mehr. Gemeinsame Fehler zweier gleicher Fühler fangen die Firmware (85,0 °C, −127 °C, CRC) und die getrennte Montage ab ([09](09_sensorik.md)). Siehe V50 |
| E71 | **Heizer: Nissō NEW Protect Auto Super Mini 20 W** (Marukan Nissō, NHA-110) oder das offenbar baugleiche Modell von **MINEHO**. 12 V DC, 20 W, fester Thermostat 26 °C ± 2,5 °C. **1–2 Stück** im Durchgang zwischen Filterkammer 1 und 2, an F3. Wie viele, klärt Stufe 1 des Stufenplans (entschieden 27.10.2026 als Ziel, noch nicht bestellt) | Läuft direkt an unseren 12 V, kein Wandler. Fertig für Aquarien gebaut, also keine selbst gebaute Abdichtung (V51). Der eigene Thermostat ist eine grobe zweite Grenze außerhalb der Firmware (V6). Fester Wert, also nichts, was er nach dem Abschalten vergessen könnte. Keine Anzeige. Mit 130 × 40 × 16 mm passen zwei in den Durchgang (200 × 75 × 60 mm). Rückfalloption: USB-Heizer mit 5 V. Siehe [19](19_heizung.md) |
| E72 | **Umsetzung in Stufen statt im Endzustand:** erst ein lauffähiges Grundgerät, dann Schritt für Schritt erweitern. Reihenfolge und Prioritäten in [18](18_projektplan.md). Heizen und Kühlen kommen zuletzt, nach eigenem Stufenplan (entschieden 27.10.2026) | Import von Peltier-Kühler und Heizern ist teuer, andere Themen sind wichtiger. Früh etwas Lauffähiges in der Hand. Das Konzept (00–17) bleibt das Zielbild |
| E73 | **Boost-Wandler für den Nebler: Pololu U3V50F24** (12 V → 24 V fest, ±4 %). Eingangsseitig per D4184 geschaltet, ENABLE unbeschaltet. Keine Strommessung am Mistflow (entschieden 27.10.2026) | Gleicher Hersteller wie die Buck-Wandler (D36V50F5, D36V50F6). Feste Spannung, kein Trimmpoti, das sich verstellen kann. Rund 2 A am Ausgang bei 12 V Eingang, der Mistflow braucht höchstens 1 A: Weil Wandler, F4 und Strombudget auf diese 1 A ausgelegt sind, bringt eine Messung nichts mehr. Verpolungs-, Überstrom- und Übertemperaturschutz. 48 × 15 mm, ca. 32 $. Über ENABLE lässt er sich nicht stromlos machen (gibt die Eingangsspannung durch), deshalb das Schalten am Eingang. Die geschaltete Masse betrifft alle D4184-Lasten gleich, der Boost macht das nicht komplizierter ([02](02_hardware.md)). Siehe V53 |
| E74 | **Versorgung des Watchdogs:** Der ATtiny85 bekommt einen **eigenen 3,3-V-Regler MCP1702-3302E/TO** (TO-92, 250 mA, Eingang 2,7–13,2 V) am immer laufenden 5-V-Kreis. Dazu vier Details, damit der Hauptschalter bei fehlender oder wackelnder Versorgung sicher aus ist: **Pull-down an der Basis von BC547 Nr. 2** (Typ seit E82), **Widerstand in jeder Leitung zum ATtiny** (gegen Rückwärts-Speisung über die Schutzdioden), **Reset des ESP32 (EN) über einen kleinen Transistor** (BC547, E82), **Brown-out-Erkennung auf 2,7 V** (Fuse) (entschieden 27.10.2026) | Mit dem Regler des DevKitC würde der ATtiny bei jedem Spannungseinbruch des ESP32 mit neu starten und seinen Eingriffszähler vergessen, die Schleife aus E45 würde nie gezählt. Der eigene Regler kostet wenige Cent. Die Eingangsgrenze von 13,2 V hält auch einen defekten 5-V-Buck aus. Ohne Transistor an EN würde ein stromloser ATtiny den ESP32 dauerhaft im Reset halten: Lasten aus, aber kein Alarm und keine Anzeige. Siehe V54 und [14](14_watchdog_hauptschalter.md) |
| E75 | **Verbindung Watchdog ↔ ESP32:** **Rückmeldung:** Der ESP32 liest die Freigabe des ATtiny über einen Eingang am MCP23017 mit. **Sperre aufheben:** eigene Leitung von einem Ausgang am MCP23017 zum ATtiny, der nur ein **festes Muster** akzeptiert (Größenordnung 3 s durchgehend an), ausgelöst vom Button „Freigeben“ am Encoder (E53). **Die Sperre wird im EEPROM des ATtiny gespeichert** und übersteht einen Stromausfall (entschieden 27.10.2026) | Ohne Rückmeldung kann das Gerät die Sperre nicht anzeigen (E53). Nebenbei erkennt der ESP32 so auch einen stromlosen oder fehlenden Watchdog. Der Encoder hängt am ESP32, die Sperre sitzt im ATtiny, also braucht der Knopfdruck einen Weg dorthin. Das Muster verhindert, dass ein abstürzender ESP32 die Sperre versehentlich aufhebt. Die Sperre heißt „ein Mensch soll draufschauen“, ein Stromausfall ist kein Mensch. Siehe V55 und [14](14_watchdog_hauptschalter.md) |
| E76 | **Umwälzpumpe: flintronic D1 (Jiayaocheng JYC-D1022) statt der DOOA-Originalpumpe.** Mehrere Pumpen getestet, diese war die leiseste, der Durchfluss passt. 5 V, 1–3 W, max. 150 L/h, IPX8. Daten und Namen der Verpackung in [12](12_bestand_dooa.md#umwälzpumpe-ersatz-für-die-dooa-pumpe) | Schlafzimmer: Ruhe geht vor. Läuft am 5-V-Kreis, E58 gilt unverändert (eingetragen 27.10.2026) |
| E77 | **Hauptschalter-Typ: Infineon IPP120P04P4L-03** (P-Kanal-MOSFET, TO-220, bedrahtet, 40 V, max. 3,4 mΩ bei −10 V am Gate, Gate bis −16 V / +5 V) **ohne Kühlkörper**, statt IRF4905 mit Kühlkörper. Nur der Hauptschalter, die D4184 bleiben, die kleinen Transistoren seit E82 BC547 (entschieden 27.10.2026) | Ein eingeschalteter MOSFET wirkt wie ein kleiner Widerstand, die Wärme wächst mit dem Quadrat des Stroms. Bei ca. 10 A: IRF4905 (max. 20 mΩ, warm ca. 30 mΩ) ca. 2–3 W, braucht einen Kühlkörper. Der neue Typ ca. 0,35–0,5 W, ohne Kühlkörper (62 K/W) ca. 20–30 K wärmer als die Luft im Gehäuse. Damit entfällt der Kühlkörper samt Isolierung: Die Metallfahne liegt am geschalteten 12-V-Ausgang, und gerade dieses Stück hat keine eigene Sicherung (E49). Weniger Wärme im Gehäuse. Gleiches Gehäuse und gleiche Beinchen wie der IRF4905, gleiche Schaltung (Pull-up, 2× 2N7000, sanfte Einschaltflanke), ähnliche Gate-Ladung. **Bewusst akzeptiert:** Gate nur bis −16 V statt ±20 V. Am 12-V-Netzteil liegen −12 V an, das passt. Etwas teurer, dafür fällt der Kühlkörper weg. Die D4184 schalten low-side und tragen nur den Strom ihrer Last, die 2N7000 nur Steuersignale, für sie ändert sich nichts. Siehe V56 und [14](14_watchdog_hauptschalter.md) |
| E78 | **Bauform „Rucksack“:** Alle Bauteile des Geräts sitzen in **einem Gehäuse, das sich hinten an das Becken hängt** wie der DYT AQ-75C und von vorne kaum zu sehen ist. Oben eine **Brücke über der Beckenkante** mit Matrix und Encoder. Darunter der Kühlkörper mit Lüfter des AQ-75C, unter diesem verlängert sich das Gehäuse nach unten (Platinen, CO2-Anlage mit 16-g-Patrone, ganz unten die Pumpen). **Alles, was ins Becken geht** (Rohre des Kühlers, Sensorkabel, Schläuche, Nebler), läuft gebündelt durch die Brücke von oben ins Wasser. Das Netzteil bleibt unter dem Tisch (E29). Ersetzt die frühere Regel „Elektronik oberhalb und abseits der Wasserlinie“ (entschieden 27.10.2026) | Unauffällig, ein Gerät statt vieler Einzelteile, die Mechanik des AQ-75C ist das Vorbild. Über dem Becken war für Kühler, Pumpen und CO2 kein Platz. Folge: Die Elektronik liegt neben dem Becken und teilweise **unter der Wasserlinie**. Schutz gegen Wasser deshalb durch die Konstruktion (dichte Brücke, Rinne unter dem Kühlkörper, Pumpen ganz unten, Schlitze im Boden, siehe „Gehäuse und Kabelführung“ in [02](02_hardware.md)) und den Leckagesensor (E79). Die Gestaltung des Gehäuses im Einzelnen ist nicht Teil des Konzepts. Standort der Tanks offen ([08](08_offene_fragen_und_ideen.md)) |
| E79 | **Leckagesensor: einer, im Boden des Rucksacks** (E78), unter den Pumpen und vor den Schlitzen, am vorhandenen Eingang des MCP23017. **Reaktion:** Wasserquellen stoppen (Nebler, ATO- und Dünger-Pumpe) und Alarm. Heizer, Peltier und Umwälzpumpe laufen weiter, der **Hauptschalter bleibt unberührt** (V57). **Kein verkabelter Sensor unter dem Becken oder an den Tanks** (V58). **Modell: Adafruit Simple Water Detection Sensor with Digital Output (4965)** (entschieden 27.10.2026) | Im Rucksackboden sammelt sich alles, was im Gerät ausläuft: abgesprungener Pumpenschlauch, Kondensat, Wasser von der Brücke. Dort kann das Gerät auch etwas tun, nämlich die Quelle abstellen. Ein Fehlalarm kostet nur etwas Nebel und eine verschobene Nachfüllung, die Temperatur bleibt geregelt. **Modell:** Leitender Sensor statt optischem, weil er schon auf einen Tropfen reagiert und keine Mulde braucht. Der Transistor auf der Platine verstärkt, das hilft bei Osmosewasser und Kondensat, die kaum leiten. Ausgang aktiv High: Reißt das Signalkabel ab, zieht der Pull-up des MCP23017 den Eingang hoch, und das Gerät meldet ein Leck statt still zu bleiben |
| E80 | **Verwechslungsschutz der 12-V-Ausgänge durch Beschriftung** statt unterschiedlicher Stecker- oder Buchsenformen. Kabel und Anschlüsse am Gerät werden eindeutig beschriftet. Gilt für CO2-Ventil, Heizer und Nebler. Mistflow und CO2-Ventil haben nachweislich denselben Hohlstecker: Die Netzteile lassen sich tauschen und sitzen ohne Wackeln (entschieden 27.10.2026) | Einheitliche Stecker sind einfacher zu beschaffen, und das Ventil und der Nebler bleiben mit ihren Original-Netzteilen einzeln testbar. Die Anschlüsse werden selten umgesteckt, eine Beschriftung reicht (Nutzer, 27.10.2026). Die Reaktion des Geräts bleibt unabhängig davon: Heizen nur nach Temperatur, CO2 nur nach Zeitplan |
| E81 | **Netzteil-Anschluss: GST220A12-R7B** (Standardvariante: 4-poliger Power-DIN-Stecker mit Verriegelung, Kabel 4 × 16 AWG, 1 m, je zwei Adern pro Pol, Pin 1 und 4 Plus, Pin 2 und 3 Minus) **mit Einbaubuchse Kycon KPJX-PM-4S** in der Gehäusewand. Von der Buchse je Pol eine Ader **2,5 mm²** zu Schraubklemmen auf der Platine (entschieden 27.10.2026) | Im Betrieb zieht das Gerät höchstens ca. 11 A, die 20 A gelten für den Fehlerfall vor den Zweigsicherungen (E49). Die Buchse hat 7,5 A pro Kontakt, mit zwei Kontakten pro Pol also 15 A: genug für den Betrieb, nur im schmalen Überlastbereich des Netzteils (ca. 16–20 A) bewusst in Kauf genommen. Einbauvariante, weil die Platinenversion nicht ins 2,54-mm-Raster passt. Das Netzteil bleibt unverändert und ohne Werkzeug tauschbar. Siehe V59, V60 |
| E82 | **Kleine Schalttransistoren: BC547** (NPN-Bipolartransistor, TO-92, bedrahtet) statt 2N7000, an allen drei Stellen: **2× in Reihe am Gate des Hauptschalters** (ESP32 und Watchdog) und **am Reset (EN) des ESP32**. Je Transistor ein **Basiswiderstand** (Größenordnung 10 kΩ) und ein **Pull-down an der Basis** (Größenordnung 100 kΩ). Die **Rückmeldung an den MCP23017 (E75) wird vor dem Basiswiderstand** an der Leitung vom ATtiny abgegriffen (entschieden 27.10.2026) | Der 2N7000 schaltet laut Datenblatt je nach Exemplar erst zwischen 0,8 und 3 V sicher ein, an 3,3 V knapp: Im ungünstigsten Fall ginge der Hauptschalter nicht an. Ein Bipolartransistor leitet schon ab ca. 0,7 V an der Basis, bei jedem Exemplar. Ein Typ für alle drei Stellen, Cent-Artikel, überall lieferbar. An der Basis liegen beim Einschalten nur ca. 0,7 V, deshalb wird die Rückmeldung davor abgegriffen. Eingeschaltet liegt das Gate des Hauptschalters bei ca. 0,2 V (ca. −12 V gegenüber Plus, erlaubt −16 V). Siehe V61 |
| E83 | **MCP23017 an 3,3 V**, aus demselben Regler wie der ESP32 (auf dem DevKitC). Alle Pull-ups an seinen Pins gehen auf **3,3 V**. Der Pull-up am Gate der Umwälzpumpe hängt seit E95 nicht mehr an einem Pin des MCP23017, sondern über einen BC547 entkoppelt an 5 V (geändert 28.10.2026). Passen Peripherie-Bausteine nicht zu 3,3 V, werden sie angepasst, nicht der MCP23017 (entschieden 27.10.2026) | I²C zum ESP32 ohne Pegelwandler. D4184, Füllstandssensoren (Spannungsteiler auf 3,3 V), Leckagesensor und ATtiny arbeiten ohnehin mit 3,3 V. Fällt dieser Regler aus, sind ESP32 und MCP23017 gemeinsam aus, alle Pins hochohmig: Pull-downs halten die Lasten aus, also genau der sichere Zustand. (Die Umwälzpumpe lief dabei mit dem Pull-up auf 3,3 V gerade nicht weiter, Fund vom 28.10.2026, gelöst durch E95.) Ein Pull-up auf 5 V würde einen Pin des MCP23017 überlasten, solange er nach einem Reset Eingang ist. Einzige bekannte Ausnahme: die H-Brücke BTS7960, deren Module meist 5-V-Eingänge haben, wird in Stufe 4 angepasst ([08](08_offene_fragen_und_ideen.md)) |
| E84 | **RTC: DFRobot Fermion DFR0821 mit DS3232** statt eines DS3231-Moduls, Knopfzelle CR1220, Versorgung 3,3 V. **Freilaufdiode am CO2-Ventil: 1N4007** (entschieden 27.10.2026) | Der DS3232 ist der DS3231 mit 236 Byte batteriegepuffertem Speicher, sonst gleich (Genauigkeit, Register, Bibliotheken). Der Speicher nutzt sich nicht ab und übersteht Stromausfälle: passt für Wartungszustand und Neustart-Vermerk, für die bisher Flash mit Verschleiß vorgesehen war. Laut Schaltplan keine Ladeschaltung (Problem der billigen ZS-042-Module mit normalen Batterien), kompaktes Markenmodul. 1N4007: Standarddiode, 1 A, reicht für ein Ventil, das wenige Male am Tag schaltet |
| E85 | **Piezo zunächst nur an 5 V**, angesteuert über einen BC547 (PWM vom ESP32), Lautstärke über das Tastverhältnis. **12-V-Stufe vorbereitet, nicht verbaut:** BC557 und Schottky-Diode 1N5819 werden mitbestellt, der Steuerpin am MCP23017 bleibt reserviert. Eingebaut wird sie nur, wenn der Alarm im Gehäuse zu leise ist oder schlecht klingt; die 12 V kommen dann von **vor** dem Hauptschalter (genauer: hinter F1, über 100 Ω, E91). **ATtiny-Programmer: vorhandener Arduino Uno** („Arduino as ISP“), der ATtiny wird dafür aus dem Sockel genommen und außerhalb der Schaltung programmiert (entschieden 27.10.2026) | Agil (E72): erst die einfache Schaltung, Umbau nur bei Bedarf. Volles Tastverhältnis bei 5 V klingt sauber, nur leiser als bei 12 V. Leise Bedienungstöne über das Tastverhältnis klingen etwas dünner ([04](04_bedienung_und_alarme.md)), das wird im Test mit bewertet. Die 12-V-Teile kosten Cent. Der Uno arbeitet mit 5 V, der ATtiny auf der Platine mit 3,3 V und ist mit ESP32-Leitungen verbunden. Außerhalb programmiert kommen die 5 V nicht in die Schaltung, ein Programmer muss nicht gekauft werden |
| E86 | **Ausführung der Leistungspfade und der Masse** (von Claude gewählt, Bestätigung im PR, 28.10.2026): Jede Verbindung über ca. 1 A läuft als **Draht im Querschnitt der Leitung**, direkt von Lötpunkt zu Lötpunkt, nicht über die Kupferbahnen der Platine. Die **Einspeiseklemme** ist für mindestens 20 A ausgelegt (z. B. Phoenix Contact MKDS 3/2-5,08, 24 A). **Masse als Stern:** Leistungsmasse und Signalmasse laufen getrennt zum Minus der Einspeiseklemme. Elko 470 µF am 5-V-Kreis. Alle sechs Sicherungshalter werden mit Prio 2 eingelötet, die Sicherung kommt mit der Last | Für die Bahnen der EPLZON-Platinen ist keine Belastbarkeit angegeben, sie sind für Signale gedacht. Günstige 5,08-mm-Klemmen sind oft nur für 8–16 A ausgelegt, vor den Zweigsicherungen gelten 20 A (E49). Der Stern verhindert, dass der Strom des Peltier durch die Masseleitung der Sensoren fließt. Plätze und Leitungen werden gleich fürs Zielbild angelegt (E72). Details in der Verbindungstabelle, Baugruppe A |
| E87 | **Hauptschalter-Beschaltung** (von Claude gewählt, Bestätigung im PR, 28.10.2026): **10 kΩ** Gate–Source (aus ohne Signal), **2,2 kΩ** vom Gate zur BC547-Kette, damit liegen eingeschaltet ca. −9,8 V am Gate. **Sanftes Einschalten:** 220 nF (Folie) zwischen Gate und Drain, 3,3 µF (Keramik) zwischen Gate und Source. **Puffer-Elko 1000 µF / 25 V** an der Einspeisung vor dem Hauptschalter. Die BC547 je mit 10 kΩ Basiswiderstand und 100 kΩ Pull-down, am EN des ESP32 zusätzlich 220 Ω in der Kollektorleitung | Der Widerstand des IPP120P04P4L-03 ist bei −10 V angegeben (höchstens 3,4 mΩ), −16 V sind erlaubt, auch bei 12,6 V Netzteilspannung bleibt es unter −10,3 V. Ein Kondensator nur zwischen Gate und Source würde das eigentliche Umschalten nicht bremsen, weil es im Miller-Plateau in Mikrosekunden passiert. Der Kondensator zwischen Gate und Drain begrenzt den Anstieg auf ca. 16 V pro ms. Ohne den Kondensator zwischen Gate und Source würde er Q1 beim Einstecken des laufenden Netzteils kurz einschalten. Folge: Q1 schaltet ca. 3 ms nach der Freigabe ein und ca. 45 ms nach dem Wegnehmen aus, beides harmlos. Prüfung am Prototyp bleibt ([08](08_offene_fragen_und_ideen.md)). Siehe [14](14_watchdog_hauptschalter.md) |
| E88 | **ATtiny85-Pinbelegung** (von Claude gewählt, Bestätigung im PR, 28.10.2026): PB3 (Pin 2) Freigabe und Rückmeldung, PB4 (Pin 3) Reset des ESP32, PB2 (Pin 7) Lebenszeichen, PB0 (Pin 5) Sperre aufheben, PB1 (Pin 6) frei, RESET (Pin 1) mit 10 kΩ Pull-up, ohne Kondensator. 10 kΩ in jeder Leitung, **100 kΩ Pull-down an jedem Eingang** des ATtiny. Die Rückmeldung geht über 10 kΩ an den MCP23017, dort 100 kΩ nach GND, interner Pull-up aus | Die beiden Ausgänge liegen nicht auf ISP-Pins: Würde der ATtiny doch in der Schaltung programmiert, zucken Freigabe und Reset nicht. Die Pull-downs an den Eingängen sorgen dafür, dass ein ESP32 im Reset sauber Low liefert statt Störungen, die als Lebenszeichen zählen könnten. Ein Pull-up am MCP23017 würde einen stromlosen ATtiny über die Rückmeldeleitung mitversorgen (E74). Siehe [14](14_watchdog_hauptschalter.md) |
| E89 | **Pinzuordnung ESP32-S3-DevKitC-1 und MCP23017** (von Claude gewählt, Bestätigung im PR, 28.10.2026), Tabelle in der Verbindungstabelle, Baugruppe C. Regeln: **GPIO38** (RGB-LED des Boards), **GPIO44** (UART-Empfang, vom USB-UART-Wandler getrieben) und GPIO19/20 (USB) bleiben frei, es bleiben **32 Pins**. Strapping-Pins (0, 3, 45, 46), GPIO43 und GPIO18 nur für die Farbdaten der Matrix. Lasten, Hauptschalter und Lebenszeichen nur an Pins ohne Pull-up und ohne High-Puls beim Start. Programmieren und Konsole über das native USB. Am MCP23017 Port A für Lasten, Port B für Eingänge, **GPA7 und GPB7 nur als Ausgänge** | Laut Datenblatt (Tabellen 2-1 und 2-2) haben GPIO0, 43, 44 beim Reset einen Pull-up, GPIO39 danach, GPIO18 einen High-Puls beim Einschalten. GPIO1–14 und 17 haben nur einen Low-Puls, das ist für Lasten mit Pull-down harmlos. Die Pin-Bilanz in [02](02_hardware.md) rechnete mit 34 Pins, RGB-LED und UART-Empfang waren nicht berücksichtigt. Laut aktuellem Datenblatt des MCP23017 können GPA7 und GPB7 nur Ausgang sein. Werden nach dem Matrix-Test zwei Adressleitungen frei, sind es GPIO47 und GPIO48 |
| E90 | **Matrix-Anschluss** (von Claude gewählt, Bestätigung im PR, 28.10.2026): Die beiden 74HCT245 arbeiten fest von A nach B und sind immer freigegeben. **OE bekommt 10 kΩ Pull-up** vor dem Pegelwandler, unbenutzte Eingänge liegen an GND. **E geht über einen Jumper**, der erst nach Messung von HUB75-Pin 8 gesteckt wird. Ausführung auf dem Breadboard mit dem **Adafruit IDC Breakout Helper 2x8 (2104)**, auf der Platine ein **Wannenstecker 2 × 8** (beides Vorgabe des Nutzers im Auftrag vom 28.10.2026) | Ohne aktives Signal ist die Matrix dunkel, keine Zeile bleibt mit voller Last stehen ([13](13_led_matrix.md)). OE liegt deshalb auf einem normalen Pin: Die Strapping-Pins 45 und 46 brauchen beim Start Low. Auf manchen Panels ist Pin 8 GND statt E, dann würde der Pegelwandler gegen Masse treiben. Der Wannenstecker lässt das Kabel nur richtig herum zu |
| E91 | **Encoder und Piezo** (von Claude gewählt, Bestätigung im PR, 28.10.2026): Encoder wie in [17](17_encoder.md) (10 kΩ Pull-up, 10 kΩ und 10 nF), jetzt bestätigt, das KY-040 auf dem Breadboard an 3,3 V. Piezo über BC547 mit 4,7 kΩ Basiswiderstand und 100 kΩ Pull-down, **100 Ω** gegen den Ladestromstoß, **1 kΩ Entladewiderstand** parallel, Schottky-Diode 1N5819 immer im 5-V-Pfad. 12-V-Option: BC557, angesteuert über einen BC547 vom MCP23017 (GPA7), 12 V **hinter F1** über 100 Ω | Der Piezo ist elektrisch ein Kondensator (ca. 12 nF beim Schwestertyp PKM22EPPH4005). Mit 1 kΩ entlädt er sich in ca. 15 µs, eine halbe Periode bei 4 kHz dauert 125 µs. Der BC557 schaltet 12 V und braucht deshalb einen eigenen Transistor als Pegelwandler, der MCP23017 kann nur 3,3 V. Ein Abgriff direkt am Eingang wäre ungesichert gewesen. Hinter F1 und mit 100 Ω begrenzt ein Kurzschluss im Piezo-Kabel den Strom auf ca. 0,1 A, F1 und der 5-V-Kreis bleiben unberührt. Ergänzt E85 |
| E92 | **Füllstand SEN0205: Schottky-Diode und Pull-up statt Spannungsteiler** (von Claude gewählt, Bestätigung im PR, 28.10.2026): Je Sensor eine **BAT85** (Kathode zum Sensor) und **10 kΩ Pull-up auf 3,3 V** am Eingang des MCP23017. **Fällt das Kabel ab, liest das Gerät „nass“** | Der Sensor liefert im Wasser High, in Luft Low. Mit einem Spannungsteiler hätte ein abgefallenes Kabel „trocken“ gemeldet: Der Arbeitssensor hätte die Pumpe laufen lassen, der Überfüllschutz wäre stumm gewesen. Mit Diode und Pull-up meldet ein Kabelbruch „nass“, die ATO pumpt nicht, der Überfüllschutz löst Alarm aus, die Plausibilitätsregel „X Tage kein Nachfüllen“ (E32) fängt den Rest. Low zieht über die Diode auf ca. 0,3 V, sicher unter der Schwelle von 0,66 V. Siehe V62 |
| E93 | **Lichtsensor-Modul: Adafruit VEML7700 (4162)** an 3,3 V, I²C-Pull-ups **4,7 kΩ** auf der Hauptplatine (von Claude gewählt, Bestätigung im PR, 28.10.2026) | Das Modul fehlte bisher in der Bauteilliste. Stiftleiste im 2,54-mm-Raster, eigene Pull-ups an seiner Versorgung, verbreitete Bibliotheken. Alle Pull-ups am Bus zusammen ca. 1,5–2,5 kΩ, unter 3 mA |
| E94 | **D4184-Module: Bauform mit zwei MOSFETs ohne Optokoppler, zusätzlicher Pull-down 10 kΩ direkt an der Eingangsklemme jedes Moduls** (außer Umwälzpumpe) (von Claude gewählt, Bestätigung im PR, 28.10.2026) | Unter dem Namen gibt es zwei Bauformen. Die mit Optokoppler erzeugt die Gate-Spannung aus der Lastspannung und arbeitet erst ab ca. 6 V, für die 5-V-Umwälzpumpe ungeeignet. Ob die gemeinte Bauform einen Pull-down am Gate hat, war aus Beschreibungen nicht sicher zu klären ([08](08_offene_fragen_und_ideen.md)). Mit eigenem Pull-down an der Klemme ist das egal, und der Eingang bleibt auch bei abgefallenem Steuerkabel aus |
| E95 | **Umwälzpumpe: Pull-up 1 kΩ auf 5 V am Eingang ihres D4184, abgeschaltet über einen BC547**, den der MCP23017 (GPA2) ansteuert: High = Pumpe aus. Der USB-Stecker der Pumpe wird abgeschnitten, das Kabel bekommt einen **JST-XH-Stecker, 2-polig** (seit E99, geändert 28.10.2026, vorher Schraubklemme, V66) (von Claude gewählt, Bestätigung im PR, 28.10.2026) | Mit dem Pull-up auf 3,3 V (E58, E83) wäre die Pumpe gerade dann stehen geblieben, wenn der 3,3-V-Regler ausfällt. Jetzt läuft sie ohne Signal, solange 5 V da sind. Die 5 V geben auch dann genug Gate-Spannung, wenn das Modul einen eigenen Pull-down hat. Der MCP23017 sieht keine 5 V (E83). Der Stecker passt nicht durch die Kabelverschraubung der Brücke, und sein Metallgehäuse könnte die geschaltete Masse überbrücken. Siehe V63 |
| E96 | **Dosierpumpen high-side: je ein IPP120P04P4L-03 in der Plus-Leitung** von 6 V, angesteuert über einen BC547 vom ESP32, Gate über 1 kΩ nach unten (ca. −5,5 V), 10 kΩ Gate–Source. Servo-Leitung mit 1 kΩ in Reihe und 10 kΩ nach GND, Elko 1000 µF am Ausgang des Pumpen-Buck (von Claude gewählt, Bestätigung im PR, 28.10.2026) | Die DFR0523 haben Signal und Masse am selben Stecker. Ein D4184 auf der Masse-Seite hätte ihre Masse abgetrennt, der Strom hätte sich den Rückweg über die Servo-Leitung in den ESP32 gesucht, das Problem, wegen dem der Hauptschalter high-side ist (E43). Gleicher Typ wie der Hauptschalter, also ein Ersatzteil, bedrahtet, ohne Kühlkörper (bei 1,8 A wenige mW). Der Datenblattwert gilt ab −4,5 V. **Je ein Schalter pro Pumpe, nicht ein gemeinsamer:** Läuft der Treiber einer Pumpe defekt von selbst, läuft er so nur in seinem eigenen Dosierfenster. Mit einem gemeinsamen Schalter liefe eine defekte Dünger-Pumpe bei jedem Nachfüllen mit, ohne dass es ein Sensor bemerkt (V67). Ersetzt den D4184 aus E42. Siehe V64 |
| E97 | **Ein Gate für beide Heizer, Peltier in Stufe 3 über D4184 am MCP23017** (von Claude gewählt, Bestätigung im PR, 28.10.2026): Beide Heizer hängen an einem D4184 (GPIO21), kein zweites Heizer-Gate. In Stufe 3 schaltet ein D4184 an F2 das Peltier, sein Gate hängt an **GPA3**, der in Stufe 4 zur Steuerleitung RPWM der H-Brücke wird. Kein ESP32-Pin für das Peltier | Die ESP32-Pins sind voll (E89). Ein zweites Gate bringt keine Sicherheit: Ein durchlegierter MOSFET wird über den Hauptschalter abgeschaltet (E6), egal wie viele es sind. Es wäre nur bequemer (einzeln testen, Leistung stufen). Werden nach dem Matrix-Test GPIO47/48 frei, ist es ein Kandidat, nach dem zweiten I²C-Bus (E100). Das Peltier hängt wie der Nebler hinter dem Hauptschalter, bei hängendem I²C-Bus schaltet der ESP32 ihn ab (Logik von E46). Der Pin von Stufe 3 ist derselbe wie in Stufe 4, es braucht keinen zusätzlichen. Siehe V65 |
| E98 | **Lüfter-Anschluss** (von Claude gewählt, Bestätigung im PR, 28.10.2026): +12 V von F2, **Masse fest an GND, nie an den geschalteten Minuspol des Peltier**. PWM über einen BC547 als offenen Kollektor (in der Firmware invertiert), Tacho mit 4,7 kΩ auf 3,3 V und 100 nF. 4-polige Lüfter-Stiftleiste wie auf PC-Mainboards | Laut Noctua zieht der Lüfter seinen PWM-Eingang intern auf 3,3 oder 5 V hoch, ein direkt treibender 3,3-V-Pin würde dann gegen 5 V arbeiten. Ohne Signal läuft der Lüfter voll, das passiert aber nur bei eingeschaltetem Hauptschalter, also bei laufendem ESP32. Hinge seine Masse am D4184 des Peltier, flösse sein Strom bei ausgeschaltetem Peltier über PWM- und Tacho-Leitung in den ESP32 |
| E99 | **Steckerregel** (Nutzer, 28.10.2026): **1. Erstaufbau mit den mitgelieferten Kabeln**, also Dupont-Buchsen auf Stiftleisten. Damit wird getestet. **2. Nach den Tests** bekommt jedes Kabel, das dauerhaft von der Platine abgeht und unter ca. 3 A führt, einen **JST-XH**-Stecker (Raster 2,50 mm, rastet ein, nur richtig herum steckbar), Farbe möglichst schwarz. Die Buchse sitzt auf der Platine. **3. An gekauften Teilen wird nichts abgeschnitten.** Hat ein Teil eine eigene Buchse (Gravity PH2.0 an den DFRobot-Teilen, JST PH am Adafruit 4965), bekommt es für den Endausbau ein eigenes Kabel PH2.0 → XH, das Original-Kabel bleibt unbeschädigt. Ausnahme: Teile, die ohnehin umgebaut werden (Umwälzpumpe, E95). **4. Unverändert:** Leistung über ca. 3 A über Schraubklemmen 5,08 mm (E49), Ausgänge am Gehäuse als Hohlstecker (E80), Stecker, die ein Bauteil vorgibt (Power-DIN E81, HUB75-Wannenstecker E90, Lüfter E98). **5. Direkt mit XH**, ohne Umweg über Dupont: Matrix-Strom (X5) und Umwälzpumpe (X17). XH-Kontakte nehmen nur Adern bis ca. 0,33 mm² (AWG 22). Für den Matrix-Strom (bis 2 A, in der Firmware auf 1 A gedeckelt) deshalb vorgecrimpte Kabel mit AWG 22, an die offenen Adern des Panel-Kabels gelötet | Dupont-Buchsen rasten nicht ein, können abfallen und lassen sich verdreht stecken. Ein abgefallenes Füllstands- oder Leckkabel ist bei diesem Gerät ein Sicherheitsthema. Ein Stecksystem für alle Kabel heißt eine Box statt vieler. Erst testen, dann umrüsten: Beim Erstaufbau ändert sich noch viel, und ungeschnittene Original-Kabel lassen jedes Teil einzeln tauschen und am Tisch testen. Siehe V66 |
| E100 | **Freie Pins nach dem Matrix-Test zuerst für einen zweiten I²C-Bus** (von Claude gewählt, im Review von PR #13 bestätigt und vereinfacht, 28.10.2026): Werden GPIO47/48 frei, bekommt der MCP23017 einen Bus für sich allein. RTC, EZO-EC und Lichtsensor kommen an einen zweiten Bus mit eigenen Pull-ups. Bis dahin fängt der Ablauf MA1 der Firmware einen hängenden Bus ab ([Ausfallanalyse](../../hardware/ausfallanalyse.md)) | Hinweis des Nutzers vom 28.10.2026: Der I²C-Bus ist ein gemeinsamer Engpass. Hängt er, frieren die Ausgänge des MCP23017 ein (CO2, Nebler, Peltier), und Füllstand und Leck sind unlesbar. Das längste I²C-Kabel führt zum Lichtsensor in der Brücke, direkt über Wasser und Nebel. Der ESP32-S3 hat zwei I²C-Steuerungen. Auf einem eigenen Bus können nicht sicherheitsrelevante Bausteine die Sicherheitssignale nicht mehr blockieren. Das zweite Heizer-Gate (E97) bringt nur Komfort und kommt danach |
| E101 | **Rückmeldung des Hauptschalters und Selbsttest** (von Claude gewählt, im Review von PR #13 bestätigt und vereinfacht, 28.10.2026): Spannungsteiler 27 kΩ / 10 kΩ von `+12V_SW` auf GPB6 des MCP23017, dazu 100 nF. Die Firmware prüft bei jedem Start in fünf Schritten jede Stufe einzeln: Q1, die BC547 von ESP32 und Watchdog, den Gate-Pull-up. Von Hand lässt sich der Test im Bauteiltest auslösen (Neustart, dann Test), damit ist auch der Watchdog geprüft. Kein regelmäßiger Test im Betrieb. Voraussetzung: Der Watchdog gibt erst nach den ersten Lebenszeichen frei | Ein durchlegierter Hauptschalter, ein durchlegierter BC547 oder ein offener Gate-Pull-up ist still: Danach hat jede Last nur noch einen Schalter, und erst der zweite Fehler wäre gefährlich. Mit der Rückmeldung wird aus „niemand merkt es“ ein Test bei jedem Start. Zwei Widerstände und ein bisher freier Pin. Nebenbei sieht die Firmware, ob der Hauptschalter überhaupt angeht. **Nur beim Start:** Im Betrieb gibt der Watchdog frei und lässt sich nur abschalten, indem der ESP32 keine Lebenszeichen mehr schickt, dann startet er ihn aber neu. Ein Test in jeder Wartung bräuchte jedes Mal einen Neustart. Ein Schalter, der zwischen zwei Starts ausfällt, bleibt bis zum nächsten Start unbemerkt. Akzeptiert, weil erst ein zweiter Fehler gefährlich wird (E104) |
| E102 | **Rückmeldung des CO2-Schalters** (von Claude gewählt, im Review von PR #13 bestätigt und vereinfacht, 28.10.2026): Spannungsteiler 27 kΩ / 10 kΩ vom geschalteten Minuspol des CO2-Ventils auf GPA6 des MCP23017, dazu 100 nF. Bei eingeschaltetem Hauptschalter: High = Ventil stromlos, Low = Ventil bestromt. Passt es nicht zum Sollzustand, Hauptschalter aus und Alarm. Die Prüfung gilt nur, solange CO2 eingeschaltet ist. Ist CO2 ausgeschaltet, zeigt ein Low nur einen Hinweis | Ein durchlegierter D4184 am CO2-Ventil würde nachts CO2 einleiten, und ohne pH-Sonde (E33) merkt es das Gerät nicht, es bliebe nur das Nadelventil. CO2 ist die Last mit der schnellsten tödlichen Wirkung. Ein abgezogenes Ventilkabel sieht genauso aus wie ein durchlegierter Schalter (beide Low). Deshalb gilt die Prüfung nur bei eingeschaltetem CO2: Beim Flaschenwechsel schaltet man CO2 aus, dann gibt es keinen Fehlalarm. Ein zusätzlicher Widerstand könnte beides unterscheiden, ist aber nicht nötig (E104). Über den Teiler fließen 0,3 mA am Schalter vorbei, das Ventil bleibt zu. Ein mechanisch klemmendes Ventil erkennt sie nicht (bewusst akzeptiert) |
| E103 | **Abgänge nach außen absichern** (von Claude gewählt, im Review von PR #13 bestätigt und vereinfacht, 28.10.2026): Umwälzpumpe und Matrix bekommen auf der 5-V-Seite je eine eigene Feinsicherung im selben Halter wie F1–F6: **F7 1 A F** (Umwälzpumpe), **F8 2,5 A F** (Matrix), beide **flink**. Füllstandssensoren, Temperaturfühler, Leckagesensor und Lichtsensor bekommen je **47 Ω** in ihrer Versorgung, 0,6 W, an den Füllstandssensoren (5 V) 1 W | Diese Kabel liegen im Wasser, im Rucksackboden oder in der Brücke über dem Nebel. Die 12-V-Lasten hatten schon eigene Sicherungen (E48), die 5-V- und 3,3-V-Abgänge nicht: Ein nasses Kabel hätte den ganzen 5-V-Kreis zusammenbrechen lassen, mit ESP32, Watchdog und Alarm. Jetzt fällt nur das betroffene Teil aus, Regelung und Alarm laufen weiter, vielleicht nach einem Neustart. **Flink**, weil der 5-V-Wandler einen Kurzschluss selbst auf wenige Ampere begrenzt: Bei so wenig Überstrom bräuchte eine träge Sicherung Sekunden bis Minuten. 47 Ω begrenzen einen Kurzschluss auf ca. 0,1 A. Die Widerstände halten das auf Dauer aus (0,23 W an 3,3 V, 0,53 W an 5 V). Im Betrieb fallen bei den kleinen Strömen der Sensoren wenige Zehntel Volt ab, bei den Füllstandssensoren bis ca. 1 V, sie laufen laut Hersteller auch an 3,3 V. Der Encoder braucht nichts, sein Kabel führt keine Versorgung |
| E104 | **Regel für Maßnahmen: so einfach wie möglich** (Wunsch des Nutzers, 28.10.2026): Neue Hardware zur Absicherung nur, wenn ohne sie ein Fehler die Tiere gefährden kann, den niemand bemerkt, **und** wenn wenige einfache Teile reichen (Widerstände, Sicherungen). Sonst eine einfache Regel in der Firmware oder ein bewusst akzeptiertes Restrisiko. Gilt für alle weiteren Reviews ([15](15_review.md)) | Jedes zusätzliche Teil ist selbst eine Fehlerquelle: mehr Lötstellen, mehr Firmware, mehr, was man verstehen und testen muss. Ein Projekt, das immer komplexer wird, wird dadurch nicht sicherer. Angewendet auf die Ausfallanalyse: kein Notbetrieb (V68), keine Schutzdiode (V69), Selbsttest nur beim Start (E101), CO2-Prüfung ohne Zusatzwiderstand (E102), feste Obergrenze statt Diagnose (E105) |
| E105 | **Feste Obergrenze der Wassertemperatur** (von Claude gewählt, im Review von PR #13 bestätigt, 28.10.2026): Über **27 °C** schaltet die Firmware den Hauptschalter aus, egal warum es so warm ist, und gibt Alarm. Unter **26 °C** darf er wieder an. Schutzregel, in der Web-App nicht verstellbar ([03](03_firmware_und_betrieb.md), Verriegelungen) | Fängt einen durchlegierten Heizer- oder Nebler-Schalter ab, lange bevor der Thermostat im Heizer greift (im ungünstigsten Fall erst bei 28,5 °C, für die Caridina schon gefährlich, [19](19_heizung.md)). Ersetzt die geplante Diagnose „Temperatur steigt, obwohl nichts heizt“: Die hätte ohne Raumfühler im Sommer Fehlalarme ausgelöst, wenn das Wasser mit dem Zimmer wärmer wird. Wird es im Sommer über 27 °C warm, stehen CO2, Dünger und Nachfüllen, bis es abkühlt. Das ist gewollt, Alarm gibt es ohnehin |

## Verworfen und warum

### V1 · Raspberry Pi als Controller
- Vollwertiges Linux = mehr, was schiefgehen kann (Updates, volle Platte, hängende Prozesse).
- **SD-Karte kann bei Stromausfall korrumpieren**, genau das abzusichernde Szenario.
- Boot dauert 20–60 Sekunden statt unter einer Sekunde; Pins in der Zeit undefiniert, Regelung steht.
- Linux nicht echtzeitfähig.
- Verbraucht mehr Strom als ein ESP32.
- Seine Stärken (Rechenleistung, großes Display, Server) werden nicht gebraucht.

### V2 · Die Kritikpunkte am ESP32 (geprüft, kein Ausschlussgrund)
| Kritik | Bewertung |
|---|---|
| Pins flackern beim Booten | **Stimmt.** Lösung: sichere Pins, Pull-downs. Gilt für jeden Controller |
| Analoge Messung ungenau | Stimmt, aber irrelevant: Alle Sensoren liefern digitale Werte |
| Hoher Stromverbrauch | Nur bei Batteriebetrieb relevant |
| PWM software-emuliert | **Falsch.** Der ESP32 hat Hardware-PWM. Stammt vermutlich vom ESP8266 |

### V3 · ESPHome + Home Assistant
Kein Home-Assistant-Server vorhanden, und Apple Home spricht Matter, nicht ESPHome. Die Firmware muss selbst ein Matter-Gerät sein. Damit ist auch das klassische ESP32-DevKit nicht mehr erste Wahl.

### V4 · Raspberry Pi als Heimserver für die Plattform
- **Kann den Stromausfall-Alarm nicht leisten:** fällt beim selben Stromausfall aus wie das Becken.
- **Zugriff von unterwegs** bräuchte wieder Portweiterleitung oder einen Tunnel-Dienst.
- Zusätzliches Bauteil, das ausfallen kann; für ein Produkt nicht voraussetzbar.
- *Mischform (Heimserver + Cloud-Wächter) wäre möglich, aber mehr Komplexität.*

### V5 · Portweiterleitung / Cloud ruft das Gerät an
Gerät wäre aus dem ganzen Internet erreichbar; bei DS-Lite-Anschlüssen unmöglich; für ein Produkt unzumutbar.

### V6 · Bimetall-Thermoschalter
Nicht nötig: Es gibt zwei dedizierte Temperaturfühler.
**Bewusst akzeptiertes Restrisiko:** Alle Fühler werden von derselben Firmware gelesen. Gegen einen Logikfehler, der trotz korrekter Messwerte weiterheizt, gab es keine Barriere außerhalb der Firmware. Die frühere Thermosicherung an der Heizpatrone schützte nur vor Trockenlauf.
**Seit E71 (27.10.2026):** Der fertige Heizer hat einen eigenen festen Thermostat (26 °C ± 2,5 °C). Das ist eine grobe Barriere außerhalb der Firmware, im ungünstigsten Fall greift sie aber erst bei 28,5 °C. Das Restrisiko ist kleiner, aber nicht weg. **Für das Peltier-Heizen gilt es unverändert:** Dort gibt es keine eigene Grenze, nur den Hauptschalter.

### V7 · Zweiter Mikrocontroller als unabhängiger Aufpasser
Zu aufwendig: zwei Firmwares schreiben, testen, pflegen. Kann später nachgerüstet werden, wenn die eigene Firmware nicht geheuer ist.

> **Abgrenzung (22.10.2026):** Der ATtiny85 als Watchdog (E44) ist kein solcher Aufpasser. Er hat keine eigenen Sensoren und keine eigenen Grenzwerte, sondern prüft nur, ob der ESP32 lebt.

### V8 · Licht direkt am Gerät (12-V-Kanal)
Wäre technisch am robustesten (Gerät besitzt den Lichtrhythmus, offline, Sonnenaufgang möglich). Verworfen, weil die **vorhandene Leuchte einen Schuko-Stecker hat**. 230 V gehört aus Sicherheitsgründen nicht ins Gerät.

> **Neues Argument (19.10.2026):** Die Sol Stand G läuft über einen LED-Treiber (18–24 V, 0,8 A, vermutlich Konstantstrom), an der Leuchte selbst kommt Gleichspannung an ([12](12_bestand_dooa.md)). Das Gerät könnte also zwischen Treiber und Leuchte schalten, ohne Netzspannung. Direkt aus dem 24-V-Boost versorgen sollte es die Leuchte aber nicht, weil der Treiber den Strom begrenzt. Dagegen spricht weiterhin, dass sie keinen Dimmer hat und die Matter-Lösung schon steht. Offen, siehe [08](08_offene_fragen_und_ideen.md).

### V9 · Gerät steuert die Steckdose direkt (Matter-Bindings)
Von Matter grundsätzlich vorgesehen, aber soweit bekannt in Apple Home nicht einrichtbar.

### V10 · Thread statt WLAN
Kein Vorteil, das Gerät braucht WLAN ohnehin für die Cloud.

### V11 · Starrer, täglich gleicher Tagesrhythmus
Idee: „Dein Rhythmus darf den der Tiere einschränken, aber nicht verschieben.“ Stattdessen folgt der Tagesbeginn dem Aufwachen (E18): Ein paar Stunden Verschiebung sind für Pflanzen und Tiere unproblematisch.

### V12 · Native iOS-App als Erstes
Mehr Aufwand, 99 €/Jahr, langsamere Iteration. Kommt später auf dasselbe Backend.

### V13 · Pushover (Notfall-Push mit „kritischen Hinweisen“)
- Fokus-Modi werden selten genutzt.
- Oft ist jemand zuhause, der den Piezo hört.
- Im Paludarium gibt es selten Situationen, in denen man **sofort** reagieren muss.
- Ein Dienst weniger.

**Folge:** Push hängt nur noch am eigenen Backend. Fällt es aus, greift die lokale Eskalation (E15).

### V14 · Separater MQTT-Broker (z. B. HiveMQ)
Ein Dienst mehr. Das Gerät spricht direkt mit dem Backend.

### V15 · Sofort piepen bei Warnungen
Ersetzt durch Eskalation (E15). Ein Summer um 3 Uhr wegen 22,8 °C wäre unerträglich und würde irgendwann abgeklemmt.

### V16 · Offenes Einbaunetzteil (Meanwell LRS-200-12)
Größtes Bauteil im Gerät, blanke 230-V-Schraubklemmen, müsste berührungssicher eingebaut werden (noch mehr Platz). Die Qualität bietet die GST-Serie genauso.

### V17 · Netzteile unter 160 W
Das Peltier allein zieht 6,5 A. Ein dauerhaft an der Grenze laufendes Netzteil wird heiß und altert schnell.

### V18 · Zwei redundante Füllstandssensoren auf gleicher Höhe
Messen dasselbe und schützen nicht gegen Überfüllen. Ersetzt durch zwei Pegelpunkte plus Laufzeitwächter (E31).

### V19 · Kommerzielles ATO-Gerät
Weiß nichts vom Rest des Systems. Die Funktion (Pegelsensoren, Laufzeitgrenze) wird mit denselben Bauteilen selbst gebaut, mit selbst bestimmten Grenzen.

### V20 · Weitere verworfene Bauweisen
- **Mechanische Relais:** Klackern, Kontaktverschleiß.
- **Mechanischer Schwimmer für ATO:** bewegliches Teil; stattdessen optische Sensoren.
- **Peltier per PWM dimmen:** schnelle Thermozyklen verschleißen das Element.
- ~~**Fertige 12-V-Aquaristikheizer:** gibt es nicht.~~ **Korrigiert 27.10.2026:** Es gibt sie doch, z. B. Nissō Super Mini 20 W und MINEHO, jetzt gewählt (E71). Weiter gilt: 230-V-Heizer sind nicht auf 12 V umbaubar.

### V21 · pH-Dauermessung im Becken (verworfen am 18.10.2026)
Ursprünglich geplant: 2× pH-Sonde mit Isolatorboards, pH als Rückmeldung für CO2 und Basis für Diagnosen.
- Die Elektrode ist ein **Verschleißteil**: Gel-Standardsonden halten im Aquarium 6–12 Monate, gute Industriesonden 18–24. Vor allem die Referenzseite verstopft in biologisch aktivem Wasser.
- Kalibrieren korrigiert Offset und Steilheit, aber nichts zwischen zwei Kalibrierungen. **Unbemerkte Drift** bliebe möglich, man müsste ohnehin regelmäßig von Hand prüfen.
- Teuer: Kits ca. 65–175 $, doppelt ausgeführt plus Isolatoren, dazu regelmäßiger Ersatz.
- **Preis der Entscheidung:** Keine Kurzzeit-Diagnose fürs CO2 mehr („Flasche leer“, „Ventil undicht“), keine Erkennung einer CO2-Überdosis über den pH-Abfall. Gegen Überdosis bleibt das Nadelventil.

Ersetzt durch E33. Recherche, angesehene Modelle und das alte Konzept: [09_sensorik.md](09_sensorik.md).

### V22 · Modbus/RS485-Sensoren
Für Landwirtschaft, Industrie und lange Kabelwege gebaut. Brauchen eigene Versorgung (oft 10–30 V), einen RS485-Transceiver und sind meist größer. Ersetzt durch I²C (E34).

### V23 · Ultraschall-Füllstandssensor (z. B. DFRobot URM14)
Hätte einen kontinuierlichen Pegel geliefert statt zwei Schaltpunkten. Verworfen:
- RS485/Modbus und 7–15 V Versorgung (widerspricht E34).
- Mindestabstand 10 cm zur Wasseroberfläche, im Nano-Becken kaum unterzubringen.
- Nebel und Kondensat vom Nebler machen Ultraschall unzuverlässig; Pflanzen und Wellen stören das Echo.
- Etwa 15-mal so teuer wie ein optischer Sensor.
- Zu experimentell. Der Klassiker mit zwei optischen Sensoren (E31) ist bewährt.

Verdunstung und Leck lassen sich auch aus den Nachfüllvorgängen ableiten, da die Pumpe die Menge ungefähr kennt (zeitbasiert kalibriert, siehe E36). Details: [09](09_sensorik.md).

### V24 · Schrittmotor-Peristaltik und fertige Dosierpumpen für ATO
- **Kamoer KCM oder KFS-ST mit TMC2209** (ca. 60–70 €): Menge in Schritten zählbar, aber Treiberboard, Vref-Einstellung, 12 oder 24 V, deutlich mehr Integrationsaufwand und rund das Dreifache des Preises. Auch Schrittmotoren sind nicht automatisch leise (Rastmoment, Chopper-Pfeifen).
- **Funduino 12 V** (ca. 16 €): Silikonschlauch mit kürzerer Standzeit, PWM brummt oft, keine Feinregelung. Allenfalls fürs Prototyping.
- **Fertige Dosierpumpen** (Kamoer X1, D-D P1-STP): eigene App, nicht vom ESP32 auslösbar.

Ersetzt durch E36. Details: [10](10_aktorik.md).

### V25 · Schnellkupplungen für die Vorratstanks
- **Industrielle Schnellkupplungen (z. B. CPC):** Haben eine Entriegelungstaste, die hinter dem Becken nicht erreichbar ist. Beidseitig absperrende Modelle haben starke Federn, die einen leeren, leichten Tank aus der Halterung drücken würden.
- **Blind-Mate-Kupplungen (Server, Labor):** Teuer (ab ca. 80 €) und brauchen eine sehr genaue senkrechte Führung. Beim kleinsten Verkanten werden sie undicht.

Ersetzt durch E37. Details: [11](11_vorratstanks.md).

### V26 · Tankteile mit Aquariensilikon kleben
Silikon geht mit technischen Kunststoffen (Acryl, SAN) keine Bindung ein. Unter Scherlast, etwa beim Aufsetzen des Tanks auf den Dorn, lässt es sich wie eine Haut abziehen und wird undicht. Stattdessen Acrifix für Acryl ⟷ Acryl und 2K-Acrylatkleber für den Übergang zum Nespresso-Teil (siehe [11](11_vorratstanks.md)).

### V27 · ESP32-C6 als Controller (verworfen am 22.10.2026)
Seine Vorteile gegenüber dem S3 nützen diesem Gerät nicht:
- **Thread/Zigbee-Funk (802.15.4):** Matter läuft über WLAN (E22, V10).
- **WLAN 6 und geringerer Stromverbrauch:** Vorteile für Batteriegeräte. Das Gerät hängt am Netzteil.
- Etwas neuer und ein, zwei Euro günstiger.

Dagegen spricht:
- **Nur ein Kern** (160 MHz): WLAN, Matter, Regelung und Matrix-Ausgabe teilen sich die CPU.
- **Weniger GPIOs** (ca. 30 statt ca. 45). Matrix, Bedienung, getrennte Temperaturfühler und viele MOSFET-Gates auf sicheren Pins würden eng.
- **Kein PSRAM**, wenig Reserve neben dem speicherhungrigen Matter-Stack.
- Parallele DMA-Ausgabe (PARLIO) vorhanden, aber kaum Beispiele für LED-Matrizen.

Ersetzt durch E4 (ESP32-S3).

### V28 · Eigenbau-Kühlung mit nacktem Peltier-Element auf CPU-Tower-Kühler (verworfen am 22.10.2026)
Ursprünglich geplant: Peltier 75 W auf einem großen CPU-Tower-Kühler mit Noctua-Lüfter. Verworfen, weil die Kaltseite die Wärme erst aus dem Wasser holen müsste: Wasserblock mit Schlauch und Pumpe oder ein selbst gebauter Tauchfinger. Der AQ-75C löst genau das mit fertigen Edelstahlrohren im Becken. H-Brücke, Noctua und die Steuerung über den ESP32 bleiben gleich.

Ersetzt durch E40. Details: [10](10_aktorik.md).

### V29 · Fertige Watchdog-ICs im DIP-Gehäuse (verworfen am 22.10.2026)
- **DS1232:** Bedrahtet, aktiv, versteht 3,3 V, zählt nur Flanken, lässt sich nicht abschalten. Aber: **keine längere Wartezeit nach dem Start.** Die Uhr läuft los, sobald der Reset endet, mindestens 500 ms, typisch 1,2 s. Braucht der ESP32 länger bis zum ersten Lebenszeichen (z. B. nach einem Firmware-Update), entsteht eine Neustart-Schleife.
- **MAX813L:** Braucht bei 5 V mindestens 3,5 V als High-Signal (ESP32 liefert 3,3 V). Ein offener Eingang schaltet den Watchdog ab.
- **MAX6303 (MAX6301–6304):** Läuft an 3,3 V, Zeiten über Kondensator einstellbar, ein Pin verlängert die Zeit um das 500-Fache. Eine lange Startphase ginge nur über diesen Umweg, und in genau diesem Modus schaltet sich der Watchdog bei offenem Eingang ab, also während der ESP32 bootet. Für den Einstieg zu fehleranfällig, Lieferstatus nicht sicher bestätigt.
- **SMD-Typen mit eingebauter Startverzögerung** (z. B. MAX6369-Familie, TPS3431, TPS3435): kein SMD gewünscht.

Ersetzt durch E44 (ATtiny85).

### V30 · Andere Hauptschalter (verworfen am 22.10.2026)
- **D4184 als Hauptschalter:** Schaltet nur auf der Masse-Seite (low-side). Würde die Masse von H-Brücke, Pumpen-Buck und Pumpen abtrennen, Rückströme über die Signalleitungen in den ESP32.
- **Infineon BTS50085** („intelligenter“ High-side-Schalter, TO-220-7, ca. 7 €): Schutzfunktionen und Strommessung eingebaut, aber **Auslaufmodell**, Beinchen im 1,27-mm-Raster (passen nicht in 2,54-mm-Buchsenleisten), Eingang braucht trotzdem einen Zusatztransistor.
- **Moderne PROFET-Schalter (z. B. BTS7002-1EPP):** Nur als SMD. Als fertiges Evaluation-Board ca. 100 €.

Ersetzt durch E43 (Typ seit E77: IPP120P04P4L-03).

### V31 · ATtiny vom ESP32 aus programmieren (verworfen am 22.10.2026)
Technisch möglich (4 Leitungen). Verworfen:
- Der Watchdog wäre nicht mehr unabhängig: Ein Fehler im ESP32 könnte auch den Watchdog verändern.
- Eine der Leitungen ist der Reset-Pin des ATtiny. Hält der ESP32 sie beim Booten oder Abstürzen fest, steht der Watchdog still, genau wenn er gebraucht wird.
- Vier Pins, die laut Pin-Bilanz nicht übrig sind.

Stattdessen: eigene ISP-Steckleiste, einmalige Programmierung mit einem USB-Programmer (E44).

### V32 · Kfz-Flachsicherungen und Hauptsicherung (verworfen am 22.10.2026)
- **Kfz-Flachsicherungshalter (6–8 Plätze), ursprünglicher Plan:** Passt optisch und vom Aufbau nicht zu den Steckplatinen, zu groß über dem Filter.
- **Mini-Flachsicherungen in Platinenhaltern** (z. B. Keystone 3568, Littelfuse 0153): Optisch am liebsten, aber ob die Beinchen ins Lochraster passen, war nicht zu bestätigen, und es fand sich kein einziges Beispiel auf Lochraster.
- **TR5/TE5-Kleinstsicherungen:** Passen exakt ins Raster (5,08 mm), träge aber nur bis 6,3 A. Gefallen nicht.
- **Hauptsicherung F0 (15 A):** Löst bei diesem Netzteil praktisch nie aus, weil es bei Kurzschluss vorher selbst abschaltet (Hiccup-Modus). In 5 × 20 mm kaum erhältlich. Stattdessen Leitungen vor den Zweigsicherungen für 20 A.

Ersetzt durch E48 und E49.

### V33 · Automatischer monatlicher Probealarm (verworfen am 23.10.2026)
Bisher E27: Das Gerät schickt jeden Monat von selbst einen Probealarm durch alle Kanäle. Verworfen, weil ein Alarm, der einfach so losgeht, Stress macht und nach Atomkraftwerk-Regeln klingt (widerspricht Calm Tech und „Reasonable bleiben“). Ersetzt durch den manuellen Button in der Web-App (E27).

### V34 · Eigenes Stummschalten und kurzer Snooze (verworfen am 23.10.2026)
- **Kurzer Snooze** (bisher E16: nach dem Quittieren meldet sich der Alarm nach einer Wartezeit wieder): Passt nicht zu Zuständen, die sich nicht sofort beheben lassen, z. B. ein im Hochsommer einen Tag lang 2 °C zu warmes Becken. Ein Alarm alle halbe Stunde hilft dann niemandem.
- **Stummschalten als zweite, längere Ruhe:** Überflüssig. Wer sich um ein Problem kümmert, schaltet ohnehin den Wartungsmodus ein.

Ersetzt durch E16 („bekannt, solange es nicht schlimmer wird“).

### V35 · Feste Grenzen in der Firmware, die man in der Web-App nicht verstellen kann (verworfen am 23.10.2026)
Gedacht als Schutz davor, im Sommer genervt die Warnung so hoch zu stellen, dass der Alarm für die Garnelen faktisch aus ist. Verworfen: Das Gerät ist für den eigenen Gebrauch, bevormundende Software ist eine unnötige Verkomplizierung. Ersetzt durch E52.

### V36 · Weitere Funktionen am Gerät (verworfen am 23.10.2026)
| Funktion | Warum nicht am Gerät | Stattdessen |
|---|---|---|
| Kalibrierung (Pumpen, Leitwert) | Zahleneingabe per Encoder fummelig, Ablauf auf 64 × 32 Pixeln kaum erklärbar | Web-App (E54) |
| Wartungsaufgaben abhaken, Tank aufgefüllt bestätigen | Am Gerät zu kompliziert | Push nach dem Wartungsmodus, Eintrag auf dem Handy (E55) |
| Probealarm auslösen | Selten gebraucht | Button in der Web-App (E27) |
| Tagesstart auslösen | Apple Home und Web-App decken es ab, die Fallback-Uhrzeit fängt Ausfälle auf | Web-App, zusätzlich Apple Home (E18, E50) |
| Stummschalten | Überflüssig | Quittieren (E16), Wartungsmodus |
| Neustart (am Gerät und in der Web-App) | Bei Problemen startet der Watchdog selbst neu. Merkt man selbst etwas, steht man davor und zieht den Stecker. Aus der Ferne bliebe nur der seltene Fall „komisch, aber online“ | Watchdog, Stecker |
| Werksreset | Führt zwangsläufig zur Neueinrichtung, die nicht am Gerät gestaltet wird. Bei einem Gerät für einen Nutzer kaum gebraucht | Speicher per USB am Laptop löschen ([05](05_apple_home.md)) |
| Pairing-Modus starten | Ein ungekoppeltes Matter-Gerät öffnet das Pairing nach dem Start von selbst. Danach fast nur beim WLAN-Wechsel nötig | Code auf Aufkleber, Neukopplung nach USB-Reset ([05](05_apple_home.md)) |
| Gerät mit dem Konto verknüpfen | Bei einem Nutzer überflüssig | Zugangsdaten fürs Backend beim Flashen fest eintragen ([05](05_apple_home.md)) |

### V37 · Zeitfenster für den Tagesbeginn (verworfen am 23.10.2026)
Bisher Teil von E18: Der Tag darf nur in einem Fenster beginnen (z. B. 6–11 Uhr), Ausreißer werden ignoriert. Verworfen, weil das Fenster eine weitere Einstellung wäre, die man verstehen und pflegen muss. Ersetzt durch das Zurücksetzen des Tagesstarts (E18).

### V38 · Tankwechsel erkennen (verworfen am 23.10.2026)
Die Drop-in-Tanks (E37) lassen sich im laufenden Betrieb tauschen, ohne Wartungsmodus. Ein kleiner Schalter oder Magnetkontakt in der Aufnahme hätte das erkannt und nachgefragt „Tank aufgefüllt?“. Verworfen: Ein Bauteil mehr, das Eintragen in der Web-App reicht (E55). Die Wägezelle als Option für einen genaueren Restmengen-Zähler bleibt davon unberührt ([08](08_offene_fragen_und_ideen.md)).

### V39 · „Licht kurz an“ und Fütterungspause am Gerät (verworfen am 23.10.2026)
| Funktion | Warum nicht am Gerät |
|---|---|
| Licht kurz an (z. B. nachts die Garnelen ansehen) | Das Licht hängt an der Matter-Steckdose und lässt sich über Apple Home schalten. Käme nur ans Gerät, falls das Licht doch direkt gesteuert wird (V8) |
| Fütterungspause (Umwälzung kurz aus) | Seit E58 technisch möglich, aber für die paar Minuten beim Füttern reicht der Wartungsmodus. Ein eigener Menüpunkt würde den Encoder nur voller machen |

### V40 · Umwälzpumpe ungeschaltet oder wie die übrigen Lasten (verworfen am 23.10.2026)
- **Ungeschaltet wie bisher:** Die Wartung kann sie nicht stoppen, beim Wasserwechsel läuft sie trocken.
- **Beim Wasserwechsel von Hand abstecken:** Dafür müsste man jedes Mal das Gehäuse öffnen.
- **Pull-down und hinter dem Hauptschalter, wie Heizung, ATO und Nebler:** Die Umwälzung stünde bei jedem Absturz, jedem Neustart und bei einer Watchdog-Sperre still, im Urlaub womöglich tagelang. Für Lebenserhaltung ist „an“ der sichere Zustand.
- **Direkt an einem ESP32-Pin:** Ginge technisch, kostet aber einen der zwei freien Pins ohne Gewinn.

Ersetzt durch E58.

### V41 · Popups und Vorauswahl der „üblichen“ Option (verworfen am 24.10.2026)
Bisher E56 und E57: Ein Popup mit genau zwei Optionen öffnet sich von selbst oder per Druck, die Option, die man „fast immer will“, ist vorausgewählt („+30 min“ bzw. „Stoppen“), damit ein Druck ohne Hinsehen reicht. Verworfen:
- Auf 64 × 32 Pixeln versteht man ein Popup nicht als Overlay, vom Darunterliegenden bleibt nichts sichtbar.
- Die Option „nichts ändern“ („Weiterlaufen“, „Abbrechen“) ist nur ein Ausgang aus dem modalen Popup. Ohne Popup ist „nichts tun“ einfach weiterdrehen oder weggehen.
- Eine Vorauswahl auf Bildschirmen, die von selbst erscheinen, löst mit einem unbedachten Druck etwas aus, das man noch nicht gelesen hat.
- Auch die Zwischenidee „die sichere Option immer zuerst“ wurde verworfen: In Listen hätte sie „Zurück“ vorausgewählt.

Ersetzt durch E61 und E62.

### V42 · Langer Druck (verworfen am 24.10.2026, bleibt Reserve)
- **Als „Zurück“** (bisher E12 und [04](04_bedienung_und_alarme.md)): Für jeden einzelnen Schritt zurück lange zu drücken ist nervig.
- **Als Notausgang nach Hause** (wie die Home-Taste einer Konsole): Bei höchstens zwei Ebenen kaum nötig, und die Geste ist unsichtbar. Außerdem müsste jeder kurze Druck bis zum Loslassen warten, weil das Gerät erst dann weiß, dass er nicht lang war.

Ersetzt durch E59 und E64. Fehlt der Notausgang im Prototyp, lässt er sich nachrüsten.

### V43 · Hardware-Tasten neben dem Encoder (vorerst verworfen am 24.10.2026)
Angesehen: iPod Classic (eigene „Menu“-Taste als Zurück), Konsolen (feste Zurück- und Home-Taste), spätere iDrive-Generationen (Tasten rund um den Knopf). Diese Geräte haben deutlich tiefere oder breitere Menüs. Hier gibt es höchstens zwei Ebenen. Tasten passen nicht ins Design, und eine flache Taste neben dem Knopf findet man im Dunkeln nicht oder erwischt die falsche. Ebenfalls erwogen und nicht weiter verfolgt: eine versenkte Taste an der Rückseite nur für „Sperre aufheben“.

Ersetzt durch E59. Die Pins bleiben reserviert (E12).

### V44 · Karussell im Kreis (verworfen am 24.10.2026)
Nach der letzten Seite käme wieder die erste. Ohne Hinsehen weiß man dann nie, wo man ist, und kann keine Rasten zählen. Ersetzt durch Anschläge (E60).

### V45 · Freigaben und Bauteiltest als Menüpunkte (verworfen am 24.10.2026)
Bisher in [04](04_bedienung_und_alarme.md): „Sperre aufheben“, „ATO-Fehler freigeben“ und „Bauteiltest“ als Einträge im Menü. Sie gibt es nur in bestimmten Lagen, also würden sie auftauchen und verschwinden und dabei die übrigen Einträge verschieben. Ersetzt durch Funktionen an ihrem Objekt (E61).

### V46 · Bei einem Alarm zur Alarmseite springen oder sie darüberlegen (verworfen am 24.10.2026)
Erwogen, damit man bei einem Alarm während der Bedienung sofort sieht, was los ist. Verworfen: Ein Sprung ohne Zustimmung verwirrt, und ein Overlay ist auf der kleinen Matrix nicht als solches erkennbar. Die Unterbrechung bringt nichts, weil am Gerät nie Sekunden zählen. Ersetzt durch E63.

### V47 · Optische Encoder, z. B. Grayhill 62SG (verworfen am 26.10.2026)
Angesehen: Grayhill 62SG15-M9S-040C und 62SG11-L9S-040C (24 bzw. 32 Rasten, Taster 1050 g).
- **Aktiv:** braucht 5 V und bis zu 30 mA dauerhaft für eine Leuchtdiode im Inneren. Ein Bauteil mehr, das elektronisch ausfallen kann, die Lichtausbeute lässt über die Lebensdauer nach.
- **Schutzklasse unklar:** Mouser listet IP67, das Datenblatt nennt nur einen Feuchtetest (96 h bei 90–95 % und 40 °C).
- **Unpraktischer Anschluss:** Flachkabel im 1,27-mm-Raster statt 2,54 mm, Zollachse (6,32 mm = ¼″).
- **Teurer.** Andere Grayhill-Serien mit Taster kosten bei Mouser ca. 50–130 $.
- Der Hauptvorteil optischer Encoder (kein Kontaktverschleiß, kein Prellen) zählt hier nicht: Bei ein paar Dutzend Rasten am Tag hält ein mechanischer Encoder jahrzehntelang, Prellen löst die Firmware.

Ersetzt durch E68.

### V48 · Günstige Encoder ohne Abdichtung (verworfen am 26.10.2026)
Erwogen: Encoder der Bauart EC11 mit Taster (z. B. Bourns PEC11, Alps EC11/EC12) für 2–3 €, geschützt durch das Gehäuse (Knopf überlappt einen Kragen, Labyrinth gegen Nebel).
- **Keine Garantie:** Meist nur IP40. Nebel kriecht überall hin, die Kontakte sind meist nicht vergoldet und können über Monate oxidieren. Dann zählt der Encoder unzuverlässig, Rasten gehen verloren oder doppeln sich. Genau das stört bei der Bedienung über Rastenzählen (E60).
- **Rasten passen schlechter:** meist 20, 24 oder 30 Rasten, 16 Rasten bei 16 PPR sind selten.

Ebenfalls angesehen: **Bourns 3315** (abgedichtet, ab ca. 3 €), hat aber keinen Taster und nur eine 3,18-mm-Achse. **Elma E37**: Doppelencoder mit zwei Knöpfen ineinander, nicht gebraucht.

Ersetzt durch E68. Für den Breadboard-Aufbau bleibt ein günstiges Modul sinnvoll.

### V49 · DFRobot SEN0451 als Leitwertsensor (verworfen am 26.10.2026)
War bis dahin Favorit: Industriesonde K=1 für Dauerbetrieb, PT1000 integriert.
- **Teurer:** inkl. MwSt. SEN0451 203,13 € (DigiKey DE) + ADS1115-Modul DFR0553 ca. 16 € + Analog-Isolator DFR0504 ca. 22 € = **ca. 241 €**, mit Isolator auch fürs PT1000 ca. 263 €. Das Atlas-Kit kostet ca. 200 €.
- **Analoger Ausgang** (0–3 V), braucht einen externen ADC. Atlas liefert fertige Werte über I²C und erfüllt E34 direkt.
- **Galvanische Trennung selbst lösen:** Der Isolator DFR0504 braucht 5,0 ± 0,1 V, sonst wird das Ergebnis ungenau. Der Pololu D36V50F5 liefert 5 V ±4 % (4,8–5,2 V) mit ca. 100–150 mV Schwankung, am selben Kreis hängen Matrix, Umwälzpumpe und ESP32. Lösbar (Kalibrieren unter realer Spannung, Mitteln, eigener Linearregler), aber zusätzlicher Aufwand.
- **Mehr Stationen im Signalweg** (Wandlerboard → Isolator → ADC). Umrechnung und Kalibrierwerte müsste die Firmware selbst übernehmen.
- Das einzige echte Plus, das PT1000 als dritter Temperaturwert, wird nicht mehr gebraucht (E70). Es bleibt das einheitliche Gravity-Steckersystem, und das rechtfertigt den Rest nicht.

Ersetzt durch E69.

### V50 · Dritter Temperaturwert und 2-aus-3-Logik (verworfen am 26.10.2026)
Mit dem SEN0451 wäre dessen PT1000 ein dritter Wert mit eigenem Messprinzip gewesen. Offen war, ob die Heizlogik dann 2-aus-3 entscheidet (ein Ausreißer wird überstimmt). Das PT1000 entfällt mit V49. Als Ersatz erwogen:
- **Dritter DS18B20:** gleiches Messprinzip, gleiche Schwächen, dazu ein weiterer GPIO (Pin-Bilanz knapp) oder ein geteilter Bus.
- **Atlas-PT1000-Kit** (EZO-RTD + Fühler, 61,95 €): löst das Prinzip-Problem, kostet aber und bringt nichts ohne 2-aus-3-Logik.

Ein dritter Wert ist für ein Gerät dieser Größe nicht nötig. Ersetzt durch E70.

### V51 · Selbst gebaute Heizpatrone in einer Tauchhülse (verworfen am 27.10.2026)
Bisher geplant: eine 12-V/30-W-Heizpatrone (6 mm, Ersatzteil für 3D-Drucker) in einem einseitig verschlossenen Edelstahlröhrchen, mit Wärmeleitpaste und oben einer Kabelverschraubung oder Epoxid als Abschluss, dazu eine Thermosicherung an der Hülse.
- **Leckagerisiko:** Die Abdichtung wäre selbst gebaut. Dringt Wasser in die Hülse, liegt Spannung im Wasser oder die Patrone korrodiert unbemerkt.
- **Regel seit 27.10.2026:** Was nicht aus der Aquaristik kommt, muss vom Hersteller für Dauerbetrieb unter Wasser gemacht sein. Keine eigene Hülse.
- Gesucht und nicht gefunden: kleine 12-V-Elemente, die dafür gemacht sind. Industriepatronen gibt es mit IP67, das heißt aber nur kurzzeitiges Untertauchen. Weitere angesehene Bereiche in [19](19_heizung.md).

Ersetzt durch E71.

### V52 · Silikon-Heizkabel im Durchgang (verworfen am 27.10.2026)
Aquaristik-Bodenheizkabel (z. B. Dennerle Eco-Line ThermoTronic, 12 V; JBL ProTemp b III) sind für Dauerbetrieb unter Wasser gemacht und werden nie gefährlich heiß, weil sich die Leistung auf mehrere Meter verteilt.
- **Passt nicht:** Für 20 W sind es ca. 4,9 m Heizleiter. Aufgewickelt oder in Lagen gelegt passt das rechnerisch gerade so in den Durchgang (200 × 75 × 60 mm), aber nur dicht gepackt ([19](19_heizung.md)).
- Dicht gepackt **verstopft es den Durchgang**, durch den das Wasser von K1 nach K2 fließt, und lässt sich **nicht durch den Schacht** einführen.
- Für 30–40 W wäre es doppelt so viel Kabel. Beim JBL ist außerdem unklar, ob die aktuelle Version 12 V oder 24 V hat. Mit 24 V käme an unseren 12 V nur ein Viertel der Leistung an.

### V53 · Andere 24-V-Wandler für den Nebler (verworfen am 27.10.2026)
Geprüft als Alternativen zum Pololu U3V50F24:
- **Mean Well SD-50A-24** (9,2–18 V → 24 V / 2,1 A, galvanisch getrennt, geschlossenes Gehäuse): Die Trennung hätte die geschaltete Masse erspart, das Gehäuse ist aber viel zu groß fürs Gerät.
- **Isolierte Module im 2 × 1-Zoll-Format** (z. B. TRACO TEN 40-1215, 24 V / 1,67 A): ebenfalls galvanisch getrennt, aber etwa doppelt so viel Fläche und doppelt so teuer (ca. 67 $). Die Masse-Frage bleibt trotzdem, weil sie alle D4184-Lasten betrifft (CO2-Ventil, Heizer), nicht nur den Nebler.
- **Billige Boost-Module** (z. B. XL6009, MT3608): günstiger, aber mit Trimmpoti, das sich verstellen kann, und schwankender Qualität. Für ein Gerät, das jahrelang am Becken läuft, keine Ersparnis wert.

Ersetzt durch E73.

### V54 · ATtiny am Regler des DevKitC oder an 5 V (verworfen am 27.10.2026)
- **Am 3,3-V-Regler des DevKitC** (zusammen mit dem ESP32): kein zusätzliches Bauteil, und fallen beide gemeinsam aus, ist der Hauptschalter trotzdem aus. Aber: Bricht der ESP32 seine eigene Versorgung ein (z. B. Brownout-Schleife beim Start des WLAN), startet der ATtiny jedes Mal mit neu und vergisst seinen Eingriffszähler. Genau diese Schleife soll er zählen (E45).
- **Direkt an 5 V:** Dann braucht der ATtiny mindestens 3,0 V als High-Signal, die 3,3 V des ESP32 wären knapp. Außerdem lägen an seinen Ausgängen 5 V, die der ESP32 nicht verträgt.

Ersetzt durch E74.

### V55 · Watchdog-Sperre nur im Arbeitsspeicher (verworfen am 27.10.2026)
- Bequem, weil Stecker ziehen die Sperre aufhebt. Aber dann hebt sie auch ein kurzer Stromausfall in der Nacht auf, ohne dass jemand hingesehen hat. Bei einem echten Defekt (z. B. nasses Heizerkabel) würde das Teil dann erneut eingeschaltet, und der Alarm in der App könnte verschwinden, weil das Gerät nach dem Neustart erst „alles gut“ meldet.
- Der Nachteil der dauerhaften Sperre ist klein: Wer selbst den Stecker zieht, steht ohnehin davor und drückt „Freigeben“.

Ersetzt durch E75.

### V56 · IRF4905 mit Kühlkörper als Hauptschalter (verworfen am 27.10.2026)
- Ursprüngliche Wahl aus E43: Standardtyp, sehr gut lieferbar, mehr Reserve am Gate (±20 V) und bei der Spannung (55 V).
- Aber: max. 20 mΩ, warm eher 30 mΩ. Bei ca. 10 A sind das 2–3 W Wärme, ohne Kühlkörper würde er viel zu heiß. Der Kühlkörper braucht Platz und muss isoliert oder sicher freigestellt werden, weil die Metallfahne am geschalteten 12-V-Ausgang liegt (ungesichertes Stück, E49).

Ersetzt durch E77.

### V57 · Leckagesensor öffnet den Hauptschalter (verworfen am 27.10.2026)
- Naheliegend, weil der Hauptschalter alles Gefährliche auf einmal abschaltet ([14](14_watchdog_hauptschalter.md)).
- Aber: Ein Fehlalarm würde auch Heizer und Peltier abschalten. Im Urlaub im Winter oder Hochsommer ist das über Stunden gefährlich für die Tiere.
- Der Gewinn ist klein: Harte Kurzschlüsse durch Wasser fangen Sicherungen und Netzteil ab (E48, E49). Läuft Wasser auf den 5-V-Teil oder den ESP32, hilft der Hauptschalter nicht, weil dieser Teil vor ihm liegt.
- Der Hauptschalter bleibt für die Fälle aus [14](14_watchdog_hauptschalter.md): Firmware hängt, Fühler widersprechen sich, Kurzschluss-Schleife.

Ersetzt durch E79.

### V58 · Verkabelte Leckagesensoren unter dem Becken und am Tankplatz (verworfen am 27.10.2026)
- **Unter dem Becken** (bisheriger Plan): Bei einem Beckenleck kann das Gerät nichts abstellen, es gibt kein Ventil. Die ATO ist durch die Tankgröße begrenzt (E7), auffällig häufiges Nachfüllen erkennt die Firmware ohnehin ([03](03_firmware_und_betrieb.md)). Bleibt nur der Alarm, und den liefert ein eigener Apple-Home-Sensor unabhängig vom ESP32 (optional, [05](05_apple_home.md)).
- **Am Tankplatz** (zweiter Eingang am MCP23017): Die Tanks fassen wenig (E7). Die Pumpe dichtet zwar nur die Strecke hinter der Basis ab, ein Leck an Basis oder Klebestelle setzt aber höchstens einen Tankinhalt frei.

Ersetzt durch E79.

### V59 · Weißes Netzteilkabel (verworfen am 27.10.2026)
Wunsch: ein weißes Stoffkabel wie an der Leuchte statt des schwarzen Meanwell-Kabels mit Ferritkern.
- **Netzteil mit wählbarem DC-Kabel oder in Weiß:** Für 12 V / 15 A nicht gefunden. Meanwell bietet andere Stecker nur ab Mindestmenge.
- **Meanwell-Kabel kürzen**, Übergang hinter dem Schrank, weißes Kabel fest ins Gerät: beschädigt das Netzteil.
- **Weiße Verlängerung:** Kupplung Kycon KPJX-CM-4S hinter dem Schrank, Stoffkabel 3 × 1,5 mm², am Gerät fest eingeführt oder weißer Anderson Powerpole (1327G7, 30 A). Machbar, aber eine weitere Steckstelle und viel Aufwand nur für die Optik.

Ersetzt durch E81.

### V60 · Hohlstecker als Netzteileingang (verworfen am 27.10.2026)
- **Strom:** Hohlstecker 5,5 mm halten meist ca. 5 A, die stärksten ca. 8–10 A. Das Gerät zieht im Betrieb bis ca. 11 A, im Fehlerfall liefert das Netzteil bis 20 A. Überlastete Federkontakte werden heiß und mit der Zeit schlechter. Zwei parallel helfen nicht, der Strom teilt sich ungleich auf.
- **Verwechslung:** Er passt in die Ausgangsbuchsen 5,5 × 2,1 mm von Nebler und CO2-Ventil und würde dort rückwärts in einen Lastzweig speisen. E80 (Beschriftung) gilt für Verbraucher, nicht für den Eingang.

### V61 · 2N7000 als kleiner Schalttransistor (verworfen am 27.10.2026)
Schaltschwelle laut Datenblatt 0,8–3 V, je nach Exemplar. An den 3,3 V von ESP32 und ATtiny ist das knapp. Sicher ausschalten würde er immer, aber im ungünstigsten Fall ließe sich der Hauptschalter nicht einschalten, und Heizung und CO2 blieben aus. Ein MOSFET mit garantiert niedriger Schwelle wäre meist SMD.

Ersetzt durch E82.

### V62 · Spannungsteiler am Ausgang der Füllstandssensoren (verworfen am 28.10.2026)
Bis dahin der Plan (02): je ein Spannungsteiler von 5 V auf 3,3 V. Aber der Teiler zieht den Eingang nach GND. Fällt das Kabel ab, liest das Gerät „trocken“. Am Arbeitssensor heißt das: Die Pumpe läuft, bis die Laufzeitgrenze greift. Am Überfüllsensor heißt es: Er bleibt stumm. Beides ist die gefährliche Richtung.

Ersetzt durch E92.

### V63 · Pull-up der Umwälzpumpe auf 3,3 V direkt am Pin des MCP23017 (verworfen am 28.10.2026)
- Bisher E58 und E83. Fällt der 3,3-V-Regler des DevKitC aus, hat der Pull-up keine Spannung mehr, und die Pumpe steht still. E83 nahm das Gegenteil an.
- Hat das D4184-Modul einen eigenen Pull-down, bildet er mit dem Pull-up einen Teiler, am Gate kämen nur ca. 3 V an.

Ersetzt durch E95.

### V64 · D4184 auf der Masse-Seite der Dosierpumpen (verworfen am 28.10.2026)
Bisher E42. Die DFR0523 haben eine Signalleitung zum ESP32. Wird ihre Masse abgetrennt, fließt der Strom über die Servo-Leitung zurück, aus demselben Grund, aus dem der Hauptschalter high-side ist (E43, V30). Auch ein D4184 am Eingang des Pumpen-Buck hätte nicht geholfen: Ein- und Ausgangsmasse des Buck sind dieselbe.

Ersetzt durch E96.

### V65 · Eigenes D4184 und eigener Pin für jeden Heizer (verworfen am 28.10.2026)
Einzeln testbar, Leistung stufenweise. Aber die ESP32-Pins sind voll (E89), und für die Sicherheit bringt es nichts, weil der Hauptschalter in Reihe liegt. Bleibt Option, falls nach dem Matrix-Test GPIO47/48 frei werden.

Ersetzt durch E97.

### V66 · Schraubklemme oder Hohlstecker für Umwälzpumpe und Matrix-Strom (verworfen am 28.10.2026)
- **Schraubklemme** (bisher E95, Verbindungstabelle X5, X17): funktioniert, aber zum Abziehen braucht man jedes Mal Werkzeug.
- **Hohlstecker 5,5 × 2,1 mm wie CO2 und Nebler** (passt zu E80, keine neue Steckerart): Steckt man die 5-V-Pumpe versehentlich in eine 12-V- oder 24-V-Buchse, ist sie kaputt, und die Umwälzung steht.
- **USB-A-Einbaubuchse** (Original-Stecker bleibt dran): nicht weiter verfolgt, weil die Pumpe umgebaut werden darf und JST-XH ohnehin der Standard für abgehende Kabel wird.

Ersetzt durch E99.

### V67 · Pumpen-Buck über seinen EN-Eingang schalten statt je ein P-MOSFET (verworfen am 28.10.2026)
Vorschlag des Nutzers vom 28.10.2026: Den EN-Eingang des D36V50F6 nutzen. 4,7 kΩ von EN nach GND, 1 kΩ in Reihe von GPIO4, High = Wandler an. Geprüft:
- **Elektrisch geht es.** Laut Pololu gilt auch beim D36V50F6: unter 1,2 V schläft der Wandler, über 1,35 V läuft er, EN hat 100 kΩ nach VIN. Mit 4,7 kΩ liegen ohne Signal 0,51–0,57 V an (Netzteil 11,4–12,6 V), mit GPIO High ca. 2,8 V. Einen High-Zustand beim Start gibt es nicht, GPIO4 hat nur einen Low-Puls. Die Masse bleibt fest verbunden, das Problem aus V64 wäre gelöst.
- **E6 bliebe erfüllt:** Jede Pumpe hätte weiter zwei Schalter in Reihe (Hauptschalter und Wandler), dazu das Servo-Signal.
- **Nachlauf:** C14 hält nach dem Abschalten 1–3 s lang Spannung, weil die Treiber kaum Strom ziehen. Die gespeicherte Energie (ca. 18 mJ) reicht für wenige Millisekunden Motorlauf, also Mikroliter. Unkritisch, wenn die Firmware zuerst das Servo auf Stopp setzt.
- **Der Haken:** Beide Pumpen hätten immer gleichzeitig Strom. Liefe der Treiber der Dünger-Pumpe defekt von selbst, würde er bei **jedem Nachfüllen** mitlaufen, mehrere Minuten am Tag statt einiger Sekunden. Es gibt keinen Sensor für die Düngermenge, niemand würde es merken, und eine Dünger-Überdosis ist für Garnelen gefährlich. Mit je einem Schalter läuft ein defekter Treiber nur in seinem eigenen Dosierfenster.
- Die Ersparnis ist klein (ca. 5 € Teile), und den frei werdenden GPIO5 braucht im Moment nichts.

Falls die Lösung später doch gebraucht wird: 2,2 kΩ statt 4,7 kΩ nach GND. Das gibt mehr Abstand zur Schaltschwelle, falls der interne Pull-up kleiner ausfällt als 100 kΩ, bei GPIO High liegen dann noch ca. 2,3 V an.

E96 bleibt.

### V68 · Notbetrieb bei totem I²C-Bus (verworfen am 28.10.2026)
Geplant war: Hängt der I²C-Bus dauerhaft, darf der Hauptschalter für den Heizer wieder an, wenn das Wasser zu kalt wird. Verworfen, weil dann ohne lesbaren Füllstand geheizt würde (Heizen nur bei Wasserstand „OK“) und ein defekter MCP23017 einen Ausgang festhalten könnte, der mit dem Hauptschalter wieder Strom bekäme. Ohne Notbetrieb kühlt das Wasser bis zur Reaktion des Nutzers langsam auf Raumtemperatur ab (im Winter ca. 18 °C), das übersteht der Besatz einige Tage. Weniger Firmware (E104).

### V69 · Schutzdiode am 5-V-Kreis gegen einen defekten Wandler (verworfen am 28.10.2026)
Eine TVS-Diode (z. B. P6KE6V8A) sollte begrenzen, falls der 5-V-Wandler 12 V durchreicht. Sie begrenzt aber erst bei ca. 10 V und schützt die 5-V-Teile damit kaum. Der Fehler ist selten, das Gerät schaltet dabei alle Lasten ab (Hauptschalter aus). Bewusst akzeptiertes Restrisiko (E104).

### Nicht weiter verfolgt
Google Workspace und Squarespace-Domain spielen für das Projekt keine Rolle.
