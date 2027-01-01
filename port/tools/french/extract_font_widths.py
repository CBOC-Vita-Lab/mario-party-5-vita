#!/usr/bin/env python3
"""Extract the European glyph-width table from the user's own main.dol."""
import argparse
import hashlib
from pathlib import Path

EU_DOL_SHA256 = "143b52cd3c61966cf1fdd030aa8ec9f4451b5ac566d701181e647c9c32137a87"
WIDTH_OFFSET = 0x1BC3D0
WIDTH_COUNT = 304


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("europe_dol", type=Path)
    p.add_argument("output", type=Path)
    args = p.parse_args()
    data = args.europe_dol.read_bytes()
    if hashlib.sha256(data).hexdigest() != EU_DOL_SHA256:
        raise ValueError("unsupported European main.dol: SHA-256 does not match GP5P01 revision 0")
    if args.output.exists():
        raise FileExistsError(f"refusing to replace existing output: {args.output}")
    table = data[WIDTH_OFFSET:WIDTH_OFFSET + WIDTH_COUNT]
    if len(table) != WIDTH_COUNT or max(table) > 80:
        raise ValueError("invalid glyph-width table")
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(table)
    print(f"Wrote {len(table)} glyph widths to {args.output}")


if __name__ == "__main__":
    main()
