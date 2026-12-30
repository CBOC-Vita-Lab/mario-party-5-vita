import tempfile
import unittest
from pathlib import Path

import merge_archive
import prepare_extra_graphics as prep


class ExtraGraphicsTests(unittest.TestCase):
    def test_reordered_pause_and_split_capsules(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            us, eu, out = root / "us", root / "eu", root / "out"
            us.mkdir()
            eu.mkdir()
            pause = [f"p{i}".encode() for i in range(13)]
            (us / "bpause.bin").write_bytes(merge_archive.pack_archive(pause))
            (eu / "bpause.bin").write_bytes(merge_archive.pack_archive(list(reversed(pause))))
            (eu / "bpause_fr.bin").write_bytes(merge_archive.pack_archive([b"fr" + x for x in reversed(pause)]))
            capsule = [f"c{i}".encode() for i in range(78)]
            eng = capsule[48:55] + [b"europe-only"]
            french = [b"fr" + x for x in eng]
            (us / "capsule.bin").write_bytes(merge_archive.pack_archive(capsule))
            (eu / "capsule_en.bin").write_bytes(merge_archive.pack_archive(eng))
            (eu / "capsule_fr.bin").write_bytes(merge_archive.pack_archive(french))
            prep.build(us, eu, out)
            self.assertEqual(merge_archive.unpack_archive(out / "bpause.bin"), [b"fr" + x for x in pause])
            actual = merge_archive.unpack_archive(out / "capsule.bin")
            self.assertEqual(actual[48:55], french[:7])
            self.assertEqual(actual[:48] + actual[55:], capsule[:48] + capsule[55:])


if __name__ == "__main__":
    unittest.main()
