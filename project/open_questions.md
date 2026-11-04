---
type: offene-fragen
status: aktuell
description: Offene Fragen und Entscheidungen, Review-Funde, Plan für den Umbau des Repos, Prüfpunkte für den Prototyp und Ideen für später.
updated: 2026-11-04
decisions: [E107, E125, E127, E128, E129]
---
# Offene Fragen und Ideen

## Offene Entscheidungen

### Gerät und Hardware
- [ ] **Original-Board nachkaufen?** (E118) Das Breadboard läuft mit einem Nachbau N16R8. Sobald ein Original-DevKitC-1 (N8R8 oder N16R8) wieder lieferbar ist, für das fertige Gerät eins kaufen? Die Verbindungstabelle ist gegen das Original geprüft. **Nutzer, 31.10.2026:** Am 30.10. war in keinem der Shops ein Original (N8R2, N8R8, N16R8) lieferbar, schnell gab es nur Nachbauten bei Amazon. Erst mit dem Nachbau arbeiten. Gibt es Probleme, ein Original nachbestellen, vielleicht hat sich die Liefersituation bis dahin geändert.
- [ ] **Gehäusematerial und Hohlbuchsen X15, X16:** Die gewählten Switchcraft 721A haben ein Kunststoffgehäuse, aber Gewindehülse und Mutter aus Metall. Ist die Hülse mit dem Minus-Kontakt verbunden (Datenblatt, Multimeter), dürfen die Buchsen in einem Metallgehäuse nur mit Isolierscheiben sitzen (geschaltete Masse, Regel in der [Verbindungstabelle](../hardware/connection_table.md)). Mit der Wahl des Gehäuses klären.
- [ ] **Halter nach Ankunft prüfen:** Sitzt er im Lochraster ohne Gewalt? Wirken Kontakte und Haube solide?
- [ ] **F2 im Betrieb prüfen** (wenn das Peltier kommt): Strom messen, Halter nach einer Stunde anfassen. Wird er spürbar warm, auf einen Markenhalter mit 10 A wechseln (Kandidat Schurter OGN).
- [ ] **Aufbau auf Steckplatinen (EPLZON):** Grundregel steht (E49, [enclosure](../industrial_design/enclosure.md)): Signale über Stiftleisten, Leistungspfade über Schraubklemmen 5,08 mm. Die Ausführung jeder Verbindung steht seit 28.10.2026 in der [Verbindungstabelle](../hardware/connection_table.md), Leistungspfade als Draht statt über die Bahnen (E86). Offen: Platinengröße, wie viele Platinen, welche Baugruppe auf welche Platine.
- [ ] **Kabel auf JST-XH umrüsten** (E99), sobald der Aufbau getestet ist: Liste der Anschlüsse im Abschnitt „Stecker“ der [Verbindungstabelle](../hardware/connection_table.md). Eigene Kabel PH2.0 → XH für die DFRobot- und Adafruit-Teile, Original-Kabel aufheben. Schwarze XH-Stecker suchen (bei der Bestellliste).
- [ ] **Beschattete Halterung** der Füllstandssensoren (Filterkammer?).
- [ ] **Leckagesensor im Bauteiltest:** Mit nassem Finger antippen. Erkennt so auch eine abgerissene Versorgung, die sonst stumm bliebe. Wie oft, und gehört das in die Wartung?
- [ ] **Leckagesensor auf Dauer:** Keine Vergoldung angegeben. Die Bahnen sind fast immer trocken und müssen trotzdem nach Jahren noch auslösen. Nach einem echten Leck tauschen?
- [ ] **ATO-Grenzen:** maximale Laufzeit pro Nachfüllvorgang und pro Tag; nach wie vielen Tagen ohne Nachfüllen gewarnt wird.
- [ ] **SMA-Steckverbindungen der EC-Sonde:** Wo sitzen sie (Sonde ↔ Verlängerung ↔ Carrier Board), damit sie trocken bleiben? Kabellänge der Mini-Sonde beim Auspacken prüfen (Quellen nennen 45 cm bzw. 1 m).
- [ ] **Temperatur:** **2× DFRobot KIT0021 gewählt** (22.10.2026), siehe [temperature](../hardware/sensors/temperature.md). Noch offen:
  - Ablauf des Offset-Abgleichs bei der Inbetriebnahme (Referenzthermometer?). Wie bei der Kalibrierung naheliegend geführt über die Web-App (E54), noch nicht entschieden.
- [ ] **5-V-Budget:** Entschärft durch den 5,5-A-Buck (Pololu D36V50F5, 22.10.2026). Bleibt zu messen: Die RGB-Matrix zieht bei vollem Weiß geschätzt 1–2 A. Geplant: Strombegrenzung in der Firmware, echten Verbrauch nach Ankunft messen ([led_matrix](../hardware/display_and_controls/led_matrix.md)).
- [ ] **H-Brücke BTS7960 an 3,3 V** (Stufe 4, E83): Fertige Module haben meist einen Eingangsbaustein für 5-V-Signale, der MCP23017 liefert 3,3 V. Erkennt das Modul sie sicher? Sonst anpassen, z. B. Versorgung des Eingangsbausteins auf 3,3 V, ein HCT-Puffer oder je ein BC547. Beim Kauf des Moduls klären.
- [ ] **D4184 des Peltier in Stufe 3 an 3,3 V** (E97): Das D4184-Modul ist bei 4,5 V am Gate spezifiziert, der MCP23017 liefert 3,3 V. Für Heizer (1,7 A pro MOSFET) unkritisch, für das Peltier (6,5 A) knapp. Beim Aufbau von Stufe 3 messen: Spannung über dem Modul bei 6,5 A, nach einer Stunde anfassen. Wird es warm, das Gate auf 5 V heben (gleiche Lösung wie bei der H-Brücke).
- [ ] **Encoder am Teil prüfen:** Ist der Mitnehmer der Achse Typ 45 wirklich ein Vierkant 4,5 mm? Passen die Halteklammern ins Lochraster oder müssen die Löcher aufgebohrt werden? Liegen A und B in der Rastposition offen oder geschlossen (wichtig für die Zählweise in der Firmware)?
- [ ] **Encoder im Prototyp prüfen:** Kommt „kräftig nach links“ sauber an, obwohl das Datenblatt nur 60 U/min nennt? Fühlt sich das Rastmoment mit O-Ring und dem gewählten Knopf gut an? Lassen sich die 32 Rasten der VT6C2 (E120) unter dem kleinen Knopf noch blind zählen? Reicht der Glitch-Filter des PCNT, oder bleibt das RC-Glied nötig?
- [ ] **Knopf gestalten** (mit dem Gehäuse): Durchmesser 1,5–2 cm, höchstens 10 mm hoch, Mitnehmer für die Achse Typ 45, Sicherung per M2-Schraube oder Passung, Platz für die Mutter. Wandstärke am Durchbruch in der Oberseite 3–4 mm ([encoder](../hardware/display_and_controls/encoder.md)).
- [ ] **Lichtsensor hinter dem Diffusor testen:** Wie viel Licht kommt durch die weiße Wand? Reicht die optische Trennung zur Matrix?
- [ ] **Piezo-Treiber:** Lautstärke und Klang an **5 V** im Gehäuse prüfen (E85): Weckt der Alarm nachts? Klingen die leisen Bedienungstöne über das Tastverhältnis noch gut? Sonst die 12-V-Stufe einbauen. Schallöffnung.
- [ ] **Hauptschalter vor Prio 6** (E112): Der SUP53P06-20-E3 schafft ohne Kühlkörper nur ca. 5 A. Bevor Heizer und Peltier kommen (bis ca. 11 A), entscheiden: IPP120P04P4L-03 als Restbestand aus China (Wunsch des Nutzers, z. B. LCSC, auf Echtheit achten) oder ein Kühlkörper für den SUP53P06-20-E3. Die Fahne liegt am geschalteten 12-V-Ausgang, ein Kühlkörper müsste isoliert montiert werden. Für die Wärme mit höchstens 150 °C in der Sperrschicht rechnen, der IPP120P04P4L-03 verträgt 175 °C (S4-05). **Dabei E87 nachziehen:** Die Begründung in [decisions](decisions.md) rechnet noch mit den Datenblattwerten des IPP120P04P4L-03 (Widerstand bei −10 V, Gate bis −16 V). Mit dem Datenblatt des SUP53P06-20-E3 prüfen, ob Gate-Spannung und Einschaltflanke (220 nF, 3,3 µF) zum neuen Typ passen, dann die Begründung nachziehen (verschoben aus den Funden für den Doku-Review, Nutzer, 03.11.2026).
- [ ] **Puffer auf dem Gerät:** Wie viele Tage Messwerte, in welchem Speicher (Flash-Verschleiß beachten)?

### Bedienung am Gerät (E59–E66, siehe [interaction_concept](../ux_design/interaction_concept.md))
- [ ] **Übersicht der Navigationsarchitektur überarbeiten.** Ein erster Entwurf als Artifact vom 24.10.2026 ([Navigationsarchitektur am Gerät](https://claude.ai/artifact/AwXAhr4GkkEYbJKjYL8HeZ)) zeigt Ebenen und Seiten als Matrix-Kacheln. Kritik des Nutzers steht aus, soll in einem eigenen Gespräch besprochen werden.
- [ ] **Vorschau beim Markieren** (Anregung aus [16](../archive/16_vorbilder_drehbedienung.md), Nest und iPod): Zeigt ein Menüeintrag schon einen Wert, z. B. „Nachfüllen“ mit Tankstand? Platz bei 10–12 Zeichen pro Zeile prüfen.
- [ ] **„Zurück“ zeigt sein Ziel** (Anregung aus [16](../archive/16_vorbilder_drehbedienung.md), Nest-Settings): Symbol oder Wert der Seite, zu der man zurückkehrt, statt nur „Zurück“?
- [ ] **Ebenenwechsel mit eigener Bewegung** (Anregung aus [16](../archive/16_vorbilder_drehbedienung.md), iPod): Heute sind Karussell, Menü und Bauteiltest alle waagerecht, „eine Ebene tiefer“ sieht aus wie „eine Seite weiter“. Sollen sich Menü und Bauteiltest z. B. von unten hereinschieben, während Seiten derselben Ebene seitlich wechseln?
- [ ] **Zeichen für „öffnet etwas“** (Anregung aus [16](../archive/16_vorbilder_drehbedienung.md), iPod): „›“ hinter Einträgen, die eine Unterseite öffnen, im Unterschied zu Buttons, die sofort auslösen (passt zu E61 und zur Frage „Menüeinträge mit ‚Starten‘“ unten).
- [ ] **Wartung überall sichtbar machen** (E64): Rahmen in der Wartungsfarbe, Statusleiste oder atmende Pixel in der Wartungsfarbe? Favorit: Rahmen plus atmende Pixel. Eine Statusleiste kostet Höhe, ein Rahmen kann nur einen Zustand eindeutig zeigen.
- [ ] **Alarmseite:** Was ist die zweite Option neben „Gesehen“? Kandidaten: „Wartung“ („ich kümmere mich drum“, passt zu V34) oder „Details“ (Verlauf des Werts, seit wann, wie schnell). Endgültiges Label für „Gesehen“ (Alternative „Ton aus“).
- [ ] **Alarmkatalog anlegen (E113),** vor der Firmware für die Alarme: eine Zeile pro Alarm, eine Spalte pro Frage (was ist passiert, wie dringend, mögliche Gründe, was hat das Gerät getan, Optionen, was prüfen, zurück zum Normalbetrieb), dazu welche Alarme Folgen anderer sind und gebündelt werden. Quellen: [Ausfallanalyse](../hardware/failure_analysis.md) und „Folgen für die Firmware“ in der [Verbindungstabelle](../hardware/connection_table.md). Beantwortet pro Alarm auch die Frage nach dem zweiten Button (oben). Er kommt nach dem Umzug in `ux_design/alarms.md` (E128, „Zielstruktur für B4d“ unten). **Schon offen beim Leck:** Wie lange bleibt der Nebler nach „Nebler stoppen“ aus (E110)? Laufen ATO und Dünger von selbst wieder an, wenn der Sensor trocken ist?
- [ ] **Hinweis auf einen Alarm während der Bedienung** (E63): Die Paginierung ist nur beim Drehen sichtbar. Reicht dann der rote Punkt plus Ton, oder braucht es ein dauerhaftes Zeichen, solange man auf einer anderen Seite ist?
- [ ] **Bleibt die Alarmseite fest, solange der Ton läuft?** Früher vorgeschlagen (Drehen wechselt die Seite nicht, damit „Gesehen“ immer sichtbar ist), vor E63. Passt das zu „nie wegreißen“, oder entfällt es?
- [ ] **Menüeinträge mit „Starten“:** Ist jeder Eintrag (Nebel, Nachfüllen, Düngen, Wartung) eine Seite mit dem Button „Starten“? Hat „Starten“ beim Durchdrehen des Menüs den Fokus, startet ein versehentlicher Doppeldruck sofort eine Aktion. Alternative: Eintrag öffnet erst eine Unterseite.
- [ ] **Watchdog-Sperre:** Reicht ein einzelner Button „Freigeben“ (ohne Vorauswahl, man muss bewusst hindrehen), oder braucht die heikelste Funktion des Geräts eine Stufe mehr? Kandidat aus [16](../archive/16_vorbilder_drehbedienung.md) (Nest-Werksreset): bis zum Anschlag drehen, drücken, danach einige Sekunden zum Abbrechen. Verträgt sich mit „kein langer Druck“ (E59).
- [ ] **Bauteiltest** (E65): Zeitablauf aussetzen, solange ein Bauteil an ist? Der Heizer braucht Minuten, bis sich die Temperatur bewegt. Gibt es einen Test, bei dem zwei Bauteile gleichzeitig laufen müssen? Welche Bauteile genau (siehe auch „Firmware und Betrieb“ unten)?
- [ ] **Info:** als dritte Ebene unter dem Menü, oder anders lösen (z. B. als Statusseiten im Karussell)?
- [ ] **Druck auf einer reinen Statusseite:** nichts, oder Details (z. B. Verlauf der letzten Stunden, Minimum und Maximum von heute)?
- [ ] **Laufende Aktion bei dunkler Matrix:** Bleibt die Matrix dunkel, oder zeigt sie gedimmt die Restzeit? Im zweiten Fall entfällt beim Stoppen der zusätzliche Weck-Dreh.
- [ ] **Reihenfolge der Sonderseiten** untereinander (Vorschlag: Alarm, Sperre, ATO-Fehler, Wartung, Aktion).
- [ ] **Paginierung:** Form (Punkte, Strich fürs Menü), Farben der Sonderseiten, Dauer des Ein- und Ausblendens.
- [ ] **Pixelschrift und Labels:** Schrift festlegen, die etwa 10–12 Zeichen pro Zeile schafft. Alle Button-Labels darauf prüfen.
- [ ] **Zeitablauf:** Wie viele Sekunden bis zur Rückkehr nach Hause?
- [ ] **Klick-Prototyp im Browser:** Mausrad als Encoder (Rasten, Mittelklick als Druck), 64 × 32-Ansicht. So lässt sich die Struktur testen, bevor die Matrix da ist.

### Watchdog und Hauptschalter (E43–E46, siehe [watchdog_main_switch](../hardware/watchdog_main_switch.md))

### Kühlung: DYT AQ-75C (E40, siehe [cooling](../hardware/actuators/cooling.md))
- [ ] **Platz in Filterkammer 2:** Passen die vier Rohre neben die drei Schwämme? Was muss gekürzt oder umsortiert werden? K2 war auch für die Füllstandssensoren vorgesehen. Der Heizer sitzt im Durchgang zwischen K1 und K2 (E71).
- [ ] **Luftführung im Rucksack** (E78): Wo saugt der Lüfter an (nicht aus dem Nebel), wohin geht die warme Abluft, ohne die Brücke mit Matrix und Encoder aufzuheizen? Schutz gegen Nebel und Kondensat siehe [enclosure](../industrial_design/enclosure.md).
- [ ] **Heizen per Umpolen:** Wird der Kühlkörper im Winter so kalt, dass er beschlägt? Mindesttemperatur für den Kühlkörperfühler festlegen. Hinweis seit 26.10.2026: DYT hat das Heizen aus Kosten- und Zertifizierungsgründen gestrichen, nicht aus technischen. Eine Herstellerfreigabe gibt es nicht ([cooling](../hardware/actuators/cooling.md)).
- [ ] **Peltier-Heizen: Übertemperaturschutz und Strömung** (Voraussetzung für Stufe 4). DYT verlangt für einen Eigenumbau mit Heizen einen robusten Übertemperaturschutz und genug Wasserströmung an den Rohren, sonst können sie gefährlich heiß werden ([cooling](../hardware/actuators/cooling.md#heizen-durch-umpolen)). Zu klären:
  - **Schutz außerhalb der Firmware?** Heute halten nur Firmware und Hauptschalter ein hängendes Peltier-Heizen auf (V6). Kandidat: Thermoschalter oder Thermosicherung am Rohrblock, in Serie zum Peltier. Im Kühlbetrieb ist der Block kalt, der Schalter würde dort nicht auslösen. Abschaltgrenze? V6 dafür neu abwägen.
  - **Fühler am Rohrblock?** Der Kühlkörperfühler sieht im Heizbetrieb die kalte Seite, nicht die heißen Rohre.
  - **Strömung sicherstellen:** Peltier-Heizen nur, wenn die Umwälzpumpe läuft und der Wasserstand „OK“ meldet (wie beim Heizer). Im Wartungsmodus steht die Pumpe (E58), dann ist das Heizen ohnehin aus. Wie erkennt man eine laufende, aber verstopfte Pumpe?
  - **Liegen die Rohre in Filterkammer 2 in der Strömung** der Umwälzpumpe, oder im ruhigen Bereich hinter den Schwämmen?
- [ ] **Laufzeit am Stück in der Firmware:** Laut Zensui soll ein Kühler innerhalb von 2 Stunden abschalten, ideal im Sommer innerhalb 1 Stunde. Sonst wird die Belastung für das Gerät groß. Das Original hat keine Schutzabschaltung ([cooling](../hardware/actuators/cooling.md)). Optionen:
  - **Nur protokollieren:** Laufzeit pro Kühlzyklus mitschreiben, auf der Plattform auswerten.
  - **Warnen:** ab 2 Stunden am Stück eine Warnung („Kühler kommt nicht nach, Raum zu warm?“).
  - **Pausieren:** nach 2 Stunden eine Zwangspause. Schont das Peltier, lässt das Wasser aber wärmer werden. Zielkonflikt mit den Garnelen, die Wärme schlecht vertragen.

### Heizung (E71, siehe [heating](../hardware/actuators/heating.md))
- [ ] **Einer oder zwei Heizer?** Die Abschätzung sagt: Einer reicht im Dauerbetrieb vermutlich, zwei bringen Reserve für Wasserwechsel und kalte Nächte. Klärt Stufe 1 des Stufenplans ([project_plan](project_plan.md)), später die mitgeschriebene Einschaltdauer ([control](../software/firmware/control.md)).
- [ ] **Schacht ausmessen:** Öffnung und Verlauf bis zum Durchgang. Passt der 130 mm lange, starre Heizer hindurch, auch zwei übereinander? Wie läuft das Kabel nach oben, mit Tropfschlaufe?
- [ ] **Bezug:** Nissō aus Japan (Händler mit Auslandsversand oder Kaufdienst) oder MINEHO aus den USA. Am besten zwei auf einmal bestellen, der zweite ist sonst der Ersatz. Versand und Einfuhrumsatzsteuer einrechnen.
- [ ] **Am Teil prüfen:** Trockenlaufschutz vorhanden? Kabellänge, Maß des Hohlsteckers (Mitte Plus ist bekannt, [heating](../hardware/actuators/heating.md)), Material der Kabeleinführung. Sind Nissō und MINEHO wirklich baugleich?
- [ ] **Wo greift der eigene Thermostat wirklich?** Laut Hersteller 26 °C ± 2,5 °C. Einmal mit einem genauen Thermometer messen. Danach die Obergrenze für die Solltemperatur in der Firmware festlegen (deutlich darunter, [control](../software/firmware/control.md)).
- [ ] **Wärmeabschätzung prüfen:** Sie hängt an der Verdunstung (siehe „Verdunstung messen“ unter ATO) und an der echten Raumtemperatur im Schlafzimmer im Winter.

### Projektplan (E72, siehe [project_plan](project_plan.md))
- [ ] **Stufe 1, Testheizer:** Welches Modell (ca. 20 W, 230 V, möglichst einstellbar)? Wie messen: Thermometer im Becken, dazu ein Zwischenstecker mit Verbrauchsmessung (Kilowattstunden pro Tag geteilt durch 24 Stunden ergibt den mittleren Wärmebedarf in Watt).
- [ ] **Stufe 3, Grenzwert für das klemmende Peltier** (E106): ca. 50 °C beim Aufbau von Stufe 3 prüfen. Wie warm wird der Kühlkörper im normalen Kühlbetrieb an einem heißen Tag?
- [ ] **Stufe 3, Kühler und Heizer im Wechsel:** Wie wechseln sie sich ab, ohne gegeneinander zu arbeiten (Abstand zwischen den Schaltpunkten)?
- [ ] **Preismatrix nach der Bestellung von Prio 5 und 6:** Die [Preismatrix](../hardware/price_matrix.md) bleibt mit [`octopart/`](../hardware/octopart/) das Werkzeug für die nächste Bestellung (Nutzer, 03.11.2026, Umbau B5b). Sind Prio 5 und 6 bestellt, prüfen, ob sie ins [Archiv](../archive/index.md) geht. Vorher müsste ihre Arbeitsweise an einen Ort im aktuellen Stand. Die Regeln für Händler stehen in E130 und E131.

### Vorhandene Hardware (siehe [aquarium](../industrial_design/aquarium.md))
- [ ] **Licht doch am Gerät (V8)?** Die Sol Stand G hängt an einem eigenen LED-Treiber (vermutlich Konstantstrom). Möglich wäre ein D4184 zwischen Treiber und Leuchte. Das würde Matter-Steckdose und Apple-Home-Automation einsparen und offline funktionieren. Prüfen: Stromstoß beim Wiedereinschalten? Treiber bliebe ein zweites Netzteil an der Steckdose.
- [ ] **Fläche der Filterkammern** messen. Sie zählt zur Wasserfläche dazu (mehr Volumen pro Millimeter Pegel).
- [ ] **Arbeitspegel der ATO festlegen:** Wie weit unter der Füllgrenze (2 mm unter der Kante)? Der Abstand bestimmt den Puffer bis zum Überlaufen und damit die zulässige Größe des RO-Tanks (1 cm ≈ 0,6 L ≈ 2 Tage). Gleichzeitig muss der Pegel zum Mistflow passen (ca. 1 cm Wasser über seinem Sensor).
- [ ] **Wohin läuft Wasser, wenn es über die Kante geht?** Über die Frontscheibe nach außen oder ins Becken dahinter? Davon hängt ab, wie gefährlich Überfüllen ist.
- [ ] **Einbauort in den Filterkammern:** Füllstandssensoren (K2 oder K3?) und Temperaturfühler (unten in K1 oder K2?). Der Heizer kommt in den Durchgang zwischen K1 und K2 (E71). Passt alles neben Schwämme, Pumpe und Mistflow?
- [ ] **ATO-Pegel und Mistflow:** Der Mistflow will ca. 1 cm Wasser über seinem Sensor. Pegel der ATO darauf abstimmen.

### ATO (siehe [dosing_pumps](../hardware/actuators/dosing_pumps.md))
- [ ] **Rolle der Füllstandssensoren klären** (Software, eigenes Gespräch). Hardware-Folge: Die Halterung im Beruhigungsrohr so bauen, dass sich die Höhe beider Sensoren verstellen lässt. Dann passt sie zu beiden Varianten. Die Recherche nutzt sie als Start/Stopp (180 ml dazwischen), E31 als Arbeitsniveau + Überfüllschutz. Drei Sensoren sind verworfen (22.10.2026), es bleibt bei zwei. Optionen:
  - **B · Zwei Sensoren als Start/Stopp:** Überfüllen fangen nur noch Timeout, Hauptschalter und Vorratsvolumen ab. Ein verschmutzter Stopp-Sensor meldet eher „nass“ und stoppt früh, fällt also meist sicher aus.
  - **C · Wie bisher (E31):** Ein Sensor für Start und Stopp. Dann gibt es viele kleine Füllvorgänge statt 1–3 großer, mit mehr Pumpengeräusch.
- [ ] **Vorratsbehälter vs. passiver Schutz:** Bei ca. 595 cm² Wasserfläche (gemessen) fasst 1 cm freie Höhe knapp 600 ml. Rand gibt es kaum (befüllbar bis 2 mm unter die Kante), der Puffer entsteht also nur durch einen tiefer gelegten Arbeitspegel. Bei 1 cm Abstand ca. 0,6 l, also etwa 2 Tage. Kleinen Vorrat akzeptieren oder diese Schutzschicht aufgeben? Der Drop-in-Tank (E37) lässt sich auf das Volumen genau zuschneiden, siehe [refill_tanks](../industrial_design/refill_tanks.md).
- [ ] **Vorrat und Urlaub neu abwägen (E104):** Ist der Vorrat leer, sinkt der Pegel, und der Mistflow schaltet sich bei trockenem Wassersensor selbst ab ([mister](../hardware/actuators/mister.md)). Seit E104 heißt das: Die Pflanzen bekommen keinen Nebel mehr, nach einem halben bis ganzen Tag wird es kritisch. Die Strommessung (E109) meldet es, aber im Urlaub hilft nur ein Vorrat, der für die ganze Abwesenheit reicht, oder jemand, der nachfüllt. Zusammen mit „Vorratsbehälter vs. passiver Schutz“ entscheiden.
- [ ] **Verdunstung messen:** Die 2 l pro Woche sind eine Annahme (knapp 5 mm pro Tag, eher hoch).
- [ ] **Dünger-Dosierung kalibrieren:** Bei welcher Drehzahl sind wenige ml genau genug wiederholbar?
- [ ] **Wägezelle (HX711) unter dem Vorrat:** genauerer Restmengen-Zähler und Warnung bei leerem Kanister. Lohnt sich das? Mit dem Drop-in-Tank passt sie gut unter die Bodenplatte. Einen Tankwechsel muss sie nicht erkennen, der wird in der Web-App eingetragen (E55, V38).

### Vorratstanks (E37, siehe [refill_tanks](../industrial_design/refill_tanks.md))
- [ ] **Maße:** Wie breit und hoch ist der Spalt hinter dem Becken? Daraus Querschnitt und Höhe beider Tanks.
- [ ] **Material des Krups-Tankbodens** (SAN oder ABS?), damit der 2K-Kleber passt.
- [ ] **Schlauchübergang:** Der Stutzen der Basis ist für 4/6-mm-Schlauch. Wie geht es an die Anschlüsse der DFR0523 und der Dünger-Pumpe (Reduzierstück)?
- [ ] **Heberwirkung:** Liegt der Tankboden über oder unter dem Wasserspiegel? Schlauchauslass im Becken oberhalb der Wasserlinie enden lassen, damit nichts zurücklaufen kann?
- [ ] **Standort der Tanks:** hinter dem Becken (bisher) oder unter dem Becken? Im Rucksack ist kein Platz (E78). Unter dem Becken gibt es keine Heberwirkung vom Tank ins Becken mehr, dafür muss die Pumpe die Höhe hochfördern, und der Drop-in von oben passt vielleicht nicht mehr. Davon hängen Maße und Heberwirkung oben ab.
- [ ] **Ein oder zwei Dünger-Tanks** (z. B. Eisen und NPK getrennt)? Bisher ist nur eine Dünger-Pumpe vorgesehen.
- [ ] **Dünger-Verträglichkeit:** Halten Lippendichtung und Edelstahlsieb der Basis Flüssigdünger dauerhaft aus?

### pH und CO2 (E33)
- [ ] **Welches pH-Handmessgerät?** Kriterien: Doppelkammer-Referenz, tauschbare Elektrode, zeigt Steilheit und Offset nach dem Kalibrieren an.
- [ ] **CO2-Überwachung ohne pH-Sonde:** Wie merkt man eine leere Flasche früher als bei der wöchentlichen Messung? Ideen: Drucksensor oder Manometer an der Flasche, Blasenzähler, Dauertest (Drop Checker) im Becken. Für das bestellte Set siehe [co2](../hardware/actuators/co2.md) (Wägezelle, optische Blasenzählung).
- [ ] **Reicht das Nadelventil allein als Schutz gegen CO2-Überdosis?** Bisher war der pH-Abfall eine zweite Absicherung.
- [ ] **CO2-Berechnung aus pH und KH** auf der Plattform: KH-Tropfentest wie oft?

### Firmware und Betrieb
- [ ] **Konkrete Werte:** Fallback-Uhrzeit für den Tagesbeginn, Lichtdauer, Nebelfenster. (Ein Zeitfenster für den Start gibt es nicht mehr, E18.)
- [ ] **Grenzwerte und Stufen:** Welche Situation ist Info, Warnung, Alarm? Ab wann eskaliert was wie schnell? Werden in der Web-App eingestellt (E52), hier geht es um sinnvolle Startwerte.
- [ ] **Was als „schlimmer“ zählt** (E16): fester Betrag pro Messwert, z. B. 1 °C bei der Temperatur.
- [ ] **Eskalationszeiten:** Wartezeiten zwischen den Stufen und die Erinnerung nach dem Quittieren je Stufe (z. B. Warnung höchstens am nächsten Morgen, Alarm nach einigen Stunden).
- [ ] **Dauer des Wartungsmodus** und der Aktionen am Gerät (z. B. wie lange Nebel). Vorwarnung (2 Minuten) und Verlängerung (+30 min) stehen fest (E56).
- [ ] **Übersteht die Wartung einen Neustart?** Hängt die Firmware mitten im Wasserwechsel, startet der Watchdog neu. Ohne gespeicherten Wartungszustand laufen danach Umwälzpumpe (E58), ATO und Alarme wieder an. Wartung samt Restzeit sichern? Seit E119 gibt es keinen batteriegepufferten Speicher mehr: im Flash des ESP32 (NVS), selten geschrieben, der Verschleiß spielt keine Rolle.
- [ ] **Welche Aktionen** kommen ins Gerätemenü (Kandidaten: Nebel, nachfüllen, düngen), und welche Bauteile in den Bauteiltest (E51, E65)?
- [ ] **Zeitfenster der Diagnosen** (z. B. wie lange Heizen ohne Temperaturanstieg bis „Heizung wirkt nicht“).
- [ ] **Ablauf der Kalibrierung in der Web-App** (E54): die Schritte für Pumpen und Leitwertsonde festlegen. Kalibriert werden die Pumpen bei der Einrichtung und nach einem Schlauchwechsel.
- [ ] **Wann öffnet der ESP32 den Hauptschalter selbst?** Kandidaten: Temperaturfühler widersprechen sich, I²C-Bus hängt, Wasserstand unplausibel. Genaue Liste festlegen ([watchdog_main_switch](../hardware/watchdog_main_switch.md)).
- [ ] **Lebenszeichen an den Watchdog** aus der echten Regelschleife senden (Sensoren gelesen, Plausibilität geprüft), nicht aus einem Timer, der weiterläuft, während die Regelung hängt.
- [ ] **Werte für den Watchdog** (Programm im ATtiny): Seit E111 gelten Startwerte von ca. 3 s ohne Lebenszeichen bis zum Wegfall der Freigabe und ca. 30 s bis zum Neustart, beide beim Update am Breadboard prüfen (siehe unten). Eine lange Schonfrist nach dem Start gibt es nicht mehr: Nach jedem Neustart muss das erste Lebenszeichen innerhalb von ca. 3 s kommen. Noch offen: N Eingriffe pro Zeitraum bis zur Sperre (E45), Muster zum Aufheben der Sperre (Größenordnung 3 s, E75). Wie lange muss der ESP32 Lebenszeichen schicken, bevor er „Watchdog gibt nicht frei“ als Sperre anzeigt? **Fest seit E101:** Der Watchdog gibt erst frei, wenn er Lebenszeichen bekommt, sonst funktioniert Schritt 2 des Selbsttests nicht.
- [ ] **Vorsichtig hochfahren** nach jedem Neustart: erst Sensoren lesen und prüfen, dann den Hauptschalter freigeben.
- [ ] **Startablauf aus der Verbindungstabelle übernehmen** (Abschnitt „Folgen für die Firmware“): MCP23017 nach jedem Start neu setzen (ein Software-Neustart setzt ihn nicht zurück), umgekehrte Logik bei Umwälzpumpe und Lüfter, Servo-Signal nur bei eingeschaltetem Pumpenschalter, Konsole über natives USB.
- [ ] **Neustarts protokollieren und eskalieren:** Jeder Watchdog-Neustart ein digitaler Hinweis, wiederholt ohne Reaktion ein Alarm, Sperre mit Alarm (E45). Wie erfährt der ESP32 nach dem Booten, dass der Neustart vom Watchdog kam? Der Grund erscheint auch auf der Info-Seite (E51).
- [ ] **„Notbetrieb“ bei flackerndem Strom klären** (neu beim Umbau, Teil A, 01.11.2026): In [safety](../software/firmware/safety.md), „Ausfallszenarien“, steht bei flackerndem Strom „Boot-Schleifen erkennen → Notbetrieb“. Was das sein soll, steht nirgends. Für den toten I²C-Bus ist ein Notbetrieb verworfen (V68), und Neustart-Schleifen sperren nach N Versuchen (E45, E48). Ist hier dasselbe gemeint, also mitzählen und sperren? Oder eine eigene Regel, z. B. Peltier erst nach einer Weile stabiler Versorgung wieder an?
- [ ] **Neustart-Schleife durch Kurzschluss erkennen** (E48): Vor dem Freigeben vermerken „Freigabe läuft“ (seit E119 im Flash des ESP32, NVS, der Zusatzspeicher des DS3232 entfällt), nach einigen Sekunden stabilen Betriebs löschen. Steht der Vermerk beim Booten noch da und war der Grund ein Spannungseinbruch, mitzählen und nach N Versuchen sperren. Wie viele Sekunden, wie viele Versuche? Lasten nach der Freigabe nacheinander einschalten, um den Zweig zu benennen? Flash-Verschleiß beachten ([watchdog_main_switch](../hardware/watchdog_main_switch.md)).

### Plattform
- [ ] **Backend:** Supabase (passt fachlich besser zu Messreihen) oder Firebase (Hosting und Push enthalten, weniger Dienste)? Preise und Limits vorher erneut prüfen.
- [ ] **Kommunikationsweg Gerät ↔ Backend** ohne MQTT-Broker (HTTPS, WebSocket, Realtime-Funktion). Für die Leitwert-Kalibrierung muss die Web-App den aktuellen Messwert live sehen (E54).
- [ ] **Wächter:** intern belassen oder extern ausbauen? Wie lange Stille bis zum Alarm?
- [ ] **Datenverdichtung:** Ab welchem Alter welche Auflösung?
- [ ] **Datenmodell** für das gemeinsame Ereignisprotokoll (automatisch + manuell), inkl. pH-Messungen, Kalibrierwerten des Handmessgeräts und der Einträge nach dem Wartungsmodus (E55).

### Apple Home
- [ ] **Welche Matter-Gerätetypen** für „Tag beginnt“, „Licht soll an sein“ und die optionalen Modi? Für „Tag beginnt“ wäre ein Schalter elegant, bei dem **Ausschalten den Tagesstart zurücksetzt** (E18).
- [ ] **Apple-TV-Modell:** aktuelle Modelle kurz vor dem Kauf prüfen (Ethernet/Thread-Variante empfohlen).

### Review (E47, siehe [review](review.md))
- [ ] **Vorschläge aus dem zweiten Blick entscheiden**, dann E-Nummern in [decisions](decisions.md). Der zweite Blick auf die Ausfallanalyse (31.10.2026) fand keinen Fund der Klasse „hoch“ (Tiere oder Pflanzen gefährdet, ohne dass es jemand merkt), und keiner der Vorschläge braucht neue Teile (E104). Die Funde mit allen Einzelheiten stehen im [Archiv](../archive/15_review_protokoll.md#zweiter-blick-auf-die-ausfallanalyse-31102026), alles, was davon offen ist, steht hier. ~~Steuerkabel der D4184 einadrig (AA-02)~~ entschieden 01.11.2026 (E122). ~~Stiftleiste des INA219 (AA-14)~~ entschieden 01.11.2026: Hinweis statt Weglassen (E123). AA-18 (redaktionell) ist in Teil A erledigt, AA-10 und AA-12 brauchen nur einen Test (unten, „Zweiter Blick auf die Ausfallanalyse“).
  - **Werkzeug für mehrere Vorschläge:** U13 (INA219 am Nebler) misst neben dem Strom auch die Busspannung an VIN−, also `+12V_SW` hinter F4, auch bei ausgeschaltetem Nebler. Ab Prio 3 hat die Firmware damit eine echte Spannungsmessung hinter dem Hauptschalter, nicht nur das Ja/Nein von GPB6. **Vor der Entscheidung am Datenblatt des INA219 prüfen**, die Angabe ist bisher aus dem Gedächtnis.
  - **Vor dem ersten Code, der Lasten schaltet:**
    - **Q1 leitet halb (AA-03, mittel).** Der Hauptschalter Q1 kann dauerhaft halb leiten (*linearer Betrieb*: Der Transistor wirkt wie ein Widerstand und wird heiß), wenn die Freigabe flackert (z. B. ein verschlissener ATtiny-Sockel, der vor jedem Programmieren umgesteckt wird, E114), wenn die Firmware irrtümlich PWM auf GPIO15 ausgibt oder wenn die Gate-Beschaltung falsch bestückt oder defekt ist (BC547 verdreht, R2 falsch, C3 kurz, R1 offen). Bei 2–5 A sind das 5–14 W, ohne Kühlkörper ist Q1 in Sekunden bis Minuten über 150 °C. Der Selbsttest (MA3) merkt es nicht, GPB6 zeigt trotzdem „an“. Vorschlag ab Prio 3: Busspannung von U13 unter ca. 10,5 V bei eingeschaltetem Hauptschalter → GPIO15 aus, alle Lastschalter einzeln aus, Alarm „Hauptschalter defekt“. Flackert GPB3 → GPIO15 aus. GPIO15 nur als einfacher Ausgang, nie PWM. Danach FB09 in der Ausfallanalyse neu bewerten.
    - **Sicherer Arbeitsbereich von Q1 (AA-04, niedrig, ungeprüft).** Ob Q1 das Umschalten unter Last verträgt (*sicherer Arbeitsbereich*, SOA: die Grenzen aus Strom, Spannung und Zeit, die ein Transistor beim Umschalten aushält), ist nur abgeschätzt, weil das Diagramm im Datenblatt nicht lesbar war: normales Einschalten (wenige mJ), Wiedereinschalten mit laufenden Lasten nach E111 (einige 10 mJ), Ausschalten (ca. 0,2–0,3 J) und Einschalten in einen Kurzschluss (ca. 0,1–0,3 J pro Versuch) liegen vermutlich im sicheren Bereich. Vorschlag: N der Kurzschluss-Schleife (E48) klein halten, 2–3.
    - **Selbsttest nach einem Software-Neustart unvollständig (AA-05, mittel, ein zweiter Fehler nötig).** Schritte 1 und 2 des Selbsttests (E101) brauchen „Watchdog gibt nicht frei“. Nach einem Software-Neustart (Update über WLAN, schneller Absturz, Brownout) fehlen die Lebenszeichen aber kürzer als 3 s, die Freigabe bleibt an (E111), und es laufen nur die Schritte 3–5. Ein durchlegierter Q3 bliebe so womöglich monatelang unbemerkt. Vorschlag: Schritte 1–2 nur, wenn GPB3 „gibt nicht frei“ zeigt, sonst Hinweis „Selbsttest unvollständig“. Im Bauteiltest die Lebenszeichen absichtlich ca. 3 s anhalten, nach jedem Update und z. B. monatlich in der Wartung. Das zählt als Eingriff (E45).
    - **Reset über Q4 im Bauteiltest (AA-06, niedrig).** Der Bauteiltest prüft beim Hauptschalter nur `+12V_SW`, nicht, ob der Watchdog den ESP32 über Q4 zurücksetzen kann. Vorschlag: Vermerk in NVS (Flash des ESP32), Lebenszeichen länger als 30 s anhalten, nach dem Neustart nachsehen, ob der Vermerk noch da ist.
    - **GPB6 nur als Diagnose (AA-07, niedrig).** GPB6 meldet über den Teiler R63/R64/C16, ob hinter dem Hauptschalter Spannung anliegt. Ist R63 offen oder C16 kurz, liest GPB6 immer Low. Wäre GPB6 eine Einschaltbedingung, blieben Nebler und Pumpen wegen eines Widerstands dauerhaft aus. Vorschlag: GPB6 ist Diagnose, keine Einschaltbedingung. Widerspricht GPB6 der Busspannung von U13: Alarm „Rückmeldung defekt“, die Lasten laufen weiter.
    - **Lebenszeichen durch Störungen (AA-08, niedrig).** Hängt die CPU des ESP32, laufen die Ausgabe an die Matrix (DMA) und der Ton des Piezos (LEDC auf GPIO17, neben GPIO16) weiter. *Übersprechen* (ein Signal koppelt auf eine benachbarte Leitung über) auf dem Lochraster könnte auf der Lebenszeichen-Leitung Flanken erzeugen, die der ATtiny als Lebenszeichen zählt. GPIO15/16 sind außerdem die Pins des 32-kHz-Quarzes: Schaltet die Firmware den RTC-Takt auf „externer Quarz“, schwingen sie dauernd. Vorschlag: Der ATtiny zählt nur Pulse mit plausibler Länge und plausiblem Abstand, der RTC-Takt bleibt in der Firmware intern, die Leitung GPIO16 → R12 nicht parallel zu Matrix- und Piezo-Leitungen führen.
    - **Schnelle Absturz- und Brownout-Schleifen (AA-09, mittel).** Der Watchdog greift erst nach 3 s ohne Lebenszeichen (E111). Ein Absturz mit sofortigem Neustart (*Panic*) oder ein *Brownout* (Reset durch einen Spannungseinbruch) ist schneller wieder da. Gerade diese Schleifen (E45, E74) zählt der ATtiny also nicht, zählen kann nur die Firmware, also das Teil, das abstürzt. Vorschlag: in der Firmware-Konfiguration bei Panic anhalten statt neu starten (ESP-IDF, Name der Option noch prüfen). Dann übernimmt der ATtiny: Freigabe nach 3 s weg, Neustart nach 30 s, Zählung nach E45. Preis: Nach einem Absturz bleiben die Lasten bis zu 3 s an. Brownouts zählt die Firmware früh beim Start über den Reset-Grund.
    - **Zweiter I²C-Bus als gemeinsame Ursache (AA-11, niedrig).** Ein Hänger auf Bus 2 (Kondensat am 40-cm-Kabel zum Lichtsensor, Übersprechen vom HUB75-Kabel) nimmt RTC, U13 und U14 gleichzeitig weg. Bemerkt wird das (E109), den Nebler schützt dann aber nur noch F4. Der Ablauf „Bus freimachen“ (MA1) gilt bisher nur für Bus 1. Vorschlag: Bus freimachen und Fehlerzähler auch für Bus 2. I²C-Kabel nicht im Bündel mit dem HUB75-Kabel führen, Adern verdrillt.
    - **Füllstandssensor ohne Versorgung (AA-13, niedrig).** Fehlt nur die Versorgung eines Füllstandssensors (47 Ω offen, VCC-Ader ab), ist unklar, was sein Ausgang tut. Liest Sensor 2 dann „trocken“, fehlt der Überfüllschutz, ohne dass es auffällt. Vorschlag: die internen Pull-ups an GPB0/GPB1 eingeschaltet lassen (Reserve zu R36/R37).
    - **Leckpfad übers Wasser erkennen (AA-15, mittel, Ergänzung).** Hat ein Teil im Wasser eine leitende Verbindung nach GND, fällt das bisher nur bei der Messung vor dem Einbau auf (unten, „Wasser als Leiter“). Bei ausgeschaltetem Nebler liegt `NEB_GND` auf ca. 12 V. Fließt Strom übers Wasser nach GND, läuft er durch U13. Vorschlag: eine Schwelle für „Strom bei ausgeschalteter Last“ (E109) an U13 im Bereich weniger mA, bei der Umwälzpumpe in der Wartung ebenso über U14.
    - **Feuchte auf der Hauptplatine (AA-17, niedrig).** Hochohmige Eingänge (GPB2 Leck, GPB3, PB0/PB2 am ATtiny) sind empfindlich für *Kriechströme* über einen Feuchtefilm: Ein Film nach GND verdeckt ein echtes Leck, einer nach 3,3 V meldet eines. Benachbarte Klemmen mit 12 V Unterschied am D4184 können mit der Zeit überbrückt werden. Vorschlag: Leck-Signal entprellen (z. B. 2–5 s stabil). Nach dem Breadboard Schutzlack erwägen (Material, nach E104).
  - **Nach einem Test am Breadboard** (Tests unten unter „Zweiter Blick auf die Ausfallanalyse“):
    - **Lösen die kleinen Sicherungen vor dem Netzteil aus? (AA-01, mittel).** Das Netzteil liefert bei einem Kurzschluss nur ca. 16–20 A und geht dann in den *Hiccup* (abschalten, neu versuchen). Träge Sicherungen brauchen beim 4- bis 10-fachen Nennstrom ca. 10 ms bis 3 s (aus dem Gedächtnis). Geht das Netzteil zuerst aus, startet das Gerät neu, und nach N Versuchen sperrt E48 den Hauptschalter. Dann stehen wegen z. B. eines nassen CO2-Kabels auch Nebler, ATO und Heizer, bis jemand am Gerät freigibt (im Urlaub kritisch für die Pflanzen). Bisher nur für F2 (E48) und F4 (E115) betrachtet. Vorschlag nach dem Test „Netzteil allein gegen Sicherung“: F5/F6 flink (gleicher Halter) oder bewusst akzeptieren. Eine durchgebrannte F4 zeigt die Busspannung von U13 direkt.
    - **Wärme im Gehäuse (AA-16, niedrig).** Bis Prio 6 gibt es keinen Lüfter. Im Rucksack entstehen tagsüber grob 8–12 W (CO2-Spule ca. 5 W über die CO2-Zeit, Boost ca. 3 W in Nebelsessions, dazu U1, Q1, Shunt und ESP32). Ein Teil davon kann über die Rückwand ins Becken gehen und rückt im Sommer die Obergrenze von 27 °C (E105) näher. Vorschlag: nach der Messung „Gehäuseluft und Feuchte“ über ca. 45 °C Lüftungsschlitze vorsehen.
  - **Danach die [Ausfallanalyse](../hardware/failure_analysis.md) nachziehen:** Seit dem Umbau, Teil A (01.11.2026) stehen die offenen Vorschläge dort als „Vorschlag AA-…, offen“ in den Zeilen (FA02, FB03, FB05, FB09, FB12, FB17, FB19–FB21, FC02, FC05, FC12, FF14, MA3 und die Abschnitte zum zweiten I²C-Bus, zu Wasser als Leiter und zu Wärme und Feuchte), bei jeder Entscheidung die Zeile und ihre Bewertung anpassen. Die Messungen dazu stehen unten unter „Zweiter Blick auf die Ausfallanalyse“.
- [ ] **Was der Technik-Review nicht oder nur grob geprüft hat** (aus den „Grenzen“ der Durchgänge in Schritt 3, Schritt 4 und im zweiten Blick, Protokolle im [Archiv](../archive/15_review_protokoll.md)). Nichts davon hält das Breadboard auf, es wird aber vor dem jeweiligen Schritt nachgeholt:
  - **Prio 5 und 6** (EZO-EC, Heizer, Peltier, Lüfter, H-Brücke) sind in Schritt 4 und im zweiten Blick nur überflogen. Vor ihrer Bestellung Schritte 3 und 4 für ihre Leitungen nachholen ([review](review.md), „Wann Schritte wiederholt werden“).
  - **Nur qualitativ geprüft:** Störungen (keine Rechnung zu Leitungslängen und Takt), Feuchte und Kondensat, Wärme im geschlossenen Gehäuse. Die Geometrie des Rucksacks und die Kabelwege sind noch nicht bekannt. Mit dem Gehäuse noch einmal ansehen, die Messungen dazu stehen unten (AA-11, AA-16, AA-17).
  - **Verwechselbare Stecker** nur für HUB75, X1 und die XH-Anschlüsse geprüft.
  - **Aus dem Gedächtnis, nicht am Datenblatt geprüft:** Auslösezeiten träger Sicherungen (AA-01), Busspannung des INA219 an VIN− (AA-01, AA-03, AA-07, AA-15), Namen der ESP-IDF-Optionen (AA-09), Pinfolge des Adafruit 904 (Test zu AA-14 unten). **Nur abgeschätzt:** sicherer Arbeitsbereich von Q1 (AA-04) und das Verhalten des Netzteils bei Kurzschluss (AA-01), beides über Tests unten.
  - **Datenblätter nicht oder nur über Händler gelesen:** Kycon KPJX-PM-4S (nur Händlerangaben, 7,5 A pro Kontakt), Pololu D36V50F5 (nennt keinen Kurzschlussstrom, siehe Test „Kurzschluss an einem Abgang nach außen“), Adafruit 4965 (das Datenblatt ist nur ein Bild), 74HCT245, ATtiny85 und BC547 (Werte aus Kenntnis), DFR0523 (Servo-Eingang), Adapter des KIT0021, INA219, BAT85, Phoenix MKDS, Sicherungshalter, die Seiten zu den D4184-Modulen, Pololu U3V50F24 (nur Händlerseiten). Mit der Bauteilliste aus B4 nachholen oder dort als ungeprüft kennzeichnen.
  - **Beim Schlusscheck der Bestellliste nicht geprüft:** die Angaben zum bestellten Sicherungshalter (RM 15, 20 A nach UL, 6,3 A nach VDE, passende Haube), das Raster des HUB75-Steckers am Panel, ob 2,5 mm² in die Lötkelche von X1 passt. Beim Auspacken und beim Aufbau prüfen.
- [ ] **Doku-Review** beim Umbau des Repos (E107), inklusive der Funde im nächsten Punkt. Die bis zum Umbau B2 in [review](review.md) notierten Funde sind in Teil A abgearbeitet (01.11.2026, Protokoll im [Archiv](../archive/15_review_protokoll.md)). Offen ist ein vollständiger Durchgang mit der Checkliste aus [doc_rules](doc_rules.md) (Widersprüche, Veraltetes, Doppeltes, tote Verweise, Verständlichkeit), am besten in Teil B, wenn die Dateien neu geschnitten sind.
- [ ] **Funde für den Doku-Review** (Regel 8 in [doc_rules](doc_rules.md)): Was beim Arbeiten an Verstößen gegen die Doku-Regeln auffällt, kommt als Unterpunkt hierher und wird nicht nebenbei aufgeräumt. Abgearbeitet im Umbau-Schritt, zu dem der Fund gehört, sonst in B7. Funde, die eine Entscheidung brauchen, stehen als eigene offene Frage an ihrer Stelle in dieser Datei. Protokolle abgeschlossener Reviews kommen ins [Archiv](../archive/index.md). Bis zum Umbau B2 standen die Funde in [review](review.md).
  - [x] ~~[decisions](decisions.md), E87: Die Begründung rechnet noch mit den Datenblattwerten des IPP120P04P4L-03 (Widerstand bei −10 V, Gate bis −16 V). Q1 ist seit E112 ein SUP53P06-20-E3, die Entscheidung trägt dazu einen Vermerk. Mit dem Datenblatt prüfen, ob Gate-Spannung und Einschaltflanke (220 nF, 3,3 µF) zum neuen Typ passen, dann die Begründung nachziehen. Für B7, spätestens wenn der Hauptschalter vor Prio 6 neu entschieden wird.~~ Verschoben im Umbau B7a (PR #56): Das ist eine Prüfung am Datenblatt, keine Korrektur der Doku. Sie steht jetzt oben unter „Hauptschalter vor Prio 6“, der Vermerk von E87 verweist dorthin (Nutzer, 03.11.2026).
  - [ ] [led_matrix](../hardware/display_and_controls/led_matrix.md): Das Modul ist angekommen ([project_plan](project_plan.md)), die Datei spricht aber noch von „nach Ankunft“ (`[prüfen]`, „Nach Ankunft prüfen“, „Ob tatsächlich V1.1 geliefert wird, beim Auspacken bestätigen“). Die Prüfpunkte gehören außerdem nach open_questions (Regel 2). Gefunden im Umbau B4b1. Für B7.
  - [ ] [dosing_pumps](../hardware/actuators/dosing_pumps.md), „Widersprüche zwischen Recherche und Konzept (offen)“: offene Fragen außerhalb von open_questions (Regel 2). Die Rolle der Füllstandssensoren steht schon in open_questions, die Größe des Vorratsbehälters prüfen. Gefunden im Umbau B4b1. Für B7.
  - [ ] [glossary](../getting_started/glossary.md): Der erste Satz spricht von den Fachbegriffen „dieser Übersicht“, das Glossar ist seit B4d1 eine eigene Datei. Gefunden im Umbau B4d1. Für C1, dort wird das Glossar ohnehin erweitert.
  - [ ] [dosing_pumps](../hardware/actuators/dosing_pumps.md): Die Einleitung stammt aus der früheren Datei zur Aktorik und spricht über alle Aktoren („Pumpen, Ventile, Nebler, Peltier“), nennt die Bauteilliste, die Sensoren und den Heizer. In dieser Datei passt sie nicht mehr, die Übersicht übernimmt [`hardware/actuators/index.md`](../hardware/actuators/index.md). Gefunden im Umbau B4d2b. Für B7.
  - [ ] [mister](../hardware/actuators/mister.md), [circulation_pump](../hardware/actuators/circulation_pump.md): Sie nutzen die Kürzel `[Hersteller]`, `[Typenschild]`, `[gemessen]` und `[Einschätzung]`, erklärt sind diese nur in [aquarium](../industrial_design/aquarium.md) unter „Herkunft der Angaben“. Gefunden im Umbau B4d2b. Für B7.
  - [ ] Alte Dateinummern nach dem Umzug: 02, 09, 10 und die anderen umgezogenen Dateien gibt es nicht mehr. Ihre Nummern stehen aber noch in der Spalte „Heute“ der Zielstruktur (in der Zeile Füllstand auch in der Spalte „Ziel“: „zusammen mit dem Teil aus 02“), in erledigten Schritten unter „Umbau des Repos“ (z. B. B4b2), im Beispiel in B4d, in der Begründung von [E128](decisions.md) („Sammeldateien wie 02, 09 und 10 …“) und in Beschreibungen im [Archiv-Index](../archive/index.md). Ebenso der alte Pfad des Archivs, `docs/archiv/`: im Codeblock der Zielstruktur, in ihrer Spalte „Heute“ und im Titel von B4d6. Außerdem kündigt B4 „drei Schritte“ an, es sind vier (B4a bis B4d). Nach B4d6 sind Zielstruktur und erledigte Schritte Geschichte, die in [log.md](../log.md) und im Git-Verlauf steht. Prüfen, was davon noch gebraucht wird, den Rest streichen. Die Begründung von E128 ohne Nummern formulieren. Seit B6 ist auch 00 gelöscht und mit ihm `docs/konzept/`. Beide stehen als Geschichte noch in erledigten Schritten (B1, B4a, B4d1, B4d5, B4d6, B6) und erledigten Funden unter „Review“, in der Spalte „Heute“, im Kopf von [log.md](../log.md) und in seinem Eintrag zu PR #42 (Text ohne Link) und im Archivtext ([15_review_protokoll](../archive/15_review_protokoll.md), „Umzug ins Git-Repo“). Gefunden im Umbau B4d2b, ergänzt im Umbau B6. Für B7. **Stand:** Die Begründung von E128 ist im Umbau B7a (PR #56) ohne Nummern formuliert. Archiv und log.md bleiben unverändert: Das Archiv wird nicht gepflegt, Einträge in log.md werden nicht umgeschrieben (Nutzer, 03.11.2026). Der Rest folgt in B7b.
  - [ ] [sound_design](../ux_design/sound_design.md), [alarms](../ux_design/alarms.md), [device_use](../ux_design/device_use.md): Der Tongeber wird in sound_design eingeführt mit „Im Rest des Dokuments heißt er der Einfachheit halber „Piezo““. Seit der Teilung stimmt „Rest des Dokuments“ nicht mehr, und alarms und device_use sagen „Piezo“, ohne ihn zu erklären (Regel 7). Gefunden im Umbau B4d4. Für B7.
  - [ ] [aquarium](../industrial_design/aquarium.md), „Überblick“: Die Datei heißt seit B4d5 „Becken (DOOA System Terra 30)“, der Überblick nennt aber auch Umwälzpumpe, Nebler, Licht und CO2 mit ihren Daten. Die Daten der Umwälzpumpe (z. B. 150 L/h, IPX8) stehen auch in [circulation_pump](../hardware/actuators/circulation_pump.md) (Regel 1). Prüfen, was im Überblick bleibt und was nur verlinkt wird, dazu die `description`. Gefunden im Umbau B4d5. Für B7.
  - [ ] [decisions](decisions.md) E72, [project_plan](project_plan.md) „Vorgehen“ und B4 unten: Seit B4d5 nennen die Listen die Bereiche ([getting_started](../getting_started/index.md) bis [industrial_design](../industrial_design/index.md)) und danach einzelne Dateien, die darin liegen (z. B. [led_matrix](../hardware/display_and_controls/led_matrix.md), [review](review.md)). Die einzelnen Dateien sind doppelt und können weg. Gefunden im Umbau B4d5. Für B7. **Stand:** E72 erledigt im Umbau B7a (PR #56), [project_plan](project_plan.md) folgt in B7c, der Text von B4 in B7b.
  - [x] ~~[Preismatrix](../hardware/price_matrix.md) und [`hardware/CLAUDE.md`](../hardware/CLAUDE.md): Zwei Regeln für Bestellungen haben keine E-Nummer (Regel 3 in [doc_rules](doc_rules.md)): die „Regel ab Durchgang 3 (Nutzer, 30.10.2026)“ in der Preismatrix (Module bei mehreren Händlern vergleichen, Kleinteile nur bei einem) und in `hardware/CLAUDE.md` „Ein Teil kommt erst ins Konzept, wenn es bei mindestens zwei Händlern für Privatkunden lieferbar ist und nicht ausläuft“. Prüfen, ob sie als Entscheidung eingetragen werden. Gefunden im Umbau B5b. Für B7.~~ Erledigt im Umbau B7a (PR #56): eingetragen als E130 (Händler) und E131 (Lieferbarkeit) in [decisions](decisions.md). Preismatrix, `hardware/CLAUDE.md` und [Bestellliste](../hardware/order_list.md) nennen die Nummern, die Begründung der Händlerregel steht nur noch in E130 (Nutzer, 03.11.2026).
  - [x] ~~[decisions](decisions.md), E47: „Regeln für die Doku im README“ meint 00, die Regeln stehen heute in [doc_rules](doc_rules.md). Der Vermerk „Geändert durch E127“ deckt das ab, die Formulierung ist aber missverständlich, seit „README“ die Datei im Hauptordner ist. Gefunden im Umbau B6. Für B7.~~ Erledigt im Umbau B7a (PR #56): E47 nennt die damalige Einleitung des Konzepts (00) und doc_rules.
  - [ ] [project_plan](project_plan.md), Schritt 6: Er nennt Teil B mit „alte Branches“ als offen. Auf GitHub gibt es nur noch `main`, und unter „Umbau des Repos“ hat Teil B keinen Schritt dazu. Den Stand von Teil B dort nachziehen. Gefunden im Umbau B6. Für B7.
  - [ ] [overview](../getting_started/overview.md) verlinkt das [Glossar](../getting_started/glossary.md) nicht, erreichbar ist es nur über [`getting_started/index.md`](../getting_started/index.md). Seit B6 nennt Regel 7 das Glossar zum Nachschlagen. Prüfen, ob overview darauf verweist und seine Begriffe selbst erklärt (z. B. RTC und Matter im Schaubild). Gefunden im Umbau B6. Für B7.
  - [ ] [README](../README.md): Der zweite Satz („Das Konzept steht …, als Nächstes kommt der Aufbau auf dem Breadboard“) wiederholt „Wo das Projekt steht“ in [overview](../getting_started/overview.md) (Regel 1) und veraltet mit jedem Schritt. Prüfen, ob nur der Link bleibt. Gefunden im Umbau B6. Für B7.
  - [ ] `hardware/assembly_plan/template.html`: Die Link-Regel biegt jedes Ziel, das nicht mit einem Bereich oder `archive` beginnt, nach `hardware/` um, auch Dateien im Hauptordner wie `../log.md` oder `../README.md`. Heute verlinkt die [Verbindungstabelle](../hardware/connection_table.md) keine. Gefunden im Umbau B6. Für C1, dort wird der Aufbauplan ohnehin bearbeitet.
  - [ ] [doc_rules](doc_rules.md), „`index.md` pro Ordner“: [`hardware/index.md`](../hardware/index.md) nennt [`hardware/CLAUDE.md`](../hardware/CLAUDE.md) bewusst nicht (Umbau B5b, PR #54: kein Frontmatter, also keine `description`, die Datei richtet sich an Claude), erreichbar ist sie über die [README](../README.md), „Für Claude“. doc_rules nennt diese Ausnahme aber nicht, dort steht nur „pro Datei eine Zeile“. Die Ausnahme für `CLAUDE.md` dort ergänzen. Gefunden im Umbau B6. Für B7.

### Umbau des Repos (E107)
Nach der Bestellung, vor dem ersten Code. Das Repo ist organisch gewachsen und hat viele Zwecke gleichzeitig. Es soll für Menschen verständlich bleiben und für Claude Code effizient sein, ohne dass jedes Mal alles gelesen wird.

Ursprünglich in zwei Teilen (Nutzer, 01.11.2026). Am 02.11.2026 um Teil C (Übersetzung, E125) und Teil D (Vorbereitung auf den Code) erweitert, Plan mit dem Nutzer besprochen. **Jeder Teil läuft in mehreren kleinen PRs nacheinander**, wie Teil A. Wer einen Schritt erledigt, hakt ihn hier ab und nennt die PR-Nummer.


#### Teil B: Struktur umbauen (auf Deutsch)

Ziel: Jede Datei hat einen Zweck. Drei Arten von Inhalt werden getrennt:
- **Aktueller Stand:** was gebaut wird und wie es funktioniert, ohne „vorher X, geändert am …“.
- **Entscheidungen:** E- und V-Nummern in [decisions](decisions.md), das Warum. Kein Archiv, sie werden beim Coden gebraucht.
- **Archiv:** abgeschlossene Reviews, Vorbilder, Marktübersichten, einmalige Herleitungen. Wird nur gelesen, wenn jemand danach fragt.

Die Geschichte steht im Git-Verlauf und im Tag `stand-2026-10-26`. **Dateinamen bleiben bis B4d, wie sie sind**, außer beim Verschieben ins Archiv. In B4d bekommt jede Datei ihren Ort in der neuen Struktur und gleich ihren englischen Namen (E128), damit alle Links nur einmal umgebogen werden.

- [ ] **B7 · Doku-Review.** Ein vollständiger Durchgang mit der Checkliste aus [doc_rules](doc_rules.md), auf der neuen Struktur: Widersprüche, Veraltetes, Doppeltes, tote Verweise, Verständlichkeit (siehe „Review“ oben). Am besten in einer frischen Sitzung ohne Vorwissen, wie der zweite Blick von außen. Erster Durchgang am 03.11.2026, die Fundliste mit Nummern (a1 bis g) und die Entscheidungen des Nutzers dazu (D1 bis D9) stehen in PR #56. In sieben Schritten (Nutzer, 03.11.2026):
  - [x] ~~**B7a · Entscheidungen.**~~ Erledigt 03.11.2026 (PR #56): Vermerke in [decisions](decisions.md) in beide Richtungen einheitlich („Ändert E…“, auch bei V-Einträgen), E44 und V31 mit Vermerk zu E85 und E111, V67, V71 und V72 mit „Stattdessen E…“, E47, E72, E120 und E128 nachgezogen, neu E130 und E131 (Regeln für Bestellungen). Die Form für V-Einträge in [doc_rules](doc_rules.md) präzisiert.
  - [ ] **B7b · Offene Fragen.** Erledigte Punkte löschen (Nutzer), dabei belegen, dass ihr Inhalt an anderer Stelle steht. Abschnitt „Umbau des Repos“ kürzen, veraltete Punkte nachziehen.
  - [ ] **B7c · Einstieg und `project/`.** README, [overview](../getting_started/overview.md), [project_plan](project_plan.md), [review](review.md), [working_with_claude](working_with_claude.md), [doc_rules](doc_rules.md).
  - [ ] **B7d · `hardware/`, Themendateien.** Prüflisten, die zu einem Bauteil gehören (Matrix, CO2-Set, Kühler, Board und Teile beim Auspacken), bleiben in dessen Datei bei ihrer Erklärung. Unten unter „Früh am Prototyp testen“ steht für jede genau eine Zeile mit Link, kein Prüfpunkt steht doppelt, Tests am ganzen Gerät stehen direkt hier. Regel 2 in [doc_rules](doc_rules.md) wird entsprechend präzisiert (Nutzer, 04.11.2026). In der [Preismatrix](../hardware/price_matrix.md) wird Veraltetes durchgestrichen, nicht gelöscht (Nutzer).
  - [ ] **B7e · `software/`, `ux_design/`, `industrial_design/`.**
  - [ ] **B7f · Verbindungstabelle.** Geschichte aus der [Verbindungstabelle](../hardware/connection_table.md), danach `build.py`. Die Geschichte in der [Ausfallanalyse](../hardware/failure_analysis.md) kommt erst beim Nachziehen nach den Vorschlägen aus dem zweiten Blick weg (oben unter „Review“), weil dieselben Zeilen dann ohnehin neu geschrieben werden.
  - [ ] **B7g · Abschluss.** Neue Fehlerarten in die Checkliste in [doc_rules](doc_rules.md), Stand von Teil B in [overview](../getting_started/overview.md) und [project_plan](project_plan.md), B7 und den Doku-Review unter „Review“ abhaken.

##### Zielstruktur für B4d (E128)

Sechs Bereiche im Hauptordner, eine Datei pro Thema, englische Namen ohne Nummern. Der Code bekommt in Teil D einen eigenen Hauptordner (D3). Jeder Ordner bekommt seine `index.md`.

```
README.md, CLAUDE.md, log.md
getting_started/      overview.md, glossary.md
project/              decisions.md, open_questions.md, project_plan.md, review.md,
                      doc_rules.md, working_with_claude.md
hardware/             overview.md, power_supply.md, watchdog_main_switch.md,
                      connection_table.md, failure_analysis.md, order_list.md, price_matrix.md
  sensors/            overview.md, temperature.md, water_level.md, conductivity.md, ph.md
  actuators/          dosing_pumps.md, co2.md, cooling.md, heating.md, mister.md, circulation_pump.md
  display_and_controls/  led_matrix.md, encoder.md, buzzer.md
  assembly_plan/      heute aufbauplan/
  octopart/
software/             architecture.md, platform.md, apple_home.md
  firmware/           control.md, operation.md, diagnostics.md, safety.md
ux_design/            device_use.md, interaction_concept.md, sound_design.md, alarms.md
industrial_design/    enclosure.md, refill_tanks.md, aquarium.md
archive/              heute docs/archiv/, Dateinamen bleiben
```

Woher der Inhalt kommt (Abschnitte mit ihren heutigen Überschriften; einleitende Absätze gehen mit dem ersten Abschnitt):

| Heute | Was | Ziel |
|---|---|---|
| 00 | Worum es geht, Die Leitprinzipien, Das System auf einen Blick, Wo das Projekt steht | `getting_started/overview.md` |
| 00 | Begriffe | `getting_started/glossary.md`, in C1 zum Glossar Deutsch–Englisch erweitert |
| 00 | Regeln für die Doku, mit der Checkliste | `project/doc_rules.md` |
| 00 | Die Dokumente | entfällt, ersetzt durch die `index.md` der Ordner |
| 01 | ganz | `software/architecture.md` |
| 02 | Grundsätze, Komponenten, Systemschema, Pin-Bilanz, Passive Schutzmaßnahmen | `hardware/overview.md` |
| 02 | Netzteil, Absicherung | `hardware/power_supply.md` |
| 02 | Füllstand und ATO | `hardware/sensors/water_level.md` |
| 02 | Gehäuse und Kabelführung | `industrial_design/enclosure.md` |
| 03 | Regelung, mit Verriegelungen und Sicherheitsregeln | `software/firmware/control.md` |
| 03 | Tagesrhythmus, Modi, Regelmäßige Wartung | `software/firmware/operation.md` |
| 03 | Diagnosen (virtuelle Sensorik) | `software/firmware/diagnostics.md` |
| 03 | Sicherheit in drei Ebenen, Ausfallszenarien | `software/firmware/safety.md` |
| 04 | Calm Tech, Lokale Bedienung am Gerät | `ux_design/device_use.md` |
| 04 | Interaktionskonzept | `ux_design/interaction_concept.md` |
| 04 | Tongeber und Sounddesign: Vergleich Piezo und Lautsprecher, Lautstärke, Plan mit 5 V und 12-V-Stufe (E85) | `hardware/display_and_controls/buzzer.md` |
| 04 | Tongeber und Sounddesign: was fürs Sounddesign geht, welcher Ton wann kommt | `ux_design/sound_design.md` |
| 04 | Alarmstufen, Eskalation, Alarmkanäle im Überblick, Durchgespielt, Probealarm | `ux_design/alarms.md`, später auch der Alarmkatalog (E113) |
| 05 | ganz | `software/apple_home.md` |
| 06 | ganz | `software/platform.md` |
| 07 | ganz | `project/decisions.md` |
| 08 | ganz | `project/open_questions.md` |
| 09 | Übersicht, Schnittstelle | `hardware/sensors/overview.md` |
| 09 | pH-Wert | `hardware/sensors/ph.md` |
| 09 | Füllstand | `hardware/sensors/water_level.md`, zusammen mit dem Teil aus 02 |
| 09 | Leitwert (EC) | `hardware/sensors/conductivity.md` |
| 09 | Temperatur | `hardware/sensors/temperature.md` |
| 10 | ATO-Pumpe, mit der Dünger-Pumpe | `hardware/actuators/dosing_pumps.md` |
| 10 | CO2-Anlage | `hardware/actuators/co2.md` |
| 10 | Kühlung und Peltier-Heizen | `hardware/actuators/cooling.md` |
| 11 | ganz | `industrial_design/refill_tanks.md` |
| 12 | Überblick, Aufbau des System Terra 30, aus „Was die Anleitungen für unser Konzept bedeuten“ die Teile Becken, Wasserstand und Pumpe, Licht, dazu Wartung laut Hersteller, Quellen | `industrial_design/aquarium.md` |
| 12 | Nebel: DOOA Mistflow | `hardware/actuators/mister.md` |
| 12 | Umwälzpumpe: Ersatz für die DOOA-Pumpe | `hardware/actuators/circulation_pump.md` |
| 13 | ganz | `hardware/display_and_controls/led_matrix.md` |
| 14 | ganz | `hardware/watchdog_main_switch.md` |
| 15 | ganz | `project/review.md` |
| 17 | ganz | `hardware/display_and_controls/encoder.md` |
| 18 | ganz | `project/project_plan.md` |
| 19 | ganz | `hardware/actuators/heating.md` |
| 20 | ganz | `project/working_with_claude.md` |
| `hardware/` | Verbindungstabelle, Ausfallanalyse, Bestellliste, Preismatrix | `hardware/connection_table.md`, `failure_analysis.md`, `order_list.md`, `price_matrix.md` |
| `hardware/aufbauplan/` | ganz, Pfade in `build.py` angepasst | `hardware/assembly_plan/` |
| `docs/archiv/` | ganz, Dateinamen bleiben | `archive/` |
| `docs/quellen/` | entfällt (E129) | – |

#### Teil C: Übersetzung ins Englische (E125)

Nach Teil B. Der aktuelle Stand wird übersetzt, das Archiv bleibt deutsch. Ab Teil C werden die Dateien auf Englisch gepflegt.
- [ ] **C1 · Glossar, Verbindungstabelle und Aufbauplan zuerst.** Glossar Deutsch–Englisch für alle Fachbegriffe (z. B. Hauptschalter, Lebenszeichen, Umwälzpumpe), damit Gespräche auf Deutsch eindeutig zu den englischen Texten passen. Dann die Verbindungstabelle und die Texte im Aufbauplan (`template.html`, `build.py`). Den Aufbauplan will der Nutzer bei Fragen zum Aufbau weitergeben können.
- [ ] **C2 · Konzept.** Die Themendateien. Ihre englischen Namen haben sie schon seit B4d (E128).
- [ ] **C3 · Entscheidungen** ([decisions](decisions.md)). E- und V-Nummern bleiben gleich.
- [ ] **C4 · Rest und Einstieg.** Ausfallanalyse, Bestellliste, README, CLAUDE.md. CLAUDE.md bekommt die Sprachregel aus E125.

Teil C muss nicht ganz fertig sein, bevor Teil D beginnt. C1 sollte zuerst kommen.

#### Teil D: Vorbereitung auf den Code

Alles, was hier neu entsteht, ist gleich englisch (E125).
- [ ] **D1 · Anforderungen sammeln.** Ort in der Struktur nach E128 hier festlegen (z. B. neben dem Konzept der Komponente in `software/`), eine Datei pro Komponente: Firmware, Watchdog, Backend, Web-App, Apple Home. Bisher stehen die Anforderungen verstreut: in [platform](../software/platform.md) („Was die Plattform können muss“), [firmware](../software/firmware/index.md), [ux_design](../ux_design/index.md), in den E-Nummern, in „Folgen für die Firmware“ der Verbindungstabelle und in den AA-Vorschlägen. Jede Anforderung bekommt:
  - eine ID
  - einen Muss-Satz
  - einen Link zur E-Nummer
  - ein prüfbares Kriterium „gilt als erfüllt, wenn …“
  - eine Stufe aus [project_plan](project_plan.md)

  Die Sicherheitsanforderungen kommen zuerst, abgeleitet aus den Leitprinzipien und der Ausfallanalyse. Offene Werte (Grenzwerte, Zeiten) verweisen hierher in open_questions.
- [ ] **D2 · Grundentscheidungen** als Vorschlag mit E-Nummer in [decisions](decisions.md):
  - Framework und Build-Werkzeug der Firmware (für Matter spricht viel für ESP-IDF mit esp-matter, zu prüfen) und des Watchdogs
  - Backend-Dienst (siehe „Plattform“ oben)
  - Web-Framework
  - wie getestet wird
- [ ] **D3 · Repo für Claude Code einrichten:**
  - ein eigener Hauptordner für den Code, nicht unter `software/` (E128, V83, Name hier festlegen), darin `firmware/`, `watchdog/`, `backend/`, `web/`, `shared/`, jeweils mit eigener `CLAUDE.md` (Befehle für Bauen, Testen, Flashen, Link auf das Konzept unter `software/`)
  - path-scoped Rules unter `.claude/rules/`, z. B. die Sicherheitsregeln für alles unter `firmware/` und `watchdog/`
  - ein Hook, der nach jeder Änderung an der Verbindungstabelle `build.py` ausführt
  - wenige eigene Skills, z. B. „Entscheidung eintragen“ und „Sicherheitsprüfung gegen die Leitprinzipien“
  - ein Review-Subagent ohne Vorwissen, der den „zweiten Blick von außen“ zur Routine macht
- [ ] **D4 · Gerüst zum Prüfen:**
  - Logik (Regelung, Alarmstufen, Zustandsautomaten) getrennt von der Hardware, mit Unit-Tests auf dem Rechner
  - ein festes Format für die Ausgaben auf der seriellen Konsole, damit Claude sie am Breadboard lesen kann
  - CI auf GitHub, die bei jedem PR baut und testet
  - die Nachrichtenformate in `shared/` als Schema, bevor Gerät, Backend und Web-App sie einzeln erfinden
- [ ] **Offen:** Darf ein reiner Hardware-Test am Breadboard vor Teil D laufen, z. B. das Display mit einem Beispielprogramm der Bibliothek, das nicht ins Repo kommt? Dann muss das Breadboard nicht auf den Umbau warten.

## Früh am Prototyp testen

Diese Punkte entscheiden, ob Annahmen tragen. Lieber früh mit minimalem Aufbau prüfen:

- [ ] **Leckagesensor mit Osmosewasser und Kondensat:** Löst der Adafruit 4965 bei einem Tropfen aus dem RO-Tank sicher aus? Das Datenblatt nennt keine Schwelle (E79). **Dabei die Spannung an GPB2 messen** (S4-09): trocken unter 0,66 V, nass über 2,64 V, auch bei einem einzelnen Tropfen, nicht nur mit dem nassen Finger ([Verbindungstabelle](../hardware/connection_table.md), F12, [Ausfallanalyse](../hardware/failure_analysis.md), FF15). Was bei Nichterfüllen geschieht, erst nach der Messung entscheiden (E104).
- [ ] Sensor in Apple Home als zuverlässiger Auslöser für die Steckdosen-Automation.
- [ ] Feuert „Beim Aufwachen“ auch bei manuell beendetem Schlafmodus?
- [ ] Wie schnell und zuverlässig reagiert die Kette Aufwachen → „Tag beginnt“ → Licht in der Praxis?
- [ ] Web-Push auf iPhone und iPad über die Home-Bildschirm-Web-App: Zuverlässigkeit im Alltag.
- [ ] Rückweg „Gesehen“ aus der Web-App bis zum Gerät (für die Eskalation).
- [ ] Einrichtung einmal durchspielen: Speicher per USB löschen, mit der Home-App neu koppeln (WLAN kommt dabei mit). So sieht später auch ein WLAN-Wechsel aus ([apple_home](../software/apple_home.md)).
- [ ] Helligkeit der Matrix auf kleinster Stufe im dunklen Schlafzimmer.
- [ ] LED-Matrix nach Ankunft: HUB75-Signalzuordnung (A–D → Zeilentreiber, oder Binäradresse laut Hersteller-Mail? Widerspruch und Fragen in [led_matrix](../hardware/display_and_controls/led_matrix.md), vom Hersteller kommt nichts mehr), Stromaufnahme, Pixel-Zuordnung, Flackern bei laufendem WLAN. Vollständige Prüfliste in [led_matrix](../hardware/display_and_controls/led_matrix.md). Das Datenblatt des Spaltentreibers DP5125D (Rev 1.2, PDF) liegt beim Nutzer, im Repo nur noch im Tag `stand-2026-10-26` ([led_matrix](../hardware/display_and_controls/led_matrix.md), „Quellen“).
- [ ] Encoder-Bedienung im Halbschlaf: Klappt Quittieren mit Drehen und Drücken (E62), ohne Licht und ohne Brille?
- [ ] Encoder-Bedienung blind: Findet man über Anschläge und Rasten zuverlässig Menü und „Zurück“ (E60)? Fehlt ein Notausgang per langem Druck (V42)?
- [ ] Drehrichtung beim Encoder oben (E67): Von oben gesehen läuft beim Drehen im Uhrzeigersinn die Vorderkante nach links. Bedeutet „im Uhrzeigersinn“ trotzdem intuitiv „weiter, nach rechts“ (wie beim Lautstärkeknopf), auch wenn man mit einem Finger an der Vorderkante dreht? Beide Varianten am Klick-Prototyp oder am Breadboard ausprobieren ([16](../archive/16_vorbilder_drehbedienung.md)). Beim E33 kommt im Uhrzeigersinn A vor B ([encoder](../hardware/display_and_controls/encoder.md)), die Zuordnung in der Firmware also umschaltbar halten.
- [ ] Lesbarkeit der Button-Labels und der Fokusmarkierung auf der Matrix aus 1–2 m Abstand.
- [ ] Beide DS18B20 vor dem Einbau mit einem Referenzthermometer vergleichen (Fälschungen, [temperature](../hardware/sensors/temperature.md)). Montageorte festlegen: zwei verschiedene Stellen, beide unter dem ATO-Startpunkt (E70).
- [ ] Verhalten der ESP32-Pins beim Booten mit den gewählten Pins (Oszilloskop oder LED). Zuordnung in der [Verbindungstabelle](../hardware/connection_table.md) (E89).
- [ ] DevKitC beim Auspacken: Revision v1.0 oder v1.1? Bei v1.0 sitzt die RGB-LED an GPIO48 statt GPIO38, dann tauschen die beiden die Rollen (E89). Seit E118 außerdem: Nachbau N16R8, keine mit „V“ (dort laufen GPIO47/48 mit 1,8 V), dazu die Prüfpunkte für den Nachbau und die Antenne in der [Verbindungstabelle](../hardware/connection_table.md), Baugruppe C.
- [ ] Matrix-Test: Braucht der Zeilentreiber RT5960 wirklich nur drei Adressleitungen (E108)? Welche drei? Sonst die vierte auf GPIO38 ([Verbindungstabelle](../hardware/connection_table.md), D10), dann die RGB-LED des Boards abkleben, nichts auftrennen. Die Mail des Herstellers nennt vier ([led_matrix](../hardware/display_and_controls/led_matrix.md)). Klärt der Display-Test (Prio 1) mit dem ESP32, ein Test mit dem Leonardo ist dafür nicht nötig. Für die Bestellung egal.
- [ ] **Wasser als Leiter:** Bevor die Teile dauerhaft ins Becken kommen, den Widerstand zwischen Beckenwasser und GND messen, Teil für Teil: Temperaturfühler, Füllstandssensoren, Umwälzpumpe, **Mistflow** (Wassersensor und Schwingplatte liegen im Wasser), **Heizer**, später EC-Sonde. Kein Teil darf eine leitende Verbindung zu GND haben ([Verbindungstabelle](../hardware/connection_table.md), Netze). Gleichstrom durchs Wasser würde Schalter überbrücken und mit der Zeit Metall aus Hülsen und Kontakten lösen, darauf reagieren Garnelen empfindlich (ergänzt im Review von PR #20, 29.10.2026).
- [ ] **Strommessung (E109):** üblicher Strom von Nebler und Umwälzpumpe. Wie ändert er sich, wenn der Mistflow trocken abschaltet, die Pumpe blockiert oder Luft zieht? Daraus die Grenzen für den Alarm.
- [ ] Jedes D4184-Modul vor dem Einbau: Bauform mit zwei MOSFETs ohne Optokoppler? Widerstand TRIG–GND ohne Strom messen (zeigt, ob ein Pull-down auf dem Modul sitzt). Nach dem Einbau der Umwälzpumpe: Spannung an TRIG über 3 V, wenn die Pumpe läuft (E94, E95).
- [ ] **Jedes D4184-Modul unter Last, vor dem Einbau:** TRIG an 3,3 V vom ESP32 oder MCP23017, nicht von einem 5-V-Arduino. Beim Test außerhalb des Geräts VIN− mit GND des ESP32 verbinden, im Gerät läuft die Steuerleitung einadrig (E122). Daran die Last, die das Modul später schaltet (CO2-Ventil, Boost mit Mistflow), oder eine mit ähnlichem Strom. Spannung zwischen OUT− und VIN− messen: Unter 0,1 V ist gut, das Modul bleibt kühl. Dann TRIG an GND: Die Last muss aus sein. Fällt ein Modul durch, ein Reservemodul nehmen (8er-Pack, [Bestellliste](../hardware/order_list.md)). Grund: Laut Bewertungen bei Amazon schalten die Module an 3,3 V nicht voll durch, und nach den Datenblättern bleibt im ungünstigsten Fall kein Abstand zur Schaltschwelle ([Archiv](../archive/15_review_protokoll.md#funde-aus-der-bestellung-30102026), „Funde aus der Bestellung“). Für Heizer und Peltier (Prio 6) gilt dasselbe mit ihrem höheren Strom, siehe „D4184 des Peltier in Stufe 3“ oben.
- [ ] **Freilaufdiode an der Umwälzpumpe?** Die D4184-Module haben keine auf der Platine. Beim CO2-Ventil ist sie vorgesehen (D4, E84), bei der Umwälzpumpe nicht. Kleine 5-V-Tauchpumpen haben meist einen bürstenlosen Motor mit eigener Elektronik, dann braucht es keine. Am Teil oder beim Händler klären, sonst eine Diode parallel zur Pumpe ergänzen (Kathode an Plus, wie D4). Für die Bestellung egal: Von den 1N5819 bleiben vier übrig.
- [ ] Leckagesensor Adafruit 4965 ohne Strom: Widerstand S–GND messen. Zieht er trocken nur schwach nach GND (über ca. 10 kΩ), gewinnt der interne Pull-up des MCP23017, und das Gerät meldet dauernd Leck. Dann Pull-up aus und die Kabelbruch-Erkennung aus E79 aufgeben (F12).
- [ ] DFR0523 an 3,3 V: Erkennt der Treiber das Servo-Signal sicher? Sonst einen BC547 mit Pull-up auf die geschaltete 6-V-Leitung der Pumpe davorsetzen (Signal dann invertiert, G23).
- [ ] Füllstandssensor abziehen: Meldet das Gerät „nass“ (E92)?
- [ ] Selbsttest des Hauptschalters (E101) mit absichtlichen Fehlern: nacheinander Q2 und Q3 mit einem Draht von Kollektor nach Emitter überbrücken, R1 ablöten. Erkennt die Firmware jeden Fall?
- [ ] Obergrenze (E105) mit warmem Wasser durchspielen, z. B. den Fühler in eine Tasse mit 28 °C hängen: Geht der Hauptschalter aus, ist der Heizer gesperrt, läuft der Nebler danach wieder? Kommt der Hauptschalter nach einer Stunde zurück, wenn die Tasse warm bleibt?
- [ ] CO2-Rückmeldung (E102): Ventilkabel abziehen, während das Ventil zu sein soll. Meldet das Gerät den Fehler und schaltet den Hauptschalter ab?
- [ ] Kurzschluss an einem Abgang nach außen (E103), z. B. Pumpenkabel und Matrix-Stromkabel nacheinander über eine kleine Last kurzschließen: Lösen F7 und F8 (flink) aus, und laufen ESP32 und Alarm danach weiter, notfalls nach einem Neustart? Ob F8 auslöst, hängt davon ab, wie viel Strom der 5-V-Wandler bei einem Kurzschluss liefert. Das steht nicht im Datenblatt. Geht der Wandler stattdessen in einen Hiccup-Betrieb mit wenig mittlerem Strom, löst die Sicherung womöglich nie aus, und der 5-V-Kreis bricht immer wieder ein: ESP32, Watchdog und Piezo sind aus, im Gerät merkt es niemand, nur der Wächter in der Cloud. Was dann zu tun ist (Plan B), erst nach dem Test entscheiden (S4-02, E104).
- [ ] I²C-Bus absichtlich blockieren (SDA am Kabel zum Lichtsensor kurz nach GND ziehen): Läuft der Ablauf MA1 wie beschrieben ([Ausfallanalyse](../hardware/failure_analysis.md))?
- [ ] Netzteil einschalten, dann erst den Stecker ins Gerät: Bleibt der Hauptschalter dabei aus (Spannung an `+12V_SW` mit dem Oszilloskop oder einer LED mit Vorwiderstand, E87)?
- [ ] EZO-EC: vom UART- in den I²C-Modus umstellen (Anleitung von Atlas), Adresse 0x64 prüfen.
- [ ] CO2-Menge einstellen: einmal einen Tagesverlauf mit dem pH-Handmessgerät aufnehmen (vor CO2-Start, in der ersten Stunde alle 15 min, mittags, abends). Zeigt auch, wie schnell das CO2 nach dem Start ansteigt.
- [ ] CO2-Nadelventil: Welche Einstellung ist auch im Dauerbetrieb unbedenklich?
- [ ] CO2-Set nach Ankunft: Prüfliste in [co2](../hardware/actuators/co2.md) (Hohlstecker, Polarität, Spulenstrom, Dichtigkeit). Das Set ist da (vom Nutzer nachgesehen am 01.11.2026).
- [ ] Optische Füllstandssensoren: Schalten sie zuverlässig bei Beckenlicht an und aus, bei laufendem Nebler (Kondensat) und bei Wellen der Umwälzpumpe?
- [ ] Volumen zwischen den Füllstandssensoren einmal von Hand mit Messbecher bestimmen (gerechnet 180 ml, mit Einbauten eher 120–150 ml).
- [ ] DFR0523: Was tut der Treiber, wenn das Servo-Signal ausfällt oder der ESP32 bootet? Stoppt er sicher?
- [ ] DFR0523: Lautstärke im Schlafzimmer bei langsamster Einstellung, mit und ohne Entkopplung.
- [ ] DFR0523: Löst der Anlaufstrom einen Spannungseinbruch am ESP32 aus (Elko ausreichend)?
- [ ] **Pull-ups am zweiten I²C-Bus:** alle Module gesteckt, stromlos, Widerstand SDA → `+3V3` messen. Unter ca. 2 kΩ bleiben R73 und R74 weg ([Verbindungstabelle](../hardware/connection_table.md), C07, Prüfpunkt aus „Offene Prüfungen für die neu gewählten Teile“ im [Archiv](../archive/15_review_protokoll.md#offene-prüfungen-für-die-neu-gewählten-teile-28102026)).
- [ ] **F7 und der Anlaufstrom der Umwälzpumpe** (S4-11): die Pumpe am Breadboard ca. 50-mal ein- und ausschalten. Hält die flinke 1-A-Sicherung, ohne dass sie mit der Zeit beim Einschalten auslöst ([Verbindungstabelle](../hardware/connection_table.md), G14, [Ausfallanalyse](../hardware/failure_analysis.md), FG24)?
- [ ] **Matrix bei hängender Firmware** (aus [device_use](../ux_design/device_use.md)): Firmware absichtlich anhalten. Läuft die Ausgabe per DMA weiter (eingefrorenes Bild), oder bleibt eine Zeile mit vollem Strom stehen? Wie lange, bis ein Watchdog eingreift (ESP-IDF oder ATtiny nach ca. 30 s, E111, [Ausfallanalyse](../hardware/failure_analysis.md), FD02)?
- [ ] Umwälzpumpe (E58): Läuft sie beim Booten, bei gehaltenem Reset des MCP23017 und bei abgezogenem Steuersignal sicher an (Pull-up wirkt)? Springt sie nach der Wartung zuverlässig wieder an, auch wenn nach einem Wasserwechsel Luft im Pumpenkopf ist?
- [ ] Drop-in-Tank: Erst den unveränderten Krups-Tank auf der Basis testen. Dann den Eigenbau oft blind abheben und einsetzen: Trifft er den Dorn ohne Verkanten, bleibt alles trocken?
- [ ] Drop-in-Tank: Klebestelle Flansch ⟷ Acryl über Wochen dicht? (Gefüllt stehen lassen, Küchenpapier darunter.)
- [ ] Saugen DFR0523 und Dünger-Pumpe zuverlässig durch Bodenventil und Sieb an?
- [ ] Hält die Pumpe im Stillstand dicht, auch wenn Heberwirkung anliegt?
- [ ] Mistflow: Wie stark erwärmt eine Nebelsession das Wasser? (Die Strommessung entfällt, alles ist auf die vollen 1 A ausgelegt, E73.)
- [ ] JYC-D1022: Reicht die Förderung für eine halb gefüllte Kaskadenrinne (Voraussetzung für den Mistflow)?
- [ ] Mistflow: Wie stark ändert sich die Nebelmenge über den Hub zwischen den Füllstandssensoren (ca. 3 mm)?
- [ ] AQ-75C nach Ankunft: erst original betreiben (Kühlleistung, Lautstärke, Strom, **Laufzeit pro Kühlzyklus an einem warmen Tag** als Referenz), dann öffnen. Prüfliste in [cooling](../hardware/actuators/cooling.md).
- [ ] CO2-Ventil: Spulenstrom messen, danach F6 ggf. von 2 auf 1 A senken.
- [ ] Watchdog: ESP32 absichtlich einfrieren. Öffnet der Hauptschalter? Startet der ESP32 neu? Gibt er erst nach dem ersten Lebenszeichen wieder frei?
- [ ] Watchdog: ATtiny stromlos oder herausgezogen. Ist der Hauptschalter aus? Läuft der ESP32 weiter (hängt nicht im Reset), und zeigt er die Sperre an (E74, E75)?
- [ ] Watchdog: Nur den Regler des ATtiny abziehen, der ESP32 läuft und schickt Lebenszeichen. Bleibt der ATtiny aus (keine Rückwärts-Speisung)?
- [ ] Watchdog: Versorgung des ATtiny am Labornetzteil langsam absenken. Geht er unter 2,7 V in Reset, und ist der Hauptschalter dabei durchgehend aus?
- [ ] Watchdog: Neustart-Sperre nach N Eingriffen auslösen und am Encoder wieder aufheben.
- [ ] Watchdog: Sperre auslösen, Stecker ziehen, wieder einstecken. Ist die Sperre noch da, und zeigt das Gerät sie an (E75)?
- [ ] Watchdog: ESP32 neu starten oder MCP23017 im Reset halten. Bleibt die Sperre bestehen (kein versehentliches Freigabe-Muster)?
- [ ] Bootzeit des ESP32 messen, normal und nach einem Firmware-Update, und mit der Schonfrist des Watchdogs vergleichen.
- [ ] Watchdog (E111): Lebenszeichen kurz aussetzen (unter 30 s). Ist die Freigabe sofort weg, kommt sie ohne Neustart wieder, und zählt der Zähler mit? Länger als 30 s: Startet der ESP32 neu?
- [ ] Firmware-Update mit absichtlich hängender Testfirmware: Läuft nach ca. 30 s wieder die alte (Rollback, E111)?
- [ ] Watchdog (E111): Während eines Firmware-Updates die längste Pause der Regelung messen (Abstand der Lebenszeichen). Sie muss deutlich unter den 3 s liegen, ab denen die Freigabe wegfällt. Sonst die Firmware ändern (Speicher in kleineren Stücken schreiben), nicht die Wartezeit.
- [ ] Hauptschalter SUP53P06-20-E3 (E112, ohne Kühlkörper) im geschlossenen Gehäuse: Wie warm wird er? Bei Prio 4 mit allen Lasten messen (bis ca. 5 A, erwartet ca. 40 K über der Gehäuseluft). Für 8–10 A siehe „Hauptschalter vor Prio 6“. Dabei die Pinbelegung am Teil bestätigen (1 Gate, 2 Drain mit Fahne, 3 Source). Vorher stand hier der IPP120P04P4L-03 (E77, erwartet 20–30 K bei 8–10 A).
- [ ] Hauptschalter einschalten mit allen Lasten dran: Bleibt das Netzteil an, oder geht es wegen des Einschaltstroms kurz aus? Einschaltflanke danach einstellen.
- [ ] Kurzschluss hinter dem Hauptschalter simulieren (z. B. mit einer kleinen Sicherung als Testlast): Startet das Gerät neu, erkennt die Firmware die Schleife und sperrt sie nach N Versuchen?

- [ ] **Zweiter Blick auf die Ausfallanalyse** (Vorschläge oben unter „Review“, Funde AA-… im [Archiv](../archive/15_review_protokoll.md#zweiter-blick-auf-die-ausfallanalyse-31102026)), Messungen:
  - **Netzteil allein gegen Sicherung** (AA-01): ohne Gerät, in einer Ader ein Sicherungshalter mit 2 A T, dann 4 A T. Den Ausgang mit einem kurzen Draht kurzschließen, erst dann das Netzteil einschalten, nur wenige Sekunden. Brennt die Sicherung, ist alles gut. Tickert das Netzteil ohne Durchbrennen, gilt AA-01.
  - **Steuer-GND der D4184** (AA-02): Widerstand zwischen GND-Klemme des Steuereingangs und Signalmasse. Es darf nur der Weg über den Sternpunkt bestehen.
  - **Q1, Q9, Q11 eingeschaltet** (AA-03): Ugs (Q1 −9,6 bis −10,3 V, Q9/Q11 ca. −5,5 V) und Uds unter Last (Q1 bei 4,7 A unter ca. 0,15 V). Fängt auch einen verdrehten BC547 oder einen falschen R2 ab.
  - **Q1 nach 20 Abschaltungen durch den Watchdog** (AA-04), während Nebler und eine Pumpe laufen: Temperatur der Fahne. Wenn möglich Drain-Flanke mit dem Oszilloskop.
  - **Selbsttest nach einem Update über WLAN** (AA-05): Laufen Schritte 1 und 2? Zusammen mit „Q3 mit Draht überbrücken“ oben: Wird die Brücke auch nach einem Software-Neustart erkannt?
  - **Reset über Q4** (AA-06): Vermerk in NVS, Lebenszeichen länger als 30 s anhalten. Ist der Vermerk nach dem Neustart noch da?
  - **GPB6 mit abgelötetem R63** (AA-07): Laufen die Lasten weiter, und kommt der richtige Alarm?
  - **ESP32 einfrieren, während Matrix und Piezo laufen** (AA-08): Löst der Watchdog trotzdem aus? Ist auf dem Nachbau ein 32-kHz-Quarz an GPIO15/16 bestückt?
  - **Absichtlicher Panic** (AA-09): Hält der ESP32 an, nimmt der Watchdog nach 3 s die Freigabe weg, startet er nach 30 s neu, zählt er?
  - **3,3-V-Regler des Nachbaus** (AA-10): Temperatur nach 1 h WLAN-Dauerbetrieb im geschlossenen Gehäuse.
  - **I²C-Fehler auf Bus 2** (AA-11): 1 h mit viel Bewegung auf der Matrix, einer Nebelsession und WLAN-Last, dabei Fehler auf Bus 2 und CRC-Fehler der DS18B20 zählen.
  - **HUB75-Kabel ab, dann einschalten** (AA-12): Bleibt das Panel dunkel?
  - **Füllstandssensor nur ohne VCC** (AA-13): Was lesen GPB0/GPB1?
  - **INA219-Stiftleiste** (AA-14): Pinfolge am Teil ablesen, Durchgang VIN+/VIN− gegen SDA, SCL und VCC prüfen.
  - **Ruhestrom durch U13 bei ausgeschaltetem Nebler** (AA-15) und Busspannung von U13 im Normalbetrieb: Grundlage für die Schwellen in AA-03 und AA-15.
  - **Gehäuseluft und Feuchte** (AA-16, AA-17): einfaches Thermometer und Hygrometer über einen CO2-Tag mit Nebelsessions, Deckel zu.

## Ideen für später

- **Eskalation an eine Vertretung:** Wird ein Alarm im Urlaub nicht innerhalb von z. B. 30 Minuten quittiert, geht er an jemanden mit Schlüssel. Für ein Produkt ein echtes Alleinstellungsmerkmal.
- **Native iOS-App:** Mitteilungen mit Knöpfen (Gesehen, Erledigt, Wartung starten), Widgets, Live-Aktivität mit Wartungs-Countdown auf dem Sperrbildschirm, Kurzbefehle-Integration.
- **Zweiter Mikrocontroller (Sicherheitsstufe B)** mit eigenen Sensoren und Grenzwerten, falls der eigenen Firmware nicht genug vertraut wird.
- **Externer Wächter** (z. B. Healthchecks.io) für Unabhängigkeit vom eigenen Backend.
- **Apple-Home-Leckagesensor unter dem Becken** als zusätzlicher, backend-unabhängiger Benachrichtigungsweg, siehe [apple_home](../software/apple_home.md).
- **Wasserwechsel-Erinnerung nach Bedarf** statt nach Kalender (Leitwerttrend).
- **Gelernte Verdunstung** pro Jahreszeit als Basis für Leck- und Verstopfungserkennung.
- **Sounddesign** für den Tongeber: Navigationstöne (Raste, Anschlag, Klick beim Auslösen, E66), Bestätigung, Startton, Vorwarnton vor dem Ende der Wartung, klar abgegrenzter Alarmton. Idee: Vorwärts und Zurück mit steigendem bzw. fallendem Zweiklang unterscheiden.
- **Icon-Sprache** für die Matrix.
- **Produktgedanke:** Matter-Zertifizierung, Onboarding ohne Router-Konfiguration, Mehrbecken-Unterstützung. Dann bräuchte es auch Pairing und Kontoverknüpfung für andere Nutzer (heute bewusst weggelassen, V36).
- **Vom Apple-Schlafplan die Weckzeit vorab lesen**, um CO2 rechtzeitig vor dem Licht zu starten. Niedrige Priorität: Für den Start reicht CO2 mit dem Tagesbeginn (siehe oben).
- **Laststrom-Diagnose** über einen Stromsensor hinter dem Hauptschalter („Heizung an, aber kein Strom“). Wäre mit einem „intelligenten“ High-side-Schalter eingebaut gewesen (V30).
