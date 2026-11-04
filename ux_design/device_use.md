---
type: thema
status: aktuell
description: "Bedienung am Gerät nach Calm Tech: was man am Gerät tun kann, die drei Zustände der Anzeige, die Status-Pixel und die LED-Matrix."
decisions: [E12, E13, E14, E38, E50, E51, E53, E64, E116]
---
# Bedienung am Gerät

## Calm Tech als übergeordnetes Designprinzip

Gilt für das ganze System, nicht nur für Alarme:

- Technik fordert **so wenig Aufmerksamkeit wie möglich**.
- Sie informiert über die **Peripherie** (eine LED aus dem Augenwinkel) statt über das Zentrum (Ton, Bildschirm).
- Sie wird **erst lauter, wenn es wirklich nötig ist**.
- Sie bleibt auch bei Ausfällen verständlich.

Das Gerät steht im Schlafzimmer: **Dunkel und still ist der Normalzustand.**

## Lokale Bedienung am Gerät

Alles hier funktioniert ohne WLAN und ohne Internet.

### Was man am Gerät tun kann (E51)

Am Gerät gibt es nur, was man vor Ort braucht. Die Web-App ist im Alltag die Zentrale ([platform](../software_design/platform.md)). Was ohne Davorstehen sinnvoll ist, geht auch dort. **Nur am Gerät** gibt es, was nur Sinn ergibt, wenn man davorsteht und hinsieht: Watchdog-Sperre aufheben und Bauteiltest (E50).

| Funktion | Hinweise | Wo im Interaktionskonzept |
|---|---|---|
| **Status auf einen Blick** | Ampel, Sensorwerte, was gerade läuft | Statusseiten im Karussell |
| **Info-Seite** | WLAN-, Cloud- und Matter-Status, Firmware-Version, Uptime, Grund für den letzten Neustart (Watchdog, Spannungseinbruch, Absturz), Fehlercode zum Notieren beim Debuggen | Menü → Info |
| **Alarme und Fehler ablesen und quittieren** | Quittieren heißt „bekannt, solange es nicht schlimmer wird“ (siehe [alarms](alarms.md)) | Alarmseite, Button „Gesehen“ (E63) |
| **Aktionen** | Mit eingebauter Logik und Schutz, z. B. Nebel für einige Minuten, jetzt nachfüllen (läuft bis zum Sensor, mit Laufzeitgrenze), jetzt düngen (eine Dosis). **Eine laufende Aktion lässt sich stoppen**, auch eine automatische Nebelsession (E57) | Starten im Menü, Stoppen auf der Aktionsseite |
| **Wartungsmodus** an und aus | Mit Ablaufzeit (E17). 2 Minuten vor dem Ende Vorwarnung, verlängern oder beenden (E56). Beim Beenden kommt eine Push-Nachricht, auf dem Handy trägt man ein, was gemacht wurde (E55) | Starten im Menü, alles Weitere auf der Wartungsseite |
| **Bauteiltest** | Einzelne Bauteile roh ein und aus. **Nur im Wartungsmodus**, endet mit ihm. **Nur am Gerät** (E50): Ein Bauteil roh einzuschalten, ohne zu sehen, was passiert, ergibt keinen Sinn | Wartungsseite → Test (E65) |
| **Watchdog-Sperre aufheben** | **Nur am Gerät** (E53). Wer eine Sicherheitssperre aufhebt, soll davorstehen und sehen, ob etwas qualmt, tropft oder riecht | Sperrseite, Button „Freigeben“ |
| **ATO-Fehler freigeben** | Am Gerät und in der Web-App (E53). Ein Timeout bedeutet meist Tank leer oder Sensor verschmutzt, das lässt sich auch aus der Ferne freigeben | Fehlerseite, Button „Freigeben“ |

**Bewusst nicht am Gerät** (V36, V39):
- **Kalibrierung** von Pumpen und Leitwertsonde: geführt in der Web-App, das Gerät führt nur aus (E54).
- **Einträge** wie Tank aufgefüllt, Sensoren gereinigt, Wasserwechsel: auf dem Handy (E55).
- **Probealarm:** Button in der Web-App (E27).
- **Tagesstart** auslösen und zurücksetzen: Web-App, zusätzlich Apple Home (E18, E50).
- **Grenzwerte und alle übrigen Einstellungen:** Web-App (E52).
- **Neustart:** Den macht der Watchdog bei Problemen selbst. Sonst steht man davor und zieht den Stecker.
- **Werksreset, Pairing-Modus, Kontoverknüpfung:** Einrichtung über Apple Home, Zurücksetzen per USB am Laptop (siehe „Einrichtung“ in [apple_home](../software_design/apple_home.md)).
- **Licht kurz an, Fütterungspause:** Licht über Apple Home, fürs Füttern reicht der Wartungsmodus (V39).

### Drei Zustände der Anzeige

1. **Ruhe** (99 % der Zeit): Alles ist dunkel, nur ein paar Pixel der Matrix atmen schwach. Während der Wartung ist stattdessen die Wartungsseite an (E64).
2. **Blick im Vorbeigehen:** Die Status-Pixel zeigen die Ampel. Ein kurzer Dreh weckt die Matrix und zeigt die wichtigste Seite, ohne etwas zu bewegen oder auszulösen (E62).
3. **Bedienen:** Durch Seiten blättern, Aktionen auslösen (z. B. Nebel), Wartung starten.

### Status-Pixel: dunkel darf nicht mehrdeutig sein

„Alles dunkel“ könnte auch „Gerät tot“ heißen. Deshalb:
- **Ein paar Pixel der Matrix atmen ganz schwach** (wie früher die LED bei MacBooks). Atmen heißt „ich lebe“.
- Da das Atmen von der Firmware erzeugt wird, bleibt es bei einem Absturz stehen. **Stillstand heißt „etwas stimmt nicht“.**
- Farbe als Ampel: grün/neutral = ok, gelb = Warnung, rot = Alarm.

**Keine eigene Status-LED** neben der Matrix, aus Designgründen (E12). **Bewusst in Kauf genommen:** Fällt die Matrix selbst aus (Panel, Kabel, Treiber), zeigt das Gerät lokal gar nichts mehr an und merkt es auch nicht. Dann bleiben Push und der Piezo (Tongeber, [sound_design](sound_design.md)), und der Wächter in der Cloud bemerkt, wenn das ganze Gerät verstummt. Zum Debuggen bei offenem Gehäuse genügt die RGB-LED auf dem ESP32-Board.

**Matrix bei hängender Firmware:** Was sie dann zeigt (eingefrorenes Bild oder eine stehende Zeile), prüft der Prototyp ([open_questions](../project/open_questions.md)). Hält der ESP32 OE fest (*Output Enable*, das Signal, das die LEDs der Matrix einschaltet), kann eine Zeile bis zum Neustart durch den Watchdog nach ca. 30 s hell leuchten (E111, [led_matrix](../hardware_design/display_and_controls/led_matrix.md)).

**Matrix ohne 3,3 V (E116):** Fällt der 3,3-V-Regler des DevKitC aus oder wird das DevKitC unter Strom gezogen, kann eine Zeile dauerhaft hell leuchten. Das ist bewusst akzeptiert. **Bedienhinweis:** Steht eine Zeile hell und bewegt sich nichts, das Gerät kurz vom Strom trennen, das Gehäuse öffnen, den Matrix-Stecker X5 abziehen und das Gerät wieder einstecken. Die Umwälzpumpe läuft dann weiter, die Matrix bleibt bis zur Reparatur dunkel.

### LED-Matrix

- **Leuchtet nur, wenn es etwas zu melden gibt oder wenn der Encoder benutzt wird.** Ausnahme: Während der Wartung bleibt die Wartungsseite an (E64).
- Automatisches Dimmen über Umgebungslichtsensor (LED-Matrizen sind auf kleinster Stufe oft noch hell).
- Nachtruhe: komplett aus, Aufwecken per Encoder.
- **Eigene Zeichensprache:** Wenige eigene Icons (Tropfen, Thermometer, Nebelwolke, Welle) plus Zahlen statt Lauftext. **Dazu kurze Textlabels** für alles, was ein Druck auslöst (E61). Mit einer kleinen Pixelschrift passen etwa 10–12 Zeichen in eine Zeile, die Labels müssen also kurz bleiben.
- **RGB** (E38): Houkem P1.25, 64 × 32 Pixel, sichtbare Fläche 80 × 40 mm. Details in [led_matrix](../hardware_design/display_and_controls/led_matrix.md).
