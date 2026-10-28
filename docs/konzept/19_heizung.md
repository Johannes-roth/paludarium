# 19 · Heizung

*Stand: 28. Oktober 2026. Ein D4184 für beide Heizer (E97). Vorher 27.10.: Neu angelegt: Der Heizer bekommt eine eigene Datei. Inhalt aus 02 (Bauteil, Einbau, Sicherheit) und 10 (Recherche, Wärmeabschätzung) hierher verschoben, mitgeliefertes Netzteil ergänzt. Verwechslungsschutz durch Beschriftung (E80).*

Hier steht alles zum Heizer: gewähltes Modell, Einbau, Sicherheit, Wärmebedarf und die Recherche dahinter. **Woanders stehen:** Strom, Sicherung F3 und Pins in [02](02_hardware.md) (Gesamtsystem), die Regelung und Verriegelungen in [03](03_firmware_und_betrieb.md), das Heizen per Peltier in [10](10_aktorik.md#heizen-durch-umpolen), die Reihenfolge der Umsetzung im Stufenplan in [18](18_projektplan.md). Heizen und Kühlen bleiben in getrennten Dateien.

## Gewählter Heizer

E71. Noch nicht bestellt: Die Temperatur kommt laut Projektplan zuletzt, in Stufen ([18](18_projektplan.md)).

**Ziel:** 1–2× **Nissō NEW Protect Auto Super Mini 20 W** (Marukan Nissō, Modell NHA-110) oder das offenbar baugleiche Modell von **MINEHO** (ebenfalls 12 V / 20 W, gleiche Werbeaussagen; dass es dasselbe Gerät ist, ist eine Vermutung). Ein fertiger Aquarienheizer, der direkt mit 12 V läuft.

| Eigenschaft | Wert |
|---|---|
| Spannung | **12 V DC** |
| Leistung | 20 W, also ca. 1,7 A |
| Thermostat | **fest 26 °C ± 2,5 °C**, nicht einstellbar, keine Anzeige |
| Ausgelegt für | bis ca. 8 L (Hersteller) |
| Maße | 130 × 40 × 16 mm (laut Angebot; die Herstellerseite nennt 25 × 16 × 130 mm) |
| Material | Keramik-Heizelement, Gehäuse aus ABS |
| Bezug | Nissō nur in Japan (z. B. Monotaro, Rakuten, ca. 4.000 ¥), MINEHO nur in den USA (eBay, ca. 25 $). Dazu Versand und 19 % Einfuhrumsatzsteuer |
| Anschluss | 12-V-Hohlstecker Mitte Plus, Maß offen (siehe „Mitgeliefertes Netzteil“) |
| Nicht belegt | Trockenlaufschutz, Kabellänge |

**Einbauort:** im Durchgang unten zwischen Filterkammer 1 und 2, gemessen **200 × 75 × 60 mm**. Zwei Heizer passen übereinander (2 × 16 mm). Durch diesen Durchgang fließt das Wasser von K1 nach K2, er darf also nicht zugestellt werden. Der Heizer muss von oben durch den Schacht eingeführt werden, dessen Maße noch offen sind ([08](08_offene_fragen_und_ideen.md)).

**Elektrisch:** eigenes D4184-Modul, 5-A-Sicherung (F3), gleiche Hysterese-Logik wie beim Peltier. Zwei Heizer ziehen zusammen 3,3 A. Beide hängen an **einem gemeinsamen D4184** mit je einer eigenen Ausgangsbuchse (E97). Leitungen in der [Verbindungstabelle](../../hardware/verbindungstabelle.md), Baugruppe G.

**Warum ein Fertigheizer** (E71):
- **Keine selbst gebaute Abdichtung.** Eine Tauchhülse mit Epoxid oder Kabelverschraubung ist ein Leckagerisiko (V51).
- **Eigener Thermostat als grobe zweite Grenze** gegen zu warmes Wasser, unabhängig von unserer Firmware. Die Solltemperatur von ca. 22 °C liegt darunter, er stört die Regelung also nicht.
- **Fester Wert:** Wir schalten den Heizer ständig ein und aus. Ein einstellbarer Heizer müsste sich den Sollwert ohne Strom merken, beim festen Wert gibt es nichts zu vergessen.
- **Keine Anzeige** (Calm Tech), flach, passt in den Durchgang.

**Rollen:** Der Heizer ist der primäre Winterheizer (lautlos, der Lüfter muss nicht laufen). Peltier-Heizen bleibt Backup-Pfad. In welcher Reihenfolge das eingebaut wird und ob Peltier-Heizen den Heizer später ersetzt, regelt der Stufenplan ([18](18_projektplan.md)).

**Sicherheitsauflagen:**
1. **Betrieb nur unter Wasser.** In Software gekoppelt: Heizung nur frei, wenn der Wasserstand „OK“ meldet. Ob der Heizer selbst einen Trockenlaufschutz hat, ist nicht belegt. Der Hersteller wirbt damit, dass sich Papier daran nicht entzündet. Das spricht für eine niedrige Oberflächentemperatur, ist aber kein Nachweis.
2. **Position in der Strömung** der Umwälzpumpe, damit die Wärme verteilt wird. Die Temperaturfühler nicht direkt daneben ([09](09_sensorik.md)).
3. **Kein Kontakt zum Glas.** Laut Hersteller des Beckens können punktuelle Hitze und schnelle Temperaturwechsel das Glas springen lassen ([12](12_bestand_dooa.md)).
4. **Solltemperatur deutlich unter 23,5 °C**, sonst schaltet der eigene Thermostat ab (Toleranz ± 2,5 °C), siehe [03](03_firmware_und_betrieb.md).
5. **Grenze des eigenen Thermostats:** Im ungünstigsten Fall greift er erst bei 28,5 °C. Für die Caridina ist das schon gefährlich warm. Er ist eine Notbremse, kein Ersatz für die eigene Regelung.

**Wie viel Leistung?** Grob geschätzt braucht das Becken dauerhaft ca. 10–13 W, die Spanne reicht von 8 bis 25 W (Rechnung [unten](#wärmebedarf-abschätzung)). Ein Heizer reicht vermutlich, zwei bringen Reserve für Wasserwechsel und kalte Nächte. Das klärt Stufe 1 des Stufenplans.

## Mitgeliefertes Netzteil

Laut Foto des Typenschilds ([`quellen/nisso_netzteil_typenschild.png`](../quellen/nisso_netzteil_typenschild.png)), Vertrieb Marukan Nissō:

| Eigenschaft | Wert |
|---|---|
| Modell | XY-1202000-P (Xing Yuan Electronics) |
| Eingang | 100–240 V, 50/60 Hz, 0,6 A |
| Ausgang | **12 V DC, 2,0 A**, Hohlstecker **Mitte Plus** |
| Sonstiges | Prüfzeichen PSE (Japan) und TÜV SÜD, IP20, bis 40 °C Umgebung, Netzstecker Typ A (Japan/USA) |

**Was das bedeutet:**
- **Bestätigt 12 V Gleichspannung.** Das Gerät versorgt den Heizer direkt, das Netzteil wird nicht verwendet (wie beim Mistflow und beim AQ-75C).
- **2 A ist die Belastbarkeit des Netzteils, nicht der Verbrauch des Heizers.** 20 W bei 12 V sind ca. 1,7 A, das Netzteil hat also rund 20 % Reserve. Vermutlich auch für einen kurzen Einschaltstrom, falls das Keramikelement kalt etwas mehr zieht. An F3 (5 A, träge) ändert das nichts, auch nicht mit zwei Heizern.
- **Hohlstecker Mitte Plus:** Das Maß (5,5 × 2,1 oder 5,5 × 2,5 mm) ist noch offen ([08](08_offene_fragen_und_ideen.md)). Wie beim CO2-Ventil endet der Heizer also in einem 12-V-Hohlstecker. **Verwechslungsschutz durch Beschriftung (E80):** Vertauscht würde das CO2-Ventil öffnen, sobald geheizt wird, auch nachts, und der Heizer liefe nach dem CO2-Zeitplan ([02](02_hardware.md)).
- **100–240 V:** Mit einem Reiseadapter für Typ A läuft das Netzteil auch in Deutschland. Damit lässt sich ein Heizer nach der Ankunft vorab allein testen, z. B. in einem Eimer mit Thermometer, wo sein Thermostat wirklich abschaltet. Das Netzteil (IP20) dabei vom Wasser fernhalten. Am Becken mit Garnelen ist das kein Dauerbetrieb: Allein heizt der Heizer auf seine 26 °C.

## Anforderung

- **12 V** (unser Netzteil), zusammen ca. 20–40 W.
- **Passt in den Durchgang** zwischen Filterkammer 1 und 2 (gemessen 200 × 75 × 60 mm) und lässt sich von oben durch den Schacht einführen.
- **Für Dauerbetrieb unter Wasser gemacht.** Keine selbst gebaute Hülse oder Abdichtung (V51).
- **Nur garnelenverträgliche Materialien im Wasser:** Edelstahl (316 besser als 304), Glas, Silikon, PTFE, Kunststoffe für Aquarien. **Kein Kupfer, Messing oder Nickel.**

## Wärmebedarf (Abschätzung)

Bisher gab es keine Rechnung, die 30 W der früheren Heizpatrone waren gesetzt. Grobe Abschätzung für Wasser 22 °C bei ca. 18 °C Raumtemperatur (4 °C Unterschied):

| Posten | Rechnung | Ergebnis |
|---|---|---|
| Verlust über Glas und nasse Außenflächen | ca. 0,15 m² × ca. 8 W pro m² und Grad × 4 °C | ca. 5 W |
| **Verdunstung** | Annahme 285 ml pro Tag ([10](10_aktorik.md#ato-pumpe-nachfüllen), noch nicht gemessen). Jedes verdunstete Gramm nimmt ca. 2,45 kJ mit | ca. 8 W |
| Abwärme der Umwälzpumpe | 1–3 W landen im Wasser | ca. −2 W |
| **Bedarf im Dauerbetrieb** | | **ca. 10–13 W**, realistische Spanne 8–25 W |

- **Verdunstung ist der größte Posten.** Die Kaskade über die nassen Matten und der Nebler treiben sie hoch. Ein geschlossenes Würfelbecken mit 8 L verliert deutlich weniger.
- **Das gleicht sich aus:** Der Nissō ist für 26 °C gebaut, seine Angabe „bis ca. 8 L“ gilt vermutlich für 8–10 °C über Raumtemperatur. Wir brauchen nur ca. 4 °C, und der Wärmeverlust wächst ungefähr mit diesem Unterschied. Ein Heizer mit 20 W hat damit grob die doppelte Reserve.
- **Knapp wird es nach dem Wasserwechsel:** 2,5 L Leitungswasser mit 15 °C bringen ein Defizit von ca. 73 kJ. Mit einem Heizer bleiben nach Abzug der Verluste ca. 8 W übrig, das Aufholen dauert etwa 2,5 Stunden. Mit zwei Heizern etwa 45 Minuten.
- **Und in kalten Nächten:** Bei 15 °C im Raum (z. B. Fenster offen) steigt der Bedarf auf ca. 18–20 W. Ein Heizer läuft dann an der Grenze.
- **Messen statt rechnen:** Stufe 1 des Stufenplans ([18](18_projektplan.md)) prüft die Leistung mit einem günstigen 20-W-Heizer. Später schreibt die Firmware die Einschaltdauer mit ([03](03_firmware_und_betrieb.md)): Läuft ein 20-W-Heizer die Hälfte der Zeit, verliert das Becken 10 W.

## Fertige Heizer mit Kleinspannung

Echte Kleinspannungs-Heizer aus der Aquaristik sind selten. Fast alle kleinen Heizer laufen mit Netzspannung.

| Modell | Spannung | Leistung | Thermostat | Bewertung |
|---|---|---|---|---|
| **Nissō NEW Protect Auto Super Mini** (NHA-110, Marukan Nissō) | 12 V DC | 20 W | fest 26 °C ± 2,5 °C | **Gewählt (E71).** Keramik, ABS, für bis ca. 8 L. Nur in Japan erhältlich, ca. 4.000 ¥ |
| **MINEHO** 12-V-Heizer | 12 V DC | 20 W | ? | Gleiche Werbeaussagen wie der Nissō („Papier entzündet sich nicht“), vermutlich baugleich. Nur in den USA (eBay, ca. 25 $) |
| Nissō Micro Disc Heater (2017) | „DC“, Spannung unbekannt | 10 / 20 W | fest 26 °C | Keramikscheibe statt Stab. Ob es ihn noch gibt, ist unklar |
| Aqua Medic Micro Heater | 5 V USB | 10 W | einstellbar 18–34 °C | In Deutschland erhältlich. Laut Anleitung misst der eingebaute Fühler ungenau. Ob er den Sollwert ohne Strom behält, ist unbekannt |
| Buce Plant Micro Aquarium Heater | 5 V USB | 10 / 20 W | einstellbar | Sieht dem Aqua Medic sehr ähnlich, USA. Kunden berichten: schwach, Anzeige ungenau, bleibt manchmal hängen |
| Castle Dawn USB Heater | 5 V USB | 15 W | fest 26 °C | Braucht 3 A am USB-Anschluss, Großbritannien |
| YukiHalu und Noname-Modelle | 5 V USB | 10 W | einstellbar | Behält laut Händler den Sollwert ohne Strom. Qualität unklar |

- **Nicht nutzbar:** die japanischen Mini-Heizer von GEX, Evaris (Everlis), Tetra Japan und Kotobuki. Sie laufen mit 100 V Wechselspannung. Die europäischen Nano-Heizer (z. B. Eheim Jäger 25 W, Dennerle, Fluval) laufen mit 230 V.
- **Feste Thermostate sind ungenau:** Bei einem Evaris-Heizer berichtet ein Kunde, dass er nur gut 24 °C statt der angegebenen 25,5–27 °C erreicht. Für uns unkritisch, solange die eigene Grenze über unserer Solltemperatur liegt.
- **USB-Heizer als Rückfalloption:** zwei à 10 W an einem eigenen 5-V-Wandler **hinter** dem Hauptschalter. Nicht am vorhandenen 5-V-Kreis: Der liegt vor dem Hauptschalter und ist durch die Matrix schon belastet.
- **Eigener Versuch vor dem Projekt:** Ein Aqua Medic Micro an einem Anker-Netzteil mit 2,4 A pro Anschluss, in einem Eimer mit kaltem Wasser, war nach 10 Minuten von Hand gefühlt nicht warm. Das beweist keinen Defekt: Bei 10 W ist die Oberfläche in kaltem Wasser nur ca. 10–15 °C wärmer als das Wasser und fühlt sich kühler an als die Hand. Das Gerät ist zurückgegeben.

## Selbstbau: angesehene Heizelemente

| Bereich | Beispiele | Ergebnis |
|---|---|---|
| Aquaristik-Bodenheizkabel | **Dennerle Eco-Line ThermoTronic** (12 V, 10 / 20 W, Silikon), **JBL ProTemp b III** (10–60 W, Silikon, 3,6–9 m Heizleiter; Händler nennen 12 V oder 24 V) | Für Dauerbetrieb unter Wasser gemacht, wenige Watt pro Meter, trocken nur warm statt glühend. **Passt aber nicht in den Durchgang** (V52) |
| 3D-Druck-Heizpatronen | 12 V / 30–40 W, Ø 6 mm (bisheriger Plan) | Ohne Abdichtung, bräuchte eine selbst gebaute Hülse (V51) |
| Industrie-Heizpatronen | hotset hotrod, Türk+Hillinger | Feuchtigkeitsschutz bis IP67 als Option, Anschlüsse vergossen. 12 V nur als Sonderanfertigung, und IP67 heißt nur kurzzeitiges Untertauchen. Wieder eine Hülse nötig (V51) |
| Lehrmittel | Findel Immersion Heater 12 V / 50 W, Edelstahlrohr 150 × 11 mm, unten 70 mm beheizt, für Kalorimeter | Fast eine fertige Hülse, aber ob er dauerhaft im Wasser bleiben darf, ist nicht angegeben. Oberes Ende müsste trocken bleiben |
| Camping, Wohnmobil | Kanister-Heizstäbe 12 V / 75–100 W, Reise-Tauchsieder 150 W | Viel zu stark, nicht für Dauerbetrieb |
| Solar- und Industrie-Tauchheizer | Dernord und ähnliche, 12/24 V | Ab ca. 50–100 W, meist 300–900 W, Noname, Schutzart unklar |
| Terrarium, Landwirtschaft | Terrarien-Heizkabel, Frostschutzkabel 24 V für Tränken | Terrarienkabel meist 230 V, Frostschutzkabel für Rohre statt für Wasser |

**Rechnung zum Heizkabel im Durchgang** (V52): Angenommen ein 20-W-Kabel mit 4,9 m Heizleiter und ca. 5 mm Durchmesser (nicht belegt).
- **Auf ein Rohr gewickelt:** Ein Rohr mit 40 mm Durchmesser passt mit Kabel in 60 mm. Eine Windung ist ca. 14 cm lang, also ca. 35 Windungen. Windung an Windung sind das ca. 175 mm, ohne Platz für Wasser zwischen den Windungen. Mit 5 mm Abstand ca. 350 mm, das passt nicht.
- **Flach in Bahnen gelegt:** In 70 mm Breite passen bei 10 mm Abstand etwa 7 Bahnen à 18 cm, rund 1,3 m pro Lage. Für 4,9 m braucht es vier Lagen.
- Dazu kommen zwei Anschlusskabel à ca. 2 m. Für 30–40 W doppelt so viel Kabel.

## Quellen

- Nissō Super Mini 20 W: [Marukan](https://page.mkgr.jp/product/13294/), [Monotaro](https://www.monotaro.com/g/07048475/), [Aqua Tailors](https://aquatailors.jp/SHOP/443000122000.html)
- [MINEHO 12 V / 20 W (Amazon USA)](https://www.amazon.com/MINEHO-Aquarium-Heater%EF%BC%9ALow-Covering-Ultrathin/dp/B08LKN39RS)
- [Nissō Micro Disc Heater (Reef Builders)](https://reefbuilders.com/2017/03/06/nisso-micro-disc-heater-for-the-smallest-of-tanks)
- [Aqua Medic Micro Heater (Reef Builders)](https://reefbuilders.com/2023/02/06/aqua-medics-micro-heater-is-the-best-small-heater-weve-seen), [Buce Plant Micro Aquarium Heater](https://buceplant.com/products/micro-aquarium-heater), [Castle Dawn 15 W](https://www.castledawnaquatics.com/products/nano-desktop-aquarium-15w-heater-with-thermostat-up-to-30-litre)
- [Evaris Preset Auto Heater 20 (Rakuten)](https://item.rakuten.co.jp/chanet/44453/), [Übersicht kleiner Heizer (my-best)](https://my-best.com/21516)
- [Dennerle Eco-Line ThermoTronic (Aquasabi)](https://www.aquasabi.de/Dennerle-Eco-Line-ThermoTronic_1), [JBL ProTemp b III (Aquasabi)](https://aquasabi.com/JBL-ProTemp-b-III)
- [hotset hotrod (Datenblatt)](https://www.hotset.com/wp-content/uploads/2021/01/hotrod_202009_DE.pdf), [Findel Immersion Heater 12 V / 50 W](https://www.findel-international.com/product/fe00000974)
