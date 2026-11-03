---
type: recherche
status: archiv
description: Recherche zum Heizer aus 19 (Marktübersicht fertiger Heizer mit Kleinspannung, angesehene Heizelemente für einen Selbstbau mit der Rechnung zum Heizkabel), Grundlage für E71, V51 und V52, herausgelöst im Umbau B2.
updated: 2026-11-02
decisions: [E71]
---
# 19 · Heizung: Marktübersicht und Selbstbau-Recherche

> Herausgelöst aus [19](../../hardware/actuators/heating.md) im Umbau B2 (02.11.2026), der Text ist unverändert, nur Links sind angepasst. Der gewählte Heizer, die Anforderung, der Wärmebedarf und die Rückfalloption mit USB-Heizern stehen weiter in 19. Archiv: nur lesen, wenn danach gefragt wird.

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

- [Nissō Micro Disc Heater (Reef Builders)](https://reefbuilders.com/2017/03/06/nisso-micro-disc-heater-for-the-smallest-of-tanks)
- [Aqua Medic Micro Heater (Reef Builders)](https://reefbuilders.com/2023/02/06/aqua-medics-micro-heater-is-the-best-small-heater-weve-seen), [Buce Plant Micro Aquarium Heater](https://buceplant.com/products/micro-aquarium-heater), [Castle Dawn 15 W](https://www.castledawnaquatics.com/products/nano-desktop-aquarium-15w-heater-with-thermostat-up-to-30-litre)
- [Evaris Preset Auto Heater 20 (Rakuten)](https://item.rakuten.co.jp/chanet/44453/), [Übersicht kleiner Heizer (my-best)](https://my-best.com/21516)
- [Dennerle Eco-Line ThermoTronic (Aquasabi)](https://www.aquasabi.de/Dennerle-Eco-Line-ThermoTronic_1), [JBL ProTemp b III (Aquasabi)](https://aquasabi.com/JBL-ProTemp-b-III)
- [hotset hotrod (Datenblatt)](https://www.hotset.com/wp-content/uploads/2021/01/hotrod_202009_DE.pdf), [Findel Immersion Heater 12 V / 50 W](https://www.findel-international.com/product/fe00000974)
