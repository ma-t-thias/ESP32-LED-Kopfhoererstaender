# Ständer v2 – Druckdateien (Stand Sockel v30 / Boden v16 / Fuß v3 / Leuchtring v8 / Gesamtansicht v93, 25.12.2026)

Hier liegen die aktuellen Druck-STLs des Ständers v2. Sie stammen aus den Baugruppen `Staender_v93_Gesamt_A` und `Staender_v93_Gesamt_B` (Ausnahme: Auflage v23 und Druckplatte v3 zur Passprobe, siehe unten). Die SolidCraft-Quellen (`.sc`) und die ausführliche `DRUCKLISTE.txt` liegen auf Matthias' PC unter `ESP32-Umbau\Passprobe\Sensoren\`.

> **Nicht probegedruckt:** Sockel v30, Leuchtring v8, Boden v16, Fuß v3, Augen v6, Turm-Inlay v3, Deckel v2, Säule v31, Auflage v16, Auflage v23, Druckplatte v3 und die ARGB-Blende sind noch ungedruckt.

**Druckeinstellungen:** PLA 0,2 mm Schicht, 3 Wände, 20 % Füllung · Fluor-PLA 100 % konzentrisch, 0,4-mm-Düse · TPU (Shore 95A) 100 %

**Stützen:** seitlicher Abstand (XY) 0,35 mm, Abstand oben 0,2 mm, 3 Trennschichten. Bei einem Probedruck stand der XY-Abstand auf 3,35 mm, dann bleiben dünne Teile und Kanten fast ohne Stütze. Außenwand des Sockels mit 120 mm/s und Wandmodus Arachne drucken.

## Gemeinsame Teile (Variante A und B)

| Datei | Teil | Material | Stück | Hinweis |
|---|---|---|---|---|
| `Sockel_oval_v30.stl` | Sockel-Schale | PLA schwarz | 1 | aufrecht, so wie die STL liegt, **mit Stützen** (normal, nur ab Druckbett). Nicht auf die Oberseite drehen: der schräge Display-Turm läge zuerst auf. Die Stützen sitzen unter dem Deck und der Wand, die sichtbare Oberseite bleibt sauber. Änderungen ab v9 siehe unten |
| `Boden_v16.stl` | Bodenplatte | PLA schwarz | 1 | flach, ohne Stützen; USB-C-Führung hinten. Nur zusammen mit Sockel ab v24; 4 Dome für Platine v2 (M2,5 selbstschneidend). LED-Rippe 13 mm hoch (Klebefläche 12,3 mm), Kanalboden unter dem LED-Streifen nur 0,7 mm (3–4 Schichten), Ringauflage bei z 1,7, Anschlag 1,3 mm mit 0,4-mm-Fase. LED-Rippe vorne durchgehend |
| `Auflage_v16.stl` | Kopfhörer-Auflage | PLA schwarz | 1 | auf der Rückseite liegend. Bajonett mit Endanschlag und Rastung, Außenkanten R 2, Sattel innen R 2. Kabelkanal 24 mm breit (Schacht 4,0 mm tief, Tunnel 12 mm), Zapfen unten mit 39,7° abgeschrägt, Schraublöcher x ±15,5. Der Kanal ist ab v8 neu gestaltet (siehe unten); beim ersten Druck Stützen im Kanal prüfen |
| `Druckplatte_FSR_v2.stl` | Druckplatte für den FSR | PLA schwarz | 1 | **stehend** drucken (auf dem Rand, Nasen 45° schräg, 5 mm Haftrand, Wandmodus Arachne), sonst geht die Stützstruktur schlecht ab und die 0,4 mm dünnen Nasen fehlen. Dreh-Schlitz 12 × 2 × 1 mm oben. Quer einsetzen (Nasen in die Schlitze vorn/hinten), mit Münze im Uhrzeigersinn bis zum Klick drehen, dann passt die Wölbung zur Auflage |
| `ESP32_Lid_hochkant_v2.stl` | Deckel Display-Gehäuse | PLA schwarz | 1 | hochkant-Variante **ohne** Mikro-Rahmen, USB-Öffnung 12,5 × 7,5 ganz durch. Die STL liegt in Einbaulage (20° geneigt): im Slicer flach auf die Oberseite legen |
| `ARGB_Blende_v1.stl` | Blende für die ARGB-Öffnung | PLA schwarz | 1 | **optional**, nur wenn keine ARGB-Buchse eingesetzt wird. Auf der Seite liegend drucken (eine Schmalseite aufs Bett), damit die Federzungen in Schichtrichtung federn; ohne Stützen |
| `Klima_Deckel_v8.stl` | Deckel der Sensor-Kammer, trägt das SHT31-Modul | PLA schwarz | 1 | auch ohne Sensor einsetzen (hält LED-Licht von den Schlitzen fern). Platte aufs Bett, Federzungen nach oben, ohne Stützen. Für Module mit 10,4 × 12,6 mm Platine, andere Maße bis etwa 11,8 × 12,8 mm über `Klima_Modul_*` im CAD |
| `Inlay_Saeule_v3.stl` | Säulen-Streifen vorne | Fluor-PLA | 1 | Flansch + 8 Klemmnoppen, von unten in die Nut schieben |
| `Inlay_Turm_hinten_v3.stl` | Lichtschlitz hinter dem Display-Turm | Fluor-PLA | 1 | Flansch aufs Bett, ohne Stützen. Von innen an der Säulenseite einhaken, an der Turmseite hochdrücken, bis es klickt. Nur zu Sockel ab v24 |
| `Inlay_Leuchtring_v8.stl` | Leuchtring 10 mm | Fluor-PLA | 1 | flach, Lippe nach oben, **mit Stützen** unter der oberen Wand (sie ragt 3,3 mm frei nach innen); von der offenen Innenseite her entfernen. C-Profil, Lichtkanal innen 6,5 mm, Wände 1,75 mm, Lichtfalz-Lippe 1,0 × 1,2 mm mit 0,5-mm-Fase. Passt zu Sockel ab v22 und Boden ab v10 |
| `Inlay_Augen_links_v6.stl` | Augen links (3 Fenster + Flansch) | Fluor-PLA | 1 | stehend wie eingebaut, ggf. Baumstützen. Schlitze 45°, nur zu Sockel ab v24 |
| `Inlay_Augen_rechts_v6.stl` | Augen rechts | Fluor-PLA | 1 | wie links |
| `TPU_Fuss_v3_4x.stl` | Fuß Ø20 × 4,6 mm | TPU | 4 | flach, Unterseite (runde Kante R 1,5) aufs Bett, ohne Stützen; die Datei enthält einen Fuß, **4× drucken**. Mittelloch Ø3,4 mit Senkung Ø6 × 1,8 für M3-Senkkopf. Der Fuß wird mit **1 Schraube M3 × 12, Senkkopf, selbstschneidend** (4 Stück insgesamt) in den Dom im Boden geschraubt, kein Einrasten mehr |

## Variante A „Glatt“ (durchgehender Lichtstreifen)

| Datei | Teil | Material | Stück | Hinweis |
|---|---|---|---|---|
| `Saeule_v31_A_Glatt.stl` | Säule | PLA schwarz | 1 | **stehend** drucken (Auflage-Ende unten, siehe unten), Stützblocker im Kabelweg |
| `Inlay_Seite_A_links.stl` | Seiten-Inlay links | Fluor-PLA | 1 | Außenfläche aufs Bett |
| `Inlay_Seite_A_rechts.stl` | Seiten-Inlay rechts | Fluor-PLA | 1 | wie links |

## Variante B „Rauten“ (10 Rauten je Seite)

| Datei | Teil | Material | Stück | Hinweis |
|---|---|---|---|---|
| `Saeule_v31_B_Rauten.stl` | Säule | PLA schwarz | 1 | **stehend** drucken (Auflage-Ende unten, siehe unten), Stützblocker im Kabelweg. Liegend ist die Rauten-Innenseite schlecht |
| `Inlay_Seite_B_links.stl` | Seiten-Inlay links | Fluor-PLA | 1 | Platte aufs Bett, Stopfen nach oben |
| `Inlay_Seite_B_rechts.stl` | Seiten-Inlay rechts | Fluor-PLA | 1 | wie links |

Die Seiten-Inlays passen unverändert zur Säule v31.

## Was sich seit Sockel v9 geändert hat

- **Leuchtring 12 mm (v10):** Die Ringnut in der Schale reicht bis z 12,9 (0,3 mm Spiel), deshalb endet die Wand unten bei z 12,9 statt 6,6.
- **Augen-Fenster (v10):** 3 Schlitze je Seite mit 7,5° statt 20° Anstieg, im Bereich z 14,8 bis 23,6.
- **USB-C-Platine 6 mm höher (v10):** Die Platine sitzt bei z 14,0 bis 15,6, der Durchbruch bei z 14,25 bis 21,45. Stifte, Dome und Rastarme sind mitgezogen.
- **Deck unter der Säule (v12):** Das Deck hat zwei Schlitze mit Ecken R 1,5. Der Schlitz für den LED-Streifen misst 14,6 × 7,8 mm, der für das FSR-Kabel 10 × 5,6 mm.
- **Display-Turm 3 mm höher (v13):** Display und Deckel sitzen 3 mm höher, die Front vor dem Display reicht bis z 16,28. Es bleibt kein Spalt, und das Displayglas ist ganz frei.
- **ARGB-Öffnung (v15/v16):** Die Öffnung liegt jetzt über dem Leuchtring. Innen hält ein eingedruckter Halter die Buchse eines normalen 3-poligen ARGB-Verlängerungskabels. Man klipst sie von unten ein, bevor der Boden kommt. Eine Lippe von 0,6 mm hält sie beim Abziehen. Die Buchsenmaße 10,2 × 5 × 14 sind nur angenommen und müssen nachgemessen werden.
- **Boden v7:** Der Absatz innen am Leuchtring ist 1,3 mm statt 0,6 mm hoch und hat eine 0,4-mm-Fase. Der Ring schlägt so beim Einsetzen besser an. Der Leuchtring selbst bleibt v4.
- **Leuchtring v7 / Sockel v20 / Boden v9 (Gesamtansicht v22–v26):** Die LED-Klebefläche ist 12,3 statt 10 mm hoch (Kanalboden 0,5 mm tiefer, Rippe 1,5 mm höher), passend zum 12-mm-Streifen. Der Leuchtring ist schlanker, 10 statt 12 mm hoch mit 6,5 mm Lichtkanal, und sitzt mittig zur LED-Reihe (z 1,7 bis 11,7, Mitte z 6,7). Ringnut, Ringauflage und Display-Spaltfüller folgen dem Ring. Oben greift eine Lippe am Ring in einen Falz in der Schale, beide 0,5 mm gefast, damit kein gerader Lichtspalt nach außen bleibt. Der ARGB-Halter sitzt 0,85 mm höher auf der Mittellinie der USB-C-Buchse (z 17,85), die Form der `ARGB_Blende_v1` ist gleich geblieben.
- **Sockel v21–v22 / Boden v10 (Gesamtansicht v27–v29):** Die LED-Rippe läuft vorne unter dem Display-Turm durch (x ±21,5 ergänzt, 1,5 mm Wand, Oberkante z 13,0), der LED-Streifen muss dort nicht mehr getrennt werden. Dafür hat die Schale unter dem Turm eine 46 mm breite Tasche bis z 13,3 (0,3 mm Luft über der Rippe, Decke darüber 1,2–3 mm, Display weiter frei). v22 entfernt zusätzlich zwei 0,3 mm dicke Reste des Display-Spaltfüllers, die ohne Spiel auf dem Leuchtring lagen.
- **Sockel v23 (Gesamtansicht v30):** Hinten links ist die Wand auf 14 × 6 mm von innen bis auf eine Haut von 0,6–0,8 mm ausgespart (Mitte x −25, z 17,85). Von außen sieht man nichts. Nur wer den SHT31 einbaut, schneidet sie aus. Alles andere ist wie v22. Sockel v22 und v23 passen nur zu Boden v10, nicht zu v11 oder v12.
- **Sockel v24 / Boden v12 (Gesamtansicht v32), nach einem Probedruck:**
  - **USB-C-Halter:** Die dünnen Stifte und Rastarme an der Decke sind entfallen. Die Platine steckt jetzt in zwei Führungen (3 mm Wand, Nut mit Anschlag) auf dem Boden und wird von der Schalenwand gesperrt. Seit Boden v12 ist die Führung hinten gekürzt, damit der LED-Streifen ungeteilt vorbeiläuft (bei v11 ging das nicht). Parameter `USB_H_*`.
  - **Nische vor dem Display:** 36 statt 34 mm breit und damit bündig mit dem Turm, Ecken R 1,2. Parameter `Turm_Nische_*`.
  - **Augen v5:** 3 Schlitze je Seite mit 45° statt 7,5°, 3,6 mm breit, nach außen länger (6 / 8 / 9,8 mm hoch). Weniger Überhang, böserer Blick. Parameter `Auge_*`.
  - **Turm-Inlay v3:** Unter dem Lichtschlitz saß ein 2 mm dickes Reststück, das den Einbau und viel Licht versperrte. Es ist weg. Das Inlay hakt an der Säulenseite ein und rastet an der Turmseite mit zwei Federzungen. Parameter `TI_*`.
- **Sockel v25 (Gesamtansicht v33):** Der Übergang vom Deck zur Umfassung der Säule ist an allen vier Außenkanten mit R 3 verrundet (`Kragen_R`). Innen vorne sind es R 1,7, mehr als 1,8 würde die Säule anheben.
- **Sockel v26–v27 (Gesamtansicht v36):** Der Radius um die Umfassung der Säule läuft auch um die Ecken (`Kragen_R_Ecke` 2). Der Klimasensor sitzt jetzt innen hinten links in einer Kammer mit fünf ovalen Luftschlitzen (2 × 7 mm, seit v27 mit runden Enden), Deckel `Klima_Deckel_v2`. Die Sollbruchstelle aus v23 und die Kapsel außen entfallen. Parameter `Klima_*`.
- **Klima-Deckel v3 (Gesamtansicht v39):** Zwei Schienen für das gemessene SHT31-Modul (10,4 × 12,6 mm) statt der vier Auflagen. Sockel v27 ist unverändert.
- **Verrundungen (Gesamtansicht v55, 21.12.2026):** Nach Matthias' Vorschlag sind die Kanten an Durchgangslöchern und Taschen verrundet (R 0,4 bis 1 mm, am Rand der ESP32-Tasche R 2), damit sich Stützen leichter lösen und keine scharfen Kanten im Kunststoff bleiben. Sockel v30 (Löcher unten, Rampe, Kammer, Schlitze), Boden v14 (Schraub- und Fußlöcher), Säule v5 (die zwei 1,7-mm-Löcher oben) und Augen-Inlays v6. Außenmaße unverändert; ungedruckt.
- **Klima-Deckel v8 und Sockel v28 (Gesamtansicht v46):** Aussparung nach hinten offen, die 45°-Schräge unter den oberen Lippen ist weg (Nut 1,65 statt 1,95 mm), 1-mm-Einlauffase an den Schienen. Der Sockel hat hinter der Stiftleiste eine 0,4 mm tiefe Freimachung in der Kammerwand. Deckel probegedruckt, die Platine klemmt nicht; Sockel v30 ungedruckt.
- **Klima-Deckel v5 (Gesamtansicht v43):** Aussparung 10,9 × 3,4 mm in der Platte, damit eine Stiftleiste 1×4 von unten ins Modul gelötet werden kann.
- **Klima-Deckel v4 (Gesamtansicht v40):** Das Modul liegt von unten an beiden langen Kanten 1,0 mm auf (`Klima_Auflage_ueber`), die obere Lippe greift nur noch 0,5 mm über (`Klima_Lippe_ueber`), damit 0,9 mm Luft zum IC bleiben (IC 1,4 mm vom Rand).
- **Säule v4:** Die Haltestege des Diffusors sitzen 0,2 mm weiter innen, weil er beim Probedruck klemmte. Der Kabelbogen oben hat R 5.

Zusätzlich nötig: Moosgummi-Ring Ø10/Ø7 × 1,5 mm zwischen Mikrofon und Kragen. Schrauben und Elektronik stehen in `DRUCKLISTE.txt` auf Matthias' PC.

Die STLs für die Blender-Simulation (Montagelage) liegen getrennt in `tools/blender/stl/`, Stand Gesamtansicht v93 B.

## Auflage v23 + Druckplatte v3 (27.12.2026): zur Passprobe

> **Nur zusammen verwenden** und erst als Passprobe drucken, beide sind noch ungedruckt. Nicht mit `Auflage_v16` oder `Druckplatte_FSR_v2` mischen. Der Stand v93 mit Auflage v16 und Druckplatte v2 bleibt gültig, Bilder und Maßzeichnung zeigen ihn weiterhin.

| Datei | Teil | Material | Stück | Hinweis |
|---|---|---|---|---|
| `Auflage_v23.stl` | Kopfhörer-Auflage | PLA schwarz | 1 | auf eine Seitenfläche legen (50 mm hoch), **5 mm Haftrand** (die Standfläche ist klein), Stützen unter dem Zapfen. Am Leitungsfenster braucht der Wandstreifen in etwa 30 mm Druckhöhe eine Stütze, in der Slicer-Vorschau prüfen |
| `Druckplatte_FSR_v3.stl` | Druckplatte für den FSR | PLA schwarz | 1 | **stehend** drucken wie v2 (auf dem Rand, Nasen 45° schräg, 5 mm Haftrand, Wandmodus Arachne) |

- **Größere Bajonett-Nasen:** 1,2 mm radial und 0,8 mm dick (vorher 0,9 und 0,4 mm), 3 mm breit wie bisher.
- **Nut:** Ø 21,9 × 1,4 mm (vorher Ø 21 × 0,8 mm). Die FSR-Tasche ist 0,4 mm tiefer, die Platte unten 0,4 mm dicker. Über der Nut bleiben an der dünnsten Stelle etwa 0,6 mm.
- **Spiel eingerastet** (gerechnet mit 0,7 mm dickem FSR, angenommen, bitte nachmessen): Die Platte liegt auf dem Sensor. Über den Nasen sind 0,25 mm Luft, damit die Nut nicht auf den Sensor drückt. Unter den Nasen sind 0,35 mm Luft, damit die Kraft ganz auf den Sensor geht. Seitlich sind es 0,2 mm zwischen Platte und Bohrung. Weicht die Dicke ab, `FSR_Dicke` im CAD ändern.
- **Rastung:** 0,15 mm Überstand wie bisher. Durch die dickeren Nasen kann der Klick strammer sein, dann `Rast_Ueberstand` im CAD auf 0,10 mm stellen.
- **Andere Form als v16:** geschwungener Rücken und Leitungsfenster 10 × 13,4 mm in der Rückwand des Zapfens, Außenmaße 50 × 71,4 × 66 mm (v16: 50 × 63 × 66). Die Form ist für die Säule v32 gemacht, die noch nicht im Repo liegt. Auf Säule v31 passt v23 laut CAD ohne Überschneidung, Schraublöcher wie bei v16. Hinten steht dort die Säulenecke bis 1,45 mm vor, das ist nur ein optischer Absatz.

## Gesamtansicht v93 (25.12.2026): massive Fuß-Einsätze der Säule

Gegenüber v89 hat sich nur die Säule geändert (v27 → v31). Alle anderen Teile, Slicer-Einstellungen und Stütz-Blocker sind unverändert.

- **Fuß-Einsätze massiv (Säule v28–v31):** Die zwei Einschmelz-Einsätze am Säulenfuß (Löcher Ø 4,2 bei x ±12) waren nur 4,4 mm tief mit offenem Spalt davor und dahinter. Jetzt gehen sie von der Rückwand bis zur Vorderwand durch (x +7,5…+21,5 und −21,5…−7,5). Die Mitte (x ±7,5) bleibt für den Kanal frei. Die Füllungen sind auf die Wandmitte begrenzt (Zylinder um die Säulenwölbung), sie ragen nirgends über die Außenfläche.
- **Druck (stehend, Fuß oben):** Die Brücken über den Spalten entfallen, der Fuß ist massiv (etwa 0,6 cm³ mehr Material).
- **Volumen:** Säule B 86 303 mm³, Säule A 82 909 mm³ (v89: 85 720 bzw. 82 326 mm³, +583 mm³).

## Gesamtansicht v89 (24.12.2026): Kabelkanal in Säule und Auflage

Seit v60 haben sich nur Säule (v6 bis v27) und Auflage (v8 bis v16) geändert. Sockel v30, Boden v16, Leuchtring v8, Fuß v3, Augen v6, Klima-Deckel v8 und die Inlays sind unverändert. Die Säulen- und Auflage-Versionen dazwischen wurden nicht einzeln veröffentlicht.

- **Kabelweg 24 mm breit (Säule v7, Auflage v11):** Rampe, Schlitz in der Kammerplatte und Kabelweg unter dem Zapfen sind 24 statt 8 mm breit (`Kw_Rampe_B`). Auflage: Schacht und Schräge 24 mm, Tunnel und Ausgang 12 mm (Grenze ist die FSR-Tasche Ø 19,4).
- **Schraublöcher x ±15,5 (Säule v8–v9, Auflage v12):** Die Löcher sitzen weiter außen, damit sie nicht durch den breiten Kanal gehen. Die alten Löcher bei x ±10 in der Säule sind ganz entfernt, die Frontwand ist wieder plan.
- **Verrundungen (Säule v9–v23):** Alle Übergänge im Kabelweg sind gerundet: Lippe R 1,4, Kammerdecke hinten R 2 (die Stufe dahinter ist mit einem Füllkörper geschlossen), Kammer-Innenecke vorne R 2,5, Boden des Kanals. Kleinste Mikroflächen (Artefakte) sind entfernt, es gibt keine Fläche unter 6 mm² im Kanalbereich.
- **Schräge statt Boden (Säule v24–v25):** Vom Bogen R 1,4 läuft eine gerade Schräge tangential bis zur Kante an der Halter-Schnittstelle (39,7°). Der Hohlraum unter dem Auflage-Kanal bleibt 9,04 mm² groß.
- **Konstante Kanalbreite (Säule v26–v27):** Die vordere Kanalwand läuft parallel zur hinteren Schräge, Abstand senkrecht überall 5,57 mm (`Kanal_Breite_Schraege` = Abstand Schlitzwand zu Lippe, `Schraege_Winkel` 39,73°). Unten ersetzt ein Bogen R 6,97 konzentrisch zur Lippe die Schlitzwand-Rundung, der Rampenkopf ist R 2. Nur an der Halterkante bleibt eine Aufweitung auf etwa 8 mm.
- **Auflage v14–v16:** Der Zapfen ist unten mit 39,7° schräg angeschnitten, damit sich die Leitung leichter einführen lässt. Bajonett, Sattel und Außenkanten unverändert.
- **Druck der Säule stehend:** Die Säule steht auf dem Auflage-Ende (Standfläche etwa 845 mm², Brim 5 mm, Stützen normal snug, Z-Naht hinten, Außenwand 100 mm/s). Im Kabelweg (x ±12,2) und in der oberen Tasche für die Auflage sitzen Stütz-Blocker, damit dort keine Stützen die Leitung behindern. Slicer-Projekte (3MF) liegen nur auf Matthias' PC.
- **Volumen:** Säule B 85 720 mm³, Säule A 82 326 mm³.

## Gesamtansicht v60 (22.12.2026): Passnasen Boden / Leuchtring

- **Boden v16 und Leuchtring v8 (neu):** Der Leuchtring lässt sich beim Oval schwer ausrichten. Der Boden hat jetzt links und rechts je eine Passnase auf der Ringauflage (2 mm breit, 0,8 mm hoch, 0,4-mm-Fase oben, Mitte x ±89,3, y 12; rechts 6 mm, links 10 mm lang). Im Leuchtring sind die passenden Nuten von unten (0,2 mm Spiel, 1,0 mm tief; unter dem Ringboden bleiben 0,75 mm). Durch die verschiedenen Längen passt der Ring nur in einer Lage. Beide Teile bleiben ohne zusätzliche Stützen druckbar. Parameter `Pass_x`, `Pass_B`, `Pass_H`, `Pass_Spiel`, `Pass_y`, `Pass_L_rechts`, `Pass_L_links`, `Pass_z0`. Noch nicht probegedruckt.
- Gegenüber v57 sind außerdem die Platine aus dem KiCad-Modell (v59) und die geteilten LED-Streifen (v58) in der Gesamtansicht enthalten; das sind Vorschaukörper, keine Druckteile.

## Gesamtansicht v57 (22.12.2026): Schraubfüße Ø20, LED-Streifen in der Säule

- **Boden v15 und Fuß v3 (neu):** Die TPU-Füße (Ø12 × 5 mm mit Pilzzapfen) ließen sich nach dem Probedruck kaum in den Boden drücken. Jetzt hat der Fuß Ø20 × 4,6 mm und ein Mittelloch mit Senkung. Eine selbstschneidende Senkkopfschraube M3 × 12 zieht ihn von unten in einen Dom im Boden (Dom Ø9 bis z 9, Kernloch Ø2,6 bis z 8,5, Einschraubtiefe ca. 7,4 mm). Der Fuß sitzt 0,6 mm tief in einer Tasche Ø20,4 im Boden und liegt dort an. Parameter `FUSS_D`, `FUSS_SPIEL`, `FUSS_POCKET_T`, `SCR_*`, `BOSS_*`. Die Dome stehen an den alten Fußpositionen (x ±55, y 48 und −28). Ungedruckt, Kernloch und Tasche zuerst mit einem Probestück prüfen.
- **LED-Streifen in der Säule (nur Vorschau, kein Druckteil):** Die Gesamtansicht zeigt den Streifen auf der Mittelwand der Säule (12,05 mm breit, 3,2 mm dick, 26 LEDs im Raster 6,94 mm, LEDs nach vorne) und drei Litzen (5 V, Daten, GND) durch den Sockeldeck-Schlitz. Die Höhe des Rippenendes ist angenommen (z 15). Am Druck ändert sich nichts.

## Gesamtansicht v55 (21.12.2026): nur die Platine-Darstellung hat sich geändert

Die Druckteile (Sockel v30, Boden v14, Säule v5, Augen v6, Klima-Deckel v8 usw.) sind unverändert gegenüber v48, deshalb gibt es hier keine neuen STLs. In der Gesamtansicht wurden nur die Bauteile der Platine v2 an das KiCad-Projekt angeglichen: Elkos C1/C4 exakt 8,2 × 16,7 mm mit 1,0 mm Abstand zum Pad und Beinchen, Polyfuse F1 (RGEF400) flacher (8,5 × 2,5 × 11,5 mm), Mikrofon INMP441 mit Chip und Schallloch, J8/J9 und J4 in einer Spalte (x 21,5). Die Platinen-Teile liegen für Blender und Bilder in `tools/blender/stl/PCB2_*.stl`.
