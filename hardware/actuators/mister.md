---
type: thema
status: aktuell
description: Nebler DOOA Mistflow mit seinen Daten, was seine Anleitung fürs Konzept bedeutet und wie das Gerät ihn versorgt.
updated: 2026-11-04
decisions: [E73, E109]
---
# Nebel: DOOA Mistflow

**Herkunft der Angaben:** `[Hersteller]` = Anleitung von ADA (siehe [Quellen](#quellen)), `[Typenschild]` = abgelesen am Original-Netzteil (19.10.2026), `[Händler]` = Händlerseite (siehe [Quellen](#quellen)).

## Daten

Ultraschall, 37 mm Ø × 25 mm `[Händler]`. Betrieb 1–35 °C `[Hersteller]`. Wo er im Becken sitzt, steht in [paludarium](../../industrial_design/paludarium.md) unter „Aufbau des System Terra 30“.

## Aus der Anleitung

- **Eigener Trockenlaufschutz:** Liegt der Wassersensor trocken, schaltet der Mistflow selbst ab `[Hersteller]`. Eine zusätzliche, vom Gerät unabhängige Schutzschicht.
- **Erst einschalten, wenn er unter Wasser liegt.** Vor dem Herausnehmen ausschalten `[Hersteller]`. → Wartungsmodus muss den Nebler stromlos machen.
- **Erzeugt Wärme** und kühlt sich über das Beckenwasser. Kann die Wassertemperatur erhöhen `[Hersteller]`. → Zusätzliche Wärmelast im Sommer, außerdem Grund für einen Temperaturanstieg während der Nebelsessions. Passt zur Verriegelung Nebler ⟷ Peltier nur bedingt: Während das Peltier pausiert, heizt der Nebler sogar zu.
- **Nicht berühren:** Schwingplatte und Wassersäule darüber schmerzen bei Berührung, Tiere dürfen nicht hinkommen `[Hersteller]`. Der Nebel selbst ist nicht heiß.
- **Filterdeckel muss drauf sein** (mit Schutzaufkleber auf der Unterseite), sonst spritzt Wasser `[Hersteller]`. Wichtig, falls im Filterbereich Elektronik oder Kabel liegen.
- **Waagerecht einsetzen,** sonst trifft der Wasserstrahl dauerhaft Acrylteile und verformt sie `[Hersteller]`.
- **Kaskadenrinne halb gefüllt** halten (Durchflussregler), dann läuft der Nebel am besten. Die Glasabdeckung beruhigt die Luft `[Hersteller]`.
- **Verschleißteil:** Schwingplatte alle 3–4 Monate tauschen. Ersatz und Werkzeug liegen bei. Dabei Netzteil ziehen, Gerät aus dem Wasser nehmen und abtrocknen, den O-Ring unter der Platte nicht entfernen, weiße Seite nach oben `[Hersteller]`.
- **Läuft nur periodisch,** nicht dauerhaft.

## Versorgung

Das Original-Netzteil Fuyuan FY2401000 liefert **24 V DC, max. 1 A** (Hohlstecker, Mitte Plus) `[Typenschild]`. Anschluss 5,5 × 2,1 mm, Stecker am Nebler, Buchse am Netzteil (gemessen 27.10.2026). Das passt zum Konzept in [hardware/overview](../overview.md): Boost-Wandler 12 → 24 V (Pololu U3V50F24, ca. 2 A, E73), eingangsseitig per D4184 geschaltet, gerechnet mit ca. 27 W inklusive Wandlerverlust. Der Mistflow kann also direkt vom Gerät versorgt werden, sein eigenes Netzteil entfällt. Die 1 A sind die Grenze des Netzteils, der echte Verbrauch ist vermutlich kleiner. Messen ist nicht nötig, weil alles auf die vollen 1 A ausgelegt ist. Im Betrieb misst das Gerät den Strom in der Zuleitung ohnehin (U13, E109), damit ein stehender Nebler auffällt.

## Quellen

Herstelleranleitungen (ADA, Japanisch, Chinesisch und Englisch):
- [Mistflow (PDF)](https://www.adana.co.jp/wp-content/uploads/sites/3/2018/10/DOOA_MISTFLOW_S_WEB-2.pdf), verlinkt von der [Produktseite bei DOOA](https://dooa.jp/en/products/2018/10/mistflow/)

Händlerseite:
- [Aquasabi – DOOA Mistflow](https://www.aquasabi.com/DOOA-Mistflow) (Maße)
