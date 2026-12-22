"""Erzeugt die Platinen-STLs der Blender-Szene (PCB2_*.stl) direkt aus dem KiCad-Projekt.

Aufruf im Repo-Hauptordner (kicad-cli ist Teil von KiCad 10):
  blender -b --factory-startup -P tools/blender/kicad_pcb_export.py -- "C:/Program Files/KiCad/10.0/bin/kicad-cli.exe" docs/hardware/platine-v2/kicad/Platine_v2.kicad_pcb tools/blender/stl

Jedes Bauteil wird einzeln als GLB exportiert (kicad-cli pcb export glb --component-filter), in Blender eingelesen und in das
Koordinatensystem des CAD-Aufbaus gebracht: x = x_kicad - 148,5; y = 109 - y_kicad; Oberseite der Platine bei z 8,5.
Geschrieben werden PCB2_Platine.stl (Platine ohne Bauteile), PCB2_C1_Elko.stl (C1 und C4), PCB2_Bauteile.stl (alle anderen Bauteile).
PCB2_J4_Stecker.stl (ARGB-Stecker vom Mainboard, kein KiCad-Bauteil) bleibt wie er ist.
"""
import bpy, sys, os, subprocess, tempfile
from mathutils import Vector, Matrix

KICAD, PCB, OUT = sys.argv[sys.argv.index("--") + 1:][:3]
PCB, OUT = os.path.abspath(PCB), os.path.abspath(OUT)
TMP = tempfile.mkdtemp()
ELKOS = ["C1", "C4"]
REST = ["U1", "R1", "R3", "R4", "R5", "C2", "C3", "D1", "D2", "F1", "J1", "J4", "J5", "J6", "J7", "J8", "J9", "J_LED"]

def glb(args, name):
    p = os.path.join(TMP, name + ".glb")
    subprocess.run([KICAD, "pcb", "export", "glb", "--force", *args, "-o", p, PCB], check=True, stdout=subprocess.DEVNULL)
    return p

def lade(datei):
    vor = set(bpy.data.objects)
    bpy.ops.import_scene.gltf(filepath=datei)
    neu = [o for o in bpy.data.objects if o not in vor]
    meshes = [o for o in neu if o.type == 'MESH']
    for o in meshes:
        mw = o.matrix_world.copy(); o.parent = None; o.data.transform(mw); o.matrix_world = Matrix.Identity(4)
    for o in neu:
        if o.type != 'MESH':
            bpy.data.objects.remove(o, do_unlink=True)
    return meshes

def zusammen(meshes, dz, name, dateiname):
    bpy.ops.object.select_all(action='DESELECT')
    for o in meshes:
        o.select_set(True)
    bpy.context.view_layer.objects.active = meshes[0]
    if len(meshes) > 1:
        bpy.ops.object.join()
    ob = bpy.context.view_layer.objects.active
    ob.name = name
    ob.data.transform(Matrix.Translation((-148.5e-3, 109e-3, 0)))      # Meter -> Ursprung des CAD
    ob.data.transform(Matrix.Scale(1000, 4))                            # Meter -> mm
    ob.data.transform(Matrix.Translation((0, 0, dz)))
    bpy.ops.object.select_all(action='DESELECT'); ob.select_set(True)
    bpy.ops.wm.stl_export(filepath=os.path.join(OUT, dateiname), export_selected_objects=True, ascii_format=False)
    pts = [ob.matrix_world @ Vector(c) for c in ob.bound_box]
    print("STL", dateiname, [round(min(p[i] for p in pts), 1) for i in range(3)], [round(max(p[i] for p in pts), 1) for i in range(3)])
    bpy.data.objects.remove(ob, do_unlink=True)

for o in list(bpy.data.objects):
    bpy.data.objects.remove(o, do_unlink=True)
board = lade(glb(["--board-only"], "board"))
top = max((o.matrix_world @ Vector(c)).z for o in board for c in o.bound_box) * 1000     # Oberkante der Platine in mm
dz = 8.5 - top                                                                          # Platinenoberseite im CAD: z 8,5
zusammen(board, dz, "PCB2_Platine", "PCB2_Platine.stl")
for gruppe, refs, datei in (("Elkos", ELKOS, "PCB2_C1_Elko.stl"), ("Bauteile", REST, "PCB2_Bauteile.stl")):
    ms = []
    for r in refs:
        ms += lade(glb(["--no-board-body", "--component-filter", r], r))
    zusammen(ms, dz, gruppe, datei)
