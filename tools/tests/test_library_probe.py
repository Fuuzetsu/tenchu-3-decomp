from struct import pack
import unittest

from coff import Contribution, Symbol
from library_probe import references, resolve


class ProbeTest(unittest.TestCase):
    def test_callee(self):
        # A rel32 with a nonzero addend and a local absolute pointer.
        callee = Symbol("push_back", 0, 2)
        label = Symbol("label", 9, 1)
        raw = b"A" + pack("<II", 3, 0) + b"B"
        refs = [(1, callee, 0x14), (5, label, 6)]
        part = Contribution(1, ".text", len(raw), raw, [], refs)
        code = b"A" + pack("<iI", 0x800 - 0x1005 + 3, 0x1009) + b"B"
        self.assertEqual(
            references(None, 0x1000, code, part, {}), {(0x800, "push_back")}
        )
        self.assertIsNone(references(None, 0x1000, code[:-1] + b"X", part, {}))
        self.assertIsNone(references(None, 0x1100, code, part, {}))

    def test_shared_wrappers(self):
        matches = {
            1: {("first", frozenset({(2, "append")}))},
            2: {
                ("append", frozenset({(3, "string")})),
                ("push", frozenset({(3, "deque")})),
            },
            3: {("deque", frozenset())},
        }
        resolve(matches)
        self.assertFalse(matches[1])
        self.assertEqual(matches[2], {("push", frozenset({(3, "deque")}))})

    def test_external(self):
        target = Symbol("_strlen", 0, 0)
        part = Contribution(1, ".text", 4, bytes(4), [], [(0, target, 6)])
        self.assertEqual(references(None, 1, pack("<I", 0x30D2D0), part, {}), set())
        self.assertIsNone(references(None, 1, pack("<I", 0x30C730), part, {}))
