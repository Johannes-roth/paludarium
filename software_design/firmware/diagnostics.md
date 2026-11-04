---
type: thema
status: aktuell
description: Diagnosen nach dem Muster „Aktion → erwartete Wirkung → Zeitfenster“, kurzfristig auf dem Gerät und langfristig in der Cloud.
updated: 2026-11-04
decisions: [E10, E11, E32, E33, E55, E101, E102, E109, E110, E115]
---
# Diagnosen (virtuelle Sensorik)

**Muster:** Aktion → erwartete Wirkung → Zeitfenster → Diagnose, wenn die Wirkung ausbleibt.

Das Gerät misst nicht nur, es versteht, was seine Messungen bedeuten. Das ist der stärkste Unterschied zu Einzellösungen.

## Kurzfristig, auf dem Gerät

| Beobachtung | Mögliche Diagnose | Hinweis |
|---|---|---|
| ATO läuft, Arbeitssensor wird nicht wieder nass | A) Vorrat leer · B) Sensor, Pumpe oder Schlauch defekt | Nach Laufzeitgrenze stoppen. Mit geschätzter Restmenge kombinieren: Sagt der Zähler „noch 400 ml“, eher Sensor, Pumpe oder Schlauch |
| Überfüllsensor wird nass | Arbeitssensor defekt oder Pumpe läuft trotz Abschaltung | Pumpe hart aus, Alarm |
| Seit X Tagen kein einziger Nachfüllvorgang | Biofilm auf der Prismenspitze täuscht „nass“ vor | Bei offenem Becken mit Nebler ist keine Verdunstung unmöglich → Warnung, Sensor reinigen |
| Heizung läuft, Temperatur steigt nicht | Heizer defekt oder nicht mehr im Wasser · eigener Thermostat des Heizers hat abgeschaltet (Solltemperatur zu nah an 23,5 °C) · Heizleistung reicht nicht (Raum sehr kalt) | |
| Peltier kühlt lange ohne Ziel zu erreichen | Raum zu heiß für die Kühlleistung, Kühlkörper verstaubt | |
| Lüfterdrehzahl passt nicht zum PWM | Lager alt, etwas blockiert | Bei Ausfall: Peltier abschalten |
| Temperatur steigt während jeder Nebelsession | Normal: Der Mistflow gibt Wärme ans Wasser ab | Kein Fehler, aber bei der Kühlleistung im Sommer einplanen ([mister](../../hardware/actuators/mister.md)) |
| Licht soll an sein, Lichtsensor sieht dunkel | Steckdose oder Apple-Home-Automation hat nicht geschaltet | |
| Messwert ändert sich unmöglich schnell | Sensorfehler | Plausibilitätsprüfung |
| Rückmeldung passt nicht zum Sollzustand (Hauptschalter, CO2-Schalter) | Schalter durchlegiert oder unterbrochen, Ventilkabel ab | Hauptschalter: Alarm, der Betrieb läuft weiter (E101, E110). CO2-Schalter: Alarm, CO2 bleibt aus, Hauptschalter aus, in der CO2-Zeit erst zu deren Ende (E102, E110) |
| Strom von Nebler oder Umwälzpumpe passt nicht (U13, U14) | Last steht (Sicherung, Wandler, Kabel, Gerät), Motor blockiert, Schalter klemmt | Alarm (E109). Überstrom am Nebler länger als ca. 5 s: Nebler aus (E115) |

**CO2:** Ohne pH-Sensor im Gerät gibt es keine Kurzzeit-Diagnose für das CO2 („Flasche leer“, „Ventil undicht“). Ersatz ist offen, siehe [open_questions](../../project/open_questions.md). Die pH-Diagnosen des verworfenen pH-Konzepts stehen im [Archiv](../../archive/09_ph_konzept_alt.md).

Offen sind die Zeitfenster der Diagnosen und nach wie vielen Tagen ohne Nachfüllen gewarnt wird ([open_questions](../../project/open_questions.md), „Zeitfenster der Diagnosen“ und „ATO-Grenzen“).

## Langfristig, in der Cloud

| Beobachtung | Mögliche Diagnose | Hinweis |
|---|---|---|
| Wasserstand sinkt deutlich öfter als normal | Ansaugrohr verstopft (Pumpe saugt Filterkammer leer) **oder Leck** | Braucht eine gelernte „normale“ Verdunstung pro Tag, schwankt mit Jahreszeit. Leck ist die gefährlichere Erklärung → warnen statt still weiterfüllen |
| Peristaltik-Zähler | Vorrat (Osmosewasser, Dünger) wird knapp | Hinweis, bevor er leer ist. Schläuche nutzen sich ab → gelegentlich kalibrieren. Die ATO-Pumpe (DC-Motor) zählt nur zeitbasiert, also ungenauer. Wurde das Auffüllen nicht eingetragen, kommt der Hinweis zu früh (E55). Optional genauer per Wägezelle unter dem Vorrat |
| Leitwert steigt langsam über Wochen | Wasserwechsel fällig | Erinnerung nach Bedarf statt nach festem Kalender |
| Wöchentliche pH-Handmessung weicht vom gewohnten Bereich ab | CO2-Flasche leer, CO2-Menge verändert oder KH verändert | Langsamer Indikator aus manuellen Einträgen. Mit KH-Tropfentest lässt sich der CO2-Gehalt berechnen |
| Kalibrierwerte des pH-Handmessgeräts verschlechtern sich | Elektrode des Handmessgeräts bald tauschen | Nur wenn Steilheit und Offset eingetragen werden (siehe [ph](../../hardware/sensors/ph.md)) |
