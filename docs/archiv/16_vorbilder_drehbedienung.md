---
type: recherche
status: archiv
description: Vorbilder für die Drehbedienung (Nest-Thermostat, iPod, Apple Watch, Surface Dial), abgeglichen mit dem Interaktionskonzept E59–E67, mit fünf Anregungen, die als offene Fragen in 08 stehen.
updated: 2026-10-26
decisions: [E59, E60, E61, E62, E64, E66, E67]
---
# 16 · Vorbilder für die Drehbedienung

*Stand: 26. Oktober 2026. Neu: Analyse von Nest-Thermostat, iPod, Apple Watch und Surface Dial mit Bezug zum Interaktionskonzept (E59–E66).*

Diese Datei sammelt, was Geräte mit Drehbedienung vormachen, und prüft es gegen das Interaktionskonzept in [04](../konzept/04_bedienung_und_alarme.md). Hauptvorbild ist das **Nest-Thermostat**: ein drehbarer Ring, das ganze Gerät drückbar, keine Taste. Ergänzend: **iPod** (Klickrad), **Apple Watch** (Digital Crown, das Drehrädchen an der Seite) und **Microsofts Surface Dial** (ein Drehknopf, der nur dreht, klickt und hält).

**Ergebnis in einem Satz:** Die Vorbilder bestätigen die Grundlinie von E59–E66 (ein Bedienelement, „Zurück“ als Eintrag, eine Sache pro Seite, Planung und Texteingabe aufs Handy). Neu und prüfenswert sind fünf Anregungen, gesammelt unter [Anregungen](#anregungen-für-das-konzept). Was davon übernommen wird, entscheidet sich in [08](../konzept/08_offene_fragen_und_ideen.md).

**Herkunft der Angaben:** Kürzel in eckigen Klammern verweisen auf die [Quellen](#quellen) am Ende. Die Nest-Angaben stammen aus der Google-Hilfe, dem Welcome Guide der 4. Generation, einem Nest-Patent und einer Reset-Anleitung mit Screenshots. Videos konnten nicht Bild für Bild ausgewertet werden. **Nicht belegbar** war deshalb: welcher Eintrag beim Öffnen des Nest-Menüs markiert ist, wie lange ein offenes Menü wartet und wie sich der Ring am Listenende verhält. Für das Konzept ist das unkritisch, E62 und E64 regeln diese Fragen bereits.

## Nest-Thermostat

### Was sich über 15 Jahre entwickelt hat

Konstant blieb das Grundmuster: drehen, drücken, Farbe zeigt den Zustand, „Zurück“ ist ein Eintrag. Bewegt hat sich die Arbeitsteilung mit dem Handy und die Form des Menüs.

| Thema | Anfang (2011/12) | Mitte (2015/17) | Heute (2024–26) |
|---|---|---|---|
| Ruhe-Screen | dunkel, wacht bei Nähe auf | *Farsight* (Großanzeige, die aus der Ferne lesbar ist): eine große Info ab ca. 3 m | Farsight in Stufen: ab ca. 1 m bis zu drei Zusatzinfos, Motive wählbar |
| Menüform | Textkreis am Rand, Fokus fest oben, das Menü dreht sich | Icon-Kreis, Vorschau schon beim Markieren | senkrechte Liste, „Back“ als erster Eintrag |
| Zurück | Eintrag „Done“ | „Done“, in der Zeitachse an beiden Enden | Eintrag „Back“ |
| Bestätigen | Klick übernimmt | Moduswechsel braucht einen zweiten Druck | wieder ein Druck |
| Planung am Gerät | Wochen-Zeitachse am Gerät | am Gerät, bei der Thermostat E eine Ebene tiefer | nur noch in der App |
| Einrichtung | komplett am Gerät | am Gerät | nur App, seit 2026 wieder auch am Gerät |

Die Planung verlässt also nach und nach das Gerät, die Steuerung im Moment bleibt am Ring:

```
                 1./2. Gen     3. Gen        Thermostat E   4. Gen
                 2011/12       2015          2017           2024
Ruhe-Screen      Wake          Farsight      grau, Wake     Farsight + Nahstufe
Startseite       Ring = Soll   Ring = Soll   Ring = Soll    Ring = Soll
Menü (Druck)     [Plan]        [Plan]        Modi, Eco      Back, Mode, Hold …
Settings         Karussell     20+ Einträge  [Plan]         14 Einträge
App              –             Nest/Home     Nest/Home      [Plan + Lernen]

[ ] = hier wird der Wochenplan hauptsächlich bearbeitet
```

### Menüarchitektur

Die Startseite ist kein Menüpunkt, sondern der Normalzustand: Der Ring stellt dort direkt die Temperatur ein, erst ein Druck öffnet das Hauptmenü. Darunter liegt höchstens eine weitere Ebene, in den Settings vereinzelt eine dritte (z. B. Reset → All Settings).

```
Ruhe / Farsight ──wecken──► Startseite ──Druck──► Hauptmenü
dunkel oder Großinfo        Ring = Sollwert       ├─ Done / Back ──► zurück zur Startseite
kein Fokus                  sofort, ohne Fokus    ├─ Modus ────────► Liste, ✓ = aktuell
                                                  ├─ Eco / Hold ───► Start/Stop bzw. Dauer
                                                  ├─ Lüfter*         (* nur bei passender Anlage)
                                                  ├─ Sensoren*
                                                  ├─ Zeitachse† ───► New · Change · Remove
                                                  ├─ Energieverlauf† ► ein Tag pro Scheibe
                                                  └─ Settings ─────► Done zuerst, Reset hinten

† nur bis 2017 am Gerät, heute in der App
```

Die Reihenfolge folgt der Kreis-Variante bis 2017. Seit 2024 lautet die Liste: Back, Mode, Hold, Eco Hold, Sensors, Fan, Settings [WG].

### Die Screens im Einzelnen

**1. Ruhe und Annäherung**
- **Aufbau:** Ohne Anwesenheit ist das Display dunkel. Bei Annäherung erscheint entweder die Startseite oder (mit Farsight) eine einzige, groß gesetzte Information: Solltemperatur, Raumtemperatur, Uhr oder Wetter. Ab Werk zeigt Farsight die Solltemperatur [G], [NC].
- **Stufen nach Abstand:** ab ca. 3 m die Großanzeige, ab ca. 1,5 m eine Nahansicht; die neueste Generation zeigt ab ca. 1 m bis zu drei frei wählbare Zusatzinfos [G].
- **Interaktion:** Drehen oder Drücken verlässt Farsight. Kein Element hat den Fokus. Warnungen erscheinen auch im Ruhezustand [G].
- **Ausblenden:** Nach dem Weggehen bleibt das Display ca. 20 s an [P].

**2. Startseite (Temperatur)**
- **Aufbau:** Solltemperatur groß in der Mitte, Raumtemperatur klein am Rand an ihrer Stelle auf der Skala. Darunter eine Statuszeile (z. B. „Heizen“ oder die Zeit bis zum Ziel) und Symbole wie das grüne Blatt für sparsame Einstellungen [G].
- **Zustand über Farbe:** Hintergrund orange beim Heizen, blau beim Kühlen, schwarz bei erreichtem Ziel, Aus oder Eco. Die Farbe wird kräftiger, je weiter Soll und Ist auseinanderliegen [G], [P].
- **Skala (frühe Generationen):** ein Kranz aus Strichen; Soll- und Istwert sind hervorgehoben, eine Animation läuft vom Ist- zum Sollwert. Die Skala blendet ca. 3 s nach der letzten Drehung aus [P].
- **Interaktion:** **Drehen ändert sofort die Solltemperatur**, im Uhrzeigersinn wärmer, ohne vorherigen Klick [P]. Drücken öffnet das Hauptmenü.
- **Entwicklung:** 2024 kommen das aktive Profil (Comfort, Eco, Sleep), Uhrzeit, Luftfeuchte und ein Satz dazu, was das Gerät gerade tut [WG].

**3. Hauptmenü**
- **Kreis-Variante (2011–2017):** Die Einträge liegen am Displayrand. Oben sitzt ein festes „aktives Fenster“; beim Drehen rotiert das ganze Menü in Drehrichtung, der markierte Eintrag bleibt immer oben [P]. Anfangs Text, ab 2014 Symbole.
- **Vorschau beim Markieren:** Ein markierter Eintrag zeigt schon Inhalt, ohne geöffnet zu werden: „Schedule“ den nächsten Wechsel, „Energy“ den Verbrauch von gestern, „Done“ Wetter, Uhrzeit und Raumklima [G].
- **Listen-Variante (2024):** senkrechte Liste, „Back“ als erster Eintrag [WG].
- **Zurück:** immer ein Eintrag („Done“ bzw. „Back“), nie eine Geste [P], [WG].
- **Einträge**, die nur bei passender Anlage existieren (Lüfter, Sensoren), erscheinen nur dann [G].

**4. Auswahlseiten (Modus, Eco, Hold)**
- **Modus:** kurze Liste, der aktuelle Modus mit Häkchen. Drehen im Uhrzeigersinn bewegt die Markierung nach unten, Drücken übernimmt [P]. Mitte der 2010er verlangte das Gerät einen zweiten Druck zur Bestätigung, heute nicht mehr [G].
- **Eco:** früher eine Seite mit „Start Eco“ bzw. „Stop Eco“, heute „Eco Hold“ mit Bestätigungsdruck [G].
- **Hold (2024):** Der Ring stellt die Dauer ein, Drücken bestätigt [G].

**5. Settings**
- **Karussell (2011–2017):** Jeder Eintrag ist eine runde Scheibe; Drehen im Uhrzeigersinn schiebt die nächste von rechts herein. **Die erste Scheibe ist „Done“ und zeigt die aktuelle Solltemperatur**, ein Druck darauf verlässt die Settings [P]. „Reset“ liegt ganz am Ende [HTG].
- **Zweiwertige Einstellungen** schalten per Druck direkt um, ohne Unterseite (z. B. Klickton an/aus, °C/°F). Die Helligkeit wechselt per Druck reihum zwischen Auto, Low, Medium, High und ändert sich dabei sofort sichtbar [P], [G].
- **Liste (2024):** rund 14 Einträge untereinander; Werte wie die Helligkeit regelt der Ring stufenlos, Drücken speichert [G].

**6. Zeitachse (Wochenplan, bis 2017 am Gerät)**
- **Aufbau:** Ein fester senkrechter Strich in der Mitte, der Plan läuft darunter durch; Sollwerte sind Punkte mit Zahl [P], [G].
- **Drehen** bewegt durch die Zeit, **schneller Drehen springt weiter** (ca. 4:1), mit einem Klickton pro 15 Minuten [P].
- **Drücken:** auf freier Stelle „New“, auf einem Punkt „Change“, „Remove“ oder „Done“. „Done“ liegt an beiden Enden der Achse [P], [G].

**7. Energieverlauf (bis 2017 am Gerät)**
- Die Startseite schrumpft zu einer kleinen Scheibe, daneben reihen sich Tage: gestern, vorgestern usw. Pro Tag der Verbrauch im Vergleich zum Durchschnitt und ein Symbol für den Hauptgrund (Wetter, Abwesenheit) [P].

**8. Dialoge und Bestätigungen**
- **Vom Nutzer ausgelöst, harmlos:** Bestätigen liegt auf dem Fokus, „Cancel“ bzw. „Change“ muss man andrehen (Sprache wechseln, Sperre einrichten) [G].
- **Folgenreich:** Werksreset (Stand 2016): „Reset“ wählen, **den Ring nach rechts drehen, bis der Regler ganz auf der anderen Seite steht**, „OK“ drücken, danach 10 Sekunden zum Abbrechen [HTG].
- **Notausgang:** Ring ca. 10 s gedrückt halten erzwingt einen Neustart, der einzige lange Druck im System [G].

**9. Eingabe von Text und Zahlen**
- **Text:** Die Zeichen liegen im Kreis am Rand, das Zeichen oben ist markiert, Drücken übernimmt es. Löschen und Fertig sind selbst Zeichen im Kreis [P], [G].
- **Zahlen (PIN, Postleitzahl):** Nur der aktuelle Wert ist sichtbar, der Ring ändert ihn, Drücken springt zur nächsten Stelle [P], [G].
- Seit 2024 entfällt Texteingabe am Gerät weitgehend, WLAN und Konto laufen über die App [G].

**10. Rückmeldung und Übergänge**
- Ein Schnappschalter liefert den Klick beim Drücken. Ein Klickton beim Drehen ist einstellbar; in der Zeitachse kommt er pro 15 Minuten, nicht pro Raste [P], [G].
- **Übergänge zeigen die Richtung:** seitliches Schieben zwischen Settings-Scheiben, Drehen des Kreismenüs, Heraus-Zoomen in Zeitachse und Energieverlauf, eine Wende-Animation („Münzwurf“) zum Modusmenü [P].

### Abgleich mit dem Konzept

| Nest-Muster | Beleg | Bezug zum Konzept |
|---|---|---|
| Kein Zurück-Taster, „Done“ bzw. „Back“ ist ein Eintrag | [P], [WG] | **Bestätigt** E59/E60: „Zurück“ am linken Anschlag |
| Fester Platz für den Fokus, der Inhalt bewegt sich | [P] | **Bestätigt** E60: eine Seite im Fokus, das Karussell schiebt |
| Reihen haben Enden: die Zeitachse endet links und rechts mit „Done“ | [G] | **Bestätigt** E60: Anschlag statt Kreis. Der Anschlag-Ton (E66) geht weiter als das Nest |
| Bestätigen liegt auf dem Fokus, Abbrechen muss man andrehen | [G] | **Bestätigt** E61/E62: Vorauswahl nur nach eigener Eingabe, die sichere Option ist nichts tun |
| Bestätigungsschritte wurden weniger (zweiter Druck 2015 → ein Druck 2024) | [G] | **Bestätigt** V41: keine Popups |
| Planung und Text wandern aufs Handy | [G] | **Bestätigt** E51/E55 |
| Was nur vor Ort Sinn ergibt, kommt zurück aufs Gerät (Einrichtung und Anlagentest 2026) | [G], [CE] | **Bestätigt** E50/E53: Bauteiltest und Sperre nur am Gerät |
| Eine Information pro Screen, Farbe zeigt den Zustand | [G] | **Bestätigt** E60 und die Ampel der Status-Pixel |
| Display bleibt nach dem Weggehen ca. 20 s an | [P] | **Datenpunkt** für den Zeitablauf (E64) |
| Startseite ist an den Hauptwert gekoppelt: Drehen ändert sofort die Temperatur | [P] | **Bewusst anders** (E62): Das Gerät hat keinen einzelnen Hauptwert, die erste Eingabe weckt nur |
| Information nach Abstand gestuft (Farsight) | [G] | **Bewusst anders:** ohne Abstandssensor nicht übertragbar; „aus der Ferne wenig“ übernehmen die Status-Pixel |

**Nicht übertragbar:** Zeitachse, PIN-Eingabe per Ring und die Lernfunktion. Diese Dinge liegen im Konzept bewusst in der Web-App.

## iPod (2001–2014)

Kein iPod kam nur mit Drehen und Drücken aus: Jeder hatte eine eigene Taste „Menu“ für Zurück. Gerade das macht ihn lehrreich.

| Muster | Beleg | Bezug zum Konzept |
|---|---|---|
| Zurück war immer eine eigene Taste: „Menu“ kurz geht eine Ebene zurück, gehalten springt es zum Hauptmenü | [iP1], [iP2] | Zurück ist die Funktion, die am ehesten eigene Hardware verdient. Die reservierten Pins (V43) sind die richtige Absicherung |
| Apple übernahm das Rad von einem Bang & Olufsen-Telefon, dessen Drehungen ein Ton aus dem Lautsprecher begleitete, um ein fühlbares Gefühl zu erzeugen | [FC] | **Bestätigt** E66: Ton pro Raste und Anschlag-Ton sind das Originalrezept, nicht nur eine Notlösung |
| Klickton abschaltbar („Clicker“ in den Einstellungen) | [iP3] | **Bestätigt:** Bedienungstöne abschaltbar |
| Senkrecht = Einträge derselben Ebene: ein Markierungsbalken läuft durch die Liste. Ein Druck führt eine Ebene tiefer, der neue Screen schiebt sich seitlich herein | [iP2], [TV] | **Anregung:** Im Konzept sind Karussell, Menü und Bauteiltest alle waagerecht. „Eine Ebene tiefer“ sieht dann aus wie „eine Seite weiter“ |
| Ein Pfeil hinter einem Menüeintrag zeigt, dass er in ein weiteres Menü führt | [iP4] | **Anregung** zu E61 |
| Ab 2007: Liste links, rechts eine Fläche mit passendem Bild | [REG] | Zweite Bestätigung für die Vorschau beim Markieren (Nest) |
| Schnelles Drehen blendet einen Buchstaben ein, man springt dann durchs Alphabet | [iP3] | Für die kurzen Reihen im Konzept nicht nötig. Das Gegenstück ist der Anschlag: kräftig nach links = das Wichtigste |
| Im „Now Playing“-Screen regelt das Rad die Lautstärke | [iP5] | Ein Bedeutungswechsel des Drehens funktioniert, wenn der Screen ihn klar zeigt. Im Konzept heißt Drehen immer „Fokus bewegen“, das ist einheitlicher |

## Apple Watch (Digital Crown)

| Muster | Beleg | Bezug zum Konzept |
|---|---|---|
| Die Crown dreht um eine waagerechte Achse, deshalb sind Listen und Tabs senkrecht: Die Bewegung auf dem Screen folgt der Bewegung des Fingers | [HIG] | **Bestätigt** das waagerechte Karussell: Der Encoder sitzt auf der **Oberseite** des Gehäuses (E67), die Achse steht senkrecht, der Finger bewegt sich waagerecht |
| Rückmeldung entweder in festen Drehabständen oder pro neuem Eintrag; Apple empfiehlt, sie abzuschalten, wenn sie nicht zur Animation passt | [HIG] | Ton und sichtbare Bewegung müssen gleichzeitig kommen. Im Konzept ist eine Raste ein Schritt (E59), damit fällt beides zusammen |
| Ein Picker zeigt bei jeder Drehung sofort den neuen Wert | [HIG] | **Bestätigt** die Paginierung, die beim Drehen sofort erscheint |

**Offen durch die Lage oben:** Im Uhrzeigersinn gedreht (von oben gesehen) läuft die **vordere** Kante des Knopfs nach links. Wer den Knopf greift, denkt „im Uhrzeigersinn = weiter, nach rechts“ wie beim Lautstärkeknopf oder beim Nest. Wer mit einem Finger an der Vorderkante wischt, erwartet womöglich das Gegenteil. Prüfpunkt in [08](../konzept/08_offene_fragen_und_ideen.md).

## Surface Dial (Microsoft)

| Muster | Beleg | Bezug zum Konzept |
|---|---|---|
| Nur drei Gesten: drehen, klicken, halten. Halten hat genau eine Bedeutung: das Menü öffnen | [MS1] | Falls der lange Druck aus der Reserve geholt wird (V42): eine einzige, überall gleiche Bedeutung |
| Das Menü hat Platz für sieben Einträge, Richtlinie: so wenige wie möglich | [MS2] | **Bestätigt:** Das Menü hat fünf feste Einträge |
| Fühlbare Rückmeldung in einstellbaren Schritten | [MS3] | Der Encoder hat feste Rasten; der Ton übernimmt, was das Dial per Vibration macht |

## Anregungen für das Konzept

Noch nicht entschieden, stehen als offene Fragen in [08](../konzept/08_offene_fragen_und_ideen.md):

1. **Vorschau beim Markieren** (Nest, iPod): Ein Menüeintrag zeigt schon einen Wert, z. B. „Nachfüllen“ mit Tankstand. Platz bei 10–12 Zeichen prüfen.
2. **Drehgeste plus Abbruchfenster für „Freigeben“ der Watchdog-Sperre** (Nest-Werksreset): bis zum Anschlag drehen, drücken, danach einige Sekunden zum Abbrechen. Verträgt sich mit „kein langer Druck“ (E59).
3. **„Zurück“ zeigt sein Ziel** (Nest-Settings): Symbol oder Wert der Seite, zu der man zurückkehrt.
4. **Ebenenwechsel mit einer eigenen Bewegung** (iPod): z. B. Menü und Bauteiltest schieben sich von unten herein, während Seiten derselben Ebene seitlich wechseln.
5. **Zeichen für „öffnet etwas“** (iPod): z. B. „›“ hinter Einträgen, die eine Unterseite öffnen, im Unterschied zu Buttons, die sofort auslösen.

## Quellen

- **[P]** [Nest-Patent US 10,241,527 „Thermostat graphical user interface“](https://patents.google.com/patent/US10241527) (eingereicht 2012, Bedienkonzept der 1. Generation; nicht jede beschriebene Variante wurde so ausgeliefert)
- **[G]** Google-Hilfe: [Displays und Quick View](https://support.google.com/googlehome/answer/9243193?hl=en-GB) · [Einstellungen](https://support.google.com/googlehome/answer/9244728?hl=en) · [Modi und Eco](https://support.google.com/googlehome/answer/9247301?hl=en) · [Sperre](https://support.google.com/googlehome/answer/9247319?hl=en) · [Zeitpläne am Gerät](https://support.google.com/googlehome/answer/10184481?hl=en) · [Farsight 4. Gen](https://support.google.com/googlenest/answer/16633204?hl=en) · [Software-Historie](https://support.google.com/googlehome/answer/9263516?hl=en-GB)
- **[WG]** [Welcome Guide Nest Learning Thermostat 4. Gen (PDF)](https://www.siglers.com/mwdownloads/download/link/id/13834)
- **[HTG]** [How-To Geek: Werksreset mit Screenshots (2016)](https://www.howtogeek.com/254533/how-to-factory-reset-and-uninstall-your-nest-thermostat/)
- **[CE]** [CE Pro: Software 2.4 der 4. Gen](https://www.cepro.com/sponsored/the-nest-learning-thermostat-4th-gen-updated-for-pros-like-you/627397/)
- **[NC]** [Google Nest Community: Farsight-Werkseinstellung (zitiert die Google-Hilfe)](https://www.googlenestcommunity.com/t5/Nest-Thermostats/Current-temp-on-display/m-p/544470)
- **[iP1]** [O'Reilly: Meet the iPod](https://oreilly.com/library/view/ipod-itunes/059652675X/ch01.html)
- **[iP2]** [O'Reilly: The iPod Menus](https://oreilly.com/library/view/ipod-itunes/059652675X/ch01s04.html)
- **[iP3]** [iPod classic Features Guide (Apple)](https://www.scribd.com/doc/148237827/iPod-Classic-Features-Guide)
- **[iP4]** [iPod nano 2nd gen Features Guide (Apple)](https://www.slideshare.net/slideshow/i-pod-nano2ndgenfeaturesguide/16919052)
- **[iP5]** [O'Reilly: Meet the iPod (2004)](https://oreilly.com/library/view/ipod-itunes/0596006586/ch01.html)
- **[TV]** [plasticbag.org: iPod und TiVo](https://plasticbag.org/?p=3973)
- **[REG]** [The Register: iPod Classic Review (2007)](https://www.theregister.co.uk/2007/09/13/review_apple_ipod_classic/?page=2)
- **[FC]** [Fast Company: Apple's Inspiration For The iPod? Bang & Olufsen](https://www.fastcompany.com/3016910/apples-inspiration-for-the-ipod-bang-olufsen-not-dieter-rams)
- **[HIG]** [Apple Human Interface Guidelines: Digital Crown](https://developer.apple.com/design/human-interface-guidelines/digital-crown)
- **[MS1]** [Microsoft Learn: RadialController](https://learn.microsoft.com/en-us/uwp/api/windows.ui.input.radialcontroller)
- **[MS2]** [Microsoft Learn: Surface Dial interactions](https://learn.microsoft.com/en-us/windows/uwp/design/input/windows-wheel-interactions)
- **[MS3]** [Surface Dial Produktseite](https://www.microsoftestore.com.hk/product/surface-dial)
