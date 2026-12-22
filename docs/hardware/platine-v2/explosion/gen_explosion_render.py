"""Rendert die Explosionsansicht der Platine v2 (Teil 1 von 2, Blender).

Aufruf im Repo-Hauptordner (vorher stl.zip in einen Ordner stl/ entpacken, z. B. nach <Arbeitsordner>/stl):
  blender -b --factory-startup -P docs/hardware/platine-v2/explosion/gen_explosion_render.py -- docs/hardware/platine-v2/explosion/stl <Arbeitsordner>  (Pfad zu den entpackten STL-Dateien)
Schreibt <Arbeitsordner>/rohbild.png und <Arbeitsordner>/anker.json (2D-Position jedes Teils im Bild).
Danach gen_explosion_label.py ausfuehren (Nummern, Fuehrungslinien, Legende).
Die STL-Gruppen kommen aus dem CAD-Modell Platine_v2_Aufbau_v10 (Stand 21.12.2026, Platine v2 mit C4, J7 90 Grad, J8/J9, F1 RGEF400).
"""
import bpy, sys, os, json, math
from mathutils import Vector
from bpy_extras.object_utils import world_to_camera_view

argv = sys.argv[sys.argv.index("--") + 1:]
STL, OUT = os.path.abspath(argv[0]), os.path.abspath(argv[1])
os.makedirs(OUT, exist_ok=True)

# Nr, Datei, Farbe, Verschiebung (dx, dy, dz) in mm
PARTS = [
    ("01_Platine",            (0.10, 0.45, 0.20), (0, 0, 0)),
    ("02_U1_Fassung",         (0.15, 0.15, 0.17), (0, 0, 17)),
    ("03_U1_IC",              (0.08, 0.08, 0.09), (0, 0, 36)),
    ("04_Widerstaende",       (0.86, 0.72, 0.52), (0, 0, 14)),
    ("05_Folienkondensatoren",(0.90, 0.45, 0.10), (0, 0, 24)),
    ("06_Dioden",             (0.10, 0.10, 0.11), (0, 0, 22)),
    ("07_F1",                 (0.98, 0.82, 0.10), (0, 0, 24)),
    ("08_C1",                 (0.12, 0.30, 0.80), (-6, 0, 30)),
    ("09_C4",                 (0.12, 0.30, 0.80), (-6, 8, 46)),
    ("10_J1",                 (0.10, 0.10, 0.11), (0, 0, 12)),
    ("11_J5_FSR",             (0.10, 0.10, 0.11), (0, 0, 18)),
    ("12_J6_Leisten",         (0.10, 0.10, 0.11), (0, 0, 10)),
    ("13_INMP441",            (0.12, 0.30, 0.80), (0, 0, 24)),
    ("14_J4_ARGB",            (0.10, 0.10, 0.11), (14, 0, 14)),
    ("15_J4_Stecker",         (0.92, 0.92, 0.92), (30, 0, 14)),
    ("16_J7",                 (0.10, 0.10, 0.11), (0, 0, 12)),
    ("17_J7_Dupont",          (0.10, 0.10, 0.11), (0, 26, 22)),
    ("18_J8",                 (0.10, 0.10, 0.11), (0, 0, 16)),
    ("19_J8_Dupont",          (0.10, 0.10, 0.11), (0, 0, 44)),
    ("20_J9",                 (0.85, 0.70, 0.30), (0, 0, 8)),
    ("21_LED",                (0.85, 0.70, 0.30), (0, 0, 8)),
]

for o in list(bpy.data.objects):
    bpy.data.objects.remove(o, do_unlink=True)
sc = bpy.context.scene
sc.render.engine = 'BLENDER_WORKBENCH'
sc.render.film_transparent = False
if sc.world is None:
    sc.world = bpy.data.worlds.new("W")
sc.world.color = (1, 1, 1)
sh = sc.display.shading
sh.light = 'STUDIO'; sh.color_type = 'OBJECT'
sh.show_cavity = True; sh.cavity_type = 'WORLD'
sh.show_object_outline = True; sh.object_outline_color = (0.1, 0.1, 0.1)
sh.show_shadows = False
sc.display.render_aa = '8'
sc.view_settings.view_transform = 'Standard'
sc.render.image_settings.file_format = 'PNG'
sc.render.image_settings.color_mode = 'RGB'

objs = {}
for name, col, d in PARTS:
    bpy.ops.wm.stl_import(filepath=os.path.join(STL, name + ".stl"))
    o = bpy.context.selected_objects[0]
    o.name = name
    o.location = Vector(d)
    o.color = (*col, 1)
    objs[name] = o
bpy.context.view_layer.update()

# Kamera: orthografisch von vorne rechts oben (+x rechts, +y nach hinten)
W, H = 1500, 1150
sc.render.resolution_x, sc.render.resolution_y = W, H
cd = bpy.data.cameras.new("CAM"); cd.type = 'ORTHO'
cam = bpy.data.objects.new("CAM", cd); sc.collection.objects.link(cam); sc.camera = cam
dirv = Vector((0.65, -1.0, 0.85)).normalized()
pts = [o.matrix_world @ Vector(c) for o in objs.values() for c in o.bound_box]
ctr = sum(pts, Vector()) / len(pts)
cam.location = ctr + dirv * 600
cam.rotation_euler = (-dirv).to_track_quat('-Z', 'Y').to_euler()
bpy.context.view_layer.update()
inv = cam.matrix_world.inverted()
xs = [(inv @ p).x for p in pts]; ys = [(inv @ p).y for p in pts]
cd.ortho_scale = max(max(xs) - min(xs), (max(ys) - min(ys)) * W / H) * 1.18
# Bild in der Mitte der Szene
cam.location += cam.matrix_world.to_3x3() @ Vector(((max(xs) + min(xs)) / 2, (max(ys) + min(ys)) / 2, 0))
bpy.context.view_layer.update()

anker = {}
for name, o in objs.items():
    me = o.data
    c = sum((o.matrix_world @ Vector(cc) for cc in o.bound_box), Vector()) / 8
    # Ankerpunkt: Eckpunkt der Oberflaeche, der der Mitte des Teils am naechsten liegt
    best = min((o.matrix_world @ v.co for v in me.vertices), key=lambda p: (p - c).length)
    uv = world_to_camera_view(sc, cam, best)
    anker[name] = [uv.x * W, (1 - uv.y) * H]
json.dump(anker, open(os.path.join(OUT, "anker.json"), "w"), indent=1)
sc.render.filepath = os.path.join(OUT, "rohbild.png")
bpy.ops.render.render(write_still=True)
print("fertig", sc.render.filepath)
