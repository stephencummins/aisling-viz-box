#!/usr/bin/env python3
"""Makes desk_art.c: the desk backgrounds (256 colours each) and each look's three typefaces.

    python3 desk/make_assets.py          (from viz-test32; needs Pillow and Google Chrome)

bg.html is photographed in Chrome and cut into 480 x 320 panels. The faces are the OFL fonts in desk/fonts,
drawn here at the sizes the page uses: 16 levels of cover a pixel, packed two pixels to a byte.
"""
import os, subprocess, sys, tempfile
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
CHROME = "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome"
W, H = 480, 320
TEXT = [chr(c) for c in range(32, 127)] + ["°", "·"]   # the box's codes 32..126, then 127 degree, 128 middle dot
CLOCK = [chr(c) for c in range(0x2d, 0x3b)]   # - . / 0-9 : (the dash for a clock not yet set)
# name, dither, then (file, weight or None, pixels, smooth) for the clock, the big and the small face
LOOKS = [
    ("eighties", False, ("Orbitron.ttf", 900, 70, True), ("Rajdhani-Bold.ttf", None, 24, True), ("Rajdhani-SemiBold.ttf", None, 17, True)),
    ("le brocquy", True, ("CormorantGaramond.ttf", 400, 100, True), ("CormorantGaramond.ttf", 600, 24, True),
     ("CormorantGaramond.ttf", 600, 17, True)),
    ("lo-fi", False, ("Jersey10-Regular.ttf", None, 90, False), ("Jersey10-Regular.ttf", None, 30, False),
     ("Jersey10-Regular.ttf", None, 20, False)),
    ("manga", False, ("Bangers-Regular.ttf", None, 108, True), ("Bangers-Regular.ttf", None, 27, True),
     ("ComicNeue-Bold.ttf", None, 15, True)),
    # a fourth face: the clock's again, fattened by so many pixels all round, for its outline and shadows
    ("sixties", False, ("BagelFatOne-Regular.ttf", None, 92, True), ("BagelFatOne-Regular.ttf", None, 24, True),
     ("Fredoka.ttf", 600, 15, True), ("BagelFatOne-Regular.ttf", None, 92, True, 4)),
    ("elite", False, ("Rajdhani-Bold.ttf", None, 104, True), ("Rajdhani-Bold.ttf", None, 24, True), ("Rajdhani-SemiBold.ttf", None, 17, True)),
]


# Each look's moving part: the patch of the picture it lives in (x, y, w, h) and how many more frames of it there are
# (bg.html#1 .. #n). The eighties' sun; the chime and its blot; the record.
# The manga's sound word; the sixties' daisy.
PATCH = [(338, 196, 124, 54, 3), (352, 0, 128, 264, 6), (332, 190, 104, 104, 3), (330, 258, 150, 62, 2),
         (416, 117, 64, 66, 3), (338, 150, 128, 122, 3)]


def shoot(frame):
    out = os.path.join(tempfile.mkdtemp(), "bg.png")
    subprocess.run([CHROME, "--headless=new", "--disable-gpu", "--hide-scrollbars", "--force-device-scale-factor=1",
                    "--window-size=520,2060", "--virtual-time-budget=3000", "--screenshot=" + out,
                    "file://" + os.path.join(HERE, "bg.html") + "#%d" % frame],
                   check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    im = Image.open(out).convert("RGB")
    return [im.crop((20, 20 + 340 * i, 20 + W, 20 + 340 * i + H)) for i in range(len(LOOKS))]


def face(spec, chars, tabular):
    file, weight, px, smooth = spec[:4]
    fat = spec[4] if len(spec) > 4 else 0   # so many pixels of outline: the glyph sits `fat` right and down of its place
    f = ImageFont.truetype(os.path.join(HERE, "fonts", file), px)
    if weight:
        axes = [weight] + [a["default"] for a in f.get_variation_axes()[1:]]
        f.set_variation_by_axes(axes)
    asc, desc = f.getmetrics()
    height = asc + desc + 2 * fat
    glyphs, data = [], bytearray()
    wide = max(round(f.getlength(c)) for c in "0123456789") if tabular else 0
    for ch in chars:
        im = Image.new("L", (px * 3, height + px), 0)
        d = ImageDraw.Draw(im)
        if not smooth:
            d.fontmode = "1"
        d.text((px + fat, fat), ch, font=f, fill=255, anchor="la", stroke_width=fat, stroke_fill=255)
        box = im.getbbox()
        adv = round(f.getlength(ch))
        if box is None:
            glyphs.append((len(data), 0, 0, 0, 0, adv))
            continue
        x0, y0, x1, y1 = box
        y1 = min(y1, height)
        w, h, dx = x1 - x0, y1 - y0, x0 - px
        if tabular and ch.isdigit():
            dx += (wide - adv) // 2
            adv = wide
        assert w < 256 and h < 256 and -128 <= dx < 128 and adv < 256, (ch, w, h, dx, adv)
        glyphs.append((len(data), w, h, dx, y0, adv))
        for y in range(y0, y1):
            row = [im.getpixel((x, y)) * 15 // 255 for x in range(x0, x1)]
            if len(row) & 1:
                row.append(0)
            data += bytes((row[i] << 4) | row[i + 1] for i in range(0, len(row), 2))
    return height, glyphs, data


def main():
    shots = [shoot(f) for f in range(1 + max(p[4] for p in PATCH))]
    panels = shots[0]
    o = ["// MADE BY desk/make_assets.py: do not edit. The desk page's backgrounds and typefaces.",
         '#include "desk.h"', ""]
    for i, (name, dither, *faces) in enumerate(LOOKS):
        # One set of 256 colours for the picture and every frame of its moving part: all of them side by side.
        px0, py0, pw, ph, pn = PATCH[i]
        frames = [shots[f][i].crop((px0, py0, px0 + pw, py0 + ph)) for f in range(1, pn + 1)]
        sheet = Image.new("RGB", (W + pw * pn, H))
        sheet.paste(panels[i], (0, 0))
        for k, fr in enumerate(frames):
            sheet.paste(fr, (W + pw * k, 0))
            sheet.paste(fr, (W + pw * k, ph)) if ph * 2 <= H else None   # (weight: small patches count twice)
        qs = sheet.quantize(colors=256, method=Image.Quantize.MEDIANCUT, dither=Image.Dither.NONE)
        q = qs.crop((0, 0, W, H))
        pal = qs.getpalette()[:768]
        pal += [0] * (768 - len(pal))
        p565 = [((pal[k * 3] >> 3) << 11) | ((pal[k * 3 + 1] >> 2) << 5) | (pal[k * 3 + 2] >> 3) for k in range(256)]
        o.append(f"static const uint16_t pal{i}[256] = {{" + ",".join(str(v) for v in p565) + "};")
        px = q.tobytes()
        assert len(px) == W * H
        o.append(f"static const uint8_t bg{i}[{W * H}] = {{")
        for r in range(0, len(px), 64):
            o.append(",".join(str(b) for b in px[r:r + 64]) + ",")
        o.append("};")
        fpx = b"".join(qs.crop((W + pw * k, 0, W + pw * (k + 1), ph)).tobytes() for k in range(pn))
        assert len(fpx) == pw * ph * pn
        o.append(f"static const uint8_t mv{i}[{len(fpx)}] = {{")
        for r in range(0, len(fpx), 64):
            o.append(",".join(str(b) for b in fpx[r:r + 64]) + ",")
        o.append("};")
        o.append(f"#define MV{i} {{{px0}, {py0}, {pw}, {ph}, {pn}, mv{i}}}")
        print(f"{name}: moving part {pw} x {ph}, {pn} more frames, {len(fpx)} bytes", file=sys.stderr)
        if len(faces) < 4:
            faces = faces + [None]
        for j, (spec, chars, tab) in enumerate(zip(faces, (CLOCK, TEXT, TEXT, CLOCK), (i != 1, False, False, True))):
            if spec is None:   # no fat face: the clock's own stands in
                o.append(f"#define F{i}{j} F{i}0")
                continue
            height, glyphs, data = face(spec, chars, tab)
            o.append(f"static const desk_glyph_t g{i}{j}[{len(glyphs)}] = {{" +
                     ",".join("{%d,%d,%d,%d,%d,%d}" % g for g in glyphs) + "};")
            o.append(f"static const uint8_t d{i}{j}[{max(len(data), 1)}] = {{")
            for r in range(0, len(data), 64):
                o.append(",".join(str(b) for b in data[r:r + 64]) + ",")
            o.append("};")
            o.append(f"#define F{i}{j} {{g{i}{j}, d{i}{j}, {ord(chars[0]) if j in (0, 3) else 32}, {len(glyphs)}, {height}}}")
            print(f"{name}: face {j} {spec[0]} {spec[2]} px, line {height}, {len(data)} bytes", file=sys.stderr)
    o.append("")
    o.append("const desk_art_t desk_art[DESK_THEMES] = {")
    for i, (name, *_ ) in enumerate(LOOKS):
        o.append(f'    {{"{name}", bg{i}, pal{i}, F{i}0, F{i}1, F{i}2, F{i}3, MV{i}}},')
    o.append("};")
    with open(os.path.join(HERE, "..", "desk_art.c"), "w") as f:
        f.write("\n".join(o) + "\n")


main()
