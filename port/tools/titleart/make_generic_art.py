#!/usr/bin/env python3
"""Writes the shipped LiveArea pictures of the Mario Party 5 Vita port (port/vita/livearea/sce_sys): icon0.png 128x128, pic0.png 960x544,
livearea/contents/bg0.png 840x500, startup.png 280x158, all 8-bit palette-indexed PNGs (the shell renders 24/32-bit ones blank), icon content inside r <= 54 px of the round bubble.

  --public  (default)   original generic art only: dark-blue plate, party stars, the words MARIO PARTY 5.  Nothing of the game.  For public releases.
  --banner opening.bnr  personal installs: the disc's own logo banner (96x32, from the player's disc) on the same plate.
At run time the port replaces these with pictures made from the player's own title screen (ur0:appmeta/<TITLEID>/, boot_titleart.cpp);
MP5_ART_SOURCE=generic keeps these. Usage: make_generic_art.py [--banner path/to/opening.bnr] [--out port/vita/livearea]"""
import argparse, math, os, sys
from PIL import Image, ImageDraw, ImageFilter, ImageFont

def banner_image(path):
    d = open(path, 'rb').read()
    if d[:4] not in (b'BNR1', b'BNR2'): raise SystemExit('not a banner: ' + path)
    img = Image.new('RGBA', (96, 32)); px = img.load(); off = 0x20
    for ty in range(8):
        for tx in range(24):
            for i in range(16):
                v = (d[off] << 8) | d[off + 1]; off += 2
                x, y = tx * 4 + (i & 3), ty * 4 + (i >> 2)
                if v & 0x8000: r, g, b, a = ((v >> 10) & 31) * 255 // 31, ((v >> 5) & 31) * 255 // 31, (v & 31) * 255 // 31, 255
                else: a, r, g, b = ((v >> 12) & 7) * 255 // 7, ((v >> 8) & 15) * 17, ((v >> 4) & 15) * 17, (v & 15) * 17
                px[x, y] = (r, g, b, a)
    return img

def plate(w, h, glow_y=0.46):
    img = Image.new('RGB', (w, h)); px = img.load()
    for y in range(h):
        for x in range(w):
            v = y / h; dx = (x - w / 2) / (w * .58); dy = (y - h * glow_y) / (h * .6)
            g = max(0.0, 1 - math.hypot(dx, dy)); vg = max(.55, min(1, 1 - (dx * dx * .5 + dy * dy * .35) * .6))
            px[x, y] = (int((9 - 7 * v + 22 * g * g) * vg), int((12 - 8 * v + 34 * g * g) * vg), int((26 - 16 * v + 70 * g * g) * vg))
    return img

def star(d, cx, cy, ro, rot, fill):
    pts = []
    for i in range(10):
        a = rot + i * math.pi / 5 - math.pi / 2; r = ro if i % 2 == 0 else ro * .42
        pts.append((cx + r * math.cos(a), cy + r * math.sin(a)))
    d.polygon(pts, fill=fill)

def stars(img, spots):   # spots: (x, y, radius, rot, alpha) in image fractions
    w, h = img.size; lay = Image.new('RGBA', img.size, (0, 0, 0, 0)); d = ImageDraw.Draw(lay)
    for fx, fy, fr, rot, a in spots: star(d, fx * w, fy * h, fr * min(w, h), rot, (255, 214, 96, a))
    img.paste(lay, (0, 0), lay)

SPOTS = [(.13, .18, .07, .2, 70), (.88, .13, .045, -.3, 60), (.79, .33, .09, .35, 38), (.07, .55, .05, .1, 48), (.93, .6, .06, -.15, 52),
         (.21, .85, .08, .28, 36), (.67, .88, .05, -.22, 50), (.5, .1, .03, 0, 70)]
# Matches boot.c build_stars() pixel coordinates on 960x544 so pic0.png transitions seamlessly into the boot loading screen
PIC0_SPOTS = [(130 / 960, 96 / 544, 34 / 544, .20, 70), (840 / 960, 70 / 544, 22 / 544, -.30, 60),
              (760 / 960, 180 / 544, 44 / 544, .35, 38), (70 / 960, 300 / 544, 24 / 544, .10, 48),
              (890 / 960, 330 / 544, 30 / 544, -.15, 52), (200 / 960, 460 / 544, 40 / 544, .28, 36),
              (640 / 960, 480 / 544, 26 / 544, -.22, 50), (480 / 960, 56 / 544, 16 / 544, .0, 70),
              (330 / 960, 140 / 544, 14 / 544, .40, 56)]

def font(size):
    for p in ('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',
              '/System/Library/Fonts/Supplemental/Arial Bold.ttf',
              '/Library/Fonts/Arial Bold.ttf'):
        if os.path.exists(p): return ImageFont.truetype(p, size)
    return ImageFont.load_default()

def logo(img, w_frac, cy_frac, banner, text_px):
    w, h = img.size
    if banner is not None:
        tw = int(w * w_frac); th = tw * 32 // 96
        b = banner.resize((tw, th), Image.BICUBIC)
        a = b.getchannel('A'); m = Image.new('L', (tw, th), 255)
        ImageDraw.Draw(m).rectangle((0, 0, tw // 14, th), fill=0); ImageDraw.Draw(m).rectangle((tw - tw // 14, 0, tw, th), fill=0)
        a = Image.composite(a, Image.new('L', (tw, th), 0), m.filter(ImageFilter.GaussianBlur(tw / 40)))
        b.putalpha(a); img.paste(b, ((w - tw) // 2, int(h * cy_frac - th / 2)), b)
    else:
        f = font(text_px); d = ImageDraw.Draw(img)
        for i, line in enumerate(('MARIO PARTY', '5')):
            ff = f if i == 0 else font(int(text_px * 1.7))
            bb = d.textbbox((0, 0), line, font=ff); x = (w - (bb[2] - bb[0])) // 2 - bb[0]; y = int(h * cy_frac) + (0 if i == 0 else int(text_px * 1.05)) - text_px // 2
            d.text((x + 2, y + 2), line, font=ff, fill=(8, 14, 40)); d.text((x, y), line, font=ff, fill=(255, 214, 96) if i else (236, 241, 252))

def bubble_rim(img):
    # smooth 4x-supersampled rim ring at r=56 inside the ~58-60 px LiveArea bubble crop; content stays within r <= 54
    s = 4; w, h = img.width * s, img.height * s
    lay = Image.new('RGBA', (w, h), (0, 0, 0, 0)); d = ImageDraw.Draw(lay)
    cx, cy, r = w // 2, h // 2, 56 * s
    d.ellipse((cx - r, cy - r, cx + r, cy + r), outline=(180, 208, 255, 86), width=2 * s)
    lay = lay.resize(img.size, Image.LANCZOS)
    img.paste(lay, (0, 0), lay)

def badge_frame(img):
    # clean framed badge border for the 280x158 LiveArea startup gate
    w, h = img.size; lay = Image.new('RGBA', (w, h), (0, 0, 0, 0)); d = ImageDraw.Draw(lay)
    d.rounded_rectangle((6, 6, w - 7, h - 7), radius=12, fill=(6, 10, 24, 42), outline=(180, 208, 255, 115), width=2)
    d.rounded_rectangle((9, 9, w - 10, h - 10), radius=9, outline=(255, 214, 96, 52), width=1)
    img.paste(lay, (0, 0), lay)

def save8(img, path):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    img.convert('RGB').quantize(256, method=Image.MEDIANCUT, dither=Image.FLOYDSTEINBERG).save(path, optimize=True)

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--banner'); ap.add_argument('--out', default=os.path.join(os.path.dirname(__file__), '..', '..', 'vita', 'livearea'))
    a = ap.parse_args(); b = banner_image(a.banner) if a.banner else None
    out = os.path.join(a.out, 'sce_sys')
    ic = plate(128, 128); stars(ic, [(.30, .27, .07, .2, 80), (.72, .74, .065, -.3, 70)]); bubble_rim(ic); logo(ic, .78, .44, b, 13)
    save8(ic, os.path.join(out, 'icon0.png'))
    p0 = plate(960, 544); stars(p0, PIC0_SPOTS); logo(p0, .54, .38, b, 52)
    save8(p0, os.path.join(out, 'pic0.png'))
    bg = plate(840, 500); stars(bg, SPOTS); logo(bg, .42, .36, b, 44); save8(bg, os.path.join(out, 'livearea', 'contents', 'bg0.png'))
    st = plate(280, 158); stars(st, SPOTS); badge_frame(st); logo(st, .70, .43, b, 22); save8(st, os.path.join(out, 'livearea', 'contents', 'startup.png'))
    print('wrote icon0 / pic0 / bg0 / startup (%s art) under %s' % ('disc banner' if b else 'generic', out))

if __name__ == '__main__': main()
