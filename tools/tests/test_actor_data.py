"""Follow the actor directory independently of the C++ symbol names."""

from struct import unpack
import unittest

from build import read_map
from regions import audit
from xbe import Image, ORIGINAL, ROOT


@unittest.skipUnless(ORIGINAL.exists(), "requires imported retail image")
class ActorDataTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.image = Image(ORIGINAL.read_bytes())
        cls.entries = read_map(ROOT / "config/symbols.txt")
        cls.actors = cls.pointers(0x49BDC8, 114)

    @classmethod
    def pointers(cls, address, count):
        return unpack(f"<{count}I", cls.image.read(address, 4 * count))

    def addresses(self, unit, size):
        return {
            p.address
            for p in self.entries.values()
            if p.unit == unit and p.size == size and not p.folded
        }

    def test_dispatch(self):
        _, states = audit(self.image, self.entries.values())
        self.assertTrue(all(self.actors[:-1]))
        self.assertEqual(self.actors[-1], 0)
        self.assertEqual(len(set(self.actors[:-1])), 105)
        callbacks = set()
        for field, unit, slots, count in (
            (20, "stage/actor_actions.cpp", 105, 78),
            (24, "stage/actor_behaviors.cpp", 10, 62),
        ):
            reached = {self.pointers(a + field, 1)[0] for a in self.actors[:-1]}
            self.assertEqual(len(reached), count)
            mapped = self.addresses(unit, slots * 4)
            if field == 24:
                self.assertNotIn(0x45FEB4, reached)
                self.assertEqual(
                    self.pointers(0x45FEB4, 10), self.pointers(0x45F604, 10)
                )
                mapped.remove(0x45FEB4)
            self.assertEqual(reached, mapped)
            for table in reached:
                for target in self.pointers(table, slots):
                    self.assertEqual(states.get(target), "reviewed", hex(target))
                    callbacks.add(target)
        self.assertEqual(len(callbacks), 456)

    def test_voice_variants(self):
        reached = {self.pointers(a + 12, 1)[0] for a in self.actors[:-1]}
        base = self.addresses("stage/voice_cues.cpp", 21 * 4 * 2)
        extended = self.addresses("stage/voice_cues.cpp", 28 * 4 * 2)
        self.assertEqual((len(base), len(extended)), (37, 22))
        self.assertEqual(reached, base | extended)

    def test_event_lists(self):
        directories = {self.pointers(a + 32, 1)[0] for a in self.actors[:-1]}
        mapped = {
            p.address: p for p in self.entries.values() if p.size and not p.folded
        }
        self.assertEqual(len(directories), 49)
        starts = set()
        for address in directories:
            entry = mapped[address]
            self.assertIn("PAPAUActorFrameEvent", entry.symbol)
            self.assertIn(entry.size, (8 * 4, 18 * 4, 19 * 4))
            starts.update(t for t in self.pointers(address, entry.size // 4) if t)
        self.assertEqual(len(starts), 366)
        # Three moves enter partway through another sequence.
        interior = {0x45D5F0: 3, 0x45F2F0: 16, 0x46AF38: 10}
        self.assertEqual(starts - mapped.keys(), interior.keys())
        for address in starts:
            base = address - 12 * interior.get(address, 0)
            entry = mapped[base]
            self.assertIn("PAUActorFrameEvent", entry.symbol)
            self.assertEqual(entry.size % 12, 0)
            self.assertLess(address, base + entry.size)
            self.assertEqual(self.image.read(base + entry.size - 12, 12), b"\xff" * 12)

    def test_profiles(self):
        profiles = self.addresses("stage/actor_types.cpp", 104)
        self.assertEqual(profiles - set(self.actors), {0x4CF648, 0x4D24C0})
        self.assertTrue(set(self.actors[:-1]) <= profiles)
        self.assertEqual(self.addresses("stage/actor_types.cpp", 114 * 4), {0x49BDC8})
        mapped = {
            p.address: p for p in self.entries.values() if p.size and not p.folded
        }
        for address in profiles:
            tables = self.pointers(address + 12, 6)
            for target, kind in zip(
                tables,
                (
                    "PAG",
                    "ActionBlend",
                    "P6AXPAUActor",
                    "P6AXPAUActor",
                    "ActorAnimation",
                    "ActorFrameEvent",
                ),
            ):
                self.assertIn(kind, mapped[target].symbol, hex(address))
