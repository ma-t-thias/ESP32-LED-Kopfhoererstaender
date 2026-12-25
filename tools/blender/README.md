# Ständer in Blender (3D-Vorschau mit LEDs)

**Einsteiger:** Anleitung mit Bildern in [`docs/simulation.md`](../../docs/simulation.md). Am einfachsten startet alles aus VS Code: unten in der Statusleiste `env:sim` wählen, dann PlatformIO → Project Tasks → Custom → „Simulation in Blender starten“ bzw. „Blender-Szene neu bauen“ (`tools/sim/sim_targets.py`).

Der Ständer als 3D-Szene in Blender. Jede der 144 LEDs ist ein eigenes Leuchtobjekt an ihrer echten Stelle. Die Farben kommen live vom Ständer oder aus der PC-Simulation ([`../sim/`](../sim/README.md)). Getestet mit Blender 5.3.

## Szene bauen

Die Teile werden in SolidCraft in Montageposition als STL exportiert, mit festen Dateinamen (siehe `PARTS` in `build_staender_blend.py`), in einen Ordner `stl/`. Die STL-Dateien (Stand Sockel v30 / Boden v16 / Fuß v3 / Leuchtring v8 / Säule v31 / Auflage v16 / Gesamtansicht v93 B „Rauten“, Platine v2 mit Elko 8,2 × 16,7, F1 RGEF400 und INMP441-Modul wie im KiCad-Projekt, Klima-Deckel v8 mit SHT31-Modul und Stiftleiste, Schraubfüße mit M3×12) liegen im Repo unter `tools/blender/stl/`, damit die Szene auf jedem PC ohne SolidCraft gebaut werden kann. Die `.blend` wird lokal erzeugt und nicht eingecheckt.

```
blender --background --python tools/blender/build_staender_blend.py -- --stl-dir <Ordner mit STLs> --out Staender_v8.blend [--render Vorschau.png] [--demo]
```

Das Display zeigt das Startbild (Kopfhörer mit Regenbogen-Bügel). Das Bild erzeugt die PC-Simulation mit demselben Zeichencode wie die Firmware (`src/logo.cpp`):

```
.pio/build/sim/program logo Display_Grundbild.png 0 "V1.0.0"
```

`0` ist die Drehung (hochkant, so sitzt das Display im Ständer), der Text die kleine Zeile unter dem Namen. Das Skript nimmt `Display_Grundbild.png` neben sich oder die Datei aus `--display-png`.

Das Skript baut die Szene jedes Mal komplett neu. Bei einem neuen CAD-Stand also nur die STLs neu exportieren und das Skript erneut laufen lassen. Die Namen der Teile und LEDs bleiben gleich.

| Collection | Inhalt |
|---|---|
| Tragteile | Klima-Deckel, Sockel, Boden, Säule, Auflage, Druckplatte, Display-Gehäuse, Deckel, ARGB-Blende, TPU-Füße |
| Inlays | Leuchtring, Augen, Säulen-Inlays (Fluor-PLA, halbtransparent) |
| Elektronik | Platine v2, SHT31-Modul, ESP32-Modul, LCD mit Startbild, USB-C |
| LEDs | `LED_000` … `LED_143` in der Reihenfolge am Datenausgang |

Maßstab: 1 Blender-Einheit = 1 mm, Koordinaten wie im CAD (Ursprung Sockelmitte, +Y zum Display).

### Verteilung der LEDs (vorläufig)

Bis der Streifen wirklich verlegt ist, gilt diese Annahme (`RING_COUNT`, `COLUMN_COUNT` im Skript):

| LEDs | Ort |
|---|---|
| 0–68 | Leuchtring im Sockel, Start hinten in der Mitte, gegen den Uhrzeigersinn (von oben) |
| 69–92 | Säule, von unten nach oben |
| 93–143 | nicht verbaut (ausgeblendet) |

## LEDs live einfärben

Jede LED bekommt ihre Farbe über die Objektfarbe (`obj.color`). Das gemeinsame Material `LED_Emission` gibt sie als Licht aus.

`live_leds.py` setzt diese Farben etwa 25-mal pro Sekunde und legt ein **Bedienfeld** an: in der 3D-Ansicht Taste **N**, Reiter **„LED“**. Dort Quelle (Simulation oder echter Ständer), Start/Stopp und bei der Simulation Effekt, Palette, Tempo, Effekt-Stärke und Farben. Die Namen holt das Skript von der Simulation, sie passen also immer zur Firmware.

Ohne Bedienfeld, im Terminal im Projektordner:

```
blender tools/blender/Staender_v8.blend --python tools/blender/live_leds.py -- sim effect 5
blender tools/blender/Staender_v8.blend --python tools/blender/live_leds.py -- 192.168.1.159
```

- **Echter Ständer:** IP oder `led-kopfhoerer.local`. Gelesen wird `/api/live`, ohne Gerätepasswort.
- **`sim`:** startet die PC-Simulation `.pio/build/sim/program(.exe)` (vorher `env:sim` bauen). In Blenders Python-Konsole geht auch `led_sim("effect 24")`.
- Findet das Skript die Simulation nicht, `SIM_PFAD` oben im Skript setzen.
- Das Skript stellt die 3D-Ansicht auf den Kamerablick mit Eevee-Vorschau („Rendered“) und blendet die Licht-Symbole aus. Nur in dieser Vorschau leuchten die LEDs auch auf die Inlays.

## Videos rendern (LinkedIn-Serie „KI als Projektpartner“)

Zwei Skripte bauen dieselbe Szene wie `build_staender_blend.py` (STLs aus `stl/`) und stellen den Ständer in ein Büro mit Monitor, Ente, Tasse und Haftnotizen. Ausgabe sind PNG-Einzelbilder (25 fps), weil Blender hier keinen FFMPEG-Ausgang hat.

| Skript | Video |
|---|---|
| `video_turntable.py` | 8 s, 360°-Drehung, LEDs laufen als Regenbogen (Ring) und Welle (Säule) |
| `video_montage.py` | 10 s, Montage in 11 Schritten (Boden, Platine, Leuchtring und Inlays, Sockel, Display, Säule, Säulen-Inlays, ARGB-Blende, Auflage, Druckplatte, Füße), danach LEDs an und Drehung |

```
blender --background --python tools/blender/video_montage.py -- --video out/montage
python tools/blender/encode_video.py out/montage montage.mp4 --captions
```

- **Vorher das Startbild erzeugen:** `Display_Grundbild.png` liegt nicht im Repo (Befehl oben unter „Szene bauen“). Fehlt die Datei, bleibt das Display im Video schwarz, beide Skripte geben dann am Anfang eine Warnung aus.
- **Das Montage-Video ist keine Bauanleitung.** Die Reihenfolge ist fürs Bild vereinfacht: In Wirklichkeit kommen Display, Inlays und Säule in die Schale, bevor sie auf den Boden gesetzt wird, weil die Säule von innen verschraubt wird. Richtige Reihenfolge: [Anleitung Ständer v2](../../docs/hardware/gehaeuse/staender-v2/README.md#4-zusammenbau-vorbereitung-plus-8-schritte).
- Zur Kontrolle ein Einzelbild: `... -- --still bild.png 100` (Bildnummer 1 bis 250).
- `--captions` blendet die Schrittnummer ein (nur Montage, liest `schedule.txt` im Bilderordner).
- `encode_video.py` braucht ffmpeg (im PATH oder `pip install imageio-ffmpeg`) und für `--captions` Pillow.
- Die Teile-Gruppen und ihre Reihenfolge stehen in `GROUPS` in `video_montage.py`; neue oder umbenannte STLs dort und in `PARTS` von `build_staender_blend.py` eintragen.
- Die Büro-Deko (Texte der Haftnotizen, Tasse, Poster) steht im Abschnitt „Buero“ am Anfang beider Skripte.

## Platine v2 aus KiCad
`kicad_pcb_export.py` erzeugt `stl/PCB2_Platine.stl`, `PCB2_C1_Elko.stl` (C1, C4) und `PCB2_Bauteile.stl` direkt aus `Platine_v2.kicad_pcb` (kicad-cli GLB, Aufruf siehe Kopf des Skripts). `PCB2_J4_Stecker.stl` bleibt unverändert.
