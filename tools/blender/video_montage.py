"""Montage-Video (10 s): 11 Montageschritte, danach LEDs an + Drehung.

Szene = build_staender_blend.py (STLs aus stl/) + lustiges Buero (Tisch, Monitor, Ente, Tasse, Haftnotizen).
Aufruf (Blender 4.2+ / 5.x), Ausgabe = Ordner mit PNG-Einzelbildern (25 fps):
    blender --background --python video_montage.py -- --video OUTORDNER
    blender --background --python video_montage.py -- --still OUT.png FRAME      (Einzelbild zur Kontrolle)
Die Reihenfolge ist fuers Video vereinfacht und keine Bauanleitung. Zum Bauen gilt
docs/hardware/gehaeuse/staender-v2/README.md (Display, Inlays und Saeule kommen vor dem Boden in die Schale).
Danach Einzelbilder zum MP4 zusammensetzen: siehe encode_video.py
"""
import bpy, sys, math, os, colorsys, importlib.util
from mathutils import Vector

REPO = os.path.dirname(os.path.abspath(__file__))
spec = importlib.util.spec_from_file_location("bs", os.path.join(REPO, "build_staender_blend.py"))
bs = importlib.util.module_from_spec(spec); spec.loader.exec_module(bs)

argv = sys.argv[sys.argv.index("--") + 1:]
mode, target = argv[0], argv[1]
still_frame = int(argv[2]) if mode == "--still" else 1

import tempfile
SCRATCH = tempfile.gettempdir()
sys.argv = [sys.argv[0], "--", "--out", os.path.join(SCRATCH, "staender_video_scene.blend"), "--demo",
            "--stl-dir", os.path.join(REPO, "stl"), "--display-png", os.path.join(REPO, "Display_Grundbild.png")]
if not os.path.exists(os.path.join(REPO, "Display_Grundbild.png")):
    print("WARNUNG: Display_Grundbild.png fehlt, das Display bleibt schwarz (erzeugen: siehe README, Szene bauen)")
bs.build(bs.args())

sc = bpy.context.scene
FPS, SECS = 25, 10
sc.render.fps = FPS
sc.frame_start, sc.frame_end = 1, FPS * SECS
sc.render.resolution_x, sc.render.resolution_y = 1280, 720
try: sc.eevee.taa_render_samples = 48
except Exception: pass

# ------------------------------------------------------------------ Hilfsfunktionen
def mat(name, color, rough=0.6, emit=None, strength=0.0):
    m = bpy.data.materials.new(name); m.use_nodes = True
    b = m.node_tree.nodes["Principled BSDF"]
    b.inputs["Base Color"].default_value = color; b.inputs["Roughness"].default_value = rough
    if emit:
        b.inputs["Emission Color"].default_value = emit; b.inputs["Emission Strength"].default_value = strength
    return m

def box(name, size, loc, m, rot=(0, 0, 0)):
    bpy.ops.mesh.primitive_cube_add(size=1, location=loc, rotation=rot)
    o = bpy.context.active_object; o.name = name; o.scale = size; o.data.materials.append(m); return o

def cyl(name, r, h, loc, m, rot=(0, 0, 0)):
    bpy.ops.mesh.primitive_cylinder_add(radius=r, depth=h, location=loc, rotation=rot, vertices=48)
    o = bpy.context.active_object; o.name = name; o.data.materials.append(m); return o

def sph(name, r, loc, m, scale=(1, 1, 1)):
    bpy.ops.mesh.primitive_uv_sphere_add(radius=r, location=loc, segments=48, ring_count=24)
    o = bpy.context.active_object; o.name = name; o.scale = scale; o.data.materials.append(m)
    bpy.ops.object.shade_smooth(); return o

def text(name, s, loc, size, m, rot=(math.radians(90), 0, math.pi), align="CENTER"):
    bpy.ops.object.text_add(location=loc, rotation=rot)
    o = bpy.context.active_object; o.name = name
    o.data.body = s; o.data.size = size; o.data.align_x = align; o.data.materials.append(m); return o

# ------------------------------------------------------------------ Buero
# Tisch: Platte (alten Boden ersetzen)
old = bpy.data.objects.get("Tisch")
if old: bpy.data.objects.remove(old, do_unlink=True)
wood = mat("Holz", (0.30, 0.18, 0.10, 1), 0.45)
box("Tischplatte", (1900, 900, 40), (0, -250, -24), wood)
wall = mat("Wand", (0.32, 0.36, 0.40, 1), 0.9)
box("Wand", (3600, 40, 1800), (0, -760, 800), wall)
floor = mat("Boden", (0.10, 0.10, 0.12, 1), 0.8)
box("Bodenplatte", (4000, 3000, 20), (0, -300, -700), floor)

# Monitor mit Code-"Textur" (prozedural: Streifen)
bezel = mat("Rahmen", (0.02, 0.02, 0.025, 1), 0.4)
box("Monitor_Rahmen", (720, 28, 420), (-60, -470, 215), bezel)
cyl("Monitor_Fuss", 18, 170, (-60, -470, 70), bezel, rot=(0, 0, 0))
box("Monitor_Standfuss", (260, 150, 8), (-60, -470, 0), bezel)
scr = bpy.data.materials.new("Monitor_Schirm"); scr.use_nodes = True
nt = scr.node_tree; nt.nodes.clear()
out = nt.nodes.new("ShaderNodeOutputMaterial"); em = nt.nodes.new("ShaderNodeEmission")
em.inputs["Strength"].default_value = 1.4
coord = nt.nodes.new("ShaderNodeTexCoord")
wave = nt.nodes.new("ShaderNodeTexBrick")           # Ziegel = zeilenweise "Code"
wave.inputs["Scale"].default_value = 6; wave.inputs["Mortar Size"].default_value = 0.35
wave.inputs["Color1"].default_value = (0.1, 0.9, 0.35, 1); wave.inputs["Color2"].default_value = (0.1, 0.55, 0.9, 1)
wave.inputs["Mortar"].default_value = (0.02, 0.04, 0.06, 1); wave.offset = 0.5
sep = nt.nodes.new("ShaderNodeSeparateXYZ"); comb = nt.nodes.new("ShaderNodeCombineXYZ")
nt.links.new(coord.outputs["Generated"], sep.inputs["Vector"])
nt.links.new(sep.outputs["X"], comb.inputs["X"]); nt.links.new(sep.outputs["Z"], comb.inputs["Y"])
nt.links.new(comb.outputs["Vector"], wave.inputs["Vector"])
nt.links.new(wave.outputs["Color"], em.inputs["Color"]); nt.links.new(em.outputs["Emission"], out.inputs["Surface"])
sch = box("Monitor_Schirm", (680, 2, 380), (-60, -454, 215), mat("Schirm_dunkel", (0.01, 0.02, 0.03, 1), 0.3, emit=(0.02, 0.05, 0.08, 1), strength=1.0))
import random
random.seed(7)
cols_ = [(0.2, 1.0, 0.45, 1), (0.3, 0.7, 1.0, 1), (1.0, 0.75, 0.3, 1), (0.9, 0.4, 0.8, 1)]
for r in range(17):
    ind = (r % 4) * 30 if r % 5 else 0
    w = random.choice([140, 220, 300, 380, 450])
    c = random.choice(cols_)
    box(f"Code_{r}", (w, 1, 10), (-60 - 330 + ind + w / 2, -452, 215 + 170 - r * 21),
        mat(f"Code{r}", (0.0, 0.0, 0.0, 1), 0.5, emit=c, strength=2.5))

# Tastatur, Maus
box("Tastatur", (400, 130, 14), (-60, -250, 3), mat("Tastatur", (0.05, 0.05, 0.06, 1), 0.5))
box("Maus", (60, 100, 25), (230, -260, 8), mat("Maus", (0.05, 0.05, 0.06, 1), 0.5))

# Tasse "Okayest"
white = mat("Tasse", (0.9, 0.9, 0.85, 1), 0.3)
cyl("Tasse", 45, 100, (-420, -220, 50), white)
cyl("Kaffee", 40, 2, (-420, -220, 96), mat("Kaffee", (0.08, 0.04, 0.02, 1), 0.2))
tt = text("Tasse_Text", "WORLD'S\nOKAYEST\nENGINEER", (-420, -220 + 46, 55), 13, mat("Tinte", (0.1, 0.1, 0.5, 1), 0.5))
tt.rotation_euler = (math.radians(90), 0, math.pi)

# Quietscheente (Debugging)
yel = mat("Ente", (1.0, 0.8, 0.0, 1), 0.3)
sph("Ente_Koerper", 38, (330, -120, 36), yel, scale=(1, 1.3, 0.9))
sph("Ente_Kopf", 24, (330, -90, 85), yel)
box("Ente_Schnabel", (22, 18, 8), (330, -66, 82), mat("Schnabel", (1, 0.4, 0, 1), 0.4))
for sx in (-1, 1): sph("Ente_Auge", 3.5, (330 + sx * 11, -72, 92), mat("Auge", (0.02, 0.02, 0.02, 1), 0.2))
text("Ente_Schild", "DEBUGGING PARTNER", (330, -60, 0.5), 11, mat("Tinte2", (0.9, 0.9, 0.9, 1), 0.6), rot=(0, 0, math.pi))

# Haftnotizen
for i, (s, c, loc, rz) in enumerate([("TODO: Headset-\nstaender", (1, 0.9, 0.3, 1), (-390, -447, 330), 4),
                                     ("works on my\nmachine", (1, 0.55, 0.7, 1), (-420, -447, 250), -3),
                                     ("coffee.exe\nnot found", (0.5, 0.9, 0.6, 1), (300, -447, 360), 6)]):
    n = box(f"Notiz_{i}", (95, 1, 95), loc, mat(f"Notiz{i}", c, 0.9), rot=(0, 0, 0)); n.rotation_euler = (0, math.radians(rz), 0)
    text(f"Notiz_Text_{i}", s, (loc[0], loc[1] + 2, loc[2] + 12), 14, mat(f"NTinte{i}", (0.1, 0.1, 0.1, 1), 0.7), rot=(math.radians(90), math.radians(rz), math.pi))

# Poster an der Wand
box("Poster", (520, 2, 340), (700, -738, 420), mat("Poster", (0.9, 0.88, 0.8, 1), 0.9))
text("Poster_Text", "KEEP CALM\nAND BLAME\nTHE FIRMWARE", (700, -735, 500), 55, mat("PTinte", (0.6, 0.05, 0.05, 1), 0.7))

# Pflanze
cyl("Topf", 55, 90, (650, -520, 45), mat("Topf", (0.6, 0.3, 0.2, 1), 0.7))
for k in range(7):
    a = k * 0.9
    sph("Blatt", 45, (650 + 50 * math.cos(a) * (k % 3) / 2, -520 + 40 * math.sin(a), 150 + 25 * (k % 3)),
        mat("Blatt", (0.1, 0.45, 0.15, 1), 0.6), scale=(0.8, 0.8, 1.6))

# ------------------------------------------------------------------ Licht
for o in [o for o in bpy.data.objects if o.type == "LIGHT" and o.name in ("Sonne", "Fuelllicht")]:
    bpy.data.objects.remove(o, do_unlink=True)
world = sc.world.node_tree.nodes["Background"]
world.inputs["Color"].default_value = (0.05, 0.06, 0.08, 1); world.inputs["Strength"].default_value = 0.8
key = bpy.data.objects.new("Schreibtischlampe", bpy.data.lights.new("Lampe", "SPOT")); sc.collection.objects.link(key)
key.data.energy = 6.0e6; key.data.spot_size = math.radians(70); key.data.spot_blend = 0.8
key.data.color = (1.0, 0.85, 0.65); key.data.shadow_soft_size = 60
key.location = (-380, 300, 700); key.rotation_euler = (Vector((0, 0, 100)) - key.location).to_track_quat("-Z", "Y").to_euler()
rim = bpy.data.objects.new("Randlicht", bpy.data.lights.new("Rand", "AREA")); sc.collection.objects.link(rim)
rim.data.energy = 1.5e6; rim.data.size = 500; rim.data.color = (0.6, 0.75, 1.0)
rim.location = (500, -300, 500); rim.rotation_euler = (Vector((0, 0, 150)) - rim.location).to_track_quat("-Z", "Y").to_euler()
mon = bpy.data.objects.new("Monitorlicht", bpy.data.lights.new("Mon", "AREA")); sc.collection.objects.link(mon)
mon.data.energy = 8.0e5; mon.data.size = 600; mon.data.color = (0.5, 0.8, 1.0)
mon.location = (-60, -380, 230)
mon.rotation_euler = (math.radians(90), 0, 0)

# ------------------------------------------------------------------ Montage-Animation
N = FPS * SECS
stand = [o for o in bpy.data.objects if o.type in ("MESH", "LIGHT") and o.parent is None and
         (o.users_collection and o.users_collection[0].name in ("Tragteile", "Inlays", "Elektronik", "LEDs"))]
dreh = bpy.data.objects.new("Dreh", None); sc.collection.objects.link(dreh); dreh.location = (0, 12, 0)
for o in stand:
    mw = o.matrix_world.copy(); o.parent = dreh; o.matrix_parent_inverse = dreh.matrix_world.inverted(); o.matrix_world = mw
dreh.rotation_euler = (0, 0, 0); dreh.keyframe_insert("rotation_euler", frame=1)
dreh.rotation_euler = (0, 0, math.radians(360)); dreh.keyframe_insert("rotation_euler", frame=N + 1)
act = dreh.animation_data.action
fcs = act.layers[0].strips[0].channelbags[0].fcurves if hasattr(act, "layers") else act.fcurves
for fc in fcs:
    for kp in fc.keyframe_points: kp.interpolation = "LINEAR"

by = {o.name: o for o in bpy.data.objects}
GROUPS = [
    ("Boden", ["Boden"] + [f"LED_{i:03d}" for i in range(69)]),
    ("Platine, USB-C", ["Platine_v2", "Platine_v2_Bauteile", "Platine_v2_C1_Elko", "Platine_v2_J4_Stecker", "USB_C_Platine", "USB_C_Buchse", "Klima_Deckel", "SHT31_Modul"]),
    ("Leuchtring, Augen, Turm-Inlay", ["Inlay_Leuchtring", "Inlay_Augen_links", "Inlay_Augen_rechts", "Inlay_Turm_hinten"]),
    ("Sockel", ["Sockel"]),
    ("Display, ESP32", ["Display_Gehaeuse", "Display_LCD", "ESP32_C6_Modul", "Display_Deckel", "Display_Bild"]),
    ("Saeule", ["Saeule_B_Rauten"] + [f"LED_{i:03d}" for i in range(69, 93)]),
    ("Saeulen-Inlays", ["Inlay_Saeule_Front", "Inlay_Seite_links", "Inlay_Seite_rechts"]),
    ("ARGB-Blende", ["ARGB_Blende"]),
    ("Auflage", ["Auflage"]),
    ("Druckplatte FSR", ["Druckplatte_FSR"]),
    ("TPU-Fuesse", ["TPU_Fuss_1", "TPU_Fuss_2", "TPU_Fuss_3", "TPU_Fuss_4"]),
]
FLY, GAP, START, DZ = 24, 16, 8, 150.0
schedule = []
used = set()
for k, (gname, names) in enumerate(GROUPS):
    f0 = START + GAP * k
    schedule.append((gname, f0, f0 + FLY))
    for nm in names:
        o = by.get(nm)
        if o is None: print("FEHLT:", nm); continue
        used.add(nm)
        base = o.location.copy()
        if gname == "TPU-Fuesse":
            from mathutils import Vector as V
            cx = sum(v[0] for v in o.bound_box) / 8; cy = sum(v[1] for v in o.bound_box) / 8
            d = V((cx, cy - 12, 0)); d = (d.normalized() * 140.0) if d.length > 1 else V((140, 0, 0))
            off = base + d
        else:
            off = base + Vector((0, 0, DZ))
        o.hide_render = True; o.keyframe_insert("hide_render", frame=max(1, f0 - 1))
        o.hide_render = False; o.keyframe_insert("hide_render", frame=f0)
        o.location = off; o.keyframe_insert("location", frame=f0)
        o.location = base; o.keyframe_insert("location", frame=f0 + FLY)
        o.hide_render = True; o.keyframe_insert("hide_render", frame=1)
        o.hide_render = False
        # vor f0 unsichtbar: Konstant-Interpolation fuer hide_render
        if o.animation_data:
            a2 = o.animation_data.action
            for fc in (a2.layers[0].strips[0].channelbags[0].fcurves if hasattr(a2, "layers") else a2.fcurves):
                if fc.data_path == "hide_render":
                    for kp in fc.keyframe_points: kp.interpolation = "CONSTANT"
rest = [o.name for o in stand if o.name not in used and not o.name.startswith("LED_")]
print("NICHT IN GRUPPEN:", rest)
if mode == "--video":
    os.makedirs(target, exist_ok=True)
    open(os.path.join(target, "schedule.txt"), "w").write(repr(schedule))

# LEDs: dunkel bis alle Teile montiert, dann einschalten + Lauflicht
f_on = START + GAP * (len(GROUPS) - 1) + FLY
leds = [bpy.data.objects.get(f"LED_{i:03d}") for i in range(93)]
for f in range(1, N + 1):
    t = max(0.0, (f - f_on)) / FPS
    ramp = min(1.0, max(0.0, (f - f_on) / 20.0))
    for i, o in enumerate(leds):
        if o is None: continue
        if i < 69: h = (i / 69.0 - 2 * t) % 1.0; v = 1.0
        else: h = ((i - 69) / 24.0 * 0.5 - 2 * t + 0.5) % 1.0; v = 0.5 + 0.5 * math.sin(2 * math.pi * (((i - 69) / 24.0) - 3 * t))
        r, g, b = colorsys.hsv_to_rgb(h, 1.0, v * ramp)
        o.color = (max(r, 0.02), max(g, 0.02), max(b, 0.02), 1.0)
        o.keyframe_insert("color", frame=f)

# Kamera
cam = sc.camera
cam.location = (300, 1050, 300)
cam.rotation_euler = (Vector((0, 0, 190)) - cam.location).to_track_quat("-Z", "Y").to_euler()
cam.data.lens = 35
cam.data.dof.use_dof = True; cam.data.dof.focus_object = dreh; cam.data.dof.aperture_fstop = 8.0

if mode == "--still":
    sc.frame_set(still_frame)
    sc.render.filepath = target; sc.render.image_settings.file_format = "PNG"
    bpy.ops.render.render(write_still=True)
else:
    os.makedirs(target, exist_ok=True)
    sc.render.image_settings.file_format = "PNG"
    sc.render.filepath = os.path.join(target, "f_")
    bpy.ops.render.render(animation=True)
