# 03 · Firmware und Betrieb

*Stand: 1. November 2026. Umbau, Teil A ([15](../archiv/15_review_protokoll.md)): Wartung unterdrückt nur die passenden Alarme (E124), Leck stoppt den Nebler nicht mehr (E110), Peltier in Stufe 3 über D4184 (E97), Watchdog-Zeiten (E111), zweiter I²C-Bus (E108), Strommessung als Diagnose (E109, E115), Restrisiken E102 und E116, ATO-Frage nur noch in 08. Davor 28.10.: Obergrenze präzisiert (E105: nicht abschalten, solange gekühlt wird, Nebler nie gesperrt), klemmendes Peltier (E106). Davor: Aus der Ausfallanalyse: Rückmeldungen (E101, E102), Ausfallszenario I²C-Bus, feste Obergrenze der Wassertemperatur als Schutzregel (E105) statt der Diagnose „Temperatur steigt, obwohl nichts heizt“. Davor am selben Tag: Verriegelung Nebler ⟷ Peltier nur noch Reserve (E30), Hinweis auf die Folgen der Schaltung für die Firmware ([Verbindungstabelle](../../hardware/verbindungstabelle.md)). Vorher 27.10.: Leckage: Sensor im Rucksack, Reaktion ohne Hauptschalter (E78, E79, V57, V58). Watchdog-Sperre übersteht Stromausfall, Rückmeldung an den ESP32 (E75). Heizen mit dem fertigen 12-V-Heizer (E71): Solltemperatur unter seinem Thermostat, Einschaltdauer als Messung des Wärmebedarfs. Vorher 26.10.: Tagesrhythmus, Modi und Wartung an E16, E18, E27, E50–E55 angepasst. Wartung stoppt jetzt auch die Umwälzpumpe (E58), Vorwarnung vor dem Ende (E56), Aktionen stoppbar (E57). Bauteiltest an das Interaktionskonzept angepasst (E65). Ungültige DS18B20-Werte und Leitwert-Kompensation ergänzt (E69, E70).*

## Regelung

### Sommer: Kühlen
In Stufe 3 schaltet ein D4184 das Peltier ein und aus (E97), ab Stufe 4 die H-Brücke in Richtung „Kühlen“ ([18](18_projektplan.md)). Zweipunktregelung mit Hysterese (z. B. ein bei 22,5 °C, aus bei 21,5 °C). Die Lüfterdrehzahl folgt per PWM der Kühlkörpertemperatur. Das Peltier wird **nur ein- und ausgeschaltet, nicht per PWM gedimmt**: Schnelle Thermozyklen sind der Hauptverschleißmechanismus von Peltier-Elementen, wenige lange Zyklen schonen es.

### Winter: Heizen
Primär über den Heizer (1–2× Nissō Super Mini, E71, [19](19_heizung.md)), gleiche Hysterese-Logik. Der Heizer hat einen eigenen festen Thermostat (26 °C ± 2,5 °C). Die Solltemperatur bleibt deshalb **deutlich unter 23,5 °C**, sonst schaltet er sich selbst ab, und die Diagnose „Heizung wirkt nicht“ meldet einen Fehler, den es nicht gibt. **Die Einschaltdauer wird mitgeschrieben:** Sie misst nebenbei den echten Wärmebedarf (Einschaltdauer × Heizleistung = Wärmeverlust des Beckens) und zeigt, ob ein zweiter Heizer nötig ist ([18](18_projektplan.md), Stufenplan Temperatur). Peltier-Heizen als Backup (ab Stufe 4): H-Brücke in Richtung „Heizen“, Noctua auf Minimaldrehzahl. Beim Wechsel der Stromrichtung gilt eine **Totzeit von ca. 5 Minuten stromlos**, damit sich das Temperaturgefälle im Element abbaut. Das vermeidet mechanischen Stress auf die internen Lötstellen.

### ATO (Nachfüllen)
- Sensor 1 (Arbeitsniveau) trocken → Peristaltikpumpe läuft, bis Sensor 1 wieder nass ist.
- Sensor 2 (Überfüllschutz) nass → Pumpe hart aus, Alarm.
- Maximale Pumplaufzeit **pro Nachfüllvorgang** und **pro Tag**. Wird eine Grenze erreicht, stoppt die Pumpe und es gibt eine Warnung.

**Offen:** welche Rolle die zwei Sensoren haben. Frage und Optionen stehen in [08](08_offene_fragen_und_ideen.md) („Rolle der Füllstandssensoren klären“).

**Ergänzt aus der Pumpen-Recherche** ([10](10_aktorik.md)):
- **Entprellung:** Ein Sensor gilt erst nach 10–30 s durchgehend gleichem Signal als umgeschaltet (Wellen).
- **Timeout pro Vorgang** ca. das Doppelte der kalibrierten Füllzeit (ca. 8 min). Danach **Fehlerzustand, der manuell freigegeben werden muss** (am Encoder oder in der Web-App, E53), statt nur einer Warnung.
- **Sperrzeit** von mindestens 15 Minuten zwischen zwei Füllvorgängen.
- **Kein Nachfüllen in der Nachtruhe** (Pumpengeräusch im Schlafzimmer). Der Puffer zwischen den Sensoren deckt die Nacht ab.
- **Plausibilität:** unterer Sensor trocken, oberer nass → Defekt, Pumpe sperren.
- **Servo-Signal nur im Vorwärts- und Stoppbereich** (≤ 1600 µs), Rückwärts ist in der Firmware gesperrt.

### CO2
- **Rein zeitgesteuert:** Das Magnetventil öffnet und schließt nach dem Tagesplan (siehe Tagesrhythmus). Die Menge bestimmt das Nadelventil.
- **Keine Rückkopplung**, weil es im Gerät keinen pH-Sensor gibt (E33, siehe [09](09_sensorik.md)). Ob die Dosierung passt, zeigt die wöchentliche Handmessung.

### Umwälzpumpe
Läuft immer, außer im Wartungsmodus. Ihr sicherer Zustand ist „an“: Ohne aktives Signal der Firmware läuft sie, abgeschaltet wird sie nur aktiv (E58, Hardware in [02](02_hardware.md)).

### Leitwert
Nur Messung, keine Regelung hängt daran (E35). Die Firmware schickt dem EZO-EC regelmäßig die Temperatur von DS18B20 Nr. 1, bei dessen Ausfall von Nr. 2, zur Temperaturkompensation (E69, E70). Fallen beide aus, wird der Leitwert als „unsicher“ markiert.

### Verriegelungen und Sicherheitsregeln
- Heizen wird gesperrt, wenn sich die Temperatursensoren um mehr als ca. 1 °C widersprechen oder einer ausfällt. Voraussetzung: einmaliger **Offset-Abgleich** aller Fühler bei der Inbetriebnahme, sonst lösen die ±0,5 °C Toleranz des DS18B20 die Regel schon im Normalbetrieb aus (siehe [09](09_sensorik.md)). Es gibt nur zwei Fühler, keine 2-aus-3-Logik (E70).
- Ein DS18B20-Wert von genau 85,0 °C (Startwert nach Spannungseinbruch) oder −127 °C (Lesefehler) sowie jede Messung mit falscher Prüfsumme (CRC) gilt als ungültig und wird wie ein ausgefallener Fühler behandelt (E70).
- Peltier-Heizen und Heizer sind gegeneinander verriegelt.
- **Verriegelung Nebler ⟷ Peltier: nur Reserve** (E30). Für das Netzteil ist sie seit dem GST220A12 nicht mehr nötig ([02](02_hardware.md), „Strombedarf“). Bleibt in der Firmware als Option: Während einer Nebelsession pausiert das Peltier. Dank der Trägheit des Wassers bewegt sich die Temperatur in den wenigen Minuten nur um Zehntelgrade.
- **Obergrenze der Wassertemperatur** (E105): Über 27 °C sind Heizer und CO2 gesperrt, Alarm. Der Hauptschalter geht aus, außer es wird gerade gekühlt. Wird das Wasser damit in einer Stunde nicht kühler, liegt es am Zimmer: Der Hauptschalter darf wieder an und bleibt an, bis das Wasser unter 26 °C war. Der Heizer bleibt bis unter 26 °C gesperrt. **Der Nebler wird nie gesperrt**, er ist nur aus, solange der Hauptschalter aus ist. Fängt einen durchlegierten Heizer- oder Nebler-Schalter ab ([Ausfallanalyse](../../hardware/ausfallanalyse.md), MA8).
- **Klemmendes Peltier** (E106, ab Stufe 3): Ist das Peltier aus, steht nach dem Nachlauf auch der Lüfter. Wird der Kühlkörper trotzdem heiß (über ca. 50 °C), läuft das Peltier ungewollt: Hauptschalter aus, Alarm.
- Heizer nur frei, wenn der Wasserstand „OK“ meldet. Ob der Heizer selbst einen Trockenlaufschutz hat, ist offen ([08](08_offene_fragen_und_ideen.md)).

Diese Schutzregeln gelten immer. Sie sind keine Alarmgrenzen und lassen sich in der Web-App nicht verstellen. Die Alarmgrenzen dagegen sind dort frei einstellbar (E52).

**Was die Schaltung von der Firmware verlangt** (umgekehrte Logik bei Umwälzpumpe und Lüfter, Neuaufsetzen des MCP23017 nach jedem Start, Servo-Signal nur bei eingeschaltetem Pumpenschalter): Abschnitt „Folgen für die Firmware“ in der [Verbindungstabelle](../../hardware/verbindungstabelle.md).

## Tagesrhythmus

Der Tag des Beckens beginnt, wenn du aufstehst (E18).

- **Ein einziges Ereignis von außen:** „Der Tag beginnt jetzt“. Es kommt vom iPhone-Aufwach-Trigger über Apple Home oder wird von Hand ausgelöst, in der Web-App oder zusätzlich in Apple Home (E50).
- **Das Gerät berechnet alles andere selbst:** Licht an, Licht aus nach z. B. 8 Stunden, CO2-Zeiten, Nebelfenster.
- **Feste Tagesdauer**, nur der Startpunkt wandert.
- **Kein Zeitfenster** für den Start (V37). Stattdessen lässt sich der **Tagesstart zurücksetzen**, in der Web-App und zusätzlich in Apple Home. Beispiel: Der Tag wurde um 5 Uhr versehentlich gestartet. Nach dem Zurücksetzen wartet das Gerät wieder auf das Aufwach-Signal oder die Fallback-Uhrzeit.
- **Fallback:** Kommt bis zur Fallback-Uhrzeit kein Signal (du bist weg, iPhone aus, WLAN kaputt), startet das Gerät mit dem **Default von der Plattform**. Läuft komplett offline dank RTC.

Begründung: Eine Verschiebung um ein paar Stunden ist für die meisten Bewohner eines Paludariums unproblematisch. Je weniger Signale von außen nötig sind, desto weniger kann schiefgehen.

**CO2** startet mit dem Tagesbeginn ohne Vorlauf und endet ca. 1 h vor Licht aus (E39).

## Modi

| Modus | Was er tut | Ende |
|---|---|---|
| **Nachtruhe** | Kein Nebel, kein Nachfüllen (ATO), Matrix aus, Bedienungstöne aus, nicht dringende Warnungen warten bis zum Aufwachen | Tagesbeginn |
| **Wartung** | Stoppt alle Pumpen **einschließlich der Umwälzpumpe** (E58), Heizung und Nebler, z. B. für Wasserwechsel. Sie unterdrückt **nur die passenden Alarme**, also die der Funktionen, die sie stoppt oder die man bei ihr absichtlich stört. Ein Leck und Fehler am Gerät selbst kommen immer durch, auch im Bauteiltest (E124, vorher hieß es hier „stoppt … Alarme“). Der Mistflow muss stromlos sein, bevor man ihn aus dem Wasser nimmt ([12](12_bestand_dooa.md)). Startet auch automatisch mit einer Kalibrierung aus der Web-App (E54). Die Matrix bleibt an, die laufende Wartung ist auf jeder Seite sichtbar (E64) | **Automatisch nach z. B. 30 Minuten**, damit man es nicht vergessen kann. 2 Minuten vorher Vorwarnung, verlängern oder beenden auf der Wartungsseite (E56, Bedienung in [04](04_bedienung_und_alarme.md)) |
| **Bauteiltest** | Einzelne Bauteile roh ein und aus, nur innerhalb des Wartungsmodus und nur am Gerät (E50, E51). Eine Seite pro Bauteil, es läuft höchstens das Bauteil der sichtbaren Seite (E65) | Bauteil aus, sobald man seine Seite verlässt. Spätestens mit dem Wartungsmodus |
| **Aktion** (z. B. Nebel für einige Minuten, jetzt nachfüllen, jetzt düngen) | Übersteuert den Automatikbetrieb, mit denselben Schutzregeln wie die Automatik (Laufzeitgrenzen, Sensoren) | **Zeitlich bzw. mengenmäßig begrenzt**, danach zurück zur Automatik. Vorzeitig stoppbar (E57) |

**Regeln:**
- Alles Manuelle hat eine Ablaufzeit.
- **Stoppen statt warten:** Eine laufende Aktion lässt sich vorzeitig stoppen, ebenso eine laufende automatische Nebelsession. Diese eine Session entfällt, die nächste kommt normal. Heizen, Kühlen, ATO und CO2 lassen sich so nicht stoppen, dafür gibt es den Wartungsmodus. Abgebrochene Mengen werden nicht nachgeholt (E9, E57).
- Jede lokale Änderung wird sofort an Apple Home und die Plattform gemeldet. Alle Touchpoints zeigen immer denselben Zustand.
- **Ereignisse landen im Protokoll:** Beim Beenden des Wartungsmodus kommt eine Push-Nachricht, und in der Web-App trägst du ein, was gemacht wurde (Wasserwechsel, Sensoren gereinigt, Tank aufgefüllt usw.). Die Einträge setzen die passenden Erinnerungen und Zähler zurück. Einen Tankwechsel ohne Wartungsmodus trägst du in der Web-App ein. Das Gerät erkennt ihn nicht (E55).

## Diagnosen (virtuelle Sensorik)

**Muster:** Aktion → erwartete Wirkung → Zeitfenster → Diagnose, wenn die Wirkung ausbleibt.

Das Gerät misst nicht nur, es versteht, was seine Messungen bedeuten. Das ist der stärkste Unterschied zu Einzellösungen.

### Kurzfristig, auf dem Gerät

| Beobachtung | Mögliche Diagnose | Hinweis |
|---|---|---|
| ATO läuft, Arbeitssensor wird nicht wieder nass | A) Vorrat leer · B) Sensor, Pumpe oder Schlauch defekt | Nach Laufzeitgrenze stoppen. Mit geschätzter Restmenge kombinieren: Sagt der Zähler „noch 400 ml“, eher Sensor, Pumpe oder Schlauch |
| Überfüllsensor wird nass | Arbeitssensor defekt oder Pumpe läuft trotz Abschaltung | Pumpe hart aus, Alarm |
| Seit X Tagen kein einziger Nachfüllvorgang | Biofilm auf der Prismenspitze täuscht „nass“ vor | Bei offenem Becken mit Nebler ist keine Verdunstung unmöglich → Warnung, Sensor reinigen |
| Heizung läuft, Temperatur steigt nicht | Heizer defekt oder nicht mehr im Wasser · eigener Thermostat des Heizers hat abgeschaltet (Solltemperatur zu nah an 23,5 °C) · Heizleistung reicht nicht (Raum sehr kalt) | |
| Peltier kühlt lange ohne Ziel zu erreichen | Raum zu heiß für die Kühlleistung, Kühlkörper verstaubt | |
| Lüfterdrehzahl passt nicht zum PWM | Lager alt, etwas blockiert | Bei Ausfall: Peltier abschalten |
| Temperatur steigt während jeder Nebelsession | Normal: Der Mistflow gibt Wärme ans Wasser ab | Kein Fehler, aber bei der Kühlleistung im Sommer einplanen ([12](12_bestand_dooa.md)) |
| Licht soll an sein, Lichtsensor sieht dunkel | Steckdose oder Apple-Home-Automation hat nicht geschaltet | |
| Messwert ändert sich unmöglich schnell | Sensorfehler | Plausibilitätsprüfung |
| Rückmeldung passt nicht zum Sollzustand (Hauptschalter, CO2-Schalter) | Schalter durchlegiert oder unterbrochen, Ventilkabel ab | Hauptschalter: Alarm, der Betrieb läuft weiter (E101, E110). CO2-Schalter: Alarm, CO2 bleibt aus, Hauptschalter aus, in der CO2-Zeit erst zu deren Ende (E102, E110) |
| Strom von Nebler oder Umwälzpumpe passt nicht (U13, U14) | Last steht (Sicherung, Wandler, Kabel, Gerät), Motor blockiert, Schalter klemmt | Alarm (E109). Überstrom am Nebler länger als ca. 5 s: Nebler aus (E115) |

**CO2:** Ohne pH-Sensor im Gerät gibt es keine Kurzzeit-Diagnose für das CO2 („Flasche leer“, „Ventil undicht“). Ersatz ist offen, siehe [08](08_offene_fragen_und_ideen.md). Die alten pH-Diagnosen stehen im Archiv von [09](09_sensorik.md).

### Langfristig, in der Cloud

| Beobachtung | Mögliche Diagnose | Hinweis |
|---|---|---|
| Wasserstand sinkt deutlich öfter als normal | Ansaugrohr verstopft (Pumpe saugt Filterkammer leer) **oder Leck** | Braucht eine gelernte „normale“ Verdunstung pro Tag, schwankt mit Jahreszeit. Leck ist die gefährlichere Erklärung → warnen statt still weiterfüllen |
| Peristaltik-Zähler | Vorrat (Osmosewasser, Dünger) wird knapp | Hinweis, bevor er leer ist. Schläuche nutzen sich ab → gelegentlich kalibrieren. Die ATO-Pumpe (DC-Motor) zählt nur zeitbasiert, also ungenauer. Wurde das Auffüllen nicht eingetragen, kommt der Hinweis zu früh (E55). Optional genauer per Wägezelle unter dem Vorrat |
| Leitwert steigt langsam über Wochen | Wasserwechsel fällig | Erinnerung nach Bedarf statt nach festem Kalender |
| Wöchentliche pH-Handmessung weicht vom gewohnten Bereich ab | CO2-Flasche leer, CO2-Menge verändert oder KH verändert | Langsamer Indikator aus manuellen Einträgen. Mit KH-Tropfentest lässt sich der CO2-Gehalt berechnen |
| Kalibrierwerte des pH-Handmessgeräts verschlechtern sich | Elektrode des Handmessgeräts bald tauschen | Nur wenn Steilheit und Offset eingetragen werden (siehe [09](09_sensorik.md)) |

## Sicherheit in drei Ebenen

| Ebene | Was | Schützt vor |
|---|---|---|
| **1 · Software** | Verriegelungen, Plausibilität, Laufzeitgrenzen, Redundanz | Defekte Sensoren, falsche Werte |
| **2 · Unabhängiger Aufpasser** | Externer Watchdog + Hauptschalter in Reihe vor den kritischen Lasten | Firmware hängt, Boot-Schleife, durchlegierter MOSFET |
| **3 · Passive Physik** | Fester Thermostat im Heizer (E71), begrenzter ATO-Vorrat, gedrosseltes CO2 | Fehler, die Software und Elektronik gemeinsam nicht abfangen |

### Der externe Watchdog

Prinzip Totmannschaltung (wie das Pedal beim Lokführer): Der ESP32 gibt einem kleinen externen Chip regelmäßig einen Impuls. Bleibt er ca. 3 s aus, gibt der Chip den Hauptschalter nicht mehr frei, nach ca. 30 s startet er den ESP32 neu. Im Normalbetrieb setzt der Impuls nie aus (E111, Details in [14](14_watchdog_hauptschalter.md)).

- **Warum extern?** Der interne Watchdog sitzt im selben Chip und kann bei einem seltsamen Zustand (Spannungseinbruch, Hängen im Boot) mit betroffen sein. Außerdem startet er nur neu und schaltet keine Lasten ab. Der externe hält die Lasten auch während Neustart und Boot-Schleife aus.
- **Wichtig:** Den Impuls **nicht blind per Timer** senden, sondern erst nach einem sauberen Durchlauf der Hauptschleife (Sensoren gelesen, Plausibilität geprüft, Aktoren gesetzt). Sonst „lebt“ die Firmware für den Watchdog, obwohl die Regelung hängt.
- **Fail-safe:** Fällt der Aufpasser selbst aus, sind die Lasten aus.
- **Sperre:** Nach zu vielen Eingriffen bleibt der Hauptschalter gesperrt, bis man ihn **am Gerät** freigibt (E45, E53), auch über einen Stromausfall hinweg. Der ESP32 liest mit, ob der Watchdog freigibt, und zeigt die Sperre an (E75).

### Bewusst akzeptiertes Restrisiko

Eine Firmware, die läuft, Lebenszeichen sendet und trotzdem falsch regelt, fängt Ebene 2 nicht ab. Für ATO und CO2 greift die Physik (Ebene 3). **Für Überhitzung durch Wasser gibt es nur eine grobe Barriere außerhalb der Firmware:** den festen Thermostat im Heizer (26 °C ± 2,5 °C, greift im ungünstigsten Fall erst bei 28,5 °C, E71). Beim Peltier-Heizen gibt es keine. Ein Bimetall-Thermoschalter wurde bewusst verworfen (V6 in [07](07_entscheidungen.md)). Beide Temperaturfühler werden von derselben Firmware gelesen. Folge: Die Heizlogik muss sauber und gut getestet sein. Ein zweiter Mikrocontroller (Stufe B) kann später nachgerüstet werden.

**Seit E33:** Eine CO2-Überdosierung erkennt das Gerät nicht mehr selbst. Dagegen schützen nur noch das konservativ eingestellte Nadelventil (Ebene 3) und der Hauptschalter bei hängender Firmware (Ebene 2).

**Seit E58:** Hängt die Firmware mitten im Wasserwechsel, läuft die Umwälzpumpe nach dem Neustart an, weil ihr sicherer Zustand „an“ ist. Ob die Wartung einen Neustart übersteht, ist offen ([08](08_offene_fragen_und_ideen.md)).

**Seit E102 und E110:** Zeigt die Rückmeldung des CO2-Schalters außerhalb der CO2-Zeit „bestromt“, geht der Hauptschalter aus, mit ihm Nebler und Heizer. Das passiert auch bei harmlosen Ursachen (Ventilkabel ab, Spule offen, F6 ausgelöst), die Firmware kann sie nicht vom durchlegierten Schalter unterscheiden ([Verbindungstabelle](../../hardware/verbindungstabelle.md), G48).

**Seit E116:** Fällt der 3,3-V-Regler des DevKitC aus oder wird das DevKitC unter Strom gezogen, kann eine Zeile der Matrix dauerhaft hell leuchten. Für Tiere und Pflanzen ungefährlich, die Umwälzpumpe läuft weiter. Bedienhinweis in [04](04_bedienung_und_alarme.md).

## Ausfallszenarien

| Szenario | Was passiert | Schutz |
|---|---|---|
| Kurzer Stromausfall | Alles steht. Das Wasser puffert die Temperatur für Stunden | Sauberer Neustart, **nichts nachholen**, Dauer per RTC notieren und melden. Cloud-Wächter alarmiert |
| Flackernder Strom | Ständige Neustarts, Stress für das Peltier | Boot-Schleifen erkennen → Notbetrieb. Was „Notbetrieb“ hier heißt, ist offen ([08](08_offene_fragen_und_ideen.md)) |
| Firmware hängt | Regelung steht still | Externer Watchdog: Lasten nach ca. 3 s aus, Neustart nach ca. 30 s (E111); die atmenden Pixel der Matrix bleiben stehen. Die Umwälzpumpe läuft weiter (E58) |
| Fehlerhaftes Update | Gerät startet nicht mehr | Zwei Firmware-Partitionen mit automatischem Zurückrollen |
| Heizung bleibt an | Überhitzung | Hauptschalter, fester Thermostat im Heizer (spätestens ca. 28,5 °C, E71). Beim Peltier-Heizen nur der Hauptschalter |
| **ATO-Pumpe bleibt an** | **Überschwemmung** | Überfüllsensor, Laufzeitgrenze, Hauptschalter, Vorratsbehälter kleiner als freier Platz im Becken |
| ATO-Sensor verschmutzt | Pumpe füllt nie nach, Pegel sinkt unbemerkt | Plausibilität „X Tage kein Nachfüllen“, monatliches Reinigen |
| Pegel sinkt trotzdem weit ab | Mistflow schaltet ab (eigener Trockenlaufschutz), danach läuft die Umwälzpumpe trocken und wird beschädigt | ATO-Diagnosen; Heizer ist über „Wasserstand OK“ gesperrt |
| Wasserwechsel, Pegel absichtlich niedrig | Umwälzpumpe könnte trocken laufen | Wartungsmodus stoppt sie (E58), Vorwarnung vor dem Ende (E56) |
| Netzteil fällt aus | Wie Stromausfall | Netzteil extern und ohne Werkzeug tauschbar; Cloud-Wächter alarmiert |
| **CO2-Ventil bleibt offen** | **Lebensgefahr für Tiere** | Gedrosselter Durchfluss, Hauptschalter. (Die frühere Erkennung über den pH-Abfall entfällt, siehe [09](09_sensorik.md)) |
| CO2-Flasche leer | Pflanzen bekommen kein CO2, für Tiere ungefährlich | Fällt erst bei der wöchentlichen pH-Messung auf. Bessere Erkennung offen |
| Lüfter fällt aus | Warme Seite des Peltier überhitzt | Tacho überwachen, Peltier abschalten |
| Sensor defekt oder widersprüchlich | Falsche Regelung | Redundanz, Plausibilität, sicherer Zustand |
| Wasser läuft aus dem Becken | Leeres Becken | Auffällig häufiges Nachfüllen (oben), ATO durch die Tankgröße begrenzt (E7). Kein verkabelter Sensor unter dem Becken (V58), optional ein Apple-Home-Sensor ([05](05_apple_home.md)) |
| I²C-Bus hängt | Ausgänge des MCP23017 frieren ein, Füllstand und Leck unlesbar | Hauptschalter aus, ATO und Dünger gesperrt, Reset über den Watchdog. Bleibt der Bus tot: Hauptschalter aus und Alarm, kein Notbetrieb (V68) ([Ausfallanalyse](../../hardware/ausfallanalyse.md), MA1). Am ersten Bus hängt seit E108 nur der MCP23017, RTC, Lichtsensor, EZO-EC und Strommesser am zweiten (E100, E108) |
| Wasser im Gerät (Schlauch abgesprungen, Kondensat, Brücke undicht) | Wasser an der Elektronik | Konstruktion des Rucksacks (E78). Leckagesensor im Rucksackboden (E79): **ATO- und Dünger-Pumpe stoppen, Alarm.** Der Nebler läuft weiter, die Alarmseite bietet „Nebler stoppen“, falls das Wasser vom Nebel kommt (E110, vorher stoppte auch er). Heizer, Peltier und Umwälzpumpe laufen weiter, der Hauptschalter bleibt unberührt (V57). Der Alarm kommt auch in der Wartung durch (E124) |
| Vorratstank undicht (Ventil, Klebestelle) | Osmosewasser oder Dünger läuft am Tankplatz aus | Tank fasst wenig (E7). Kein Leckagesensor am Tankplatz (V58) |
| WLAN oder Internet weg | Kein Logging, keine Push-Nachrichten | Gerät arbeitet weiter, puffert, eskaliert lokal |
| Backend ausgefallen | Kein Logging, keine Erinnerungen | Gerät arbeitet weiter; Eskalation mangels Reaktion bis zum Piezo |
| Apple TV ausgefallen | Licht schaltet nicht, kein Aufwach-Signal | Tagesbeginn per Fallback-Uhrzeit oder von Hand in der Web-App; Diagnose „Licht soll an, aber dunkel“ |
| Mensch vergisst etwas | Z. B. Wartungsmodus bleibt an | Alles Manuelle hat eine Ablaufzeit |

Bauteil für Bauteil durchgegangen in der [Ausfallanalyse](../../hardware/ausfallanalyse.md).

**Nach jedem Fehler:** Definierter Zustand, auf die Uhr schauen, Ausfallzeit notieren und melden, dann normal weiter. Keine verpassten Aktionen nachholen (z. B. nicht drei Düngerdosierungen auf einmal).

## Regelmäßige Wartung

| Intervall | Aufgabe |
|---|---|
| Wöchentlich | pH mit dem externen Messgerät messen und auf der Plattform eintragen |
| Monatlich (bei einer der pH-Messungen) | Prismenspitzen der Füllstandssensoren kurz abwischen |
| Regelmäßig | Obersten Filterschwamm in Kammer 2 (Grobfilter) in Beckenwasser auswaschen; Kaskadenrinne mit Bürste reinigen, bevor der Fluss leidet ([12](12_bestand_dooa.md)) |
| Alle 3–4 Monate | Schwingplatte des Mistflow tauschen (im Wartungsmodus) |
| Alle paar Monate (beim Auffüllen der Tanks) | Sieb der Tankbasis reinigen, Dünger kristallisiert leicht aus (siehe [11](11_vorratstanks.md)) |
| Jährlich | BPT-Schlauch im Kopf der ATO-Pumpe sichtprüfen, bei Abflachung tauschen. Vorher den Tank abheben |
| Nach Bedarf | Peristaltikpumpen kalibrieren (ml/min mit Messzylinder) und Leitwertsonde kalibrieren, beides geführt in der Web-App (E54). pH-Handmessgerät kalibrieren (Kalibrierwerte eintragen) |

Das Gerät kann an diese Aufgaben über die Plattform erinnern. Was erledigt ist, trägst du auf dem Handy ein (E55). Einen Probealarm gibt es nur auf Knopfdruck in der Web-App (E27).
