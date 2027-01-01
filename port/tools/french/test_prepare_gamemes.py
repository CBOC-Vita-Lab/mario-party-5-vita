import tempfile
import unittest
from pathlib import Path

import merge_archive
import prepare_gamemes


class GameMessagesTests(unittest.TestCase):
    def test_replaces_only_reviewed_slots(self):
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp)
            us = [f"us{i}".encode() for i in range(85)]
            eu = [f"eu{i}".encode() for i in range(128)]
            eu[5], eu[13] = us[5], us[11]
            (p / "us").write_bytes(merge_archive.pack_archive(us))
            (p / "eu").write_bytes(merge_archive.pack_archive(eu))
            prepare_gamemes.build(p / "us", p / "eu", p / "out")
            expected = us[:]
            expected[5], expected[11], expected[14] = eu[7], eu[15], eu[18]
            self.assertEqual(merge_archive.unpack_archive(p / "out"), expected)


if __name__ == "__main__":
    unittest.main()
