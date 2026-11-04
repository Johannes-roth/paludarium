---
type: thema
status: aktuell
description: Das Becken DOOA System Terra 30 und was schon daran hängt (Umwälzpumpe, Nebler, Licht, CO2) im Überblick, sein Aufbau, was die Anleitungen für Becken, Wasserstand und Licht bedeuten, und Wartung laut Hersteller.
updated: 2026-11-04
decisions: [E7, E21, E78]
---
# Becken (DOOA System Terra 30)

Das Gerät wird um ein bestehendes Becken herumgebaut. Hier steht, was schon da ist, welche technischen Daten die Herstelleranleitungen nennen und was daraus fürs Konzept folgt. Bepflanzung und Tierhaltung gehören nicht hierher.

**Herkunft der Angaben:** `[Hersteller]` = Anleitung von ADA bzw. Herstellerangaben bei Händlern (siehe [Quellen](#quellen)), `[Typenschild]` = abgelesen am eigenen Gerät (19.10.2026), `[gemessen]` = selbst nachgemessen oder ausprobiert (19.10.2026), `[Händler]` = Händlerseite, `[Einschätzung]` = eigene Ableitung.

## Überblick

Umwälzpumpe, Nebler und CO2 haben eigene Dateien. Hier steht von ihnen nur, was dort fehlt oder zum Becken gehört.

| Teil | Modell | Wichtigste Daten |
|---|---|---|
| Becken | **DOOA System Terra 30** (ADA) | 30 × 30 × 40 cm (B × T × H), Glas 5 mm `[Händler]`. Filter mit 3 Kammern hinter der Rückwand, Kaskade über 6 Wabi-Kusa-Matten |
| Wasser | – | ca. 10 L gesamt `[Händler]`. ADA empfiehlt Heizer „für 10 L“ `[Hersteller]`. Vorderes Becken innen **29 × 20,5 × 12,5 cm**, befüllbar bis 2 mm unter die Kante `[gemessen]`. Brutto also höchstens ca. 7,3 L, abzüglich Bodengrund und Hardscape |
| Umwälzpumpe | **Jiayaocheng JYC-D1022**, im Handel „**flintronic D1**“ (Amazon). Ersetzt die DOOA-Pumpe, weil die leiseste von mehreren getesteten | Daten in [circulation_pump](../hardware/actuators/circulation_pump.md). Hängt am Rohr C des Terra 30, Durchflussregler bleibt |
| Nebler | **DOOA Mistflow** | Ultraschall, 37 mm Ø × 25 mm `[Händler]`. Betrieb 1–35 °C `[Hersteller]`. Original-Netzteil Fuyuan FY2401000 `[Typenschild]`, Anschluss 5,5 × 2,1 mm, Stecker am Nebler, Buchse am Netzteil (gemessen 27.10.2026). Versorgung in [mister](../hardware/actuators/mister.md) |
| Licht | **DOOA Sol Stand G** | LED, 18 W, 850 mA ± 5 %, 1.200–1.500 lm, 7.500–8.500 K, 54 LEDs à 0,3 W, Lebensdauer > 30.000 h, Betrieb 0–35 °C `[Hersteller]`. Nur Touch-Ein/Aus, kein Dimmer. Netzteil Fuyuan FY2101200: **LED-Treiber 18–24 V / 0,8 A**, Ausgang 24 V DC / 0,8 A, Mitte Plus `[Typenschild]` |
| Abdeckung | DOOA Glass Cover für Terra 30 | 28,2 × 9,5 cm `[Händler]`, deckt nur einen Streifen ab. Becken sonst oben offen |
| CO2 | Mini-Einweg-Set mit 12-V-Magnetventil, **vorhanden**, Details in [co2](../hardware/actuators/co2.md) | Becken hat eine Rohröffnung in der Seitenscheibe für CO2 `[Hersteller]`, gebraucht wird sie nicht (E78, unten) |

## Aufbau des System Terra 30

```
                 Kaskadenrinne (oben über der Rückwand)
                   ▲ Auslass                │ Wasser + periodisch Nebel
                   │                        ▼
  ┌─ Filter hinter ─┐            Rückwand: 6 Wabi-Kusa-Matten
  │ der Rückwand    │                       │
  │ K1: 2 Schwämme  │                       ▼
  │     + Mistflow  │            vorderes Becken (Wasser, Bodengrund,
  │ K2: 3 Schwämme  │            Landteil)
  │ K3: Pumpe       │                       │
  └────────▲────────┘                       │
           └──── Schlitze unten in der ◄────┘
                 Filterwand
```

- **Wasserweg:** Durch Schlitze unten in der Filterwand in die Filterkammern. Pumpe in Kammer 3 → Rohr C → Rohr B → Durchflussregler → Rohr A (Bogen, mit 2-mm-Rückschlagloch) → Auslass oben → Kaskadenrinne → über die Matten nach unten ins vordere Becken `[Hersteller]`.
- **Kammern:** K1 zwei Schwämme stehend (unterhalb des Auslasses) plus Mistflow obendrauf. K2 drei Schwämme liegend, der oberste ist der Grobfilter. K3 Pumpe auf Pumpenständer `[Hersteller]`. Oben deckt ein Filterdeckel alle Kammern ab.
- **Heizer** gehören laut ADA in den freien Platz unten in K1 oder K2 `[Hersteller]`.
- **Durchflussregler:** Bei Stufe „niedrig“ tritt am Regler etwas Wasser aus. Das ist gewollt und bleibt im Filter `[Hersteller]`.

## Was die Anleitungen für unser Konzept bedeuten

### Becken

- **Nicht verändern** `[Hersteller]`: Kein Bohren, kein Kleben am Glas. Sensoren, Schläuche und Heizer müssen geklemmt, gehängt oder in die Filterkammern gelegt werden. Alles, was ins Becken geht, läuft gebündelt durch die Brücke des Rucksacks von oben ins Wasser (E78, [enclosure](enclosure.md)). Die **Rohröffnung in der Seitenscheibe** (gedacht für CO2) wird dafür nicht gebraucht.
- **Kein Wasser über 40 °C, Heizer nicht direkt ans Glas** (Spannungsrisse) `[Hersteller]`. Gilt auch für den Heizer (E71): Er darf das Glas nicht berühren.
- **Nicht neben Elektrogeräte stellen**, weil Spritzwasser einen Stromschlag auslösen kann `[Hersteller]`. Die Elektronik sitzt im Rucksack neben dem Becken (E78), Spritzwasser ist deshalb eine Aufgabe für die Konstruktion ([enclosure](enclosure.md)).
- **Standfläche:** eben, verwindungssteif, mit Gummi- oder PU-Matte darunter. ADA rät von Möbeln wie Sideboards ab `[Hersteller]`. Betrifft auch die Bodenplatte der Vorratstanks.

### Wasserstand und Pumpe

- **Der Wasserstand muss immer über der Pumpe liegen.** Er sinkt durch Verdunstung laufend, ADA verlangt regelmäßiges Nachfüllen. Trockenlauf beschädigt die Pumpe `[Hersteller]`. Genau das übernimmt unsere ATO.
- **Der Mistflow will einen genauen Pegel:** Die Spitze seines Wassersensors soll ca. **1 cm** unter der Oberfläche liegen. Zu tief oder zu flach gibt weniger Nebel `[Hersteller]`. Die ATO hält also nicht nur die Pumpe nass, sondern auch die Nebelmenge konstant. Der Pegel der ATO sollte deshalb auf den Mistflow abgestimmt werden ([open_questions](../project/open_questions.md), „ATO-Pegel und Mistflow“).
- **Wasserfläche:** Das vordere Becken ist innen 29 × 20,5 cm groß, also ca. **595 cm²** `[gemessen]`. Für das Volumen pro Millimeter Pegel zählt nur die Fläche auf Höhe des Wasserspiegels:
  - Bodengrund und Hardscape **unter Wasser** verdrängen Volumen, ändern daran aber nichts.
  - **Weniger** wird es durch alles, was durch die Oberfläche ragt (Steine, Äste, Landteil).
  - **Mehr** wird es durch die Filterkammern, die über die Schlitze mit dem vorderen Becken verbunden sind. Ihre Fläche ist noch nicht gemessen ([open_questions](../project/open_questions.md), „Fläche der Filterkammern“).
  - Grob: 1 mm Pegel ≈ 60 ml, 3 mm Sensorabstand ≈ 180 ml. Nachgemessen wird mit dem Messbecher ([open_questions](../project/open_questions.md#früh-am-prototyp-testen)).
- **Wenig Rand:** Befüllbar ist bis 2 mm unter die Kante `[gemessen]`. Der Arbeitspegel der ATO muss deshalb bewusst darunter gelegt werden, und der Überfüllsensor muss unter dieser Grenze sitzen. Der Abstand zwischen Arbeitspegel und Grenze bestimmt auch die zulässige Größe des RO-Tanks (passiver Schutz, E7, [refill_tanks](refill_tanks.md)). Wie weit der Pegel unter der Kante liegt und wie groß der Tank damit wird, ist offen ([open_questions](../project/open_questions.md), „Arbeitspegel der ATO festlegen“ und „Vorratsbehälter vs. passiver Schutz“).
- **Platz für die Füllstandssensoren:** Die Filterkammern liegen unter dem Filterdeckel im Dunkeln. Das löst das Fremdlicht-Problem der optischen Sensoren ([water_level](../hardware/sensors/water_level.md)) und ersetzt vermutlich das Beruhigungsrohr. K1 ist wegen des Mistflow-Spritzwassers ungünstig, eher K2 oder K3 `[Einschätzung]`. Der Einbauort ist offen ([open_questions](../project/open_questions.md), „Einbauort in den Filterkammern“).
- **Pumpe beim Wasserwechsel aus** `[Hersteller]`. Passt zum Wartungsmodus.
- **Umwälzpumpe:** Die Original-DOOA-Pumpe ist durch eine leisere **JYC-D1022** (Handelsname flintronic D1) ersetzt, Einzelheiten in [circulation_pump](../hardware/actuators/circulation_pump.md). Ihren Strom misst U14 (E109): Steht der Motor, fällt es auf. Mit max. 150 L/h liegt sie etwas unter der Originalpumpe (ca. 3 L/min = 180 L/h `[Händler]`). Die Kaskade wird weiter über den Durchflussregler eingestellt.
- **Netzteil der Pumpe:** Steckdose möglichst höher als das Becken. Sonst Tropfschlaufe, damit kein Wasser am Kabel in die Steckdose läuft `[Hersteller]`. Entfällt bei uns, die Pumpe hängt am 5-V-Kreis des Geräts (E58, [hardware/overview](../hardware/overview.md)).

### Licht: DOOA Sol Stand G

- **Kein 230-V-Gerät im engeren Sinn:** Die Leuchte läuft über ein Steckernetzteil (100–240 V AC). An der Leuchte selbst kommt Gleichspannung an: 24 V DC, 0,8 A `[Typenschild]`. Das betrifft die Begründung von V8 (siehe [decisions](../project/decisions.md)).
- **Das Netzteil ist ein LED-Treiber:** Aufschrift „18–24 V 0.8A LED Driver“. Das spricht für einen **Konstantstrom-Treiber**, der 0,8 A liefert und die Spannung im Bereich 18–24 V anpasst `[Einschätzung]`. Folgen:
  - Die Leuchte **nicht direkt an eine feste 24-V-Spannung** (z. B. unseren Boost) hängen. Ob die Leuchte selbst den Strom begrenzt, ist unbekannt. Ohne Begrenzung könnten die LEDs überlastet werden.
  - Würde das Gerät die Leuchte schalten, dann am besten **auf der 230-V-Seite des Treibers** (also weiter per Matter-Steckdose) oder zwischen Treiber und Leuchte. Bei Letzterem kann es beim Wiedereinschalten einen Stromstoß aus dem Ausgangskondensator des Treibers geben → vorher prüfen ([open_questions](../project/open_questions.md), „Licht doch am Gerät (V8)?“).
- **Nur Touchschalter, kein Dimmer.** ADA empfiehlt als Zeitschaltuhr den NA Control Timer II `[Hersteller]`. **Getestet:** Die Leuchte geht von selbst an, wenn die Smart-Steckdose einschaltet `[gemessen]`. Die Lösung mit Matter-Steckdose (E21) funktioniert damit.
- **Mechanik:** Edelstahlstab neben dem Becken, Leuchte gleitet daran auf und ab, ein Stopper fixiert die Höhe. Schwenken nur begrenzt, sonst kippt der Stand. Ein optionaler Halter für 5-mm-Glas verhindert das `[Hersteller]`. Kompatibel mit System Aqua 30, System Terra 30 und Neo Glass Air `[Hersteller]`.
- **Helligkeit** lässt sich nur über die Höhe ändern. Leuchtfläche ca. 35 × 8,5 cm.
- **Lichtsensor-Diagnose:** Unser Umgebungslichtsensor prüft, ob das Licht wirklich an ist. Da die Leuchte keinen Dimmer hat, ist „an“ oder „aus“ eindeutig.

## Wartung laut Hersteller

| Intervall | Aufgabe |
|---|---|
| Regelmäßig | Obersten Schwamm in K2 (Grobfilter) in Beckenwasser auswaschen, nicht in Leitungswasser |
| Bei Bedarf | Kaskadenrinne mit Bürste von Schmutz und Algen befreien, bevor der Fluss leidet |
| Alle 3–4 Monate | Schwingplatte des Mistflow tauschen |
| Alle 2 Wochen (optional) | Aqua Clean AC (Aktivkohle + Aktivtonerde) oben in K2 tauschen |

Übernommen in den Wartungsplan von [operation](../software/firmware/operation.md).

## Quellen

Herstelleranleitungen (ADA, Japanisch, Chinesisch und Englisch):
- [System Terra 30 (PDF)](https://www.adana.co.jp/wp-content/uploads/sites/2/2018/04/DOOA_SYSTEM-TERRA30_S.pdf) (Filterkammern, 10 L, Netzteil der Pumpe)
- [Mistflow (PDF)](https://www.adana.co.jp/wp-content/uploads/sites/3/2018/10/DOOA_MISTFLOW_S_WEB-2.pdf), verlinkt von der [Produktseite bei DOOA](https://dooa.jp/en/products/2018/10/mistflow/)
- Sol Stand G: Die Leuchte ist ausgelaufen, eine Anleitung von ADA ist nicht mehr zu finden. Die technischen Daten stehen gleichlautend bei Händlern, z. B. [Gensou – DOOA Sol Stand G](https://gensou.sg/cabinets-stands/ada-dooa-sol-stand-g-c-plug/)

Händlerseiten:
- [Aquasabi – DOOA System TERRA](https://www.aquasabi.com/DOOA-System-TERRA) (Maße, Glas)
- [Horizon Aquatics – DOOA System Terra 30](https://horizonaquatics.co.uk/products/dooa-system-terra-30) und [Nature Aquariums – System Terra 30](https://www.natureaquariums.com.au/products/dooa-system-terra-30-wout-usb-power-adaptor) (ca. 10 L, Pumpe 3 L/min)
- [Aquasabi – DOOA Mistflow](https://www.aquasabi.com/DOOA-Mistflow) (Maße)
- [Gensou – DOOA Glass Cover für System Terra 30](https://gensou.sg/?p=9855) (Maße der Abdeckung)
- CO2 im Terra 30: [ADA – All about DOOA (PDF)](https://www.adana.co.jp/en/contents/support/pdf/all_about_dooa/all_about_dooa.pdf), [ADA – Enjoy DOOA vol.08](https://www.adana.co.jp/en/aquajournal/enjoy-dooa-vol-08/)
