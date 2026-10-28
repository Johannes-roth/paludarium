# Ausfallanalyse

*Stand: 28. Oktober 2026. Regel E104 ergänzt: Pflanzen zählen wie die Tiere, Nebler-Ausfälle werden in Schritt 3 neu bewertet ([15](../docs/konzept/15_review.md)). Davor: Neu angelegt: Schritt 2 des Technik-Reviews ([15](../docs/konzept/15_review.md)). Grundlage ist die [Verbindungstabelle](verbindungstabelle.md), Kennzeichen wie Q1 oder R20 beziehen sich auf sie. Maßnahmen daraus: E100–E105 ([07](../docs/konzept/07_entscheidungen.md)). Am selben Tag nach dem Review vereinfacht (E104): kein Notbetrieb, Selbsttest nur beim Start, feste Obergrenze statt Diagnose, flinke Sicherungen. Danach präzisiert: Obergrenze schaltet nicht ab, solange gekühlt wird, und sperrt den Nebler nie (E105), klemmendes Peltier über den Kühlkörperfühler (E106).*

Hier wird jedes Bauteil durchgegangen: Wie kann es ausfallen, was passiert dann im Becken, wer merkt es, und was schützt? Das ist eine vereinfachte **FMEA** (Fehlermöglichkeits- und Einflussanalyse, ein Standardverfahren der Technik). Ausfallarten, die für jedes Teil geprüft werden: bleibt aus · bleibt an · liefert falsche Werte · hängt · Versorgung fehlt · Kabel ab oder Wackelkontakt · Kurzschluss. Aufgeführt sind die Ausfälle, die eine Folge haben.

**Die Regel aus [15](../docs/konzept/15_review.md):** Steht bei einer gefährlichen Folge unter „Wer merkt es?“ **niemand**, ist eine Lücke gefunden.

**Regel für Maßnahmen (E104):** Neue Hardware nur, wenn ohne sie ein Fehler die Tiere oder die Pflanzen gefährden kann (Pflanzen ohne Nebel gehen schnell ein), den niemand bemerkt, und wenn wenige einfache Teile reichen. Sonst eine einfache Regel in der Firmware oder ein bewusst akzeptiertes Restrisiko. Jedes zusätzliche Teil und jede zusätzliche Firmware-Logik ist selbst eine Fehlerquelle.

**Bewertung:** **ok** = erkannt und geschützt · **akzeptiert** = harmlos oder bewusst in Kauf genommen ([03](../docs/konzept/03_firmware_und_betrieb.md), „Bewusst akzeptiertes Restrisiko“) · **Lücke → MA…** = Maßnahme unten. Kennzeichen wie M1–M6 sind dagegen Bauteile (die D4184-Module der Verbindungstabelle).

Die Szenarien für das ganze System (Stromausfall, WLAN weg, Wasserwechsel) stehen in [03](../docs/konzept/03_firmware_und_betrieb.md), „Ausfallszenarien“. Diese Datei geht eine Ebene tiefer, Bauteil für Bauteil.

---

## Ergebnis auf einen Blick

Gefundene Lücken, bei denen ohne Maßnahme niemand einen gefährlichen Fehler bemerkt hätte:

| Lücke | Warum gefährlich | Maßnahme |
|---|---|---|
| **I²C-Bus hängt** (Hinweis des Nutzers vom 28.10.2026) | Die Ausgänge des MCP23017 frieren ein: ein offenes CO2-Ventil bleibt offen. Füllstand und Leck sind unlesbar. Abgefangen wird das nur, wenn die Firmware es richtig macht | MA1 Ablauf für die Firmware, MA2 zweiter I²C-Bus (E100) |
| **Hauptschalter durchlegiert** (Q1, Q2, Q3 oder R1) | Der Fehler ist still. Danach hat jede Last nur noch einen Schalter, ohne dass es jemand weiß. Der zweite Fehler wäre dann nicht mehr abgesichert | MA3 Rückmeldung und Selbsttest (E101) |
| **CO2-Schalter durchlegiert** (M1) | Das Ventil ist dauernd offen, auch nachts. Ohne pH-Sonde merkt es das Gerät nicht, es bleibt nur das Nadelventil | MA4 Rückmeldung des CO2-Schalters (E102) |
| **Ausgang des MCP23017 klemmt** | Wie ein durchlegierter Schalter, aber für jede Last am Expander | MA6 Ausgänge zurücklesen (Firmware) |
| **Nasses Kabel an einem 5-V-Abgang** (Umwälzpumpe, Matrix, Sensoren) | Ein Kurzschluss im Kabel bringt den ganzen 5-V-Kreis zum Erliegen, also auch ESP32 und Alarm. Die 12-V-Zweige haben eigene Sicherungen, die 5-V-Abgänge nicht | MA5 eigene Sicherungen und Widerstände (E103) |
| **Uhrzeit falsch** (Knopfzelle leer, Quarz steht) | Der Tag startet über die Fallback-Uhrzeit zur falschen Zeit, CO2 kann nachts laufen | MA7 kein Tagesbeginn über ungültige Uhrzeit (Firmware) |
| **Watchdog hängt mit Freigabe an** (ATtiny) | Wie Hauptschalter durchlegiert: still, bis der ESP32 einmal hängt | MA3 (Selbsttest bei jedem Start), dazwischen akzeptiert (MA9) |
| **Heizer- oder Nebler-Schalter durchlegiert** | Das Wasser wird wärmer, bis der Thermostat im Heizer greift (im ungünstigsten Fall 28,5 °C) bzw. dauernd | MA8 Obergrenze (E105) |
| **Peltier-Schalter durchlegiert** (ab Stufe 3) | Das Wasser kühlt dauernd ab, im Winter womöglich unter die Raumtemperatur | MA12 Kühlkörperfühler (E106) |

Weniger gefährliche Lücken, die offen bleiben: Die Umwälzpumpe kann stehen, ohne dass es jemand merkt (MA10, Idee für später). Ein Leckagesensor ohne Versorgung bleibt stumm (Bauteiltest, E79).

---

## Gemeinsame Ursachen

Fehler, die mehrere Schutzschichten auf einmal treffen ([15](../docs/konzept/15_review.md), „Unabhängigkeit der Schutzschichten“).

### I²C-Bus

**Was dran hängt:** Am MCP23017 hängen die Gates von CO2-Ventil, Nebler und Peltier, die Abschaltung der Umwälzpumpe, beide Füllstandssensoren, der Leckagesensor und die Watchdog-Leitungen. Am selben Bus hängen RTC, EZO-EC und der Lichtsensor, dieser an einem ca. 40 cm langen Kabel in der Brücke über dem Wasser.

**Wie er hängen kann:** Ein Baustein hält die Datenleitung fest (typisch nach einem Neustart des ESP32 mitten in einer Übertragung), ein Kurzschluss im Kabel zum Lichtsensor (Kondensat in der Brücke), ein defekter Baustein.

**Was dann passiert:**
- Die Ausgänge des MCP23017 bleiben auf dem letzten Wert. Ein offenes CO2-Ventil bleibt offen, ein laufender Nebler läuft weiter.
- Das Gerät ist blind für Füllstand und Leck. Die ATO-Pumpe wird direkt vom ESP32 gesteuert und könnte trotzdem laufen.
- Der ESP32 kann den MCP23017 nicht direkt zurücksetzen: dessen Reset hängt an EN, und EN zieht nur der Watchdog.
- Der Watchdog merkt nichts, solange der ESP32 Lebenszeichen schickt.

**Wer merkt es:** nur die Firmware. **Lücke → MA1, MA2.**

**MA1, Ablauf für die Firmware** (steht jetzt in der Verbindungstabelle, „Folgen für die Firmware“):
1. **Bei einem I²C-Fehler am MCP23017** (Zeitüberschreitung, keine Antwort, ungültige Daten), der sich bei einer sofortigen Wiederholung bestätigt: Hauptschalter aus (GPIO15 hängt direkt am ESP32). Damit sind CO2, Nebler und Peltier stromlos, egal was der Expander ausgibt, und mit ihnen Heizer und Dosierpumpen. ATO und Dünger sperren. Alarm.
2. **Bus freimachen:** neun Takte auf SCL, dann neu initialisieren. Antwortet der MCP23017 wieder: Ausgänge neu setzen, zurücklesen (MA6), Hauptschalter nach den üblichen Prüfungen wieder freigeben. Fällt der Bus öfter als dreimal in einer Stunde aus, weiter mit Schritt 3.
3. **Gelingt das nicht, den MCP23017 über den Watchdog zurücksetzen:** Die Firmware vermerkt den Grund im Flash und schickt absichtlich keine Lebenszeichen mehr. Der Watchdog zieht EN, ESP32 und MCP23017 starten neu. Das zählt als Eingriff, wiederholt es sich, sperrt der Watchdog (E45).
4. **Ist der Bus nach dem Neustart immer noch tot:** Der Hauptschalter bleibt aus, der Alarm bleibt, bis jemand nachsieht. Nach dem Reset sind alle Pins des MCP23017 hochohmig: CO2, Nebler und Peltier sind über ihre Pull-downs aus, die Umwälzpumpe läuft (E95). Auch der Heizer bleibt aus, das Wasser kühlt langsam auf Raumtemperatur ab (im Winter ca. 18 °C, das übersteht der Besatz einige Tage). **Kein Notbetrieb** (E104): Ohne lesbaren Füllstand dürfte der Heizer nicht laufen (Heizen nur bei Wasserstand „OK“), und ein defekter MCP23017 könnte einen Ausgang festhalten, der mit dem Hauptschalter wieder Strom bekäme.
5. **Lebenszeichen** nur aus einem Durchlauf, der seine Pflichtlesungen geschafft hat. Im Zustand aus Schritt 4 gehört der MCP23017 nicht mehr dazu, sonst würde der Watchdog immer wieder neu starten. Damit führt auch eine Firmware, die den Fehler übersieht, über den Watchdog zum Reset des Expanders.

**MA2, zweiter I²C-Bus (E100):** Werden nach dem Matrix-Test zwei Pins frei, bekommt der MCP23017 einen Bus für sich allein. RTC, EZO-EC und Lichtsensor (mit dem langen Kabel) kommen an einen zweiten Bus. Der ESP32-S3 hat zwei I²C-Steuerungen. Ein Kurzschluss im Kabel zum Lichtsensor betrifft dann die Sicherheitssignale nicht mehr.

### Versorgung

| Ursache | Was ausfällt | Folge | Bewertung |
|---|---|---|---|
| Netzteil aus | alles | Keine Regelung, Umwälzpumpe steht. Das Wasser puffert die Temperatur über Stunden. Der Wächter in der Cloud bemerkt das verstummte Gerät | akzeptiert ([03](../docs/konzept/03_firmware_und_betrieb.md)) |
| 5-V-Buck U1 aus oder F1 durch | ESP32, Watchdog, Matrix, Sensoren, Umwälzpumpe | Hauptschalter aus (kein Signal von ESP32 und Watchdog), alle Lasten aus. Umwälzpumpe steht. Wächter | akzeptiert |
| 5-V-Buck U1 reicht 12 V durch | alles am 5-V-Kreis bekommt 12 V | ESP32-Board, Pegelwandler, Matrix, Füllstandssensoren und Umwälzpumpe werden vermutlich zerstört. Der Watchdog überlebt (Regler bis 13,2 V, V54), ohne Lebenszeichen bleibt der Hauptschalter aus. Selten | akzeptiert (E104, eine Schutzdiode würde kaum helfen) |
| 3,3-V-Regler des DevKitC aus | ESP32, MCP23017, alle 3,3-V-Sensoren | Hauptschalter aus, MCP-Ausgänge hochohmig. **Die Umwälzpumpe läuft weiter** (Pull-up auf 5 V, E95). Watchdog zählt Eingriffe und sperrt. Wächter | ok |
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

Voraussetzung: Der Watchdog gibt erst frei, wenn er Lebenszeichen bekommt (Programm des ATtiny, [08](../docs/konzept/08_offene_fragen_und_ideen.md)). Schritt 5 dauert, weil sich die Kondensatoren hinter Q1 erst über den Spannungsteiler entladen. Schlägt ein Schritt fehl: Alarm, die betroffenen Lasten bleiben gesperrt.

**Nur beim Start (E101, E104).** Im laufenden Betrieb gibt der Watchdog frei, und abschalten lässt er sich nur, indem der ESP32 keine Lebenszeichen mehr schickt. Dann startet er ihn aber neu. Ein Test in jeder Wartung bräuchte also jedes Mal einen Neustart. Stattdessen lässt sich der Test von Hand im Bauteiltest auslösen (Neustart, dann die fünf Schritte). Ein Schalter, der zwischen zwei Starts ausfällt, bleibt bis zum nächsten Start unbemerkt. Das ist akzeptiert: Gefährlich wird erst ein zweiter Fehler.

### Firmware

Die Firmware steuert alle Lasten und liest alle Sensoren. Der Watchdog prüft nur, ob sie lebt, nicht, ob sie richtig regelt. Das ist bewusst akzeptiert ([03](../docs/konzept/03_firmware_und_betrieb.md), „Bewusst akzeptiertes Restrisiko“). Die Maßnahmen dieser Analyse verschieben aber einige Fehler von „niemand merkt es“ zu „die Firmware kann es prüfen“: Rückmeldungen (MA3, MA4) und Zurücklesen (MA6).

### Nässe an Kabeln nach außen

Kabel, die das Gehäuse verlassen oder in der Brücke über dem Wasser liegen: Umwälzpumpe (im Wasser), Füllstandssensoren und Temperaturfühler (im Wasser), Leckagesensor (Rucksackboden), Matrix, Lichtsensor, Encoder (Brücke). Die 12-V-Lasten haben je eine Sicherung (E48). Die 5-V- und 3,3-V-Abgänge hatten keine: Ein nasses Kabel hätte den ganzen 5-V-Kreis zusammenbrechen lassen, also auch ESP32, Watchdog und Alarm. **Lücke → MA5.**

**MA5, Abgänge absichern (E103):** Umwälzpumpe und Matrix bekommen je eine eigene Feinsicherung im selben Halter wie F1–F6, **flink** (F7 1 A F, F8 2,5 A F). Flink, weil der 5-V-Wandler einen Kurzschluss selbst auf wenige Ampere begrenzt: Bei so wenig Überstrom bräuchte eine träge Sicherung Sekunden bis Minuten. Möglich ist, dass das Gerät dabei einmal neu startet, danach läuft es ohne das betroffene Teil weiter (Test in [08](../docs/konzept/08_offene_fragen_und_ideen.md)). Die Sensoren bekommen je 47 Ω in ihrer Versorgung, das begrenzt einen Kurzschluss auf ca. 0,1 A. Die Widerstände sind so stark gewählt (0,6 W, an den 5-V-Füllstandssensoren 1 W), dass sie einen Kurzschluss auch über Tage aushalten. Der Encoder braucht nichts: Sein Kabel führt keine Versorgung, die Pull-ups sitzen auf der Hauptplatine.

---

## A · Versorgung und Absicherung

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FA01 | Netzteil | liefert nichts | wie Stromausfall | Wächter (Cloud) | Wasser puffert, Netzteil ohne Werkzeug tauschbar | akzeptiert |
| FA02 | Netzteil | Hiccup bei Kurzschluss (vor allem Peltier-Zweig) | Gerät startet immer wieder neu | Firmware (Vermerk „Freigabe läuft“, E48) | Hauptschalter beim Neustart aus, Sperre nach N Versuchen | ok |
| FA03 | Netzteil | Spannung zu hoch | Heizer heizt stärker (Leistung steigt mit dem Quadrat), Lüfter dreht schneller. Die Wandler vertragen es | niemand | eigener Thermostat des Heizers, Temperaturregelung | akzeptiert. Überspannungsschutz des Netzteils im Datenblatt nachlesen ([08](../docs/konzept/08_offene_fragen_und_ideen.md)) |
| FA04 | X1, Stecker | Wackelkontakt | Neustarts | Firmware (Neustarts zählen, [03](../docs/konzept/03_firmware_und_betrieb.md)) | verriegelter Stecker (E81) | ok |
| FA05 | X2 und andere Schraubklemmen im 20-A-Pfad | lockere Schraube, Übergangswiderstand | Klemme wird heiß, im schlimmsten Fall schmilzt die Isolierung | niemand | Klemme für 24 A, Litze mit Aderendhülsen, beim Aufbau fest anziehen und nach einigen Tagen nachziehen | akzeptiert (Bauhinweis MA11) |
| FA06 | C1 Puffer-Elko | gealtert (weniger Kapazität) | Einschalten des Hauptschalters bringt das Netzteil kurz zum Abschalten | Firmware (wie FA02) | Sperre nach N Versuchen | ok |
| FA07 | C1 Puffer-Elko | Kurzschluss | Netzteil im Hiccup, Gerät tot | Wächter | – | akzeptiert (selten) |
| FA08 | F2–F6 | löst aus | ein Lastzweig fehlt | Firmware, je nach Zweig: Peltier (Lüfter-Tacho steht, kühlt nicht), Heizer („Heizung wirkt nicht“), Pumpen (ATO-Zeitüberschreitung). Nebler und CO2: niemand | Rest läuft weiter | ok (Nebler, CO2: harmlos) |
| FA09 | Sicherungen | falscher Wert eingesetzt (zu groß) | Brandschutz des Zweigs fehlt | niemand | Wert neben jeden Halter schreiben (MA11) | akzeptiert (Bauhinweis) |
| FA10 | U1 5-V-Buck | aus, reicht 12 V durch | siehe „Gemeinsame Ursachen“ | | | akzeptiert |
| FA11 | Leistungspfade als Draht | Lötstelle bricht | Zweig fällt aus oder Wackelkontakt | wie FA08 | | ok |

## B · Hauptschalter und Watchdog

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FB01 | Q1 Hauptschalter | durchlegiert | zunächst nichts, die zweite Schicht fehlt still | bisher niemand, mit MA3 die Firmware beim Start und in jeder Wartung | Schalter jeder Last | Lücke → MA3 |
| FB02 | Q1 | leitet nicht | Heizer, CO2, Nebler, Pumpen, Peltier aus | Firmware (Rückmeldung MA3, Diagnosen) | – | ok |
| FB03 | Q1 | Metallfahne berührt GND | Kurzschluss hinter Q1 bei jeder Freigabe | Firmware (FA02) | Sperre nach N Versuchen | ok |
| FB04 | Q2 (ESP32-Seite) | durchlegiert | Der ESP32 kann den Hauptschalter **nicht mehr selbst** abschalten, z. B. bei einem I²C-Fehler (MA1) | bisher niemand, mit MA3 die Firmware | Watchdog | Lücke → MA3 |
| FB05 | Q3 (Watchdog-Seite) | durchlegiert | Watchdog kann nicht mehr abschalten | bisher niemand, mit MA3 die Firmware | ESP32 | Lücke → MA3 |
| FB06 | Q2, Q3 | offen | Hauptschalter geht nie an | Firmware (MA3) | – | ok |
| FB07 | R1 Pull-up am Gate | offen (z. B. kalte Lötstelle) | Nach dem Abschalten bleibt das Gate geladen, Q1 bleibt an | bisher niemand, mit MA3 Schritt 5 die Firmware | Schalter jeder Last | Lücke → MA3 |
| FB08 | C3 (Gate–Drain) | offen | kein sanftes Einschalten, wie FA06 | Firmware | Puffer-Elko C1 | ok |
| FB09 | C3 | Kurzschluss | Gate hängt am Drain, Q1 schaltet unkontrolliert ein | Firmware (MA3) | Schalter jeder Last | ok mit MA3. Folienkondensator, fällt eher offen aus |
| FB10 | C4 (Gate–Source) | Kurzschluss | Q1 geht nie an | Firmware (MA3) | – | ok |
| FB11 | ATtiny | stromlos, fehlt, Regler U3 aus | Hauptschalter aus | Firmware (Rückmeldung GPB3, E75) | Pull-down R6, BOD (E74) | ok |
| FB12 | ATtiny | hängt mit Freigabe an | Watchdog-Schutz fehlt still | beim nächsten Start die Firmware (MA3, Schritt 2), dazwischen niemand | ESP32 schaltet selbst ab, solange er lebt | ok mit MA3 bei jedem Start, dazwischen akzeptiert (MA9) |
| FB13 | ATtiny | hängt mit Freigabe aus | Hauptschalter aus | Firmware (GPB3), zeigt Sperre | – | ok |
| FB14 | Lebenszeichen-Leitung (R12) | ab | Watchdog setzt immer wieder neu, dann Sperre | Firmware, Alarm | Sperre (E45) | ok |
| FB15 | Rückmeldung (R7) | ab | Gerät zeigt fälschlich Sperre | Mensch | – | akzeptiert (sicher) |
| FB16 | Q4 (Reset) | durchlegiert | ESP32 dauernd im Reset: Lasten aus, aber keine Anzeige, kein Alarm vom Gerät | Wächter | Hauptschalter aus | akzeptiert |
| FB17 | Q4 | offen | Watchdog kann den ESP32 nicht neu starten, schaltet aber ab | Wächter (Gerät hängt) | Hauptschalter aus | akzeptiert. Prüfbar mit dem Test im Bauteiltest (MA3) |
| FB18 | U3 (MCP1702) | reicht 5 V durch | ATtiny läuft an 5 V weiter, verträgt es | niemand | – | akzeptiert (harmlos) |

## C · ESP32 und MCP23017

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FC01 | ESP32 | Firmware hängt | Ausgänge bleiben stehen, die PWM-Hardware läuft weiter (eine Dosierpumpe mit Servo-Signal liefe weiter) | Watchdog nach ca. 1 s | Hauptschalter aus, dann Neustart (E43, E45) | ok |
| FC02 | ESP32 | stürzt beim Einschalten einer Last immer wieder ab | Schleife | Watchdog zählt | Sperre nach N Eingriffen (E45) | ok |
| FC03 | ESP32 | startet sich selbst schnell neu (Software-Neustart, kürzer als die Wartezeit des Watchdogs) | Lasten gehen bei jedem Start kurz aus | Firmware (Neustarts zählen) | Pins nach dem Neustart hochohmig | ok ([03](../docs/konzept/03_firmware_und_betrieb.md), „Boot-Schleifen erkennen“) |
| FC04 | ESP32 | Pin klemmt auf High (z. B. Heizer GPIO21) | Heizer heizt dauernd | Firmware (Obergrenze, MA8) | Hauptschalter, Thermostat im Heizer | ok mit MA8 |
| FC05 | ESP32 | WLAN-Last bricht die Versorgung ein (Brownout) | Neustart | Watchdog zählt (eigener Regler, E74) | | ok |
| FC06 | MCP23017 | I²C-Bus hängt | siehe „Gemeinsame Ursachen“ | Firmware | MA1, MA2 | Lücke → MA1, MA2 |
| FC07 | MCP23017 | Ausgang klemmt (Treiber defekt) | Last am Expander lässt sich nicht abschalten (z. B. CO2) | bisher niemand, mit MA6 die Firmware | Hauptschalter | Lücke → MA6 |
| FC08 | MCP23017 | setzt sich unbemerkt zurück (Störung an EN) | Lasten am Expander aus, Umwälzpumpe an | Firmware (Konfiguration zurücklesen, MA6) | Pull-downs | ok mit MA6 |
| FC09 | MCP23017 | Software-Neustart des ESP32 | Ausgänge stehen noch auf dem alten Wert | – | Firmware setzt alles neu (Verbindungstabelle, „Folgen für die Firmware“) | ok |
| FC10 | INTA-Leitung | ab oder klemmt | Firmware merkt Änderungen erst beim Abfragen | – | regelmäßiges Abfragen | akzeptiert |

## D · Matrix

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FD01 | Matrix, Kabel, 74HCT245 | dunkel | keine lokale Anzeige | niemand (Gerät merkt es nicht) | Push und Piezo bleiben | akzeptiert ([04](../docs/konzept/04_bedienung_und_alarme.md)) |
| FD02 | Matrix | Zeile bleibt bei Absturz an | 64-fache Helligkeit auf einer Zeile | Watchdog (Neustart nach ca. 1 s) | Pull-up an OE (E90) | ok |
| FD03 | Stromkabel der Matrix | Kurzschluss (Kondensat in der Brücke) | bisher: ganzer 5-V-Kreis bricht zusammen, ESP32, Watchdog und Umwälzpumpe aus | bisher Wächter | mit MA5: F8 trennt nur die Matrix | Lücke → MA5 |
| FD04 | HUB75-Pin 8 ist GND | Pegelwandler treibt gegen Masse | – | – | Jumper JP1 erst nach Messung (E90) | ok |

## E · Bedienung

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FE01 | Encoder | prellt, meldet Drehungen ohne Bedienung | Fokus springt | Mensch | Ein Druck löst nur den beschrifteten, fokussierten Button aus (E61), riskante Funktionen nur in der Wartung (E51) | akzeptiert |
| FE02 | Encoder-Taster | klemmt gedrückt | ein einziger Druck wird erkannt (Flanke) | Mensch | | akzeptiert |
| FE03 | Encoder-Kabel | Kurzschluss | Leitung meldet gedrückt bzw. gedreht | Mensch | Kabel ohne Versorgung | akzeptiert |
| FE04 | Piezo | stumm | kein lokaler Alarm | niemand | Push, Matrix. Probealarm in der Web-App (E27) zeigt es | akzeptiert |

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
| FF09 | Leckagesensor | meldet nass ohne Leck (Kondensat) | Nebler, ATO, Dünger stehen | Firmware, Alarm | – | akzeptiert (E79) |
| FF10 | Leckagesensor | ohne Versorgung, stumm | Leck wird nicht gemeldet | niemand | Schlitze im Rucksackboden, Bauteiltest mit nassem Finger | akzeptiert (E79) |
| FF11 | RTC | Knopfzelle leer, Quarz stand | nach einem Neustart falsche Uhrzeit, Tagesbeginn über die Fallback-Uhrzeit zur falschen Zeit, CO2 nachts möglich | bisher niemand | mit MA7: Merker im DS3232, Uhrzeit nur mit gültigem Merker oder Zeit aus dem Netz | Lücke → MA7 |
| FF12 | EZO-EC | falscher Wert | Wasserwechsel-Erinnerung falsch | Plausibilität | nicht sicherheitskritisch (E35) | akzeptiert |
| FF13 | Lichtsensor | falscher Wert, Kabel kurz | Matrix falsch gedimmt. Bei Kurzschluss der Datenleitungen hängt der I²C-Bus | Firmware | MA1, MA2, 47 Ω in der Versorgung (MA5) | siehe I²C |

## G · Lasten

| Nr. | Bauteil | Ausfall | Folge im Becken | Wer merkt es? | Was schützt? | Bewertung |
|---|---|---|---|---|---|---|
| FG01 | M1 (CO2-Schalter) | durchlegiert | Ventil dauernd offen, auch nachts: **CO2-Überdosis** | bisher niemand (keine pH-Sonde, E33), mit MA4 die Firmware | konservatives Nadelventil (E7), mit MA4 Hauptschalter aus | Lücke → MA4 |
| FG02 | CO2-Ventil | klemmt mechanisch offen | wie FG01 | niemand (elektrisch sieht alles richtig aus) | Nadelventil | akzeptiert ([03](../docs/konzept/03_firmware_und_betrieb.md)) |
| FG03 | CO2-Ventil, Kabel | Kabel ab, Spule offen | kein CO2 | mit MA4 die Firmware (CO2− liegt dann auf Low) | – | ok mit MA4 |
| FG04 | CO2-Ventil | Spule kurz | F6 löst aus | – | F6 | ok |
| FG05 | D4 Freilaufdiode | verpolt eingebaut | beim Öffnen Kurzschluss über D4, F6 löst aus | Mensch (CO2 geht nie) | F6 | ok (Bauhinweis) |
| FG06 | M2 (Nebler-Schalter) | durchlegiert | Nebler läuft dauernd: Wärme ins Wasser (er nimmt bis zu 24 W auf und kühlt sich über das Beckenwasser, [12](../docs/konzept/12_bestand_dooa.md)), Nebel an der Elektronik, mehr Verdunstung | Firmware (Obergrenze, MA8: wiederkehrender Alarm), Mensch (Nebel läuft dauernd) | Hauptschalter, solange nicht gekühlt wird (MA8), Trockenlaufschutz des Mistflow. Läuft der Kühler, arbeitet er dagegen | ok mit MA8 |
| FG07 | Boost U11 | aus oder defekt | kein Nebel | niemand | – | akzeptiert (harmlos) |
| FG08 | M3 (Umwälzpumpe) | durchlegiert | Pumpe lässt sich in der Wartung nicht abschalten, läuft beim Wasserwechsel womöglich trocken | Mensch (steht davor) | – | akzeptiert |
| FG09 | Umwälzpumpe, M3, Kabel | Pumpe steht (Motor defekt, Kabel ab, M3 offen, F7 durch) | keine Umwälzung: weniger Sauerstoff, Filterbakterien leiden, Kaskade und Nebel stehen, Wärme vom Heizer verteilt sich schlecht | niemand | – | Lücke, mittel → MA10 (Idee) |
| FG10 | Umwälzpumpe, Kabel | Kurzschluss im Kabel (im Wasser) | bisher 5-V-Kreis zusammengebrochen, mit MA5 nur die Pumpe aus | bisher Wächter, mit MA5 niemand (FG09) | F7 (MA5) | ok mit MA5, Pumpenstillstand siehe FG09 |
| FG11 | Dosierpumpe, Treiber | läuft von selbst (defekt) | läuft nur, solange ihr eigener Schalter an ist, also in ihrem Dosierfenster | ATO: Füllstand. Dünger: niemand, aber begrenzt | eigener Schalter pro Pumpe (E96, V67) | ok |
| FG12 | Q9 / Q11 (Pumpenschalter) | durchlegiert | Pumpe hat dauernd Strom, läuft aber nur mit Servo-Signal | niemand | Servo-Signal, Hauptschalter | akzeptiert (zweiter Fehler nötig) |
| FG13 | Dosierpumpe | Servo-Signal fällt aus oder bleibt High | Pumpe stoppt (vermutlich, am Teil prüfen) | – | Schalter aus nach Ablauf | ok, Prüfpunkt [08](../docs/konzept/08_offene_fragen_und_ideen.md) |
| FG14 | ATO-Pumpe | läuft länger als gedacht (Firmware-Fehler, Sensor) | Überfüllen | Überfüllsensor, Laufzeitgrenze | Vorratsvolumen (E7) | ok |
| FG15 | Schlauch | springt ab | Flüssigkeit im Rucksack | Leckagesensor (E79) | Pumpen stoppen, Schlitze im Boden | ok |
| FG16 | U12 (Pumpen-Buck) | reicht 12 V durch | Pumpentreiber vermutlich defekt, Pumpe evtl. zu schnell | ATO: Füllstand. Dünger: niemand | Schalter pro Pumpe, Servo-Signal | akzeptiert (selten) |
| FG17 | M4 (Heizer-Schalter) | durchlegiert | Heizer heizt dauernd | Firmware (Obergrenze, MA8: wiederkehrender Alarm) | Hauptschalter, solange nicht gekühlt wird (MA8), Thermostat im Heizer (bis 28,5 °C) | ok mit MA8 |
| FG18 | Heizer | ohne Wasser | überhitzt | Firmware (Wasserstand) | Heizen nur bei Wasserstand „OK“ ([19](../docs/konzept/19_heizung.md)) | ok |
| FG19 | Heizer, Kabel | Kurzschluss, nass | F3 löst aus | Firmware („Heizung wirkt nicht“) | F3 | ok |
| FG20 | M5 / H-Brücke (Peltier) | durchlegiert, Kühlen | Wasser kühlt dauernd ab, im Winter womöglich unter die Raumtemperatur | Firmware (Kühlkörper heiß, obwohl Peltier und Lüfter aus, MA12) | Hauptschalter | ok mit MA12 |
| FG21 | H-Brücke (Stufe 4) | klemmt auf Heizen | heizt ohne eigenen Thermostat | Firmware (Obergrenze MA8, es wird ja nicht gekühlt; Kühlkörper kalt, obwohl Peltier aus, MA12) | nur Hauptschalter | akzeptiert ([18](../docs/konzept/18_projektplan.md), Stufe 4) |
| FG22 | Lüfter | steht | Warmseite des Peltier überhitzt | Firmware (Tacho, Kühlkörperfühler) | Peltier aus | ok |
| FG23 | Q13 (Lüfter-PWM) | durchlegiert | PWM dauernd Low, Lüfter steht | Firmware (Tacho) | Peltier aus | ok |

---

## Maßnahmen

| | Maßnahme | Art | Wo |
|---|---|---|---|
| **MA1** | Ablauf bei I²C-Fehlern: Hauptschalter aus, ATO und Dünger sperren, Bus freimachen, notfalls Reset über den Watchdog. Bleibt der Bus tot: Hauptschalter aus und Alarm, kein Notbetrieb | Firmware | Verbindungstabelle, „Folgen für die Firmware“ |
| **MA2** | Zweiter I²C-Bus für RTC, EZO-EC und Lichtsensor, sobald nach dem Matrix-Test zwei Pins frei sind | Hardware, später | E100 |
| **MA3** | Rückmeldung des Hauptschalters (Teiler auf GPB6) und Selbsttest in fünf Schritten bei jedem Start, von Hand im Bauteiltest | Hardware + Firmware | E101, Verbindungstabelle B20 |
| **MA4** | Rückmeldung des CO2-Schalters (Teiler von `CO2−` auf GPA6): Bei eingeschaltetem Hauptschalter muss `CO2−` High sein, solange das Ventil zu sein soll. Sonst Hauptschalter aus und Alarm. Gilt, solange die CO2-Funktion eingeschaltet ist, also auch nachts bei geschlossenem Ventil. Ist die CO2-Funktion ausgeschaltet (z. B. Flaschenwechsel, Stecker ab), nur ein Hinweis | Hardware + Firmware | E102, Verbindungstabelle G48 |
| **MA5** | Eigene flinke Sicherungen für Umwälzpumpe (F7) und Matrix (F8), 47 Ω in der Versorgung jedes Sensors mit Kabel nach außen | Hardware | E103 |
| **MA6** | Ausgänge des MCP23017 zurücklesen (Pinzustand gegen Sollwert) und seine Konfiguration prüfen, bei jedem Durchlauf. Abweichung: Hauptschalter aus, Alarm | Firmware | Verbindungstabelle, „Folgen für die Firmware“ |
| **MA7** | Uhrzeit gilt nur mit gültigem Merker im DS3232 (Oszillator lief durch) oder mit Zeit aus dem Netz. Ohne gültige Uhrzeit startet der Tag nur auf ein echtes Signal, nie über die Fallback-Uhrzeit | Firmware | Verbindungstabelle, „Folgen für die Firmware“ |
| **MA8** | Obergrenze: Wasser über 27 °C → Heizer und CO2 gesperrt, Alarm. Hauptschalter aus, **außer es wird gerade gekühlt**. Kühlt das Wasser mit ausgeschaltetem Hauptschalter in einer Stunde nicht ab, liegt es am Zimmer: Hauptschalter wieder an, bis das Wasser unter 26 °C war, damit Nachfüllen und Nebler weiterlaufen. **Der Nebler wird nie gesperrt.** Deckt einen durchlegierten Heizer- oder Nebler-Schalter ab (wiederkehrender Alarm), ohne Fehlalarm, wenn das Wasser im Sommer mit dem Zimmer wärmer wird (E105) | Firmware | [03](../docs/konzept/03_firmware_und_betrieb.md), Verriegelungen |
| **MA9** | Watchdog nur beim Start prüfen (MA3), von Hand im Bauteiltest. Ein Ausfall zwischen zwei Starts ist akzeptiert | entschieden | E101 |
| **MA10** | Stillstand der Umwälzpumpe erkennen, z. B. Stromsensor am I²C-Bus (keine Pins nötig) | Idee | [08](../docs/konzept/08_offene_fragen_und_ideen.md), „Ideen für später“ |
| **MA11** | Bauhinweise: Litze in Schraubklemmen mit Aderendhülsen, Klemmen im 20-A-Pfad nach einigen Tagen nachziehen, Sicherungswert neben jeden Halter schreiben, Polung der Elkos und der Freilaufdiode prüfen | Aufbau | Verbindungstabelle, Baugruppe A |
| **MA12** | Klemmendes Peltier: Ist es aus, steht nach dem Nachlauf auch der Lüfter. Wird der Kühlkörper trotzdem heiß (über ca. 50 °C), läuft es ungewollt: Hauptschalter aus, Alarm. Im Heizbetrieb (Stufe 4) entsprechend, wenn er deutlich kälter als der Raum wird (E106) | Firmware, ab Stufe 3 | [03](../docs/konzept/03_firmware_und_betrieb.md), Verriegelungen |

Nach den Maßnahmen bleibt bei keiner gefährlichen Folge „niemand“ stehen, außer bei den bewusst akzeptierten Fällen: beide Temperaturfühler gleichzeitig aus dem Wasser (FF02), CO2-Ventil mechanisch offen (FG02), Umwälzpumpe steht (FG09, bis MA10), Watchdog fällt zwischen zwei Starts aus (FB12), 5-V-Wandler reicht 12 V durch (FA10).

## Nächster Schritt

Die Checkliste nach Fehlerklassen ([15](../docs/konzept/15_review.md), Schritt 3) über Verbindungstabelle und Ausfallanalyse legen, danach der zweite Blick von außen (Schritt 4). Parallel kann die Bestellliste für Prio 1–4 entstehen.
