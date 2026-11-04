---
type: thema
status: aktuell
description: Umwälzpumpe JYC-D1022 (flintronic D1) als Ersatz für die DOOA-Pumpe mit Auswahl, Aufschriften, technischen Daten und Anschluss.
updated: 2026-11-04
decisions: [E76, E95, E99]
---
# Umwälzpumpe: Ersatz für die DOOA-Pumpe

**Herkunft der Angaben:** nach Fotos von Verpackung und Pumpe ([E76](../../project/decisions.md)). `[Typenschild]` = Gravur auf der Pumpe, `[gemessen]` = selbst ausprobiert, `[Einschätzung]` = eigene Ableitung.

Statt der Original-Pumpe des Terra 30 läuft eine Pumpe von Amazon. Verpackung und Gerät nennen verschiedene Namen und Nummern, deshalb hier alles an einem Ort.

## Auswahl

Mehrere Pumpen wurden ausprobiert. Diese war die **leiseste** (wichtig im Schlafzimmer), und der **Durchfluss passt** für die Kaskade `[gemessen]`. Welche Pumpen sonst getestet wurden, ist nicht festgehalten.

## Aufschriften und technische Daten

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
- „**1–3 W**“ ist der Bereich, in dem sie je nach Gegendruck arbeitet. Für die Stromplanung zählt der Höchstwert 3 W (ca. 0,6 A, [power_supply](../power_supply.md)).
- „**Hmax 120 cm**“ und „**Qmax 150 L/h**“ sind Höchstwerte, die nicht gleichzeitig erreicht werden. Im Terra 30 sind Förderhöhe und Durchflussregler bremsend, der echte Durchfluss liegt darunter `[Einschätzung]`.

**Offen:** Reicht die Förderung für eine halb gefüllte Kaskadenrinne (Voraussetzung für den Mistflow)? Steht in [open_questions](../../project/open_questions.md).
