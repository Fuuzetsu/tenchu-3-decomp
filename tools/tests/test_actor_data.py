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
