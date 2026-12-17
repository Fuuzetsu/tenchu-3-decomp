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

    @unittest.skipUnless(ORIGINAL.exists(), "requires imported retail image")
    def test_call_boundaries(self):
        from collections import Counter
        from build import read_map
        from platform_audit import external_calls, platform_dependencies
        from regions import audit
        from survey import calls
        from xbe import ROOT

        image = Image(ORIGINAL.read_bytes())
        entries = read_map(ROOT / "config/symbols.txt")
        spans, state = audit(image, entries.values())
        self.assertEqual(platform_dependencies(image, spans, state, entries), 153)
        targets = Counter(t for _, _, t in calls(image, spans) if t not in spans)
        self.assertEqual(len(targets), 320)
        self.assertEqual(external_calls(image, entries, targets).total(), 2718)
        for invalid in (0x11001, 0x33ABA1, 0x400F60):
            with self.assertRaises(ValueError):
                external_calls(image, entries, Counter({invalid: 1}))

        # A dependency on a recovered game routine must be reported even
        # when the original address is a legitimate function start.
        with self.assertRaisesRegex(ValueError, "calls game code"):
            platform_dependencies(
                image, spans, {**state, 0x303290: "reviewed"}, entries
            )
