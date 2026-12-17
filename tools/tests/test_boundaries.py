"""Check source coverage independently of the final executable hash."""

from dataclasses import replace
from struct import pack
from unittest import TestCase, skipUnless

from boundaries import References, WINDOWS, account, template, totals
from build import read_map
from coff import Contribution, Symbol
from regions import audit
from xbe import Image, ORIGINAL, ROOT


@skipUnless(ORIGINAL.exists(), "requires imported retail image")
class BoundaryTest(TestCase):
    @classmethod
    def setUpClass(cls):
        cls.image = Image(ORIGINAL.read_bytes())
        cls.entries = read_map(ROOT / "config/symbols.txt")
        cls.spans, cls.states = audit(cls.image, cls.entries.values())
        cls.layout = account(cls.image, cls.entries, cls.spans, cls.states)

    def test_full_extent(self):
        counts = totals(self.layout)
        self.assertEqual(counts.total(), sum(b - a for a, b in WINDOWS.values()))
        self.assertEqual(counts["reviewed"], 2956680 + 53995)
        self.assertEqual(counts["generated"], 2863)
        self.assertEqual(counts["data"], 721512)
        self.assertEqual(counts["unwind"], 2732)
        self.assertEqual(counts["BSS"], 23480766)
        self.assertEqual(counts["reserved"], 440250)
        self.assertEqual(counts["BSS gap"], 548)
        self.assertEqual(counts["padding"], 54221)

    def test_empty_template(self):
        result = template(self.image, self.layout)
        for p in self.layout:
            if p.start >= WINDOWS["storage"][0]:
                continue
            i = self.image.offset(p.start, p.size)
            if p.kind in ("excluded", "padding"):
                expected = self.image.read(p.start, p.size)
            else:
                expected = bytes(p.size)
            self.assertEqual(result[i : i + p.size], expected, p.name)

    def test_reject_missing_data_and_storage(self):
        for kind in ("data", "BSS", "unwind"):
            part = next(p for p in self.layout if p.kind == kind and p.size > 16)
            entries = self.entries.copy()
            del entries[part.name]
            with self.assertRaises(ValueError):
                account(self.image, entries, self.spans, self.states)

    def test_reject_changed_state(self):
        va = next(k for k, v in self.states.items() if v == "reviewed")
        with self.assertRaises(ValueError):
            account(
                self.image, self.entries, self.spans, {**self.states, va: "matched"}
            )

    def test_reject_gap_reference(self):
        refs = References(self.layout)
        array = Symbol("?effectWords@@3PATEffectWord@@A", 0, 0)
        section = Contribution(1, ".text", 4, bytes(4), [], [(0, array, 6)])
        refs.check(section, pack("<I", 0x500FA4))
        with self.assertRaises(ValueError):
            refs.check(section, pack("<I", 0x500FA5))
        with self.assertRaises(ValueError):
            refs.check(
                replace(section, relocations=[(0, replace(array, name="other"), 6)]),
                pack("<I", 0x500FA4),
            )
        with self.assertRaises(ValueError):
            refs.finish()

    def test_interior_names(self):
        objects = {
            "?ayamePrayerEvents@@3PAUActorFrameEvent@@A": [24],
            "?missionStats@@3PAUMissionStats@@A": [16, 44],
        }
        aliases = {
            p.address
            for p in self.entries.values()
            if not p.size
            and any(
                lo <= p.address < hi
                for key, (lo, hi) in WINDOWS.items()
                if key != "text"
            )
        }
        self.assertEqual(
            aliases,
            {
                self.entries[name].address + offset
                for name, offsets in objects.items()
                for offset in offsets
            },
        )
        for name, offsets in objects.items():
            self.assertLess(max(offsets), self.entries[name].size)
