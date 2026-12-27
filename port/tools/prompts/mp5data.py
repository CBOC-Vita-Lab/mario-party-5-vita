#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""MP5 data archive reader (data/*.bin: u32 count, u32 offsets[], each entry = u32 rawLen, u32 decodeType, payload) and ANIM (sprite) -> PNG.
For finding Nintendo-pad imagery in the game's data.   usage:
  mp5data.py DISC_DATA/win.bin --list                 entries: size, type, whether it parses as ANIM (bank/pat/bmp counts)
  mp5data.py DISC_DATA/win.bin --anim 2 OUT.png       contact sheet of the bitmaps of entry 2
  mp5data.py DISC_DATA/win.bin --sheet OUT.png        a sheet of every ANIM entry's first bitmaps (for browsing)"""
import sys, struct, zlib
from PIL import Image, ImageDraw
def r32(d, o): return struct.unpack('>I', d[o:o+4])[0]
def r16(d, o): return struct.unpack('>H', d[o:o+2])[0]
def s16(d, o): return struct.unpack('>h', d[o:o+2])[0]
def dec_lz(src, size):
    out = bytearray(); tb = bytearray(1024); pos = 958; flag = 0; i = 0
    while len(out) < size:
        flag >>= 1
        if not (flag & 0x100): flag = src[i] | 0xFF00; i += 1
        if flag & 1:
            b = src[i]; i += 1; out.append(b); tb[pos] = b; pos = (pos + 1) & 0x3FF
        else:
            a = src[i]; c = src[i+1]; i += 2
            a |= (c & ~0x3F) << 2; n = (c & 0x3F) + 3
            for j in range(n):
                b = tb[(a + j) & 0x3FF]; out.append(b); tb[pos] = b; pos = (pos + 1) & 0x3FF
    return bytes(out[:size])
def dec_slide(src, size, fs):
    out = bytearray(); i = 4; flagLen = 0; flag = 0
    while len(out) < size:
        if flagLen == 0: flag = r32(src, i); i += 4; flagLen = 32
        if flag >> 31: out.append(src[i]); i += 1
        else:
            dist = (src[i] << 8) | src[i+1]; i += 2
            ln = (dist >> 12) & 0xF; dist &= 0xFFF
            if ln == 0: ln = src[i] + 18; i += 1
            else: ln += 2
            p = len(out) - dist
            for _ in range(ln):
                out.append(out[p] if p >= 0 else 0); p += 1
        flag = (flag << 1) & 0xFFFFFFFF; flagLen -= 1
    return bytes(out[:size])
def dec_rle(src, size):
    out = bytearray(); i = 0
    while len(out) < size:
        n = src[i]; i += 1
        if n < 128: out += bytes([src[i]]) * n; i += 1
        else:
            n -= 128; out += src[i:i+n]; i += n
    return bytes(out[:size])
def decode(src, size, t):
    if t == 0: return src[:size]
    if t == 1: return dec_lz(src, size)
    if t in (2,): return dec_slide(src, size, False)
    if t in (3, 4): return dec_slide(src, size, True)
    if t == 5: return dec_rle(src, size)
    if t == 7: return zlib.decompress(src[8:8+r32(src, 4)])
    raise ValueError('decode type %d' % t)
class Archive:
    def __init__(self, path):
        self.d = open(path, 'rb').read(); self.n = r32(self.d, 0)
        self.ofs = [r32(self.d, 4 + 4*i) for i in range(self.n)] + [len(self.d)]
    def entry(self, i):
        o = self.ofs[i]; raw = r32(self.d, o); t = r32(self.d, o + 4)
        return decode(self.d[o+8:self.ofs[i+1]], raw, t), t
def rgb5a3(v):
    if v & 0x8000: return ((v >> 10 & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v & 31) * 255 // 31, 255)
    return ((v >> 8 & 15) * 17, (v >> 4 & 15) * 17, (v & 15) * 17, (v >> 12 & 7) * 255 // 7)
def rgb565(v): return ((v >> 11) * 255 // 31, (v >> 5 & 63) * 255 // 63, (v & 31) * 255 // 31, 255)
BLK = {0: (4,4), 1: (4,4), 2: (4,4), 3: (8,4), 4: (8,8), 5: (4,4), 6: (8,4), 7: (8,4), 8: (8,8), 9: (8,4), 10: (8,8)}
def tex(fmt, w, h, data, pal, palfmt=2):
    bw, bh = BLK.get(fmt, (4,4)); im = Image.new('RGBA', (w, h)); px = im.load(); p = 0
    def palc(i):
        if not pal: return (i, i, i, 255)
        if 2*i+1 >= len(pal): return (255, 0, 255, 255)
        v = r16(pal, 2*i)
        if palfmt == 1: return rgb565(v)
        if palfmt == 5: return (v & 255,) * 3 + (v >> 8,)
        return rgb5a3(v)
    if fmt == 10:   # CMPR
        for by in range(0, h, 8):
            for bx in range(0, w, 8):
                for sb in range(4):
                    ox, oy = bx + (sb & 1) * 4, by + (sb >> 1) * 4
                    c0, c1 = r16(data, p), r16(data, p+2); a = rgb565(c0); b = rgb565(c1); cols = [a, b]
                    if c0 > c1: cols += [tuple((2*a[k] + b[k]) // 3 for k in range(3)) + (255,), tuple((a[k] + 2*b[k]) // 3 for k in range(3)) + (255,)]
                    else: cols += [tuple((a[k] + b[k]) // 2 for k in range(3)) + (255,), (0, 0, 0, 0)]
                    for y in range(4):
                        bits = data[p + 4 + y]
                        for x in range(4):
                            if ox + x < w and oy + y < h: px[ox+x, oy+y] = cols[(bits >> (6 - 2*x)) & 3]
                    p += 8
        return im
    for by in range(0, h, bh):
        for bx in range(0, w, bw):
            if fmt == 0:
                for y in range(4):
                    for x in range(4):
                        a, r = data[p+2*(y*4+x)], data[p+2*(y*4+x)+1]; g, b = data[p+32+2*(y*4+x)], data[p+32+2*(y*4+x)+1]
                        if bx+x < w and by+y < h: px[bx+x, by+y] = (r, g, b, a)
                p += 64; continue
            for y in range(bh):
                for x in range(bw):
                    if fmt == 3: c = palc(data[p]); p += 1
                    elif fmt == 4: v = data[p + x//2] if False else None; c = None
                    elif fmt == 1: c = rgb5a3(r16(data, p)); p += 2   # ANIM "RGB565" is drawn as RGB5A3 (sprput.c)
                    elif fmt == 2: c = rgb5a3(r16(data, p)); p += 2
                    elif fmt == 5: c = (data[p+1],) * 3 + (data[p],); p += 2
                    elif fmt == 6: v = data[p]; c = ((v & 15) * 17,) * 3 + ((v >> 4) * 17,); p += 1
                    elif fmt == 7: c = (data[p],) * 3 + (255,); p += 1
                    elif fmt == 9: c = (255, 255, 255, data[p]); p += 1
                    elif fmt == 8:
                        v = data[p + x // 2]; n = (v >> 4) if x % 2 == 0 else (v & 15); c = (n * 17,) * 3 + (255,)
                    if fmt == 4:
                        v = data[p + x // 2]; n = (v >> 4) if x % 2 == 0 else (v & 15); c = palc(n)
                    if bx+x < w and by+y < h: px[bx+x, by+y] = c
                if fmt in (4, 8): p += bw // 2
    return im
def parse_anim(e):
    if len(e) < 20: return None
    bn, pn, mn = s16(e, 0), s16(e, 2), s16(e, 4)
    bo, po, mo = r32(e, 8), r32(e, 12), r32(e, 16)
    if not (0 < mn < 1024 and 0 <= bn < 1024 and 0 <= pn < 4096 and bo < len(e) and po < len(e) and mo + 20*mn <= len(e)): return None
    bmps = []
    for i in range(mn):
        o = mo + 20*i; fmt = e[o+1]; pal = s16(e, o+2); w, h = s16(e, o+4), s16(e, o+6); size = r32(e, o+8); po2 = r32(e, o+12); do = r32(e, o+16)
        if fmt > 10 or not (0 < w <= 1024 and 0 < h <= 1024) or do + size > len(e): return None
        bmps.append((fmt, pal, w, h, size, po2, do))
    return bn, pn, bmps
def anim_images(e):
    a = parse_anim(e)
    if not a: return []
    out = []
    for fmt, pal, w, h, size, po2, do in a[2]:
        pd = e[po2:po2 + 2*pal] if pal else None
        try: out.append(tex(fmt, w, h, e[do:do+size], pd))
        except Exception as ex: out.append(Image.new('RGBA', (w, h), (255, 0, 255, 255)))
    return out
def sheet(imgs, path, cols=8, cell=96, labels=None):
    rows = (len(imgs) + cols - 1) // cols; S = Image.new('RGBA', (cols*cell, rows*(cell+12)), (60, 60, 90, 255)); d = ImageDraw.Draw(S)
    for i, im in enumerate(imgs):
        s = min(1.0, (cell-4)/max(im.size)); t = im.resize((max(1,int(im.width*s)), max(1,int(im.height*s))), Image.NEAREST)
        x, y = (i % cols)*cell + 2, (i // cols)*(cell+12) + 12
        S.alpha_composite(t, (x, y)); d.text((x, y-11), (labels[i] if labels else str(i)), fill=(255,255,0,255))
    S.save(path)
HSFFMT = {0: 8, 1: 7, 2: 6, 3: 5, 4: 1, 5: 2, 6: 0, 7: 10}
def hsf_bitmaps(e):
    """[(name, w, h, hsffmt, PIL image)] of an HSF entry (first mip level only)"""
    if e[:3] != b'HSF': return []
    sec = lambda i: (r32(e, 8 + 8*i), r32(e, 12 + 8*i))
    bo, bn = sec(9); po, pn = sec(10); so, sn = sec(20)
    base = bo + 32 * bn; pbase = po + 16 * pn; out = []
    for i in range(bn):
        o = bo + 32*i; nm = e[so + r32(e, o): so + r32(e, o)].decode()
        k = so + r32(e, o); nm = e[k:e.index(b'\0', k)].decode('latin1')
        fmt, pix, w, h, ps = e[o+8], e[o+9], s16(e, o+10), s16(e, o+12), s16(e, o+14)
        pid = struct.unpack('>i', e[o+20:o+24])[0]; data = e[base + r32(e, o+28):]
        pal = None; palfmt = 2
        if pid >= 0 and fmt >= 9:
            q = po + 16*pid; pal = e[pbase + r32(e, q+12):pbase + r32(e, q+12) + 2*max(ps, 16)]
            palfmt = {9: 1, 10: 2, 11: 5}[fmt]
        try:
            if fmt >= 9: im = tex(4 if pix < 8 else 3, w, h, data, pal, palfmt)
            else: im = tex(HSFFMT[fmt], w, h, data, None)
        except Exception: im = Image.new('RGBA', (max(w,1), max(h,1)), (255, 0, 255, 255))
        out.append((nm, w, h, fmt, im))
    return out
if __name__ == '__main__':
    A = Archive(sys.argv[1]); args = sys.argv[2:]
    if args[0] == '--list':
        for i in range(A.n):
            e, t = A.entry(i); a = parse_anim(e)
            print(i, len(e), 'type', t, ('ANIM b%d p%d bmps %s' % (a[0], a[1], ['%dx%df%d' % (b[2], b[3], b[0]) for b in a[2]][:6])) if a else ('HSF' if e[:4] == b'HSF0' else ''))
    elif args[0] == '--anim':
        e, t = A.entry(int(args[1])); sheet(anim_images(e), args[2], labels=[str(i) for i in range(99)])
    elif args[0] == '--hsf':
        bm = []
        for i in range(A.n):
            try: e, t = A.entry(i)
            except Exception: continue
            for b in hsf_bitmaps(e): print(i, b[0], b[1], b[2], 'fmt', b[3])
    elif args[0] == '--sheet':
        ims, lab = [], []
        for i in range(A.n):
            e, t = A.entry(i); im = anim_images(e)
            if im: ims.append(im[0]); lab.append(str(i))
        sheet(ims, args[1], labels=lab)
