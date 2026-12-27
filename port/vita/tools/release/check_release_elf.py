#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Pre-package check of a Mario Party 5 Vita RELEASE ELF (MP5_PLAYER=1): fail when test-only code or local paths are still inside.
Adapted from Melee HD tools/check_release_elf.py.

usage: check_release_elf.py <eboot elf> [--allow NAME ...]
       check_release_elf.py --symbols <file with one symbol/string per line> [--allow NAME ...]   (used by the unit test)

Forbidden (any byte of the file, so symbols, string tables and literals are all found):
  exit_trace, __wrap_abort   test-build exit tracer and link wraps
  MP5_TEST_                  test hooks (MP5_TEST_TURNS, MP5_TEST_DESYNC_AT ...)
  MP5_NET_                   every MP5_NET_* switch (record/replay, digest and state logs, determinism, self-test, and the headless test driver's ROLE/HOST/SEATS/...)
  MP5_SAMPLER, MP5_PROF      on-device sampler and per-system timing (both compile to nothing in a release build)
  MP5_HARVEST_COMPILE, MP5_MISS_LOG   shader-pack harvest mode and the shader miss log (test builds only)
  shot_at_s                  in-app screenshot hook (task P10)
  input.txt                  the scripted pad file (ux0:data/mp5/input.txt)
  MP5_PIC_CHECK, MP5_PROBE_  periodic picture check and renderer probes (test builds only)
  /Users/ /home/             local build paths
Advisory only (printed, exit status unchanged): MP5_AUTOEXIT, MP5_BOOT_SCENE, MP5_HARVEST_LOG, MP5_WATCHDOG_DUMP (switches read through config or the environment; the release allowlist ignores them, and a console has no environment), and the many GXV_* / MLH_* names of the shared renderer and network code (strings only, inert in a release; counted, not forbidden).
  Nintendo data blobs: nindata_sigs.txt (next to this script) holds SHA-1 hashes of 64-byte windows of the OS font, error-screen pictures, sprite maps and the boot logo,
  taken from the disc (make_nindata_sigs.py). Any ELF byte range that hashes to one of them fails the check: that data must be read from the player's disc at run time, never shipped.
Exit status 0 = clean, 1 = found, 2 = usage."""
import hashlib
import os
import sys

SIGS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "nindata_sigs.txt")
WIN = 64

FORBIDDEN = ["exit_trace", "__wrap_abort", "MP5_TEST_", "MP5_NET_", "MP5NET_", "MP5_SAMPLER", "MP5_PROF", "MP5_HARVEST_COMPILE", "MP5_MISS_LOG", "shot_at_s", "MP5_PIC_CHECK", "MP5_PROBE_", "input.txt", "/Users/", "/home/"]
ADVISORY = ["MP5_AUTOEXIT", "MP5_BOOT_SCENE", "MP5_HARVEST_LOG", "MP5_WATCHDOG_DUMP", "GXV_", "MLH_"]


def contexts(data, needle, limit=4):
    out, start = [], 0
    while len(out) < limit:
        i = data.find(needle, start)
        if i < 0:
            break
        a, b = i, i + len(needle)
        while a > 0 and a > i - 48 and 0x20 <= data[a - 1] < 0x7F:
            a -= 1
        while b < len(data) and b < i + len(needle) + 48 and 0x20 <= data[b] < 0x7F:
            b += 1
        out.append((i, data[a:b].decode("ascii", "replace")))
        start = i + 1
    return out


def scan(data, allow=()):
    """Return the list of forbidden names found in data (bytes)."""
    return [n for n in FORBIDDEN if n not in allow and data.count(n.encode())]


def load_sigs(path=SIGS):
    """[(blob name, offset in blob, sha1 hex, key offset in the window, 8-byte key)]"""
    sigs = []
    with open(path) as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            name, off, hx, ko, key = line.split()
            sigs.append((name, int(off), hx, int(ko), bytes.fromhex(key)))
    return sigs


def scan_blobs(data, sigs):
    """Return [(file offset, blob name, offset in blob)] for every 64-byte window of data that is a known Nintendo blob window
    (find the 8-byte key of a window, then compare the SHA-1 of the whole 64 bytes)."""
    hits = []
    for name, off, hx, ko, key in sigs:
        start = 0
        while True:
            k = data.find(key, start)
            if k < 0:
                break
            start = k + 1
            i = k - ko
            if i >= 0 and hashlib.sha1(data[i:i + WIN]).hexdigest() == hx:
                hits.append((i, name, off))
    return hits


def main(argv):
    args = list(argv[1:])
    allow = set()
    while "--allow" in args:
        k = args.index("--allow")
        if k + 1 >= len(args):
            print(__doc__)
            return 2
        allow.add(args[k + 1])
        del args[k:k + 2]
    symbols = False
    if "--symbols" in args:
        symbols = True
        args.remove("--symbols")
    if len(args) != 1:
        print(__doc__)
        return 2
    path = args[0]
    with open(path, "rb") as f:
        data = f.read()
    if data[:4] == b"SCE\x00":
        print(f"check_release_elf: {path} is a signed/compressed SELF (SCE\\0) and cannot be scanned directly; pass the ELF (mp5_vita)")
        return 2
    if not symbols and data[:4] != b"\x7fELF":
        print(f"check_release_elf: {path} is not an ELF file")
        return 2
    found = scan(data, allow)
    for name in found:
        print(f"check_release_elf: FOUND {name!r} {data.count(name.encode())}x in {path}")
        for off, ctx in contexts(data, name.encode()):
            print(f"    @0x{off:08x}: {ctx}")
    blobs = []
    if not symbols or os.environ.get("MP5_CHECK_BLOBS"):
        if not os.path.exists(SIGS):
            print(f"check_release_elf: {SIGS} is missing: cannot check for Nintendo data")
            return 2
        blobs = scan_blobs(data, load_sigs())
        names = sorted({b[1] for b in blobs})
        for off, name, boff in blobs[:12]:
            print(f"check_release_elf: FOUND Nintendo data '{name}' (+0x{boff:x}) at file offset 0x{off:08x} in {path}")
        if blobs:
            print(f"check_release_elf: {len(blobs)} window(s) of {len(names)} Nintendo blob(s): {', '.join(names)}: this data must be read from the disc at run time")
    for name in ADVISORY:
        if name not in allow and data.count(name.encode()):
            print(f"check_release_elf: note: {name!r} present (ignored by the release config allowlist)")
    if found or blobs:
        if not found:
            return 1
        print(f"check_release_elf: {len(found)} forbidden name(s): this is not a release build (MP5_PLAYER=ON and the release #ifdefs)")
        return 1
    print(f"check_release_elf: {path}: clean")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
