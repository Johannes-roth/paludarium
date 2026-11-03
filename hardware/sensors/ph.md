---
type: thema
status: aktuell
description: Warum es keine pH-Sonde im Gerät gibt und was das für das Handmessgerät und den Rest des Konzepts bedeutet.
updated: 2026-11-03
decisions: [E33]
---
# pH-Wert

## Erkenntnis: Die pH-Elektrode ist ein Verschleißteil

Eine pH-Elektrode wird **sicher kaputtgehen**. Die Qualität entscheidet nur, wie oft man kalibrieren muss und wann sie ersetzt werden muss.

**Warum sie altert:** Eine pH-Elektrode besteht aus zwei Halbzellen, der Messelektrode (dünne Glasmembran) und der Referenzelektrode (meist Silber/Silberchlorid in KCl-Elektrolyt, mit einem Diaphragma zum Wasser hin). Gemessen wird die Spannung zwischen beiden. Die Glasmembran wird mit der Zeit träger, der eigentliche Schwachpunkt ist aber fast immer die **Referenzseite**: Das Diaphragma verstopft durch Biofilm, Proteine oder Ausfällungen, und der Elektrolyt verdünnt sich oder wird verunreinigt. In nährstoffreichem, biologisch aktivem Aquarienwasser ist genau das das Hauptproblem.

**Was Kalibrieren leistet:** Es korrigiert den **Offset** (Spannung bei pH 7, ideal 0 mV) und die **Steilheit** (theoretisch 59,16 mV pro pH-Einheit bei 25 °C). Es korrigiert **nicht**: träge Ansprechzeit, verrauschte Werte, Nichtlinearität an den Skalenenden und vor allem nichts in der Zeit *zwischen* zwei Kalibrierungen.

**Gesundheitszustand ablesen:** Offset und Steilheit aus der Kalibrierung *sind* der Zustand der Elektrode.

| Steilheit | Zustand |
|---|---|
| 95–102 % | Neu / gesund |
| 85–95 % | Brauchbar, öfter kalibrieren |
| < 85 % | Ersatz beschaffen |
| < 80 % | Unbrauchbar |

Ein Offset über ±30 mV bei pH 7 deutet auf ein Problem der Referenz hin, selbst wenn die Steilheit noch gut ist.

**Bauarten unterscheiden sich:**
- **Einfach- vs. Doppelkammer-Referenz** (single/double junction): Doppelkammer ist deutlich robuster gegen Vergiftung durch Sulfide und Proteine, im Aquarium ein echter Vorteil.
- **Diaphragma:** Keramik ist Standard, verstopft aber am ehesten. PTFE oder offene Diaphragmen sind unempfindlicher gegen Schmutz, teils aber driftanfälliger.
- **Gelgefüllt vs. nachfüllbar:** Gel ist wartungsfrei, aber Verschleißteil im Wortsinn. Nachfüllbare halten länger, brauchen frisches KCl und aufrechte Einbaulage.
- **ISFET/Feststoff:** Ohne Glasmembran, robust, trocken lagerbar, driften aber trotzdem über die Referenz und sind teurer.

**Realistische Lebensdauer im Aquarium:** gelgefüllte Standardelektrode 6–12 Monate, ordentliche Industriesonde mit Doppelkammer-Referenz eher 18–24 Monate. DFRobot gibt für seine Industriesonde im Dauerbetrieb mehr als ein halbes Jahr an, je nach Wasserqualität.

## Konsequenz: keine pH-Sonde im Gerät (E33)

**pH wird einmal pro Woche manuell mit einem externen Messgerät gemessen.** Der Wert wird als manueller Eintrag auf der Plattform erfasst.

Begründung:
- Eine Dauersonde ist teuer (Kits ca. 65–175 $, im Konzept sogar doppelt plus Isolatorboards) und muss alle 6–24 Monate ersetzt werden.
- Man kann sich trotzdem nicht auf sie verlassen: Um unbemerkte Drift zu erkennen, müsste man ohnehin regelmäßig von Hand gegenprüfen. Dann kann die Handmessung auch gleich die Messung sein.
- Weniger Bauteile im Wasser, keine galvanische Trennung pH ⟷ Leitwert, weniger Kalibrieraufwand.
- Passt zu „Reasonable bleiben“: Der pH-Wert ändert sich in einem eingefahrenen Becken langsam.

## Was die Erkenntnisse für das Handmessgerät bedeuten

Das Handmessgerät hat dieselbe Art Elektrode und altert genauso. Deshalb:
- **Kalibrierwerte mitschreiben** (Steilheit und Offset mit Datum, sofern das Gerät sie anzeigt), z. B. als Eintrag auf der Plattform. Elektroden sterben nicht plötzlich, man sieht die Verschlechterung Monate im Voraus.
- **Gelegentlicher Einpunkt-Check** mit pH-7-Puffer: nicht kalibrieren, nur ablesen.
- **Unabhängige Gegenprobe:** Mit einem KH-Tropfentest lässt sich aus pH und KH der CO2-Gehalt berechnen. Das kann die Plattform übernehmen und ergibt gleichzeitig eine Plausibilitätsprüfung.
- Beim Kauf auf **Doppelkammer-Referenz** und eine **tauschbare Elektrode** achten.

## Folgen für den Rest des Konzepts

Ohne pH-Sonde ist das CO2 rein zeitgesteuert, und das Gerät hat keine eigenen CO2-Diagnosen. Was das für Dosierung, Diagnosen, Ausfälle und Wartung heißt, steht in [03](../../docs/konzept/03_firmware_und_betrieb.md) und [co2](../actuators/co2.md). Die Gegenüberstellung mit dem verworfenen pH-Konzept steht im [Archiv](../../docs/archiv/09_ph_konzept_alt.md#aus-09-folgen-für-den-rest-des-konzepts).

**Bewusst akzeptiert:** Das Gerät merkt nicht selbst, wenn die CO2-Flasche leer ist oder zu viel CO2 ins Wasser geht. Eine leere Flasche ist für die Tiere ungefährlich. Gegen Überdosierung schützt die passive Drossel (Ebene 3). Deshalb ist die konservative Einstellung des Nadelventils besonders wichtig.

Die angesehenen pH-Sensoren stehen im [Archiv](../../docs/archiv/09_sensorik_recherche.md#angesehene-ph-sensoren), das verworfene pH-Konzept mit den Textstellen, die dafür aus den anderen Dateien verschoben wurden, ebenfalls ([altes pH-Konzept](../../docs/archiv/09_ph_konzept_alt.md)).
