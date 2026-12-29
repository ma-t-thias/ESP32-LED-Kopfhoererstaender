# Platine v2 für den Ständer v2 (mit Kopfhörer-Sensor und Mikrofon)

Status: **Die erste Platine (bestellt bei AISLER am 12.12.2026, Lieferung ca. 21.12.) hat noch den alten Stand:** C3 mit 2,54 mm Raster (Beinchen zusammenbiegen), ohne C4 und ohne SHT31-Stecker. Die Gerber-Dateien im Ordner `out/` sind der **endgültige Hardware-Stand (Stand 20.12.2026)** mit C3 im Raster 5,08 mm, zweitem Elko C4 hinter D1 und Stecker für den Klimasensor SHT31-D. Sie gelten für die nächste Bestellung. Wie die erste Platine nachgerüstet wird, steht unten unter „Alte Platine nachrüsten“. Die Firmware kennt Sensor und Mikrofon (Einstellungen → Kopfhörer, Effekt „Musik“), am echten Aufbau ist beides noch ungetestet.

Die Platine v2 sitzt im neuen ovalen Sockel des Ständers v2 (siehe [`../gehaeuse/staender-v2/`](../gehaeuse/staender-v2/)). Dort ist deutlich mehr Platz als im alten Sockel, deshalb ist sie ein schlichtes Rechteck mit 4 Befestigungslöchern. Gegenüber der [Platine v1](../platine/) kommt Folgendes dazu:

- **Kopfhörer-Sensor:** Anschluss für eine FSR-Drucksensor-Folie (FSR402 o. ä.) unter der Druckplatte in der Kopfhörer-Auflage. Die Folie liegt zwischen 3,3 V und GPIO0, R5 (22 kΩ) zieht nach GND, C3 (100 nF) glättet. Ohne Kopfhörer liegt GPIO0 bei ca. 0 V, mit Kopfhörer je nach Gewicht bei ca. 1–3 V.
- **Mikrofon:** Steckplatz für ein rundes I2S-Mikrofonmodul INMP441 (Ø 14 mm, 2 × 3 Pins) für die Musik-Reaktion. SCK = GPIO19, WS = GPIO20, SD = GPIO21, L/R auf GND (linker Kanal).
- **Schutz am Eingang:** Polyfuse F1 (4 A Haltestrom) und TVS-Diode D2 (5 V) direkt hinter dem USB-C-Eingang.
- **Zweiter Elko C4 (1000 µF) hinter D1:** Der ESP meldete beim Einstecken „Unterspannung“, weil C1 vor D1 sitzt und die ESP-Versorgung hinter D1 keinen eigenen Puffer hatte. C4 sitzt liegend links oben neben D1 direkt an der ESP-Versorgung (VESP).
- **Klimasensor SHT31-D (optional):** Stecker J8 (3V3, GND, SCL, SDA) für das Sensormodul im Sockel und zwei Pads J9 für die Leitungen vom ESP (SDA = IO18, SCL = IO8).
- **Ein Anschluss zum ESP:** Alle Leitungen zum ESP laufen über eine 10-polige Stiftleiste J7 (ein Kabel statt mehrerer).
- **USB-Daten nicht mehr über die Platine:** Für PC-Sync führt das Datenkabel jetzt direkt von der USB-C-Buchsenplatine (Pins 5–6) zum ESP (J3 Pin 12 = GPIO13 = D+, J3 Pin 11 = GPIO12 = D−). Es bleibt der Schalter: gesteckt PC-Sync, abgezogen nur Strom.

![Bestückungsplan](out/platine_v2_bestueckung.png)

![Explosionszeichnung der Platine v2](../../images/explosion/platine_v2_explosion.png)

Explosionszeichnung (aus den 3D-Modellen des KiCad-Projekts, Stand 21.12.2026): welches Bauteil wohin gehört. Skripte: [`explosion/`](explosion/) (`gen_explosion_render.py` mit Blender, ruft `kicad-cli` auf, dann `gen_explosion_label.py` mit Python/Pillow).

Ansicht von der Bauteilseite. Gelb ist die Massefläche (GND), die farbigen Bahnen sind die übrigen Netze (Kupfer unten). Die hellblau gestrichelten Linien liegen auf der Bauteilseite: 3V3 zum Mikrofon und eine kurze Masse-Brücke von L/R zu GND am Mikrofon.

## KiCad-Projekt

Zusätzlich zum Generator gibt es ein KiCad-Projekt in [`kicad/`](kicad/) (Schaltplan, Leiterplatte, 3D-Modelle, Prüfberichte). **Der Generator `gen_platine_v2.py` bleibt die Vorlage, bestellt wird mit den Gerbern aus `out/`.** Das KiCad-Projekt hat dieselben Pads, Bohrungen, Netze und denselben Umriss und ist zum Ansehen in 3D (Alt+3), für ERC/DRC und für spätere Änderungen von Hand gedacht. Es entspricht dem Layout von PR 88 (J4 x 21,5, R3 x 18,0, R4 x 15,46, J8/J9 x 21,5). Details in [`kicad/LIESMICH.txt`](kicad/LIESMICH.txt).

**3D-Modell für CAD:** [`out/platine_v2.step`](out/platine_v2.step) enthält die Platine mit allen Bauteilen als Volumenkörper (SolidCraft: *Insert STEP*). Ursprung ist wie im CAD-Aufbau die Mitte des Sockels, die Unterseite liegt bei z 0. Mit z +6,99 mm liegt die Oberseite wie im Aufbau bei z 8,5. Nach einer Änderung an der KiCad-Platine neu erzeugen mit `python docs/hardware/platine-v2/kicad/skripte/export_step.py`. Die IC-Fassung ist nicht enthalten, der IC sitzt im Modell direkt auf der Platine.

## Maße und Einbau

- Größe **64 × 52 mm**, Ecken mit 2 mm gerundet. Koordinaten wie im SolidCraft-Modell: Ursprung = Mitte des Sockels, +y zeigt zum Display.
- Umriss x −32…32, y −22…30.
- 4 Befestigungslöcher Ø 2,7 mm für M2,5 bei (−29/−19), (29/−19), (−29/21), (29/21). Die Dome im Sockel-Boden müssen an diese Stellen.
- Bis zur Sockeldecke sind über der Platine ca. 17 mm frei. Die höchsten Bauteile sind F1 (RGEF400, flaches Rechteck, im Modell 8,5 × 2,5 × 11,5 mm, laut Datenblatt höchstens 8,9 × 3,0 × 12,8 mm, Oberkante der Platte ca. 14,3 mm über der Platine, bis zur Sockeldecke bleiben im Worst Case etwa 2,7 mm) und D2 (stehend, ca. 12 mm). Wird es zu eng, F1 vor dem Einlöten flach umlegen (die Beinchen sind lang genug). C1 und C4 liegen. C4 (Ø 8,2 mm, 16,7 mm lang) liegt mit dem Körper nach unten zwischen Befestigungsloch (−29/21) und D1 (Körper x −26,2…−18,0, y 10,6…27,3); der Schraubenkopf bleibt ca. 0,6 mm frei, zu C1 bleiben ca. 0,9 mm.
- Das Mikrofonmodul liegt flach auf zwei kurzen 1×3-Stiftleisten im markierten Kreis vorne rechts. Die Mitte (= Schallloch) liegt bei x 17,04 / y 22,69. Der Mikrofonchip zeigt nach unten zur Platine, die Beschriftung mit dem Schallloch nach oben. Genau darüber braucht der Sockel eine Schallöffnung. Zum Schraubenkopf bei (29/21) bleiben ca. 2,5 mm.
- **J7 nicht als gerade Stiftleiste mit Dupont-Stecker** (zu hoch): 90°-Stiftleiste nach vorne oder Litze direkt einlöten, am ESP-Ende Dupont-Buchsen.
- J4 (ARGB, 90°-Stiftleiste) zeigt an der rechten Kante nach außen. Seine Pads sitzen bei x 21,5 (8 mm weiter innen als vorher), R3 bei x 18,0 und R4 bei x 15,46 (7 mm näher am IC). Die langen Stifte der 90°-Stiftleiste (10 mm) reichen so bis x 31,7: Die ganze Stiftleiste liegt samt Zeichnung auf der Platine und ragt nicht über die Widerstände oder den Rand. Hinweis: Die Lage von J4 ist im Sockel-Modell (ARGB-Schlitz) zu prüfen.

## Dateien

| Datei | Zweck |
|---|---|
| `out/platine_v2_gerber.zip` | **Fertigungsdaten zum Hochladen beim Leiterplatten-Shop** (Gerber + Bohrdateien) |
| `out/platine_v2_bestueckung.png` | Bestückungsplan |
| `out/platine_v2_aetzvorlage_A4.pdf` | Ätzvorlage 1:1, zwei Kopien auf A4. Mit 100 % drucken. |
| `out/platine_v2_aetzvorlage_600dpi.png` | Dieselbe Vorlage als Bild |
| `gen_platine_v2.py` | Erzeugt alles neu: `pip install shapely pillow`, dann `python3 docs/hardware/platine-v2/gen_platine_v2.py` |

Das Skript prüft beim Erzeugen die Abstände zwischen den Netzen und zur Massefläche (mindestens 0,45 mm), zum Rand und zu den Befestigungslöchern, dass jedes Netz durchgehend verbunden ist und dass die Massefläche zusammenhängt. Aktuell: keine Probleme, eine zusammenhängende Massefläche.

## Online bestellen

`out/platine_v2_gerber.zip` beim Shop hochladen (z. B. AISLER). Optionen wie bei v1: **2 Lagen, FR-4, 1,6 mm, 35 µm Kupfer, HASL bleifrei, Lötstopp grün, Bestückungsdruck weiß**. Kleinste Bohrung 0,8 mm, kleinster Abstand 0,45 mm, Bahnbreite ab 0,8 mm.

| Datei | Lage |
|---|---|
| `platine-v2-F_Cu.gtl` | Kupfer oben: Lötaugen, die 3V3-Bahn zum Mikrofon und die Brücke L/R → GND |
| `platine-v2-B_Cu.gbl` | Kupfer unten: Leiterbahnen und Massefläche |
| `platine-v2-F_Mask.gts`, `platine-v2-B_Mask.gbs` | Lötstopplack oben/unten |
| `platine-v2-F_SilkS.gto` | Bestückungsdruck (Bauteilnamen, Pinbelegung, Polung, Copyright) |
| `platine-v2-Edge_Cuts.gm1` | Umriss |
| `platine-v2-PTH.drl`, `platine-v2-NPTH.drl` | Bohrungen durchkontaktiert / ohne Kupfer (4 × M2,5) |

## Selbst ätzen

Die Ätzvorlage zeigt die Unterseite von der Bauteilseite aus gesehen, also **nicht spiegeln**. Prüfmaß 64,0 × 52,0 mm. Die beiden Bahnen auf der Bauteilseite als isolierte Drähte oben einlöten: 3V3 von J7 Pin 3 zu J6 VDD und L/R zu GND am Mikrofon (sonst hängt L/R in der Luft).

## Bauteile

| Teil | Wert | Montage |
|---|---|---|
| U1 | 74AHCT125 (DIP-14) | Kerbe nach rechts, Pin 1 oben rechts (eckiges Pad). **In eine DIP-14-Fassung (gedrehte Kontakte) stecken, nicht einlöten:** So lässt sich der IC tauschen, ohne zu entlöten. Die Fassung ist ca. 4 mm hoch (Unterkante IC bei ca. 4 mm, Oberkante bei ca. 8 mm über der Platine), das passt unter die Sockeldecke (17 mm frei). Fassungslänge ca. 19 mm: zu den LED-Pads bleiben ca. 0,6 mm. |
| C4 | 1000 µF / 10 V, Elko Ø 8,2 × 16,7 mm, Raster 3,5 | **liegend** links oben neben D1, Körper nach unten (−y). Plus ins eckige Pad (rechts), Minus links. Direkt an der ESP-Versorgung hinter D1. Bein-Enden 1 mm lang lassen, Körper flach auf die Platine legen. |
| C1 | 1000 µF / 10 V, Elko Ø 8,2 × 16,7 mm, Raster 3,5 | **liegend** links, Körper nach oben (Richtung LED-Anschluss). Plus ins eckige Pad. |
| C2 | 100 nF Keramik, Raster 5,08 | neben U1 Pin 14 |
| C3 | 100 nF Keramik, Raster 5,08 | neben R5, steht auf der Platine, Körper ca. 3 mm über der Platine einlöten (Sensor-Glättung) |
| R1 | 330 Ω | stehend über U1 |
| R3 | 1 kΩ | stehend, nur für den ARGB-Eingang |
| R4 | 2 kΩ | stehend, nur für den ARGB-Eingang |
| R5 | 22 kΩ | stehend, Spannungsteiler für den FSR-Sensor |
| D1 | 1N5819 | stehend, Körper über dem runden Pad (Anode), Ring ins eckige Pad (Kathode) |
| D2 | SA5.0A (TVS, DO-15) | stehend, Körper über dem runden Pad (Anode, GND), Ring ins eckige Pad (Kathode, +5 V) |
| F1 | Polyfuse Littelfuse RGEF400 (4 A halten, 6,8 A auslösen, 16 V), radial, Raster 5,1, ca. 9 × 13 mm | beliebig herum. Der Haltestrom sinkt mit der Temperatur (bei 40 °C im Sockel 3,5 A laut Datenblatt), das reicht für 2,4 A LEDs + ESP. **Nicht die RXEF375:** gleicher Strom, aber für 72 V gebaut und mit ca. 27 × 32 mm und 10,9 mm Raster viel zu groß. Die RGEF300 wäre warm zu knapp. |
| J1 | Litze ≥ AWG 22 direkt einlöten | USB-Eingang: − = GND, + = VBUS der USB-C-Buchsenplatine (Pins 1–2 der 8er-Leiste). Kein dünnes Jumperkabel, es fließen bis ca. 2,7 A. |
| LED | Pads 1×3 (jetzt rechts neben C1, x −18,5…−13,4 / y 2, mind. 0,5 mm Luft zum IC) | Pigtail mit JST-SM zum Streifen: +, G, D |
| J4 | Stiftleiste 1×4, 90° | ARGB vom Mainboard (5V nc, D, Lücke, G). Dritten Stift vor dem Einlöten ziehen. |
| J5 | Stiftleiste 1×2 oder Litze | FSR-Folie (Polung egal) |
| J6 | 2 × Stiftleiste 1×3 (liegen dem Modul bei) | Mikrofonmodul INMP441, flach liegend, Chip nach unten, Schallloch nach oben |
| J8 | Stiftleiste 1×4 oder Litze (optional) | SHT31-D, von links: 3V3 (eckig), GND, SCL, SDA. Es gilt der Aufdruck auf dem Modul, nicht die Farbschilder im Bild des Händlers. |
| J9 | 2 Pads, Litze oder Stiftleiste (optional) | Leitungen vom ESP zum Sensor: SDA = GPIO18 (J3 Pin 16), SCL = GPIO8 (J3 Pin 9). Direkt mit SDA/SCL von J8 verbunden. |
| J7 | 90°-Stiftleiste 1×10 oder Litze | Kabel zum ESP (siehe unten) |

## Anschluss ESP (J7)

| J7 Pin | Signal | ESP32-C6-Touch-LCD-1.9 |
|---|---|---|
| 1 | 5V (VESP, hinter D1) | J4 Pin 1 (VBUS) |
| 2 | GND | J4 Pin 3 (GND) |
| 3 | 3V3 | J4 Pin 5 (3V3) |
| 4 | GPIO0 (FSR) | J3 Pin 4 |
| 5 | GPIO3 (LED-Daten) | J3 Pin 7 |
| 6 | GPIO23 (ARGB-Eingang) | J4 Pin 9 |
| 7 | GPIO19 (I2S SCK) | J3 Pin 17 |
| 8 | GPIO20 (I2S WS) | J3 Pin 19 |
| 9 | GPIO21 (I2S SD) | J3 Pin 20 |
| 10 | GND | J3 Pin 18 (GND) |

## Klimasensor SHT31-D (J8, J9)

Optional. Wer keinen Sensor einbaut, lässt J8 und J9 frei, die Firmware erkennt ihn von selbst. Rechts unter dem Mikrofon (x 21,5…29,1 / y 14 und 17,5, J8 Pin 1 liegt in einer Spalte mit den J4-Pads):

| Pad | Signal | Woher / wohin |
|---|---|---|
| J8 Pin 1 (eckig) | 3V3 | Bahn oben (Draht beim Selbstätzen) vom Mikrofon-Anschluss VDD, bei der Bestellung eine Leiterbahn auf der Oberseite |
| J8 Pin 2 | GND | Massefläche |
| J8 Pin 3 | SCL | verbunden mit J9 SCL, Leitung zum ESP J3 Pin 9 (GPIO8) |
| J8 Pin 4 | SDA | verbunden mit J9 SDA, Leitung zum ESP J3 Pin 16 (GPIO18) |

Die Reihenfolge entspricht den Pads am Modul (VIN, GND, SCL, SDA), die Litzen werden 1:1 verlötet und kreuzen sich nicht. Trotzdem vor dem Löten nach dem Aufdruck auf dem Modul prüfen.

Das SHT31-Modul bringt seine Pull-up-Widerstände mit. Versorgung nur 3,3 V, nie 5 V. Das Modul sitzt im Sockel hinten links (Klima-Deckel), J8 und das Modul verbindet eine vieradrige Litze (ca. 10 cm).

## Mikrofon (J6)

Rundes INMP441-Modul (Ø 14 mm), 2 Reihen zu 3 Pins im 2,54-Raster, Reihenabstand 7,62 mm. Auf der Beschriftungsseite: oben SCK, WS, L/R, unten SD, VDD, GND. Auf der Platine ist das Modul um 180° gedreht eingesetzt, von oben gesehen:

| Reihe | links | Mitte | rechts |
|---|---|---|---|
| vorne (y 26,5) | GND (eckig) | VDD = 3V3 | SD → GPIO21 |
| hinten (y 18,88) | L/R → GND | WS → GPIO20 | SCK → GPIO19 |

Beim Einlöten auf die Beschriftung achten: GND am eckigen Pad, Beschriftung nach oben lesbar.

## Vor der Bestellung geprüft (06.12.2026)

- Fertigungsdaten neu erzeugt: Gerber und Bohrdateien sind identisch mit denen im Repo, alle Abstands- und Verbindungsprüfungen ohne Probleme.
- Gegen die Konstruktion (Sockel v9, Boden v5) abgeglichen: Außenmaß 64 × 52 mm und die vier Löcher sitzen mittig auf den Domen, das Mikrofon liegt genau unter dem Kragen (1 mm Luft für den Moosgummi-Ring). Unter der Sockeldecke (z 25,5) ist F1 stehend mit 2,0 mm Luft die engste Stelle, D2 hat 5 mm, der liegende Elko 8,8 mm. J7 hat freien Weg in den Display-Turm, J4 reicht bis zum ARGB-Schlitz.
- Raster der Keramik-Kondensatoren gemessen (ca. 5,1 mm, wie die Sicherung F1). C2 passte schon, C3 war für 2,54 mm gezeichnet und steht jetzt senkrecht mit 5,08 mm, 0,5 mm weiter von R5 weg (oberes Loch auf der IO0-Bahn, unteres Loch an GND).
- Der Rand des Mikrofonmoduls kommt J7 Pin 10 auf ca. 0,2 mm nahe. Mit einer 90°-Stiftleiste können sich beide berühren, mit direkt eingelöteter Litze ist es frei.

## Alte Platine nachrüsten (erste Bestellung, ohne C4 und J8)

1. **C4:** Elko 1000 µF (8,2 × 16,7 mm) am ESP anlöten: Plus an J7 Pin 1 (VESP, Kathode von D1), Minus an J7 Pin 2 (GND). Die Beine gehen in dieselben Löcher wie die Litzen oder Stifte von J7. Der Elko liegt dann frei im Sockel, Körper mit Schrumpfschlauch oder Klebeband isolieren und gegen Verrutschen sichern.
2. **SHT31:** Vier Litzen direkt zum Modul: VIN an J7 Pin 3 (3V3), GND an J7 Pin 2, SDA am ESP J3 Pin 16, SCL am ESP J3 Pin 9. Die beiden Datenleitungen gehen am ESP an die freien Löcher der Pins 16 und 9 (J3).
3. Wenn die Platine ohne C4 stabil läuft (keine Meldung „Unterspannung“), ist C4 nicht nötig.

## Änderungen Stand 20.12.2026 gegenüber der ersten Bestellung

- C4 1000 µF hinter D1 ergänzt. Dafür ist D1 um 1 mm nach rechts gerückt (x −15) und die LED-Pads sind von links oben (y 12) nach rechts neben C1 (x −18,5…−13,4 / y 2) gewandert, die +5V-Bahn und die DIN-Bahn sind angepasst.
- J8/J9 für den Klimasensor ergänzt.
- Bestückungsplan, Ätzvorlage und Gerber sind neu erzeugt. Abstandsprüfung im Skript: keine Probleme.
- Sockel: Die Platine ist weiterhin 64 × 52 mm mit denselben vier Löchern. Neu hoch ist nur C4 (liegend 8,2 mm, wie C1). Die Sockeldecke bei z 25,5 lässt über der Platine (z 8,5) 17 mm Platz, F1 bleibt die engste Stelle.

## Störkonturen (J7, Mikrofon, C4)

- **J7 und Mikrofon:** J7 Pin 10 und der Rand des Mikrofonmoduls liegen ca. 0,2 mm auseinander. J7 deshalb mit Litze einlöten oder als 90°-Stiftleiste nach vorne, nicht gerade mit Dupont-Stecker.
- **J7 und C4:** C4.+ liegt 7 mm links von J7 Pin 1, der Elko bleibt ca. 4,6 mm von J7 Pin 1 entfernt, Kabel zum ESP laufen nach vorne (+y) und nicht über C4.
- **C4 und Schraube (−29/21):** Schraubenkopf bis ca. Ø 4,5 mm, damit bleiben ca. 0,6 mm bis zum Elko. Wird es zu eng, M2,5-Linsenkopf statt Zylinderkopf nehmen.
- **J8:** Ein gerader Dupont-Stecker hat nur ca. 0,5 mm Luft zum Sockel, der Kabelbogen passt dann nicht. Die vier Litzen deshalb direkt in J8 einlöten (keine Stiftleiste). Die Platine muss dafür nicht geändert werden.
- **J7:** Mit 90°-Stiftleiste (Stifte nach vorne) bleibt 1,27 mm zum Mikrofonmodul und 5,5 mm zum Sockel (Dupont-Stecker 14 mm lang).

## Offen

- Firmware am echten Aufbau testen: Schwellen des FSR (`HP_ON_MV`/`HP_OFF_MV` in `config.h`) und Empfindlichkeit des Mikrofons, sobald die Platine bestückt ist.
