---
type: thema
status: aktuell
description: "Anbindung an Apple Home über Matter: Rolle von Apple Home, Modi statt Bauteile, Aufwachen und Licht, Einrichtung."
updated: 2026-11-04
decisions: [E18, E19, E20, E21, E22, E50]
---
# Apple Home und Matter

## Rolle von Apple Home

**Im Alltag ist die Web-App die Zentrale, Apple Home nur Zusatz (E50).**

- Apple Home liefert nur, was die Web-App nicht kann: **Signale aus dem Apple-Ökosystem** (Schlafrhythmus, Aufwachen) und die **Verbindung zur Matter-Steckdose** der Lampe.
- Bequeme Dinge wie „Tag starten“ darf es in Apple Home **zusätzlich** geben, aber nie nur dort. Alles, was in Apple Home geht, geht immer auch in der Web-App.
- Messwerte und Bedienung gehören auf die eigene Plattform ([platform](platform.md)). Was zusätzlich in Apple Home sichtbar ist, ist Nice-to-have.
- Die **Einrichtung** über Apple Home ist in Ordnung (siehe unten).

**Hub:** Ein neues Apple TV (geplant) dient als Home-Hub. Automationen laufen darauf lokal, auch ohne Internet, solange WLAN und Apple TV laufen.

## Was Apple Home versteht

Apple Home kennt nur eine feste Liste von Standard-Gerätetypen (Lampen, Steckdosen, Schalter, Thermostate, verschiedene Sensoren). Eigene Gerätetypen gibt es nicht, und selbst offizielle Matter-Typen werden nicht immer angenommen (bekanntes Beispiel: Matter-Wasserventil wird abgelehnt).

→ Das Gerät tritt als **Sammlung von Standardbausteinen** auf. pH, Leitwert, Füllstände und Diagnosen lassen sich nicht darstellen und gehören auf die Plattform.

## Modi statt Bauteile

Nach außen werden **Absichten** freigegeben, keine Aktoren:

| In Apple Home | Zweck |
|---|---|
| Schalter „Tag beginnt“ | Empfängt den Aufwach-Trigger vom iPhone. Von Hand einschalten = Tag starten, ausschalten = Tagesstart zurücksetzen (E18, ob Apple Home das zulässt, ist offen, siehe unten). Doppelt zur Web-App |
| Sensor „Licht soll an sein“ | Steuert über eine Automation die Licht-Steckdose |
| Schalter „Nachtruhe“ | Optional |
| Schalter „Nebel erlaubt“ | Optional (Nice-to-have) |
| Schalter „Wartung“ | Optional |
| Temperatursensor | Optional (Nice-to-have) |
| Leckage-/Alarmsensor | Optional, zusätzlicher Benachrichtigungsweg unabhängig vom eigenen Backend |

**CO2-Ventil, ATO-Pumpe und Heizung tauchen in Apple Home nicht auf.** Passt zum Prinzip „das Gerät hat das letzte Wort“.

**Optional, nicht Teil des Geräts: Leckagesensor unter dem Becken.** Ein eigener Apple-Home-Sensor als zusätzliche Sicherheit, unabhängig vom ESP32 und vom Backend (V58). Kandidat: **IKEA KLIPPBOK** (Matter über Thread, kein IKEA-Hub nötig, eigener Signalton auch ohne Verbindung, ca. 7 €, zwei AAA-Batterien). Braucht einen Home-Hub mit Thread, z. B. Apple TV 4K mit 128 GB. Ein Test nennt gelegentliche Verbindungsabbrüche nach dem Koppeln.

Welche Matter-Gerätetypen sich jeweils am besten eignen, auch für den Schalter „Tag beginnt“, muss am Prototyp getestet werden ([open_questions](../project/open_questions.md), „Apple Home“).

## Ablauf: Aufwachen und Licht

**Das Gerät ist das Gehirn, Apple Home ist nur das Relais.**

```
iPhone: Schlafmodus endet / Wecker
   │  Kurzbefehle-Automation „Beim Aufwachen“
   ▼
Apple Home: setzt Schalter „Tag beginnt“ am Gerät
   ▼
Gerät: berechnet den Tag (Licht, CO2, Nebel)
   │  setzt Sensor „Licht soll an sein“ = aktiv
   ▼
Apple Home: Automation „Sensor aktiv → Steckdose an“
   ▼
Matter-Steckdose: Beckenleuchte an
   │  … nach 8 Stunden: Sensor inaktiv → Steckdose aus
   ▼
Gerät: Umgebungslichtsensor prüft, ob es wirklich hell ist
```

- Die ganze Logik liegt auf dem Gerät (und den Einstellungen auf der Plattform). Apple Home führt nur zwei sehr einfache Automationen aus.
- Kommt kein Aufwach-Signal, startet das Gerät zur Fallback-Uhrzeit mit dem Default (siehe [operation](firmware/operation.md)).
- Starten und Zurücksetzen gehen immer auch in der Web-App (E50).
- „Beim Aufwachen“ ist eine **persönliche Automation in der Kurzbefehle-App** und läuft auf dem iPhone, nicht auf dem Apple TV.

**Schwachstelle:** Fällt das Apple TV aus, schaltet das Licht nicht. Für einige Stunden keine Gefahr. Das Gerät merkt es über die Diagnose „Licht soll an, aber dunkel“ und warnt.

## Einrichtung

Gilt für ein Gerät, das nur ein Nutzer hat. Am Gerät selbst gibt es dafür keine Funktionen (V36).

- **Koppeln:** Ein noch nicht gekoppeltes Matter-Gerät öffnet das Pairing nach dem Start von selbst. Man scannt den Code mit der Home-App. Dabei übergibt Apple Home per Bluetooth auch die WLAN-Zugangsdaten. Der Code steht auf einem Aufkleber unter dem Gerät und in einer `.env`-Datei, die per `.gitignore` nicht ins Repo kommt. Im Repo selbst steht er nicht, auch nicht, solange es privat ist.
- **Zugang zum Backend:** Wird beim Flashen fest in die Firmware eingetragen. Der Schlüssel kommt dabei aus der `.env`-Datei, nicht aus dem Code im Repo. Damit gehört das Gerät automatisch zum eigenen Konto, ein Verknüpfungscode ist nicht nötig.
- **WLAN-Wechsel** (neuer Router, neues Passwort): Apple Home ändert die WLAN-Daten nicht nachträglich. Deshalb den Speicher des ESP32 per USB am Laptop löschen und neu koppeln. Passiert alle paar Jahre.
- **Werksreset:** genauso, per USB am Laptop.

## Technische Rahmenbedingungen

- **Matter über WLAN**, nicht Thread. Das Gerät braucht WLAN ohnehin für die Cloud.
- **Firmware muss selbst ein Matter-Gerät sein** (z. B. über das Matter-SDK von Espressif). ESPHome fällt weg, weil kein Home Assistant vorhanden ist.
- **Apple-TV-Kauf:** Das Modell mit Ethernet ist auch Thread Border Router (nützlich für spätere andere Geräte). Die günstigere Variante ohne Ethernet hat kein Thread. Für das Paludarium selbst egal. Vor dem Kauf aktuelle Modelle prüfen ([open_questions](../project/open_questions.md), „Apple-TV-Modell“).
- **Zertifizierung:** Für den Eigengebrauch nicht nötig, Apple Home zeigt dann nur die Warnung „nicht zertifiziert“. Erst relevant, wenn das Gerät verkauft werden soll (Kosten für offizielle Matter-Zertifizierung).

## Früh am Prototyp testen

Apple-Ökosysteme halten an solchen Stellen gern Überraschungen bereit. Die Prüfpunkte (Sensor als Auslöser, „Beim Aufwachen“ bei manuell beendetem Schlafmodus, Schalter „Tag beginnt“ als Zurücksetzen, Neukopplung nach USB-Reset) stehen gesammelt in [open_questions](../project/open_questions.md).
