from struct import pack
import unittest

from check_disc import reference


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
