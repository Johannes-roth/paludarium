---
type: thema
status: aktuell
description: Drop-in-Tanks für Osmosewasser und Dünger mit dem Tankventil einer Nespresso-Maschine, Eigenbau aus Acrylglas, Stückliste, Betrieb und Wartung.
updated: 2026-11-02
decisions: [E7, E37]
---
# 11 · Vorratstanks

Das Gerät braucht zwei Vorräte: **Osmosewasser (RO) für die ATO** und **Flüssigdünger** für die Dünger-Pumpe. Als Standort kommen der schmale Spalt hinter dem Becken und ein Platz unter dem Becken in Frage (E78), das ist offen ([open_questions](../../project/open_questions.md)). Hier steht, wie die Tanks gebaut und angeschlossen werden. Die Pumpen stehen in [hardware/actuators/dosing_pumps.md](../../hardware/actuators/dosing_pumps.md), der Füllstand im Becken in [hardware/sensors/water_level.md](../../hardware/sensors/water_level.md).

## Anforderungen

| Anforderung | Warum |
|---|---|
| Schlank und maßgefertigt | Der Spalt hinter dem Becken ist schmal |
| **Drop-in:** blind nach oben herausheben, auffüllen, wieder absenken | Hinter dem Becken sieht man nichts und kommt kaum mit der Hand hin |
| Schlauchanschluss am Boden, **ohne Ventil oder Verriegelung zu bedienen** | Ein Knopf oder Hebel hinter dem Becken ist nicht erreichbar |
| Schließt beim Anheben **tropffrei** | Kein Wasser und kein Dünger auf Möbeln oder in der Nähe von Kabeln |
| RO-Tank nicht größer als der freie Platz im Becken | Passiver Überfüllschutz (E7): Selbst eine dauerhaft laufende Pumpe kann das Becken nicht überlaufen lassen |

## Prinzip: das Tankventil einer Nespresso-Maschine

Nespresso-Kapselmaschinen lösen genau dieses Problem: Der Wassertank wird abgenommen, aufgefüllt und wieder aufgesetzt, und zwar tropffrei und ohne Handgriff am Ventil. Die Teile sind ab Werk aufeinander abgestimmt und als Ersatzteile günstig zu haben.

So funktioniert es:
- Im **Tankboden** sitzt ein Ventil, das von selbst geschlossen ist.
- Die **Basis** („Ventilöffner“) ist fest montiert. Sie hat einen Dorn, eine Lippendichtung und ein Sieb.
- **Aufsetzen:** Der Dorn drückt das Tankventil auf, die Lippendichtung dichtet den Übergang ab. Die Flüssigkeit fließt durch das Sieb in den Schlauch zur Pumpe.
- **Abheben:** Das Ventil schließt wieder, bevor der Tank die Dichtung verlässt.

Damit braucht es weder Kupplung noch Verriegelung (Verworfenes siehe [unten](#verworfen)).

```
        ┌─────────────┐  ← Deckel mit Belüftungsloch (1–2 mm)
        │             │
        │  Acrylglas- │  ← Korpus, maßgefertigt, mit Acrifix verschweißt
        │  Tank       │
   ║    │             │    ║  ← U-Profile als Führung (Schlitten)
   ║    └───┬─────┬───┘    ║
   ║        │Flansch│      ║  ← ausgesägter Nespresso-Tankboden mit Ventil,
   ║        └──┬──┘        ║     mit 2K-Acrylatkleber eingesetzt
 ══╩═══════[Basis]═════════╩══  ← Ventilöffner (Dorn, Lippendichtung, Sieb),
               │                   auf die Bodenplatte geschraubt
               └── Schlauch 4/6 mm ──► Peristaltikpumpe ──► Becken
```

## Stückliste (pro Tank)

Für RO-Wasser und Dünger wird alles doppelt gebraucht. Bezugsquelle der Nespresso-Teile: Juraprofi.

| Teil | Funktion |
|---|---|
| **Ventilöffner für Krups XN761510** ([Juraprofi, Art. 19782](https://www.juraprofi.de/Nespresso-Ersatzteile/Krups/Gehaeuse-und-Wassertank/Ventiloeffner-fuer-Krups-XN761510-Nespressomaschine::19782.html)) | Basis. Wird auf die Bodenplatte hinter dem Becken geschraubt. Enthält Dorn, Lippendichtung und Sieb. Der Stutzen nach unten geht direkt in den Schlauch zur Pumpe |
| **Wassertank komplett für Krups Nespresso Citiz** ([Juraprofi, Art. 19677](https://www.juraprofi.de/Nespresso-Ersatzteile/Krups/Gehaeuse-und-Wassertank/Wassertank-komplett-fuer-Krups-Nespresso-Citiz::19677.html)) | „Organspender“: Gekauft wird er nur für seinen Boden, in dem das Ventil ab Werk dicht eingepasst ist |
| Acrylglas-Platten (PMMA) | Seitenwände, Boden, Deckel des eigenen Tanks |
| Acrifix 116 oder 192 | Acryl mit Acryl verkleben |
| 2K-Acrylatkleber (z. B. UHU Plus Acrylit, Stabilit Express) | Nespresso-Boden mit Acryl verkleben |
| 2 U-Profile (Alu oder Kunststoff) | Senkrechte Führung |
| Kabelbinder | Schlauch auf dem Stutzen sichern |

## Bau

1. **Spenderteil vorbereiten.** Aus dem Boden des Nespresso-Tanks eine rechteckige Platte (z. B. 5 × 5 cm) mit dem Ventil in der Mitte aussägen. Nicht direkt am Ventil schneiden, der Rand dient als Flansch. Kanten plan schleifen.
2. **Acryl-Korpus bauen.** Wände und Boden zuschneiden, in den Boden ein passendes Fenster für den Flansch sägen. Die Acrylteile **nur mit Acrifix** verkleben. Das ist ein Kaltschweißmittel: Die Kanten verschmelzen und werden dicht und klar.
3. **Flansch einkleben.** Hier treffen zwei verschiedene Kunststoffe aufeinander (Nespresso-Tank vermutlich SAN oder ABS, prüfen; dazu Acryl). Acrifix greift dabei nicht zuverlässig. Deshalb **2K-Acrylatkleber**, Spalt vollständig auffüllen und aushärten lassen. Die Stelle muss den Druck beim Aufsetzen auf den Dorn aushalten.
4. **Führung montieren.** Zwei U-Profile senkrecht an der Rückwand oder am Unterschrank. Der Tank läuft darin wie ein Schlitten und trifft den Dorn gerade und mittig. Ohne Führung kann er verkanten, undicht werden oder den Dorn abknicken.

## Betrieb und Sicherheit

- **Belüftung:** Der Deckel braucht ein kleines Loch (1–2 mm). Sonst entsteht beim Absaugen Unterdruck, die Förderung stoppt oder der Tank verformt sich.
- **Schlauch sichern:** Den Schlauch auf dem Stutzen der Basis mit einem Kabelbinder festziehen.
- **Die Pumpe ist das zweite Ventil.** Zwischen Basis und Pumpe steht immer Flüssigkeit. Abgedichtet wird diese Strecke nur von der Peristaltikpumpe, deren Rollen den Schlauch im Stillstand abquetschen. Das gilt für die DFR0523 (ATO) genauso wie für die Dünger-Pumpe. Folgen:
  - Vor einem Schlauchwechsel im Pumpenkopf **zuerst den Tank abheben**. Dann läuft nur der Schlauchinhalt aus.
  - Prüfen, dass die Pumpe im Stillstand sicher klemmt (siehe Prototyp-Tests in [open_questions](../../project/open_questions.md)).
- **Heberwirkung:** Steht der Tankboden höher als der Schlauchauslass im Becken, will die Flüssigkeit von selbst fließen. Steht er tiefer und taucht der Auslass ins Wasser, will Beckenwasser zurück in den Tank. In beiden Fällen hält nur die Pumpe dagegen. Naheliegende Abhilfe: **Auslass oberhalb der Wasserlinie** enden lassen, dann kann nichts zurücklaufen. Offen.
- **Neue Leckstelle am Tankplatz.** Basis, Dichtung und Klebestelle sind Stellen, an denen es tropfen kann, und die Pumpe dichtet nur die Strecke hinter der Basis ab. Ein Leckagesensor am Tankplatz ist trotzdem nicht vorgesehen, weil der Tank wenig fasst (E7, V58).
- **Größe des RO-Tanks:** Es gilt die Grenze aus E7. Das vordere Becken hat ca. 595 cm² Wasserfläche (gemessen), 1 cm freie Höhe fasst also knapp 600 ml. Rand gibt es kaum, befüllbar ist bis 2 mm unter die Kante. Der freie Platz entsteht nur dadurch, dass der Arbeitspegel tiefer liegt: Bei 1 cm Abstand darf der RO-Tank ca. 0,6 l fassen, das reicht etwa 2 Tage (siehe [dosing_pumps](../../hardware/actuators/dosing_pumps.md), [12](12_bestand_dooa.md)). Der Eigenbau hat den Vorteil, dass sich das Volumen genau darauf abstimmen lässt.

## Wartung

| Intervall | Aufgabe |
|---|---|
| Alle paar Monate, beim Auffüllen | Sieb der Basis mit warmem Wasser und kleiner Bürste reinigen. Flüssigdünger kristallisiert leicht aus, und Biofilm setzt sich fest |
| Bei Bedarf | Tank innen reinigen. Transparentes Acryl lässt Licht durch. Wachsen Algen oder Biofilm, Tank von außen abkleben und einen schmalen Sichtstreifen für den Füllstand lassen |

## Ideen fürs Zusammenspiel mit dem Gerät

- **Wägezelle unter der Bodenplatte** (HX711): Weil der Tank immer am selben Platz auf der Basis steht, lässt sich die Restmenge direkt wiegen. Das macht den zeitbasierten Zähler der DFR0523 genauer und erkennt nebenbei „Tank abgehoben“ und „Tank aufgefüllt“, ohne Knopfdruck (siehe Wägezellen-Frage in [open_questions](../../project/open_questions.md)).
- **Einfacher Kontakt „Tank sitzt“** als günstigere Variante, nur für Anwesenheit.

## Verworfen

Ausführlich in [project/decisions.md](../../project/decisions.md) (V25, V26).

| Idee | Warum nicht |
|---|---|
| Industrielle Schnellkupplungen (z. B. CPC) | Entriegelungstaste hinter dem Becken nicht erreichbar. Beidseitig absperrende Modelle haben starke Federn, die einen leeren, leichten Tank aus der Halterung drücken |
| Blind-Mate-Kupplungen (Server, Labor) | Teuer (ab ca. 80 €), brauchen eine sehr genaue senkrechte Führung und werden beim kleinsten Verkanten undicht |
| Kleben mit Aquariensilikon | Geht mit Acryl und SAN keine Bindung ein, löst sich unter Scherlast (Aufsetzen auf den Dorn) wie eine Haut ab |

## Offen

Gesammelt in [project/open_questions.md](../../project/open_questions.md):
- Maße des Spalts hinter dem Becken, daraus Querschnitt und Höhe der Tanks.
- Material des Krups-Tankbodens, damit der Kleber passt.
- Übergang vom Stutzen der Basis (4/6-mm-Schlauch) auf die Anschlüsse der Pumpen.
- Heberwirkung und Auslass über der Wasserlinie.
- Standort: hinter oder unter dem Becken (E78).
- Ein oder zwei Dünger-Tanks (z. B. Eisen und NPK getrennt)?
- Verträgt die Basis (Dichtung, Sieb) Flüssigdünger dauerhaft?
