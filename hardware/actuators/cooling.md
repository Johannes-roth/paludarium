---
type: thema
status: aktuell
description: Kühlung und Peltier-Heizen mit dem umgebauten DYT AQ-75C mit Gerät, Kühlleistung, Plan, Elektrik, Heizen durch Umpolen, Mechanik und Einbauort.
updated: 2026-11-04
decisions: [E40, E97, E98, E106]
---
# Kühlung und Peltier-Heizen: DYT AQ-75C (umgebaut)

*Noch nicht bestellt, kommt erst vor dem Sommer mit Prio 6 (Stufe 3 im [project_plan](../../project/project_plan.md)). Netzteil, Sicherung, Leitungen und Gehäuse werden aber von Anfang an dafür ausgelegt.*

## Das Gerät

| Eigenschaft | Wert |
|---|---|
| Hersteller | Dun Yu Technology Co., Ltd. (**DYT**), Taiwan, dunyutech.com |
| Modell | **AQ-75C** „Snap on! Aquarium Chiller“ `[Typenschild]` |
| Japanischer Name | **KAKErU (カケル)**, vertrieben von Zensui (ゼンスイ株式会社), Japan. Dem Anschein nach dasselbe Gerät unter anderer Marke: ebenfalls 75 W, Peltier, Anhängegerät für kleine Becken, ähnliche Maße (22 × 10 × 22,5 cm, 1,3 kg) `[Zensui]`. Japanische Produktseite unter [Quellen](#quellen) |
| Versorgung | **12 V DC, 75 W** `[Typenschild]`, also ca. 6,3 A |
| Original-Netzteil | KSPOWER KS150DU-1201000, 12 V / 10 A, Hohlstecker Mitte Plus `[Typenschild]`. Wird nicht verwendet |
| Prinzip | Hängt über die Beckenkante. Die Kaltseite des Peltier-Elements kühlt **4 Edelstahlrohre, die direkt ins Beckenwasser tauchen**. Kein Schlauch nach außen, keine zusätzliche Pumpe, das Wasser bleibt im Becken |
| Warmseite | Rippenkühlkörper mit Lüfter (ca. 120 mm, hinter Gitter mit Staubfilter), Lüftungsschlitze an den Seiten |
| Bedienung original | 7-Segment-Anzeige, 3 Tasten (Solltemperatur), Buchse für einen Temperaturfühler im Becken |
| Anschlüsse | Hohlstecker 12 V DC, darüber eine kleinere Rundbuchse für den Fühler |
| Einsatzbereich | Laut Hersteller für Becken unter 30 L, Süß- und Salzwasser |
| Laufzeit | Auslegungsregel: Kühler soll **innerhalb von 2 Stunden** abschalten, ideal im Sommer innerhalb 1 Stunde. Keine Schutzabschaltung `[Zensui, Mail]`. Details unter Kühlleistung |
| Heizfunktion | **Keine.** Nur Kühlen, eine Heizversion ist nicht geplant `[DYT, Mail]` `[Zensui, Mail]`. Details unter „Heizen durch Umpolen“ |
| Kontakt | DYT: Michael Wang, michael_wang@dunyutech.com, antwortet auf Englisch. Zensui: Kontaktformular auf zensui.co.jp, Kategorie „その他“, antwortet auf Japanisch. Beide haben am 26.10.2026 geantwortet, DYT ein zweites Mal am 28.10.2026 |
| Bezug | Singapur ca. 156 €, Taiwan ca. 130 € (Stand 08/2026, plus Versand, Zoll, Einfuhrumsatzsteuer). Die Taiwan-Version wird mit 110-V-Netzteil geliefert. **Das ist für uns egal**, weil wir es ohnehin nicht nutzen. Einen Vertrieb in der EU gibt es nicht: DYT hat in mehreren Ländern Vertriebspartner, mit EU-Ländern aber noch keine Verträge und arbeitet daran `[DYT, Mail 28.10.2026]` |

## Kühlleistung

*Zwei Herstellerangaben zum selben Gerät, keine eigenen Messungen. Die Absenkung ist immer relativ zur Raumtemperatur zu verstehen: Das Gerät kühlt nicht auf eine feste Temperatur, sondern um eine Differenz, die von Wassermenge und Raumtemperatur abhängt `[Shop-Hinweise DYT]`.*

**Angabe von DYT (Datenblatt, AQ-75C)**

| Wassermenge | Absenkung |
|---|---|
| 10 L | 8 °C |
| 20 L | 6 °C |
| 30 L | 4 °C |

Bezugsbedingungen (Raumtemperatur, Abdeckung, Umwälzung) sind im Datenblatt nicht angegeben. Das Datenblatt nennt 30 L als Obergrenze für das 75-W-Modell.

**Angabe von Zensui (KAKErU)**: höchste erreichbare Wassertemperatur, jeweils mit Abdeckung. In Klammern die daraus berechnete Absenkung.

| Raumtemperatur | Becken (B × T × H) | Mit Tauchpumpe oder Innenfilter | Mit Außenfilter (1 L Inhalt) |
|---|---|---|---|
| 30 °C | 30 × 18 × 24 cm | 22 °C (−8 °C) | 24 °C (−6 °C) |
| 30 °C | 30 × 30 × 30 cm | 23 °C (−7 °C) | 25 °C (−5 °C) |
| 30 °C | 45 × 30 × 30 cm | 24 °C (−6 °C) | 26 °C (−4 °C) |
| 35 °C | 30 × 18 × 24 cm | 27 °C (−8 °C) | 29 °C (−6 °C) |
| 35 °C | 30 × 30 × 30 cm | 28 °C (−7 °C) | 30 °C (−5 °C) |
| 35 °C | 45 × 30 × 30 cm | 29 °C (−6 °C) | 31 °C (−4 °C) |

- Zensui nennt die Werte **Richtwerte, keine Garantie.** Einbausituation und gleichzeitig laufende Geräte können die Leistung verändern. Ab 45 cm Beckenbreite empfiehlt Zensui stärkere Kühler (Serien ZC, ZR, ZTK).
- **Die beiden Quellen passen nicht ganz zusammen.** Ein Becken 45 × 30 × 30 cm fasst nominal ca. 40 L. Zensui gibt dafür 6 °C Absenkung an, DYT nennt bei 30 L nur 4 °C. Für die Planung gelten die vorsichtigeren DYT-Werte.
- **Das eigene Becken** hat ca. 7–8 L reales Wasservolumen (siehe [co2](co2.md)) und liegt damit unter der kleinsten Tabellenzeile (10 L: 8 °C). Dass es dort mindestens so gut kühlt, ist nur eine Extrapolation. Deshalb die Referenzmessung vor dem Umbau (siehe Plan, Schritt 1).
- Laut DYT sinkt die Leistung, wenn hinter dem Lüfter etwas die Luft blockiert oder die Rohre weniger tief eintauchen. Beides ist beim eigenen Gehäuse zu beachten.

**Laufzeit am Stück** `[Zensui, Mail 26.10.2026]`

- Die Produktseite verlangt, die Solltemperatur so zu wählen, dass der Kühler nicht länger als 2 Stunden ohne Pause läuft. Laut Mail gilt das **für alle Zensui-Kühler**, nicht nur für das KAKErU, also auch für Kompressorgeräte.
- **Grund:** Ab 2 Stunden Laufzeit wird die Belastung für das Gerät groß.
- **Es ist eine Auslegungsregel, keine Abschaltung.** Eine Schutzvorrichtung gibt es nicht, das Gerät läuft weiter. Gemeint ist: Den Kühler so wählen, dass er das Wasser in höchstens 2 Stunden auf die Solltemperatur bringt.
- **Ideal:** Im Sommer kühlt er innerhalb 1 Stunde herunter und schaltet ab.
- Im DYT-Material und in den Shop-Hinweisen steht diese Regel nicht.
- **Für das eigene Becken** (7–8 L, unter der kleinsten Tabellenzeile) ist die Regel vermutlich leicht einzuhalten. Bei der Referenzmessung (Plan, Schritt 1) die Laufzeit pro Kühlzyklus an einem warmen Tag mitschreiben.
- Was die eigene Firmware damit macht, ist offen ([open_questions](../../project/open_questions.md)).

## Plan

1. **Vor dem Zerlegen einmal original betreiben:** Am Becken laufen lassen und als Referenz festhalten, wie weit es unter Raumtemperatur kühlt, wie laut es ist und wie viel Strom es zieht.
2. **Original-Steuerung ausbauen** (Platine mit Anzeige, Tasten und Fühlereingang). Die Anzeige und der Fühler entfallen, das übernehmen Matrix und DS18B20.
3. **Peltier-Element direkt an die BTS7960-H-Brücke**: Kühlen und Heizen durch Umpolen. Laut Stufenplan kommt die H-Brücke erst in Stufe 4. In Stufe 3 läuft das umgebaute Gerät zunächst nur als Kühler ([project_plan](../../project/project_plan.md)).
4. **Lüfter gegen einen Noctua tauschen** (bei 120 mm: NF-A12x25 PWM), per PWM vom ESP32 geregelt, Drehzahl (Tacho) überwacht.
5. **Kälteblock mit Rohren, Peltier und Kühlkörper in ein eigenes Gehäuse** einbauen, zusammen mit der restlichen Elektronik.

Reverse Engineering ist im eigentlichen Sinn nicht nötig: Die Original-Steuerung wird ersetzt, nicht nachgebaut. Herausfinden müssen wir nur, was an Peltier, Lüfter und eventuellen Schutzbauteilen hängt.

## Beim Öffnen herausfinden

- [ ] **Peltier-Element:** Laut DYT eine **Sonderanfertigung des Lieferanten**, kein Standardtyp, Leistung ca. 75 W `[DYT, Mail 28.10.2026]`. Ein Datenblatt ist also nicht zu erwarten. Selbst feststellen: ein oder zwei Elemente, Aufdruck auf der Kante (falls vorhanden), Strom bei 12 V im Betrieb, Innenwiderstand.
- [ ] **Wie die Original-Steuerung schaltet:** Relais oder MOSFET, nur Ein/Aus oder PWM. Am besten vor dem Zerlegen im Betrieb messen (Spannung am Peltier, Strom).
- [x] **Begrenzt die Original-Steuerung die Laufzeit?** Nein. Laut Zensui gibt es keine Schutzvorrichtung, das Gerät läuft durch (Mail 26.10.2026).
- [ ] **Lüfter:** Größe und Tiefe, Anschluss (2-, 3- oder 4-polig), Spannung. Passt ein NF-A12x25 (120 × 25 mm) in den Rahmen?
- [ ] **Weitere Sensoren oder Schutzbauteile:** Thermoschalter am Kühlkörper, NTC am Kälteblock? **Einen vorhandenen Thermoschalter behalten** und in Serie schalten.
- [ ] **Aufbau der Kaltseite:** Wie ist das Peltier zwischen Kühlkörper und Rohrblock geklemmt? Wärmeleitpaste, Isolierung, Abdichtung gegen Kondensat.
- [ ] **Wie tief tauchen die Rohre ein,** und wie viel davon muss unter Wasser sein?

## Elektrik

- **BTS7960** an der 12-V-Schiene hinter dem Hauptschalter, eigene Sicherung (Wert unter „Absicherung“ in [power_supply](../power_supply.md)), Leitungen für mindestens 7 A dauernd. 75 W laut Typenschild passen zu den 6,5 A für Peltier und Lüfter im Strombedarf ([power_supply](../power_supply.md)). **In Stufe 3** schaltet statt der H-Brücke ein D4184 das Peltier, sein Gate sitzt am selben Pin des MCP23017, der später RPWM der H-Brücke wird (E97).
- **Lüfter:** 12 V aus demselben Zweig, Masse fest an GND, nie am Schalter des Peltier. PWM über einen Transistor, weil der Lüfter seinen PWM-Eingang intern auf bis zu 5 V hochzieht (E98).
- **Peltier nur Ein/Aus mit Hysterese, nicht per PWM dimmen** (V20). Schnelle Thermozyklen verschleißen das Element.
- **Vor jedem Richtungswechsel eine Pause** von einigen Minuten. Abruptes Umpolen kehrt das Temperaturgefälle schlagartig um und belastet die Lötstellen im Element.
- **Laufzeit am Stück:** Die Original-Steuerung begrenzt sie nicht, die 2 Stunden sind eine Auslegungsregel (siehe Kühlleistung). Ob die eigene Firmware die Laufzeit überwacht, warnt oder pausiert, ist offen ([open_questions](../../project/open_questions.md)).
- **Lüfter läuft, solange das Peltier an ist**, in beiden Richtungen, und läuft danach kurz nach. Regelgröße ist die Kühlkörpertemperatur. **Nach dem Nachlauf bleibt er aus**, auch wenn der Kühlkörper warm ist: Nur so verrät ein heißer Kühlkörper ein Peltier, das ungewollt läuft (E106).
- **Kühlkörperfühler:** ein DS18B20 am Kühlkörper. Liefert die Regelgröße für den Lüfter und schaltet bei Übertemperatur ab (z. B. Lüfter ausgefallen). Soll das Peltier aus sein und wird der Kühlkörper trotzdem heiß, klemmt sein Schalter: Dann schaltet die Firmware den Hauptschalter ab (E106). Erkennt im Heizbetrieb außerdem einen zu kalten Kühlkörper (Kondensat, siehe unten).
- **Diagnose:** Peltier an, Tacho meldet Stillstand → sofort aus. Peltier an, Wassertemperatur bewegt sich nicht in der erwarteten Richtung → Warnung (Muster E10).

## Heizen durch Umpolen

Elektrisch kann jedes Peltier-Element umgepolt werden. Dann werden die Rohre warm und der Kühlkörper kalt. Bei kleiner Temperaturdifferenz (Raum ca. 18 °C, Becken 22 °C) pumpt es mehr Wärme ins Wasser, als es elektrisch aufnimmt.

**Was die Hersteller sagen** (Mails vom 26.10.2026):

- **DYT:** In der frühen Entwicklung war der Chiller als **kombiniertes Kühl- und Heizgerät** geplant. Daher stammt die technische Zeichnung auf dem DYT-Instagram mit zwei Anzeige-LEDs „COOLING“ und „HEATING“, laut DYT eine der allerersten Entwurfsskizzen. Verkauft wird nur die Kühlversion mit einer LED. **Gründe für das Streichen:** Die Sicherheitszertifizierung ist von Land zu Land unterschiedlich, und die Heizfunktion hätte Mehrkosten verursacht, obwohl es günstige Heizstäbe gibt.
- **Zensui:** Das KAKErU ist ein reines Kühlgerät. Eine Version mit Kühlen und Heizen ist nicht beschlossen.
- **DYT, zweite Mail (28.10.2026):** In der frühen Entwicklung hat DYT eine **Steuerplatine gebaut, die erfolgreich kühlen und heizen konnte**. In Serie ging sie nie. Änderungen am Original genehmigt DYT grundsätzlich nicht. Für einen Eigenumbau mit Heizen nennt DYT **zwei Bedingungen**:
  1. **Ein robuster Übertemperaturschutz.**
  2. **Genug Wasserströmung an den Metallrohren.** Sonst staut sich die Wärme in den Rohren, und sie können gefährlich heiß werden.
- **Bedeutung für uns:** Die Gründe für das Streichen sind Zertifizierung und Kosten, nicht die Technik, und bei DYT hat das Heizen im Prototyp funktioniert. Das spricht nicht gegen das Heizen per Umpolen. Eine Freigabe des Herstellers gibt es aber nicht, der Heizbetrieb läuft auf eigene Verantwortung. Die zwei Bedingungen von DYT sind Voraussetzung für Stufe 4. Wie sie umgesetzt werden, ist offen ([open_questions](../../project/open_questions.md)). Heute gibt es beim Peltier-Heizen keine Grenze außerhalb der Firmware, nur den Hauptschalter (V6). Die Rolle: Der Heizer (E71) ist der primäre Winterheizer, Peltier-Heizen der Backup-Pfad ([control](../../software/firmware/control.md)). Ob Peltier-Heizen den Heizer später ganz ersetzt, klärt Stufe 4 des Stufenplans ([project_plan](../../project/project_plan.md)).

**Zu prüfen:** Der Kühlkörper zieht im Heizbetrieb Wärme aus der Raumluft und wird dabei kälter als der Raum. Fällt er unter den Taupunkt, kondensiert Wasser an den Rippen, direkt neben der Elektronik. Bei den kleinen Leistungen im Winter vermutlich unkritisch, aber messen. Gegenmittel: Heizen per Peltier nur, solange der Kühlkörperfühler über einem Mindestwert bleibt. Sonst übernimmt der Heizer, der ohnehin der primäre Winterheizer ist ([heating](heating.md)).

## Mechanik und Einbauort

- **Rohre in Filterkammer 2.** Dort liegen laut Hersteller drei Schwämme, der oberste ist der Grobfilter ([paludarium](../../industrial_design/paludarium.md)). Ob die vier Rohre daneben passen oder Schwämme gekürzt oder umsortiert werden müssen, ist offen ([open_questions](../../project/open_questions.md), „Platz in Filterkammer 2“). K2 ist auch ein möglicher Platz für die Füllstandssensoren (Einbauort in [water_level](../sensors/water_level.md)). Das wird eng. Der Heizer sitzt im Durchgang zwischen K1 und K2 (E71).
- **Temperaturfühler nicht direkt neben die Rohre** und nicht neben den Heizer, sonst messen sie die lokale Kälte oder Wärme statt der Beckentemperatur.
- **Kondensat im Kühlbetrieb:** Der Rohrblock und die Rohre oberhalb der Wasserlinie sind kalt und beschlagen. Was an den Rohren herunterläuft, tropft ins Becken. Für den Rohrblock in der Brücke und die Elektronik darunter gibt es eine Rinne ([enclosure](../../industrial_design/enclosure.md)). Kaltseite isolieren (das Original hat dort eine schwarze Schaumstoffplatte).
- **Das eigene Gehäuse ist ein Rucksack hinter dem Becken** (E78), die übrige Elektronik sitzt unter dem Kühlkörper. Folgen für Kondensat, Nebel aus K1 und Abluft stehen in [enclosure](../../industrial_design/enclosure.md).
- **Halt am Becken:** Das Original klemmt sich über die Kante („Snap on“). Das passt zur Regel, das Becken nicht zu bohren oder zu bekleben. Die Klemmung im eigenen Gehäuse übernehmen. Gewicht und Hebel auf das 5-mm-Glas beachten.

## Quellen

- KAKErU bei Zensui, japanische Produktseite: zensui.co.jp/products/cooler/kakeru.html (Adresse aus der Recherche, nicht erneut geprüft). Daher stammen die Angaben mit `[Zensui]` und die Tabelle von Zensui unter „Kühlleistung“.
- Datenblatt des AQ-75C, Shop-Hinweise von DYT und die Typenschilder von Gerät und Original-Netzteil: Herkunft nicht notiert. Die genutzten Werte stehen oben mit `[Typenschild]`, `[Shop-Hinweise DYT]` und unter „Angabe von DYT“.
- Mails von DYT (26. und 28.10.2026) und Zensui (26.10.2026) an den Nutzer: liegen beim Nutzer. Der Inhalt steht oben unter „Laufzeit am Stück“ und „Heizen durch Umpolen“, gekennzeichnet mit `[DYT, Mail]` und `[Zensui, Mail]`.
