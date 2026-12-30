#!/usr/bin/env python3
"""Prepare French mode archives whose entry indices are identical across regions.

This covers seven archives only. It deliberately refuses uncertain mappings and
does not produce a complete game overlay.
"""
import argparse
import tempfile
from pathlib import Path

from merge_archive import pack_archive, unpack_archive

ARCHIVES = ("mdbeach", "mdcard", "mdmini", "mdomake", "mdparty", "mdsel", "mdstory")


def build(us_dir, eu_dir, destination):
    if destination.exists():
        raise FileExistsError(f"refusing to replace existing output: {destination}")
    destination.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="mp5-fr-", dir=destination.parent) as temp:
        stage = Path(temp) / "data"
        stage.mkdir()
        for name in ARCHIVES:
            us = unpack_archive(us_dir / f"{name}.bin")
            eu = unpack_archive(eu_dir / f"{name}.bin")
            fr = unpack_archive(eu_dir / f"{name}_fr.bin")
            if not len(us) == len(eu) == len(fr):
                raise ValueError(f"{name}: regional entry counts differ")
            changed = 0
            for i, (e, f) in enumerate(zip(eu, fr)):
                if e == f:
                    continue
                if us[i] != e:
                    raise ValueError(f"{name}:{i}: USA and EU English entries differ")
                us[i] = f
                changed += 1
            if not changed:
                raise ValueError(f"{name}: no localized entries found")
            output = stage / f"{name}.bin"
            output.write_bytes(pack_archive(us))
            if unpack_archive(output) != us:
                raise ValueError(f"{name}: round-trip verification failed")
            print(f"{name}: {changed} French entries")
        stage.rename(destination)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("usa_data", type=Path)
    parser.add_argument("europe_data", type=Path)
    parser.add_argument("output_data", type=Path)
    args = parser.parse_args()
    build(args.usa_data, args.europe_data, args.output_data)


if __name__ == "__main__":
    main()
