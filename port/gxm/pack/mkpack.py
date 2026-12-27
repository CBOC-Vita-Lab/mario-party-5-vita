#!/usr/bin/env python3
"""Merge / inspect MP5 GXM shader cache files ('MP5G' format, see gxm_shader.cpp and DESIGN.md "Shader cache").
  mkpack.py merge OUT.pack IN1.gxc [IN2.gxc ...]   dedupe by hash (later inputs win), drop torn tail entries, write a pack
  mkpack.py list FILE                               header + one line per entry
The cache a device writes (ux0:data/mp5/shader_cache.gxc, appended one shader per compile) is already a valid pack; merging is for combining
the caches of several play sessions / devices and for dropping entries a newer compiler version has made obsolete (--keep-version).
"""
import struct, sys

MAGIC = 0x4735504D
HDR = struct.Struct('<IIII')        # magic, version, count (informational), reserved
ENT = struct.Struct('<QII')         # hash, size, flags

def read(path):
    data = open(path, 'rb').read()
    if len(data) < HDR.size:
        raise SystemExit(f'{path}: too short')
    magic, ver, _, abi = HDR.unpack_from(data, 0)
    if magic != MAGIC:
        raise SystemExit(f'{path}: bad magic')
    out, pos = {}, HDR.size
    while pos + ENT.size <= len(data):
        h, size, flags = ENT.unpack_from(data, pos)
        end = pos + ENT.size + ((size + 15) & ~15)
        if end > len(data):
            print(f'{path}: torn entry at {pos} dropped', file=sys.stderr)
            break
        out[h] = (flags, data[pos + ENT.size: pos + ENT.size + size])
        pos = end
    return ver, abi, out

def main(argv):
    if len(argv) >= 3 and argv[1] == 'list':
        ver, abi, ents = read(argv[2])
        print(f'version {ver}, abi {abi:08x}, {len(ents)} entries, {sum(len(b) for _, b in ents.values())} bytes of GXP')
        for h, (f, b) in sorted(ents.items()):
            print(f'{h:016x} flags={f} size={len(b)}')
        return 0
    if len(argv) >= 4 and argv[1] == 'merge':
        merged, ver, abi = {}, 1, None
        for p in argv[3:]:
            v, a, e = read(p)
            if abi is not None and (v, a) != (ver, abi):     # the header's reserved word is the build's ABI (translator, shader generator, compiler options, cache version): never mix
                raise SystemExit(f'{p}: cache version {v} abi {a:08x} differs from {ver} abi {abi:08x}; files from different shader settings must not be merged')
            ver, abi = v, a
            merged.update(e)
        with open(argv[2], 'wb') as f:
            f.write(HDR.pack(MAGIC, ver, len(merged), abi))
            for h, (fl, b) in sorted(merged.items()):
                f.write(ENT.pack(h, len(b), fl))
                f.write(b + b'\0' * (((len(b) + 15) & ~15) - len(b)))
        print(f'{argv[2]}: {len(merged)} entries')
        return 0
    print(__doc__)
    return 1

if __name__ == '__main__':
    sys.exit(main(sys.argv))
