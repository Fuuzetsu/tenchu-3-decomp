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

    def test_scene_areas(self):
        areas = self.addresses("stage/event_areas.cpp", 20)
        geometry = self.addresses("stage/event_areas.cpp", 31 * 28)
        bindings = self.addresses("stage/event_areas.cpp", 31 * 12)
        self.assertEqual(len(geometry), 3)
        self.assertEqual(len(bindings), 3)
        seen = set()
        meshes = {
            p.address
            for p in self.entries.values()
            if p.unit == "stage/area_tables.cpp" and "PAUAreaGeometry" in p.symbol
        }
        for table in geometry:
            for stage in range(31):
                *scenes, mesh = self.pointers(table + stage * 28, 7)
                if any(scenes):
                    self.assertIn(mesh, meshes)
                for group in scenes:
                    if group:
                        self.assertIn(group, areas)
                        seen.add(group)
        self.assertEqual(areas - seen, {0x477588, 0x47759C})
        trailing = set()
        for group in areas:
            if group < 0x500EF8:
                count, *ids = self.pointers(group, 5)
                self.assertLessEqual(count, 4)
                if any(ids[count:]):
                    trailing.add(group)
        self.assertEqual(trailing, {0x477020, 0x477574})
        for table in bindings:
            shifts = self.pointers(table, 31 * 3)[::3]
            self.assertEqual([i for i, v in enumerate(shifts) if v], [3])
            self.assertEqual(shifts[3], 0x4B8548)

    def test_alternate_pose(self):
        links = [unpack("<HH", self.image.read(0x4C2198 + 4 * i, 4)) for i in range(31)]
        self.assertEqual([joint for joint, _ in links], list(range(31)))
        self.assertEqual(links[0], (0, 0xFFFF))
        for joint, parent in links[1:]:
            seen = {joint}
            while parent:
                self.assertLess(parent, len(links))
                self.assertNotIn(parent, seen)
                seen.add(parent)
                parent = links[parent][1]

    def test_tesshu_jumps(self):
        self.assertEqual(self.image.read(0x4CF580, 96), self.image.read(0x4D3FA8, 96))

    def test_warp_groups(self):
        for address, groups in ((0x472C70, 1), (0x473710, 2)):
            for i in range(3 * 8):
                point = unpack("<4f", self.image.read(address + 16 * i, 16))
                if i < groups * 8:
                    self.assertEqual(point[3], 1)
                else:
                    self.assertEqual(point, (0,) * 4)

    def test_effect_tables(self):
        ring = [
            unpack("<4f", self.image.read(0x481968 + 16 * i, 16)) for i in range(33)
        ]
        self.assertEqual(ring[-1], ring[0])
        self.assertEqual(len(set(ring)), 32)
        for x, y, z, w in ring:
            self.assertAlmostEqual(x * x + y * y, 1, places=5)
            self.assertEqual((z, w), (0, 1))
        top = unpack("<9f", self.image.read(0x482B84, 36))
        bottom = unpack("<9f", self.image.read(0x482BA8, 36))
        self.assertEqual(bottom, tuple(t + 0.25 for t in top))

    def test_extra_scenery(self):
        self.assertEqual(self.image.read(0x4B5FC0, 100), self.image.read(0x4B6628, 100))
        for i in range(3):
            self.assertEqual(
                self.pointers(0x4BF5BC + 16 * i, 4), (1, 0, 0x4BF5AC, 0x4BF5A0)
            )
        # createHangingProps uses a special paper doll in the first group
        # of bells and switches to wind chimes for the last eight slots.
        models = tuple(476 if i == 7 else 475 if i < 14 else 474 for i in range(22))
        self.assertEqual(self.pointers(0x4C0200, 22), models)
        self.assertEqual(self.image.read(0x4BFC1C, 24), self.image.read(0x4C01C0, 24))
        mesh_sizes = self.pointers(0x4C0148, 16)[2::4]
        for i in range(2):
            shift = self.pointers(0x4C0100 + i * 36, 9)
            self.assertEqual(shift[:2], (3, 0))
            self.assertEqual(shift[2:5], (*mesh_sizes[:2], mesh_sizes[3 - i]))
            self.assertEqual(shift[5:], (0,) * 4)
