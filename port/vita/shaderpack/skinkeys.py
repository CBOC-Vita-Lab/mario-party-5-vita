#!/usr/bin/env python3
"""The other forms of every skinned vertex shader of a key list (GPU skinning of HSF meshes, src/game/hsfskin.c).

  skinkeys.py KEYS.dump [-o OUT.dump] [--from-plain]

A skinned vertex program exists in six forms: palettes of 24, 44 or 64 bones, each for up to two or up to four bones a vertex (VsKey::perVtxPos 9..14).
Which one a scene asks for depends on the character on screen, so a harvest that met one player's program misses another's.  This adds the
missing forms of each skinned text in the list.  --from-plain also makes the skinned forms (two bones a vertex) of every ordinary vertex shader
that has a position matrix: for a list harvested before GPU skinning existed; most of those are never asked for.
The text must be the generator's byte for byte (vgx_shadergen.cpp): port/tests/skinkeys_test.sh compares.  The .scenes file, if any, is extended too.
"""
import re, struct, sys, os

ROWS = {0: 72, 2: 192, 4: 132}      # perVtxPos - 9 (without the weights' bit) -> rows of u_pal
TWO = ("  float sh = floor(a_tex7.x * 0.00390625);\n  int i0 = int(floor(a_tex7.x - sh * 256.0 + 0.5));\n  int i1 = int(sh);\n  float w1 = a_tex7.y;\n  float w0 = 1.0 - w1;\n"
       + "".join(f"  vec4 R{r} = u_pal[i0 + {r}] * w0 + u_pal[i1 + {r}] * w1;\n" for r in range(3)))
FOUR = ("  vec4 sf = floor(a_tex7.xxxx * vec4(1.0, 0.015625, 0.000244140625, 0.000003814697265625));\n  vec4 sb = floor((sf - vec4(sf.yzw, 0.0) * 64.0) * 3.0 + 0.5);\n"
        "  vec3 sg = floor(a_tex7.yyy * vec3(1.0, 0.00390625, 0.0000152587890625));\n  vec3 sw = (sg - vec3(sg.yz, 0.0) * 256.0) * 0.003921568627;\n"
        "  float w0 = 1.0 - sw.x - sw.y - sw.z;\n  int i0 = int(sb.x);\n  int i1 = int(sb.y);\n  int i2 = int(sb.z);\n  int i3 = int(sb.w);\n"
        + "".join(f"  vec4 R{r} = u_pal[i0 + {r}] * w0 + u_pal[i1 + {r}] * sw.x + u_pal[i2 + {r}] * sw.y + u_pal[i3 + {r}] * sw.z;\n" for r in range(3)))
POS = "  vec4 bp = vec4(a_pos.xyz, 1.0);\n  vec4 p = vec4(dot(R0, bp), dot(R1, bp), dot(R2, bp), 1.0);\n"
NRM = "  vec3 sn = vec3(dot(R0.xyz, a_nrm), dot(R1.xyz, a_nrm), dot(R2.xyz, a_nrm));\n"
LEN = "  sn *= inversesqrt(max(dot(sn, sn), 1.0e-12));\n"
MAIN = "void main() {\n  vec4 p = vec4(a_pos.xyz, 1.0);\n"
PAL = re.compile(r"uniform vec4 u_pal\[(72|132|192)\];\n")

def skinned(t):
    return PAL.search(t) is not None and (TWO in t or FOUR in t)

def siblings(t):
    """all six forms of a skinned text, itself among them"""
    base = t.replace(FOUR, TWO)
    out = []
    for rows in ROWS.values():
        b = PAL.sub(f"uniform vec4 u_pal[{rows}];\n", base, count=1)
        out += [b, b.replace(TWO, FOUR)]
    return out

def from_plain(t):
    """the skinned form (24 bones, two a vertex) of an ordinary text, or None"""
    if "u_pal" in t or "a_tex7" in t or "gl_PointSize" in t or MAIN not in t or "uniform vec4 u_mv[" not in t or "bv1" in t:
        return None
    lines = t.split("\n")
    at = max(i for i, l in enumerate(lines) if l.startswith("attribute "))
    lines.insert(at + 1, "attribute vec2 a_tex7;")
    t = "\n".join(lines).replace("uniform vec4 u_mv[", "uniform vec4 u_pal[72];\nuniform vec4 u_mv[", 1)
    head, body = t.split(MAIN)
    coord = "vec4(a_nrm.xy, " in body
    body = body.replace("vec4(a_pos.xy, a_pos.z, 1.0)", "vec4(p.xy, p.z, 1.0)").replace("vec4(a_pos.xy, 1.0, 1.0)", "vec4(p.xy, 1.0, 1.0)").replace("a_nrm", "sn")
    return head + "void main() {\n" + TWO + POS + ((NRM + (LEN if coord else "")) if "attribute vec3 a_nrm;" in head else "") + body

def main(argv):
    args = [a for a in argv[1:] if a != "--from-plain"]
    plain = "--from-plain" in argv
    out = None
    if "-o" in args:
        i = args.index("-o"); out = args[i + 1]; del args[i:i + 2]
    if len(args) != 1:
        print(__doc__); return 1
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    from mkkeys import read_dump
    word, gen, recs = read_dump(args[0])
    have = set(recs)
    add, met = [], 0
    for kind, text in recs:
        if kind != 1:
            continue
        t = text.decode()
        nul = t.endswith("\0")
        t = t.rstrip("\0")
        forms = []
        if skinned(t):
            met += 1
            forms = siblings(t)
        elif plain:
            s = from_plain(t)
            forms = [f for f in siblings(s) if TWO in f] if s else []
        for f in forms:
            r = (1, (f + ("\0" if nul else "")).encode())
            if r not in have:
                have.add(r); add.append(r)
    print(f"{len(recs)} texts, {met} skinned vertex shaders, {len(add)} forms added")
    if out:
        with open(out, "wb") as f:
            f.write(b"MHSHTXT1" + struct.pack("<QII", word, gen, 0))
            for kind, text in recs + add:
                f.write(struct.pack("<II", kind, len(text)) + text + b"\0" * (-len(text) & 3))
    return 0

if __name__ == "__main__":
    sys.exit(main(sys.argv))
