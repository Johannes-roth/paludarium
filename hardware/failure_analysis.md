# Ausfallanalyse

*Stand: 1. November 2026. Umbau, Teil A ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)): auf den Stand E108–E123 gebracht, die Funde aus dem zweiten Blick (AA-01 bis AA-18) eingetragen. Zwei I²C-Busse (E108), Strommessung an Nebler und Umwälzpumpe mit eigenen Zeilen für U13 und U14 (E109), Abschaltungen ohne den Nebler (E110), Watchdog-Zeiten (E111), Überstrom am Nebler (E115), Matrix ohne 3,3 V (E116), RTC DS3231 (E119), einadrige Steuerleitung (E122), Stiftleiste des INA219 (E123), neue Zeilen für bisher fehlende Teile. Noch nicht entschiedene Vorschläge stehen als „Vorschlag AA-…, offen“ in der Zeile. Davor 28.10.: Regel E104 ergänzt: Pflanzen zählen wie die Tiere, Nebler-Ausfälle werden in Schritt 3 neu bewertet ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)). Davor: Neu angelegt: Schritt 2 des Technik-Reviews ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)). Grundlage ist die [Verbindungstabelle](verbindungstabelle.md), Kennzeichen wie Q1 oder R20 beziehen sich auf sie. Maßnahmen daraus: E100–E105 ([decisions](../project/decisions.md)). Am selben Tag nach dem Review vereinfacht (E104): kein Notbetrieb, Selbsttest nur beim Start, feste Obergrenze statt Diagnose, flinke Sicherungen. Danach präzisiert: Obergrenze schaltet nicht ab, solange gekühlt wird, und sperrt den Nebler nie (E105), klemmendes Peltier über den Kühlkörperfühler (E106).*

Hier wird jedes Bauteil durchgegangen: Wie kann es ausfallen, was passiert dann im Becken, wer merkt es, und was schützt? Das ist eine vereinfachte **FMEA** (Fehlermöglichkeits- und Einflussanalyse, ein Standardverfahren der Technik). Ausfallarten, die für jedes Teil geprüft werden: bleibt aus · bleibt an · liefert falsche Werte · hängt · Versorgung fehlt · Kabel ab oder Wackelkontakt · Kurzschluss. Aufgeführt sind die Ausfälle, die eine Folge haben.

**Die Regel aus [review](../project/review.md):** Steht bei einer gefährlichen Folge unter „Wer merkt es?“ **niemand**, ist eine Lücke gefunden.

**Regel für Maßnahmen (E104):** Neue Hardware nur, wenn ohne sie ein Fehler die Tiere oder die Pflanzen gefährden kann (Pflanzen ohne Nebel gehen schnell ein), den niemand bemerkt, und wenn wenige einfache Teile reichen. Sonst eine einfache Regel in der Firmware oder ein bewusst akzeptiertes Restrisiko. Jedes zusätzliche Teil und jede zusätzliche Firmware-Logik ist selbst eine Fehlerquelle.

**Bewertung:** **ok** = erkannt und geschützt · **akzeptiert** = harmlos oder bewusst in Kauf genommen ([03](../docs/konzept/03_firmware_und_betrieb.md), „Bewusst akzeptiertes Restrisiko“) · **Lücke → MA…** = Maßnahme unten · **Vorschlag AA-…, offen** = Fund aus dem zweiten Blick auf diese Datei (31.10.2026, [15_review_protokoll](../docs/archiv/15_review_protokoll.md)), noch nicht entschieden ([open_questions](../project/open_questions.md), „Review“). Kennzeichen wie M1–M6 sind dagegen Bauteile (die D4184-Module der Verbindungstabelle).

Die Szenarien für das ganze System (Stromausfall, WLAN weg, Wasserwechsel) stehen in [03](../docs/konzept/03_firmware_und_betrieb.md), „Ausfallszenarien“. Diese Datei geht eine Ebene tiefer, Bauteil für Bauteil.

---

## Ergebnis auf einen Blick

Gefundene Lücken, bei denen ohne Maßnahme niemand einen gefährlichen Fehler bemerkt hätte:

| Lücke | Warum gefährlich | Maßnahme |
|---|---|---|
| **I²C-Bus des MCP23017 hängt** (Hinweis des Nutzers vom 28.10.2026) | Die Ausgänge des MCP23017 frieren ein: ein offenes CO2-Ventil bleibt offen. Füllstand und Leck sind unlesbar. Abgefangen wird das nur, wenn die Firmware es richtig macht | MA1 Ablauf für die Firmware, MA2 zweiter I²C-Bus (E100, fest seit E108) |
| **Hauptschalter durchlegiert** (Q1, Q2, Q3 oder R1) | Der Fehler ist still. Danach hat jede Last nur noch einen Schalter, ohne dass es jemand weiß. Der zweite Fehler wäre dann nicht mehr abgesichert | MA3 Rückmeldung und Selbsttest (E101) |
| **CO2-Schalter durchlegiert** (M1) | Das Ventil ist dauernd offen, auch nachts. Ohne pH-Sonde merkt es das Gerät nicht, es bleibt nur das Nadelventil | MA4 Rückmeldung des CO2-Schalters (E102) |
| **Ausgang des MCP23017 klemmt** | Wie ein durchlegierter Schalter, aber für jede Last am Expander | MA6 Ausgänge zurücklesen (Firmware) |
| **Nasses Kabel an einem 5-V-Abgang** (Umwälzpumpe, Matrix, Sensoren) | Ein Kurzschluss im Kabel bringt den ganzen 5-V-Kreis zum Erliegen, also auch ESP32 und Alarm. Die 12-V-Zweige haben eigene Sicherungen, die 5-V-Abgänge nicht | MA5 eigene Sicherungen und Widerstände (E103) |
| **Uhrzeit falsch** (Knopfzelle leer, Quarz steht) | Der Tag startet über die Fallback-Uhrzeit zur falschen Zeit, CO2 kann nachts laufen | MA7 kein Tagesbeginn über ungültige Uhrzeit (Firmware) |
| **Watchdog hängt mit Freigabe an** (ATtiny) | Wie Hauptschalter durchlegiert: still, bis der ESP32 einmal hängt | MA3 (Selbsttest bei jedem Start), dazwischen akzeptiert (MA9) |
| **Heizer- oder Nebler-Schalter durchlegiert** | Das Wasser wird wärmer, bis der Thermostat im Heizer greift (im ungünstigsten Fall 28,5 °C) bzw. dauernd | MA8 Obergrenze (E105) |
| **Peltier-Schalter durchlegiert** (ab Stufe 3) | Das Wasser kühlt dauernd ab, im Winter womöglich unter die Raumtemperatur | MA12 Kühlkörperfühler (E106) |
| **Nebler oder Umwälzpumpe steht** (Sicherung, Wandler, Kabel, Schalter, das Gerät selbst; seit E104 zählen die Pflanzen) | Ohne Nebel gehen die Pflanzen in einem halben bis ganzen Tag ein, ohne Umwälzung leiden Tiere und Filter. Bisher merkte es niemand | MA10 Strommessung (E109) |
| **Überlast am Nebler** (ca. 3,2 bis 5 A, oder der Ausgang des Boost bricht ein) | F4 löst lange oder gar nicht aus, der Shunt von U13 wird heiß | MA13 Nebler abschalten (E115) |
| **Laststrom über die Steuerader eines D4184** (Leistungsmasse lose) | Die dünne Ader wird heiß, die Last läuft weiter, niemand merkt es | MA14 Steuerleitung einadrig (E122) |

Weniger gefährliche Lücke, die offen bleibt: Ein Leckagesensor ohne Versorgung bleibt stumm (Bauteiltest, E79). Die Umwälzpumpe ist seit E109 überwacht (MA10, vorher eine Idee für später).

**Noch nicht entschieden** sind die Vorschläge aus dem zweiten Blick (31.10.2026, [15_review_protokoll](../docs/archiv/15_review_protokoll.md)): AA-01 (lösen die kleinen Sicherungen vor dem Netzteil aus?), AA-03 (Q1 leitet halb), AA-05 (Selbsttest nach einem Software-Neustart unvollständig), AA-07 bis AA-09 (Rückmeldung als Diagnose, Lebenszeichen durch Störungen, schnelle Absturzschleifen), AA-11 (zweiter Bus), AA-13 (Füllstand ohne Versorgung), AA-15 (Wasser als Leiter), AA-17 (Feuchte auf der Platine). Keiner davon gefährdet Tiere oder Pflanzen, ohne dass es jemand merkt, keiner braucht neue Teile. Entscheidung vor dem ersten Code ([open_questions](../project/open_questions.md), „Review“). Die Zeilen unten nennen sie.

---

## Gemeinsame Ursachen

Fehler, die mehrere Schutzschichten auf einmal treffen ([review](../project/review.md), „Unabhängigkeit der Schutzschichten“).

### I²C-Busse (zwei seit E108)

**Was dran hängt:** Am **ersten Bus** (GPIO8/9) hängt nur der MCP23017. An ihm hängen die Gates von CO2-Ventil, Nebler und Peltier, die Abschaltung der Umwälzpumpe, die Schalter der Dosierpumpen, beide Füllstandssensoren, der Leckagesensor, die Watchdog-Leitungen und die Rückmeldungen von Hauptschalter und CO2-Schalter. Am **zweiten Bus** (GPIO4/5) hängen RTC, Lichtsensor (an einem ca. 40 cm langen Kabel in der Brücke über dem Wasser), EZO-EC und die Strommesser U13, U14 (E108). Bis E108 hing alles an einem Bus.

**Wie ein Bus hängen kann:** Ein Baustein hält die Datenleitung fest (typisch nach einem Neustart des ESP32 mitten in einer Übertragung), ein Kurzschluss im Kabel zum Lichtsensor (Kondensat in der Brücke, seit E108 nur noch am zweiten Bus), ein defekter Baustein.

**Was passiert, wenn der erste Bus hängt:**
- Die Ausgänge des MCP23017 bleiben auf dem letzten Wert. Ein offenes CO2-Ventil bleibt offen, ein laufender Nebler läuft weiter.
- Das Gerät ist blind für Füllstand und Leck. Die Schalter der Dosierpumpen frieren seit E108 ebenfalls ein. Laufen kann eine Pumpe trotzdem nur, wenn der ESP32 ihr Servo-Signal schickt.
- Der ESP32 kann den MCP23017 nicht direkt zurücksetzen: dessen Reset hängt an EN, und EN zieht nur der Watchdog.
- Der Watchdog merkt nichts, solange der ESP32 Lebenszeichen schickt.

**Wer merkt es:** nur die Firmware. **Lücke → MA1** (MA2 ist mit E108 umgesetzt).

**MA1, Ablauf für die Firmware** (steht jetzt in der Verbindungstabelle, „Folgen für die Firmware“):
1. **Bei einem I²C-Fehler am MCP23017** (Zeitüberschreitung, keine Antwort, ungültige Daten), der sich bei einer sofortigen Wiederholung bestätigt: Hauptschalter aus (GPIO15 hängt direkt am ESP32). Damit sind CO2, Nebler und Peltier stromlos, egal was der Expander ausgibt, und mit ihnen Heizer und Dosierpumpen. ATO und Dünger sperren. Alarm.
2. **Bus freimachen:** neun Takte auf SCL, dann neu initialisieren. Antwortet der MCP23017 wieder: Ausgänge neu setzen, zurücklesen (MA6), Hauptschalter nach den üblichen Prüfungen wieder freigeben. Fällt der Bus öfter als dreimal in einer Stunde aus, weiter mit Schritt 3.
3. **Gelingt das nicht, den MCP23017 über den Watchdog zurücksetzen:** Die Firmware vermerkt den Grund im Flash und schickt absichtlich keine Lebenszeichen mehr. Der Watchdog nimmt nach ca. 3 s die Freigabe weg und zieht nach ca. 30 s EN (E111), ESP32 und MCP23017 starten neu. Das zählt als Eingriff, wiederholt es sich, sperrt der Watchdog (E45).
4. **Ist der Bus nach dem Neustart immer noch tot:** Der Hauptschalter bleibt aus, der Alarm bleibt, bis jemand nachsieht. Nach dem Reset sind alle Pins des MCP23017 hochohmig: CO2, Nebler und Peltier sind über ihre Pull-downs aus, die Umwälzpumpe läuft (E95). Auch der Heizer bleibt aus, das Wasser kühlt langsam auf Raumtemperatur ab (im Winter ca. 18 °C, das übersteht der Besatz einige Tage). Der Nebler steht ebenfalls, sein Gate hängt am MCP23017. **Kein Notbetrieb** (E104, V68 neu bewertet: Auch ein Notbetrieb könnte den Nebler nicht schalten, der Ausfall löst aber sofort Alarm aus): Ohne lesbaren Füllstand dürfte der Heizer nicht laufen (Heizen nur bei Wasserstand „OK“), und ein defekter MCP23017 könnte einen Ausgang festhalten, der mit dem Hauptschalter wieder Strom bekäme.
5. **Lebenszeichen** nur aus einem Durchlauf, der seine Pflichtlesungen geschafft hat. Im Zustand aus Schritt 4 gehört der MCP23017 nicht mehr dazu, sonst würde der Watchdog immer wieder neu starten. Damit führt auch eine Firmware, die den Fehler übersieht, über den Watchdog zum Reset des Expanders.

**MA2, zweiter I²C-Bus (E100, fest seit E108):** Der MCP23017 hat den ersten Bus für sich allein. RTC, Lichtsensor (mit dem langen Kabel), EZO-EC und die Strommesser hängen am zweiten Bus auf GPIO4/5. Der ESP32-S3 hat zwei I²C-Steuerungen. Ein Kurzschluss im Kabel zum Lichtsensor betrifft die Sicherheitssignale nicht mehr. Geplant war der zweite Bus erst nach dem Matrix-Test.

**Was passiert, wenn der zweite Bus hängt** (Kondensat am Kabel zum Lichtsensor, Übersprechen vom HUB75-Kabel, ein defektes Modul): RTC, Lichtsensor, EZO-EC, U13 und U14 sind gleichzeitig unlesbar. Die Lasten laufen weiter, nur die Messungen fehlen. **Wer merkt es:** die Firmware (keine Antwort, E109), Alarm. Der Nebler ist dann nur noch über F4 geschützt, die Überstrom-Regel (E115) greift nicht. MA1 gilt bisher nur für den ersten Bus. **Vorschlag AA-11, offen:** Bus freimachen und Fehler zählen auch für den zweiten Bus, I²C-Kabel nicht im Bündel mit dem HUB75-Kabel, Adern verdrillt.

### Versorgung

| Ursache | Was ausfällt | Folge | Bewertung |
|---|---|---|---|
| Netzteil aus | alles | Keine Regelung, Umwälzpumpe steht. Das Wasser puffert die Temperatur über Stunden. Der Wächter in der Cloud bemerkt das verstummte Gerät | akzeptiert ([03](../docs/konzept/03_firmware_und_betrieb.md)) |
| 5-V-Buck U1 aus oder F1 durch | ESP32, Watchdog, Matrix, Sensoren, Umwälzpumpe | Hauptschalter aus (kein Signal von ESP32 und Watchdog), alle Lasten aus. Umwälzpumpe steht. Wächter | akzeptiert |
| 5-V-Buck U1 reicht 12 V durch | alles am 5-V-Kreis bekommt 12 V | ESP32-Board, Pegelwandler, Matrix, Füllstandssensoren und Umwälzpumpe werden vermutlich zerstört. Der Watchdog überlebt (Regler bis 13,2 V, V54), ohne Lebenszeichen bleibt der Hauptschalter aus. Selten | akzeptiert (E104, eine Schutzdiode würde kaum helfen) |
| 3,3-V-Regler des DevKitC aus | ESP32, MCP23017, alle 3,3-V-Sensoren | Hauptschalter aus, MCP-Ausgänge hochohmig. **Die Umwälzpumpe läuft weiter** (Pull-up auf 5 V, E95). Watchdog zählt Eingriffe und sperrt. Wächter. **Die Matrix kann mit einer Zeile dauerhaft hell leuchten** (R20 hält OE ohne 3,3 V nicht mehr hoch, FD05), im Gerät bleibt das stumm | ok für Tiere und Pflanzen. Matrix akzeptiert mit Bedienhinweis (E116) |
| Signalmasse A07 lose | ESP32 und Sensoren verlieren ihren Bezug | Ströme suchen sich Wege über Signalleitungen, Verhalten unbestimmt. Beim Aufbau Lötstellen der Masse prüfen | akzeptiert (Bauhinweis) |

### Hauptschalter als gemeinsame zweite Schicht

Jede Last hinter dem Hauptschalter hat zwei Schalter in Reihe (E6). Fällt einer davon still aus, ist das zunächst harmlos. Gefährlich wird es erst mit dem zweiten Fehler, und bis dahin weiß niemand, dass die Reserve fehlt. Beim Hauptschalter betrifft das alle Lasten auf einmal: Q1 durchlegiert, Q2 oder Q3 durchlegiert, R1 offen (dann bleibt das Gate nach dem Abschalten geladen). **Lücke → MA3.**

**MA3, Rückmeldung und Selbsttest (E101):** Ein Spannungsteiler von `+12V_SW` auf einen freien Eingang des MCP23017 (GPB6) zeigt, ob hinter dem Hauptschalter Spannung ist. Beim Start testet die Firmware jede Stufe einzeln, bevor sie Lasten einschaltet:

| Schritt | ESP32-Freigabe | Watchdog-Freigabe | erwartet an `+12V_SW` | Wenn nicht: defekt ist |
|---|---|---|---|---|
| 1 | aus | aus (noch keine Lebenszeichen) | aus | Q1 durchlegiert, oder Q2 und Q3 beide |
| 2 | an | aus | aus | Q3 durchlegiert oder der Watchdog gibt zu früh frei |
| 3 | aus | an | aus | Q2 durchlegiert |
| 4 | an | an | an, nach ca. 3 ms | Q1 offen, R2 offen, Kette unterbrochen |
| 5 | aus (Wegnehmen prüfen) | an | aus nach höchstens ca. 10 s | R1 offen, Q1 hängt |

Voraussetzung: Der Watchdog gibt erst frei, wenn er Lebenszeichen bekommt (Programm des ATtiny, [open_questions](../project/open_questions.md)). Schritt 5 dauert, weil sich die Kondensatoren hinter Q1 erst über den Spannungsteiler entladen. Schlägt ein Schritt fehl: Alarm, **der Betrieb läuft weiter** (E110). Eine fehlende Schutzschicht allein ist keine Gefahr, gesperrte Heizer und Nebler wären es. Vor E110 blieben die betroffenen Lasten gesperrt.

**Einschränkung (Vorschlag AA-05, offen):** Die Schritte 1 und 2 brauchen einen Watchdog, der noch nicht freigibt. Nach einem Software-Neustart (Update über WLAN, schneller Absturz, Brownout) fehlen die Lebenszeichen aber kürzer als 3 s, die Freigabe bleibt an (E111). Dann laufen nur die Schritte 3 bis 5, ein durchlegierter Q3 bliebe womöglich monatelang unbemerkt. Vorschlag: Schritte 1 und 2 nur, wenn GPB3 „gibt nicht frei“ zeigt, sonst Hinweis „Selbsttest unvollständig“. Im Bauteiltest die Lebenszeichen dafür absichtlich ca. 3 s anhalten, nach jedem Update und z. B. monatlich.

**Nur beim Start (E101, E104).** Im laufenden Betrieb gibt der Watchdog frei, und abschalten lässt er sich nur, indem der ESP32 keine Lebenszeichen mehr schickt. Jeder solche Ausfall zählt für die Sperre (E45, E111), ein Test in jeder Wartung wäre also jedes Mal ein Eingriff. Vor E111 hätte er außerdem jedes Mal einen Neustart bedeutet. Stattdessen lässt sich der Test von Hand im Bauteiltest auslösen (Neustart, dann die fünf Schritte, siehe aber die Einschränkung oben). Ein Schalter, der zwischen zwei Starts ausfällt, bleibt bis zum nächsten Start unbemerkt. Das ist akzeptiert: Gefährlich wird erst ein zweiter Fehler.

### Firmware

Die Firmware steuert alle Lasten und liest alle Sensoren. Der Watchdog prüft nur, ob sie lebt, nicht, ob sie richtig regelt. Das ist bewusst akzeptiert ([03](../docs/konzept/03_firmware_und_betrieb.md), „Bewusst akzeptiertes Restrisiko“). Die Maßnahmen dieser Analyse verschieben aber einige Fehler von „niemand merkt es“ zu „die Firmware kann es prüfen“: Rückmeldungen (MA3, MA4), Zurücklesen (MA6) und Strommessung (MA10).

### Nässe an Kabeln nach außen

Kabel, die das Gehäuse verlassen oder in der Brücke über dem Wasser liegen: Umwälzpumpe (im Wasser), Füllstandssensoren und Temperaturfühler (im Wasser), Leckagesensor (Rucksackboden), Matrix, Lichtsensor, Encoder (Brücke). Die 12-V-Lasten haben je eine Sicherung (E48). Die 5-V- und 3,3-V-Abgänge hatten keine: Ein nasses Kabel hätte den ganzen 5-V-Kreis zusammenbrechen lassen, also auch ESP32, Watchdog und Alarm. **Lücke → MA5.**

**MA5, Abgänge absichern (E103):** Umwälzpumpe und Matrix bekommen je eine eigene Feinsicherung im selben Halter wie F1–F6, **flink** (F7 1 A F, F8 2,5 A F). Flink, weil der 5-V-Wandler einen Kurzschluss selbst auf wenige Ampere begrenzt: Bei so wenig Überstrom bräuchte eine träge Sicherung Sekunden bis Minuten. Möglich ist, dass das Gerät dabei einmal neu startet, danach läuft es ohne das betroffene Teil weiter (Test in [open_questions](../project/open_questions.md)). **Nicht belegt ist, ob F7 und F8 überhaupt auslösen** (S4-02 in [15_review_protokoll](../docs/archiv/15_review_protokoll.md)): Geht der 5-V-Wandler bei einem Kurzschluss in einen Hiccup-Betrieb mit wenig mittlerem Strom, bricht der 5-V-Kreis womöglich immer wieder ein, und im Gerät merkt es niemand, nur der Wächter. Test vor dem Einbau ins Becken, Plan B erst danach (E104). Die Sensoren bekommen je 47 Ω in ihrer Versorgung, das begrenzt einen Kurzschluss auf ca. 0,1 A. Die Widerstände sind so stark gewählt (0,6 W, an den 5-V-Füllstandssensoren 1 W), dass sie einen Kurzschluss auch über Tage aushalten. Der Encoder braucht nichts: Sein Kabel führt keine Versorgung, die Pull-ups sitzen auf der Hauptplatine.

### Wasser als Leiter (AA-15)

Über das Beckenwasser sind alle Teile im Wasser leitend verbunden: Temperaturfühler, Füllstandssensoren, Umwälzpumpe, Mistflow (Wassersensor und Schwingplatte), Heizer, später die EC-Sonde. Hat eines davon eine Verbindung zu GND, überbrückt es geschaltete Massen (z. B. die der Umwälzpumpe), und Gleichstrom durchs Wasser löst mit der Zeit Metall aus Hülsen und Kontakten. Darauf reagieren Garnelen empfindlich. Der Fehler ist still.

**Was schützt:** die Regel in den Netzen der [Verbindungstabelle](verbindungstabelle.md) und die Messung Teil für Teil vor dem Einbau ([open_questions](../project/open_questions.md), „Wasser als Leiter“). **Vorschlag AA-15, offen:** Bei ausgeschaltetem Nebler liegt `NEB_GND` auf ca. 12 V. Fließt Strom übers Wasser nach GND, läuft er durch U13. Eine Schwelle von wenigen mA für „Strom bei ausgeschalteter Last“ (E109) würde so einen Leckpfad am Mistflow erkennen, bei der Umwälzpumpe in der Wartung über U14.

### Wärme und Feuchte im Gehäuse (AA-16, AA-17)

- **Wärme:** Bis Prio 6 gibt es keinen Lüfter. CO2-Spule (ca. 5 W über die CO2-Zeit), Boost (ca. 3 W in Nebelsessions), U1, Q1, der Shunt von U13 und der ESP32 bringen tagsüber grob 8–12 W ins Gehäuse. Ein Teil davon kann über die Rückwand ins Becken gehen und rückt im Sommer die Obergrenze von 27 °C (E105) näher. Gehäuseluft und Feuchte über einen CO2-Tag mit Nebel messen, Deckel zu ([open_questions](../project/open_questions.md)). Über ca. 45 °C Lüftungsschlitze.
- **Feuchte auf der Hauptplatine (Vorschlag AA-17, offen):** Hochohmige Eingänge (Leck an GPB2, GPB3, die Eingänge des ATtiny) sind empfindlich für *Kriechströme* über einen Feuchtefilm. Ein Film nach GND verdeckt ein echtes Leck, einer nach 3,3 V meldet eines. Benachbarte Klemmen mit 12 V Unterschied am D4184 können mit der Zeit überbrückt werden. Vorschlag: Leck-Signal in der Firmware entprellen (z. B. 2–5 s stabil), nach dem Breadboard Schutzlack erwägen (E104).

---

## A · Versorgung und Absicherung

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FA01 | Netzteil | liefert nichts | wie Stromausfall | Wächter (Cloud) | Wasser puffert, Netzteil ohne Werkzeug tauschbar | akzeptiert |
| FA02 | Netzteil | Hiccup bei Kurzschluss (Peltier-Zweig, harter Kurzschluss hinter U13, womöglich auch die kleinen Zweige, siehe AA-01) | Gerät startet immer wieder neu. Nach N Versuchen bleibt der Hauptschalter gesperrt, dann stehen auch Nebler, ATO und Heizer, bis jemand am Gerät freigibt | Firmware (Vermerk „Freigabe läuft“, E48) | Hauptschalter beim Neustart aus, Sperre nach N Versuchen | ok. Ob F3–F6 vor dem Netzteil auslösen, ist nicht belegt (träge Sicherungen brauchen beim 4- bis 10-fachen Nennstrom ca. 10 ms bis 3 s): Vorschlag AA-01, offen, erst ein Test am Netzteil allein, dann F5/F6 flink oder bewusst akzeptieren |
| FA03 | Netzteil | Spannung zu hoch | Heizer heizt stärker (Leistung steigt mit dem Quadrat), Lüfter dreht schneller. Die Wandler vertragen es | niemand | eigener Thermostat des Heizers, Temperaturregelung | akzeptiert. Geprüft ([Verbindungstabelle](verbindungstabelle.md), A01): Das Netzteil schaltet zwischen 12,6 und 16,2 V ab, Q1 und die übrigen 12-V-Teile vertragen das |
| FA04 | X1, Stecker | Wackelkontakt | Neustarts | Firmware (Neustarts zählen, [03](../docs/konzept/03_firmware_und_betrieb.md)) | verriegelter Stecker (E81) | ok |
| FA05 | X2 und andere Schraubklemmen im 20-A-Pfad | lockere Schraube, Übergangswiderstand | Klemme wird heiß, im schlimmsten Fall schmilzt die Isolierung | niemand | Klemme für 24 A, Litze mit Aderendhülsen, beim Aufbau fest anziehen und nach einigen Tagen nachziehen | akzeptiert (Bauhinweis MA11) |
| FA06 | C1 Puffer-Elko | gealtert (weniger Kapazität) | Einschalten des Hauptschalters bringt das Netzteil kurz zum Abschalten | Firmware (wie FA02) | Sperre nach N Versuchen | ok |
| FA07 | C1 Puffer-Elko | Kurzschluss | Netzteil im Hiccup, Gerät tot | Wächter | – | akzeptiert (selten) |
| FA08 | F2–F6 | löst aus | ein Lastzweig fehlt | Firmware, je nach Zweig: Peltier (Lüfter-Tacho steht, kühlt nicht), Heizer („Heizung wirkt nicht“), Pumpen (ATO-Zeitüberschreitung), Nebler (U13 misst keinen Strom, E109), CO2 (die Rückmeldung zeigt „bestromt“, MA4, G48) | Rest läuft weiter. Bei F6 schaltet die CO2-Rückmeldung nachts den Hauptschalter ab, mit ihm Nebler und Heizer (E102, bewusst akzeptiert) | ok. Ob die Sicherung vor dem Netzteil auslöst: FA02 |
| FA09 | Sicherungen | falscher Wert eingesetzt (zu groß) | Brandschutz des Zweigs fehlt | niemand | Wert neben jeden Halter schreiben (MA11) | akzeptiert (Bauhinweis) |
| FA10 | U1 5-V-Buck | aus, reicht 12 V durch | siehe „Gemeinsame Ursachen“ | | | akzeptiert |
| FA11 | Leistungspfade als Draht | Lötstelle bricht | Zweig fällt aus oder Wackelkontakt | wie FA08 | | ok |
| FA12 | C2 (Elko 5-V-Kreis) | offen oder Kurzschluss | offen: mehr Störungen auf 5 V. Kurzschluss: 5-V-Kreis bricht zusammen wie FA10 | offen: Firmware (Neustarts, Bildfehler). Kurzschluss: Wächter | – | akzeptiert (selten) |

## B · Hauptschalter und Watchdog

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FB01 | Q1 Hauptschalter | durchlegiert | zunächst nichts, die zweite Schicht fehlt still | bisher niemand, mit MA3 die Firmware beim Start (nicht in jeder Wartung, MA9) | Schalter jeder Last | Lücke → MA3 |
| FB02 | Q1 | leitet nicht | Heizer, CO2, Nebler, Pumpen, Peltier aus | Firmware (Rückmeldung MA3, Diagnosen) | – | ok |
| FB03 | Q1 | Metallfahne berührt GND | Kurzschluss hinter Q1 bei jeder Freigabe | Firmware (FA02) | Sperre nach N Versuchen | ok. Q1 schaltet dabei jedes Mal in einen Kurzschluss ein. Ob das im sicheren Arbeitsbereich bleibt, ist nur abgeschätzt (AA-04): N der Schleife klein halten (2–3), Test in [open_questions](../project/open_questions.md) |
| FB04 | Q2 (ESP32-Seite) | durchlegiert | Der ESP32 kann den Hauptschalter **nicht mehr selbst** abschalten, z. B. bei einem I²C-Fehler (MA1) | bisher niemand, mit MA3 die Firmware | Watchdog | Lücke → MA3 |
| FB05 | Q3 (Watchdog-Seite) | durchlegiert | Watchdog kann nicht mehr abschalten | bisher niemand, mit MA3 die Firmware, aber nur bei einem Start, bei dem der Watchdog noch nicht freigibt (AA-05) | ESP32 | Lücke → MA3. Vorschlag AA-05, offen |
| FB06 | Q2, Q3 | offen | Hauptschalter geht nie an | Firmware (MA3) | – | ok |
| FB07 | R1 Pull-up am Gate | offen (z. B. kalte Lötstelle) | Nach dem Abschalten bleibt das Gate geladen, Q1 bleibt an | bisher niemand, mit MA3 Schritt 5 die Firmware | Schalter jeder Last | Lücke → MA3 |
| FB08 | C3 (Gate–Drain) | offen | kein sanftes Einschalten, wie FA06 | Firmware | Puffer-Elko C1 | ok |
| FB09 | C3 | Kurzschluss | Gate hängt am Drain: Q1 regelt sich auf eine Drain-Source-Spannung nahe der Schwelle ein, leitet halb und wird heiß (FB19). Über GPIO15 lässt er sich nicht mehr abschalten | bisher niemand: GPB6 zeigt „an“, der Selbsttest sieht nichts Falsches, und seit E110 läuft der Betrieb ohnehin weiter | Schalter jeder Last | Lücke, Vorschlag AA-03, offen. Folienkondensator, fällt eher offen aus. Vor dem zweiten Blick stand hier „ok mit MA3“ |
| FB10 | C4 (Gate–Source) | Kurzschluss | Q1 geht nie an | Firmware (MA3) | – | ok |
| FB11 | ATtiny | stromlos, fehlt, Regler U3 aus | Hauptschalter aus | Firmware (Rückmeldung GPB3, E75) | Pull-down R6, BOD (E74) | ok |
| FB12 | ATtiny | hängt mit Freigabe an | Watchdog-Schutz fehlt still | beim nächsten Start die Firmware (MA3, Schritt 2, nach einem Software-Neustart fehlt der Schritt, AA-05), dazwischen niemand | ESP32 schaltet selbst ab, solange er lebt | ok mit MA3 bei jedem Start, dazwischen akzeptiert (MA9) |
| FB13 | ATtiny | hängt mit Freigabe aus | Hauptschalter aus | Firmware (GPB3), zeigt Sperre | – | ok |
| FB14 | Lebenszeichen-Leitung (R12) | ab | Watchdog setzt immer wieder neu, dann Sperre | Firmware, Alarm | Sperre (E45) | ok |
| FB15 | Rückmeldung (R7) | ab | Gerät zeigt fälschlich Sperre | Mensch | – | akzeptiert (sicher) |
| FB16 | Q4 (Reset) | durchlegiert | ESP32 dauernd im Reset: Lasten aus, aber keine Anzeige, kein Alarm vom Gerät | Wächter | Hauptschalter aus | akzeptiert |
| FB17 | Q4 | offen | Watchdog kann den ESP32 nicht neu starten, schaltet aber ab | Wächter (Gerät hängt) | Hauptschalter aus | akzeptiert. Der Selbsttest (MA3) prüft nur `+12V_SW`, nicht den Reset über Q4 (vorher stand hier „prüfbar mit MA3“). Vorschlag AA-06, offen: im Bauteiltest einen Vermerk in den Flash schreiben, die Lebenszeichen länger als 30 s anhalten und nach dem Neustart nachsehen |
| FB18 | U3 (MCP1702) | reicht 5 V durch | ATtiny läuft an 5 V weiter, verträgt es | niemand | – | akzeptiert (harmlos) |
| FB19 | Q1 | **leitet halb** (*linearer Betrieb*: wirkt wie ein Widerstand). Ursachen: Freigabe flackert (z. B. verschlissener ATtiny-Sockel, E114), PWM auf GPIO15 durch einen Firmware-Fehler, Bestückungsfehler (BC547 verdreht, R2 falsch), C3 kurz (FB09), R1 offen | bei 2–5 A 5–14 W in Q1, ohne Kühlkörper in Sekunden bis Minuten über 150 °C | bisher niemand: GPB6 zeigt trotzdem „an“ | Schalter jeder Last | Lücke, mittel. Vorschlag AA-03, offen: Busspannung von U13 unter ca. 10,5 V bei eingeschaltetem Hauptschalter → GPIO15 aus, alle Lastschalter aus, Alarm „Hauptschalter defekt“. GPB3 flackert → GPIO15 aus. GPIO15 nur als einfacher Ausgang, nie PWM |
| FB20 | Rückmeldeteiler R63/R64, C16 (GPB6) | R63 offen oder C16 kurz | GPB6 liest immer Low, der Selbsttest meldet „Hauptschalter geht nicht an“ | Firmware (MA3), Alarm | – | ok, solange GPB6 nur Diagnose ist und keine Einschaltbedingung. Vorschlag AA-07, offen: widerspricht GPB6 der Busspannung von U13, Alarm „Rückmeldung defekt“, die Lasten laufen weiter |
| FB21 | Lebenszeichen (B10, PB2) | Störungen erzeugen Flanken, obwohl die CPU hängt: DMA der Matrix und PWM des Piezos (GPIO17, neben GPIO16) laufen weiter, Übersprechen auf dem Lochraster. Oder GPIO15/16 schwingen, weil die Firmware den RTC-Takt auf „externer Quarz“ stellt | Der Watchdog hält einen hängenden ESP32 für lebendig | niemand | – | Lücke, niedrig. Vorschlag AA-08, offen: ATtiny zählt nur Pulse mit plausibler Länge und plausiblem Abstand, RTC-Takt intern, GPIO16 nicht parallel zu Matrix- und Piezo-Leitungen führen |
| FB22 | C4 (Gate–Source) | offen | Beim Einstecken des laufenden Netzteils leitet Q1 einige Millisekunden, die Lasten zucken kurz | niemand | Schalter jeder Last | akzeptiert (harmlos) |

## C · ESP32 und MCP23017

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FC01 | ESP32 | Firmware hängt | Ausgänge bleiben stehen, die PWM-Hardware läuft weiter (eine Dosierpumpe mit Servo-Signal liefe weiter) | Watchdog: Freigabe nach ca. 3 s weg, Neustart nach ca. 30 s (E111, vorher „nach ca. 1 s“) | Hauptschalter aus, dann Neustart (E43, E45, E111) | ok |
| FC02 | ESP32 | stürzt beim Einschalten einer Last immer wieder ab | Schleife | Der Watchdog zählt nur, wenn ca. 3 s lang kein Lebenszeichen kommt. Ein Absturz mit sofortigem Neustart (*Panic*) ist schneller wieder da, dann zählt nur die Firmware selbst | Sperre nach N Eingriffen (E45) | Lücke, mittel. Vorschlag AA-09, offen: bei Panic anhalten statt neu starten, dann übernimmt der Watchdog (Freigabe nach 3 s weg, Neustart nach 30 s, Zählung nach E45). Vorher stand hier „ok“ |
| FC03 | ESP32 | startet sich selbst schnell neu (Software-Neustart, kürzer als die Wartezeit des Watchdogs) | Lasten gehen bei jedem Start kurz aus | Firmware (Neustarts zählen) | Pins nach dem Neustart hochohmig | ok ([03](../docs/konzept/03_firmware_und_betrieb.md), „Boot-Schleifen erkennen“) |
| FC04 | ESP32 | Pin klemmt auf High (z. B. Heizer GPIO21) | Heizer heizt dauernd | Firmware (Obergrenze, MA8) | Hauptschalter, Thermostat im Heizer | ok mit MA8 |
| FC05 | ESP32 | WLAN-Last bricht die Versorgung ein (*Brownout*) | Neustart | Ein schneller Neustart nach einem Brownout dauert womöglich keine 3 s, dann sieht ihn der Watchdog nicht (AA-09). Die Firmware erkennt ihn am Reset-Grund | eigener Regler des Watchdogs (E74) | Lücke, mittel. Vorschlag AA-09, offen: Brownouts früh beim Start zählen. Vorher stand hier „Watchdog zählt, ok“ |
| FC06 | MCP23017 | erster I²C-Bus hängt | siehe „Gemeinsame Ursachen“ | Firmware | MA1, MA2 | Lücke → MA1 (MA2 umgesetzt) |
| FC07 | MCP23017 | Ausgang klemmt (Treiber defekt) | Last am Expander lässt sich nicht abschalten (z. B. CO2) | bisher niemand, mit MA6 die Firmware | Hauptschalter | Lücke → MA6 |
| FC08 | MCP23017 | setzt sich unbemerkt zurück (Störung an EN) | Lasten am Expander aus, Umwälzpumpe an | Firmware (Konfiguration zurücklesen, MA6) | Pull-downs | ok mit MA6 |
| FC09 | MCP23017 | Software-Neustart des ESP32 | Ausgänge stehen noch auf dem alten Wert | – | Firmware setzt alles neu (Verbindungstabelle, „Folgen für die Firmware“) | ok |
| FC10 | INTA-Leitung | entfällt seit E108 | – | – | Die Firmware fragt den MCP23017 in jedem Durchlauf ab (MA6) | – |
| FC11 | Board-Nachbau (E118) | weicht vom Original ab: Lötbrücke zwischen USB und 5-V-Pin geschlossen, anderer 3,3-V-Regler (womöglich AMS1117), Antenne auf „extern“ ohne Antenne, womöglich ein 32-kHz-Quarz an GPIO15/16 (FB21) | je nach Abweichung: Netzteil speist in den PC, Regler wird heiß, WLAN schwach | Prüfpunkte beim Auspacken ([Verbindungstabelle](verbindungstabelle.md), Baugruppe C) | nicht verbauen, wenn Pins oder Lötbrücke nicht passen (E118) | ok mit Prüfpunkten. Temperatur des 3,3-V-Reglers nach 1 h WLAN im Gehäuse fühlen (AA-10, [open_questions](../project/open_questions.md)) |
| FC12 | zweiter I²C-Bus | hängt | RTC, Lichtsensor, EZO-EC, U13 und U14 unlesbar, die Lasten laufen weiter | Firmware, Alarm (E109) | MCP23017 unberührt (MA2) | ok (bemerkt). Vorschlag AA-11, offen (siehe „Gemeinsame Ursachen“) |
| FC13 | Sockel (ATtiny, MCP23017, 74HCT245) und Buchsenleisten (DevKitC, Module) | Wackelkontakt | je nach Pin: Neustarts, flackernde Freigabe (FB19), I²C-Fehler (MA1), Bildfehler | Firmware über die jeweilige Diagnose | Sockel mit gedrehten Kontakten für den ATtiny (E114, Bestellliste), stromlos umstecken | akzeptiert |

## D · Matrix

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FD01 | Matrix, Kabel, 74HCT245 | dunkel | keine lokale Anzeige | niemand (Gerät merkt es nicht) | Push und Piezo bleiben | akzeptiert ([04](../docs/konzept/04_bedienung_und_alarme.md)) |
| FD02 | Matrix | Zeile bleibt bei Absturz an | 64-fache Helligkeit auf einer Zeile | Watchdog: Freigabe nach ca. 3 s weg, Neustart erst nach ca. 30 s (E111, vorher „nach ca. 1 s“). Hängt der ESP32 mit OE aktiv auf Low, kann die Zeile also bis zu ca. 30 s leuchten. Die Watchdogs in ESP-IDF starten bei den meisten Hängern früher neu | Pull-up an OE (E90) | ok |
| FD03 | Stromkabel der Matrix | Kurzschluss (Kondensat in der Brücke) | bisher: ganzer 5-V-Kreis bricht zusammen, ESP32, Watchdog und Umwälzpumpe aus | bisher Wächter | mit MA5: F8 trennt nur die Matrix | Lücke → MA5 |
| FD04 | HUB75-Pin 8 ist GND | Pegelwandler treibt gegen Masse | – | – | Gemessen am 28.10.2026: Pin 8 ist GND. Die Leitung E und JP1 entfallen seit E108, Pin 8 liegt auch auf der Platine an GND (D15). Vorher: „JP1 erst nach Messung“ | ok |
| FD05 | Matrix ohne 3,3 V (3,3-V-Regler aus, oder DevKitC unter Strom gezogen) | R20 hält OE nicht mehr hoch, die Pegelwandler laufen an 5 V weiter | Eine Zeile leuchtet dauerhaft hell, bis ca. 2 A. Licht im Schlafzimmer, das Panel kann bei längerem Leuchten Schaden nehmen | Mensch. Im Gerät stumm (der Piezo hängt am ESP32) | Bedienhinweis: Gerät kurz vom Strom trennen, X5 abziehen, wieder einstecken, die Umwälzpumpe läuft weiter (E116). DevKitC nur stromlos stecken und ziehen (D14) | akzeptiert (E116) |
| FD06 | Flachbandkabel W2, Stecker X4 | ab oder Wackelkontakt | OE am Panel hängt offen, Zustand unbekannt, womöglich Licht | Mensch | – | akzeptiert (für die Tiere ungefährlich). Beim Display-Test stromlos abziehen, dann einschalten und schauen (AA-12, [open_questions](../project/open_questions.md)) |

## E · Bedienung

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FE01 | Encoder | prellt, meldet Drehungen ohne Bedienung | Fokus springt | Mensch | Ein Druck löst nur den beschrifteten, fokussierten Button aus (E61), riskante Funktionen nur in der Wartung (E51) | akzeptiert |
| FE02 | Encoder-Taster | klemmt gedrückt | ein einziger Druck wird erkannt (Flanke) | Mensch | | akzeptiert |
| FE03 | Encoder-Kabel | Kurzschluss | Leitung meldet gedrückt bzw. gedreht | Mensch | Kabel ohne Versorgung | akzeptiert |
| FE04 | Piezo | stumm | kein lokaler Alarm | niemand | Push, Matrix. Probealarm in der Web-App (E27) zeigt es | akzeptiert |
| FE05 | Piezo-Kabel | Kurzschluss | Piezo stumm wie FE04. R29 begrenzt den Strom auf ca. 50 mA, mit der 12-V-Option auf ca. 60 mA, der 5-V-Kreis bleibt unberührt | niemand | R29 in der Plus-Leitung ([Verbindungstabelle](verbindungstabelle.md), E06–E09) | akzeptiert (wie FE04) |

## F · Sensoren

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FF01 | DS18B20 (einer) | falscher Wert, 85 °C, −127 °C, Kabel ab | – | Firmware (Widerspruch, ungültige Werte, E70) | Heizen gesperrt | ok |
| FF02 | DS18B20 (beide) | rutschen zusammen aus dem Wasser | Fühler messen Luft (Raum kälter als Wasser), Heizer heizt bis zu seinem Thermostat (bis 28,5 °C) | niemand | getrennte Montage (E70), Thermostat im Heizer | akzeptiert ([03](../docs/konzept/03_firmware_und_betrieb.md)) |
| FF03 | DS18B20 | Kurzschluss im Kabel | Bus des Fühlers tot, mit MA5 nur dieser Fühler | Firmware (FF01) | eigener Pin pro Fühler (E70), 47 Ω in der Versorgung (MA5) | ok |
| FF04 | Kühlkörperfühler | fällt aus | Lüfterregelung blind | Firmware (ungültiger Wert) | Peltier aus | ok |
| FF05 | Füllstand 1 | meldet dauernd nass (Biofilm, Kabelbruch, IR-LED defekt) | kein Nachfüllen, Pegel sinkt | Firmware („X Tage kein Nachfüllen“, E32) | Mistflow schaltet bei Trockenlauf selbst ab | ok |
| FF06 | Füllstand 1 | meldet dauernd trocken (Elektronik defekt) | Pumpe läuft | Firmware (Überfüllsensor, Plausibilität, Zeitüberschreitung) | Laufzeitgrenze, Vorratsvolumen (E7) | ok |
| FF07 | Füllstand 2 | meldet dauernd trocken | Überfüllschutz fehlt still | niemand | Arbeitssensor, Laufzeitgrenze, Vorratsvolumen | akzeptiert (zweiter Fehler nötig) |
| FF08 | Füllstand | Kurzschluss im Kabel | bisher 5-V-Kreis zusammengebrochen, mit MA5 nur dieser Sensor (liest dann trocken oder nass) | Firmware (Plausibilität) | 47 Ω in der Versorgung (MA5) | ok mit MA5 |
| FF09 | Leckagesensor | meldet nass ohne Leck (Kondensat) | ATO und Dünger stehen. Der Nebler läuft seit E110 weiter, die Alarmseite bietet „Nebler stoppen“, falls das Wasser doch vom Nebel kommt | Firmware, Alarm | – | akzeptiert (E79, E110). Vorher standen hier auch die Nebler still |
| FF10 | Leckagesensor | ohne Versorgung, stumm | Leck wird nicht gemeldet | niemand | Schlitze im Rucksackboden, Bauteiltest mit nassem Finger | akzeptiert (E79) |
| FF11 | RTC | Knopfzelle leer, Quarz stand | nach einem Neustart falsche Uhrzeit, Tagesbeginn über die Fallback-Uhrzeit zur falschen Zeit, CO2 nachts möglich | bisher niemand | mit MA7: Merker für einen Oszillator-Stopp im DS3231 (seit E119, vorher DS3232, gleiche Funktion), Uhrzeit nur mit gültigem Merker oder Zeit aus dem Netz | Lücke → MA7 |
| FF12 | EZO-EC | falscher Wert | Wasserwechsel-Erinnerung falsch | Plausibilität | nicht sicherheitskritisch (E35) | akzeptiert |
| FF13 | Lichtsensor | falscher Wert, Kabel kurz | Matrix falsch gedimmt. Bei Kurzschluss der Datenleitungen hängt seit E108 nur der zweite I²C-Bus (FC12), nicht mehr der des MCP23017 | Firmware | MA2, 47 Ω in der Versorgung (MA5) | ok (FC12) |
| FF14 | Füllstand | nur die Versorgung fehlt (47 Ω offen, VCC-Ader ab) | Was der Ausgang dann tut, ist unklar. Liest Sensor 2 „trocken“, fehlt der Überfüllschutz still | niemand | Arbeitssensor, Laufzeitgrenze, Vorratsvolumen | offen, Test (AA-13): nur VCC abziehen und GPB0/GPB1 lesen ([open_questions](../project/open_questions.md)). Vorschlag: interne Pull-ups an GPB0/GPB1 eingeschaltet lassen |
| FF15 | Leckagesensor | erkennt einen Tropfen nicht: Der Ausgang kommt nass womöglich nicht über 2,64 V, die Schaltschwelle des MCP23017 (S4-09) | ein kleines Leck bleibt unbemerkt | niemand | Messkriterien in F12 (trocken unter 0,66 V, nass über 2,64 V an GPB2), Tropfen-Test ([open_questions](../project/open_questions.md)) | offen, Messung. Was bei Nichterfüllen geschieht, nach der Messung entscheiden (E104) |

## G · Lasten

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FG01 | M1 (CO2-Schalter) | durchlegiert | Ventil dauernd offen, auch nachts: **CO2-Überdosis** | bisher niemand (keine pH-Sonde, E33), mit MA4 die Firmware | konservatives Nadelventil (E7), mit MA4 Hauptschalter aus | Lücke → MA4 |
| FG02 | CO2-Ventil | klemmt mechanisch offen | wie FG01 | niemand (elektrisch sieht alles richtig aus) | Nadelventil | akzeptiert ([03](../docs/konzept/03_firmware_und_betrieb.md)) |
| FG03 | CO2-Ventil, Kabel | Kabel ab, Spule offen | kein CO2. Weil die Rückmeldung dann „bestromt“ zeigt, schaltet sie nachts den Hauptschalter ab, mit ihm Nebler und Heizer (G48) | mit MA4 die Firmware (CO2− liegt dann auf Low) | – | ok mit MA4, nächtliche Abschaltung bewusst akzeptiert (E102, E104) |
| FG04 | CO2-Ventil | Spule kurz | F6 löst aus, die Rückmeldung zeigt dann „bestromt“, nachts Hauptschalter aus (G48) | Firmware (MA4) | F6 | ok, nächtliche Abschaltung bewusst akzeptiert (E102). Ob F6 vor dem Netzteil auslöst: FA02 |
| FG05 | D4 Freilaufdiode | verpolt eingebaut | beim Öffnen Kurzschluss über D4, F6 löst aus | Firmware (MA4, wie FG04), Mensch (CO2 geht nie) | F6 | ok (Bauhinweis) |
| FG06 | M2 (Nebler-Schalter) | durchlegiert | Nebler läuft dauernd: Wärme ins Wasser (er nimmt bis zu 24 W auf und kühlt sich über das Beckenwasser, [12](../docs/konzept/12_bestand_dooa.md)), Nebel an der Elektronik, mehr Verdunstung | Firmware: U13 misst Strom, obwohl der Nebler aus sein soll (E109), Obergrenze (MA8: wiederkehrender Alarm). Mensch (Nebel läuft dauernd) | Hauptschalter, solange nicht gekühlt wird (MA8), Trockenlaufschutz des Mistflow. Läuft der Kühler, arbeitet er dagegen | ok mit MA8 und MA10 |
| FG07 | Boost U11, Nebler, Kabel | aus oder defekt, Kabel ab | kein Nebel. Seit E104 zählen die Pflanzen: Ohne Nebel gehen sie in einem halben bis ganzen Tag ein | Firmware: U13 misst keinen oder zu wenig Strom (E109), Alarm | – | ok mit MA10. Vorher „niemand, harmlos“ |
| FG08 | M3 (Umwälzpumpe) | durchlegiert | Pumpe lässt sich in der Wartung nicht abschalten, läuft beim Wasserwechsel womöglich trocken | Mensch (steht davor), Firmware (U14 misst in der Wartung Strom, E109) | – | akzeptiert |
| FG09 | Umwälzpumpe, M3, Kabel | Pumpe steht (Motor defekt, Kabel ab, M3 offen, F7 durch) | keine Umwälzung: weniger Sauerstoff, Filterbakterien leiden, Kaskade und Nebel stehen, Wärme vom Heizer verteilt sich schlecht | Firmware: U14 misst keinen oder zu wenig Strom (E109), Alarm | – | ok mit MA10. Vorher eine Lücke („niemand“, MA10 als Idee) |
| FG10 | Umwälzpumpe, Kabel | Kurzschluss im Kabel (im Wasser) | bisher 5-V-Kreis zusammengebrochen, mit MA5 nur die Pumpe aus | Firmware (U14, wie FG09) | F7 (MA5), ob sie auslöst: MA5 | ok mit MA5 und MA10 |
| FG11 | Dosierpumpe, Treiber | läuft von selbst (defekt) | läuft nur, solange ihr eigener Schalter an ist, also in ihrem Dosierfenster | ATO: Füllstand. Dünger: niemand, aber begrenzt | eigener Schalter pro Pumpe (E96, V67) | ok |
| FG12 | Q9 / Q11 (Pumpenschalter) | durchlegiert | Pumpe hat dauernd Strom, läuft aber nur mit Servo-Signal | niemand | Servo-Signal, Hauptschalter | akzeptiert (zweiter Fehler nötig) |
| FG13 | Dosierpumpe | Servo-Signal fällt aus oder bleibt High | Pumpe stoppt (vermutlich, am Teil prüfen) | – | Schalter aus nach Ablauf | ok, Prüfpunkt [open_questions](../project/open_questions.md) |
| FG14 | ATO-Pumpe | läuft länger als gedacht (Firmware-Fehler, Sensor) | Überfüllen | Überfüllsensor, Laufzeitgrenze | Vorratsvolumen (E7) | ok |
| FG15 | Schlauch | springt ab | Flüssigkeit im Rucksack | Leckagesensor (E79) | Pumpen stoppen, Schlitze im Boden | ok |
| FG16 | U12 (Pumpen-Buck) | reicht 12 V durch | Pumpentreiber vermutlich defekt, Pumpe evtl. zu schnell | ATO: Füllstand. Dünger: niemand | Schalter pro Pumpe, Servo-Signal | akzeptiert (selten) |
| FG17 | M4 (Heizer-Schalter) | durchlegiert | Heizer heizt dauernd | Firmware (Obergrenze, MA8: wiederkehrender Alarm) | Hauptschalter, solange nicht gekühlt wird (MA8), Thermostat im Heizer (bis 28,5 °C) | ok mit MA8 |
| FG18 | Heizer | ohne Wasser | überhitzt | Firmware (Wasserstand) | Heizen nur bei Wasserstand „OK“ ([19](../docs/konzept/19_heizung.md)) | ok |
| FG19 | Heizer, Kabel | Kurzschluss, nass | F3 löst aus | Firmware („Heizung wirkt nicht“) | F3 | ok |
| FG20 | M5 / H-Brücke (Peltier) | durchlegiert, Kühlen | Wasser kühlt dauernd ab, im Winter womöglich unter die Raumtemperatur | Firmware (Kühlkörper heiß, obwohl Peltier und Lüfter aus, MA12) | Hauptschalter | ok mit MA12 |
| FG21 | H-Brücke (Stufe 4) | klemmt auf Heizen | heizt ohne eigenen Thermostat | Firmware (Obergrenze MA8, es wird ja nicht gekühlt; Kühlkörper kalt, obwohl Peltier aus, MA12) | nur Hauptschalter | akzeptiert ([project_plan](../project/project_plan.md), Stufe 4) |
| FG22 | Lüfter | steht | Warmseite des Peltier überhitzt | Firmware (Tacho, Kühlkörperfühler) | Peltier aus | ok |
| FG23 | Q13 (Lüfter-PWM) | durchlegiert | PWM dauernd Low, Lüfter steht | Firmware (Tacho) | Peltier aus | ok |
| FG24 | F7 | ermüdet durch die Anlaufströme der Umwälzpumpe und löst irgendwann beim Einschalten aus (S4-11) | Pumpe steht bis zum Tausch | Firmware (U14, E109) | Prüfpunkt in G14: 50-mal schalten am Breadboard | ok (bemerkt) |
| FG25 | Nebler (Mistflow) oder Boost | Überlast zwischen ca. 3,2 und 5 A, oder der Ausgang des Boost bricht unter 12 V ein (dann fließt der Strom an seiner 5-A-Grenze vorbei) | F4 löst lange oder gar nicht aus, der Shunt von U13 (0,1 Ω, 2 W) wird heiß | Firmware: U13 über ca. 3 A länger als ca. 5 s, oder ein Wert am Anschlag des Messbereichs (E115) | Nebler aus (GPA1 Low), Alarm, wieder ein nur über die Alarmseite (MA13) | ok mit MA13 |
| FG26 | Nebler-Zweig hinter U13 | harter Kurzschluss | Netzteil im Hiccup, das Gerät startet neu, Q1 bleibt aus | Firmware (FA02) | Sperre nach N Versuchen (E48). Der Shunt sieht nur kurze Stromstöße und wirkt notfalls wie eine zweite Sicherung | akzeptiert (E115) |
| FG27 | U13, U14 (INA219) | Modul antwortet nicht | Last läuft weiter, nur die Messung fehlt | Firmware, Alarm (E109) | – | ok |
| FG28 | U13, U14 | Shunt unterbrochen | Last steht | Firmware (kein Strom, Spannung fehlt), Alarm | – | ok |
| FG29 | U13, U14 | zeigt falsche Werte | Fehlalarm oder übersehener Stillstand | Firmware: Wert ändert sich beim Ein- und Ausschalten nicht, Strom bei ausgeschalteter Last. Bauteiltest | – | ok |
| FG30 | U13, U14 | hält den zweiten I²C-Bus fest | RTC, Lichtsensor, EZO-EC und beide Messungen unlesbar | Firmware, Alarm (FC12) | MCP23017 und Lasten unberührt (E108) | ok |
| FG31 | U13, U14 | Kurzschluss auf dem Modul (Feuchte) | F4 bzw. F7 löst aus, die Last steht | Firmware (keine Antwort oder kein Strom), Alarm | F4, F7 | ok |
| FG32 | U13, U14, Stiftleiste | Lötbrücke oder versetzter Stecker zwischen VIN+/VIN− und SDA (liegen im Raster 2,54 mm nebeneinander) | 12 V (U13) bzw. 5 V (U14) auf dem zweiten I²C-Bus: ESP32, RTC, Lichtsensor und U14 können sterben | – | Vor dem ersten Einschalten den Durchgang VIN+/VIN− gegen SDA, SCL und VCC messen, der Laststrom läuft über die Schraubklemme (E123, MA15) | akzeptiert mit Bauhinweis (E123) |
| FG33 | D4184 (M1–M5), Leistungsmasse | VIN− des Moduls oder der Strang A18 lose | Mit einadriger Steuerleitung (E122) bleibt die Last einfach aus. Mit einer zweiten Ader zur Signalmasse flösse der ganze Laststrom (Nebler 2,2 A, später Peltier 6,5 A) über die dünne Steuerader: Die Last liefe weiter, die Ader würde heiß | Firmware: U13 (Nebler), CO2-Rückmeldung (MA4), Diagnose der Last (Heizer, Peltier) | Steuerleitung nur TRIG, die GND-Klemme des Steuereingangs nicht an der Signalmasse (MA14) | ok mit MA14. Messen in [open_questions](../project/open_questions.md) |
| FG34 | Rückmeldeteiler R65/R66, C17 (GPA6) | R65 offen oder C17 kurz | GPA6 liest immer Low, also „bestromt“ | Firmware (MA4): Die Prüfung läuft in beide Richtungen, Alarm | – | ok. Nachts schaltet der Fehler den Hauptschalter ab (wie G48, bewusst akzeptiert) |
| FG35 | C14 (Elko Pumpen) | offen oder Kurzschluss | offen: Spannungseinbruch beim Anlauf, Pumpe stockt. Kurzschluss: U12 liefert nichts, Pumpen stehen | ATO: Zeitüberschreitung. Dünger: niemand | – | akzeptiert |
| FG36 | D4 Freilaufdiode | offen | Spannungsspitze beim Schließen des Ventils, M1 kann mit der Zeit durchlegieren (FG01) | Firmware (MA4), sobald M1 defekt ist | – | ok mit MA4 |
| FG37 | Q8, R40, R42 (Abschaltung der Umwälzpumpe) | Q8 durchlegiert, R40 offen oder R42 offen | Q8 durchlegiert oder R42 offen (Basis schwebt): Pumpe aus. R40 offen: TRIG ohne Pull-up, Pumpe vermutlich aus. Q8 offen: Pumpe lässt sich in der Wartung nicht abschalten (wie FG08) | Firmware (U14, E109) | – | ok (bemerkt) |
| FG38 | X15, X16 (Hohlstecker CO2 und Nebler) | vertauscht gesteckt (gleicher Stecker 5,5 × 2,1 mm) | Das CO2-Ventil bekäme in Nebelsessions 24 V und würde heiß, der Mistflow bekäme in der CO2-Zeit 12 V. CO2 strömt zur falschen Zeit | Mensch (CO2 blubbert beim Nebeln, kein Nebel) | Beschriftung von Kabeln und Buchsen (E80) | akzeptiert (Bauhinweis) |

---

## Maßnahmen

| | Maßnahme | Art | Wo |
|---|---|---|---|
| **MA1** | Ablauf bei I²C-Fehlern: Hauptschalter aus, ATO und Dünger sperren, Bus freimachen, notfalls Reset über den Watchdog. Bleibt der Bus tot: Hauptschalter aus und Alarm, kein Notbetrieb | Firmware | Verbindungstabelle, „Folgen für die Firmware“ |
| **MA2** | Zweiter I²C-Bus für RTC, Lichtsensor, EZO-EC und die Strommesser, fest auf GPIO4/5. Am ersten Bus nur der MCP23017 | Hardware, umgesetzt (geplant war: sobald nach dem Matrix-Test zwei Pins frei sind) | E100, E108 |
| **MA3** | Rückmeldung des Hauptschalters (Teiler auf GPB6) und Selbsttest in fünf Schritten bei jedem Start, von Hand im Bauteiltest. Schlägt ein Schritt fehl: Alarm, der Betrieb läuft weiter (E110). Nach einem Software-Neustart unvollständig (Vorschlag AA-05, offen) | Hardware + Firmware | E101, E110, Verbindungstabelle B20 |
| **MA4** | Rückmeldung des CO2-Schalters (Teiler von `CO2−` auf GPA6): Bei eingeschaltetem Hauptschalter muss GPA6 High sein, solange das Ventil zu sein soll, und Low, solange es auf ist. **Die Prüfung läuft immer**, auch bei ausgeschalteter CO2-Funktion und in der Wartung, das Ventilkabel bleibt beim Flaschenwechsel stecken (E102). Passt es nicht: Alarm, CO2 bleibt aus, bis der Nutzer freigibt. Zeigt sie „bestromt“, obwohl das Ventil zu sein soll: Hauptschalter aus, in der Zeit, in der CO2 ohnehin laufen soll, erst zu deren Ende (E110). Vorher galt die Prüfung nur bei eingeschalteter CO2-Funktion, sonst gab es nur einen Hinweis | Hardware + Firmware | E102, E110, Verbindungstabelle G48 |
| **MA5** | Eigene flinke Sicherungen für Umwälzpumpe (F7) und Matrix (F8), 47 Ω in der Versorgung jedes Sensors mit Kabel nach außen | Hardware | E103 |
| **MA6** | Ausgänge des MCP23017 zurücklesen (Pinzustand gegen Sollwert) und seine Konfiguration prüfen, bei jedem Durchlauf. Abweichung: Hauptschalter aus, Alarm | Firmware | Verbindungstabelle, „Folgen für die Firmware“ |
| **MA7** | Uhrzeit gilt nur mit gültigem Merker im DS3231 (Oszillator lief durch, seit E119, vorher DS3232) oder mit Zeit aus dem Netz. Ohne gültige Uhrzeit startet der Tag nur auf ein echtes Signal, nie über die Fallback-Uhrzeit | Firmware | Verbindungstabelle, „Folgen für die Firmware“ |
| **MA8** | Obergrenze: Wasser über 27 °C → Heizer und CO2 gesperrt, Alarm. Hauptschalter aus, **außer es wird gerade gekühlt**. Kühlt das Wasser mit ausgeschaltetem Hauptschalter in einer Stunde nicht ab, liegt es am Zimmer: Hauptschalter wieder an, bis das Wasser unter 26 °C war, damit Nachfüllen und Nebler weiterlaufen. **Der Nebler wird nie gesperrt.** Deckt einen durchlegierten Heizer- oder Nebler-Schalter ab (wiederkehrender Alarm), ohne Fehlalarm, wenn das Wasser im Sommer mit dem Zimmer wärmer wird (E105) | Firmware | [03](../docs/konzept/03_firmware_und_betrieb.md), Verriegelungen |
| **MA9** | Watchdog nur beim Start prüfen (MA3), von Hand im Bauteiltest. Ein Ausfall zwischen zwei Starts ist akzeptiert | entschieden | E101 |
| **MA10** | Stillstand von Nebler und Umwälzpumpe erkennen: Strommesser U13 (Nebler, hinter F4) und U14 (Umwälzpumpe, hinter F7) am zweiten I²C-Bus. Die Firmware lernt den üblichen Strom und meldet zu wenig, zu viel und Strom bei ausgeschalteter Last | Hardware + Firmware, umgesetzt (vorher eine Idee nur für die Umwälzpumpe) | E109, Verbindungstabelle G07, G14 |
| **MA11** | Bauhinweise: Litze in Schraubklemmen mit Aderendhülsen, Klemmen im 20-A-Pfad nach einigen Tagen nachziehen, Sicherungswert neben jeden Halter schreiben, Polung der Elkos und der Freilaufdiode prüfen | Aufbau | Verbindungstabelle, Baugruppe A |
| **MA12** | Klemmendes Peltier: Ist es aus, steht nach dem Nachlauf auch der Lüfter. Wird der Kühlkörper trotzdem heiß (über ca. 50 °C), läuft es ungewollt: Hauptschalter aus, Alarm. Im Heizbetrieb (Stufe 4) entsprechend, wenn er deutlich kälter als der Raum wird (E106) | Firmware, ab Stufe 3 | [03](../docs/konzept/03_firmware_und_betrieb.md), Verriegelungen |
| **MA13** | Überstrom am Nebler: Misst U13 länger als ca. 5 s mehr als ca. 3 A oder einen Wert am Anschlag des Messbereichs, Nebler aus und Alarm, wieder ein nur über die Alarmseite | Firmware | E115, Verbindungstabelle „Folgen für die Firmware“ |
| **MA14** | Steuerleitung der D4184 einadrig (nur TRIG), die GND-Klemme des Steuereingangs nicht mit der Signalmasse verbinden | Aufbau | E122, Verbindungstabelle Baugruppe G |
| **MA15** | INA219-Module: ganze Stiftleiste einlöten, auf Lötbrücken achten, vor dem ersten Einschalten den Durchgang VIN+/VIN− gegen SDA, SCL und VCC messen | Aufbau | E123 |
| **MA16** | Matrix ohne 3,3 V: Bedienhinweis (Gerät kurz trennen, X5 abziehen, wieder einstecken, die Umwälzpumpe läuft weiter), DevKitC nur stromlos stecken | akzeptiert, Bedienhinweis | E116, Verbindungstabelle D14 |

Nach den Maßnahmen bleibt bei keiner gefährlichen Folge „niemand“ stehen, außer bei den bewusst akzeptierten Fällen: beide Temperaturfühler gleichzeitig aus dem Wasser (FF02), CO2-Ventil mechanisch offen (FG02), Watchdog fällt zwischen zwei Starts aus (FB12), 5-V-Wandler reicht 12 V durch (FA10). Die Umwälzpumpe (FG09) ist seit E109 überwacht.

**Noch offen, mit Vorschlag aus dem zweiten Blick** (keiner davon „hoch“, [15_review_protokoll](../docs/archiv/15_review_protokoll.md)): Q1 leitet halb (FB09, FB19, AA-03), schnelle Absturz- und Brownout-Schleifen (FC02, FC05, AA-09), Lebenszeichen durch Störungen (FB21, AA-08), Füllstand ohne Versorgung (FF14, AA-13), Leckagesensor erkennt einen Tropfen nicht (FF15, S4-09), Wasser als Leiter (AA-15), kleine Sicherungen und Hiccup (FA02, AA-01).

## Wie es weitergeht

Schritt 3 (Checkliste nach Fehlerklassen) und Schritt 4 (zweiter Blick von außen) sind erledigt, der zweite Blick auf diese Datei am 31.10.2026 ebenfalls ([15_review_protokoll](../docs/archiv/15_review_protokoll.md)). Die offenen Vorschläge werden vor dem ersten Code entschieden ([open_questions](../project/open_questions.md), „Review“), danach diese Datei nachziehen. Kommt ein Teil dazu oder wird eines ersetzt: „Wann Schritte wiederholt werden“ in [review](../project/review.md).
