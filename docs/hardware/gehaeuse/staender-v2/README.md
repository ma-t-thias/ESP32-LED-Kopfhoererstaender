# Ständer v2: Aufbau- und Zusammenbauanleitung

Stand Sockel v30 / Boden v16 / Fuß v3 / Leuchtring v8 / Gesamtansicht v93 (25.12.2026). Eigene Neukonstruktion (CC BY-NC-SA 4.0, © 2026 Matthias Steis), ohne Teile aus dem Thingiverse-Original.

> **Hinweis:** Der Ständer ist noch nicht komplett probegedruckt. Maße wie die der USB-C-Platine (20 × 14 × 1,6 mm) sind teils Annahmen und müssen beim ersten Aufbau nachgemessen werden. Aktuelle Druckdateien: [`stl/`](stl/README.md).

Maße und gerenderte Ansichten gelten für v93. Nach einer CAD-Änderung lassen sie sich mit `gen_bilder.py` (Blender, aus `tools/blender/stl/`) und `gen_blueprint.py` neu erzeugen. Nur `turm_inlay_unten.png` und `klima_kammer.png` sind einzeln gerendert, `schnitt_kabelkanal.png` entsteht aus den STLs mit `gen_kanal_svg.py` (Schnitt als SVG, dann als PNG gerendert).

Weitere Unterlagen:

- **[Maßzeichnung (Blueprint)](blueprint.html)**: Ansichten von vorne, seitlich, oben und unten mit Maßen. Im Browser öffnen.
- [Schaltplan und Bauteile](../../schaltung.html), [Platine v2](../../platine-v2/)

## 1. Überblick

![Explosionszeichnung des ganzen Ständers](bilder/explosion_gesamt.png)

| Nr | Teil | Datei bzw. Herkunft |
|---|---|---|
| 1 | Druckplatte FSR v2 | `Druckplatte_FSR_v2.stl` |
| 2 | Kopfhörer-Auflage v16 | `Auflage_v16.stl` |
| 3 | Seiten-Inlay links (Rauten) | `Inlay_Seite_B_links.stl` |
| 4 | Seiten-Inlay rechts (Rauten) | `Inlay_Seite_B_rechts.stl` |
| 5 | Säulen-Streifen vorne | `Inlay_Saeule_v3.stl` |
| 6 | Säule B (Rauten) v31 | `Saeule_v31_B_Rauten.stl` (Variante A: `Saeule_v31_A_Glatt.stl`) |
| 7 | Deckel Display-Gehäuse (hochkant) | `ESP32_Lid_hochkant_v2.stl` (ohne Mikro-Rahmen) |
| 8 | Display ESP32-C6-Touch-LCD-1.9 (Display mit ESP) | Kaufteil Waveshare |
| 9 | ESP32-C6-Board | steckt im Displaymodul (Nr. 8) |
| 10 | Inlay Lichtschlitz hinter dem Display-Turm | `Inlay_Turm_hinten_v3.stl` |
| 11 | Sockel-Schale v30 | `Sockel_oval_v30.stl` |
| 12 / 13 | Augen-Inlay links / rechts | `Inlay_Augen_links_v6.stl`, `Inlay_Augen_rechts_v6.stl` |
| 14 | Leuchtring 10 mm mit Lichtfalz-Lippe | `Inlay_Leuchtring_v8.stl` |
| 15 | USB-C-Platine 20 × 14 | Kaufteil |
| 16 | Platine v2 (64 × 52) | [`platine-v2/`](../../platine-v2/), mit INMP441 und ARGB-Stecker |
| 17 | Bodenplatte | `Boden_v16.stl` |
| 18 | TPU-Fuß Ø20 (4×), mit Schraube M3 × 12 (siehe Abschnitt 2) | `TPU_Fuss_v3_4x.stl` |
| 19 | Blende für die ARGB-Öffnung (optional) | `ARGB_Blende_v1.stl` |
| 20 | Deckel der Kammer für den Klimasensor SHT31 (immer einsetzen, Sensor optional, [Abschnitt 5](#5-optional-raumklima-sensor-sht31)) | `Klima_Deckel_v8.stl` |

Der Sockel allein, auseinandergezogen:

![Explosion Sockel](bilder/explosion_sockel.png)

## 2. Was du außer den Druckteilen brauchst

| Menge | Teil | Wofür |
|---|---|---|
| 4 | Schraube M3 × 10 + 4 Einschmelzmuttern M3 | Boden an Schale |
| 4 | Schraube M2,5 × 6, selbstschneidend | Platine v2 an die Dome im Boden |
| 2 | Schraube M3 × 8 + 2 Einschmelzmuttern M3 | Säule an Sockeldeck (von innen) |
| 2 | Schraube M3 × 12 | Zapfen der Auflage in der Säule (von hinten) |
| 4 | Schraube M3 × 12, Senkkopf, selbstschneidend | TPU-Füße von unten in die Dome im Boden |
| 1 | FSR402-LT, Ø 18,25 mm | Kopfhörer-Sensor in der Auflage |
| 1 | INMP441 (Stiftleiste nach unten) | Mikrofon auf der Platine v2 |
| 1 | Moosgummi-Ring Ø 10/7 × 1,5 | Schalldichtung am Mikrofon |
| 1 | WS2812B-Streifen 144 LED/m, 12 mm breit, 1 m | wird geteilt: Stück 1 auf die LED-Rippe (LEDs nach außen, Raster 6,94 mm), Stück 2 in die Säule |
| 1 | JST-SM-Steckerpaar, 3-polig (Stecker + Buchse) | Verbindung Ring ↔ Säule unter dem Sockeldeck (Maße 9,5 × 4,5 × 6 mm je Hälfte angenommen) |
| 1 | Silikon-Litze ca. AWG 24 bis 26, rot / grün / schwarz, dazu Schrumpfschlauch | 3 Litzen je Steckerseite (5 V, Daten, GND) |
| 1 | ARGB-Verlängerungskabel 5 V, 3-polig | Buchse im Halter an der Rückwand, zum ARGB-Header des Mainboards (optional) |
| 1 | 10er-Dupont-Kabel | Platine zu ESP |
| 1 | FSR-Verlängerung, ca. 30 cm | FSR zu J5 auf der Platine |
| 1 | SHT31-D-Modul (I²C, 3,3 V) + 4 Litzen, ca. 25 cm | Temperatur und Luftfeuchte, **optional**, siehe [Abschnitt 5](#5-optional-raumklima-sensor-sht31) |

Teile bestellst du selbst. Preise und Bezugsquellen stehen bewusst nicht hier.

## 3. Druckeinstellungen

- Tragende Teile (Schale, Säule, Boden, Auflage, Druckplatte): PLA, 0,2 mm, 3 Wände, 20 % Füllung.
- Inlays (Diffusoren): Fluor-PLA, 100 % konzentrisch gefüllt. Nie für tragende Teile.
- TPU-Füße: TPU, 100 % Füllung, flach mit der Unterseite aufs Bett.
- Lage und Stützen pro Teil: [`stl/README.md`](stl/README.md). Die Auflage liegt auf dem Rücken, Stützen im Kabelkanal beim ersten Druck prüfen (nicht probegedruckt). Die Druckplatte wird **stehend** gedruckt (auf dem Rand, Nasen 45° schräg, 5 mm Haftrand, Wandmodus Arachne). Flach liegend geht die Stützstruktur schlecht ab, und der Slicer lässt die 0,4 mm dünnen Bajonett-Nasen weg.

## 4. Zusammenbau (Vorbereitung plus 8 Schritte)

Die Reihenfolge ist wichtig: **Die Säule wird verschraubt, solange der Boden noch offen ist**, weil die Schrauben von innen kommen. Das Montage-Video aus `tools/blender/video_montage.py` zeigt eine vereinfachte Reihenfolge, zum Bauen gilt diese Anleitung.

### Schritt 0: Einschmelzmuttern setzen
Je 4 Muttern M3 in den Sockel für den Boden und 2 Muttern für den Säulenfuß mit dem Lötkolben einschmelzen. Die Säule hat dafür am Fuß zwei massive Einsätze (Löcher Ø 4,2 bei x ±12), die von der Rück- bis zur Vorderwand durchgehen; nur in der Mitte (x ±7,5) bleibt der Kanal frei. Gerade ansetzen, nicht kippen.

### Schritt 1: Boden, Platine und USB-C
![Schritt 1](bilder/schritt_1_boden_platine.png)

Platine v2 mit 4 × M2,5 × 6 auf die vier Dome im Boden schrauben. Das Mikrofon INMP441 kommt auf die Platine (Schallloch nach oben), der Moosgummi-Ring wird auf das Mikrofon gelegt. Der Kragen der Schale greift in Schritt 6 in den Ring. Der LED-Streifen klebt mit seinem eigenen Klebeband außen auf der LED-Rippe, LEDs nach außen. Er steht unten auf dem Kanalboden (z 0,7), die Klebefläche ist 12,3 mm hoch, die LED-Mitte liegt damit bei z 6,7 und genau auf der Mitte des Leuchtrings. Die Rippe läuft seit Boden v10 auch vorne unter dem Display-Turm durch (dort sitzt sie in einer Tasche der Schale). Nur hinten an der USB-Buchse (|x| < 14 mm) hat sie eine Lücke: Dort läuft der Streifen frei hinter der USB-Führung vorbei und muss nicht getrennt werden.

Die USB-C-Platine zuletzt einsetzen, aber **bevor die Schale auf den Boden kommt**: von hinten (außen) mit der Buchse nach außen in die zwei Führungen am Boden schieben, bis sie vorne anschlägt. Die Kabel gehen nach vorne zwischen den Führungen durch. Nach hinten sperrt sie später die Wand der Schale. Geschraubt oder geklebt wird nichts, die Löcher der Platine werden nicht gebraucht.

### Schritt 2: ESP/Display
![Schritt 2](bilder/schritt_2_esp.png)

Display mit ESP von oben in den Turm schieben, den Deckel `ESP32_Lid_hochkant_v2` einrasten.

### Schritt 3: Sockel-Inlays
![Schritt 3](bilder/schritt_5_inlays.png)

Augen-Inlays von innen einsetzen. Das Turm-Inlay kommt ebenfalls von innen (unten): zuerst an der Säulenseite in den Haken unter dem Deck einhängen, dann an der Turmseite hochdrücken, bis beide Federzungen klicken. Zum Lösen die zwei Federzungen von innen zur Mitte drücken und das Inlay nach unten schwenken. Den Leuchtring legst du mit der Lippe nach oben auf die Ringauflage im Boden, innen hält ihn der 1,3 mm hohe Anschlag. Am Boden sitzen links und rechts je eine **Passnase** (2 × 0,8 mm, rechts 6 mm, links 10 mm lang) auf dem Auflageband, im Leuchtring sind die passenden Nuten von unten. Der Ring lässt sich dadurch nur in einer Lage auflegen (um 180° gedreht passt er nicht): Nasen und Nuten zur Deckung bringen, dann liegt er richtig. Beim Aufsetzen der Schale (Schritt 6) greift der Falz unten an der Schalenwand über die Lippe, beide sind 0,5 mm gefast und führen sich so selbst. Die Inlays klemmen und werden nicht geklebt.

![Passnase im Schnitt](bilder/passnase_schnitt.png)

*Schnitt bei y = 12 am rechten Ovalende (SolidCraft-Ansicht, Leuchtring hellgrau, Boden braun): Passnase mit 0,4-mm-Fase greift in die Nut unter dem Ringboden.*

Im Bild oben schwebt das Turm-Inlay nur zur besseren Sicht über dem Turm. Eingebaut wird es von unten, so sieht es von innen aus (Haken an der Säulenseite, Federzungen links und rechts an der Turmseite):

![Turm-Inlay von unten](bilder/turm_inlay_unten.png)

### Schritt 4: Säule
![Schritt 4](bilder/schritt_4_saeule.png)

Front-Streifen von unten in die Nut schieben (8 Klemmnoppen). Seiten-Inlays von innen einsetzen. Säule mit 2 × M3 × 8 **von innen** durch das Sockeldeck am Säulenfuß verschrauben. Erst danach den Klima-Deckel hinten links von unten einklipsen, auch ohne Sensor ([Abschnitt 5](#5-optional-raumklima-sensor-sht31)). Vorher wäre er dem Schraubendreher im Weg.

**LED-Streifen teilen und verbinden:** Auf der Rippe im Sockel steht der Streifen hochkant (LEDs nach außen), in der Säule liegt er quer mit den LEDs nach vorne zum Frontfenster. Ein durchgehender Streifen lässt sich nicht um diese Drehung biegen, deshalb wird er in zwei Stücke geteilt.
1. **Schneiden** nur auf der Schnittmarke zwischen zwei LEDs (drei Kupferpads 5 V, DATA, GND), nie durch eine LED.
2. **Stück 1 (Ring):** 69 LEDs auf die Rippe kleben, Eingang an der Platine. Am Ende (Rippenende hinten) drei Litzen an 5 V, DATA und GND löten und an die Buchse des JST-SM-Paares anschließen.
3. **Stück 2 (Säule):** auf die Mittelwand der Lichtkammer kleben. Wie viele LEDs hier sitzen, zählst du am gedruckten Teil ab: Das CAD zeigt 26, Firmware und Blender-Szene rechnen vorläufig mit 24. Drei Litzen vom unteren Streifenende durch den Schlitz im Sockeldeck (14,6 × 7,8 mm) nach unten führen und an den Stecker des JST-SM-Paares anschließen.
4. **Datenrichtung:** DATA läuft in Pfeilrichtung des Streifens, zuerst durch den Ring (Ausgang am Rippenende), dann über den Stecker in den Eingang des Säulenstücks und nach oben.
5. **Stecker:** Das verbundene Paar liegt unter dem Deck (z ca. 14,5 bis 26,5). Seine Gehäuse (9,5 × 4,5 mm) passen durch den Schlitz mit etwa 1 mm Luft zur Kante. Zum Abnehmen der Säule ziehst du den Stecker durch den Schlitz und trennst ihn. Litzen mit Heißkleber oder Klebeband entlasten und die Lötstellen mit Schrumpfschlauch isolieren.

Die Stecker- und Litzenmaße sind **Annahmen** aus dem CAD (Stand v58, Vorschaukörper) und noch nicht am Aufbau erprobt.

### Schritt 5: Verkabeln
10er-Dupont durch den Turm-Durchgang (32 × 10 mm) zum ESP. Für den PC-Sync klipst du die Buchse eines ARGB-Verlängerungskabels von unten in den Halter hinten rechts, bevor der Boden kommt. Die Buchsenmaße 10,2 × 5 × 14 mm sind angenommen, bitte vorher nachmessen. Innen geht das Kabel zu J4 auf der Platine v2. J4 ist eine Stiftleiste, belegt sind nur Daten und GND, 5 V bleibt frei. Ohne PC-Sync verschließt die `ARGB_Blende_v1` die Öffnung von außen. Die FSR-Verlängerung (ca. 30 cm) wird jetzt an J5 auf der Platine gesteckt und durch die Säule nach oben geführt. Fädle sie **von unten nach oben** durch den Schlitz im Deck (10 × 5,6 mm) und die Kabelkammer, mit dem freien Ende voraus. Der Tunnel in der Säule oben ist nur 8 × 2,5 mm hoch und der Kanal in der Auflage 3 mm breit, eine Dupont-Buchse passt dort nicht durch. Setze die Buchse für den FSR deshalb erst oben auf (Litzen crimpen oder Buchse aufstecken und mit Schrumpfschlauch sichern). Danach ist J5 nicht mehr erreichbar, also vorher testen. Verdrahtung: [Schaltplan](../../schaltung.html).

### Schritt 6: Schale auf den Boden
![Schritt 6](bilder/schritt_3_sockel_boden.png)

Prüfen, dass die USB-C-Platine am Anschlag sitzt. Dann die Schale gerade von oben auf den Boden setzen und mit 4 × M3 × 10 verschrauben. Kabel dabei nicht einklemmen, der Mikrofon-Kragen muss in den Moosgummi-Ring greifen.

### Schritt 7: Auflage und FSR
![Schritt 7](bilder/schritt_6_auflage_fsr.png)

Zapfen der Auflage in die Säule stecken und mit 2 × M3 × 12 von hinten sichern (die Löcher sitzen bei x ±15,5, damit die Schrauben nicht durch den Kabelkanal gehen). FSR in die Tasche (Ø 19,4 × 5,25 mm) legen, das schon hochgeführte Kabel durch den Kabelweg der Säule und den Schacht der Auflage führen. Der Weg ist bewusst breit und rund, damit die Folie mit den Kontakten und die Dupont-Buchse nicht an einer Kante hängen:

![Schnitt durch den Kabelkanal](bilder/schnitt_kabelkanal.png)

- **In der Säule:** 24 mm breit (x ±12; die Stütz-Blocker im Slicer sind mit ±12,2 etwas größer). Die Kanalbreite senkrecht zur Wand ist überall 5,57 mm (`Kanal_Breite_Schraege`): unten läuft die vordere Wand als Bogen R 6,97 konzentrisch um die Lippe R 1,4, oben als Rampe mit 39,7° parallel zur hinteren Schräge. Der Kopf der Rampe (y 18,3) ist mit R 2 verrundet. Nur direkt an der Halterkante weitet sich der Kanal auf etwa 8 mm.
- **In der Auflage:** Der Schacht ist 24 mm breit und 4,0 mm tief (y 19,5 bis 23,5), Tunnel und Ausgang 12 mm breit (Grenze ist die FSR-Tasche). Der Zapfen ist unten mit 39,7° abgeschrägt (Einführhilfe für die Leitung).
- **Beim Drucken:** Die Säule wird stehend gedruckt, im Kabelweg und in der Tasche der Auflage sitzen Stütz-Blocker, damit dort keine Stützen die Leitung behindern (Slicer-Projekt auf Matthias' PC).

Druckplatte **quer** einsetzen (die Nasen in die Einführschlitze), dann mit einer Münze oder einem Schraubendreher im Schlitz oben etwa 90° im Uhrzeigersinn drehen, bis sie klickt. Danach liegt die Wölbung der Platte genau auf der Kontur der Auflage.

### Schritt 8: Füße
![Schritt 8](bilder/schritt_7_fuesse.png)

Vier TPU-Füße (Ø20) in die flachen Taschen unter dem Boden legen und je mit einer Schraube M3 × 12 (Senkkopf, selbstschneidend) in den Dom schrauben. Die Schraube schneidet sich ins Kernloch Ø2,6, nicht überdrehen: der Senkkopf soll bündig im Fuß sitzen. Der TPU-Fuß gibt etwas nach, deshalb mit Gefühl anziehen.

**Was klemmt oder clipst:** Display-Deckel, Klima-Deckel, Turm-Inlay, Front-Inlay, Druckplatte (Bajonett mit Rast). Die TPU-Füße sind verschraubt. Die USB-C-Platine ist geschoben und wird von der Schale gesperrt.

## 5. Optional: Raumklima-Sensor SHT31

Der Ständer funktioniert ohne diesen Sensor genau wie bisher. Mit ihm zeigt die Weboberfläche Temperatur und Luftfeuchte (Einstellungen → Raumklima), das Display zeigt beides klein auf der Startseite. Beide zeigen auch den Verlauf der letzten Stunde und der letzten 24 Stunden. Über Matter stehen die aktuellen Werte auch in Apple Home & Co. (nach dem Einstecken den Ständer einmal neu starten).

![Kammer für den Klimasensor](bilder/klima_kammer.png)

Der Sensor sitzt **im Sockel** hinten links, in einer eigenen Kammer mit fünf ovalen Luftschlitzen nach außen. Wände und Deckel trennen ihn von der Luft im Sockel. Ein Netzteil gibt es dort nicht, aber LED-Streifen und ESP werden im Betrieb warm. Deshalb kann er etwas zu viel anzeigen und wird am Ende abgeglichen.

**Den Deckel auch ohne Sensor einsetzen**, sonst leuchtet LED-Licht durch die Schlitze.

1. **Modul vergleichen.** Die Schienen im Deckel passen zu einer Platine von 10,4 × 12,6 mm, 1,6 mm dick, mit Bauteilen 3,3 mm hoch (nachgemessen). Bauteile am Längsrand stoßen sonst an die Schienen: Was 1,7 mm hoch ist, braucht dort etwa 1 mm Abstand zur langen Kante. Für andere Module `Klima_Modul_B`, `Klima_Modul_L` und `Klima_Modul_T` ändern und den Deckel neu exportieren. Das geht bis etwa 11,8 × 12,8 mm, größere Module brauchen auch einen geänderten Sockel.
2. **Stützen aus der Kammer entfernen**, auch aus den Schlitzen und den zwei Rastfenstern an den Seitenwänden.
3. **Stiftleiste 1×4 von unten einlöten** an VIN, GND, SCL, SDA: Kunststoff unter der Platine, lange Stifte nach unten, oben nur die kurzen Lötenden. Die Anschlüsse liegen an der kurzen Kante (10,4 mm) hinten; die Stifte laufen beim Einschieben in der nach hinten offenen Aussparung im Deckel. Liegen sie an der langen Kante oder auf der Chipseite, vor dem Druck den Deckel anpassen. Vier Litzen (ca. 25 cm) an die Stifte löten und mit Schrumpfschlauch isolieren. Ein gerades Dupont-Gehäuse (14 mm) passt nicht: Zum Boden fehlen 1,5 mm.
4. **Modul von hinten in die zwei Schienen des Deckels schieben**, bis es vorne anstößt. Sensorchip nach oben und zu den Luftschlitzen. Die Stiftleiste liegt dann in der Aussparung; die Litzen laufen unter dem Deckel ins Sockelinnere.
5. **Deckel von unten aufstecken**, wenn die Säule verschraubt und der Boden noch offen ist, bis beide Federzungen klicken. Die Kammerwand hält das Modul dann auch hinten. Zum Lösen mit dem Fingernagel oder einem kleinen Schraubendreher an den Griffnasen nach außen ziehen. Die Zungen sind dünn, deshalb nur leicht biegen.
6. **Am ESP anschließen, nur stromlos:**

| Modul | ESP |
|---|---|
| VIN | **3V3**, J4 Pin 5. Mit Platine v2 steckt dort schon das J7-Kabel: VIN an dessen 3V3-Ader (J7 Pin 3) mit anlöten |
| GND | GND, J3 Pin 8 (frei, direkt neben SCL) |
| SCL | GPIO8, J3 Pin 9 |
| SDA | GPIO18, J3 Pin 16 |

**VIN niemals an 5 V:** Viele Module ziehen SDA und SCL auf VIN hoch, 5 V würden den ESP beschädigen. Die Reihenfolge der Anschlüsse ist je nach Modul verschieden, es gilt nur der Aufdruck auf der Platine. Auf dem Bild in der Amazon-Anzeige (RUIZHI SHT31-D) sind die farbigen Schilder für VCC und SDA vertauscht, der Aufdruck stimmt. Die zwei Löcher AL und AD bleiben frei. SDA und SCL teilt sich der Sensor mit Touch und Lagesensor. Reagiert der Touch nach dem Einbau nicht mehr, zuerst diese beiden Litzen prüfen.

**Abgleichen:** Den Ständer etwa eine Stunde mit normaler Helligkeit laufen lassen, dann in der Weboberfläche (Einstellungen → Raumklima) mit einem Thermometer abgleichen. Bei deutlich anderer LED-Helligkeit kann der Wert wieder etwas abweichen.

## 6. Schnittbilder

**Mikrofon-Kragen:** 1 mm Luft zwischen Mikrofon und Deck, Kragen Ø 10/7 mm bis z = 13,2 mm, vier Schalllöcher Ø 2,0 mm auf einem Lochkreis mit R = 2,4 mm durch das Deck (z = 25,5 bis 28 mm).

![Schnitt Mikrofon](bilder/schnitt_mikro_kragen.png)

**Bajonett der Druckplatte:** Nut Ø 21 × 0,8 mm, zwei Einführschlitze 3,4 × 1,4 mm, zwei Endanschläge (90°), zwei Rastnoppen mit 0,15 mm Überstand. Die Nasen sitzen 90° versetzt zur Wölbung der Platte, deshalb wird sie quer eingesetzt und beim Drehen richtig ausgerichtet. Der Dreh-Schlitz oben misst 12 × 2 × 1 mm. Fühlt sich der Klick zu lasch oder zu hart an, ändert man `Rast_Ueberstand` (0,1 bis 0,25 mm) in der Konstruktion.

Diese Maße gelten für Auflage v16 mit Druckplatte v2. Zur Passprobe gibt es Auflage v23 mit Druckplatte v3 (größere Nasen, mehr Spiel), nur zusammen verwenden: [Maße und Drucklage](stl/README.md#auflage-v23--druckplatte-v3-27122026-zur-passprobe).

![Schnitt Bajonett](bilder/schnitt_bajonett_auflage.png)

## 7. Wichtige Maße

Alle Maße in mm. Das vollständige Maßblatt mit Ansichten ist die [Maßzeichnung](blueprint.html).

| Maß | Wert |
|---|---|
| Baugruppe (B × T × H) | 184 × 156 × 283 |
| Sockel v30 | 180 × 152, z 3 bis 69,9 (Display-Turm 3 mm höher als v9, mit Deckel bis 71,8), Deck bei z = 28 |
| Leuchtring v8 | 10 hoch (z 1,7 bis 11,7), Lichtkanal innen 6,5, Wände oben/unten 1,75. Lippe oben innen 1,0 × 1,2 (bis z 12,9), Falz in der Schale 1,2 × 1,4, Spiel 0,2, Fasen 0,5. Ringnut bis z 12,0. Passnuten unten links/rechts (Mitte x ±89,3, y 12; 2,4 × 6,4 bzw. 10,4 lang, 1,0 tief, 0,2 Spiel), unter dem Ringboden bleiben 0,75 |
| Passnasen im Boden | 2 × 0,8 hoch auf der Ringauflage (z 1,7), Mitte x ±89,3 und y 12; rechts 6 mm, links 10 mm lang, 0,4-Fase oben. Parameter `Pass_*` |
| LED-Rippe im Boden | Klebefläche z 0,7 bis 13,0 (12,3 hoch), Kanalboden 0,7 dick, Ringauflage z 1,7, Anschlag 1,3 hoch mit 0,4-Fase; vorne unter dem Display durchgehend, Tasche in der Schale 46 mm breit bis z 13,3 |
| Augen-Fenster | 3 Schlitze je Seite, 45° (nach außen ansteigend), 3,6 breit, von innen nach außen 6 / 8 / 9,8 hoch |
| Schlitze im Deck | LED-Streifen 14,6 × 7,8, FSR-Kabel 10 × 5,6, Ecken R 1,5 |
| ARGB-Öffnung | 10,6 × 5,4 außen, Lippe 0,6, Tasche 10,6 × 5,4 × 14 (bei x 25), Mitte z 17,85 auf der USB-Linie, Tasche z 15,15 bis 20,55 |
| Klima-Kammer | innen 18,6 breit, Mitte x −27,5, z 15,4 bis 25,5; 5 ovale Schlitze 2 × 7, Enden rund (z 15,6 bis 22,6); Deckel 25,3 × 20,2 × 10,6 (mit Griffnasen), Unterkante z 14,2 |
| Umfassung der Säule | außen R 3 zum Deck, umlaufend, Ecken R 2; innen vorne R 1,7 |
| Nische vor dem Display | 36 breit, bündig mit dem Display-Turm, Ecken R 1,2 |
| Boden | 183 × 155 × 17,6 (LED-Rippe bis 13,0, USB-Führung bis 17,6) |
| Säule B | 46 × 82,6 × 205 (z 28 bis 233). Kabelweg 24 breit, Kanalbreite 5,57 (Bogen R 6,97 / Rampe 39,7°), Schraublöcher x ±15,5 |
| Auflage v16 | 50 × 63 × 66 (z 213 bis 279), Radien 2, Schacht 24 × 4,0, Tunnel 12 breit, Zapfen unten 39,7° abgeschrägt |
| Platine v2 | 64 × 52 × 1,6, Dome M2,5 (Kernloch 2,2) |
| Display-Glas | x ±14,4, y 61,4 bis 82,1 |
| USB-C | x ±4,5, y −61,15 bis −53,75 (hinten); Platine z 14,0 bis 15,6, Durchbruch z 14,25 bis 21,45 |

Koordinaten: z nach oben, vorne (Displayseite) = +Y, USB-C hinten.

## 8. Offene Punkte

- Es gibt auch Variante A (glatt, `Saeule_v31_A_Glatt.stl` mit `Inlay_Seite_A_*`). Diese Anleitung beschreibt Variante B (Rauten).
- Probedruck von Sockel v30, Leuchtring v8, Boden v16 (Passnasen), Augen v6, Turm-Inlay v3, Deckel v2, Säule v31, ARGB-Blende, Auflage v16 und Druckplatte v2 steht noch aus.
- Klima-Sensor: Federzungen und Einfluss der Eigenwärme sind noch nicht erprobt.
- Echte Maße der ARGB-Buchse nachmessen, dann die Parameter `Buchse_*` anpassen.
- Das Einfädeln des FSR-Kabels von unten und das Trennen des LED-Streifens am Rippenende sind aus den CAD-Maßen abgeleitet und beim ersten Aufbau zu prüfen.
- LED-Anzahl im Säulenstück am gedruckten Teil abzählen (CAD 26, Firmware und Blender 24), dann Firmware, Blender (`COLUMN_COUNT`) und CAD angleichen. Maße und Lage des JST-SM-Paares nachmessen.
- Der Abstand zwischen Leuchtring-Oberkante und den Augenfenstern beträgt mit dem 10-mm-Ring etwa 3 mm statt 1,7 mm. Nach dem Probedruck entscheiden, ob die Augen tiefer sitzen sollen.
- Höhe des eingelöteten INMP441 messen, danach ggf. Mikro-Kragen anpassen.
- Der Deckel enthält in der alten `entwurf-1/DRUCKLISTE.txt` noch den Vermerk „ICS-43434-Halter“. Das ist überholt: Das Mikrofon ist der INMP441 auf der Platine v2.
