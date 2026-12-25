"""Rendert die Doku-Bilder des Staenders v2 (bilder/*.png) aus den Montage-STLs in tools/blender/stl.

Aufruf im Repo-Hauptordner:
  blender -b --factory-startup -P docs/hardware/gehaeuse/staender-v2/gen_bilder.py -- tools/blender/stl docs/hardware/gehaeuse/staender-v2/bilder
Danach gen_blueprint.py ausfuehren, wenn sich Masse geaendert haben. Bei neuem CAD-Stand STAND und die Dateinamen anpassen.
"""
import bpy, sys, os, math
from mathutils import Vector, Matrix

STAND = "v89 (24.12.2026)"
argv = sys.argv[sys.argv.index("--") + 1:]
STL, OUT = os.path.abspath(argv[0]), os.path.abspath(argv[1])
os.makedirs(OUT, exist_ok=True)

# ---------------------------------------------------------------- Szene
for o in list(bpy.data.objects):
    bpy.data.objects.remove(o, do_unlink=True)
sc = bpy.context.scene
sc.render.engine = 'BLENDER_WORKBENCH'
sc.render.film_transparent = False
if sc.world is None:
    sc.world = bpy.data.worlds.new("W")
sc.world.color = (1, 1, 1)
sh = sc.display.shading
sh.light = 'STUDIO'
sh.color_type = 'OBJECT'
sh.show_cavity = True
sh.cavity_type = 'WORLD'
sh.show_object_outline = True
sh.object_outline_color = (0.1, 0.1, 0.1)
sh.show_specular_highlight = True
sc.display.render_aa = '8'
img = sc.render.image_settings
img.file_format = 'PNG'
img.color_mode = 'RGB'
img.compression = 100
sc.view_settings.view_transform = 'Standard'
sc.render.dither_intensity = 0.0
sh.show_shadows = False

PLA = (0.22, 0.22, 0.24, 1)
FLUOR = (0.55, 0.95, 0.75, 1)
TPU = (0.35, 0.35, 0.38, 1)
PCB = (0.10, 0.45, 0.20, 1)
PARTS = {
    # name: (Datei, Farbe, Teilename)
    "Druckplatte": ("Druckplatte.stl", PLA, "Druckplatte FSR v2"),
    "Auflage": ("Auflage.stl", PLA, "Kopfhoerer-Auflage v16"),
    "Inlay_Seite_links": ("Inlay_Seite_links.stl", FLUOR, "Seiten-Inlay links (B Rauten)"),
    "Inlay_Seite_rechts": ("Inlay_Seite_rechts.stl", FLUOR, "Seiten-Inlay rechts (B Rauten)"),
    "Diffusor": ("Diffusor.stl", FLUOR, "Saeulen-Streifen vorne (Inlay_Saeule_v3)"),
    "Saeule": ("Saeule.stl", PLA, "Saeule v27 B Rauten"),
    "ESP32_Lid": ("ESP32_Lid_hochkant_v2.stl", PLA, "Deckel Display-Gehaeuse (hochkant)"),
    "Display_Gehaeuse": ("Display_Gehaeuse.stl", (0.05, 0.05, 0.06, 1), "Display ESP32-C6-Touch-LCD-1.9 (Rahmen)"),
    "Display_LCD": ("Display_LCD.stl", (0.10, 0.15, 0.30, 1), "Display-Glas"),
    "ESP32_Modul": ("ESP32_Modul.stl", (0.15, 0.25, 0.55, 1), "ESP32-C6-Board"),
    "Inlay_Turm_hinten": ("Inlay_Turm_hinten.stl", FLUOR, "Inlay Lichtschlitz hinter Display-Turm"),
    "Sockel_oval": ("Sockel_oval.stl", PLA, "Sockel-Schale v30"),
    "Inlay_Augen_links": ("Inlay_Augen_links.stl", FLUOR, "Augen-Inlay links v6"),
    "Inlay_Augen_rechts": ("Inlay_Augen_rechts.stl", FLUOR, "Augen-Inlay rechts v6"),
    "Inlay_Leuchtring": ("Inlay_Leuchtring.stl", FLUOR, "Leuchtring v8 (10 mm)"),
    "USB_C_Buchse": ("USB_C_Buchse_v2.stl", (0.75, 0.75, 0.78, 1), "USB-C-Buchse"),
    "USB_C_Platine": ("USB_C_Platine_v2.stl", PCB, "USB-C-Platine"),
    "PCB2_Platine": ("PCB2_Platine.stl", PCB, "Platine v2 (64 x 52)"),
    "PCB2_Bauteile": ("PCB2_Bauteile.stl", (0.12, 0.12, 0.14, 1), "Bauteile Platine v2 (inkl. INMP441)"),
    "PCB2_C1_Elko": ("PCB2_C1_Elko.stl", (0.15, 0.25, 0.65, 1), "Elko C1 1000 uF"),
    "PCB2_J4_Stecker": ("PCB2_J4_Stecker.stl", (0.9, 0.9, 0.9, 1), "ARGB-Stecker J4"),
    "Klima_Deckel": ("Klima_Deckel.stl", PLA, "Klima-Deckel v8"),
    "SHT31_Modul": ("SHT31_Modul.stl", (0.35, 0.15, 0.50, 1), "SHT31-Modul (optional)"),
    "Boden_Diffusor": ("Boden_Diffusor.stl", PLA, "Bodenplatte v16"),
    "TPU_Fuss": ("TPU_Fuss.stl", TPU, "TPU-Fuss v3 (4x)"),
    "Schraube": ("Schraube_M3x12.stl", (0.75, 0.77, 0.78, 1), "Schraube M3x12 Senkkopf, selbstschneidend (4x)"),
    "ARGB_Blende": ("ARGB_Blende.stl", PLA, "Blende ARGB-Oeffnung (optional)"),
}
OBJ = {}
for key, (f, col, _) in PARTS.items():
    p = os.path.join(STL, f)
    bpy.ops.wm.stl_import(filepath=p)
    o = bpy.context.selected_objects[0]
    o.name = key
    o.color = col
    OBJ[key] = o
# Im CAD ist ein Fuss platziert; die anderen drei sitzen gespiegelt an x = 0 und y = 10 in den Loechern im Boden (x +-55, y 48 / -28)
for src, pre in (("TPU_Fuss", "TPU_Fuss"), ("Schraube", "Schraube")):
  for i, (mx_, my_) in enumerate([(True, False), (False, True), (True, True)], 2):
    key = f"{pre}_{i}"
    o = OBJ[src].copy()
    o.data = o.data.copy()
    o.name = key
    sc.collection.objects.link(o)
    if mx_:
        o.data.transform(Matrix.Scale(-1, 4, (1, 0, 0)))
    if my_:
        o.data.transform(Matrix.Translation((0, 20, 0)) @ Matrix.Scale(-1, 4, (0, 1, 0)))
    if mx_ != my_:
        o.data.flip_normals()
    OBJ[key] = o
    PARTS[key] = PARTS[src]
FEET = ["TPU_Fuss", "TPU_Fuss_2", "TPU_Fuss_3", "TPU_Fuss_4", "Schraube", "Schraube_2", "Schraube_3", "Schraube_4"]
BASE = {k: o.matrix_world.copy() for k, o in OBJ.items()}

def reset():
    for k, o in OBJ.items():
        o.matrix_world = BASE[k].copy()
        o.hide_render = False
        o.color = PARTS[k][1]
        for m in list(o.modifiers):
            o.modifiers.remove(m)
    for o in list(bpy.data.objects):
        if o.name.startswith(("LBL_", "CUT_", "CAM", "LEAD_")):
            bpy.data.objects.remove(o, do_unlink=True)

def show_only(keys):
    for k, o in OBJ.items():
        o.hide_render = k not in keys

def move(key, d):
    OBJ[key].matrix_world = Matrix.Translation(Vector(d)) @ BASE[key]

def corners(o):
    return [o.matrix_world @ Vector(c) for c in o.bound_box]

def camera(direction, target=None, ortho=True, w=1600, h=1200, margin=1.08, scale=None, objs=None):
    sc.render.resolution_x, sc.render.resolution_y = w, h
    sc.render.resolution_percentage = 100
    cd = bpy.data.cameras.new("CAM")
    cd.type = 'ORTHO' if ortho else 'PERSP'
    cd.clip_start, cd.clip_end = 1, 10000
    cam = bpy.data.objects.new("CAM", cd)
    sc.collection.objects.link(cam)
    sc.camera = cam
    vis = objs if objs is not None else [o for o in sc.objects if o.type in ('MESH', 'FONT') and not o.hide_render]
    pts = [p for o in vis for p in corners(o)]
    if target is None:
        mn = Vector([min(p[i] for p in pts) for i in range(3)])
        mx = Vector([max(p[i] for p in pts) for i in range(3)])
        target = (mn + mx) / 2
    target = Vector(target)
    d = Vector(direction).normalized()
    if abs(d.z) > 0.99:
        cam.rotation_euler = (0, 0, 0) if d.z > 0 else (math.pi, 0, 0)
    else:
        cam.rotation_euler = d.to_track_quat('Z', 'Y').to_euler()
    cam.location = target + d * 1500
    bpy.context.view_layer.update()
    if scale is None:
        inv = cam.matrix_world.inverted()
        cs = [inv @ p for p in pts]
        ex = max(abs(c.x) for c in cs) * 2
        ey = max(abs(c.y) for c in cs) * 2
        if w >= h:
            cd.ortho_scale = max(ex, ey * w / h) * margin
        else:
            cd.ortho_scale = max(ey, ex * h / w) * margin
    else:
        cd.ortho_scale = scale
    return cam

def label(text, pos, cam, size=6.0):
    cu = bpy.data.curves.new("LBL_" + text, 'FONT')
    cu.body = text
    cu.size = size
    cu.align_x, cu.align_y = 'CENTER', 'CENTER'
    o = bpy.data.objects.new("LBL_" + text, cu)
    sc.collection.objects.link(o)
    o.location = Vector(pos)
    o.rotation_euler = cam.rotation_euler
    o.color = (0.75, 0.05, 0.05, 1)
    return o

def render(name):
    sc.render.filepath = os.path.join(OUT, name + ".png")
    bpy.ops.render.render(write_still=True)
    print("BILD", name)

ISO = (0.55, 1.0, 0.70)   # vorne = +Y (Display-Seite), von rechts oben

# ---------------------------------------------------------------- a) Explosion gesamt
reset()
EXP = [  # Reihenfolge von oben nach unten, Versatz in mm
    ("Druckplatte", (0, 0, 175)),
    ("Auflage", (0, 0, 120)),
    ("Inlay_Seite_links", (-70, 0, 60)),
    ("Inlay_Seite_rechts", (70, 0, 60)),
    ("Diffusor", (0, 70, 60)),
    ("Saeule", (0, 0, 60)),
    ("ESP32_Lid", (0, 40, 125)),
    ("Display_Gehaeuse", (0, 150, 30)),
    ("Display_LCD", (0, 150, 30)),
    ("ESP32_Modul", (0, 110, 30)),
    ("Inlay_Turm_hinten", (0, 0, 95)),
    ("Sockel_oval", (0, 0, 0)),
    ("Inlay_Augen_links", (-55, 45, 0)),
    ("Inlay_Augen_rechts", (55, 45, 0)),
    ("Inlay_Leuchtring", (0, 0, -45)),
    ("USB_C_Buchse", (125, 20, -70)),
    ("USB_C_Platine", (125, 20, -70)),
    ("SHT31_Modul", (-125, 10, -35)),
    ("Klima_Deckel", (-125, 10, -70)),
    ("PCB2_J4_Stecker", (0, 0, -95)),
    ("PCB2_Bauteile", (0, 0, -95)),
    ("PCB2_C1_Elko", (0, 0, -95)),
    ("PCB2_Platine", (0, 0, -95)),
    ("Boden_Diffusor", (0, 0, -140)),
    ("TPU_Fuss", (0, 0, -180)),
    ("ARGB_Blende", (0, -70, 0)),
]
for k, d in EXP:
    move(k, d)
show_only([k for k, _ in EXP])
cam = camera(ISO, w=1600, h=2000, margin=1.0)
NUM =["Druckplatte", "Auflage", "Inlay_Seite_links", "Inlay_Seite_rechts", "Diffusor", "Saeule", "ESP32_Lid",
       "Display_Gehaeuse", "ESP32_Modul", "Inlay_Turm_hinten", "Sockel_oval", "Inlay_Augen_links", "Inlay_Augen_rechts",
       "Inlay_Leuchtring", "USB_C_Platine", "PCB2_Platine", "Boden_Diffusor", "TPU_Fuss", "ARGB_Blende", "Klima_Deckel"]
# Nummern rechts in einer Spalte, mit Fuehrungslinie zum Teil (in Kamera-Koordinaten gerechnet)
M = cam.matrix_world.copy()
inv = M.inverted()
allc = [inv @ p for k, _ in EXP for p in corners(OBJ[k])]
col_x = max(c.x for c in allc) + 25
items = []
for k in NUM:
    cs = [inv @ p for p in corners(OBJ[k])]
    cx = sum(c.x for c in cs) / 8
    cy = sum(c.y for c in cs) / 8
    if k == "Inlay_Leuchtring":            # Ring ist in der Mitte leer: vorderen Punkt nehmen
        v = min((inv @ (OBJ[k].matrix_world @ q.co) for q in OBJ[k].data.vertices), key=lambda c: c.y)
        cx, cy = v.x, v.y + 5
    if k == "Diffusor":                    # oberes Ende nehmen, unten verdeckt ihn der Deckel
        vs = [inv @ (OBJ[k].matrix_world @ q.co) for q in OBJ[k].data.vertices]
        cy = max(c.y for c in vs) - 25
        band = [c.x for c in vs if abs(c.y - cy) < 8]
        cx = (min(band) + max(band)) / 2
    cz = max(c.z for c in cs) + 5          # Linie vor dem Teil
    items.append([k, cx, cy, cz])
items.sort(key=lambda t: -t[2])           # von oben nach unten
gap = 15.0
ys = []
for t in items:
    y = t[2]
    if ys and y > ys[-1] - gap:
        y = ys[-1] - gap
    ys.append(y)
leg = []
def leader(a, b, name):
    cu = bpy.data.curves.new(name, 'CURVE')
    cu.dimensions = '3D'
    cu.bevel_depth = 0.35
    sp = cu.splines.new('POLY')
    sp.points.add(1)
    sp.points[0].co = (*a, 1)
    sp.points[1].co = (*b, 1)
    o = bpy.data.objects.new(name, cu)
    sc.collection.objects.link(o)
    o.color = (0.6, 0.6, 0.6, 1)
    return o
num = {k: i for i, k in enumerate(NUM, 1)}
for t, y in zip(items, ys):
    k, cx, cy, cz = t
    i = num[k]
    a = M @ Vector((cx, cy, cz))
    b = M @ Vector((col_x - 8, y, cz))
    leader(a, b, f"LEAD_{i}")
    label(str(i), M @ Vector((col_x, y, cz)), cam, size=10)
leg = sorted(((num[k], k) for k in NUM))
for o in list(bpy.data.objects):
    if o.name.startswith("CAM"):
        bpy.data.objects.remove(o, do_unlink=True)
cam = camera(ISO, w=1600, h=2000, margin=1.06,
             objs=[o for o in sc.objects if o.type in ('MESH', 'FONT', 'CURVE') and not o.hide_render])
for o in sc.objects:
    if o.name.startswith("LBL_"):
        o.rotation_euler = cam.rotation_euler
render("explosion_gesamt")
with open(os.path.join(OUT, "explosion_gesamt_legende.txt"), "w", encoding="utf-8") as fh:
    fh.write(f"Explosionsansicht Staender v2, Stand Gesamtansicht {STAND}, Variante B \"Rauten\"\n")
    fh.write("Nr | Teil | Druckdatei bzw. Herkunft\n")
    files = {"Druckplatte": "Druckplatte_FSR_v2.stl", "Auflage": "Auflage_v16.stl", "Inlay_Seite_links": "Inlay_Seite_B_links.stl",
             "Inlay_Seite_rechts": "Inlay_Seite_B_rechts.stl", "Diffusor": "Inlay_Saeule_v3.stl", "Saeule": "Saeule_v27_B_Rauten.stl",
             "ESP32_Lid": "ESP32_Lid_hochkant_v2.stl", "Display_Gehaeuse": "Kaufteil Waveshare ESP32-C6-Touch-LCD-1.9 (Display)",
             "ESP32_Modul": "Kaufteil ESP32-C6-Board (Teil des Displaymoduls)", "Inlay_Turm_hinten": "Inlay_Turm_hinten_v3.stl",
             "Sockel_oval": "Sockel_oval_v30.stl", "Inlay_Augen_links": "Inlay_Augen_links_v6.stl", "Inlay_Augen_rechts": "Inlay_Augen_rechts_v6.stl",
             "Inlay_Leuchtring": "Inlay_Leuchtring_v8.stl", "USB_C_Platine": "Kaufteil USB-C-Buchsenplatine 20 x 14",
             "PCB2_Platine": "Platine v2 (64 x 52, mit Bauteilen, Elko, INMP441, ARGB-Stecker)", "Boden_Diffusor": "Boden_v16.stl",
             "TPU_Fuss": "TPU_Fuss_v3_4x.stl (4 Stueck, Bild zeigt 1), dazu 4 Schrauben M3x12",
             "ARGB_Blende": "ARGB_Blende_v1.stl", "Klima_Deckel": "Klima_Deckel_v8.stl"}
    for i, k in leg:
        fh.write(f"{i} | {PARTS[k][2]} | {files[k]}\n")

# ---------------------------------------------------------------- b) Explosion Sockel-Innenleben
reset()
SOCK = [
    ("ESP32_Lid", (0, 30, 150)),
    ("Display_Gehaeuse", (0, 120, 60)),
    ("Display_LCD", (0, 120, 60)),
    ("ESP32_Modul", (0, 80, 60)),
    ("Inlay_Turm_hinten", (0, 0, 110)),
    ("Sockel_oval", (0, 0, 40)),
    ("USB_C_Buchse", (115, 20, -15)),
    ("USB_C_Platine", (115, 20, -15)),
    ("SHT31_Modul", (-125, 10, 0)),
    ("Klima_Deckel", (-125, 10, -30)),
    ("PCB2_J4_Stecker", (0, 0, -45)),
    ("PCB2_Bauteile", (0, 0, -45)),
    ("PCB2_C1_Elko", (0, 0, -45)),
    ("PCB2_Platine", (0, 0, -45)),
    ("Boden_Diffusor", (0, 0, -85)),
]
for k, d in SOCK:
    move(k, d)
show_only([k for k, _ in SOCK])
camera(ISO, w=1600, h=1500, margin=1.08)
render("explosion_sockel")

# ---------------------------------------------------------------- c) Montageschritte
HL = (1.0, 0.45, 0.05, 1)
def TURM(d):                               # Versatz entlang der Turmachse
    return (0, -d * math.sin(math.radians(20)), d * math.cos(math.radians(20)))
SCHALE = ["ESP32_Modul", "Display_Gehaeuse", "Display_LCD", "ESP32_Lid",
          "Inlay_Augen_links", "Inlay_Augen_rechts", "Inlay_Turm_hinten", "Klima_Deckel", "SHT31_Modul"]
STEPS = [
    ("schritt_1_boden_platine", ["Boden_Diffusor"], {"PCB2_Platine": (0, 0, 35), "PCB2_Bauteile": (0, 0, 35), "PCB2_C1_Elko": (0, 0, 35), "PCB2_J4_Stecker": (0, 0, 35),
      "USB_C_Platine": (0, -45, 0), "USB_C_Buchse": (0, -45, 0)}),
    # Display und Deckel gehen von oben in den 20 Grad geneigten Turm
    ("schritt_2_esp", ["Sockel_oval"],
     {"ESP32_Modul": TURM(75), "Display_Gehaeuse": TURM(75), "Display_LCD": TURM(75), "ESP32_Lid": TURM(95)}),
    # Bild zu Schritt 6 der Anleitung: die fertig bestueckte Schale mit Saeule kommt auf den Boden
    ("schritt_3_sockel_boden", ["Boden_Diffusor", "PCB2_Platine", "PCB2_Bauteile", "PCB2_C1_Elko", "PCB2_J4_Stecker", "Inlay_Leuchtring", "USB_C_Platine", "USB_C_Buchse"],
     {k: (0, 0, 60) for k in ["Sockel_oval"] + SCHALE + ["Saeule", "Diffusor", "Inlay_Seite_links", "Inlay_Seite_rechts"]}),
    ("schritt_4_saeule", ["Sockel_oval"] + SCHALE,
     {"Saeule": (0, 0, 50), "Diffusor": (0, 0, 50), "Inlay_Seite_links": (0, 0, 50), "Inlay_Seite_rechts": (0, 0, 50)}),
    ("schritt_5_inlays", ["Boden_Diffusor", "Sockel_oval", "ESP32_Lid", "Display_Gehaeuse", "Display_LCD", "Saeule", "Diffusor"],
     {"Inlay_Seite_links": (-35, 0, 0), "Inlay_Seite_rechts": (35, 0, 0), "Inlay_Augen_links": (-25, 20, 0),
      "Inlay_Augen_rechts": (25, 20, 0), "Inlay_Leuchtring": (0, 0, -25), "Inlay_Turm_hinten": (0, 0, 45)}),
    ("schritt_6_auflage_fsr", ["Boden_Diffusor", "Sockel_oval", "ESP32_Lid", "Display_Gehaeuse", "Display_LCD", "Saeule", "Diffusor",
                               "Inlay_Seite_links", "Inlay_Seite_rechts", "Inlay_Augen_links", "Inlay_Augen_rechts", "Inlay_Leuchtring", "Inlay_Turm_hinten"],
     {"Auflage": (0, 0, 40), "Druckplatte": (0, 0, 70)}),
    ("schritt_7_fuesse", ["Boden_Diffusor", "Sockel_oval", "ESP32_Lid", "Display_Gehaeuse", "Display_LCD", "Saeule", "Diffusor",
                          "Inlay_Seite_links", "Inlay_Seite_rechts", "Inlay_Augen_links", "Inlay_Augen_rechts", "Inlay_Leuchtring",
                          "Inlay_Turm_hinten", "Auflage", "Druckplatte"],
     {k: (0, 0, -25) for k in FEET}),
]
for name, base, new in STEPS:
    reset()
    show_only(base + list(new))
    for k, d in new.items():
        move(k, d)
        if not (name == "schritt_3_sockel_boden" and k != "Sockel_oval"):   # dort nur die Schale hervorheben
            OBJ[k].color = HL
    direction = (0.55, 1.0, -0.55) if name.endswith("fuesse") else ISO
    camera(direction, w=1600, h=1400, margin=1.08)
    render(name)

# ---------------------------------------------------------------- d) Schnitte
def cut(keys, plane_axis, value, keep_negative=True):
    size = 2000
    bpy.ops.mesh.primitive_cube_add(size=1)
    cube = bpy.context.active_object
    cube.name = "CUT_box"
    loc = [0, 0, 0]
    sc_ = [size, size, size]
    i = "xyz".index(plane_axis)
    loc[i] = value + (size / 2 if keep_negative else -size / 2)
    cube.location = loc
    cube.scale = sc_
    cube.hide_render = True
    for k in keys:
        m = OBJ[k].modifiers.new("cut", 'BOOLEAN')
        m.operation = 'DIFFERENCE'
        m.object = cube
        m.solver = 'EXACT'

reset()
keys = ["Sockel_oval", "Boden_Diffusor", "PCB2_Platine", "PCB2_Bauteile", "PCB2_C1_Elko"]
show_only(keys)
cut(keys, "y", 22.69)
OBJ["Sockel_oval"].color = (0.62, 0.62, 0.66, 1)
OBJ["Boden_Diffusor"].color = (0.45, 0.45, 0.48, 1)
OBJ["PCB2_Bauteile"].color = HL
camera((0, 1, 0), target=(17.04, 22.69, 17.0), w=1600, h=1200, scale=46.0)
render("schnitt_mikro_kragen")

reset()
keys = ["Auflage", "Druckplatte", "Saeule"]
show_only(keys)
cut(keys, "x", 0.03)                      # nicht genau auf der Symmetrieebene (Netzkanten stoeren den Boolean)
OBJ["Auflage"].color = (0.62, 0.62, 0.66, 1)
OBJ["Saeule"].color = (0.40, 0.40, 0.43, 1)
OBJ["Druckplatte"].color = HL
camera((1, 0, 0), target=(0.0, 50.0, 246.0), w=1600, h=1200, scale=80.0)
render("schnitt_bajonett_auflage")

# ---------------------------------------------------------------- e) Orthografische Ansichten
reset()
ALL = [k for k in OBJ]
show_only(ALL)
for eng in ('BLENDER_EEVEE', 'BLENDER_EEVEE_NEXT'):
    try:
        sc.render.engine = eng
        break
    except Exception:
        pass
wmat = bpy.data.materials.new("WEISS")
wmat.use_nodes = True
nt = wmat.node_tree
for n in list(nt.nodes):
    nt.nodes.remove(n)
em = nt.nodes.new('ShaderNodeEmission'); em.inputs[0].default_value = (1, 1, 1, 1); em.inputs[1].default_value = 1.0
out = nt.nodes.new('ShaderNodeOutputMaterial'); nt.links.new(em.outputs[0], out.inputs[0])
for o in OBJ.values():
    o.data.materials.clear(); o.data.materials.append(wmat)
sc.world.use_nodes = True
wn = sc.world.node_tree
bg = [n for n in wn.nodes if n.type == 'BACKGROUND']
if not bg:
    bg = [wn.nodes.new('ShaderNodeBackground')]
    wo = [n for n in wn.nodes if n.type == 'OUTPUT_WORLD'] or [wn.nodes.new('ShaderNodeOutputWorld')]
    wn.links.new(bg[0].outputs[0], wo[0].inputs[0])
bg[0].inputs[0].default_value = (1, 1, 1, 1)
bg[0].inputs[1].default_value = 1.0
sc.render.use_freestyle = True
sc.render.line_thickness_mode = 'ABSOLUTE'
sc.render.line_thickness = 1.3
vl = bpy.context.view_layer
vl.use_freestyle = True
fs = vl.freestyle_settings
fs.crease_angle = math.radians(140)
ls = fs.linesets[0] if len(fs.linesets) else fs.linesets.new("L")
ls.select_by_visibility = True
ls.visibility = 'VISIBLE'
ls.select_by_edge_types = True
ls.select_silhouette = True
ls.select_border = True
ls.select_crease = True
ls.linestyle.color = (0, 0, 0)
ls.linestyle.thickness = 1.3
SCALE = 400.0  # mm ueber die Bildbreite -> 1600 px / 400 mm = 4 px/mm
pts = [p for o in OBJ.values() for p in corners(o)]
mn = Vector([min(p[i] for p in pts) for i in range(3)])
mx = Vector([max(p[i] for p in pts) for i in range(3)])
ctr = (mn + mx) / 2
notes = [f"Orthografische Ansichten, Stand Gesamtansicht {STAND}. Massstab: 1600 px = {SCALE:.0f} mm -> 4,0 px/mm (0,25 mm/px).",
         f"Baugruppe (Bounding Box, mm): x {mn.x:.1f}..{mx.x:.1f}, y {mn.y:.1f}..{mx.y:.1f}, z {mn.z:.1f}..{mx.z:.1f}",
         "Bildmitte = Mitte der Bounding Box. Vorne = +Y (Display-Seite)."]
VIEWS = [("ansicht_vorne", (0, 1, 0), 1600, 1300, "Blick von vorne (Kamera bei +Y)"),
         ("ansicht_seite", (1, 0, 0), 1600, 1300, "Blick von rechts (Kamera bei +X)"),
         ("ansicht_oben", (0, 0, 1), 1600, 1000, "Blick von oben"),
         ("ansicht_unten", (0, 0, -1), 1600, 1000, "Blick von unten")]
def axname(v):
    i = max(range(3), key=lambda j: abs(v[j]))
    return ("+" if v[i] > 0 else "-") + "xyz"[i]
for name, d, w, h, txt in VIEWS:
    for o in list(bpy.data.objects):
        if o.name.startswith("CAM"):
            bpy.data.objects.remove(o, do_unlink=True)
    cam = camera(d, target=ctr, w=w, h=h, scale=SCALE)
    render(name)
    R = cam.matrix_world.to_3x3()
    rgt, upv = R @ Vector((1, 0, 0)), R @ Vector((0, 1, 0))
    notes.append(f"{name}.png ({w} x {h} px): {txt}; Bild nach rechts = Welt {axname(rgt)}, Bild nach oben = Welt {axname(upv)}; "
                 f"Bildmitte = Welt ({ctr.x:.2f}, {ctr.y:.2f}, {ctr.z:.2f})")
with open(os.path.join(OUT, "ansichten_massstab.txt"), "w", encoding="utf-8") as fh:
    fh.write("\n".join(notes) + "\n")
print("FERTIG")
