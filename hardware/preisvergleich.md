# Preisvergleich Prio 1–4

*Stand: 30. Oktober 2026. Erster Durchgang, von Claude aus Suchergebnissen und Shopseiten zusammengetragen. Grundlage ist die [Bestellliste](bestellliste.md) nach PR #24 (Encoder E33 dabei, KY-040 nicht).*

> **Bitte so lesen:** Das ist eine Momentaufnahme, kein Warenkorb. Lagerbestände ändern sich täglich, und manche Suchergebnisse zeigen einen älteren Stand der Seite. Nur eine Seite wurde am 30.10. direkt abgerufen (Berrybase, ESP32-Board). **Vor dem Bestellen im Warenkorb prüfen.**
>
> - **brutto** = inkl. 19 % MwSt., **netto** = ohne MwSt. (Farnell, Conrad im Geschäftskundenmodus und Mouser zeigen oft netto).
> - **USD** = Listenpreis der US-Seite (DigiKey, Mouser, Pololu). Auf digikey.de und mouser.de gelten Euro-Preise, meist in ähnlicher Höhe, plus MwSt.
> - **nicht geprüft** = kein belastbares Angebot gefunden, es gilt weiter die Schätzung der Bestellliste.

## Gibt es dafür einen Dienst?

Teilweise. **Octopart** (octopart.com) vergleicht Preise und Lagerbestände vieler Distributoren in einer Suche, darunter DigiKey, Mouser, Farnell, RS, Conrad und TME. Das **BOM-Tool** von Octopart nimmt eine ganze Stückliste als CSV oder Excel und zeigt pro Zeile die Angebote. Es ist kostenlos, braucht aber ein Konto. Dafür liegt [`stueckliste_octopart.csv`](stueckliste_octopart.csv) bereit: hochladen, fertig.

**Nicht abgedeckt** sind die Maker-Shops (Berrybase, Eckstein) und Amazon. Für diese Teile bleibt der Vergleich von Hand, also diese Datei.

## Vergleich

| Kennz. | Teil | Menge | Gefundene Angebote | Günstigstes geprüftes | Schätzung Bestellliste |
|---|---|---|---|---|---|
| U4 | Espressif ESP32-S3-DevKitC-1-**N8R8** | 2 | DigiKey: 15 USD, lagernd laut Seite<br>Mouser: 13,30–15 USD, Suchergebnisse zeigen Lager. Am 29.10. auf mouser.de vom Nutzer als vergriffen gesehen, also widersprüchlich<br>Berrybase: 20,90 € brutto, N8R8 am 30.10. **nicht verfügbar** (Seite abgerufen) | DigiKey | 2 × 15–18 € |
| Q1, Q9, Q11 | Vishay SUP53P06-20-E3 | 4 | DigiKey: 1,40 USD, ca. 3 200 lagernd<br>Mouser: 2,40–2,83 USD (am 28.10. als 3,72 € geprüft)<br>Farnell: ca. 1 460 lagernd, Preis nicht im Ergebnis | DigiKey | 4 × 3,72 € |
| X1 | Kycon KPJX-PM-4S | 1 | RS: 6,13 £ netto (UK-Seite), DE-Preis nicht gefunden<br>DigiKey DE: nur **KPJX-PM-4S-S** gelistet, 2,19 €, 298 lagernd<br>Mouser: KPJX-PM-4S-S, ca. 9 970 lagernd | DigiKey (Variante -S) | 4–7 € |
| LS1 | Murata PKM22EPPH4001-B0 | 2 | nicht geprüft | – | 2 × 1–2 € |
| U1 | Pololu D36V50F5 | 1 | Berrybase: **34,95 €** brutto, 99 lagernd<br>Eckstein: 41,59 € brutto, lieferbar in ca. 8–10 Tagen, also nicht ab Lager (**Shopseite am 30.10. geprüft**)<br>Pololu direkt: 39,95 USD, Versand aus den USA und Einfuhrabgaben kommen dazu | Berrybase | 27–32 € |
| U11 | Pololu U3V50F24 | 1 | Eckstein: **38,02 €** brutto, lieferbar in ca. 8–10 Tagen, laut Shop „selten verkauft, meist nicht aktiv gelagert“ (**Shopseite am 30.10. geprüft**)<br>RobotShop EU: 33,16 € brutto, nur auf Bestellung<br>opencircuit (NL): 44,10 €<br>Pololu direkt: 27,95 USD (+ Versand, Einfuhr)<br>Berrybase: nicht gefunden | Eckstein | 18–23 € |
| U12 | Pololu D36V50F6 | 1 | Eckstein: **41,59 €** brutto, Lager nicht im Ergebnis<br>Pololu direkt: 39,95 USD, dort „rationed“ (knapp)<br>Berrybase: nicht gefunden | Eckstein | 27–32 € |
| X4 | Adafruit 2104 (HUB75-Breakout) | 1 | nicht geprüft | – | 3–4 € |
| U9 | Adafruit 4162 (VEML7700) | 1 | DigiKey: 4,95 USD, 125 lagernd<br>Paradisetronic (eBay): 9,75 € brutto inkl. Versand<br>Berrybase: führt das Teil, Preis nicht gefunden | DigiKey | 5–7 € |
| U13, U14 | Adafruit 904 (INA219) | 3 | Berrybase: **10,70 €** brutto<br>DigiKey: 9,95 USD, lagernd<br>*Nur zur Info:* No-Name-INA219-Modul bei Berrybase 3,70 €. Gewählt ist aber das Adafruit-Modul (E115) | Berrybase / DigiKey | 3 × 10–12 € |
| – | Adafruit 4965 (Leckagesensor) | 1 | nicht geprüft | – | 3–4 € |
| U8 | DFRobot DFR0821 (RTC DS3232) | 1 | Mouser DE: 10,32 €, nur **„ab Werk“**, also mit Lieferzeit<br>TME: aus dem Sortiment genommen<br>Eckstein: nicht geprüft | Mouser (Lieferzeit) | 6–9 € |
| – | DFRobot KIT0021 (DS18B20) | 2 | Farnell DE: 6,40 € netto (7,62 € brutto), derzeit **nicht lagernd**<br>Eckstein: führt das Teil, Preis nicht gefunden | Farnell (Zulauf) | 2 × 8–10 € |
| – | DFRobot SEN0205 (Füllstand) | 2 | Farnell: 7,21 € netto (8,58 € brutto), lagernd<br>DigiKey: lagernd (UK-Seite 5,17 £) | Farnell | 2 × 9–12 € |
| – | DFRobot DFR0523 (Dosierpumpe) | 2 | Eckstein: **36,35 €** brutto, sofort lieferbar<br>DigiKey: 27,50 USD, 29 lagernd<br>Arrow: 8,61 USD, 23 Stück. Auffällig billig, vermutlich Restposten, prüfen<br>Berrybase: führt das Teil, Preis nicht gefunden | DigiKey | 2 × 25–32 € |
| U5 | MCP23017-E/SP | 2 | Berrybase: 1,90 € brutto, lieferbar | Berrybase | 2 × 1,50–2,50 € |
| U2 | ATtiny85-20PU | 2 | RS DE: 5er-Pack 7,50 € netto | RS | 2 × 1,50–2,50 € |
| – | übrige Teile aus Abschnitt 3 (Reichelt): 74HCT245, MCP1702, Sockel, Transistoren, Dioden, Widerstände, Kondensatoren, Sicherungen, Klemmen, Leisten, Litze | – | nicht geprüft | – | zusammen 70–110 € |
| – | Mean Well GST220A12-R7B | 1 | Conrad: 62,10 € netto (**ca. 73,90 € brutto**), 101 lagernd<br>proconnecting.de: 62,10 €, ob netto oder brutto ist unklar<br>Reichelt: 82,95 € brutto<br>RS DE: 112,62 € brutto | Conrad | 55–75 € |
| – | Elma E33-VT652-M45T | 1 | Farnell DE: 25,20 € netto (**ca. 30 € brutto**), lagernd<br>RS: nur als 10er-Box | Farnell | 30–50 € |
| F1–F8 | Sicherungshalter RM 15 mm (Wittko) | 10 | nicht geprüft | – | 3–6 € |
| M1–M3 | D4184-Module, 5er-Pack | 1 | nicht geprüft | – | 8–15 € |
| X5, X17, X24 | JST-XH-Set | 1 | nicht geprüft | – | 10–15 € |

## Was auffällt

- **Die Pololu-Wandler sind teurer als geschätzt.** Zusammen ca. 115–121 € statt 72–87 €. Auch Pololu selbst verlangt für D36V50F5 und F6 je 39,95 USD.
- **Das Netzteil ist teurer als geschätzt.** In Deutschland gefunden ab ca. 74 € brutto (Conrad), bei Reichelt 83 €.
- **Der Encoder ist günstiger als geschätzt:** ca. 30 € brutto bei Farnell. In 17 steht für den 26.10. ein Preis von 40,34 €, die Abweichung beim Bestellen prüfen. Ebenso, ob Farnell an Privatkunden liefert.
- **Engpässe:** Das ESP32-Board ist bei Berrybase nicht verfügbar, bei Mouser widersprüchlich. Eckstein liefert die Pololu-Wandler in ca. 8–10 Tagen, nicht ab Lager. Die RTC DFR0821 gibt es bei Mouser nur ab Werk, TME hat sie ausgelistet. KIT0021 ist bei Farnell DE nicht lagernd.
- **Einbaubuchse X1:** DigiKey und Mouser führen die Variante **KPJX-PM-4S-S** mit Schirmblech, die ungeschirmte KPJX-PM-4S fand sich nur bei RS. Ob die -S-Variante passt, vor dem Bestellen klären (E81 nennt die ungeschirmte).

## Summe (grob)

Mit den günstigsten gefundenen Preisen und für den Rest der Schätzung aus der Bestellliste: **ca. 485–630 € plus Versand**. Das untere Ende setzt voraus, jedes Teil beim günstigsten Händler zu kaufen, und das kostet mehrfach Versand. Realistisch mit wenigen Händlern eher in der Mitte.

## Vorschlag: wenige Händler

DigiKey führt neben Board und MOSFETs auch viele Adafruit- und DFRobot-Teile. Damit ließen sich Abschnitt 1 und 2 der Bestellliste größtenteils in **einer** Bestellung bündeln:

| Händler | Was | Hinweis |
|---|---|---|
| DigiKey | ESP32-Board, SUP53P06, X1, Piezo, Adafruit 4162 und 904, SEN0205, DFR0523, wenn lagernd auch 2104, 4965, DFR0821, KIT0021 | Lager und Preis aller Teile auf digikey.de im Warenkorb prüfen |
| Berrybase und/oder Eckstein | die drei Pololu-Wandler | D36V50F5 bei Berrybase lagernd, F6 und U3V50F24 bei Eckstein |
| Reichelt | Kleinteile aus Abschnitt 3, Sicherungshalter, wenn vorhanden | Das Netzteil ist bei Reichelt ca. 9 € teurer als bei Conrad, spart aber einen Versand |
| Farnell | Encoder E33 | Nur sinnvoll, wenn Farnell an Privatkunden liefert |
| Amazon oder AZ-Delivery | D4184-Module, JST-XH-Set | |

## Nächster Durchgang

- Die mit „nicht geprüft“ markierten Zeilen ergänzen.
- Die Distributor-Teile über das Octopart-BOM-Tool mit [`stueckliste_octopart.csv`](stueckliste_octopart.csv) laufen lassen, das zeigt Live-Lagerstände.
