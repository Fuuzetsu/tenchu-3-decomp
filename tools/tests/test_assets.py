from unittest import TestCase, skipUnless

from assets import HEADER, PAYLOAD, WARNING_SYMBOL, place_warning, warning_texture
from build import read_map
from xbe import Image, ORIGINAL, ROOT


class WarningTest(TestCase):
    def test_bad_blocks(self):
        for data in (b"", bytes(PAYLOAD)):
            with self.assertRaises(ValueError):
                warning_texture(data)

    @skipUnless(ORIGINAL.exists(), "requires imported retail image")
    def test_rebuild_texture(self):
        image = Image(ORIGINAL.read_bytes())
        entries = read_map(ROOT / "config/symbols.txt")
        entry = entries[WARNING_SYMBOL]
        rebuilt = bytearray(len(image.data))
        size = place_warning(image, entries, rebuilt)
        self.assertEqual(size, HEADER + PAYLOAD)
        start = image.offset(entry.address, size)
        self.assertEqual(rebuilt[start : start + size], image.read(0x434D28, 0x20080))


@skipUnless(ORIGINAL.exists(), "requires imported retail image")
class ArchivePageTest(TestCase):
    @classmethod
    def setUpClass(cls):
        cls.image = Image(ORIGINAL.read_bytes())

    def words(self, address, count):
        from struct import unpack

        return unpack(f"<{count}I", self.image.read(address, count * 4))

    def extent(self, rows):
        cursor = 0
        for offset, size in sorted(set(rows)):
            self.assertEqual(offset, cursor)
            self.assertGreater(size, 0)
            cursor += size
        return cursor

    def test_loading_pages(self):
        for i, size in enumerate(self.words(0x4F0958, 6)):
            base = self.words(0x4F0970 + 20 * i, 2)
            extra = [self.words(0x4F09E8 + 20 * (6 * i + j), 2) for j in range(6)]
            stages = [self.words(0x4F0CB8 + 20 * (30 * i + j), 2) for j in range(30)]
            self.assertEqual(self.extent([base] + extra + stages), size)

    def test_mission_and_narration(self):
        for i in range(6):
            pages = [self.words(0x4F5C38 + 16 * (10 * i + j), 2) for j in range(10)]
            size = self.words(0x4F5C0C + 8 * i, 1)[0]
            self.assertEqual((self.extent(pages) + 2047) & ~2047, size)
            slots = [self.words(0x4F23A0 + 8 * (33 * i + j), 2) for j in range(33)]
            used = [s for s in slots if s != (0xFFFFFFFF, 0xFFFFFFFF)]
            self.assertEqual(len(used), 25)
            self.assertEqual(self.extent(used) % 2048, 0)

    def test_split_directory(self):
        first = [self.words(0x4F22F8 + 12 * i, 2) for i in range(12)]
        last = [self.words(0x4F29E8 + 12 * i, 2) for i in range(6)]
        self.assertEqual(self.extent(first + last), 0x1C3ED0)

    def test_card_directory(self):
        for i, language in enumerate("JEFGSI"):
            address = 0x4C0DA8 + 180 * i
            path = self.image.read(address, 32).rstrip(b"\0").decode()
            self.assertEqual(path, rf"\TDATA\MEMCARD\MEMCARD{language}.BIN;1")
            size = self.words(address + 32, 1)[0]
            pages = [self.words(address + 36 + 16 * j, 2) for j in range(9)]
            self.assertEqual((self.extent(pages) + 2047) & ~2047, size)
        for i in range(39):
            layout = self.words(0x4C1618 + 32 * i, 8)
            self.assertLess(layout[5], 9)

    def test_debug_menu(self):
        from struct import unpack

        address = 0x4F7DE0
        for i, count in enumerate((15, 8, 4, 9, 23, 6, 6)):
            self.assertEqual(self.words(0x4F8AA0 + 8 * i, 2), (address, count))
            size = 32 * (1 + count)
            if i == 4:
                for j in range(1 + count):
                    p = address + 32 * j
                    x, y, value, caption = unpack("<3h26s", self.image.read(p, 32))
                    self.assertEqual(
                        unpack("<3h26s", self.image.read(p + size, 32)),
                        (x + 270, y, value, b"2P" + caption[2:] if not j else caption),
                    )
                address += size
            address += size
        self.assertEqual(address, 0x4F8AA0)

    def test_additional_artwork(self):
        preview = [self.words(0x4C4778 + i * 8, 2) for i in range(15)]
        self.assertEqual(self.extent(preview), 15 * 0x40420)
        banners = [self.words(0x4CB968 + i * 16, 2) for i in range(3)]
        self.assertEqual(self.extent(banners), 0x29AA0)
        self.assertEqual(self.words(0x4F2AE0, 4), tuple(range(0x4F2A40, 0x4F2AE0, 40)))
        self.assertEqual(self.image.read(0x4F2A90, 32), self.image.read(0x4F2AB8, 32))
