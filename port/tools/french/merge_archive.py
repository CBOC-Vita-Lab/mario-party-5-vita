#!/usr/bin/env python3
"""Copy reviewed entries from a local European data archive into a USA archive."""
import argparse
import struct
from pathlib import Path


def unpack_archive(path):
    data = path.read_bytes()
    if len(data) < 4:
        raise ValueError(f"{path}: truncated archive")
    count = struct.unpack_from(">I", data)[0]
    if not count or count > 65535 or 4 + 4 * count > len(data):
        raise ValueError(f"{path}: invalid archive entry count")
    offsets = list(struct.unpack_from(f">{count}I", data, 4))
    if offsets[0] < 4 + 4 * count or offsets != sorted(offsets) or offsets[-1] > len(data):
        raise ValueError(f"{path}: invalid archive offsets")
    ends = offsets[1:] + [len(data)]
    return [data[a:b] for a, b in zip(offsets, ends)]


def pack_archive(entries):
    result = bytearray(4 + 4 * len(entries))
    struct.pack_into(">I", result, 0, len(entries))
    for i, entry in enumerate(entries):
        struct.pack_into(">I", result, 4 + 4 * i, len(result))
        result.extend(entry)
    return bytes(result)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("usa", type=Path)
    parser.add_argument("europe", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--entry", action="append", required=True, help="USA index:European index")
    args = parser.parse_args()
    if args.output.exists():
        raise FileExistsError(f"refusing to replace existing output: {args.output}")
    us, eu = unpack_archive(args.usa), unpack_archive(args.europe)
    seen = set()
    for mapping in args.entry:
        left, right = map(int, mapping.split(":"))
        if left < 0 or right < 0 or left >= len(us) or right >= len(eu) or left in seen:
            raise ValueError(f"invalid or duplicate mapping: {mapping}")
        seen.add(left)
        us[left] = eu[right]
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(pack_archive(us))
    if unpack_archive(args.output) != us:
        args.output.unlink()
        raise ValueError("archive round-trip failed")
    print(f"Wrote {len(us)} entries, including {len(seen)} replacements")


if __name__ == "__main__":
    main()
