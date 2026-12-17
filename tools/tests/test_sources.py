"""Verify the public digest against a local retail file and test its inputs."""

from unittest import TestCase, skipUnless

from assets import WARNING_SYMBOL
from boundaries import WINDOWS
from build import Placement, read_map
from check_sources import EXPECTED, add_range, fingerprint
from coff import Contribution
from xbe import ORIGINAL, ROOT, Image


class SourceTest(TestCase):
    @skipUnless(ORIGINAL.exists(), "requires imported retail image")
    def test_retail_fingerprint(self):
        image = Image(ORIGINAL.read_bytes())
        entries = read_map(ROOT / "config/symbols.txt")
        data = image.sections[".data"]
        bss = data.address + data.raw_size
        rows = {}
        for p in entries.values():
            if p.folded or not p.size or p.symbol == WARNING_SYMBOL:
                continue
            payload = image.read(p.address, p.size) if p.address < bss else None
            rows[p.address] = p.size, payload
        self.assertEqual(fingerprint(rows), EXPECTED)

    def test_address_size_bytes_and_bss(self):
        a = WINDOWS["storage"][0]
        original = fingerprint({1: (2, b"ab"), a: (8, None)})
        self.assertEqual(original, fingerprint({a: (8, None), 1: (2, b"ab")}))
        self.assertNotEqual(original, fingerprint({2: (2, b"ab"), a: (8, None)}))
        self.assertNotEqual(original, fingerprint({1: (2, b"ab"), a: (4, None)}))
        self.assertNotEqual(original, fingerprint({1: (2, b"ac"), a: (8, None)}))
        with self.assertRaises(ValueError):
            fingerprint({1: (2, b"a")})

    def test_folded_bytes_and_missing_payload(self):
        part = Contribution(1, ".text", 2, b"ab", [], [])
        owner = Placement(0x11000, 2, "one.cpp", "a")
        alias = Placement(0x11000, 2, "two.cpp", "b", True)
        rows = {}
        add_range(rows, part, owner, b"ab")
        add_range(rows, part, alias, b"ab")
        self.assertEqual(len(rows), 1)
        for payload in (b"ac", None):
            with self.assertRaises(ValueError):
                add_range(rows, part, alias, payload)
