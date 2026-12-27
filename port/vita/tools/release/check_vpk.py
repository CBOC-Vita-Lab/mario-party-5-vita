#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Check a Mario Party 5 Vita VPK before release (a VPK is a zip).
usage: check_vpk.py <file.vpk> [--generic-art <GENERIC_ART.sha256>] [--elf <mp5_vita>] [--elf-check]
Fails when: eboot.bin / sce_sys/param.sfo / sce_sys/icon0.png / LiveArea contents or the docs and licence texts (docs/*, docs/licenses/*) are missing; the archive holds disc data (.iso, .gcm, .bnr, .dol, GP5E01), absolute or
'..' names or a duplicate name; the LiveArea art differs from the generic art list (a personal --banner build); or, with --elf <path> (or --elf-check), the
ELF contains forbidden test names. Exit 0 = ok, 1 = problems, 2 = usage."""
import os, sys, zipfile, hashlib, subprocess, tempfile

REQUIRED = [
    "eboot.bin",
    "sce_sys/param.sfo",
    "sce_sys/icon0.png",
    "sce_sys/livearea/contents/bg0.png",
    "sce_sys/livearea/contents/startup.png",
    "sce_sys/livearea/contents/template.xml",
    "docs/README.md",
    "docs/INSTALL.md",
    "docs/CONTROLS.md",
    "docs/KNOWN-ISSUES.md",
    "docs/THIRD_PARTY_NOTICES.md",
    "docs/licenses/GPL-3.0.txt",
    "docs/licenses/LGPL-3.0.txt",
    "docs/licenses/taiHEN-MIT.txt",
]
BAD_EXT = (".iso", ".gcm", ".bnr", ".dol", ".rel", ".rvz", ".ciso", ".gcz", ".wia", ".nkit")


def check(vpk, art_list=None, elf_check=False, elf_path=None):
    problems = []
    try:
        z = zipfile.ZipFile(vpk)
    except (OSError, zipfile.BadZipFile) as e:
        return ["not a readable zip: %s" % e]
    names = [i.filename for i in z.infolist()]
    seen = set()
    for n in names:
        if n.startswith("/") or ".." in n.split("/") or "\\" in n:
            problems.append("unsafe name: " + n)
        if n.casefold() in seen:
            problems.append("duplicate name: " + n)
        seen.add(n.casefold())
        low = n.casefold()
        if low.endswith(BAD_EXT) or "gp5e01" in low:
            problems.append("game data in package: " + n)
    for r in REQUIRED:
        if r not in names:
            problems.append("missing: " + r)
    for n in names:
        if n.startswith("docs/") and not os.environ.get("MP5_ALLOW_PERF_TBD") and any(t in z.read(n) for t in (b"PERF_TBD", b"@@MEASURE@@")):
            problems.append("unfilled performance placeholder (PERF_TBD / @@MEASURE@@) in " + n)
    if art_list:
        want = {}
        for line in open(art_list, encoding="utf-8").read().splitlines():
            if line.strip():
                d, _, n = line.partition("  ")
                want[n] = d.lower()
        for n, d in want.items():
            if n in names and hashlib.sha256(z.read(n)).hexdigest() != d:
                problems.append("LiveArea art is not the generic art (personal --banner build?): " + n)
    here = os.path.dirname(os.path.abspath(__file__))
    if elf_path is not None:
        if not os.path.isfile(elf_path):
            problems.append("missing --elf file: " + elf_path)
        else:
            r = subprocess.run([sys.executable, "-I", os.path.join(here, "check_release_elf.py"), elf_path], capture_output=True, text=True)
            if r.returncode != 0:
                msg = (r.stdout or r.stderr).strip().splitlines()[0] if (r.stdout or r.stderr).strip() else f"exit {r.returncode}"
                problems.append("elf: " + msg)
    elif elf_check and "eboot.bin" in names:
        with tempfile.TemporaryDirectory() as t:
            p = os.path.join(t, "eboot.bin")
            open(p, "wb").write(z.read("eboot.bin"))
            r = subprocess.run([sys.executable, "-I", os.path.join(here, "check_release_elf.py"), p], capture_output=True, text=True)
            if r.returncode != 0:
                msg = (r.stdout or r.stderr).strip().splitlines()[0] if (r.stdout or r.stderr).strip() else f"exit {r.returncode}"
                problems.append("eboot.bin: " + msg)
    return problems


def main(argv):
    a = list(argv[1:])
    art = None
    elf = False
    elf_path = None
    if "--elf-check" in a:
        elf = True
        a.remove("--elf-check")
    if "--elf" in a:
        k = a.index("--elf")
        if k + 1 >= len(a):
            print(__doc__)
            return 2
        elf_path = a[k + 1]
        del a[k:k + 2]
    if "--generic-art" in a:
        k = a.index("--generic-art")
        if k + 1 >= len(a):
            print(__doc__)
            return 2
        art = a[k + 1]
        del a[k:k + 2]
    if len(a) != 1:
        print(__doc__)
        return 2
    p = check(a[0], art, elf, elf_path)
    if p:
        print("check_vpk: FAILED")
        for x in p:
            print("- " + x)
        return 1
    print("check_vpk: %s ok" % a[0])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
