# Aufbauplan

*Angelegt am 28. Oktober 2026.*

Ein interaktiver Plan des ganzen Geräts zum Nachbauen: Die Bauteile sehen ungefähr so aus wie die echten Teile, jede Leitung aus der [Verbindungstabelle](../verbindungstabelle.md) ist eingezeichnet. Er wird **automatisch aus der Verbindungstabelle erzeugt** und enthält selbst keine eigenen Informationen über die Schaltung.

## Dateien

| Datei | Was | Von Hand bearbeiten? |
|---|---|---|
| [`aufbauplan.html`](aufbauplan.html) | Der Plan. Eine einzige Datei, läuft offline im Browser | nein, wird erzeugt |
| [`verbindungen.json`](verbindungen.json) | Maschinenlesbare Netzliste: Bauteile, Leitungen, Verbindungen mit Pins, Prüfhinweise. Grundlage für den späteren KiCad-Schaltplan und die Bestellliste | nein, wird erzeugt |
| [`build.py`](build.py) | Liest die Verbindungstabelle und erzeugt die beiden Dateien oben | ja |
| [`layout.json`](layout.json) | Nur Darstellung: wo ein Bauteil im Bild steht, wie es aussieht, welche Kleinteile zu welchem Bauteil gezeichnet werden, Kabel zu Geräten außerhalb | ja |
| [`template.html`](template.html) | Aussehen und Bedienung des Plans | ja |
| [`route.py`](route.py) | Eckige Leitungsführung und Größe der Bauteile im Bild | ja |

## So bleibt der Plan aktuell

1. Leitungen, Pins und Bauteilwerte **nur in der Verbindungstabelle** ändern.
2. Aus dem Hauptverzeichnis des Repos: `python3 hardware/aufbauplan/build.py`
3. Kommt ein neues Bauteil dazu, das im Bild erscheinen soll (Modul, IC, Anschluss X…), bekommt es in `layout.json` einen Platz. Widerstände, Kondensatoren und Dioden brauchen keinen: Sie erscheinen als Kleinteile beim Bauteil, an dessen Leitung sie stehen.

Das Skript meldet **Hinweise**, wenn die Tabelle nicht in sich stimmt: Leitungen ohne erkanntes Bauteil, Kennzeichen, die in einer Leitung vorkommen, aber in keiner Bauteilliste stehen (und umgekehrt), doppelte Leitungsnummern, Verweise in den Pinbelegungen auf Leitungen, die es nicht gibt, doppelt belegte ESP32-Pins und Bauteile ohne Verbindung. Die Hinweise stehen auch oben rechts im Plan. Mit `--check` endet das Skript mit Fehlercode 1, sobald es Hinweise gibt.

## Wie das Skript die Tabelle liest

- **Bauteile** erkennt es an ihren Kennzeichen (U, Q, M, F, X, LS, JP) und an festen Namen aus `layout.json` → `aliases`, z. B. „ESP32 GPIO15“ → U4, Pin J1-8 oder „`+5V`“ → U1 (der 5-V-Wandler).
- **Netze** wie `+5V` oder `+12V_SW` werden als Leitung von dem Bauteil gezeichnet, das sie erzeugt (U1, Q1 …). Masse ist ein eigener Knoten, gezeigt als ⏚-Zeichen oder als Leitung (siehe „Darstellungen“).
- **Kleine Transistoren** (BC547 usw.) werden dem Bauteil zugeordnet, das sie schalten (`owners` in `layout.json`), z. B. Q10 → Q9. Die Leitung „ESP32 GPIO4 → Q10“ erscheint deshalb als ESP32 → ATO-Schalter.
- **Pins** werden für ESP32, MCP23017, ATtiny85 und die 74HCT245 aufgelöst und im Bild am richtigen Beinchen angeschlossen.
- **Art der Leitung:** Versorgung oder Signal ergibt sich aus den Spalten „Signal / Strom“ und „Ausführung“, die Farbe aus der Spannung, die Dicke aus dem Drahtquerschnitt. „geschaltet“ in der Spalte „Bezug“ wird gestrichelt gezeichnet.

## Darstellungen

- **Eckig** (Standard): Ein Wegfinder legt jede Leitung waagerecht und senkrecht auf ein 8-px-Raster, um Bauteile und Beschriftungen herum. Zwei Leitungen liegen nie auf derselben Spur, außer sie gehören zum selben Netz (gleicher Pin, z. B. der I²C-Bus, oder dieselbe Verteilung, z. B. 5 V vom Wandler U1). Kreuzungen sind erlaubt, werden aber vermieden. Die Wege berechnet `build.py` (dauert ca. 25 s) und speichert sie in `verbindungen.json`.
- **Geschwungen:** direkte Bögen von Bauteil zu Bauteil, kompakter, aber unübersichtlicher.
- **Masse** erscheint als ⏚-Zeichen am Bauteil, wie in Schaltplänen üblich. Der Schalter „Masse als Leitung“ zeigt stattdessen jedes Massekabel bis zum Sternpunkt. Masseleitungen werden zuletzt verlegt, deshalb liegen alle anderen Leitungen in beiden Fällen gleich.
- **„5 V / 3,3 V als Schild“:** blendet die Versorgungsleitungen vom 5-V-Wandler und vom 3,3-V-Pin des ESP32 aus und zeigt stattdessen ein Schild am Bauteil. Für diese Ansicht sind die Wege getrennt berechnet, damit die übrigen Leitungen den frei gewordenen Platz nutzen.

## Grenzen

- Der Plan zeigt, **was womit verbunden ist**, nicht, wo die Teile auf der Platine sitzen. Die Anordnung folgt den Baugruppen der Tabelle.
- Pull-ups, Pull-downs und Kondensatoren sind nicht einzeln gezeichnet. Sie stehen im Detailfeld des Bauteils unter „Kleinteile“ und in den Bemerkungen der Leitung. Für diese Ebene kommt der Schaltplan in KiCad.
- Leitungen mit gemischtem Inhalt (z. B. F04: Versorgung und I²C in einem Stecker) werden als eine Leitung gezeichnet.
