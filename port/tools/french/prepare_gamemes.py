#!/usr/bin/env python3
"""Prepare selected French minigame message graphics in a USA archive."""
import argparse
from pathlib import Path
from merge_archive import pack_archive, unpack_archive


def build(usa, europe, output):
    if output.exists():
        raise FileExistsError(f"refusing to replace existing output: {output}")
    us = unpack_archive(usa)
    eu = unpack_archive(europe)
    # In the USA archive the extra language record slots duplicate English.
    # In the European archive the groups are English, German, French, Italian,
    # Spanish. Check their English anchors before changing the USA slots.
    if len(us) != 85 or len(eu) != 128 or us[5] != eu[5] or us[11] != eu[13]:
        raise ValueError("gamemes: unexpected regional entry layout")
    us[5] = eu[7]     # practice-exit graphic, selected directly by USA code
    us[11] = eu[15]   # record graphic, selected for HUWIN_LANG_FRANCE
    us[14] = eu[18]   # European metre graphic in the USA yards slot for French
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_bytes(pack_archive(us))
    if unpack_archive(output) != us:
        output.unlink()
        raise ValueError("gamemes: archive round-trip failed")
    print("Prepared French practice, record and metric graphics")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("usa_archive", type=Path)
    p.add_argument("europe_archive", type=Path)
    p.add_argument("output", type=Path)
    args = p.parse_args()
    build(args.usa_archive, args.europe_archive, args.output)


if __name__ == "__main__":
    main()
