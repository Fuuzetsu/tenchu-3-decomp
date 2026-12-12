from pathlib import Path
from struct import pack
from tempfile import TemporaryDirectory
import unittest

from build import Placement
from regions import Candidate, candidates, classify, scan
from xbe import Image, ORIGINAL


class RegionTest(unittest.TestCase):
    def test_table(self):
        code = (
            bytes.fromhex("558becff2485") + pack("<I", 0x100C) + bytes.fromhex("5dc3")
        )
        entry = code + pack("<I", 0x100A)
        second = bytes.fromhex("538bdc5bc20400")
        self.assertEqual(
            list(scan(0x1000, entry + second.ljust(16, b"\xcc"))),
            [Candidate(0x1000, 16, 12), Candidate(0x1010, 7, 7)],
        )
        for invalid in (
            entry[:-1],
            code + bytes(4),
            second.ljust(32, b"\xcc"),
            second[1:],
        ):
            with self.assertRaises(ValueError):
                list(scan(0x1000, invalid))

    def test_coverage(self):
        with TemporaryDirectory() as tmp:
            f = Path(tmp) / "review"
            spans = {16: Candidate(16, 6, 6), 32: Candidate(32, 8, 8)}
            game = Placement(16, 6, "a.cpp", "a")
            f.write_text("10 10 reviewed Menu\n20 20 library API\n")
            self.assertEqual(
                classify(spans, [game], f), {16: "reviewed", 32: "library"}
            )
            for owned in (
                [],
                [Placement(16, 5, "a.cpp", "a")],
                [game, Placement(32, 8, "b.cpp", "b")],
            ):
                with self.assertRaises(ValueError):
                    classify(spans, owned, f)

    def test_generated(self):
        with TemporaryDirectory() as tmp:
            f = Path(tmp) / "review"
            f.write_text("")
            spans = {16: Candidate(16, 35, 35)}
            helper = Placement(16, 35, "*", "??_H@YGXPAXIHP6EPAX0@Z@Z")
            self.assertEqual(classify(spans, [helper], f), {16: "generated"})
            f.write_text("10 10 reviewed Math\n")
            with self.assertRaises(ValueError):
                classify(spans, [helper], f)

    @unittest.skipUnless(ORIGINAL.exists(), "requires imported retail image")
    def test_retail(self):
        spans = candidates(Image(ORIGINAL.read_bytes()))
        self.assertEqual(len(spans), 6318 + 87)
        self.assertEqual(sum(c.size > c.body for c in spans.values()), 788)
        self.assertEqual(spans[0x33B460].size, 27)
        self.assertEqual(spans[0x302130].size, 0x5ED)
