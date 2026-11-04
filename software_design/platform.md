---
type: thema
status: aktuell
description: "Plattform aus Backend und Web-App: was sie können muss, Backend-Kandidaten, Wächter, App oder Web-App, Stufenplan und Kosten."
updated: 2026-11-04
decisions: [E23, E24, E25, E26, E27, E50, E52, E53, E54, E55]
---
# Plattform

## Was die Plattform können muss

Die Web-App ist im Alltag die **Zentrale** (E50). Alles, was man in Apple Home auslösen oder einstellen kann, geht auch hier. Vom Gerät geht hier alles, was ohne Davorstehen sinnvoll ist. **Nur am Gerät** gibt es, was man vor Ort sehen muss: Watchdog-Sperre aufheben (E53) und Bauteiltest ([device_use](../ux_design/device_use.md)).

**Daten und Auswertung**
- **Messwerte speichern** und als Verlauf anzeigen.
- **Ein Ereignisprotokoll auf einer Zeitachse:** automatische Ereignisse vom Gerät (Diagnosen, Alarme, Ausfälle, Wartungsmodus) und manuelle Einträge (wöchentliche pH-Messung, Tropfentests wie KH, Kalibrierwerte des pH-Handmessgeräts, Düngung, Wasserwechsel, Tank aufgefüllt, Sensoren gereinigt). Genau das kann keine Einzellösung.
- **Einträge nach dem Wartungsmodus:** Beim Beenden kommt eine Push-Nachricht, man trägt ein, was gemacht wurde. Einen Tankwechsel ohne Wartungsmodus trägt man hier ebenfalls ein (E55).
- **Erinnerungen:** teils nach Kalender (z. B. wöchentliche pH-Messung), teils nach Bedarf (z. B. Leitwerttrend → Wasserwechsel bald fällig).
- **Langzeit-Diagnosen** (Verdunstung, Trends, Verbrauch, Verlauf der manuellen pH-Messungen, optional CO2-Gehalt aus pH und KH).

**Einstellungen, die ans Gerät gehen** (das Gerät speichert eine Kopie)
- Fallback-Uhrzeit für den Tagesbeginn, Lichtdauer.
- **Grenzwerte pro Messwert:** Stufen (Info, Warnung, Alarm) nach oben und unten, was als „schlimmer“ zählt (z. B. +1 °C) und die Erinnerungszeiten nach dem Quittieren. Frei einstellbar, ohne feste Schranken in der Firmware (E16, E52).

**Bedienen und Auslösen**
- **Tagesstart** auslösen und zurücksetzen (E18).
- **Aktionen** wie am Gerät (z. B. Nebel, nachfüllen, düngen) und eine **laufende Aktion stoppen**, auch eine automatische Nebelsession (E57).
- **Wartungsmodus** starten, **verlängern** und beenden (E56).
- **Geführte Kalibrierung** von Pumpen und Leitwertsonde. Schaltet automatisch den Wartungsmodus ein, das Gerät führt nur aus (E54). Für den Leitwert zeigt die Web-App den aktuellen Messwert live. Die Kalibrierung speichert das EZO-Board selbst, das Gerät schickt nur die Kalibrierbefehle (E69).
- **ATO-Fehler freigeben** (E53).
- **Watchdog-Sperre anzeigen:** dass gesperrt ist, warum, und dass man am Encoder freigeben muss (E53).
- **Probealarm** per Button: Testalarm über alle Kanäle, danach die Anzeige, welcher Kanal funktioniert hat (E27).

**Im Hintergrund**
- **Wächter** (Heartbeat): Alarm, wenn sich das Gerät nicht mehr meldet.
- **Push-Nachrichten** an iPhone und iPad, mit Reaktionsmöglichkeit („Gesehen“), die an das Gerät zurückgeht.
- Zugriff von **iPhone und iPad**, auch von unterwegs.

## Ja, es braucht einen Server

Fast alles oben muss passieren, während das iPhone in der Tasche liegt: Daten annehmen, Erinnerungen auslösen, Heartbeat überwachen, Push verschicken (Push geht immer vom Server über Apple an das Gerät).

**Die App ist nur das Fenster, der Server ist das Gehirn.** Deshalb: **Backend zuerst und sauber**, alle Logik dort, nicht im Frontend.

Den Server muss man nicht selbst betreiben. Ein **Backend-as-a-Service** liefert Datenbank, Login und kleine Funktionen fertig, ohne Betriebssystem-Pflege, und eignet sich gut fürs Vibe-Coding.

## Leitprinzip: so wenige Dienste wie möglich

Jeder zusätzliche Account, jedes Abo, jede geänderte Preisstufe ist eine Fehlerquelle.

- **Kern:** ein einziges Backend, das möglichst auch die Web-App hostet.
- **Kein separater MQTT-Broker:** Das Gerät spricht direkt mit dem Backend.
- **Kein Pushover** (V13 in [decisions](../project/decisions.md)).
- **Wächter:** Standard ist eine zeitgesteuerte Funktion im eigenen Backend. Siehe unten.

## Backend: Kandidaten (Stand Oktober 2026)

| | Supabase | Firebase |
|---|---|---|
| Datenbank | SQL (Postgres), gut für Messreihen und Diagramme | Dokumentdatenbank, Abrechnung pro Lese-/Schreibvorgang |
| Kostenlose Stufe | 2 Projekte, 500 MB Datenbank. **Pausiert nach 7 Tagen Inaktivität** | Spark-Plan mit festen Tageslimits |
| Bezahlt | Pro ab ca. 25 $/Monat, ohne Pausieren | Blaze, nutzungsbasiert |
| Web-App-Hosting | Nicht enthalten → zusätzlicher Hoster nötig | **Enthalten** |
| Sonstiges | Open Source, Umzug auf eigenen Server möglich. Sehr verbreitet bei KI-Coding-Werkzeugen | Ein Anbieter für Datenbank, Hosting, Funktionen und Push |

**Noch offen**, die Frage steht in [open_questions](../project/open_questions.md) („Plattform“). Fachlich passt Supabase besser zu Messreihen. Beim Prinzip „wenige Dienste“ hat Firebase einen Vorteil, weil Hosting und Push dabei sind. Preise und Limits vor der Entscheidung erneut prüfen.

### Worauf achten

- **Pausieren bei Inaktivität (Supabase Free):** Solange das Gerät Daten schickt, kein Problem. Aber bei einem langen Stromausfall im Urlaub würde das Backend schlafen gehen, und mit ihm der Wächter.
- **Datenmenge:** Zehn Messwerte pro Minute ≈ gut 5 Mio. Zeilen pro Jahr, das füllt 500 MB in etwa einem Jahr. **Lösung: alte Daten verdichten** (letzte Wochen minütlich, danach 15-Minuten- oder Stundenmittel). Ab welchem Alter welche Auflösung gilt, ist offen ([open_questions](../project/open_questions.md), „Datenverdichtung“).

## Der Wächter

| Variante | Vorteil | Nachteil |
|---|---|---|
| **Intern (Standard):** zeitgesteuerte Funktion im eigenen Backend prüft „zuletzt gesehen“ | Kein zusätzlicher Dienst | Wächter und Backend können gemeinsam ausfallen (Bug, Pausieren, Ausfall) |
| **Extern (Idealzustand):** Dienst wie Healthchecks.io, das Gerät pingt ihn zusätzlich an | Unabhängig vom eigenen Backend; Stromausfall-Alarm funktioniert auch bei Backend-Problemen | Weiterer Account, weitere Abhängigkeit |

Abwägung: Wie viele Accounts und Abos ist die zusätzliche Unabhängigkeit wert? Beginnen mit intern, extern als optionaler Ausbau (E26). Ob er extern ausgebaut wird und wie lange Stille bis zum Alarm gilt, ist offen ([open_questions](../project/open_questions.md), „Wächter“).

## App oder Web-App?

| | Web-App (PWA) auf dem Home-Bildschirm | Native iOS-App |
|---|---|---|
| Plattformen | Ein Code für iPhone, iPad, jeden Browser | iPhone und iPad |
| Verteilung | Kein App Store, keine Gebühr | Apple-Entwicklermitgliedschaft ca. 99 €/Jahr (sonst laufen selbst installierte Apps nach Tagen ab und es gibt keine Push) |
| Push | Ja, aber **nur wenn zum Home-Bildschirm hinzugefügt** | Ja |
| Aktionsknöpfe in der Mitteilung (Gesehen, Erledigt) | Laut aktuellen Übersichten **nein** bei Safari, nur in der App | Ja |
| Zeitkritische Mitteilungen | Nein | Ja |
| Widgets, Live-Aktivität (z. B. Wartungs-Countdown) | Nein | Ja |
| Kurzbefehle-Integration | Eingeschränkt | Ja (auch für die Aufwach-Automation) |
| Kritische Hinweise (durchbrechen Stumm/Fokus) | Nein | Nur mit Apple-Genehmigung, für Hobbyprojekte unrealistisch |

## Stufenplan

1. **Backend zuerst.** Es ist das eigentliche Produkt.
2. **Web-App als erstes Fenster.** Schnell gebaut und geändert, läuft auf iPhone und iPad sofort.
3. **Native App später**, wenn klar ist, was im Alltag wirklich gebraucht wird. Das Backend bleibt, also kein Neuanfang, nur ein schöneres Fenster.

## Kosten (grobe Ersteinschätzung, Stand Oktober 2026)

| Posten | Kosten |
|---|---|
| Backend (kostenlose Stufe) | 0 € |
| Web-App-Hosting | 0 € (bei Firebase enthalten, sonst kostenlose Stufe eines Hosters) |
| Apple TV | Einmalig (Hardware) |
| Native App (später) | ca. 99 €/Jahr |
| Backend Pro (falls nötig) | ca. 25 $/Monat (Supabase) bzw. nutzungsbasiert (Firebase) |

**Realistischer Start: 0 € im Monat.** Für ein einzelnes Becken bleibt das vermutlich lange so.
