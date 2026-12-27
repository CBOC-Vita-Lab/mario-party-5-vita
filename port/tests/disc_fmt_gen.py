#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Makes the test images for disc_formats_test.sh from an EXTRACTED GameCube disc (Dolphin "Extract Entire Disc": sys/ and files/).
usage: disc_fmt_gen.py <extracted dir> <out dir>      (the out dir is under /tmp: these files hold game data and never go into git)
Writes mp5.iso (GameCube layout rebuilt from boot.bin / bi2.bin / apploader.img / main.dol / fst.bin and the files at their FST offsets), mp5.nkit.iso (the same with
the junk tail cut off and the NKit mark), mp5.ciso, mp5.gcz / mp5_32k.gcz, WIA files (none / bzip2 / lzma / lzma2) and RVZ files (none / zstd / bzip2 / lzma / lzma2,
128 KiB and 32 KiB chunks, and one with RVZ packing: stored runs plus padding made by the lagged Fibonacci generator of the format description).
The converters here are written for the test from the format descriptions; they are not a tool for players."""
import bz2, lzma, os, struct, sys, zlib

DISC_SIZE = 1459978240
SECTOR = 0x8000

def be32(b, o): return struct.unpack_from(">I", b, o)[0]

def build_iso(src, out):
    sysd, files = os.path.join(src, "sys"), os.path.join(src, "files")
    boot = open(f"{sysd}/boot.bin", "rb").read()
    dol_off, fst_off, fst_size = be32(boot, 0x420), be32(boot, 0x424), be32(boot, 0x428)
    fst = open(f"{sysd}/fst.bin", "rb").read()
    assert len(fst) == fst_size, (len(fst), fst_size)
    n = be32(fst, 8)
    names = n * 12
    paths = {0: ""}
    stack = [(n, "")]   # (end index, path)
    with open(out, "wb") as f:
        f.truncate(DISC_SIZE)
        def put(off, data): f.seek(off); f.write(data)
        put(0, boot); put(0x440, open(f"{sysd}/bi2.bin", "rb").read()); put(0x2440, open(f"{sysd}/apploader.img", "rb").read())
        put(dol_off, open(f"{sysd}/main.dol", "rb").read()); put(fst_off, fst)
        last_end = max(dol_off + os.path.getsize(f"{sysd}/main.dol"), fst_off + fst_size)
        stack = [(n, "")]
        for i in range(1, n):
            while stack and i >= stack[-1][0] and len(stack) > 1: stack.pop()
            e = fst[12 * i: 12 * i + 12]
            noff = ((e[1] << 16) | (e[2] << 8) | e[3])
            end = fst.index(b"\0", names + noff)
            name = fst[names + noff:end].decode("latin-1")
            if e[0]:
                stack.append((be32(e, 8), stack[-1][1] + name + "/"))
            else:
                off, ln = be32(e, 4), be32(e, 8)
                data = open(os.path.join(files, stack[-1][1] + name), "rb").read()
                assert len(data) == ln, (name, len(data), ln)
                put(off, data); last_end = max(last_end, off + ln)
    return last_end

def blocks(path, bs):
    with open(path, "rb") as f:
        while True:
            b = f.read(bs)
            if not b: return
            yield b

def make_nkit(iso, out, end):
    with open(iso, "rb") as a, open(out, "wb") as b:
        b.write(a.read(end))
        b.seek(0x200); b.write(b"NKIT" + b"\0" * 12)   # NKit's mark inside the disc header's unused area; files stay where the FST says

def make_ciso(iso, out, bs=0x200000, size=DISC_SIZE):
    nb = (size + bs - 1) // bs
    present = []
    with open(out, "wb") as o:
        o.write(b"CISO" + struct.pack("<I", bs)); o.seek(0x8000)
        for i, b in enumerate(blocks(iso, bs)):
            if b.strip(b"\0"):
                present.append(i)
                o.write(b.ljust(bs, b"\0"))
        o.seek(8)
        m = bytearray(0x8000 - 8)
        for i in present: m[i] = 1
        o.write(m)

def make_gcz(iso, out, bs, size=DISC_SIZE):
    n = (size + bs - 1) // bs
    offs, hashes, data = [], [], bytearray()
    for b in blocks(iso, bs):
        c = zlib.compress(b, 6)
        if len(c) >= len(b): offs.append(len(data) | (1 << 63)); c = b
        else: offs.append(len(data))
        hashes.append(zlib.adler32(c)); data += c
    assert len(offs) == n
    with open(out, "wb") as o:
        o.write(struct.pack("<IIQQII", 0xB10BC001, 0, len(data), size, bs, n))
        o.write(struct.pack(f"<{n}Q", *offs)); o.write(struct.pack(f"<{n}I", *hashes)); o.write(data)

# ---- lagged Fibonacci generator of the RVZ description (python version, for the packed test) ----
def lfg_stream(seed68, skip, n):
    w = list(struct.unpack(">17I", seed68)) + [0] * (521 - 17)
    for i in range(17, 521): w[i] = (((w[i - 17] << 23) & 0xFFFFFFFF) ^ (w[i - 16] >> 9) ^ w[i - 1]) & 0xFFFFFFFF
    def adv():
        for i in range(32): w[i] ^= w[i + 521 - 32]
        for i in range(32, 521): w[i] ^= w[i - 32]
    for _ in range(4): adv()
    out = bytearray(); pos = 0; need = skip + n
    while len(out) < need:
        for x in w: out += bytes(((x >> 24) & 255, (x >> 18) & 255, (x >> 8) & 255, x & 255))
        adv()
    return bytes(out[skip:skip + n])

def comp_fn(method, props_out):
    if method == 0: return lambda b: b
    if method == 2: return lambda b: bz2.compress(b, 1)
    if method == 3:
        filt = [{"id": lzma.FILTER_LZMA1, "dict_size": 1 << 22, "lc": 3, "lp": 0, "pb": 2, "preset": 0}]
        props_out += bytes([(2 * 5 + 0) * 9 + 3]) + struct.pack("<I", 1 << 22)
        return lambda b: lzma.compress(b, format=lzma.FORMAT_RAW, filters=filt)
    if method == 4:
        filt = [{"id": lzma.FILTER_LZMA2, "dict_size": 1 << 22, "preset": 0}]
        props_out += bytes([ (22 - 12) * 2 ])  # dict 2^(11 + 11) = 4 MiB: prop = 2*(log2(dict)-12) -> (2|0) << (p/2 + 11) with p = 20 gives 2 << 21 = 4 MiB
        props_out[-1:] = bytes([20])
        return lambda b: lzma.compress(b, format=lzma.FORMAT_RAW, filters=filt)
    if method == 5:
        import zstandard
        c = zstandard.ZstdCompressor(level=3)
        return lambda b: c.compress(b)
    raise SystemExit("method")

def make_wia(path_or_bytes, out, method, rvz, chunk, disc_size=DISC_SIZE, packer=None):
    """path_or_bytes: the plain disc (file name or bytes).  packer(pos, chunk_bytes) -> RVZ-packed payload or None (stored plain)."""
    props = bytearray()
    comp = comp_fn(method, props)
    groups, data = [], bytearray()
    base = 0x48 + 0xDC
    def pad4():
        while (base + len(data)) % 4: data.append(0)
    if isinstance(path_or_bytes, bytes):
        import io
        f = io.BytesIO(path_or_bytes)
    else:
        f = open(path_or_bytes, "rb")
    dhead = f.read(0x80); f.seek(0)
    pos = 0
    while pos < disc_size:
        b = f.read(chunk); n = len(b)
        pad4()
        off4 = (base + len(data)) // 4
        if not b.strip(b"\0"):
            groups.append((0, 0, 0)); pos += n; continue
        pk = 0; payload = b
        if packer:
            payload = packer(pos, b); pk = len(payload)
        if method == 0:
            c = payload; flag = 0
        else:
            c = comp(payload); flag = 0x80000000
            if rvz and len(c) >= len(payload): c = payload; flag = 0
        data += c
        groups.append((off4, len(c) | (flag if rvz else 0), pk))
        pos += n
    pad4()
    raw = struct.pack(">QQII", 0, disc_size, 0, len(groups))
    gt = b"".join(struct.pack(">III", *g) if rvz else struct.pack(">II", g[0], g[1]) for g in groups)
    def ctab(t): return t if method == 0 else comp(t)
    rawc, gtc = ctab(raw), ctab(gt)
    raw_off = base + len(data); data += rawc
    while (base + len(data)) % 4: data.append(0)
    g_off = base + len(data); data += gtc
    total = base + len(data)
    disc = struct.pack(">IIII", 1, method, 5, chunk) + dhead + struct.pack(">II", 0, 0x30) + struct.pack(">Q", 0) + b"\0" * 20
    disc += struct.pack(">I", 1) + struct.pack(">Q", raw_off) + struct.pack(">I", len(rawc)) + struct.pack(">I", len(groups)) + struct.pack(">Q", g_off) + struct.pack(">I", len(gtc))
    disc += bytes([len(props)]) + bytes(props).ljust(7, b"\0")
    assert len(disc) == 0xDC, len(disc)
    head = (b"RVZ\x01" if rvz else b"WIA\x01") + struct.pack(">III", 0x01000000, 0x00030000 if rvz else 0x00090000, len(disc)) + b"\0" * 20 + struct.pack(">QQ", disc_size, total) + b"\0" * 20
    assert len(head) == 0x48
    with open(out, "wb") as o:
        o.write(head); o.write(disc); o.write(data)

def synth_disc(T):
    """A small synthetic disc (4 MiB) with stored data, padding from the lagged Fibonacci generator (whole sectors, and a run that starts inside a
    sector), and zeros; returns (plain bytes, packer).  Tests RVZ packing and the generator against this file's own python implementation of the description."""
    import random
    r = random.Random(5)
    size = 4 << 20
    plain = bytearray(size)
    plan = {}   # sector index -> list of ("data", bytes) / ("junk", seed, start_in_sector, length)
    plain[0:0x440] = b"GP5E01" + bytes(r.randrange(256) for _ in range(0x440 - 6))
    plain[0x1C:0x20] = bytes([0xC2, 0x33, 0x9F, 0x3D])
    for sec in range(size // SECTOR):
        kind = sec % 4
        o = sec * SECTOR
        if kind == 0:
            d = bytes(r.randrange(256) for _ in range(SECTOR))
            if sec == 0: d = bytes(plain[0:0x440]) + d[0x440:]
            plain[o:o + SECTOR] = d; plan[sec] = [("data", d)]
        elif kind == 1:
            seed = bytes(r.randrange(256) for _ in range(68)); j = lfg_stream(seed, 0, SECTOR); plain[o:o + SECTOR] = j; plan[sec] = [("junk", seed, 0, SECTOR)]
        elif kind == 2:
            seed = bytes(r.randrange(256) for _ in range(68)); head = bytes(r.randrange(256) for _ in range(0x2000)); j = lfg_stream(seed, 0x2000, SECTOR - 0x2000)
            plain[o:o + SECTOR] = head + j; plan[sec] = [("data", head), ("junk", seed, 0x2000, SECTOR - 0x2000)]
        else:
            plan[sec] = [("data", bytes(SECTOR))]
    def packer(pos, chunk_bytes):
        out = bytearray()
        for sec in range(pos // SECTOR, (pos + len(chunk_bytes) + SECTOR - 1) // SECTOR):
            for item in plan.get(sec, [("data", bytes(SECTOR))]):
                if item[0] == "data": out += struct.pack(">I", len(item[1])) + item[1]
                else: out += struct.pack(">I", 0x80000000 | item[3]) + item[1]
        return bytes(out)
    return bytes(plain), packer, size


def mini_iso(game_id=b"GP5E01", total=3 << 20, nfiles=5):
    """A small valid GameCube disc (boot.bin, bi2, apploader stub, a dol stub, an FST with one folder and nfiles files) for the finder tests."""
    import random
    r = random.Random(7)
    img = bytearray(total)
    img[0:6] = game_id; img[0x1C:0x20] = bytes([0xC2, 0x33, 0x9F, 0x3D]); img[0x20:0x20 + 12] = b"MINI TEST DISC"[:12]
    files, pos = [], 0x40000
    for i in range(nfiles):
        n = 0x8000 + i * 0x1000; files.append(("f%d.bin" % i, pos, n)); img[pos:pos + n] = bytes(r.randrange(256) for _ in range(n)); pos += (n + 0x7FFF) & ~0x7FFF
    names = b"".join(f[0].encode() + b"\0" for f in files) + b"dir\0"
    # entries: root, dir (index 1) holding the first file, then files
    count = 2 + len(files)
    fst = bytearray(12 * count)
    fst[0] = 1; fst[8:12] = struct.pack(">I", count)
    noff = 0
    nm = {}
    for f in files: nm[f[0]] = noff; noff += len(f[0]) + 1
    dir_off = noff
    fst[12:24] = bytes([1]) + dir_off.to_bytes(3, "big") + struct.pack(">II", 0, 3)
    for i, f in enumerate(files):
        e = 12 * (2 + i)
        fst[e:e + 12] = bytes([0]) + nm[f[0]].to_bytes(3, "big") + struct.pack(">II", f[1], f[2])
    fst += names
    fst_off = 0x2000 * 0 + 0x30000
    img[fst_off:fst_off + len(fst)] = fst
    img[0x424:0x428] = struct.pack(">I", fst_off); img[0x428:0x42C] = struct.pack(">I", len(fst)); img[0x42C:0x430] = struct.pack(">I", len(fst))
    img[0x420:0x424] = struct.pack(">I", 0x20000)
    return bytes(img), pos

def make_find_tree(T):
    import shutil
    root = f"{T}/find_tree"
    shutil.rmtree(root, ignore_errors=True)
    for d in ("ux0/data/mp5", "ux0/data/mp5/sub", "ux0/download", "ux0/data/other", "uma0/data/mp5", "empty"): os.makedirs(f"{root}/{d}")
    good, end = mini_iso(); pal, _ = mini_iso(b"GP5P01"); gale, _ = mini_iso(b"GALE01")
    # a wrong-region copy that is cut short: the right ID but the last file ends past the end
    trunc = good[:end - 0x6000]
    def w(path, data): open(f"{root}/{path}", "wb").write(data)
    w("ux0/data/mp5/Mario Party 5 (USA).iso", good)             # the good one, odd name
    w("ux0/data/mp5/pal.GCM", pal)                               # wrong region, upper-case extension
    w("ux0/download/melee.iso", gale)
    nk = bytearray(good); nk[0x200:0x204] = b"NKIT"
    w("ux0/download/mp5 copy.nkit.iso", bytes(nk))
    w("ux0/download/cut.iso", trunc)
    w("ux0/data/notes.iso", bytes(range(256)) * 8192)            # a 2 MiB file that is not a disc
    w("ux0/data/mp5/readme.txt", b"hello" * 1000)
    w("uma0/data/mp5/good.iso", good)
    # scenarios: one folder each
    for name, files in {
        "s_good_only": {"a.iso": good},
        "s_pal_only": {"x.iso": pal},
        "s_gale_only": {"x.iso": gale},
        "s_cut_only": {"x.iso": trunc},
        "s_cut_and_pal": {"cut.iso": trunc, "pal.iso": pal},
        "s_notdisc": {"y.iso": bytes(range(256)) * 8192},
        "s_wii": {"w.iso": bytes(0x18) + bytes([0x5D, 0x1C, 0x9E, 0xA3]) + bytes(2 << 20)},
        "s_psp_ciso": {"p.ciso": b"CISO" + struct.pack("<I", 0x18) + bytes(2 << 20)},
        "s_sub": {"sub/deep.iso": good},
        "s_two_formats": {"a.iso": good},
    }.items():
        for rel, data in files.items():
            os.makedirs(os.path.dirname(f"{root}/{name}/{rel}"), exist_ok=True); w(f"{name}/{rel}", data)
    return root, good

def main():
    src, T = sys.argv[1], sys.argv[2]
    os.makedirs(T, exist_ok=True)
    iso = f"{T}/mp5.iso"
    if not os.path.exists(iso) or os.environ.get("REGEN"):
        end = build_iso(src, iso); open(f"{T}/last_end", "w").write(str(end))
    end = int(open(f"{T}/last_end").read())
    jobs = [
        ("mp5.nkit.iso", lambda o: make_nkit(iso, o, end)),
        ("mp5.ciso", lambda o: make_ciso(iso, o)),
        ("mp5.gcz", lambda o: make_gcz(iso, o, 16384)),
        ("mp5_32k.gcz", lambda o: make_gcz(iso, o, 32768)),
        ("mp5_bz2.wia", lambda o: make_wia(iso, o, 2, False, 0x200000)),
        ("mp5_lzma.wia", lambda o: make_wia(iso, o, 3, False, 0x200000)),
        ("mp5_lzma2.wia", lambda o: make_wia(iso, o, 4, False, 0x200000)),
        ("mp5_none.rvz", lambda o: make_wia(iso, o, 0, True, 0x20000)),
        ("mp5_zstd.rvz", lambda o: make_wia(iso, o, 5, True, 0x20000)),
        ("mp5_zstd32k.rvz", lambda o: make_wia(iso, o, 5, True, 0x8000)),
        ("mp5_bz2.rvz", lambda o: make_wia(iso, o, 2, True, 0x20000)),
        ("mp5_lzma.rvz", lambda o: make_wia(iso, o, 3, True, 0x20000)),
    ]
    root, good = make_find_tree(T)
    open(f"{T}/mini.iso", "wb").write(good)
    mini = f"{T}/mini.iso"
    make_ciso(mini, f"{root}/s_two_formats/b.ciso", 0x10000, len(good))
    make_gcz(mini, f"{root}/s_two_formats/c.gcz", 0x4000, len(good))
    make_wia(mini, f"{root}/s_two_formats/d.rvz", 5, True, 0x8000, len(good))
    os.makedirs(f"{root}/s_rvz_only", exist_ok=True)
    make_wia(mini, f"{root}/s_rvz_only/Mario Party 5.RVZ", 5, True, 0x8000, len(good))
    make_wia(mini, f"{root}/s_rvz_only/../s_cut_rvz.rvz.tmp", 5, True, 0x8000, len(good))
    os.makedirs(f"{root}/s_cut_rvz", exist_ok=True)
    rv = open(f"{root}/s_cut_rvz.rvz.tmp", "rb").read(); os.remove(f"{root}/s_cut_rvz.rvz.tmp")
    open(f"{root}/s_cut_rvz/cut.rvz", "wb").write(rv[:len(rv) * 6 // 10])
    plain, packer, ssize = synth_disc(T)
    open(f"{T}/synth.iso", "wb").write(plain)
    for m, nm in ((0, "none"), (5, "zstd"), (3, "lzma")):
        make_wia(plain, f"{T}/synth_{nm}.rvz", m, True, 0x20000, ssize, packer)
    only = sys.argv[3:] 
    for name, fn in jobs:
        p = f"{T}/{name}"
        if only and name not in only: continue
        if os.path.exists(p) and not os.environ.get("REGEN"): continue
        print("making", name, flush=True)
        fn(p + ".tmp"); os.rename(p + ".tmp", p)

main()
