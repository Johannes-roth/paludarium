---
type: thema
status: aktuell
description: Alarmstufen, Eskalation über alle Kanäle, Quittieren und Fehlalarme, Alarmkanäle im Überblick, durchgespielte Fälle und Probealarm.
updated: 2026-11-04
decisions: [E14, E15, E16, E27, E52, E124]
---
# Alarme

## Alarmstufen

| Stufe | Beispiele | Lokal | Handy |
|---|---|---|---|
| **Info** | Dosierung erledigt | Nur auf Abruf | Nur im Protokoll |
| **Erinnerung** | Wasserwechsel fällig, wöchentliche pH-Messung fällig | Optional Hinweis auf der Matrix | Push |
| **Warnung** | Becken wird zu warm, Vorrat wird knapp, eingetragener pH-Wert außerhalb des gewohnten Bereichs | Status-Pixel gelb | Push, dann Eskalation |
| **Alarm** | Temperatur kritisch, Leck | Status-Pixel rot | Push, schnelle Eskalation bis Piezo (der Tongeber im Gerät, [sound_design](sound_design.md)) |

**Grenzwerte** stellt man pro Messwert in der Web-App ein: die Stufen nach oben und unten, was als „schlimmer“ zählt und die Erinnerungszeiten. Sie sind frei einstellbar, ohne feste Schranken in der Firmware (E52). Das Gerät speichert eine Kopie, weil die Eskalation lokal läuft. Die konkreten Werte sind offen ([open_questions](../project/open_questions.md)).

## Eskalation: erst leise und persönlich, dann laut und für alle

Beispiel „Becken wird zu warm“:

1. **Push-Nachricht** aufs Handy, Status-Pixel gelb.
2. **Keine Reaktion nach X Minuten:** Matrix zeigt den Hinweis deutlicher.
3. **Immer noch keine Reaktion:** Piezo beginnt leise.
4. **Danach:** lauter und häufiger.

**Als Reaktion zählt:** „Gesehen“ in der Web-App oder „Gesehen“ auf der Alarmseite am Gerät (E63).

**Die Eskalation läuft auf dem Gerät und wartet auf eine Bestätigung.** Das Gerät weiß nicht, ob eine Push-Nachricht angekommen ist, nur ob eine Reaktion zurückkam. Dieselbe Logik deckt damit beide Fälle ab:
- Du hast die Nachricht übersehen.
- Sie kam nie an (Internet weg, Backend ausgefallen).

In beiden Fällen meldet sich irgendwann das Gerät selbst.

### Stellschrauben

- **Die Schwere bestimmt das Tempo.** 23,5 °C eskaliert langsam, evtl. über Stunden und nie bis zum Piezo. 28 °C eskaliert in Minuten.
- **Die Änderungsgeschwindigkeit zählt.** Schneller Anstieg ist ernster als langsamer Drift.
- **Nachtruhe bremst.** Nicht dringende Warnungen warten bis zum Aufwachen. Nur echte Notfälle dürfen nachts bis zum Piezo eskalieren.

### Quittieren heißt „bekannt, solange es nicht schlimmer wird“ (E16)

Manche Zustände lassen sich nicht sofort beheben, z. B. ist das Becken im Hochsommer einen Tag lang 2 °C zu warm. Dann soll nicht alle halbe Stunde der Alarm wiederkommen. Deshalb:

- Quittieren bestätigt: „Ich habe es gesehen.“ Danach ist der Alarm ruhig, **bis sich die Lage verschlechtert** oder der Wert wieder normal ist. Die Ursache ist damit natürlich nicht behoben, und die Alarmseite bleibt so lange stehen (E63).
- **„Schlimmer“ ist fest definiert**, sonst ginge er bei jedem Zehntelgrad wieder los: Die nächste Stufe wird erreicht (Warnung wird Alarm), oder der Wert entfernt sich um einen festen Betrag weiter, z. B. 1 °C. Dann beginnt sofort eine neue Eskalation, die man wieder quittieren kann.
- **Erinnerung nur selten und je nach Schwere:** Bei einer Warnung höchstens eine Erinnerung am nächsten Morgen, falls es dann noch so ist. Bei einem Alarm nach einigen Stunden.
- Ein Alarm erlischt erst, wenn der Messwert wieder sicher im Normalbereich ist (mit Hysterese).
- **Es gibt kein eigenes Stummschalten** (V34). Wer sich um ein Problem kümmert, steht am Becken und schaltet den Wartungsmodus ein. Der unterdrückt die passenden Alarme, mit Ablaufzeit. Ein Leck und Fehler am Gerät kommen trotzdem durch (E124).

Beispiel Hochsommer: Das Becken hat 26 °C, es kommt eine Push-Nachricht, du quittierst. Danach ist Ruhe. Erreicht es 27 °C, kommt eine neue Meldung. Erst im wirklich gefährlichen Bereich eskaliert es bis zum Piezo.

### Fehlalarme vermeiden

Jeder Fehlalarm macht den nächsten echten Alarm unglaubwürdiger:
- Alarme bekommen dieselbe **Hysterese** wie die Regelung.
- **Bestätigungszeit:** Ein einzelner Ausreißer ist kein Alarm, fünf Minuten über dem Grenzwert schon.

## Alarmkanäle im Überblick

| Kanal | Funktioniert wenn | Wofür |
|---|---|---|
| Gerät lokal (Matrix, Piezo) | Gerät lebt | Immer, letzte Eskalationsstufe |
| Push über das Backend (Web-App) | Internet + Backend laufen | Erinnerungen, Warnungen, erste Eskalationsstufe |
| Wächter (Heartbeat) | Backend läuft (bzw. externer Dienst) | Stromausfall, Gerät tot, Verbindung weg |
| Apple-Home-Mitteilung (optional) | Internet + Apple TV laufen | Zusätzlicher, vom eigenen Backend unabhängiger Weg, z. B. für Leckage |

## Durchgespielt: Wer erfährt wann was?

| Situation | Was passiert |
|---|---|
| Kritischer Wert, alles online | Push, bei fehlender Reaktion Eskalation bis Piezo |
| Kritischer Wert, Internet weg | Push kommt nicht an → keine Reaktion → lokale Eskalation. Das Gerät meldet später nach, was passiert ist |
| Stromausfall im Haus | Gerät stumm, Wächter bemerkt die Stille und schickt eine Push-Nachricht |
| Gerät hängt | Watchdog startet neu. Klappt das nicht, bemerkt der Wächter die Stille |
| Backend ausgefallen | Keine Push-Nachrichten, lokale Eskalation greift |
| Du schläfst, jemand anderes ist zuhause | Piezo bei echten Notfällen |

## Probealarm (E27)

Ein Button in der Web-App schickt einen Testalarm über alle Kanäle: Push, Matrix, Piezo. Du quittierst ihn, und die Web-App zeigt, welcher Kanal funktioniert hat. **Es gibt keinen automatischen Test**, der von selbst losgeht (V33), und keinen am Gerät.

Dass ein Alarmweg still kaputtgeht, ist zum Teil schon anders abgedeckt: Der Wächter merkt, wenn das Gerät verstummt, und jede echte Push-Nachricht zeigt, dass der Weg funktioniert.
