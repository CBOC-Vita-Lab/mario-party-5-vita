#!/usr/bin/env python3
"""Structural tests for the French message archive converter."""
import subprocess
import struct
import sys
import tempfile
import unittest
from pathlib import Path

import prepare_messages as prep


def msg(s):
    return b"\0\0\0\0" + s + b"\0"


class ArchiveTests(unittest.TestCase):
    def test_round_trip(self):
        banks = [[msg(b"first"), msg(b"second")], [msg(b"third")]]
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "messages.bin"
            path.write_bytes(prep.pack_archive(banks))
            self.assertEqual(prep.read_archive(path), banks)

    def test_rejects_truncated(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "invalid.bin"
            path.write_bytes(b"\0\0\0\1")
            with self.assertRaises(ValueError):
                prep.read_archive(path)

    def test_message_may_not_read_into_next_message(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "invalid.bin"
            data = bytearray(prep.pack_archive([[msg(b"abc"), msg(b"def")]]))
            first = 12 + struct.unpack_from(">I", data, 12)[0]
            data[first + 7] = ord("x")
            path.write_bytes(data)
            with self.assertRaisesRegex(ValueError, "unterminated message 0:0"):
                prep.read_archive(path)

    def test_rejects_control_code_without_argument(self):
        with self.assertRaisesRegex(ValueError, "truncated message control code"):
            prep.insert_arguments(msg(b"\x1f"))

    def test_detects_required_insertion_arguments(self):
        self.assertEqual(prep.insert_arguments(msg(b"before\x1f\x03after")), {3})
        self.assertEqual(prep.insert_arguments(msg(b"\x1e\x05plain")), set())

    def test_ambiguous_does_not_emit_archive(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name, banks in (("us", [[msg(b"same")]]),
                                ("en", [[msg(b"same"), msg(b"same")]]),
                                ("fr", [[msg(b"one"), msg(b"two")]])):
                (root / name).write_bytes(prep.pack_archive(banks))
            output = root / "out"
            run = subprocess.run([sys.executable, str(Path(prep.__file__)),
                                  str(root / "us"), str(root / "en"),
                                  str(root / "fr"), str(output)], capture_output=True)
            self.assertNotEqual(run.returncode, 0)
            self.assertFalse(output.exists())

    def test_unprovided_insert_does_not_emit_archive(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for name, banks in (("us", [[msg(b"same")]]),
                                ("en", [[msg(b"same")]]),
                                ("fr", [[msg(b"different\x1f\x02")]])):
                (root / name).write_bytes(prep.pack_archive(banks))
            output = root / "out"
            run = subprocess.run([sys.executable, str(Path(prep.__file__)),
                                  str(root / "us"), str(root / "en"),
                                  str(root / "fr"), str(output)], capture_output=True)
            self.assertNotEqual(run.returncode, 0)
            self.assertFalse(output.exists())


if __name__ == "__main__":
    unittest.main()
