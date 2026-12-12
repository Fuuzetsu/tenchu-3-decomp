import io
import unittest
from struct import pack
from unittest.mock import patch

from extract import MAGIC, SECTOR, extract, find_default
from xbe import Section, verify


def entry(name=b"default.xbe", left=0, right=0, flags=0):
    return pack("<HHIIBB", left, right, 35, 8, flags, len(name)) + name


class ImportTest(unittest.TestCase):
    def test_root(self):
        directory = (
            entry(b"d", 4, 8) + b"\0" + entry(b"a") + b"\0" + entry(b"Default.XBE")
        )
        self.assertEqual(find_default(directory), (35, 8))

    def test_invalid(self):
        for directory in [
            entry(b"x"),
            entry(flags=0x10),
            entry(left=32),
            entry()[:-1],
            entry(left=8).ljust(32, b"\0") + entry(left=8),
            entry(right=8).ljust(32, b"\0") + entry(),
        ]:
            with self.subTest(directory=directory), self.assertRaises(ValueError):
                find_default(directory)

    def test_import(self):
        image = bytearray(SECTOR * 35)
        header = MAGIC + pack("<II", 33, SECTOR)
        image[32 * SECTOR : 32 * SECTOR + len(header)] = header
        image[33 * SECTOR - len(MAGIC) : 33 * SECTOR] = MAGIC
        image[33 * SECTOR : 33 * SECTOR + len(entry())] = entry()
        with patch("extract.SIZE", 8), patch("extract.verify") as check:
            data = b"XBEHtest"
            for candidate in (data, image + data):
                self.assertEqual(extract(io.BytesIO(candidate)), data)
                check.assert_called_with(data)
            for invalid in (data + b"!", image, image[:5], bytes(len(image))):
                with self.assertRaises(ValueError):
                    extract(io.BytesIO(invalid))
        with self.assertRaises(ValueError):
            verify(data)

    def test_section(self):
        section = Section(".data", 0x8000, 16, 512, 8)
        self.assertEqual(section.file_offset(0x8001, 7), 513)
        self.assertTrue(section.contains(0x8008, 8))
        for address, length in [(0x7FFF, 1), (0x8007, 2), (0x8000, 0), (0x8008, 1)]:
            with self.assertRaises(ValueError):
                section.file_offset(address, length)
