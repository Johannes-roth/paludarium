---
type: thema
status: archiv
description: Das ursprüngliche pH-Konzept mit pH-Dauermessung im Becken, seit E33 (18.10.2026) veraltet, mit den Textstellen, die damals aus 01, 02, 03, 04, 06 und 08 verschoben wurden, und der Gegenüberstellung alt gegen neu aus 09.
updated: 2026-11-02
decisions: [E33]
---
# 09 · Sensorik: ursprüngliches pH-Konzept (veraltet)

> Herausgelöst aus [09](../konzept/09_sensorik.md) im Umbau B2 (02.11.2026), der Text ist unverändert, nur Links sind angepasst. Warum es keine pH-Sonde im Gerät gibt, steht in 09 (Abschnitt „pH-Wert“) und in E33 und V21 in [07](../konzept/07_entscheidungen.md). Archiv: nur lesen, wenn danach gefragt wird.

## Archiv: ursprüngliches pH-Konzept

> ⚠️ **VERALTET seit 18. Oktober 2026** durch E33 (keine pH-Sonde im Gerät). Die Textstellen wurden aus den jeweiligen Dokumenten hierher verschoben, damit sie dort nicht stören. Sie gelten nicht mehr und stehen nur zur Nachvollziehbarkeit hier.

**Aus [01_architektur.md](../konzept/01_architektur.md), Tabelle „Diagnosen“:**
- Kurzfristig, Beispiele: „CO2-Flasche leer, ATO-Timeout, Heizung wirkt nicht“
- Langfristig, Beispiele: „Verdunstungsmuster, Leitwerttrend, Elektrodendrift, Verbrauchsprognosen“

**Aus [02_hardware.md](../konzept/02_hardware.md):**
- Grundsätze: „Temperatur, Leitwert und pH werden doppelt gemessen. Widersprechen sich zwei Sensoren, geht das System in einen sicheren Zustand.“
- Komponenten:

  | Komponente | Auswahl | Begründung |
  |---|---|---|
  | pH / Leitwert | je 2×, I²C-Boards oder Atlas Scientific EZO mit Isolatorboards | Galvanische Trennung nötig, da die Leitwertmessung die pH-Messung stört; alternativ zeitversetzter Betrieb |

- Wartung Füllstandssensoren: „Die Spitze beim monatlichen pH-Check kurz mitwischen.“

**Aus [03_firmware_und_betrieb.md](../konzept/03_firmware_und_betrieb.md):**
- Diagnosen kurzfristig:

  | Beobachtung | Mögliche Diagnose | Hinweis |
  |---|---|---|
  | CO2-Ventil lange offen, pH sinkt nicht | CO2-Flasche leer | pH reagiert verzögert → großzügiges Zeitfenster |
  | pH sinkt, obwohl CO2-Ventil zu | Ventil undicht oder Zersetzung im Becken | |

- Diagnosen langfristig:

  | Beobachtung | Mögliche Diagnose | Hinweis |
  |---|---|---|
  | pH-Elektrode driftet | Kalibrierung oder Austausch fällig | |

- Ausfallszenario „CO2-Ventil bleibt offen“, Schutz: „Gedrosselter Durchfluss, Hauptschalter, pH-Abfall als Indiz“
- Regelmäßige Wartung: „Monatlich (beim pH-Check): Prismenspitzen der Füllstandssensoren kurz abwischen“ und „Nach Bedarf: Peristaltikpumpen kalibrieren, pH-Elektroden kalibrieren“

**Aus [04_bedienung_und_alarme.md](../konzept/04_bedienung_und_alarme.md), Alarmstufen:**
- Erinnerung, Beispiele: „Wasserwechsel fällig, Elektrode kalibrieren“
- Warnung, Beispiele: „Becken wird zu warm, pH driftet, Vorrat wird knapp“

**Aus [06_plattform.md](../konzept/06_plattform.md):**
- „Langzeit-Diagnosen (Verdunstung, Trends, Verbrauch, Elektrodendrift)“

**Aus [08_offene_fragen_und_ideen.md](../konzept/08_offene_fragen_und_ideen.md):**
- Firmware: „Zeitfenster der Diagnosen (z. B. wie lange ohne pH-Änderung bis ‚CO2-Flasche leer‘)“
- Früh am Prototyp testen: „Wie schnell reagiert der pH auf CO2 im konkreten Becken? (Für das Diagnose-Zeitfenster.)“

## Aus 09: Folgen für den Rest des Konzepts

> Verschoben aus [09](../konzept/09_sensorik.md), Abschnitt „pH-Wert“, im Umbau B4b1 (02.11.2026). Die Tabelle ist unverändert. Sie stellt das alte pH-Konzept dem Stand nach E33 gegenüber. Was heute gilt, steht in [03](../konzept/03_firmware_und_betrieb.md) und [09](../konzept/09_sensorik.md). Die Zeile „Galvanische Trennung“ ist überholt: Das Leitwert-Board ist isoliert (E69).

| Bereich | Vorher | Jetzt |
|---|---|---|
| CO2-Dosierung | Implizit mit pH als Rückmeldung | **Rein zeitgesteuert**, Menge über das Nadelventil. Keine Rückkopplung |
| Diagnose „CO2-Flasche leer“ | pH sinkt trotz offenem Ventil nicht | **Entfällt auf dem Gerät.** Ersatz offen (siehe [08](../konzept/08_offene_fragen_und_ideen.md)) |
| Diagnose „CO2-Ventil undicht“ | pH sinkt trotz geschlossenem Ventil | **Entfällt auf dem Gerät** |
| Ausfall „CO2-Ventil bleibt offen“ | Nadelventil, Hauptschalter, pH-Abfall als Indiz | Nur noch **Nadelventil und Hauptschalter**. Die konservative Einstellung des Nadelventils wird damit noch wichtiger |
| Langzeit-Diagnose | Elektrodendrift | Verlauf der wöchentlichen Handmessungen, langsamer Indikator für CO2- oder KH-Änderungen |
| Galvanische Trennung | pH und Leitwert stören sich | Entfällt für pH. Ob das Leitwert-Board trotzdem isoliert werden sollte, ist offen |
| Wartungsanker | Monatlicher pH-Check | Wöchentliche pH-Messung |
