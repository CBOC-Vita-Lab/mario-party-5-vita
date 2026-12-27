#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Tiny SYNTHETIC disc images (128 KiB, made-up data; no game data) in every container the Vita reads, as seeds for the fuzzers and as a base for the
hand-damaged regression files.  usage: disc_fuzz_seeds.py <out dir>   (writes <out>/<format>/*.bin)
Reuses the converters of disc_fmt_gen.py (the test converters; the source is run without its main())."""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__))
src = open(os.path.join(HERE, "disc_fmt_gen.py")).read().rsplit("\nmain()", 1)[0]
G = {"__name__": "disc_fmt_gen"}
exec(compile(src, "disc_fmt_gen.py", "exec"), G)

SIZE = 0x20000
def tiny_disc(game=b"GP5E01"):
    """128 KiB disc: header, an FST with one folder + 2 files, file data (text-like, so it compresses), a padding sector from the lagged Fibonacci generator."""
    img = bytearray(SIZE)
    img[0:6] = game; img[0x1C:0x20] = bytes([0xC2, 0x33, 0x9F, 0x3D]); img[0x20:0x2C] = b"SYNTH TINY  "
    files = [("a.bin", 0x4000, 0x2000), ("b.bin", 0x8000, 0x1800)]
    names = b"a.bin\0b.bin\0dir\0"
    fst = bytearray(12 * 4); fst[0] = 1; fst[8:12] = struct.pack(">I", 4)
    fst[12:24] = bytes([1]) + (12).to_bytes(3, "big") + struct.pack(">II", 0, 3)
    fst[24:36] = bytes([0]) + (0).to_bytes(3, "big") + struct.pack(">II", files[0][1], files[0][2])
    fst[36:48] = bytes([0]) + (6).to_bytes(3, "big") + struct.pack(">II", files[1][1], files[1][2])
    fst += names
    img[0x1000:0x1000 + len(fst)] = fst
    img[0x424:0x428] = struct.pack(">I", 0x1000); img[0x428:0x42C] = struct.pack(">I", len(fst)); img[0x42C:0x430] = struct.pack(">I", len(fst))
    for n, o, l in files:
        img[o:o + l] = (b"synthetic %s data line. " % n.encode() * (l // 20 + 1))[:l]
    seed = bytes((i * 37 + 11) & 255 for i in range(68))
    junk = G["lfg_stream"](seed, 0, 0x8000)
    img[0x18000:0x20000] = junk
    plan = {s: [("data", bytes(img[s * 0x8000:(s + 1) * 0x8000]))] for s in range(4)}
    plan[3] = [("junk", seed, 0, 0x8000)]
    def packer(pos, chunk):
        out = bytearray()
        for sec in range(pos // 0x8000, (pos + len(chunk) + 0x7FFF) // 0x8000):
            for it in plan[sec]:
                if it[0] == "data": out += struct.pack(">I", len(it[1])) + it[1]
                else: out += struct.pack(">I", 0x80000000 | it[3]) + it[1]
        return bytes(out)
    return bytes(img), packer

def main():
    out = sys.argv[1]
    plain, packer = tiny_disc()
    tmp = os.path.join(out, "_plain.iso"); os.makedirs(out, exist_ok=True); open(tmp, "wb").write(plain)
    def d(name):
        p = os.path.join(out, name); os.makedirs(p, exist_ok=True); return p
    open(d("iso") + "/plain.bin", "wb").write(plain)
    G["make_nkit"](tmp, d("iso") + "/nkit.bin", SIZE)
    G["make_ciso"](tmp, d("ciso") + "/c8000.bin", 0x8000, SIZE)
    G["make_ciso"](tmp, d("ciso") + "/c10000.bin", 0x10000, SIZE)
    G["make_gcz"](tmp, d("gcz") + "/g4000.bin", 0x4000, SIZE)
    G["make_gcz"](tmp, d("gcz") + "/g8000.bin", 0x8000, SIZE)
    for m, nm in ((0, "none"), (2, "bzip2"), (3, "lzma"), (4, "lzma2")):
        G["make_wia"](tmp, d("wia") + f"/{nm}.bin", m, False, 0x8000, SIZE)
    for m, nm in ((0, "none"), (2, "bzip2"), (3, "lzma"), (4, "lzma2"), (5, "zstd")):
        G["make_wia"](tmp, d("rvz") + f"/{nm}.bin", m, True, 0x8000, SIZE)
        G["make_wia"](plain, d("rvz") + f"/{nm}_packed.bin", m, True, 0x8000, SIZE, packer)
    os.remove(tmp)

# ---- hand-damaged files: each one is a bug the review of the readers found (expected results: vita/tests/disc_damage_test.c) ----------------------------------------
def regress(out):
    r = os.path.join(out, "regress"); os.makedirs(r, exist_ok=True)
    def rd(rel): return bytearray(open(os.path.join(out, rel), "rb").read())
    def wr(name, b): open(os.path.join(r, name + ".bin"), "wb").write(bytes(b))
    be32 = lambda b, o, v: b.__setitem__(slice(o, o + 4), struct.pack(">I", v))
    be64 = lambda b, o, v: b.__setitem__(slice(o, o + 8), struct.pack(">Q", v))
    # GCZ: the last block starts after the end of the data
    b = rd("gcz/g4000.bin"); n = struct.unpack_from("<I", b, 28)[0]; comp = struct.unpack_from("<Q", b, 8)[0]
    b[32 + 8 * (n - 1):32 + 8 * n] = struct.pack("<Q", comp + 1000); wr("gcz_block_past_data", b)
    # GCZ: a compressed block that starts where the next one starts (no bytes at all)
    b = rd("gcz/g4000.bin"); b[32 + 8 * 1:32 + 8 * 2] = b[32:32 + 8]; wr("gcz_empty_block", b)
    # GCZ: file stops inside the block table
    wr("gcz_cut_in_table", rd("gcz/g4000.bin")[:40])
    # GCZ: a block size bigger than anything Dolphin writes (and a block count that does not fit the file)
    b = rd("gcz/g4000.bin"); b[24:28] = struct.pack("<I", 0x800000); wr("gcz_block_8mib", b)
    # CISO: file stops inside the block map
    wr("ciso_cut_in_map", rd("ciso/c8000.bin")[:0x100])
    # WIA / RVZ (no compression: the tables are plain, so they can be patched): header = 0x48 + 0xDC, raw table / group table offsets inside it
    for kind, rel in (("rvz", "rvz/none.bin"), ("wia", "wia/none.bin")):
        b = rd(rel); w = 0x48
        wr(f"{kind}_cut_in_header", b[:0x60])
        c = bytearray(b); be32(c, w + 12, 0x400000); wr(f"{kind}_chunk_4mib", c)                       # a chunk size the Vita refuses
        c = bytearray(b); be32(c, w + 0xC4, 0x400000); wr(f"{kind}_ngrp_huge", c)                       # a group count far beyond the disc
        c = bytearray(b); roff = struct.unpack_from(">Q", c, w + 0xB8)[0]
        be64(c, roff, 0xFFFFFFFFFFFF8000); be64(c, roff + 8, 0x20000); wr(f"{kind}_raw_wraps", c)      # offset + size wraps around 2^64
        c = bytearray(b); goff = struct.unpack_from(">Q", c, w + 0xC8)[0]; gw = 12 if kind == "rvz" else 8
        be32(c, goff + gw * 1 + 4, 0x7FFFFFFF if kind == "rvz" else 0xFFFFFFFF); wr(f"{kind}_group_size_huge", c)   # one group claims 2 GiB
        c = bytearray(b); be32(c, goff + gw * 1, 0xFFFFFFFF); wr(f"{kind}_group_off_huge", c)           # one group starts at 16 GiB
    # RVZ packed: the packed size of a group is bigger than two blocks
    b = rd("rvz/none_packed.bin"); w = 0x48; goff = struct.unpack_from(">Q", b, w + 0xC8)[0]; be32(b, goff + 12 * 3 + 8, 0x7FFFFFF0); wr("rvz_packed_size_huge", b)
    # RVZ packed with a stored run longer than the group / a padding run longer than the group
    b = rd("rvz/none_packed.bin"); goff = struct.unpack_from(">Q", b, w + 0xC8)[0]; off4 = struct.unpack_from(">I", b, goff + 12 * 0)[0]
    be32(b, off4 * 4, 0x7FFFFFFF); wr("rvz_packed_run_long", b)
    b = rd("rvz/none_packed.bin"); off4 = struct.unpack_from(">I", b, goff + 12 * 3)[0]; be32(b, off4 * 4, 0xFFFFFFFF); wr("rvz_packed_junk_long", b)
    # a compressed table that does not decompress, and one with a random byte flipped in the middle of the compressed data
    for nm in ("zstd", "lzma", "lzma2", "bzip2"):
        b = rd(f"rvz/{nm}_packed.bin"); roff = struct.unpack_from(">Q", b, w + 0xB8)[0]
        for i in range(8): b[roff + i] ^= 0x5A
        wr(f"rvz_{nm}_table_garbage", b)
    # FST: the file table of the disc lists more entries than it has bytes
    b = rd("iso/plain.bin"); be32(b, 0x1008, 0x7FFFFFFF); wr("iso_fst_count_huge", b)
    b = rd("iso/plain.bin"); be32(b, 0x428, 0xFFFFFFF0); wr("iso_fst_size_huge", b)
    b = rd("iso/plain.bin"); be32(b, 0x1000 + 24 + 4, 0x1FFF0); be32(b, 0x1000 + 24 + 8, 0x40000); wr("iso_file_past_end", b)

main()
regress(sys.argv[1])
