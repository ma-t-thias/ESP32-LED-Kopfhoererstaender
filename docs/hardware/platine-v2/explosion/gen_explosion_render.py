"""Rendert die Explosionsansicht der Platine v2 direkt aus dem KiCad-Projekt (Teil 1 von 2, Blender).

Die 3D-Modelle kommen aus kicad/Platine_v2.kicad_pcb (kicad-cli pcb export glb, jedes Bauteil einzeln mit --component-filter,
die Platine ohne Bauteile). Damit sind auch die eigenen Modelle (Elko_8x16, RGEF400, INMP441_Modul) und die Farben dabei.
Aufruf im Repo-Hauptordner:
  blender -b --factory-startup -P docs/hardware/platine-v2/explosion/gen_explosion_render.py -- "C:/Program Files/KiCad/10.0/bin/kicad-cli.exe" docs/hardware/platine-v2/kicad/Platine_v2.kicad_pcb <Arbeitsordner>
Schreibt <Arbeitsordner>/rohbild.png und anker.json. Danach gen_explosion_label.py ausfuehren (Nummern, Linien, Legende).
Koordinaten: x_gen = x_kicad - 148,5; y_gen = 109 - y_kicad (Ursprung wie im CAD-Aufbau), Platine unten bei z 0.
"""
import bpy, sys, os, json, subprocess
from mathutils import Vector, Matrix
from bpy_extras.object_utils import world_to_camera_view

argv = sys.argv[sys.argv.index("--") + 1:]
KICAD, PCB, OUT = argv[0], os.path.abspath(argv[1]), os.path.abspath(argv[2])
os.makedirs(OUT, exist_ok=True)

# Gruppe, Bauteile (Referenzen), Verschiebung (dx, dy, dz) in mm
GRUPPEN = [
    ("Platine", [], (0, 0, 0)),
    ("U1", ["U1"], (0, 0, 40)),
    ("R", ["R1", "R3", "R4", "R5"], (0, 0, 16)),
    ("C2C3", ["C2", "C3"], (0, 0, 24)),
    ("D", ["D1", "D2"], (0, 0, 22)),
    ("F1", ["F1"], (0, 0, 26)),
    ("C1", ["C1"], (-8, 0, 32)),
    ("C4", ["C4"], (-8, 6, 48)),
    ("J1", ["J1"], (0, 0, 12)),
    ("J5", ["J5"], (0, 0, 16)),
    ("J6", ["J6"], (6, 0, 32)),
    ("J4", ["J4"], (14, 0, 14)),
    ("J7", ["J7"], (0, 0, 12)),
    ("J8", ["J8"], (0, 0, 18)),
    ("J9", ["J9"], (0, 0, 8)),
    ("J_LED", ["J_LED"], (0, 0, 8)),
]

def kicad(args, out):
    subprocess.run([KICAD, "pcb", "export", "glb", "--force", *args, "-o", out, PCB], check=True,
                   stdout=subprocess.DEVNULL)
glb = {}
kicad(["--board-only", "--include-tracks", "--include-pads", "--include-zones", "--include-silkscreen", "--include-soldermask"],
      os.path.join(OUT, "Platine.glb")); glb["Platine"] = os.path.join(OUT, "Platine.glb")
for name, refs, _ in GRUPPEN:
    for r in refs:
        p = os.path.join(OUT, r + ".glb")
        kicad(["--no-board-body", "--component-filter", r], p); glb[r] = p

for o in list(bpy.data.objects):
    bpy.data.objects.remove(o, do_unlink=True)
sc = bpy.context.scene
sc.render.engine = 'BLENDER_WORKBENCH'
sc.render.film_transparent = False
if sc.world is None:
    sc.world = bpy.data.worlds.new("W")
sc.world.color = (1, 1, 1)
sh = sc.display.shading
sh.light = 'STUDIO'; sh.color_type = 'MATERIAL'
sh.show_cavity = True; sh.cavity_type = 'WORLD'
sh.show_object_outline = True; sh.object_outline_color = (0.1, 0.1, 0.1)
sh.show_shadows = False
sc.display.render_aa = '8'
sc.view_settings.view_transform = 'Standard'
sc.render.image_settings.file_format = 'PNG'
sc.render.image_settings.color_mode = 'RGB'

def lade(datei, name):
    """glb importieren, alles zu einem Objekt in mm und im CAD-Koordinatensystem verbinden"""
    vor = set(bpy.data.objects)
    bpy.ops.import_scene.gltf(filepath=datei)
    neu = [o for o in bpy.data.objects if o not in vor]
    meshes = [o for o in neu if o.type == 'MESH']
    for o in meshes:                       # Welttransformation einbacken, Eltern loesen
        mw = o.matrix_world.copy()
        o.parent = None
        o.data.transform(mw)
        o.matrix_world = Matrix.Identity(4)
    for o in neu:
        if o.type != 'MESH':
            bpy.data.objects.remove(o, do_unlink=True)
    bpy.ops.object.select_all(action='DESELECT')
    for o in meshes:
        o.select_set(True)
    bpy.context.view_layer.objects.active = meshes[0]
    if len(meshes) > 1:
        bpy.ops.object.join()
    ob = bpy.context.view_layer.objects.active
    ob.name = name
    ob.data.transform(Matrix.Translation((-148.5e-3, 109e-3, 0)) @ Matrix.Diagonal((1, 1, 1, 1)))  # (meter) nach Ursprung des CAD
    ob.data.transform(Matrix.Scale(1000, 4))
    for ms in ob.material_slots:           # Ansichtsfarbe aus dem Grundfarbe-Wert des Materials
        m = ms.material
        if m and m.node_tree:
            for n in m.node_tree.nodes:
                if n.type == 'BSDF_PRINCIPLED':
                    c = n.inputs['Base Color'].default_value
                    m.diffuse_color = (c[0], c[1], c[2], 1)
    return ob

teile = {}
for name, refs, d in GRUPPEN:
    if name == "Platine":
        ob = lade(glb["Platine"], "Platine"); ob.location = Vector(d); teile[name] = [ob]
    else:
        obs = []
        for r in refs:
            ob = lade(glb[r], r)
            ob.location = Vector(d)
            obs.append(ob)
        teile[name] = obs
bpy.context.view_layer.update()
# y: KiCad exportiert y nach unten; im Blender-Import ist y_blender = -y_kicad, also y_gen = y_blender + 109
# (siehe Translation oben). Platine bei z 0 bis 1.6.

W, H = 1500, 1150
sc.render.resolution_x, sc.render.resolution_y = W, H
cd = bpy.data.cameras.new("CAM"); cd.type = 'ORTHO'
cam = bpy.data.objects.new("CAM", cd); sc.collection.objects.link(cam); sc.camera = cam
dirv = Vector((0.65, -1.0, 0.85)).normalized()
alle = [o for obs in teile.values() for o in obs]
pts = [o.matrix_world @ Vector(c) for o in alle for c in o.bound_box]
ctr = sum(pts, Vector()) / len(pts)
cam.location = ctr + dirv * 600
cam.rotation_euler = (-dirv).to_track_quat('-Z', 'Y').to_euler()
bpy.context.view_layer.update()
inv = cam.matrix_world.inverted()
xs = [(inv @ p).x for p in pts]; ys = [(inv @ p).y for p in pts]
cd.ortho_scale = max(max(xs) - min(xs), (max(ys) - min(ys)) * W / H) * 1.18
cam.location += cam.matrix_world.to_3x3() @ Vector(((max(xs) + min(xs)) / 2, (max(ys) + min(ys)) / 2, 0))
bpy.context.view_layer.update()

anker = {}
for name, obs in teile.items():
    o = obs[0]
    c = sum((o.matrix_world @ Vector(cc) for cc in o.bound_box), Vector()) / 8
    best = min((o.matrix_world @ v.co for v in o.data.vertices), key=lambda p: (p - c).length)
    if name == "Platine":                 # Plattenecke vorne unten im Bild (frei von Bauteilen)
        best = min((o.matrix_world @ v.co for v in o.data.vertices), key=lambda p: world_to_camera_view(sc, cam, p).y)
    uv = world_to_camera_view(sc, cam, best)
    anker[name] = [uv.x * W, (1 - uv.y) * H]
json.dump(anker, open(os.path.join(OUT, "anker.json"), "w"), indent=1)
sc.render.filepath = os.path.join(OUT, "rohbild.png")
bpy.ops.render.render(write_still=True)
print("fertig", sc.render.filepath)
