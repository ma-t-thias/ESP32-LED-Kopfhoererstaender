"""Einzelbilder (PNG) aus video_turntable.py / video_montage.py zu einem MP4 zusammensetzen.

Aufruf:
    python encode_video.py FRAMES_ORDNER OUT.mp4 [--fps 25] [--captions]

--captions  blendet bei video_montage.py die Schritt-Beschriftung ein (liest FRAMES_ORDNER/schedule.txt).
Benoetigt: Pillow (nur fuer --captions) und ffmpeg (im PATH oder per `pip install imageio-ffmpeg`).
Blender 5.x in dieser Installation hat keinen FFMPEG-Ausgang, daher der Umweg ueber PNG + ffmpeg.
"""
import argparse, ast, glob, os, shutil, subprocess, sys, tempfile

NAMES = {"Boden": "Bodenplatte + LED-Ring", "Platine, USB-C": "Platine v2 + USB-C",
         "Leuchtring, Augen, Turm-Inlay": "Leuchtring + Inlays", "Sockel": "Sockel-Schale",
         "Display, ESP32": "Display + ESP32-C6", "Saeule": "Säule + LED-Streifen",
         "Saeulen-Inlays": "Säulen-Inlays", "ARGB-Blende": "ARGB-Blende",
         "Auflage": "Kopfhörer-Auflage", "Druckplatte FSR": "Druckplatte (FSR-Sensor)", "TPU-Fuesse": "TPU-Füße"}


def ffmpeg_exe():
    exe = shutil.which("ffmpeg")
    if exe: return exe
    try:
        import imageio_ffmpeg
        return imageio_ffmpeg.get_ffmpeg_exe()
    except ImportError:
        sys.exit("ffmpeg nicht gefunden: ffmpeg installieren oder `pip install imageio-ffmpeg`")


def add_captions(frames, outdir, sched):
    from PIL import Image, ImageDraw, ImageFont
    def font(names, size):
        for n in names:
            try: return ImageFont.truetype(n, size)
            except OSError: pass
        return ImageFont.load_default()
    f = font(["segoeuib.ttf", "arialbd.ttf", "DejaVuSans-Bold.ttf"], 34)
    total = len(sched)
    for i, p in enumerate(frames, start=1):
        im = Image.open(p).convert("RGB"); d = ImageDraw.Draw(im, "RGBA")
        cur = None
        for k, (g, a, b) in enumerate(sched):
            if i >= a: cur = (k + 1, g)
        txt = f"Schritt {cur[0]}/{total}: {NAMES.get(cur[1], cur[1])}" if cur else "Montage LED-Kopfhörerständer"
        if i > sched[-1][2] + 10: txt = "Fertig: LED-Kopfhörerständer"
        w = d.textlength(txt, font=f)
        y = im.height - 80
        d.rounded_rectangle((30, y - 8, 30 + w + 36, y + 46), radius=14, fill=(0, 0, 0, 150))
        d.text((48, y), txt, font=f, fill=(255, 255, 255, 255))
        im.save(os.path.join(outdir, f"f_{i:04d}.png"))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("frames"); ap.add_argument("out")
    ap.add_argument("--fps", type=int, default=25); ap.add_argument("--captions", action="store_true")
    a = ap.parse_args()
    frames = sorted(glob.glob(os.path.join(a.frames, "f_*.png")))
    if not frames: sys.exit("keine Bilder f_*.png in " + a.frames)
    src = a.frames
    if a.captions:
        sp = os.path.join(a.frames, "schedule.txt")
        if not os.path.exists(sp): sys.exit("schedule.txt fehlt (nur bei video_montage.py)")
        src = tempfile.mkdtemp(prefix="staender_cap_")
        add_captions(frames, src, ast.literal_eval(open(sp).read()))
    subprocess.check_call([ffmpeg_exe(), "-y", "-loglevel", "error", "-framerate", str(a.fps), "-i",
                           os.path.join(src, "f_%04d.png"), "-c:v", "libx264", "-pix_fmt", "yuv420p",
                           "-crf", "20", "-movflags", "+faststart", a.out])
    print("fertig:", a.out)


if __name__ == "__main__":
    main()
