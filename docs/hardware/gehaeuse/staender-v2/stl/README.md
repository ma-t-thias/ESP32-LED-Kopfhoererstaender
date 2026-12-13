# Ständer v2 – Druckdateien (Stand Sockel v16 / Gesamtansicht v19, 13.12.2026)

Hier liegen die aktuellen Druck-STLs des Ständers v2. Sie stammen aus den Baugruppen `Staender_v19_Gesamt_A` und `Staender_v19_Gesamt_B`. Die SolidCraft-Quellen (`.sc`) und die ausführliche `DRUCKLISTE.txt` liegen auf Matthias' PC unter `ESP32-Umbau\Passprobe\Sensoren\`.

> **Nicht probegedruckt:** Sockel v16, Leuchtring v4, Augen v4, Turm-Inlay v2, Deckel v2, Säule v4 und die ARGB-Blende sind noch ungedruckt.

**Druckeinstellungen:** PLA 0,2 mm Schicht, 3 Wände, 20 % Füllung · Fluor-PLA 100 % konzentrisch, 0,4-mm-Düse · TPU (Shore 95A) 100 %

## Gemeinsame Teile (Variante A und B)

| Datei | Teil | Material | Stück | Hinweis |
|---|---|---|---|---|
| `Sockel_oval_v16.stl` | Sockel-Schale | PLA schwarz | 1 | Oberseite nach unten aufs Bett. Der ARGB-Buchsenhalter hängt am Deck und wächst dabei nach oben, ohne Stützen. Änderungen ab v9 siehe unten |
| `Boden_v5.stl` | Bodenplatte | PLA schwarz | 1 | flach; 4 Dome für Platine v2 (M2,5 selbstschneidend). Passt weiter zu v16 |
| `Auflage_v7.stl` | Kopfhörer-Auflage | PLA schwarz | 1 | auf der Rückseite liegend, ohne Stützen. Bajonett mit Endanschlag und Rastung, Außenkanten R 2, Sattel innen R 2, FSR-Kanal mit Bogen (R 4 / R 7) statt 90°-Knick |
| `Druckplatte_FSR_v2.stl` | Druckplatte für den FSR | PLA schwarz | 1 | flach, Noppe nach oben. Dreh-Schlitz 12 × 2 × 1 mm oben. Quer einsetzen (Nasen in die Schlitze vorn/hinten), mit Münze im Uhrzeigersinn bis zum Klick drehen, dann passt die Wölbung zur Auflage |
| `ESP32_Lid_hochkant_v2.stl` | Deckel Display-Gehäuse | PLA schwarz | 1 | hochkant-Variante **ohne** Mikro-Rahmen, USB-Öffnung 12,5 × 7,5 ganz durch. Die STL liegt in Einbaulage (20° geneigt): im Slicer flach auf die Oberseite legen |
| `ARGB_Blende_v1.stl` | Blende für die ARGB-Öffnung | PLA schwarz | 1 | **optional**, nur wenn keine ARGB-Buchse eingesetzt wird. Auf der Seite liegend drucken (eine Schmalseite aufs Bett), damit die Federzungen in Schichtrichtung federn; ohne Stützen |
| `Inlay_Saeule_v3.stl` | Säulen-Streifen vorne | Fluor-PLA | 1 | Flansch + 8 Klemmnoppen, von unten in die Nut schieben |
| `Inlay_Turm_hinten_v2.stl` | Lichtschlitz hinter dem Display-Turm | Fluor-PLA | 1 | Flansch aufs Bett, von innen einsetzen. v2: unten 0,5 mm flacher (passt zum 3 mm höheren Turm) |
| `Inlay_Leuchtring_v4.stl` | Leuchtring 12 mm | Fluor-PLA | 1 | flach. C-Profil für 12-mm-LED-Streifen, nur zu Sockel ab v10 |
| `Inlay_Augen_links_v4.stl` | Augen links (3 Fenster + Flansch) | Fluor-PLA | 1 | stehend wie eingebaut, ggf. Baumstützen. Flacheres Muster (7,5°), nur zu Sockel ab v10 |
| `Inlay_Augen_rechts_v4.stl` | Augen rechts | Fluor-PLA | 1 | wie links |
| `TPU_Fuss_4x.stl` | Fuß Ø12 × 5 mm | TPU | 4 | Pilzkopf-Zapfen rastet im Boden ein |

## Variante A „Glatt“ (durchgehender Lichtstreifen)

| Datei | Teil | Material | Stück | Hinweis |
|---|---|---|---|---|
| `Saeule_v4_A_Glatt.stl` | Säule | PLA schwarz | 1 | auf der Seite liegend, ohne Stützen |
| `Inlay_Seite_A_links.stl` | Seiten-Inlay links | Fluor-PLA | 1 | Außenfläche aufs Bett |
| `Inlay_Seite_A_rechts.stl` | Seiten-Inlay rechts | Fluor-PLA | 1 | wie links |

## Variante B „Rauten“ (10 Rauten je Seite)

| Datei | Teil | Material | Stück | Hinweis |
|---|---|---|---|---|
| `Saeule_v4_B_Rauten.stl` | Säule | PLA schwarz | 1 | auf der Seite liegend, ohne Stützen |
| `Inlay_Seite_B_links.stl` | Seiten-Inlay links | Fluor-PLA | 1 | Platte aufs Bett, Stopfen nach oben |
| `Inlay_Seite_B_rechts.stl` | Seiten-Inlay rechts | Fluor-PLA | 1 | wie links |

Die Seiten-Inlays passen unverändert zur Säule v4.

## Was sich seit Sockel v9 geändert hat

- **Leuchtring 12 mm (v10):** Die Ringnut in der Schale reicht bis z 12,9 (0,3 mm Spiel), deshalb endet die Wand unten bei z 12,9 statt 6,6.
- **Augen-Fenster (v10):** 3 Schlitze je Seite mit 7,5° statt 20° Anstieg, im Bereich z 14,8 bis 23,6.
- **USB-C-Platine 6 mm höher (v10):** Die Platine sitzt bei z 14,0 bis 15,6, der Durchbruch bei z 14,25 bis 21,45. Stifte, Dome und Rastarme sind mitgezogen.
- **Deck unter der Säule (v12):** Das Deck hat zwei Schlitze mit Ecken R 1,5. Der Schlitz für den LED-Streifen misst 14,6 × 7,8 mm, der für das FSR-Kabel 10 × 5,6 mm.
- **Display-Turm 3 mm höher (v13):** Display und Deckel sitzen 3 mm höher, die Front vor dem Display reicht bis z 16,28. Es bleibt kein Spalt, und das Displayglas ist ganz frei.
- **ARGB-Öffnung (v15/v16):** Die Öffnung liegt jetzt über dem Leuchtring. Innen hält ein eingedruckter Halter die Buchse eines normalen 3-poligen ARGB-Verlängerungskabels. Man klipst sie von unten ein, bevor der Boden kommt. Eine Lippe von 0,6 mm hält sie beim Abziehen. Die Buchsenmaße 10,2 × 5 × 14 sind nur angenommen und müssen nachgemessen werden.
- **Säule v4:** Die Haltestege des Diffusors sitzen 0,2 mm weiter innen, weil er beim Probedruck klemmte. Der Kabelbogen oben hat R 5.

Zusätzlich nötig: Moosgummi-Ring Ø10/Ø7 × 1,5 mm zwischen Mikrofon und Kragen. Schrauben und Elektronik stehen in `DRUCKLISTE.txt` auf Matthias' PC.

## Noch im Ordner, aber veraltet

Diese Dateien sind durch die Teile oben ersetzt und werden nach Matthias' OK entfernt. Bitte nicht drucken.

`Sockel_oval_v9.stl`, `ESP32_Lid_Mikro_hochkant.stl` (der Mikro-Rahmen verdeckt die USB-C-Buchse), `Inlay_Leuchtring_v3.stl`, `Inlay_Augen_links_v3.stl`, `Inlay_Augen_rechts_v3.stl`, `Inlay_Turm_hinten.stl`, `Saeule_v2_A_Glatt.stl`, `Saeule_v2_B_Rauten.stl`

Die STLs für die Blender-Simulation (Montagelage) liegen getrennt in `tools/blender/stl/`. Sie zeigen noch den alten Stand.
