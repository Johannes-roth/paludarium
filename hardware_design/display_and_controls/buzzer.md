---
type: topic
status: current
description: Tongeber Piezo PUI Audio AT-2440-TWT-R mit dem Vergleich zum Lautsprecher, der Lautstärke und dem Plan mit 5 V und optionaler 12-V-Stufe.
decisions: [E12, E85, E121]
---
# Tongeber

**Piezo, kein Lautsprecher** (E12): bestellt ist der PUI Audio AT-2440-TWT-R (E121, [hardware_design/overview](../overview.md)). Zur Einordnung der Vergleich:

| | Passiver Piezo + Transistor | Kleiner Lautsprecher + I²S-Verstärker (z. B. MAX98357A) |
|---|---|---|
| Klang | Nur Töne, hell und etwas schrill. Am lautesten nahe seiner Resonanzfrequenz (meist 2–4 kHz), tiefe Töne kaum hörbar | Echte Klänge: weiche Töne mit Ein- und Ausblenden, Akkorde, kurze Samples, Synthese in der Firmware |
| Lautstärke | Sehr laut bei wenig Strom, gut für Alarme | Ausreichend laut (bis ca. 3 W), in Stufen regelbar |
| Robustheit | Unverwüstlich, unempfindlich gegen Feuchte | Membran braucht Schutz vor Feuchte und eine kleine Resonanzkammer im Gehäuse |
| Pins | 1 (PWM) | 3 (I²S), dazu Abschaltung des Verstärkers, damit er nachts nicht rauscht |
| Platz | Scheibe ca. 24 mm (PUI) | Lautsprecher ca. 20–30 mm plus Verstärkerplatine (ca. 18 × 18 mm) |

**Lautstärke:** Die Angabe aus dem Datenblatt (mindestens 80 dBA bei 3 Vp-p, E121) gilt in 10 cm Abstand. In 1 m Abstand sind es schon rund 20 dB weniger, durch die Gehäusewand noch etwas weniger. Leiser machen lässt er sich auf zwei Wegen:

| Weg | Wirkung auf den Klang |
|---|---|
| **Tastverhältnis** (Software) | Leiser, aber der Ton wird dünner und schnarrender, weil die Obertöne relativ stärker werden. Grob gestuft, bei sehr kleinen Werten klickt es eher |
| **Treiberspannung** (Hardware) | Leiser bei **gleichem Klang**. Deshalb zwei Spannungsstufen: niedrig für Bedienungstöne am Gerät, 12 V für Alarme |

Plan (E85): **zunächst nur 5 V.** Der Alarm läuft mit vollem Tastverhältnis (sauberster Klang), Bedienungstöne werden über das Tastverhältnis leiser. Erst im Gehäuse testen: Ist der Alarm zu leise oder klingt er schlecht, kommt die **12-V-Stufe** dazu (Bedienungstöne mit 5 V, Alarme mit 12 V, Umschaltung über einen reservierten Pin am MCP23017, [hardware_design/overview](../overview.md)). Die Teile dafür sind mitbestellt ([Bestellliste](../procurement/order_list.md)).
