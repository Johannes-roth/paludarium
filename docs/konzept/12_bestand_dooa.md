---
type: thema
status: aktuell
description: Vorhandene Hardware (DOOA System Terra 30, Mistflow, Sol Stand G, Umwälzpumpe flintronic D1) mit technischen Daten und was sie fürs Konzept bedeuten.
updated: 2026-11-02
decisions: [E21, E73, E76, E95]
---
# 12 · Vorhandene Hardware (DOOA)

Das Gerät wird um ein bestehendes Becken herumgebaut. Hier steht, was schon da ist, welche technischen Daten die Herstelleranleitungen nennen und was daraus fürs Konzept folgt. Bepflanzung und Tierhaltung gehören nicht hierher.

**Herkunft der Angaben:** `[Hersteller]` = Anleitung von ADA bzw. Herstellerangaben bei Händlern (siehe [Quellen](#quellen)), `[Typenschild]` = abgelesen am eigenen Gerät (19.10.2026), `[gemessen]` = selbst nachgemessen oder ausprobiert (19.10.2026), `[Händler]` = Händlerseite, `[Einschätzung]` = eigene Ableitung, `[prüfen]` = steht nirgends, am Gerät nachsehen.

## Überblick

| Teil | Modell | Wichtigste Daten |
|---|---|---|
| Becken | **DOOA System Terra 30** (ADA) | 30 × 30 × 40 cm (B × T × H), Glas 5 mm `[Händler]`. Filter mit 3 Kammern hinter der Rückwand, Kaskade über 6 Wabi-Kusa-Matten |
| Wasser | – | ca. 10 L gesamt `[Händler]`. ADA empfiehlt Heizer „für 10 L“ `[Hersteller]`. Vorderes Becken innen **29 × 20,5 × 12,5 cm**, befüllbar bis 2 mm unter die Kante `[gemessen]`. Brutto also höchstens ca. 7,3 L, abzüglich Bodengrund und Hardscape |
| Umwälzpumpe | **Jiayaocheng JYC-D1022**, im Handel „**flintronic D1**“ (Amazon). Ersetzt die DOOA-Pumpe, weil die leiseste von mehreren getesteten ([Details](#umwälzpumpe-ersatz-für-die-dooa-pumpe)) | DC 5 V, 1–3 W, Förderhöhe max. 120 cm, max. 150 L/h, IPX8 `[Typenschild]`. Hängt am Rohr C des Terra 30, Durchflussregler bleibt |
| Nebler | **DOOA Mistflow** | Ultraschall, 37 mm Ø × 25 mm `[Händler]`. Betrieb 1–35 °C `[Hersteller]`. Netzteil Fuyuan FY2401000: **24 V DC / 1 A**, Hohlstecker, Mitte Plus `[Typenschild]`. Anschluss 5,5 × 2,1 mm, Stecker am Nebler, Buchse am Netzteil (gemessen 27.10.2026) |
| Licht | **DOOA Sol Stand G** | LED, 18 W, 850 mA ± 5 %, 1.200–1.500 lm, 7.500–8.500 K, 54 LEDs à 0,3 W, Lebensdauer > 30.000 h, Betrieb 0–35 °C `[Hersteller]`. Nur Touch-Ein/Aus, kein Dimmer. Netzteil Fuyuan FY2101200: **LED-Treiber 18–24 V / 0,8 A**, Ausgang 24 V DC / 0,8 A, Mitte Plus `[Typenschild]` |
| Abdeckung | DOOA Glass Cover für Terra 30 | 28,2 × 9,5 cm `[Händler]`, deckt nur einen Streifen ab. Becken sonst oben offen |
| CO2 | Mini-Einweg-Set mit 12-V-Magnetventil, **vorhanden** (vom Nutzer nachgesehen, 01.11.2026), Details in [10](10_aktorik.md) | Becken hat eine Rohröffnung in der Seitenscheibe für CO2 `[Hersteller]` |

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

- **Nicht verändern** `[Hersteller]`: Kein Bohren, kein Kleben am Glas. Sensoren, Schläuche und Heizer müssen geklemmt, gehängt oder in die Filterkammern gelegt werden. Für Schläuche gibt es die **Rohröffnung in der Seitenscheibe** (gedacht für CO2). Ob dort auch ATO- und Dünger-Schlauch mit durchpassen, ist offen.
- **Kein Wasser über 40 °C, Heizer nicht direkt ans Glas** (Spannungsrisse) `[Hersteller]`. Gilt auch für den Heizer (E71): Er darf das Glas nicht berühren.
- **Nicht neben Elektrogeräte stellen**, weil Spritzwasser einen Stromschlag auslösen kann `[Hersteller]`. Die Elektronik sitzt im Rucksack neben dem Becken (E78), Spritzwasser ist deshalb eine Aufgabe für die Konstruktion („Gehäuse und Kabelführung“ in [02](02_hardware.md)).
- **Standfläche:** eben, verwindungssteif, mit Gummi- oder PU-Matte darunter. ADA rät von Möbeln wie Sideboards ab `[Hersteller]`. Betrifft auch die Bodenplatte der Vorratstanks.

### Wasserstand und Pumpe

- **Der Wasserstand muss immer über der Pumpe liegen.** Er sinkt durch Verdunstung laufend, ADA verlangt regelmäßiges Nachfüllen. Trockenlauf beschädigt die Pumpe `[Hersteller]`. Genau das übernimmt unsere ATO.
- **Der Mistflow will einen genauen Pegel:** Die Spitze seines Wassersensors soll ca. **1 cm** unter der Oberfläche liegen. Zu tief oder zu flach gibt weniger Nebel `[Hersteller]`. Die ATO hält also nicht nur die Pumpe nass, sondern auch die Nebelmenge konstant. Der Pegel der ATO sollte deshalb auf den Mistflow abgestimmt werden.
- **Wasserfläche:** Das vordere Becken ist innen 29 × 20,5 cm groß, also ca. **595 cm²** `[gemessen]`. Für das Volumen pro Millimeter Pegel zählt nur die Fläche auf Höhe des Wasserspiegels:
  - Bodengrund und Hardscape **unter Wasser** verdrängen Volumen, ändern daran aber nichts.
  - **Weniger** wird es durch alles, was durch die Oberfläche ragt (Steine, Äste, Landteil).
  - **Mehr** wird es durch die Filterkammern, die über die Schlitze mit dem vorderen Becken verbunden sind. Ihre Fläche ist noch nicht gemessen.
  - Grob: 1 mm Pegel ≈ 60 ml, 3 mm Sensorabstand ≈ 180 ml. Einmal mit Messbecher prüfen.
- **Wenig Rand:** Befüllbar ist bis 2 mm unter die Kante `[gemessen]`. Der Arbeitspegel der ATO muss deshalb bewusst darunter gelegt werden, und der Überfüllsensor muss unter dieser Grenze sitzen. Der Abstand zwischen Arbeitspegel und Grenze bestimmt auch die zulässige Größe des RO-Tanks (passiver Schutz, E7): Bei 1 cm Abstand sind das ca. 0,6 L, also etwa 2 Tage Vorrat ([10](10_aktorik.md), [11](11_vorratstanks.md)).
- **Platz für die Füllstandssensoren:** Die Filterkammern liegen unter dem Filterdeckel im Dunkeln. Das löst das Fremdlicht-Problem der optischen Sensoren ([09](09_sensorik.md)) und ersetzt vermutlich das Beruhigungsrohr. K1 ist wegen des Mistflow-Spritzwassers ungünstig, eher K2 oder K3 `[Einschätzung]`.
- **Pumpe beim Wasserwechsel aus** `[Hersteller]`. Passt zum Wartungsmodus.
- **Umwälzpumpe:** Die Original-DOOA-Pumpe ist durch eine leisere **JYC-D1022** (Handelsname flintronic D1) ersetzt, Einzelheiten im Abschnitt [Umwälzpumpe: Ersatz für die DOOA-Pumpe](#umwälzpumpe-ersatz-für-die-dooa-pumpe) unten. Mit 5 V und höchstens 3 W (ca. 0,6 A) passt sie zum Strombedarf in [02](02_hardware.md) und läuft am 5-V-Kreis des Geräts mit. Ihren Strom misst U14 (E109): Steht der Motor, fällt es auf. Mit max. 150 L/h liegt sie etwas unter der Originalpumpe (ca. 3 L/min = 180 L/h `[Händler]`). Die Kaskade wird weiter über den Durchflussregler eingestellt.
- **Netzteil der Pumpe:** Steckdose möglichst höher als das Becken. Sonst Tropfschlaufe, damit kein Wasser am Kabel in die Steckdose läuft `[Hersteller]`. Entfällt bei uns, die Pumpe hängt am 5-V-Kreis des Geräts (E58, [02](02_hardware.md)).

### Nebel: DOOA Mistflow

- **Eigener Trockenlaufschutz:** Liegt der Wassersensor trocken, schaltet der Mistflow selbst ab `[Hersteller]`. Eine zusätzliche, vom Gerät unabhängige Schutzschicht.
- **Erst einschalten, wenn er unter Wasser liegt.** Vor dem Herausnehmen ausschalten `[Hersteller]`. → Wartungsmodus muss den Nebler stromlos machen.
- **Erzeugt Wärme** und kühlt sich über das Beckenwasser. Kann die Wassertemperatur erhöhen `[Hersteller]`. → Zusätzliche Wärmelast im Sommer, außerdem Grund für einen Temperaturanstieg während der Nebelsessions. Passt zur Verriegelung Nebler ⟷ Peltier nur bedingt: Während das Peltier pausiert, heizt der Nebler sogar zu.
- **Nicht berühren:** Schwingplatte und Wassersäule darüber schmerzen bei Berührung, Tiere dürfen nicht hinkommen `[Hersteller]`. Der Nebel selbst ist nicht heiß.
- **Filterdeckel muss drauf sein** (mit Schutzaufkleber auf der Unterseite), sonst spritzt Wasser `[Hersteller]`. Wichtig, falls im Filterbereich Elektronik oder Kabel liegen.
- **Waagerecht einsetzen,** sonst trifft der Wasserstrahl dauerhaft Acrylteile und verformt sie `[Hersteller]`.
- **Kaskadenrinne halb gefüllt** halten (Durchflussregler), dann läuft der Nebel am besten. Die Glasabdeckung beruhigt die Luft `[Hersteller]`.
- **Verschleißteil:** Schwingplatte alle 3–4 Monate tauschen. Ersatz und Werkzeug liegen bei. Dabei Netzteil ziehen, Gerät aus dem Wasser nehmen und abtrocknen, den O-Ring unter der Platte nicht entfernen, weiße Seite nach oben `[Hersteller]`.
- **Läuft nur periodisch,** nicht dauerhaft.

- **Versorgung:** Das Original-Netzteil liefert **24 V DC, max. 1 A** (Hohlstecker, Mitte Plus) `[Typenschild]`. Das passt zum Konzept in [02](02_hardware.md): Boost-Wandler 12 → 24 V (Pololu U3V50F24, ca. 2 A, E73), eingangsseitig per D4184 geschaltet, gerechnet mit ca. 27 W inklusive Wandlerverlust. Der Mistflow kann also direkt vom Gerät versorgt werden, sein eigenes Netzteil entfällt. Die 1 A sind die Grenze des Netzteils, der echte Verbrauch ist vermutlich kleiner. Messen ist nicht nötig, weil alles auf die vollen 1 A ausgelegt ist. Im Betrieb misst das Gerät den Strom in der Zuleitung ohnehin (U13, E109), damit ein stehender Nebler auffällt.

### Licht: DOOA Sol Stand G

- **Kein 230-V-Gerät im engeren Sinn:** Die Leuchte läuft über ein Steckernetzteil (100–240 V AC). An der Leuchte selbst kommt Gleichspannung an: 24 V DC, 0,8 A `[Typenschild]`. Das betrifft die Begründung von V8 (siehe [decisions](../../project/decisions.md)).
- **Das Netzteil ist ein LED-Treiber:** Aufschrift „18–24 V 0.8A LED Driver“. Das spricht für einen **Konstantstrom-Treiber**, der 0,8 A liefert und die Spannung im Bereich 18–24 V anpasst `[Einschätzung]`. Folgen:
  - Die Leuchte **nicht direkt an eine feste 24-V-Spannung** (z. B. unseren Boost) hängen. Ob die Leuchte selbst den Strom begrenzt, ist unbekannt. Ohne Begrenzung könnten die LEDs überlastet werden.
  - Würde das Gerät die Leuchte schalten, dann am besten **auf der 230-V-Seite des Treibers** (also weiter per Matter-Steckdose) oder zwischen Treiber und Leuchte. Bei Letzterem kann es beim Wiedereinschalten einen Stromstoß aus dem Ausgangskondensator des Treibers geben → vorher prüfen.
- **Nur Touchschalter, kein Dimmer.** ADA empfiehlt als Zeitschaltuhr den NA Control Timer II `[Hersteller]`. **Getestet:** Die Leuchte geht von selbst an, wenn die Smart-Steckdose einschaltet `[gemessen]`. Die Lösung mit Matter-Steckdose (E21) funktioniert damit.
- **Mechanik:** Edelstahlstab neben dem Becken, Leuchte gleitet daran auf und ab, ein Stopper fixiert die Höhe. Schwenken nur begrenzt, sonst kippt der Stand. Ein optionaler Halter für 5-mm-Glas verhindert das `[Hersteller]`. Kompatibel mit System Aqua 30, System Terra 30 und Neo Glass Air `[Hersteller]`.
- **Helligkeit** lässt sich nur über die Höhe ändern. Leuchtfläche ca. 35 × 8,5 cm.
- **Lichtsensor-Diagnose:** Unser Umgebungslichtsensor prüft, ob das Licht wirklich an ist. Da die Leuchte keinen Dimmer hat, ist „an“ oder „aus“ eindeutig.

## Umwälzpumpe: Ersatz für die DOOA-Pumpe

*Nach Fotos von Verpackung und Pumpe ([E76](../../project/decisions.md)).*

Statt der Original-Pumpe des Terra 30 läuft eine Pumpe von Amazon. Verpackung und Gerät nennen verschiedene Namen und Nummern, deshalb hier alles an einem Ort.

**Auswahl:** Mehrere Pumpen wurden ausprobiert. Diese war die **leiseste** (wichtig im Schlafzimmer), und der **Durchfluss passt** für die Kaskade `[gemessen]`. Welche Pumpen sonst getestet wurden, ist nicht festgehalten.

**Wie man sie wiederfindet:**

| Quelle | Aufschrift |
|---|---|
| Händlername (Amazon-Angebot, Verpackung) | **flintronic D1** |
| Verpackungsetikett, Produktzeile | „Submersible pump“, „FLI-A7-CE标-加工成品-3W USB (D-1022)“, chinesisch „直流水泵底吸“ (Gleichstrom-Wasserpumpe, Ansaugung unten) |
| Pumpe selbst (Gravur) | **JIAYAOCHENG JYC-D1022**, „DC Submersible Pump“ |
| Weitere Nummern auf dem Verpackungsetikett | X001Z10169 (Strichcode), 3040711, D4976814 (Bedeutung unklar, vermutlich Händler-/Lagernummern) |

**Technische Daten (Gravur auf der Pumpe)** `[Typenschild]`: DC 5 V, 1–3 W, Hmax 0–120 cm, Qmax 0–150 L/h, IPX8 (dauerhaft untertauchbar), CE-Zeichen. Quadratisches Gehäuse, Kabel schwarz.

**Hersteller laut Verpackung:** Shenzhen Xing Jia Yi Ke Ji You Xian Gong Si (China, Shenzhen). EU-Vertreter: Buren Sp. z o.o., Warschau (info@buren.pl). UK-Vertreter: Legaltank Ltd, London. Die Pumpe trägt den Markennamen Jiayaocheng, verkauft wird sie als flintronic: Das ist dieselbe Pumpe, die Verpackung nennt den Händlernamen, das Gerät den Herstellernamen.

**Zu den verwirrenden Angaben:**
- „**3W USB**“ auf der Verpackung heißt: 5-V-Pumpe mit USB-Stecker (USB liefert 5 V). Die Pumpe selbst braucht kein USB-Protokoll, nur 5 V Gleichspannung. **Anschluss (E95, E99):** Stecker abschneiden, Kabel durch die Kabelverschraubung, dann einen JST-XH-Stecker anlöten. Der USB-Stecker passt nicht durch die Kabelverschraubung, und sein Metallgehäuse dürfte die geschaltete Masse nicht berühren.
- „**1–3 W**“ ist der Bereich, in dem sie je nach Gegendruck arbeitet. Für die Stromplanung zählt der Höchstwert 3 W (ca. 0,6 A, [02](02_hardware.md)).
- „**Hmax 120 cm**“ und „**Qmax 150 L/h**“ sind Höchstwerte, die nicht gleichzeitig erreicht werden. Im Terra 30 sind Förderhöhe und Durchflussregler bremsend, der echte Durchfluss liegt darunter `[Einschätzung]`.

**Offen:** Reicht die Förderung für eine halb gefüllte Kaskadenrinne (Voraussetzung für den Mistflow)? Steht in [open_questions](../../project/open_questions.md).

## Wartung laut Hersteller

| Intervall | Aufgabe |
|---|---|
| Regelmäßig | Obersten Schwamm in K2 (Grobfilter) in Beckenwasser auswaschen, nicht in Leitungswasser |
| Bei Bedarf | Kaskadenrinne mit Bürste von Schmutz und Algen befreien, bevor der Fluss leidet |
| Alle 3–4 Monate | Schwingplatte des Mistflow tauschen |
| Alle 2 Wochen (optional) | Aqua Clean AC (Aktivkohle + Aktivtonerde) oben in K2 tauschen |

Übernommen in den Wartungsplan von [03](03_firmware_und_betrieb.md).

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
