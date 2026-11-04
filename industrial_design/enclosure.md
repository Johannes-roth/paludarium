---
type: thema
status: aktuell
description: "Randbedingungen für Gehäuse und Kabelführung: Bauform „Rucksack“, Durchführungen, Feuchte, Kondensat, Luftführung, Öffnungen, Aufbau auf Steckplatinen und Stecker."
decisions: [E67, E78, E79, E86, E99]
---
# Gehäuse und Kabelführung (Hinweise)

Das Gehäuse wird iterativ gestaltet. Hier stehen nur die Randbedingungen, die beim Entwurf zu beachten sind. Offene Fragen zum Gehäuse (Material und Hohlbuchsen, Platinen, Knopf, Lichtsensor hinter dem Diffusor, Schallöffnung, SMA-Stecker) stehen in [open_questions](../project/open_questions.md) unter „Gerät und Hardware“, die Luftführung im Rucksack unter „Kühlung“.

- **Bauform „Rucksack“ (E78):** Ein Gehäuse hinten am Becken nach dem Vorbild des AQ-75C, von vorne kaum zu sehen. Von oben nach unten: **Brücke** über der Beckenkante mit Matrix und Encoder, **Kühlkörper** mit Lüfter, darunter Platinen und CO2-Anlage, **ganz unten die Pumpen**. Die Rohre des AQ-75C hängen von der Brücke in Filterkammer 2 ([cooling](../hardware_design/actuators/cooling.md)).
- **Brücke als Durchführung:** Rohre, Sensorkabel, Schläuche und Nebler-Kabel gehen gebündelt von oben ins Wasser. Was an ihnen herunterläuft, tropft ins Becken. Die Unterseite der Brücke liegt aber direkt über der Wasseroberfläche im Nebel: Jede Öffnung dort mit Kabelverschraubung oder Tülle abdichten.
- **Feuchte:** Der Mistflow in K1 nebelt direkt daneben. Elektronik gegen Nebel schützen, Lüfter nicht aus dem Nebelbereich ansaugen lassen.
- **Kondensat:** Die Kaltseite des Peltier-Moduls beschlägt im Kühlbetrieb, im Heizbetrieb der Kühlkörper ([cooling](../hardware_design/actuators/cooling.md)). Kaltseite isolieren. Unter dem Kühlkörper eine **Rinne**, die Tropfen an der Technik vorbei nach außen leitet. Die Firmware kann Kondensat im Heizbetrieb über den Kühlkörperfühler vermeiden, im Kühlbetrieb nur auf Kosten der Kühlleistung. Deshalb ist die Rinne Pflicht.
- **Pumpen ganz unten, Schlitze im Boden:** Löst sich ein Schlauch, läuft die Flüssigkeit nicht über andere Bauteile und sammelt sich nicht im Gehäuse. Der Leckagesensor sitzt darunter vor den Schlitzen (E79).
- **Druckschlauch nach oben:** Von den Pumpen geht der Schlauch an der Technik vorbei zur Brücke. Verstopft der Auslass, baut die Peristaltikpumpe Druck auf, und der Schlauch springt am ehesten an einer Verbindungsstelle ab. Im aufsteigenden Teil keine Verbindungsstellen über der Elektronik, den Schlauch am besten in einem eigenen Kanal an der Rückwand führen.
- **Luftführung:** Im Kühlbetrieb gibt der Kühlkörper weit über 75 W Wärme ab. Abluft weg vom Becken und weg von der Elektronik. Warme Luft steigt zur Brücke mit Matrix und Encoder. Die Zuluft kann vorher an den Wandlern vorbeistreichen und sie mitkühlen.
- **Warme Teile:** CO2-Spule, Wandler, H-Brücke, Hauptschalter (ohne Kühlkörper bis Prio 4 ca. 40 K über der Gehäuseluft, E112). Nicht ohne Luft einschließen.
- **Öffnungen:** Keine sichtbaren Fenster. Matrix und Lichtsensor sitzen innen hinter der dünnen weißen Wand (Spritzwasserschutz, Diffusor). Lichtsensor dort optisch von der Matrix abschotten. Schallöffnung für den Piezo (Tongeber, [buzzer](../hardware_design/display_and_controls/buzzer.md); klein, nicht nach oben, damit kein Wasser hineinläuft), Durchbruch für den Encoder auf der **Oberseite** des Gehäuses, also der Brücke (E67, E78). Gegen Tropfwasser von oben hat der Encoder eine Achs- und Frontplattendichtung (IP68, E68). Maße des Durchbruchs, Wandstärke und Dichtung in [encoder](../hardware_design/display_and_controls/encoder.md).
- **Halt am Becken:** Klemmung über die Kante wie beim Original-AQ-75C. Nicht bohren, nicht kleben ([paludarium](paludarium.md)). Gewicht und Hebel auf das 5-mm-Glas beachten.
- **Schläuche:** CO2, ATO und Dünger durch die Brücke (E78).
- **Sensorkabel:** 2× DS18B20, EC-Sonde mit 3-m-SMA-Verlängerung, 2× Füllstand. SMA-Steckverbindungen trocken führen (im Gehäuse oder sicher oberhalb von Wasser und Nebel). Von oben in die Filterkammern führen, mit Tropfschlaufen, Durchführungen im Gehäuse per Kabelverschraubung.
- **Aufbau auf Steckplatinen (EPLZON, Lochraster 2,54 mm):** Alle Bauteile leben auf diesen Platinen. Module werden nach Möglichkeit **gesteckt statt gelötet**, damit man sie einfach tauschen kann.
  - **Signale und kleine Ströme** (unter ca. 3 A): über Stiftleisten und Buchsenleisten im 2,54-mm-Raster.
  - **Leistungspfade** (über ca. 3 A): **nicht** über Stift- oder Buchsenleisten, die sind meist nur für 3 A ausgelegt. Stattdessen **Schraubklemmen im Raster 5,08 mm** (genau zwei Löcher der Platine). Betrifft die 12-V-Eingangsseite (20 A), Hauptschalter, Verteilung zu den Sicherungen, H-Brücke/Peltier, Heizer und die Eingänge der Wandler. Ein Modul bleibt trotzdem tauschbar: Schrauben lösen, Stiftleiste für die Signale abziehen.
  - **Leistungspfade als Draht** (E86): Für die Kupferbahnen der Platinen ist keine Belastbarkeit angegeben. Alles über ca. 1 A läuft als Draht im Querschnitt der Leitung, direkt von Lötpunkt zu Lötpunkt.
  - Welche Verbindung wie ausgeführt wird, steht in der [Verbindungstabelle](../hardware_design/connection_table.md).
- **Steckverbinder:** Woher jedes Kabel und jeder Gegenstecker kommt (bestellt, vorhanden oder aus der Werkstatt), steht in der [Bestellliste](../hardware_design/procurement/order_list.md) unter „Kabel und Gegenstecker nach außen“.
- **Steckerregel (E99):** Erst mit den mitgelieferten Kabeln aufbauen und testen, danach jedes Kabel, das dauerhaft von der Platine abgeht und unter ca. 3 A führt, auf **JST-XH** umrüsten. An gekauften Teilen wird nichts abgeschnitten. Welcher Anschluss was bekommt: Abschnitt „Connectors“ in der [Verbindungstabelle](../hardware_design/connection_table.md).
- **Steckbare Bauteile:** DIP-Chips (ATtiny85) im IC-Sockel, damit sie sich tauschen und separat programmieren lassen. Sicherungen in Haltern, damit sie sich ohne Löten tauschen lassen.
