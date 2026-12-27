#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""REQUIRED release step: do the pictures from the console show anything?

usage: check_pictures.py <folder> [log ...] [--allow-black NAME ...]

<folder> holds the shots a hardware run wrote (ux0:data/mp5/shots, config.txt shot_at_s=...; .ppm, .ppm.gz or .png) and the run's log.
Accepted layouts, one or many runs:  run.log + run-shot-12.png   |   run.log + run/shot-12.ppm.gz   |   one log + shot-12.ppm.gz beside it.
Without log arguments every *.log / log*.txt under the folder is read.

FAIL (exit 1): a shot that is black (under 0.5 % of it lit) or one flat colour (99.5 % within 6 steps), is not 960x544, or cannot be read; a shot the
log asked for or announced that is not there; a run without shots; a log saying a shader "will draw black".  Exit 2 = nothing to check.
--allow-black NAME accepts that one shot file (a fade or a loading screen, looked at by a person).  A pass says the pictures are not empty, not
that they are right: look at them."""
import argparse
import gzip
import os
import re
import struct
import sys
import zlib

EXT = (".ppm", ".ppm.gz", ".png")
SHOT = re.compile(r"(?:^|-)(shot-\d+)\.(?:ppm|ppm\.gz|png)$")


def read_ppm(data):
    m = re.match(rb"P6\s+(\d+)\s+(\d+)\s+(\d+)\s", data)
    if not m or int(m.group(3)) != 255:
        raise ValueError("not an 8-bit P6 file")
    w, h = int(m.group(1)), int(m.group(2))
    px = data[m.end():]
    if len(px) < w * h * 3:
        raise ValueError("cut short")
    return w, h, 3, px


def read_png(data):
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("not a PNG")
    at, idat, head = 8, [], None
    while at + 8 <= len(data):
        n, kind = struct.unpack(">I4s", data[at:at + 8])
        body = data[at + 8:at + 8 + n]
        if kind == b"IHDR":
            head = struct.unpack(">IIBBBBB", body)
        elif kind == b"IDAT":
            idat.append(body)
        at += 12 + n
    if not head or head[2] != 8 or head[3] not in (2, 6) or head[6]:
        raise ValueError("only 8-bit RGB / RGBA, not interlaced")
    w, h, bpp = head[0], head[1], 3 if head[3] == 2 else 4
    raw, line = zlib.decompress(b"".join(idat)), w * bpp
    if len(raw) < (line + 1) * h:
        raise ValueError("cut short")
    out, prev = bytearray(), bytearray(line)
    for y in range(h):
        f, row = raw[y * (line + 1)], bytearray(raw[y * (line + 1) + 1:(y + 1) * (line + 1)])
        if f == 1:
            for i in range(bpp, line):
                row[i] = (row[i] + row[i - bpp]) & 255
        elif f == 2:
            row = bytearray((a + b) & 255 for a, b in zip(row, prev))
        elif f == 3:
            for i in range(line):
                row[i] = (row[i] + (((row[i - bpp] if i >= bpp else 0) + prev[i]) >> 1)) & 255
        elif f == 4:
            for i in range(line):
                a, b, c = (row[i - bpp], prev[i], prev[i - bpp]) if i >= bpp else (0, prev[i], 0)
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                row[i] = (row[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        elif f:
            raise ValueError("bad filter")
        out += row
        prev = row
    return w, h, bpp, bytes(out)


def judge(path):
    """(problem or None, description)"""
    try:
        with open(path, "rb") as f:
            data = f.read()
        if path.endswith(".gz"):
            data = gzip.decompress(data)
        w, h, bpp, px = (read_png if path.endswith(".png") else read_ppm)(data)
    except (OSError, ValueError, EOFError, zlib.error) as e:
        return "unreadable (%s)" % e, ""
    s = [px[(y * w + x) * bpp:(y * w + x) * bpp + 3] for y in range(1, h, 4) for x in range(1, w, 4)]
    n = len(s)
    lit = sum(1 for p in s if max(p) > 8) / n
    mid = [sorted(p[k] for p in s)[n // 2] for k in range(3)]
    flat = sum(1 for p in s if all(abs(p[k] - mid[k]) <= 6 for k in range(3))) / n
    desc = "lit %3.0f%%  middle colour %d,%d,%d" % (lit * 100, *mid)
    if lit < 0.005:
        return "BLACK", desc
    if flat >= 0.995:
        return "UNIFORM", desc
    if (w, h) != (960, 544):
        return "size %dx%d, not 960x544" % (w, h), desc
    return None, desc


def read_log(path):
    """asked shot names {name: scene}, count of [pic] warnings, shader warning seen"""
    want, scene, pic, black_shader = {}, "?", 0, False
    with open(path, "rb") as f:
        for line in f.read().decode("utf-8", "replace").splitlines():
            m = re.search(r"\[ovl\] frame \d+: enter (\S+)", line)
            if m:
                scene = m.group(1)
            m = re.search(r"\[shots\] shot_at_s=([0-9, ]+?):", line)
            if m:
                for t in re.findall(r"\d+", m.group(1))[:16]:
                    want.setdefault("shot-%d" % int(t), "never taken")
            m = re.search(r"\[mark\] shot (?:failed )?(shot-\d+)\.ppm", line)
            if m:
                want[m.group(1)] = scene
            pic += "[pic] BLACK" in line or "[pic] UNIFORM" in line
            black_shader = black_shader or "will draw black" in line
    return want, pic, black_shader


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("folder")
    ap.add_argument("logs", nargs="*")
    ap.add_argument("--allow-black", action="append", default=[], metavar="NAME")
    a = ap.parse_args(argv)
    images, logs = [], list(a.logs)
    for d, _, files in os.walk(a.folder):
        for f in files:
            if SHOT.search(f):
                images.append(os.path.join(d, f))
            elif not a.logs and (f.endswith(".log") or (f.startswith("log") and f.endswith(".txt"))):
                logs.append(os.path.join(d, f))
    images, logs = sorted(os.path.abspath(p) for p in images), sorted(os.path.abspath(p) for p in logs)
    if not logs or not images:
        print("check_pictures: %d log(s), %d shot(s): nothing to check, so nothing passed" % (len(logs), len(images)))
        return 2
    bad, used = [], set()

    def show(path, scene):
        name = os.path.relpath(path, a.folder)
        problem, desc = judge(path)
        if problem in ("BLACK", "UNIFORM") and os.path.basename(path) in a.allow_black:
            desc, problem = desc + "  (%s, allowed by hand)" % problem, None
        print("  %-4s %-28s %-16s %s" % ("ok" if not problem else "FAIL", name, scene, problem or desc))
        if problem:
            bad.append("%s (%s): %s" % (name, scene, problem))

    for log in logs:
        d, stem = os.path.dirname(log), os.path.splitext(os.path.basename(log))[0]
        alone = sum(os.path.dirname(p) == d for p in logs) == 1
        want, pic, black_shader = read_log(log)
        print("run %s" % os.path.relpath(log, a.folder))
        if not want:
            bad.append("%s: the run asked for no shots (shot_at_s)" % stem)
        for name in sorted(want, key=lambda n: int(n[5:])):
            cand = [os.path.join(d, stem + "-" + name + e) for e in EXT] + [os.path.join(d, stem, name + e) for e in EXT]
            if alone:
                cand += [os.path.join(d, name + e) for e in EXT] + [p for p in images if os.path.basename(p) in [name + e for e in EXT]]
            found = next((p for p in cand if p in images), None)
            if found:
                used.add(found)
                show(found, want[name])
            else:
                print("  FAIL %-28s %-16s MISSING" % (name, want[name]))
                bad.append("%s %s (%s): missing" % (stem, name, want[name]))
        if black_shader:
            bad.append('%s: the log has a "will draw black" shader warning' % stem)
        if pic:
            print("  note: %d [pic] BLACK / UNIFORM line(s) in this log (MP5_PIC_CHECK)" % pic)
    rest = [p for p in images if p not in used]
    if rest:
        print("shots no log speaks of")
        for p in rest:
            show(p, "?")
    if bad:
        print("check_pictures: FAIL, %d problem(s)" % len(bad))
        for b in bad:
            print("  " + b)
        return 1
    print("check_pictures: PASS (%d shots, %d run(s)). Not empty is not the same as right: look at them." % (len(images), len(logs)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
