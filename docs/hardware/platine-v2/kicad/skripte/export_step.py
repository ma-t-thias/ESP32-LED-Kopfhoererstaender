"""Exportiert die Platine v2 mit allen Bauteilen als STEP (Volumenkoerper fuer SolidCraft und andere CAD-Programme).

Aufruf (Python 3, KiCad 10):
  python docs/hardware/platine-v2/kicad/skripte/export_step.py [Zieldatei.step]
Ohne Zieldatei: ../out/platine_v2.step. Anderer KiCad-Pfad: Umgebungsvariable KICAD_CLI setzen.

- Ursprung wie im Generator und im CAD-Aufbau: Mitte des Sockels (KiCad 148,5 / 109), Unterseite der Platine bei z 0.
- VRML-Modelle (.wrl) kann KiCad nicht nach STEP schreiben. --subst-models nimmt dafuer die gleichnamige .step daneben.
  Fehlt sie, laesst KiCad das Bauteil nur mit einer Meldung weg. Darum wird das hier vorher geprueft.
"""
import os, re, shutil, subprocess, sys
from pathlib import Path

KICAD = Path(__file__).resolve().parent.parent
PCB = KICAD / "Platine_v2.kicad_pcb"
CLI = os.environ.get("KICAD_CLI") or shutil.which("kicad-cli") or r"C:\Program Files\KiCad\10.0\bin\kicad-cli.exe"
ziel = Path(sys.argv[1]).resolve() if len(sys.argv) > 1 else KICAD.parent / "out" / "platine_v2.step"

wrl = set(re.findall(r'\(model "\$\{KIPRJMOD\}/([^"]+)\.wrl"', PCB.read_text(encoding="utf-8")))
fehlt = sorted(n for n in wrl if not (KICAD / f"{n}.step").exists())
if fehlt:
    sys.exit("STEP-Modell fehlt neben der .kicad_pcb: " + ", ".join(f"{n}.step" for n in fehlt))

subprocess.run([CLI, "pcb", "export", "step", "--force", "--subst-models", "--user-origin", "148.5x109mm",
                "-o", str(ziel), str(PCB)], check=True)
text = ziel.read_text(encoding="utf-8", errors="replace")
weg = sorted(n for n in wrl if f"PRODUCT('{n}'" not in text)
if weg:
    sys.exit("Nicht in der STEP-Datei enthalten: " + ", ".join(weg))
print(f"OK: {ziel} ({ziel.stat().st_size / 1e6:.1f} MB)")
