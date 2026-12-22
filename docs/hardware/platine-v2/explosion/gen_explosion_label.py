"""Explosionsansicht der Platine v2 (Teil 2 von 2): Nummern, Fuehrungslinien und Legende auf das Rohbild setzen.

Aufruf im Repo-Hauptordner (pip install pillow):
  python docs/hardware/platine-v2/explosion/gen_explosion_label.py <Arbeitsordner> docs/images/explosion/platine_v2_explosion.png
<Arbeitsordner> enthaelt rohbild.png und anker.json aus gen_explosion_render.py.
"""
import sys, os, json
from PIL import Image, ImageDraw, ImageFont

work, out = sys.argv[1], sys.argv[2]
img = Image.open(os.path.join(work, "rohbild.png")).convert("RGB")
anker = json.load(open(os.path.join(work, "anker.json")))

LEGENDE = [
    ("01_Platine", "Platine v2 64 × 52 mm (nur einseitig bestückt)"),
    ("02_U1_Fassung", "DIP-14-Fassung für U1"),
    ("03_U1_IC", "U1 74AHCT125 (DIP-14), Pegelwandler"),
    ("04_Widerstaende", "R1 330 Ω, R3 1 kΩ, R4 2 kΩ, R5 22 kΩ"),
    ("05_Folienkondensatoren", "C2 / C3 100 nF"),
    ("06_Dioden", "D1 1N5819, D2 TVS SA5.0A"),
    ("07_F1", "F1 Polyfuse RGEF400 (4 A halten)"),
    ("08_C1", "C1 1000 µF Elko (vor D1)"),
    ("09_C4", "C4 1000 µF Elko, liegend (an VESP)"),
    ("10_J1", "J1 USB-Eingang (Litze)"),
    ("11_J5_FSR", "J5 FSR-Sensor"),
    ("12_J6_Leisten", "J6 2 × Stiftleiste 1×3 für INMP441"),
    ("13_INMP441", "INMP441-Mikrofonmodul"),
    ("14_J4_ARGB", "J4 ARGB-Stiftleiste 90°"),
    ("15_J4_Stecker", "ARGB-Stecker vom Mainboard"),
    ("16_J7", "J7 Stiftleiste 1×10, 90° (zum ESP)"),
    ("17_J7_Dupont", "Dupont-Buchsenleiste zum ESP"),
    ("18_J8", "J8 Stiftleiste 1×4 (SHT31, optional)"),
    ("19_J8_Dupont", "Dupont-Stecker zum SHT31-Modul"),
    ("20_J9", "J9 SDA / SCL (Pads, optional)"),
    ("21_LED", "Anschluss LED-Streifen (5 V, GND, Daten)"),
]
BLUE = (0, 112, 224)
def font(size, bold=False):
    for f in (("segoeuib.ttf" if bold else "segoeui.ttf"), ("arialbd.ttf" if bold else "arial.ttf"), "DejaVuSans.ttf"):
        try: return ImageFont.truetype(f, size)
        except OSError: pass
    return ImageFont.load_default()

W, H = 2350, 1240
canvas = Image.new("RGB", (W, H), "white")
SC = 0.92
img = img.resize((int(img.width * SC), int(img.height * SC)), Image.LANCZOS)
anker = {k: [v[0] * SC, v[1] * SC] for k, v in anker.items()}
IX, IY = 40, 150              # Rohbild links, unter dem Titel
canvas.paste(img, (IX, IY))
d = ImageDraw.Draw(canvas)
d.text((40, 30), "Platine v2 · Explosionszeichnung", font=font(46, True), fill=(20, 20, 20))
d.text((40, 92), "Bauteile, Stiftleisten und Stecker, Stand 21.12.2026 (aus dem CAD-Modell)", font=font(24), fill=(110, 110, 110))

num = {k: i for i, (k, _) in enumerate(LEGENDE, 1)}
pts = {k: (IX + v[0], IY + v[1]) for k, v in anker.items()}
mid = IX + img.width / 2
left = sorted([k for k in pts if pts[k][0] < mid], key=lambda k: pts[k][1])
right = sorted([k for k in pts if pts[k][0] >= mid], key=lambda k: pts[k][1])
def spread(keys, x):
    ys = []
    for k in keys:
        y = pts[k][1]
        if ys and y < ys[-1] + 52: y = ys[-1] + 52
        ys.append(y)
    # nach oben schieben, wenn unten zu wenig Platz ist
    over = ys[-1] - (H - 60) if ys else 0
    if over > 0: ys = [y - over for y in ys]
    return {k: (x, y) for k, y in zip(keys, ys)}
pos = {}
pos.update(spread(left, 150))
pos.update(spread(right, IX + img.width - 70))
for k, (x, y) in pos.items():
    a = pts[k]
    d.line([a, (x, y)], fill=BLUE, width=3)
    d.ellipse([a[0] - 6, a[1] - 6, a[0] + 6, a[1] + 6], fill=BLUE)
for k, (x, y) in pos.items():
    r = 22
    d.ellipse([x - r, y - r, x + r, y + r], fill="white", outline=BLUE, width=4)
    t = str(num[k]); f = font(26, True)
    w = d.textlength(t, font=f)
    d.text((x - w / 2, y - 16), t, font=f, fill=BLUE)
# Legende rechts
LX = IX + img.width + 20
y = 150
for k, text in LEGENDE:
    r = 20
    d.ellipse([LX, y - r + 18, LX + 2 * r, y + r + 18], fill="white", outline=BLUE, width=3)
    t = str(num[k]); f = font(23, True); w = d.textlength(t, font=f)
    d.text((LX + r - w / 2, y + 18 - 14), t, font=f, fill=BLUE)
    d.text((LX + 2 * r + 16, y + 2), text, font=font(24), fill=(25, 25, 25))
    y += 46
d.text((W - 430, H - 40), "(C) 2026 Matthias Steis · CC BY-NC-SA 4.0", font=font(20), fill=(140, 140, 140))
os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
canvas.save(out, optimize=True)
print("geschrieben:", out)
