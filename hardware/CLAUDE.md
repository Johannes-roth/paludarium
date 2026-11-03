# CLAUDE.md für `hardware/`

Projektkontext für Claude in `hardware/`. Claude Code lädt diese Datei, wenn es hier arbeitet, die [CLAUDE.md im Hauptordner](../CLAUDE.md) gilt weiter.

## Wo was steht

- **Pins, Leitungen, Bauteilwerte:** nur in [`connection_table.md`](connection_table.md). Wer Firmware schreibt, liest dort den Abschnitt „Folgen für die Firmware“.
- **Aufbauplan und maschinenlesbare Netzliste:** [`assembly_plan/`](assembly_plan/README.md), erzeugt aus der Verbindungstabelle. Nach jeder Änderung an der Tabelle `python3 hardware/assembly_plan/build.py` laufen lassen und die erzeugten Dateien mit committen. Meldet das Skript Hinweise, sind das Unstimmigkeiten in der Tabelle.
- **Was passiert, wenn ein Bauteil ausfällt:** [`failure_analysis.md`](failure_analysis.md).
- **Was bestellt wird (Prio 1–4):** [`order_list.md`](order_list.md), erzeugt von Hand aus den Bauteillisten der Verbindungstabelle.
- **Preismatrix (Module bei jedem Händler, Kleinteile seit Durchgang 3 nur bei DigiKey (E130), wird in Durchgängen gefüllt):** [`price_matrix.md`](price_matrix.md). Arbeitsweise steht unten in der Datei. Prüfregeln für jede Zeile, Octopart-Exporte und Prüfskript in [`octopart/`](octopart/).

## Arbeitsweise

- **Bestellungen:** „vorhanden“ oder „liegt bei“ gilt erst, wenn der Nutzer nachgesehen hat. Vor jeder Bestellung den Abschnitt „Damit nichts fehlt“ in der Bestellliste durchgehen. Ein Teil kommt erst ins Konzept, wenn es bei mindestens zwei Händlern für Privatkunden lieferbar ist und nicht ausläuft (E131).
