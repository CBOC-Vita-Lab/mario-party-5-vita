#!/usr/bin/env python3
"""Prepare USA-indexed French pause and capsule archives from local assets."""
import argparse
import tempfile
from pathlib import Path

from merge_archive import pack_archive, unpack_archive


def build(us_dir, eu_dir, destination):
    if destination.exists():
        raise FileExistsError(f"refusing to replace existing output: {destination}")
    destination.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="mp5-fr-extra-", dir=destination.parent) as temp:
        stage = Path(temp) / "data"
        stage.mkdir()
        # Pause files were reordered in Europe. Match the English entry bytes
        # exactly instead of assuming the regional indices stayed the same.
        us = unpack_archive(us_dir / "bpause.bin")
        eu = unpack_archive(eu_dir / "bpause.bin")
        fr = unpack_archive(eu_dir / "bpause_fr.bin")
        if len(eu) != len(fr):
            raise ValueError("pause: European entry counts differ")
        replaced = set()
        for english, french in zip(eu, fr):
            if english == french:
                continue
            matches = [i for i, item in enumerate(us) if item == english]
            if len(matches) != 1 or matches[0] in replaced:
                raise ValueError("pause: a localized entry has no unique USA counterpart")
            replaced.add(matches[0])
            us[matches[0]] = french
        if len(replaced) != 13:
            raise ValueError("pause: unexpected number of localized entries")
        pause_path = stage / "bpause.bin"
        pause_path.write_bytes(pack_archive(us))
        if unpack_archive(pause_path) != us:
            raise ValueError("pause: archive round-trip failed")

        # The USA capsule archive embeds seven English pictures that Europe
        # keeps in a separate eight-entry language file. The eighth has no USA
        # counterpart; it must not be inserted into the USA archive.
        us = unpack_archive(us_dir / "capsule.bin")
        eu = unpack_archive(eu_dir / "capsule_en.bin")
        fr = unpack_archive(eu_dir / "capsule_fr.bin")
        if len(us) != 78 or len(eu) != 8 or len(fr) != 8:
            raise ValueError("capsule: unexpected regional entry counts")
        for i in range(7):
            if us[48 + i] != eu[i]:
                raise ValueError(f"capsule: entry {i} does not match USA entry {48 + i}")
            us[48 + i] = fr[i]
        if eu[7] in us:
            raise ValueError("capsule: unexpected USA counterpart for European-only entry")
        capsule_path = stage / "capsule.bin"
        capsule_path.write_bytes(pack_archive(us))
        if unpack_archive(capsule_path) != us:
            raise ValueError("capsule: archive round-trip failed")
        stage.rename(destination)
    print("Prepared pause (13 entries) and capsule (7 entries) archives")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("usa_data", type=Path)
    p.add_argument("europe_data", type=Path)
    p.add_argument("output_data", type=Path)
    args = p.parse_args()
    build(args.usa_data, args.europe_data, args.output_data)


if __name__ == "__main__":
    main()
