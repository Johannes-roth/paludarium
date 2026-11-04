---
type: thema
status: aktuell
description: "Was der Piezo fürs Sounddesign kann und welcher Ton wann kommt: Bedienungstöne, Vorwarnton der Wartung und Alarmton."
updated: 2026-11-04
decisions: [E12, E56, E66]
---
# Tongeber und Sounddesign

Ein Tongeber für Notfälle und als Sounddesign-Aufgabe (Navigationstöne, Bestätigungstöne, Vorwarnung, Alarm). Es ist ein passiver **Piezo**: ein Plättchen, das unter Wechselspannung schwingt und so Töne erzeugt (Hardware in [buzzer](../hardware/display_and_controls/buzzer.md)). In den Dateien zur Bedienung heißt er kurz „Piezo“.

**Was mit dem Piezo fürs Sounddesign geht:** Töne beliebiger Höhe, Melodien, Glissandi (gleitende Tonhöhe), Rhythmen, Triller, Pausen. Lautstärke über das Tastverhältnis. Am besten klingen Töne zwischen ca. 2 und 5 kHz, darunter wird er leiser. Ein- und Ausblenden geht nur grob. Das Sounddesign lebt also eher von Tonfolgen und Rhythmus als von Klangfarbe.

- **Bedienungstöne** (Navigationstöne nach E66, Bestätigungen) folgen der Nachtruhe und sind abschaltbar.
- **Ausnahme: der Vorwarnton vor dem Ende der Wartung** (E56). Er ist sanft wie ein Bedienungston, kommt aber immer.
- **Der Alarmton** folgt weder der Nachtruhe noch der Abschaltung.
- Der Alarmton unterscheidet sich klar von allen anderen Tönen, sodass er auch im Halbschlaf nie mit einem Bestätigungston verwechselt wird.

Wie die Töne im Einzelnen klingen, ist eine Idee für später, ob der Alarm an 5 V laut genug ist, ein Test im Gehäuse (beides in [open_questions](../project/open_questions.md): „Sounddesign“ unter „Ideen für später“ und „Piezo-Treiber“).
