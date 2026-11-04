---
type: thema
status: aktuell
description: Schichtenmodell (Gerät, Heimnetz, Cloud), Kommunikation von innen nach außen, wo die Daten liegen und wo Diagnosen und Alarme laufen.
decisions: [E1, E2, E3, E11]
---
# Architektur

## Drei Schichten mit abnehmender Wichtigkeit

| Schicht | Aufgabe | Darf abhängen von |
|---|---|---|
| **1 · Gerät** | Regelung (Temperatur, ATO, CO2, Dünger, Nebel), Sicherheitsregeln, Kurzzeit-Diagnosen, lokale Bedienung, lokaler Alarm, Tagesrhythmus | **Nichts.** Kein WLAN, kein Internet, keine Uhrzeit aus dem Netz |
| **2 · Heimnetz** | Apple TV als Home-Hub, Matter-Kommunikation, Automationen (Aufwachen, Licht) | WLAN, Apple TV. Kein Internet nötig, Matter läuft lokal |
| **3 · Cloud-Plattform** | Langzeit-Historie, Ereignisprotokoll, manuelle Einträge, Erinnerungen, Langzeit-Diagnosen, Push, Wächter, Zugriff von unterwegs | Internet, Backend-Dienst |

**Leitgedanke:** Jede Schicht bringt Komfort dazu, keine ist überlebenswichtig.

## Das Gerät hat das letzte Wort

Befehle von Apple Home oder der Plattform („Nebel an“, „Zieltemperatur 23 °C“) sind **Wünsche**. Das Gerät prüft sie gegen seine eigenen Grenzen und Sicherheitsregeln. Kein Fernbefehl kann zum Beispiel die Heizung bei niedrigem Wasserstand einschalten. Das schützt auch vor Bugs im eigenen Backend.

Sicherheitsrelevante Aktoren (CO2-Ventil, ATO-Pumpe, Heizung) werden nach außen gar nicht einzeln freigegeben, sondern nur als **Modi und Absichten** (siehe [apple_home.md](apple_home.md)).

## Kommunikation Gerät ↔ Cloud: von innen nach außen

Das Gerät baut beim Start selbst eine Verbindung zum Backend auf und hält sie offen. Über diese Leitung laufen beide Richtungen: Messwerte nach oben, Befehle nach unten.

**Warum nicht andersherum (Cloud ruft Gerät an)?**
- Das bräuchte eine Portweiterleitung am Router. Dann wäre das Gerät aus dem ganzen Internet erreichbar und ein mögliches Einfallstor ins Heimnetz.
- Bei vielen deutschen Anschlüssen (DS-Lite, keine eigene öffentliche IPv4) geht es gar nicht.
- Für ein Produkt wäre Router-Konfiguration beim Kunden unzumutbar.

Bild dazu: Der Router ist ein Pförtner, der alles von drinnen nach draußen lässt, aber Unaufgefordertes von draußen abweist. Ein Telefonat, das das Gerät selbst beginnt und nicht auflegt, kommt durch.

**Nebeneffekt:** Reißt die Verbindung ab und das Gerät meldet sich nicht zurück, weiß die Cloud, dass zuhause etwas nicht stimmt (Heartbeat).

**Ohne separaten MQTT-Broker:** Das Gerät spricht direkt mit dem Backend (Prinzip „wenige Dienste“). Der genaue Mechanismus (HTTPS, WebSocket, Realtime-Funktion des Backends) ist offen ([open_questions](../project/open_questions.md), „Kommunikationsweg Gerät ↔ Backend“).

## Wo die Daten liegen

| Ort | Daten |
|---|---|
| **Gerät** | Regelungs-Konfiguration (Grenzwerte, Default-Tagesbeginn, Lichtdauer), aktueller Zustand, Puffer der Messwerte der letzten Tage, Pumpen-Zähler (Restmengen) |
| **Cloud** | Gesamte Historie, Ereignisprotokoll (automatisch + manuell, z. B. die wöchentliche pH-Messung), Kalender/Erinnerungen, Langzeit-Auswertungen |

**Store and forward:** Ist die Verbindung weg, puffert das Gerät die Messwerte lokal und lädt sie später nach. Wie viele Tage in welchem Speicher, ist offen ([open_questions](../project/open_questions.md), „Puffer auf dem Gerät“).

**Daraus folgt:** Das Gerät braucht eine **eigene Uhr (RTC mit Batterie)**. Ohne sie hätten Offline-Daten keinen Zeitstempel, und Zeitpläne wie „nachts kein Nebel“ funktionierten ohne Netz nicht.

**Konfiguration:** Einstellungen werden auf der Plattform bearbeitet, vom Gerät geprüft und dort gespeichert. Das Gerät arbeitet immer mit seiner lokalen Kopie.

## Diagnosen: wo welche Auswertung läuft

| Art | Zeitraum | Ort | Beispiele |
|---|---|---|---|
| Kurzfristig | Minuten bis Stunden | **Gerät** (muss offline gehen, braucht oft Sofortreaktion) | ATO-Timeout, Heizung wirkt nicht, Lüfter blockiert |
| Langfristig | Tage bis Wochen | **Cloud** (braucht Historie, keine Sofortreaktion) | Verdunstungsmuster, Leitwerttrend, Verbrauchsprognosen, Verlauf der manuellen pH-Messungen |

Details zu den Diagnosen: [software_design/firmware/diagnostics.md](firmware/diagnostics.md). Zum pH-Wert siehe [hardware_design/sensors/ph.md](../hardware_design/sensors/ph.md).

## Alarmierung über die Schichten hinweg

**Wichtigste Erkenntnis:** Jede Push-Nachricht auf ein iPhone läuft über Apples Server. Ohne Internet gibt es grundsätzlich keine Push-Nachricht, egal ob App, Web-App oder Apple Home. Daraus folgt:

- Der **lokale Alarm am Gerät** ist die einzige Stufe, die immer funktioniert.
- Einen **Stromausfall im Haus** kann das Gerät nicht selbst melden, denn Router und Gerät sind dann tot. Das kann nur ein **Wächter in der Cloud** erkennen: „Seit 15 Minuten nichts gehört → Alarm.“ Die Abwesenheit von Daten ist selbst ein Alarmsignal.

Details: [ux_design/alarms.md](../ux_design/alarms.md).
