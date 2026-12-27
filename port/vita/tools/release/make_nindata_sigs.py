#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Writes nindata_sigs.txt: SHA-1 hashes of 64-byte windows taken from the Nintendo data blobs of the disc (port/runtime/nindata.c).
The file holds only hashes (no Nintendo bytes); check_release_elf.py fails a release ELF in which any such window occurs.

usage: make_nindata_sigs.py <sys/main.dol> <files/dll/bootDll.rel> [out file]"""
import hashlib, struct, sys, os

# name, DOL virtual address (or None), size, REL (section, offset) for REL blobs: keep in step with BLOBS in port/runtime/nindata.c
BLOBS = [
    ("ank8x8_4b", 0x801AD020, 0x2000), ("Ascii8x8_1bpp", 0x801BB05F, 0x800),
    ("refMapData0", 0x801AF800, 0x1240), ("refMapData1", 0x801B0A40, 0x1100), ("refMapData2", 0x801B1B40, 0x2080),
    ("refMapData3", 0x801B3BC0, 0x2080), ("refMapData4", 0x801B5C40, 0x2080),
    ("toonMapData", 0x801B7CC0, 0x880), ("toonMapData2", 0x801B8540, 0x1080),
    ("hiliteData", 0x801B95C0, 0x480), ("hiliteData2", 0x801B9A40, 0x480), ("hiliteData3", 0x801B9EC0, 0x480), ("hiliteData4", 0x801BA340, 0x480),
    ("coveropen_en", 0x801C1A10, 0x1384), ("fatalerror_en", 0x801C2D94, 0x1384), ("loading_en", 0x801C4118, 0x1384),
    ("nodisc_en", 0x801C549C, 0x1384), ("retryerror_en", 0x801C6820, 0x1384), ("wrongdisc_en", 0x801C7BA4, 0x1384),
]
REL_BLOBS = [("nintendoData", 5, 0xC0, 0x307A)]
WIN = 64
KEY = 8


def dol_bytes(dol, va, n):
    offs = struct.unpack(">18I", dol[0:72]); addrs = struct.unpack(">18I", dol[0x48:0x90]); sizes = struct.unpack(">18I", dol[0x90:0xD8])
    for o, a, s in zip(offs, addrs, sizes):
        if s and a <= va and va + n <= a + s:
            return dol[o + va - a:o + va - a + n]
    raise SystemExit(f"address 0x{va:08X} not in a DOL section")


def rel_bytes(rel, sec, off, n):
    tab = struct.unpack(">I", rel[0x10:0x14])[0]
    so, sl = struct.unpack(">II", rel[tab + 8 * sec:tab + 8 * sec + 8])
    so &= ~3
    assert off + n <= sl
    return rel[so + off:so + off + n]


def windows(b, name, want=8, min_distinct=6):
    """up to `want` non-overlapping 64-byte windows with the most distinct byte values (>= min_distinct, so never near-constant ones)."""
    cand = []
    for start in range(0, len(b) - WIN + 1, 8):
        w = b[start:start + WIN]
        if w[:WIN // 2] == w[WIN // 2:]:
            continue   # a repeated half: generic padding / pattern
        d = len(set(w))
        if d >= min_distinct:
            cand.append((d, -start, start, w))
    cand.sort(reverse=True)
    out, used, seen = [], [], set()
    for d, _, start, w in cand:
        if w in seen or any(abs(start - u) < WIN for u in used):
            continue
        seen.add(w); used.append(start)
        ko = max(range(0, WIN - KEY + 1), key=lambda k: (len(set(w[k:k + KEY])), -k))   # the most varied 8 bytes: a quick search key (the sha1 decides)
        out.append((start, hashlib.sha1(w).hexdigest(), ko, w[ko:ko + KEY].hex()))
        if len(out) >= want:
            break
    if len(out) < 3 and min_distinct > 3:   # plain-pixel data (the I4 font): fewer distinct values, take what there is
        return windows(b, name, want, min_distinct - 1)
    return sorted(out)


def main(argv):
    if len(argv) < 3:
        print(__doc__); return 2
    dol = open(argv[1], "rb").read(); rel = open(argv[2], "rb").read()
    out = argv[3] if len(argv) > 3 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "nindata_sigs.txt")
    lines = ["# sha1 of 64-byte windows of the Nintendo data blobs the port reads from the disc (never compiled in); made by make_nindata_sigs.py", "# name offset sha1 keyoffset key8"]
    for name, va, n in BLOBS:
        ws = windows(dol_bytes(dol, va, n), name)
        if not ws: print(f"make_nindata_sigs: {name}: no window with enough variety (blob not covered)")
        lines += [f"{name} {s} {h} {ko} {key}" for s, h, ko, key in ws]
    for name, sec, off, n in REL_BLOBS:
        ws = windows(rel_bytes(rel, sec, off, n), name)
        if not ws: print(f"make_nindata_sigs: {name}: no window with enough variety (blob not covered)")
        lines += [f"{name} {s} {h} {ko} {key}" for s, h, ko, key in ws]
    open(out, "w").write("\n".join(lines) + "\n")
    print(f"make_nindata_sigs: {len(lines) - 2} window hashes -> {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
