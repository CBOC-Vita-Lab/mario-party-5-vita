import tempfile
import unittest
from pathlib import Path

import merge_archive as merge


class ArchiveTests(unittest.TestCase):
    def test_roundtrip_and_replacement(self):
        original = [b"first", b"second", b"third"]
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "archive.bin"
            path.write_bytes(merge.pack_archive(original))
            entries = merge.unpack_archive(path)
            self.assertEqual(entries, original)
            entries[1] = b"replacement"
            path.write_bytes(merge.pack_archive(entries))
            self.assertEqual(merge.unpack_archive(path), [b"first", b"replacement", b"third"])

    def test_rejects_out_of_range_offsets(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "bad.bin"
            path.write_bytes(b"\0\0\0\1\xff\xff\xff\xff")
            with self.assertRaises(ValueError):
                merge.unpack_archive(path)


if __name__ == "__main__":
    unittest.main()
