---
type: thema
status: aktuell
description: CO2-Anlage (Mini-Einweg-Set mit 12-V-Magnetventil) mit Teilen, Gaskette, Elektrik, Steuerlogik, Kartuschen, Restmenge und Prüfliste am Set.
updated: 2026-11-04
decisions: [E33, E39, E84, E94, E102, E110]
---
# CO2-Anlage

*Das Set ist da (vom Nutzer nachgesehen).*

## Teile des Sets

| Teil | Details |
|---|---|
| Set | Mini-Einweg-CO2-Set (AliExpress, Aufdruck „WYIN AQUA“), Aluminium, grau, **Variante mit Magnetventil** |
| Kartuschen | Einweg **16 g**, Gewinde **3/8"-24 UNF** (Fahrradstandard), stehen in einer Hülse auf dem Standfuß |
| Druckminderer | Mit Nadelventil (Rändelknopf seitlich) |
| Manometer | Analog, psi. Zeigt den **Flaschendruck**, nicht den Arbeitsdruck |
| Blasenzähler | Aufgesteckt, Schnellsteckanschlüsse für den Schlauch |
| Magnetventil | **12 V DC**, Anschlusskabel mit **Hohlstecker 5,5 × 2,1 mm** (gemessen 27.10.2026), die Buchse sitzt am Netzteil |
| Rückschlagventil | Separat vorhanden |
| Netzteil | 12-V-Steckernetzteil (EU). **Wird im Gerät nicht verwendet**, nur für Tests am Tisch |

## Gaskette

```
Kartusche ─► Druckminderer (Manometer: Flaschendruck) ─► Nadelventil ─► Magnetventil
          ─► Blasenzähler ─► Schlauch ─► Rückschlagventil (nah am Becken) ─► Diffusor
```

- Die Reihenfolge von Nadel- und Magnetventil gibt das Set vor. Funktional ist sie egal.
- **Rückschlagventil:** außerhalb des Wassers, möglichst nah am Becken, Pfeil in Richtung Becken. Verhindert, dass bei leerer Kartusche oder geschlossenem Magnetventil Wasser in Blasenzähler, Ventil und Regler zurückläuft.
- Schlauch durch die Brücke des Rucksacks (E78), das Becken wird nicht verändert ([paludarium](../../industrial_design/paludarium.md)). Diffusor in die Strömung der Umwälzpumpe.
- **Kartusche nicht vorzeitig wechseln:** Beim Einschrauben wird sie angestochen. Eine halb volle Kartusche lässt sich nicht herausnehmen, ohne den Rest abzulassen.

## Elektrik

- Zweig wie in [power_supply](../power_supply.md): 12-V-Schiene → Hauptschalter → eigene Sicherung (Wert unter „Absicherung“ in [power_supply](../power_supply.md)) → **D4184** → Magnetventil. Das Gate hat einen Pull-down, das Ventil ist also bei Boot, Absturz und Reset zu (E5, E94).
- **Rückmeldung (E102):** Ein Spannungsteiler am geschalteten Minuspol zeigt dem MCP23017, ob das Ventil wirklich stromlos ist. So fällt ein durchlegierter Schalter auf, bevor er nachts CO2 einleitet. Was dann passiert, steht in E102 und E110.
- **Ventilkabel nicht abschneiden.** Am Gehäuse eine passende Einbaubuchse vorsehen, dann bleibt das Ventil tauschbar und lässt sich mit dem beiliegenden Netzteil auch einzeln testen.
- **Verwechslungsschutz:** durch Beschriftung von Kabeln und Anschlüssen (E80). Der Mistflow hat denselben Hohlstecker wie das Ventil.
- **Polarität:** Die Spule ist unpolarisiert, die Freilaufdiode nicht. Belegung des beiliegenden Netzteils messen, üblich ist Mitte = Plus, und die Einbaubuchse genauso belegen.
- **Freilaufdiode 1N4007** (E84) parallel zur Ausgangsbuchse im Gerät, **Kathode an +12 V**.
- **Strom:** Im Strombudget mit ca. 5 W / 0,45 A geschätzt. Echten Wert messen, bei solchen Ventilen meist 0,2–0,5 A. Für den D4184 unkritisch.
- **Wärme:** Die Spule wird im Dauerbetrieb über die Fotoperiode spürbar warm. Das ist normal. Nicht ohne Luft einhausen.

## Steuerlogik

- **Rein zeitgesteuert** (E33), keine Rückmeldung über pH.
- **CO2 startet mit dem Tagesbeginn, kein Vorlauf.** Aus ca. 1 h vor Licht aus. Nachts nie.
- Hintergrund: Die Faustregel aus der Aquaristik ist CO2 ca. 1 h vor Licht an, weil sich die Konzentration erst aufbauen muss. Der Tagesbeginn folgt aber dem Aufwachen (E18, E19), das Gerät kennt den Zeitpunkt also erst mit dem Ereignis. Ein Vorlauf würde die Logik verkomplizieren und bringt hier wenig: Bei 7–8 L ist die Zielkonzentration schnell erreicht (eher 30 min), und die emersen Pflanzen sind davon gar nicht betroffen. **Bewusst in Kauf genommen:** In der ersten halben Stunde Licht ist noch wenig CO2 im Wasser. Bei Algenproblemen neu bewerten.
- **Die Garnelen (Caridina) haben Vorrang vor dem Pflanzenwachstum.** Sie reagieren empfindlich auf zu viel CO2 und auf pH-Schwankungen. Deshalb: niedrig dosieren (Easy), Oberflächenbewegung nicht reduzieren, kein CO2 über Nacht. Warnzeichen: Garnelen sammeln sich an der Oberfläche oder werden träge → Ventil zu, Nadelventil zurückdrehen.
- **Sicherer Zustand: Ventil zu.** Nach Fehlern wird nichts nachgeholt (E9).
- Die wichtigste Barriere gegen Überdosis bleibt das **konservativ eingestellte Nadelventil**: Die Einstellung muss auch bei dauerhaft offenem Magnetventil unbedenklich sein (E7, [open_questions](../../project/open_questions.md)).

## Kartuschen und Laufzeit

Grundlage: Tropica-Tabelle für 10 L, umgerechnet auf 16 g (16 / 95 = 0,168) und korrigiert auf ca. 7–8 L reales Wasservolumen (+25–30 %).

| Bedarf | CO2 im Wasser | Blasen/min | 16 g (10 L) | **16 g (real)** |
|---|---|---|---|---|
| Easy | 3 mg/L | 1 | ca. 100 Tage | **ca. 135 Tage** |
| Medium | 10 mg/L | 4 | ca. 30 Tage | **ca. 40 Tage** |
| Advanced | 25 mg/L | 9 | ca. 13 Tage | **ca. 17 Tage** |

- Die Tabelle gilt für vollständig submerse Bepflanzung. **Emerse Pflanzen im Terra holen ihr CO2 aus der Luft**, der reale Bedarf liegt eher darunter. Start mit Easy bis Medium, nachjustieren über den wöchentlichen pH-Wert (E33).
- Kosten: 16-g-Kartuschen im Mehrfachpack ca. 0,80–1,20 € pro Stück (ca. 6 ct/g), etwa halb so teuer pro Gramm wie 95-g-Kartuschen.
- **95 g brauchen 5/8" UNF.** Ein Wechsel auf die großen Kartuschen setzt den passenden Adapter voraus, und die Hülse fasst höchstens 40 × 180 mm.

## Restmenge und Überwachung

- Das Manometer zeigt den Flaschendruck. Solange flüssiges CO2 in der Kartusche ist, bleibt er bei Raumtemperatur annähernd konstant (Dampfdruck, ca. 57 bar ≈ 830 psi bei 20 °C) und fällt erst **kurz vor leer** steil ab. Als Vorwarnung taugt er also kaum.
- **Keine elektronische Drucküberwachung mit diesem Set:** kein freier G1/4-Anschluss, nur Push-in-Fittings. Ein Drucksensor ginge nur über ein T-Stück im Schlauch und würde ohnehin nicht die Blasenrate messen.
- **Idee:** Wägezelle (HX711) unter dem Standfuß. Liefert die Restmenge in Gramm statt eines Drucks, der bis kurz vor Schluss konstant bleibt. Bei 16 g Inhalt muss die Auflösung aber gut sein, und Schlauchzug verfälscht die Messung.
- **Idee:** Optische Blasenzählung (IR-LED und Fototransistor am Blasenzähler). Ersetzt den Blasenzähler nicht, sondern automatisiert ihn. „Ventil offen, keine Blasen“ wäre die Diagnose „Kartusche leer“ (Muster E10).

## Am Set prüfen

- [x] Hohlstecker: 5,5 × 2,1 mm (gemessen 27.10.2026, gleich wie beim Mistflow)
- [ ] Polarität des beiliegenden Netzteils messen.
- [ ] Spulenstrom messen, Erwärmung nach mehreren Stunden Dauerbetrieb. Danach F6 ggf. von 2 auf 1 A senken ([power_supply](../power_supply.md), „Absicherung“).
- [ ] Schlauchmaß der Schnellsteckanschlüsse (vermutlich 4/6 mm) und Anschluss des Rückschlagventils.
- [ ] Liegt ein 5/8-UNF-Adapter bei?
- [ ] Alle Verbindungen mit Seifenwasser auf Dichtigkeit prüfen.
- [ ] Schließt das Magnetventil sauber (keine Blasen im Zähler bei geschlossenem Ventil)?
