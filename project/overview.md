---
type: overview
status: current
description: Einstieg ins Projekt mit Zweck, Leitprinzipien, dem System auf einen Blick und dem Stand des Projekts.
decisions: [E1, E2, E5, E6, E9, E14, E25, E58]
---
# Smartes Nano-Paludarium – Projektübersicht

## Worum es geht

Ein vollautomatisiertes Nano-Paludarium (Wasser- und Landteil) im Schlafzimmer. Es hält die Wassertemperatur bei ca. 22 °C, füllt verdunstetes Wasser nach (ATO), dosiert CO2 und Dünger und erzeugt Nebel. Es soll **allein zuverlässig funktionieren** und gleichzeitig ein **vernetztes Smart Device** sein: mit eigener Plattform für Logging, Protokoll und Erinnerungen und mit Anbindung an Apple Home.

Motivation: Auf dem Markt gibt es nur Einzellösungen (ATO hier, Dosierpumpe da), die nichts voneinander wissen. Dieses Gerät kennt alles gleichzeitig. Außerdem ist es ein Lernprojekt: Vibe-Coding, Hardware, 3D-Druck.

Das Gerät wird um ein vorhandenes Becken gebaut: **DOOA System Terra 30** (30 × 30 × 40 cm, ca. 10 L, Filter hinter der Rückwand) mit Mistflow-Nebler und Sol-Stand-G-Leuchte. Details in [industrial_design/paludarium.md](../industrial_design/paludarium.md).

## Die Leitprinzipien

Diese Prinzipien stehen über allen Einzelentscheidungen. Wenn später eine neue Frage auftaucht, sollte die Antwort zu ihnen passen.

1. **Die Tiere hängen von nichts ab außer dem Gerät.** Alles Lebenswichtige läuft lokal. WLAN, Apple Home und Cloud bringen nur Komfort (*graceful degradation*).
2. **Das Gerät hat immer das letzte Wort.** Apple Home und Plattform äußern Wünsche, das Gerät prüft sie gegen seine eigenen Grenzen.
3. **Sichere Zustände werden in Hardware festgelegt**, nicht in Software. Für die gefährlichsten Fehler gibt es eine Barriere außerhalb der Firmware. Sicher heißt meist „aus“, bei der Umwälzpumpe als Lebenserhaltung aber „an“ (E5, E58).
4. **Nach einem Fehler wird nichts nachgeholt.** Neustart in einen definierten Zustand, dann normal weiter.
5. **Calm Tech.** Dunkel und still ist der Normalzustand. Das System wird nur so laut, wie es die Lage erfordert, und eskaliert schrittweise.
6. **So wenige Dienste wie möglich.** Jeder Account, jedes Abo und jeder Fremddienst ist eine zusätzliche Fehlerquelle.
7. **Reasonable bleiben.** Die realistischen Fehler abfangen, kein Atomkraftwerk bauen.

## Das System auf einen Blick

```
┌──────────────────────────────────────────────────────────────┐
│ SCHICHT 3 · CLOUD-PLATTFORM (Komfort, Gedächtnis)            │
│ Backend: Messwert-Historie, Ereignisprotokoll, Erinnerungen, │
│ Einstellungen, Wächter (Heartbeat), Push-Nachrichten         │
│ Web-App (PWA) auf iPhone & iPad                              │
└───────────────▲──────────────────────────────────────────────┘
                │ Gerät baut Verbindung von innen nach außen auf
┌───────────────┴──────────────────────────────────────────────┐
│ SCHICHT 2 · HEIMNETZ (Koordination, lokal)                   │
│ Apple TV als Home-Hub · Matter über WLAN                     │
│ iPhone-Aufwach-Automation · Matter-Steckdose (Beckenlicht)   │
└───────────────▲──────────────────────────────────────────────┘
                │ Matter
┌───────────────┴──────────────────────────────────────────────┐
│ SCHICHT 1 · GERÄT (Leben, autark)                            │
│ ESP32 · Regelung · Sicherheitsregeln · Diagnosen · RTC       │
│ LED-Matrix, Encoder mit Druckfunktion, Piezo                 │
│ Externer Watchdog + Hauptschalter · Thermostat im Heizer     │
└───────────────▲──────────────────────────────────────────────┘
                │ 12 V
        Externes Tischnetzteil (hinter dem Schrank)
```

Fällt Schicht 3 aus, fehlen Statistik und Erinnerungen. Fällt Schicht 2 aus, steuert man am Gerät selbst und das Licht schaltet nicht automatisch. Den Tieren passiert in keinem Fall etwas.

Die Begriffe im Schaubild kurz erklärt: Der **ESP32** ist ein kleiner Mikrocontroller mit WLAN, das „Gehirn“ des Geräts. Die **RTC** (*Real-Time Clock*) ist eine Uhr mit eigener Batterie, sie läuft auch ohne Strom und Internet weiter. Der **Watchdog** ist ein kleiner Aufpasser-Chip: Meldet sich die Firmware nicht mehr, schaltet er die Lasten ab und startet neu. Der **Hauptschalter** ist ein elektronischer Schalter vor den kritischen Lasten, er ist nur an, wenn ESP32 und Watchdog zustimmen. Bedient wird das Gerät über einen **Encoder**, einen drückbaren Drehknopf mit Rasten, Töne kommen von einem **Piezo**, einem kleinen Tongeber. **Matter** ist ein offener Smart-Home-Standard, über den das Gerät mit Apple Home spricht. Der **Home-Hub**, hier ein Apple TV, führt die Apple-Home-Automationen zu Hause aus. Die **PWA** ist eine Webseite, die sich auf dem Home-Bildschirm wie eine App verhält. Beim **Heartbeat** meldet sich das Gerät regelmäßig beim Backend, bleibt die Meldung aus, schlägt der Wächter Alarm. Zum Nachschlagen stehen diese und weitere Begriffe im [Glossar](glossary.md).

## Wo das Projekt steht

- **Konzept:** Die Hardware-Komponenten sind gewählt, die Teile für Prio 1–4 sind bestellt (31.10.2026, [Bestellliste](../hardware_design/procurement/order_list.md)). Das Interaktionskonzept am Gerät steht (E59–E66). Noch kein Code im Repo.
- **Vorgehen:** agil in Stufen (E72). Reihenfolge und Prioritäten stehen in [project_plan](../project/project_plan.md), Heizen und Kühlen kommen zuletzt.
- **Technik-Review durchgeführt, mit Lücken** ([Protokoll im Archiv](../archive/15_review_protokoll.md)): [Verbindungstabelle](../hardware_design/connection_table.md), [Ausfallanalyse](../hardware_design/failure_analysis.md), Checkliste nach Fehlerklassen und zweiter Blick von außen. Was er nicht oder nur grob geprüft hat, steht in [open_questions](../project/open_questions.md), „Review“, und wird vor dem jeweiligen Schritt nachgeholt.
- **Umbau des Repos:** Teil A (Funde aus dem Technik-Review), Teil B (neue Struktur und Doku-Review) und aus Teil C der Schritt C1 (Glossar, Verbindungstabelle und Aufbauplan auf Englisch) sind abgeschlossen, Einzelheiten in [log.md](../log.md). Offen sind der Rest von Teil C (Übersetzung ins Englische, E125) und Teil D (Vorbereitung auf den Code), Plan in [project_plan](../project/project_plan.md#umbau-des-repos-e107), „Umbau des Repos“.
- **Als Nächstes:** Aufbau auf dem Breadboard, beginnend mit dem Display ([project_plan](../project/project_plan.md)). Vor dem ersten Code: die offenen Vorschläge aus dem zweiten Blick entscheiden ([open_questions](../project/open_questions.md), „Review“), dann Teil D des Umbaus, der Rest von Teil C kann parallel laufen.
- **Größte offene Entscheidung für die Umsetzung:** der Backend-Dienst ([platform](../software_design/platform.md)). Alle übrigen offenen Fragen stehen in [open_questions](../project/open_questions.md).
