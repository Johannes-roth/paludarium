---
type: thema
status: aktuell
description: Tagesrhythmus ab dem Aufwachen, die Modi Nachtruhe, Wartung, Bauteiltest und Aktion mit ihren Regeln und die regelmäßige Wartung.
updated: 2026-11-04
decisions: [E9, E17, E18, E19, E39, E50, E55, E56, E57, E124]
---
# Betrieb

## Tagesrhythmus

Der Tag des Beckens beginnt, wenn du aufstehst (E18).

- **Ein einziges Ereignis von außen:** „Der Tag beginnt jetzt“. Es kommt vom iPhone-Aufwach-Trigger über Apple Home oder wird von Hand ausgelöst, in der Web-App oder zusätzlich in Apple Home (E50).
- **Das Gerät berechnet alles andere selbst:** Licht an, Licht aus nach z. B. 8 Stunden, CO2-Zeiten, Nebelfenster.
- **Feste Tagesdauer**, nur der Startpunkt wandert.
- **Kein Zeitfenster** für den Start (V37). Stattdessen lässt sich der **Tagesstart zurücksetzen**, in der Web-App und zusätzlich in Apple Home. Beispiel: Der Tag wurde um 5 Uhr versehentlich gestartet. Nach dem Zurücksetzen wartet das Gerät wieder auf das Aufwach-Signal oder die Fallback-Uhrzeit.
- **Fallback:** Kommt bis zur Fallback-Uhrzeit kein Signal (du bist weg, iPhone aus, WLAN kaputt), startet das Gerät mit dem **Default von der Plattform**. Läuft komplett offline dank RTC.

Begründung: Eine Verschiebung um ein paar Stunden ist für die meisten Bewohner eines Paludariums unproblematisch. Je weniger Signale von außen nötig sind, desto weniger kann schiefgehen.

**CO2** startet mit dem Tagesbeginn ohne Vorlauf und endet ca. 1 h vor Licht aus (E39).

## Modi

| Modus | Was er tut | Ende |
|---|---|---|
| **Nachtruhe** | Kein Nebel, kein Nachfüllen (ATO), Matrix aus, Bedienungstöne aus, nicht dringende Warnungen warten bis zum Aufwachen | Tagesbeginn |
| **Wartung** | Stoppt alle Pumpen **einschließlich der Umwälzpumpe** (E58), Heizung und Nebler, z. B. für Wasserwechsel. Sie unterdrückt **nur die passenden Alarme**, also die der Funktionen, die sie stoppt oder die man bei ihr absichtlich stört. Ein Leck und Fehler am Gerät selbst kommen immer durch, auch im Bauteiltest (E124). Der Mistflow muss stromlos sein, bevor man ihn aus dem Wasser nimmt ([mister](../../hardware/actuators/mister.md)). Startet auch automatisch mit einer Kalibrierung aus der Web-App (E54). Die Matrix bleibt an, die laufende Wartung ist auf jeder Seite sichtbar (E64) | **Automatisch nach z. B. 30 Minuten**, damit man es nicht vergessen kann. 2 Minuten vorher Vorwarnung, verlängern oder beenden auf der Wartungsseite (E56, Bedienung in [interaction_concept](../../ux_design/interaction_concept.md)) |
| **Bauteiltest** | Einzelne Bauteile roh ein und aus, nur innerhalb des Wartungsmodus und nur am Gerät (E50, E51). Eine Seite pro Bauteil, es läuft höchstens das Bauteil der sichtbaren Seite (E65) | Bauteil aus, sobald man seine Seite verlässt. Spätestens mit dem Wartungsmodus |
| **Aktion** (z. B. Nebel für einige Minuten, jetzt nachfüllen, jetzt düngen) | Übersteuert den Automatikbetrieb, mit denselben Schutzregeln wie die Automatik (Laufzeitgrenzen, Sensoren) | **Zeitlich bzw. mengenmäßig begrenzt**, danach zurück zur Automatik. Vorzeitig stoppbar (E57) |

**Regeln:**
- Alles Manuelle hat eine Ablaufzeit.
- **Stoppen statt warten:** Eine laufende Aktion lässt sich vorzeitig stoppen, ebenso eine laufende automatische Nebelsession. Diese eine Session entfällt, die nächste kommt normal. Heizen, Kühlen, ATO und CO2 lassen sich so nicht stoppen, dafür gibt es den Wartungsmodus. Abgebrochene Mengen werden nicht nachgeholt (E9, E57).
- Jede lokale Änderung wird sofort an Apple Home und die Plattform gemeldet. Alle Touchpoints zeigen immer denselben Zustand.
- **Ereignisse landen im Protokoll:** Beim Beenden des Wartungsmodus kommt eine Push-Nachricht, und in der Web-App trägst du ein, was gemacht wurde (Wasserwechsel, Sensoren gereinigt, Tank aufgefüllt usw.). Die Einträge setzen die passenden Erinnerungen und Zähler zurück. Einen Tankwechsel ohne Wartungsmodus trägst du in der Web-App ein. Das Gerät erkennt ihn nicht (E55).

## Regelmäßige Wartung

| Intervall | Aufgabe |
|---|---|
| Wöchentlich | pH mit dem externen Messgerät messen und auf der Plattform eintragen |
| Monatlich (bei einer der pH-Messungen) | Prismenspitzen der Füllstandssensoren kurz abwischen |
| Regelmäßig | Obersten Filterschwamm in Kammer 2 (Grobfilter) in Beckenwasser auswaschen; Kaskadenrinne mit Bürste reinigen, bevor der Fluss leidet ([paludarium](../../industrial_design/paludarium.md)) |
| Alle 3–4 Monate | Schwingplatte des Mistflow tauschen (im Wartungsmodus) |
| Alle paar Monate (beim Auffüllen der Tanks) | Sieb der Tankbasis reinigen, Dünger kristallisiert leicht aus (siehe [refill_tanks](../../industrial_design/refill_tanks.md)) |
| Jährlich | BPT-Schlauch im Kopf der ATO-Pumpe sichtprüfen, bei Abflachung tauschen. Vorher den Tank abheben |
| Nach Bedarf | Peristaltikpumpen kalibrieren (ml/min mit Messzylinder) und Leitwertsonde kalibrieren, beides geführt in der Web-App (E54). pH-Handmessgerät kalibrieren (Kalibrierwerte eintragen) |

Das Gerät kann an diese Aufgaben über die Plattform erinnern. Was erledigt ist, trägst du auf dem Handy ein (E55). Einen Probealarm gibt es nur auf Knopfdruck in der Web-App (E27).

## Offene Punkte

Offene Werte und Fragen zum Betrieb stehen in [open_questions](../../project/open_questions.md) unter „Firmware und Betrieb“: Fallback-Uhrzeit, Lichtdauer und Nebelfenster, Dauer von Wartung und Aktionen, welche Aktionen ins Menü kommen und ob die Wartung einen Neustart übersteht.
