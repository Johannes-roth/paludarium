---
type: recherche
status: archiv
description: Recherche zur ATO-Pumpe aus 10 (Vergleich DC-Getriebemotor gegen Schrittmotor und angesehene Pumpen), Grundlage für E36 und V24, herausgelöst im Umbau B2.
updated: 2026-11-02
decisions: [E36, E42]
---
# 10 · Aktorik: Recherche zur ATO-Pumpe

> Herausgelöst aus [10](../../hardware/actuators/dosing_pumps.md) im Umbau B2 (02.11.2026), der Text ist unverändert, nur Links sind angepasst. Anforderung, Erkenntnisse zur Lautstärke und die gewählte Pumpe DFR0523 mit ihrer Ansteuerung stehen weiter in 10. Archiv: nur lesen, wenn danach gefragt wird.

## ATO-Pumpe (Nachfüllen)

### Erkenntnis: DC-Motor oder Schrittmotor?

| | DC-Getriebemotor | Schrittmotor |
|---|---|---|
| Drehzahl bestimmt durch | Spannung und Last (variabel) | Taktfrequenz (exakt vorgegeben) |
| Getriebe | Zwingend nötig | Entfällt, Direktantrieb |
| Verschleiß | Bürsten und Getriebe | Nur Lager |
| Fördermenge | Zeitbasiert geschätzt | In Schritten **zählbar** |
| Ansteuerung | MOSFET oder PWM | Treiberboard (z. B. TMC2209) |
| Geräuschquellen | Getriebe, Bürsten, Kommutierung | Rastmoment, Magnetostriktion, Chopper-Pfeifen des Treibers |

Der wichtigste Unterschied ist **nicht die Lautstärke, sondern die Kontrolle:** Beim Schrittmotor entspricht eine Schrittzahl einem Volumen. Beim DC-Motor schwankt die Menge mit Spannung, Temperatur, Schlauchalterung und Förderhöhe.

### Angesehene Pumpen

| Option | Preis | Ansteuerung ESP32 | Vorteile | Nachteile |
|---|---|---|---|---|
| **DFRobot Gravity Digital Peristaltic Pump (DFR0523)** | 23,50 € | 1 GPIO, Servo-/PPM-Signal | Treiber integriert, stufenlos regelbar, BPT-Schlauch ab Werk, Messzylinder dabei, günstig, kompakt (Treiber 27,4 × 28,7 mm) | DC-Motor → Menge nur zeitbasiert. 5–6 V / 2 A Versorgung nötig |
| Kamoer KCM + TMC2209 | ca. 60 € | STEP/DIR/EN, Treiber-Setup | Direktantrieb, Menge zählbar, Drehzahl frei wählbar (Resonanzen umgehbar), sanftes Anfahren | Aufwand: Treiber, Vref einstellen, 12 V. Ca. 450 g. Schlauch separat |
| Kamoer KFS-ST | 70,69 € | Wie oben | Wie KCM, kompakter | 24 V nötig, teuerste Eigenbau-Variante |
| Funduino 12 V, 60–150 ml/min | 15,65 € | MOSFET (300–350 mA) | Sehr günstig, trivial anzusteuern, gut fürs Prototyping | Silikonschlauch (kürzere Standzeit), PWM brummt oft, keine Feinregelung |
| Fertige Dosierpumpen (Kamoer X1 ca. 77 €, D-D P1-STP) | ab 77 € | **Nicht möglich** | Hochwertig, leise, kalibriert | Eigene App, nicht vom ESP32 auslösbar → Anforderung verfehlt |
| Fertige ATO-Systeme (z. B. aquaniveau 2.0) | – | Nicht nötig | Zwei-Sensor-Logik fertig verdrahtet | Kein Eigenbau, keine Integration (siehe V19) |
