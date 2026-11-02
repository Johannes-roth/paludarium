# 17 · Encoder

*Stand: 1. November 2026. Umbau, Teil A ([15](../archiv/15_review_protokoll.md)): auf die bestellte VT6C2 mit 32 Rasten umgestellt (E120): Bestellschlüssel, Bezug, Begründung, Firmware-Hinweis. Davor 30.10.: E33 gleich für den Breadboard-Aufbau, kein KY-040 (E117). Vorher 28.10.: Beschaltung bestätigt, Pins zugeordnet (E91, E89, [Verbindungstabelle](../../hardware/verbindungstabelle.md)). Vorher 26.10.: Modell gewählt (E68), Einbau auf der Oberseite (E67). Alle Werte aus dem Datenblatt Elma E33, Ausgabe 05|21, soweit nicht anders markiert.*

Der Encoder (Drehgeber) ist das einzige Bedienelement am Gerät: drehen mit Rasten, drücken als Taster. Wie er bedient wird, steht in [04](04_bedienung_und_alarme.md) (E59–E66). Er sitzt auf der Oberseite des Gehäuses (E67), Vorbilder siehe [16](../archiv/16_vorbilder_drehbedienung.md) im Archiv, die offene Frage zur Drehrichtung in [08](08_offene_fragen_und_ideen.md). Hier steht, welches Bauteil es ist und wie es eingebaut und angeschlossen wird.

## Gewählt: Elma E33-VT6C2-M45T (E120)

Gewählt war am 26.10.2026 die E33-VT652-M45T mit 16 Rasten (E68). Bestellt ist die VT6C2 mit 32 Rasten, sonst gleich (E120). Der Bestellschlüssel unterscheidet sich nur an einer Stelle.

| Bestellschlüssel | Bedeutung |
|---|---|
| E33 | Serie E33, mechanischer Encoder |
| V | THT vertikal (bedrahtet, Achse senkrecht zur Platine) |
| T | Zentralbefestigung mit Gewinde M7 × 0,75 × 6 mm, Mutter liegt bei |
| 6 | Taster mit 6 N Betätigungskraft |
| C | 32 Rasten, 16 PPR, Rastmoment 1,5 Ncm (E120). Bei der geplanten VT652 stand hier „5“: 16 Rasten, 16 PPR |
| 2 | Achs- und Frontplattendichtung nach IP68 (O-Ring ist montiert) |
| M | Achse montiert |
| 45 | Achstyp 45: Edelstahl, kurz, mit M2-Innengewinde |
| T | Blisterverpackung |

**Bezug:** bestellt bei RS, Bestellnummer 241-2358 (30.10.2026, E120). Die geplante VT652 gab es bei Farnell (3935230, am 26.10.2026 40,34 €), eine andere Farnell-Landesseite zeigte dort aber den Hinweis „No Longer Manufactured“. Alternativen siehe „Andere Achsen“ unten.

**Für den Breadboard-Aufbau** wird gleich der E33 verwendet und mit der ersten Bestellung gekauft (E117). Er kommt dafür direkt auf sein Trägerplatinchen (siehe unten), weil Jumperkabel nicht zuverlässig auf die flachen Pins passen. Ein KY-040 (EC11-Encoder) bleibt eine Notlösung, falls der E33 nicht lieferbar ist. Die Firmware ist praktisch dieselbe. Unterschiede: meist 20 Rasten, Pull-ups oft schon auf dem Modul, keine Abdichtung. Beschriftung dort: CLK = A, DT = B, SW = Taster.

## Warum dieses Modell

Gesucht war ein Encoder mit Rasten (eine Raste = ein Schritt, E60), einem Taster, der schon beim Herunterdrücken sauber schaltet (E59), einer Schutzklasse gegen den Nebel des Mistflow und gegen Tropfwasser von oben (Lage auf der Oberseite, E67), einfachem Einbau und kleiner Bauform.

- **Mechanisch statt optisch:** passiv, keine Versorgung, direkt an 3,3 V. Der Vorteil optischer Encoder (kein Kontaktverschleiß) zählt hier nicht: Bei ein paar Dutzend Rasten am Tag reicht die Lebensdauer jahrzehntelang (V47).
- **32 Rasten bei 16 PPR (E120):** Pro Raste ein halber Signalzyklus, 11,25° pro Raste. „Kräftig nach links“ (E60) braucht damit eine ganze Umdrehung, oder die Firmware rechnet um. Ob sich 32 Rasten unter dem kleinen Knopf blind gut zählen lassen, zeigt der Prototyp ([08](08_offene_fragen_und_ideen.md)). Geplant waren 16 Rasten (22,5°, eine halbe Umdrehung für „kräftig nach links“), hier stand „32 Rasten wären zu fein“. Im Warenkorb lag die VT6C2, der Nutzer hat sie bewusst behalten.
- **1,5 Ncm Rastmoment:** Der Knopf wird klein (1–2 cm Durchmesser). Die Kraft am Rand ist Rastmoment geteilt durch Radius: bei 2 cm Knopf ca. 1,5 N, bei 1 cm ca. 3 N. Mit 2,5 Ncm wären es 2,5 bzw. 5 N, das fühlt sich bei kleinem Knopf zäh und grob an. Der O-Ring der Dichtung erhöht das Moment laut Datenblatt noch leicht. Nebeneffekt: Mit 1,5 Ncm hält er über 1 Million Umdrehungen statt 300.000.
- **IP68 an Achse und Frontplatte**, vergoldete Kontakte. Die Frontplattendichtung ist genau das, was der Durchbruch auf der Oberseite gegen Tropfwasser braucht. Günstige Encoder (2–3 €) haben meist nur IP40 und oxidieren in feuchter Luft (V48).
- **Achse Typ 45:** nur 5 mm lang, passt ohne Kürzen unter einen Knopf von höchstens 10 mm Höhe.

## Technische Daten

### Mechanik

| | |
|---|---|
| Gehäuse | 11,5 × 12,3 × 4,9 mm, Metall (Zinkdruckguss vernickelt, glasfaserverstärktes Polyamid) |
| Rasten | 32 pro Umdrehung (11,25°), E120 |
| Rastmoment | 1,5 Ncm ± 30 % im Neuzustand, O-Ring erhöht leicht |
| Lebensdauer Drehung | > 1.000.000 Umdrehungen (bei 1,5 Ncm, Raumtemperatur) |
| Drehzahl | < 60 U/min laut Datenblatt (siehe Prüfpunkte in [08](08_offene_fragen_und_ideen.md)) |
| Zulässige Achsbelastung | 50 N Druck, 50 N Zug, 50 N seitlich (statisch, 20 mm über Auflagefläche) |
| Anzugsdrehmoment Mutter | < 100 Ncm |
| Achse elektrisch isoliert | > 500 V DC zum Kontaktsystem |

### Achse Typ 45

Edelstahl 1.4305. Länge 5 mm ab Oberkante Gewinde. Am Ende ein Mitnehmer von 4,5 mm Schlüsselweite (laut Zeichnung Vierkant, `[am Teil prüfen]`) mit **M2-Innengewinde, mindestens 4 mm tief**. Der Knopf wird aufgesteckt und kann mit einer M2-Schraube von oben gesichert werden.

### Taster

| | |
|---|---|
| Betätigungskraft | 6 N ± 30 % (Neuzustand) |
| Hub | 0,5 ± 0,2 mm, Schnappscheibe aus Edelstahl, vergoldet |
| Lebensdauer | > 200.000 Betätigungen |
| Prellen | < 2 ms (bei 2 Hz) |

### Elektrik (Drehung und Taster gleich)

| | |
|---|---|
| Schaltspannung | < 15 V DC (ohmsche Last) |
| Schaltstrom | < 10 mA (ohmsche Last). Mit 10-kΩ-Pull-up an 3,3 V fließen 0,33 mA |
| Übergangswiderstand | < 10 Ω über die gesamte Lebensdauer |
| Signal | 2-Bit-Quadratur, 16 PPR pro Kanal, **A vor B im Uhrzeigersinn** (von oben auf die Achse gesehen) |
| Phasenverschiebung | 90° ± 70° |
| Prellen Drehung | < 2 ms (bei 60 U/min) |
| Durchschlagfestigkeit | 500 V DC für 60 s |

*Quadratur:* Zwei Kontakte A und B schalten versetzt. Aus der Reihenfolge erkennt die Firmware die Drehrichtung. *PPR:* Pulse pro Umdrehung und Kanal.

### Umwelt

| | |
|---|---|
| Betriebstemperatur | −40 bis +85 °C |
| Luftfeuchte | < 93 % relative Feuchte (MIL-STD-202G, Methode 103B) |
| Schutzart gegen Frontplatte | **IP68** mit Zentralbefestigung, Achs- und Frontplattendichtung (geprüft 2 bar, 1 h). Ohne Dichtung nur IP60 |
| Dichtung | O-Ring aus NBR (Nitrilgummi), 70 Shore A, sitzt unten am Gewinde |

Wichtig: Die Frontdichtung wirkt nur, wenn der O-Ring zwischen Encodergehäuse und Gehäusedeckel gequetscht wird. **Keine Unterlegscheiben zwischen Encoder und Wand**, sonst ist die Frontdichtung wirkungslos.

## Einbau ins Gehäuse

**Durchbruch in der Oberseite des Gehäuses (E67):** Ø 7 mm (+0,04 / +0,13 mm) mit einer **Abflachung auf 6,2 mm** (+0,04 / +0,13 mm). Die Abflachung verhindert, dass sich der Encoder mitdreht. Im 3D-Druck je nach Drucker etwas Spiel zugeben.

**Mutter:** M7 × 0,75, Messing vernickelt, Schlüsselweite 10 mm, 2 mm dick. Ersatz: Elma 4516-40.

**Wandstärke:** Das Gewinde ist 6 mm lang, die Mutter braucht 2 mm davon. Die Oberseite darf an dieser Stelle also höchstens etwa 4 mm dick sein. Ideal sind 3–4 mm: Dann ragt nur die Mutter heraus. Ist die Wand dünner, an dieser Stelle innen eine Verstärkung drucken, **nicht** mit Unterlegscheiben ausgleichen (Dichtung, siehe oben).

**Höhe über der Oberseite:** Bei 4 mm Wand ragen etwa 2 mm Gewinde (= Mutter) plus 5 mm Achse heraus, zusammen etwa 7 mm. Das passt unter einen Knopf von höchstens 10 mm Höhe.

**Knopf:** Durchmesser 1,5–2 cm empfohlen (bei 1 cm wird das Greifen fummelig und die Rastkraft am Rand verdoppelt sich). Wird selbst gedruckt: Mitnehmerloch passend zur Achse (4,5 mm, mit Spiel), innen Platz für die Mutter, Sicherung per M2-Schraube oder strammer Passung.

## Anschluss

### Pinbelegung

Fünf Pins in einer Reihe, Raster 2,54 mm, Reihenfolge **B · S · S · C · A**. Pins flach, 0,23 × 0,8 mm.

| Pin | Funktion |
|---|---|
| A | Kontakt A der Drehung |
| B | Kontakt B der Drehung |
| C | gemeinsamer Kontakt der Drehung |
| S, S | die beiden Kontakte des Tasters |

**Female-Jumperkabel passen nicht zuverlässig** auf die flachen Pins (Jumperbuchsen sind für 0,64-mm-Vierkantstifte gebaut), Steckbretter ebenso schlecht.

### Trägerplatinchen

Der Encoder wird auf ein kleines Stück Lochraster (ca. 2 × 2 cm) gelötet, wie bei fertigen Encoder-Modulen:

- Die Pins passen direkt ins 2,54-mm-Raster. Leiterplattendicke laut Datenblatt 1 bis 1,5 mm.
- Die beiden Halteklammern des Gehäuses brauchen größere Löcher (Bohrplan im Datenblatt Seite 3), im Lochraster wahrscheinlich aufbohren. Klammern mit verlöten, sie halten den Encoder mechanisch.
- Handlöten: höchstens 300 °C für 3 s pro Pin.
- **C und einen der beiden S-Pins verbinden**, beide gehen auf GND.
- Abgewinkelte **4-polige Stiftleiste**: GND, A, B, SW. Von dort ein Kabel zur Hauptplatine.

Im Gehäuse sitzt der Encoder mit der Mutter in der Oberseite, das Platinchen hängt innen darunter.

### Beschaltung auf der Hauptplatine

| Leitung | Encoder-Pin | an | Beschaltung |
|---|---|---|---|
| GND | C + ein S | GND | |
| A | A | ESP32 GPIO10 ([Verbindungstabelle](../../hardware/verbindungstabelle.md), E02) | 10 kΩ Pull-up auf 3,3 V, RC-Filter 10 kΩ / 10 nF |
| B | B | ESP32 GPIO11 | 10 kΩ Pull-up auf 3,3 V, RC-Filter 10 kΩ / 10 nF |
| SW | anderes S | ESP32 GPIO12 | 10 kΩ Pull-up auf 3,3 V, RC-Filter 10 kΩ / 10 nF |

Das entspricht der von Elma empfohlenen Schnittstelle, ohne den dort vorgesehenen Schmitt-Trigger (74HC14): Die Eingänge des ESP32-S3 haben eine eigene Hysterese. Das RC-Glied (Zeitkonstante 0,1 ms) glättet Prellen, ohne den Taster spürbar zu verzögern. Pull-ups und Filter sitzen nahe am ESP32, so braucht das Platinchen keine 3,3-V-Leitung.

Signale sind **aktiv low**: geschlossener Kontakt = 0 V.

### Hinweise für die Firmware

- Drehung über den Hardware-Zähler **PCNT** des ESP32-S3 auswerten, mit dessen Glitch-Filter gegen Prellen.
- 16 PPR bei 32 Rasten: **eine Raste = ein halber Quadraturzyklus = 2 Flanken** (E120). Ein Schritt der Bedienung sind also 2 gezählte Flanken (bei Vierfach-Auswertung). In Ruhe stehen A und B abwechselnd beide offen und beide geschlossen. Bei der geplanten VT652 wären es 4 Flanken gewesen. Maßgeblich ist die [Verbindungstabelle](../../hardware/verbindungstabelle.md), „Folgen für die Firmware“.
- A vor B = im Uhrzeigersinn (von oben gesehen). Welche Drehrichtung „weiter“ bedeutet, ist noch offen ([08](08_offene_fragen_und_ideen.md), E67), deshalb in der Firmware umschaltbar halten.
- Taster: Auslösen bei der fallenden Flanke (Herunterdrücken), nicht beim Loslassen (E59).

## Andere Achsen der E33-VT652 (Stand 26.10.2026)

Falls die M45T nicht mehr lieferbar ist. Die Tabelle gilt für die geplante VT652 mit 16 Rasten. Ob es die anderen Achsen auch mit 32 Rasten (VT6C2) gibt, ist nicht geprüft. Alle Varianten sonst gleich (16 Rasten, 16 PPR, 1,5 Ncm, 6 N, IP68):

| Variante | Achse | Lieferbarkeit 26.10.2026 |
|---|---|---|
| E33-VT652-M03T | Messing, Ø 6 mm mit Abflachung, 8,5 mm lang | Farnell nicht mehr auf Lager, don-audio Bestellware (ca. 6 Wochen) |
| E33-VT652-M33T | Edelstahl, wie Typ 03 | kein Händler gefunden |
| E33-VT652-M01T | Messing, Ø 6 mm mit Abflachung, 16 mm lang | RS nur als 10er-Box, ausverkauft |

Achsen mit 8,5 mm brauchen eine flache Senkung für die Mutter in der Oberseite oder müssen um 2–3 mm gekürzt werden (Messing lässt sich leicht absägen, Edelstahl schwer). Im Notfall geht auch die Standardvariante mit 8 PPR (z. B. E33-VT632): Dann ist eine Raste ein halber Signalzyklus, die Firmware zählt 2 statt 4 Flanken pro Schritt.
