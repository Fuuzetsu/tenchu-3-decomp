from struct import pack
import unittest

from check_disc import executable, reference
from check_events import RELATIVE, actor_commands, scene_commands


class ArchiveTest(unittest.TestCase):
    def test_overlapping_copy(self):
        packed = pack("<III2sHH", 12, 14, 0xC0000000, b"ab", 0x12, 0)
        self.assertEqual(reference(packed, 6), b"ababab")

    def test_flag_boundary(self):
        packed = (
            pack("<IIII", 16, 48, 0xFFFFFFFF, 0)
            + bytes(range(32))
            + pack("<HH", 0x1F, 0)
        )
        self.assertEqual(reference(packed, 49), bytes(range(32)) + bytes(range(17)))

    def test_invalid_archive(self):
        packed = pack("<III2sHH", 12, 14, 0xC0000000, b"ab", 0x12, 0)
        for data, size in [
            (packed, 5),
            (packed, 7),
            (packed[:-1], 6),
            (packed[:4], 6),
            (pack("<IIIH", 12, 12, 0, 0x10), 2),
            (pack("<IIIH", 12, 12, 0x80000000, 0), 1),
            (pack("<II", 8, 8), 0),
            (pack("<II", 12, 8), 0),
        ]:
            with self.subTest(data=data, size=size), self.assertRaises(ValueError):
                reference(data, size)


class ScopeTest(unittest.TestCase):
    def test_signatures(self):
        self.assertTrue(executable(b"renamed.bin", b"XBEH"))
        self.assertTrue(executable(b"renamed.bin", b"\x7fELF"))
        self.assertTrue(executable(b"TEST.XBE", b""))
        self.assertFalse(executable(b"scene.k2v", b"EVDv"))

    def test_delay_tracks(self):
        name = next(iter(RELATIVE))
        # 7 + 1 + 197 + 1 + 4 covers exactly 210 frames.
        track = (0x99000007, 0x990000C5, 0x99000004, 0xFFFFFFFF)
        scene_commands(track, 210, name)
        actor_commands(pack("<4I", *track), 210, None, None, name)
        actor_commands(pack("<2I", 0x990000D3, 0xFFFFFFFF), 210, None, None, name)
        for frames in (209, 211):
            with self.assertRaises(ValueError):
                scene_commands(track, frames, name)
        with self.assertRaises(ValueError):
            scene_commands(track, 210, "absolute")
        with self.assertRaises(ValueError):
            actor_commands(pack("<I", 0x980000D2), 210, None, None, name)
