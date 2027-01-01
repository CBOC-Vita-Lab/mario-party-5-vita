import tempfile
import unittest
from pathlib import Path

import merge_archive
import prepare_mode_graphics as prep


class ModeGraphicsTests(unittest.TestCase):
    def test_matching_entries_are_replaced(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            us, eu, out = root / "us", root / "eu", root / "out"
            us.mkdir()
            eu.mkdir()
            for name in prep.ARCHIVES:
                (us / f"{name}.bin").write_bytes(merge_archive.pack_archive([b"same", b"shared"]))
                (eu / f"{name}.bin").write_bytes(merge_archive.pack_archive([b"same", b"shared"]))
                (eu / f"{name}_fr.bin").write_bytes(merge_archive.pack_archive([b"local", b"shared"]))
            prep.build(us, eu, out)
            self.assertEqual(merge_archive.unpack_archive(out / "mdparty.bin"), [b"local", b"shared"])

    def test_uncertain_mapping_creates_no_output(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            us, eu, out = root / "us", root / "eu", root / "out"
            us.mkdir()
            eu.mkdir()
            name = prep.ARCHIVES[0]
            (us / f"{name}.bin").write_bytes(merge_archive.pack_archive([b"different"]))
            (eu / f"{name}.bin").write_bytes(merge_archive.pack_archive([b"english"]))
            (eu / f"{name}_fr.bin").write_bytes(merge_archive.pack_archive([b"french"]))
            with self.assertRaises(ValueError):
                prep.build(us, eu, out)
            self.assertFalse(out.exists())


if __name__ == "__main__":
    unittest.main()
