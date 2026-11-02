# Hardware

Die Hardware des Geräts: Bauteile mit ihrem Warum, die Sicherheitsabschaltung, jede Leitung und jeder Ausfall, Bestellung und Aufbauplan.

## Überblick und Stromversorgung

- [Hardware](overview.md) – Hardware des Geräts im Überblick mit Grundsätzen, Komponenten, Systemschema, Pin-Bilanz und passiven Schutzmaßnahmen.
- [Stromversorgung](power_supply.md) – Stromversorgung mit dem externen Netzteil, Strombedarf der 12-V-Schiene und Absicherung jedes Zweigs mit Werten, Bauform und Zusammenspiel mit dem Netzteil.

## Sicherheit

- [Watchdog und Hauptschalter](watchdog_main_switch.md) – Sicherheitsabschaltung mit Hauptschalter (high-side) und externem Watchdog (ATtiny85), wer wann abschaltet und was nach einem Neustart passiert.

## Bauteile

- [Sensoren](sensors/index.md) – Was das Gerät misst und mit welchen Sensoren: Übersicht, Temperatur, Füllstand, Leitwert, und warum es keine pH-Sonde gibt.
- [Aktoren](actuators/index.md) – Was das Gerät schaltet: Pumpen, CO2, Kühlung, Heizung und Nebler.
- [Anzeige und Bedienung](display_and_controls/index.md) – Was am Gerät zu sehen, zu hören und zu bedienen ist: LED-Matrix, Encoder und Tongeber.

## Verbindungen und Aufbau

- [Verbindungstabelle](connection_table.md) – Jede Leitung des Geräts im Zielbild mit der Pinzuordnung von ESP32, MCP23017 und ATtiny, allen Bauteilwerten und den Bauteillisten pro Baugruppe, dazu Stecker, Strombudget, Folgen für die Firmware und Prüfen beim Aufbau.
- [Ausfallanalyse](failure_analysis.md) – Jedes Bauteil mit Ausfallarten, Folgen, Erkennung und Schutz (vereinfachte FMEA), dazu gemeinsame Ursachen und Maßnahmen.
- [Aufbauplan](assembly_plan/README.md) – Interaktiver Plan mit allen Bauteilen und Leitungen und eine maschinenlesbare Netzliste, beides automatisch aus der Verbindungstabelle erzeugt.

## Bestellung

- [Bestellliste Prio 1–4](order_list.md) – Was für Prio 1–4 bei welchem Händler bestellt ist, was schon vorhanden ist oder aus der Werkstatt kommt, was beim Auspacken zu prüfen ist und wie man prüft, dass nichts fehlt.
- [Preismatrix: Module bei jedem Händler, Kleinteile bei DigiKey](price_matrix.md) – Preise und Lager der Module bei jedem Händler und der Kleinteile bei DigiKey, mit Prüfergebnis pro Zelle und der Arbeitsweise, wie die Matrix gefüllt wird.
- [Octopart](octopart/) – Octopart-Exporte, Stückliste, Prüfregeln für jede Zeile der Preismatrix und das Prüfskript `pruefen.py`.
