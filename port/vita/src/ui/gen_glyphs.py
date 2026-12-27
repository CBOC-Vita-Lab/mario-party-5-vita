#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Draws the Vita prompt glyphs in the look of Mario Party 5's own button icons (shaded round buttons, 24 px tall) and writes
glyphs_data.inc: for every glyph a C8 image in GameCube tile order (8x4 blocks) plus an RGB5A3 palette, both as big-endian bytes,
so the port can drop them into the game's icon ANIMDATA unchanged.   usage: gen_glyphs.py [out.inc] [preview.png]"""
import sys, math
from PIL import Image, ImageDraw, ImageFont, ImageFilter

S = 8  # supersampling
FONT = '/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
H = 24

def shade_disc(d, box, base, rim, hi=True):
    """a round button: dark rim, vertical-radial gradient body, glossy highlight"""
    x0, y0, x1, y1 = box
    d.ellipse(box, fill=rim)
    w = x1 - x0; h = y1 - y0
    steps = 24
    for i in range(steps):
        t = i / (steps - 1)
        k = 0.04 + 0.12 * t
        col = tuple(int(c * (1.25 - 0.55 * t)) if True else c for c in base)
        col = tuple(max(0, min(255, c)) for c in col)
        ix = w * (0.08 + k * 0.5) ; iy = h * (0.08 + k * 0.5)
        # concentric ellipses shifted up, light at the top
        sh = h * 0.06 * (1 - t)
        d.ellipse((x0 + ix, y0 + iy - sh, x1 - ix, y1 - iy - sh), fill=col) if False else None
    # simple two-tone: body then lighter upper crescent
    d.ellipse((x0 + w * 0.07, y0 + h * 0.07, x1 - w * 0.07, y1 - h * 0.07), fill=tuple(int(c * 0.78) for c in base))
    d.ellipse((x0 + w * 0.10, y0 + h * 0.08, x1 - w * 0.10, y1 - h * 0.16), fill=base)
    if hi:
        d.ellipse((x0 + w * 0.22, y0 + h * 0.10, x1 - w * 0.22, y0 + h * 0.42), fill=tuple(min(255, int(c * 1.0 + 70)) for c in base))

def canvas(w):
    im = Image.new('RGBA', (w * S, H * S), (0, 0, 0, 0))
    return im, ImageDraw.Draw(im)

def sym_cross(d, cx, cy, r, col, lw):
    d.line((cx - r, cy - r, cx + r, cy + r), fill=col, width=lw)
    d.line((cx - r, cy + r, cx + r, cy - r), fill=col, width=lw)

def sym_circle(d, cx, cy, r, col, lw):
    d.ellipse((cx - r, cy - r, cx + r, cy + r), outline=col, width=lw)

def sym_square(d, cx, cy, r, col, lw):
    d.rectangle((cx - r, cy - r, cx + r, cy + r), outline=col, width=lw)

def sym_tri(d, cx, cy, r, col, lw):
    pts = [(cx, cy - r * 1.05), (cx + r * 1.05, cy + r * 0.8), (cx - r * 1.05, cy + r * 0.8)]
    d.line(pts + [pts[0]], fill=col, width=lw, joint='curve')

def face(kind):
    im, d = canvas(24)
    base = {'cross': (66, 120, 214), 'circle': (214, 62, 62), 'square': (214, 104, 170), 'tri': (46, 170, 110)}[kind]
    shade_disc(d, (1 * S, 1 * S, 23 * S, 23 * S), base, (20, 24, 40))
    cx, cy, r, lw = 12 * S, 12.4 * S, 5.2 * S, int(2.4 * S)
    light = (236, 240, 250)
    # dark outline under the symbol for contrast, as the original letters have
    for fn, rr, w, col in ((None, 0, 0, None),):
        pass
    sym = {'cross': sym_cross, 'circle': sym_circle, 'square': sym_square, 'tri': sym_tri}[kind]
    sym(d, cx, cy + 0.4 * S, r + 0.5 * S, (18, 22, 40), lw + int(1.4 * S))
    sym(d, cx, cy, r, light, lw)
    return im

def text_c(d, cx, cy, s, size, fill):
    f = ImageFont.truetype(FONT, int(size * S))
    d.text((cx, cy), s, font=f, fill=fill, anchor='mm')

def pill(w, label, size, base=(150, 150, 164), txt=(24, 24, 40)):
    im, d = canvas(w)
    d.rounded_rectangle((0.5 * S, 3 * S, (w - 0.5) * S, 21 * S), radius=7 * S, fill=(30, 32, 48))
    d.rounded_rectangle((1.5 * S, 3.8 * S, (w - 1.5) * S, 19.8 * S), radius=6 * S, fill=tuple(int(c * 0.72) for c in base))
    d.rounded_rectangle((1.5 * S, 3.8 * S, (w - 1.5) * S, 17.2 * S), radius=6 * S, fill=base)
    d.rounded_rectangle((3.5 * S, 4.8 * S, (w - 3.5) * S, 9.0 * S), radius=3 * S, fill=tuple(min(255, c + 50) for c in base))
    text_c(d, w * S / 2, 12.2 * S, label, size, txt)
    return im

def stick(label):
    im, d = canvas(24)
    d.ellipse((1 * S, 1 * S, 23 * S, 23 * S), fill=(24, 26, 40))
    d.ellipse((2 * S, 2 * S, 22 * S, 22 * S), fill=(86, 88, 104))
    shade_disc(d, (4 * S, 3.2 * S, 20 * S, 19.2 * S), (150, 152, 168), (40, 42, 58), hi=True)
    d.ellipse((7 * S, 6.2 * S, 17 * S, 15.4 * S), outline=(70, 72, 90), width=int(1.2 * S))
    text_c(d, 12 * S, 11.2 * S, label, 9, (30, 30, 50))
    return im

def rear():
    im, d = canvas(24)
    d.rounded_rectangle((1 * S, 4 * S, 23 * S, 20 * S), radius=4 * S, fill=(30, 32, 48))
    d.rounded_rectangle((2 * S, 5 * S, 22 * S, 19 * S), radius=3 * S, fill=(96, 104, 150))
    d.rounded_rectangle((2 * S, 5 * S, 22 * S, 12 * S), radius=3 * S, fill=(126, 136, 190))
    for cx in (8, 16):
        d.ellipse(((cx - 2.6) * S, 9.4 * S, (cx + 2.6) * S, 14.6 * S), outline=(236, 240, 250), width=int(1.4 * S))
    return im

def dpad_unused():
    return None

def bubble_sheet():
    return {
        'CROSS': (24, face('cross')), 'CIRCLE': (24, face('circle')), 'SQUARE': (24, face('square')), 'TRIANGLE': (24, face('tri')),
        'L': (24, pill(24, 'L', 14)), 'R': (24, pill(24, 'R', 14)),
        'START': (40, pill(40, 'START', 8.6, base=(120, 124, 146), txt=(240, 242, 250))),
        'SELECT': (40, pill(40, 'SELECT', 7.6, base=(120, 124, 146), txt=(240, 242, 250))),
        'LSTICK': (24, stick('L')), 'RSTICK': (24, stick('R')), 'REAR': (24, rear()),
    }

def rgb5a3(r, g, b, a):
    if a >= 224:
        return 0x8000 | ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3)
    return ((a >> 5) << 12) | ((r >> 4) << 8) | ((g >> 4) << 4) | (b >> 4)

def to_c8(im):
    w, h = im.size
    q = im.quantize(colors=200, method=Image.Quantize.FASTOCTREE, dither=Image.Dither.NONE)
    pal = q.getpalette()[:200 * 3]
    # transparency: quantize keeps alpha in the palette only with RGBA FASTOCTREE; derive per index from the source
    idx = q.load(); src = im.load()
    alpha_sum = {}
    for y in range(h):
        for x in range(w):
            i = idx[x, y]; a = src[x, y][3]
            s = alpha_sum.setdefault(i, [0, 0]); s[0] += a; s[1] += 1
    colors = []
    for i in range(200):
        r, g, b = pal[i * 3:i * 3 + 3]
        a = int(alpha_sum[i][0] / alpha_sum[i][1]) if i in alpha_sum else 0
        colors.append((r, g, b, a))
    pbytes = bytearray()
    for c in colors:
        v = rgb5a3(*c); pbytes += bytes((v >> 8, v & 255))
    data = bytearray()
    for by in range(0, h, 4):
        for bx in range(0, w, 8):
            for y in range(4):
                for x in range(8):
                    data.append(idx[bx + x, by + y])
    return bytes(data), bytes(pbytes), len(colors)

def big_glyph_64(big):
    """64x64 RGB565 button for the 3D minigame models (m560 'button_A' ... textures): the glyph on a soft violet halo, GameCube 4x4 tile order, big-endian"""
    base = Image.new('RGBA', (64, 64))
    px = base.load()
    for y in range(64):
        for x in range(64):
            r = math.hypot(x - 31.5, y - 31.5) / 32.0
            t = max(0.0, min(1.0, (r - 0.55) / 0.45))
            c = (int(118 - 36 * t), int(112 - 27 * t), int(176 - 37 * t))
            px[x, y] = c + (255,)
    g = big.resize((52, 52), Image.LANCZOS)
    base.alpha_composite(g, (6, 6))
    data = bytearray()
    for by in range(0, 64, 4):
        for bx in range(0, 64, 4):
            for y in range(4):
                for x in range(4):
                    r, gg, b, _ = base.getpixel((bx + x, by + y))
                    v = ((r >> 3) << 11) | ((gg >> 2) << 5) | (b >> 3)
                    data += bytes((v >> 8, v & 255))
    return bytes(data), base

CREAM = (246, 255, 205)

def help_patch(w, h, label, size):
    """pill for the minigame help bubble (replaces the GameCube Z / Start buttons), drawn on the bubble's cream: row-major RGB5A3 words"""
    K = 8
    im = Image.new('RGBA', (w * K, h * K), CREAM + (255,))
    d = ImageDraw.Draw(im)
    base = (120, 124, 146)
    d.rounded_rectangle((0.5 * K, 0.5 * K, (w - 0.5) * K, (h - 0.5) * K), radius=h * K / 2.4, fill=(30, 32, 48))
    d.rounded_rectangle((1.4 * K, 1.2 * K, (w - 1.4) * K, (h - 1.8) * K), radius=h * K / 2.8, fill=base)
    d.rounded_rectangle((2.6 * K, 1.8 * K, (w - 2.6) * K, h * K * 0.45), radius=h * K / 4, fill=tuple(min(255, c + 45) for c in base))
    f = ImageFont.truetype(FONT, int(size * K))
    d.text((w * K / 2, (h * 0.5 - 0.3) * K), label, font=f, fill=(240, 242, 250), anchor='mm')
    im = im.resize((w, h), Image.LANCZOS)
    words = []
    for y in range(h):
        for x in range(w):
            r, g, b, _ = im.getpixel((x, y))
            words.append(0x8000 | ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3))
    return words, im

def main():
    out = sys.argv[1] if len(sys.argv) > 1 else 'glyphs_data.inc'
    prev = sys.argv[2] if len(sys.argv) > 2 else None
    sheet = bubble_sheet()
    lines = ['/* generated by gen_glyphs.py: do not edit.  C8 images in GameCube tile order + RGB5A3 palettes, big-endian bytes. */\n']
    order = ['CROSS', 'CIRCLE', 'SQUARE', 'TRIANGLE', 'L', 'R', 'START', 'SELECT', 'LSTICK', 'RSTICK', 'REAR']
    pv = Image.new('RGBA', (sum(sheet[n][0] for n in order) * 3 + 12 * (len(order) + 1), 24 * 3 + 8), (64, 52, 120, 255))
    x = 4
    for n in order:
        w, big = sheet[n]
        im = big.resize((w, H), Image.LANCZOS)
        data, pal, npal = to_c8(im)
        lines.append('static const unsigned char glyph_%s_img[%d] = {%s};\n' % (n, len(data), ','.join(str(b) for b in data)))
        lines.append('static const unsigned char glyph_%s_pal[%d] = {%s};\n' % (n, len(pal), ','.join(str(b) for b in pal)))
        # preview: decode what was written
        pr = Image.new('RGBA', (w, H))
        px = pr.load(); p = 0
        for by in range(0, H, 4):
            for bx in range(0, w, 8):
                for yy in range(4):
                    for xx in range(8):
                        i = data[p]; p += 1
                        v = (pal[i * 2] << 8) | pal[i * 2 + 1]
                        if v & 0x8000: c = (((v >> 10) & 31) * 255 // 31, ((v >> 5) & 31) * 255 // 31, (v & 31) * 255 // 31, 255)
                        else: c = (((v >> 8) & 15) * 17, ((v >> 4) & 15) * 17, (v & 15) * 17, ((v >> 12) & 7) * 255 // 7)
                        px[bx + xx, by + yy] = c
        pv.alpha_composite(pr.resize((w * 3, H * 3), Image.NEAREST), (x, 4))
        x += w * 3 + 12
    # 64x64 minigame button textures (face buttons + L + R)
    pv64 = Image.new('RGBA', (6 * 68 + 4, 72), (64, 52, 120, 255))
    for k, n in enumerate(('CROSS', 'CIRCLE', 'SQUARE', 'TRIANGLE', 'L', 'R')):
        d64, prev64 = big_glyph_64(sheet[n][1])
        lines.append('static const unsigned char glyph64_%s[%d] = {%s};\n' % (n, len(d64), ','.join(str(b) for b in d64)))
        pv64.alpha_composite(prev64, (4 + k * 68, 4))
    lines.append('typedef struct { int vs; const unsigned char* img; } MP5Glyph64;\n')
    lines.append('static const MP5Glyph64 kGlyph64[] = {\n')
    for n, v in (('CROSS', 1), ('CIRCLE', 2), ('SQUARE', 3), ('TRIANGLE', 4), ('L', 5), ('R', 6)):
        lines.append('    { %d, glyph64_%s }, /* %s */\n' % (v, n, n))
    lines.append('};\n')
    if prev: pv64.save(prev.replace('.png', '_64.png'))
    # patches for the minigame help bubble (inst.bin "help", 178x100)
    hp = Image.new('RGBA', (3 * 120, 60), (64, 52, 120, 255))
    for k, (n, w, h, lab, sz) in enumerate((('SELECT', 38, 16, 'SELECT', 6.4), ('REAR', 38, 16, 'REAR', 6.4), ('START', 28, 16, 'START', 5.4))):
        words, im = help_patch(w, h, lab, sz)
        lines.append('static const unsigned short help_%s[%d] = {%s};\n' % (n, len(words), ','.join('0x%04X' % v for v in words)))
        hp.alpha_composite(im.resize((w * 3, h * 3), Image.NEAREST), (4 + k * 120, 4))
    if prev: hp.save(prev.replace('.png', '_help.png'))
    lines.append('typedef struct { int vs; int w; const unsigned char* img; int img_size; const unsigned char* pal; int pal_n; } MP5GlyphData;\n')
    lines.append('static const MP5GlyphData kGlyphData[] = {\n')
    vs = {'CROSS': 1, 'CIRCLE': 2, 'SQUARE': 3, 'TRIANGLE': 4, 'L': 5, 'R': 6, 'START': 7, 'SELECT': 8, 'LSTICK': 9, 'RSTICK': 10, 'REAR': 12}
    for n in order:
        w = sheet[n][0]
        lines.append('    { %d, %d, glyph_%s_img, sizeof glyph_%s_img, glyph_%s_pal, 200 }, /* %s */\n' % (vs[n], w, n, n, n, n))
    lines.append('};\n')
    open(out, 'w').write(''.join(lines))
    if prev: pv.save(prev)

if __name__ == '__main__':
    main()
