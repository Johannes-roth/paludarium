---
type: einstieg
status: aktuell
description: Die wichtigsten Fachbegriffe aus der Übersicht, kurz erklärt.
updated: 2026-11-02
---
# Begriffe

Die wichtigsten Fachbegriffe dieser Übersicht, kurz erklärt:

| Begriff | Bedeutung |
|---|---|
| ATO | *Auto Top-Off:* füllt verdunstetes Wasser automatisch aus einem Vorratstank nach |
| ESP32 | Kleiner, günstiger Mikrocontroller mit WLAN, das „Gehirn“ des Geräts |
| RTC | *Real-Time Clock:* Uhr mit eigener Batterie, läuft auch ohne Strom und Internet weiter |
| Matter | Offener Smart-Home-Standard, über den das Gerät mit Apple Home spricht |
| Home-Hub | Gerät, das Apple-Home-Automationen zu Hause ausführt, hier ein Apple TV |
| Watchdog | Kleiner Aufpasser-Chip: Meldet sich die Firmware nicht mehr, schaltet er die Lasten ab und startet neu |
| Hauptschalter | Elektronischer Schalter vor den kritischen Lasten, nur an, wenn ESP32 und Watchdog zustimmen |
| Thermostat im Heizer | Der Heizer schaltet sich bei ca. 26 °C selbst ab, ganz ohne unsere Software. Eine grobe zweite Grenze gegen zu warmes Wasser |
| Encoder | Drehknopf mit Rasten, hier auch drückbar, das einzige Bedienelement am Gerät |
| Piezo | Kleiner Tongeber für Bedienungstöne und Alarme |
| Backend | Server-Teil der Plattform: Datenbank, Logik, Push-Nachrichten |
| Web-App (PWA) | Webseite, die sich auf dem Home-Bildschirm wie eine App verhält |
| Heartbeat / Wächter | Das Gerät meldet sich regelmäßig; bleibt die Meldung aus, schlägt der Wächter im Backend Alarm |
