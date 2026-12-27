#!/usr/bin/env python3
"""Rename a .gcda tree so that -fprofile-use finds it in THIS build.

GCC looks up <dir>/<absolute object path, "/" written as "#">.gcda. A profile captured by a build in another folder (another machine, a worktree, the
player build dir) therefore matches nothing, and the build silently comes out without PGO. This copies every file to the name the current build asks for.

Usage: remap_gcda.py <profile dir> <build dir> <source root>
       remap_gcda.py --check <profile dir as given to -fprofile-use> <build dir> [minimum percent, default 90]
The check reads build.ninja and FAILS when less than that share of the profile's files is the name some object of this build asks for.

Prints the output folder (<build dir>/pgo-use-<hash of the profile>: a new profile gives new compile commands, so no stale objects) and the file count.
"""
import hashlib
import os
import re
import shutil
import sys

MARK = "#CMakeFiles#"
ANCHORS = ("#src#game#main.c.gcda", "#src#game#hsfdraw.c.gcda", "#port#audio#port_audio.c.gcda", "#port#runtime#os_host.c.gcda")


def mangle(path):
    return path.replace(os.sep, "#")


def check(pgo, build, minimum):
    """Share of the profile's .gcda files that GCC will actually open: one per compile object, named after the object's absolute path."""
    build = os.path.abspath(build)
    have = {n for n in os.listdir(pgo) if n.endswith(".gcda")}
    want = set()
    with open(os.path.join(build, "build.ninja"), errors="replace") as f:
        for line in f:
            if not line.startswith("build "):
                continue
            out = re.split(r"(?<!\$):", line[6:], maxsplit=1)[0]
            out = out.split(" |", 1)[0].strip().replace("$ ", " ").replace("$:", ":").replace("$$", "$")
            if out.endswith((".obj", ".o")):
                want.add(mangle(os.path.normpath(os.path.join(build, out.rsplit(".", 1)[0]))) + ".gcda")
    real = os.path.realpath(build)
    want |= {mangle(real) + n[len(mangle(build)):] for n in want if n.startswith(mangle(build))}
    profiled = {n.replace(mangle(real), mangle(build), 1) for n in have}
    found = len({n.replace(mangle(real), mangle(build), 1) for n in have & want})
    share = 100.0 * found / len(profiled) if profiled else 0.0
    print("MP5 PGO check: %d of %d profile files (%.1f%%) match an object of this build" % (found, len(profiled), share))
    if share < minimum:
        for n in sorted(have - want)[:8]:
            print("  unused: " + n, file=sys.stderr)
        sys.exit("MP5 PGO check FAILED: under %.0f%% of the profile is used: this build would silently lack PGO" % minimum)


def main():
    if sys.argv[1] == "--check":
        check(sys.argv[2], sys.argv[3], float(sys.argv[4]) if len(sys.argv) > 4 else 90.0)
        return
    src, build, root = sys.argv[1], os.path.abspath(sys.argv[2]), os.path.abspath(sys.argv[3])
    names = sorted(n for n in os.listdir(src) if n.endswith(".gcda") and MARK in n)
    rests = [n.split(MARK, 1)[1] for n in names]                      # "<target>.dir#<object path>.gcda"
    heads = [n.split(MARK, 1)[0] for n in names]                      # "<build dir>[#<CMake subdirectory>]"
    old_build = min(heads, key=len) if heads else ""
    old_root = None                                                   # the profiled build's source root ("tmp#mp5-port")
    for rest in rests:
        obj = rest.split(".dir#", 1)[-1]
        for a in ANCHORS:
            if obj.endswith(a):
                old_root = obj[: -len(a)]
                break
        if old_root:
            break
    h = hashlib.sha1()
    for n in names:
        h.update(n.encode())
        with open(os.path.join(src, n), "rb") as f:
            h.update(f.read())
    out = os.path.join(build, "pgo-use-" + h.hexdigest()[:10])
    if os.path.isdir(out):
        shutil.rmtree(out)
    os.makedirs(out)
    new_root = mangle(root).lstrip("#")
    new_build = mangle(build).lstrip("#")
    if old_root and old_root != new_root and not os.environ.get("MP5_PGO_ANY_PATH"):
        # the names could be rewritten, but not GCC's identifiers of static functions, which include the source path: they would all be lost
        sys.exit("remap_gcda.py: this profile was captured from the sources at /%s, this build compiles them at /%s: every static function (the renderer's "
                 "inner loops) would silently get no PGO. Build with port/vita/build-vita.sh (MP5_CANON=/%s), or set MP5_PGO_ANY_PATH=1 to accept it."
                 % (old_root.replace("#", "/"), new_root.replace("#", "/"), old_root.replace("#", "/")))
    count = 0
    for n, head, rest in zip(names, heads, rests):
        sub = head[len(old_build):] if head.startswith(old_build) else ""   # e.g. "#gx#gxm_build": the renderer's targets live in subdirectories
        target, sep, obj = rest.partition(".dir#")
        if not sep:
            continue
        if old_root and obj.startswith(old_root + "#"):                # sources outside the CMake source dir keep their absolute path
            obj = obj[len(old_root) + 1:]
            if obj.startswith("build#vita"):
                obj = new_build + "#" + obj.split("#", 2)[2]
            else:
                obj = new_root + "#" + obj
        # GCC names the file after its working folder as $PWD or getcwd() reports it: under the fixed build path (a symlink) both can occur
        for b in {mangle(build), mangle(os.path.realpath(build))}:
            shutil.copyfile(os.path.join(src, n), os.path.join(out, b + sub + MARK + target + sep + obj))
        count += 1
    if not old_root or not count:
        sys.exit("remap_gcda.py: no usable .gcda names in " + src)
    print(out + ";" + str(count))


if __name__ == "__main__":
    main()
