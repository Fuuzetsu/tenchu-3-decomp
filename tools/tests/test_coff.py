from contextlib import redirect_stdout
from io import StringIO
import tempfile
import unittest
from pathlib import Path
from struct import pack

from build import check, read_map, place, compile_unit
from xbe import ORIGINAL
from coff import Contribution, Symbol


class LinkTest(unittest.TestCase):
    def test_relocations(self):
        refs = [
            (0, Symbol("call", 0, 0), 0x14),
            (4, Symbol("data", 0, 0), 6),
            (8, Symbol("jump", 0x20, 1), 6),
        ]
        code = Contribution(1, ".text", 12, pack("<3I", 0, 4, 0), [], refs)
        self.assertEqual(
            code.link(0x1000, {"call": 0x800, "data": 0x2000}),
            pack("<iII", -0x804, 0x2004, 0x1020),
        )

    def test_reject(self):
        for kind, off in [(0, 0), (6, 1), (0x14, 0)]:
            code = Contribution(
                1, ".text", 4, bytes(4), [], [(off, Symbol("bad", 0, 0), kind)]
            )
            with self.assertRaises(ValueError):
                code.link(0x1000, {} if kind == 0x14 else {"bad": 123})

    def test_map(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "test"
            for extra in (
                "101 2 other bad",
                "102 2 other name",
                "101 0 other zero",
                "101 1 - external",
                "101 2 =unit displaced",
                "100 1 =unit truncated",
                "100 2 =* anonymous",
            ):
                path.write_text("100 2 unit name\n" + extra)
                with self.assertRaises(ValueError):
                    read_map(path)

    def test_folded_unwind(self):
        entries = read_map(Path("config/symbols.txt"))
        unit = "model/pool_init.cpp"
        parts = compile_unit(unit)
        addresses = {s: p.address for s, p in entries.items()}
        sections = {p.index: place(unit, p, entries).address for p in parts}
        for kind in (".text$x", ".xdata$x"):
            left, right = [p for p in parts if p.name == kind]
            owner, alias = [place(unit, p, entries) for p in (left, right)]
            self.assertFalse(owner.folded)
            self.assertTrue(alias.folded)
            self.assertEqual(owner.address, alias.address)
            self.assertEqual(
                left.link(owner.address, addresses, sections),
                right.link(alias.address, addresses, sections),
            )

    def test_cpp(self):
        entries = read_map(Path("config/symbols.txt"))
        parts = compile_unit("draw/queue.cpp")
        for part in parts:
            entry = place("draw/queue.cpp", part, entries)
            self.assertEqual(part.size, entry.size)
        self.assertTrue(any(p.relocations for p in parts))

    def test_local_initializers(self):
        entries = read_map(Path("config/symbols.txt"))
        for unit in ("draw/instance.cpp", "draw/texture_cache.cpp"):
            with self.subTest(unit=unit):
                parts = compile_unit(unit)
                start = next(p for p in parts if p.name == ".text$yc")
                table = next(p for p in parts if p.name == ".CRT$XCU")
                addresses = {sym: entry.address for sym, entry in entries.items()}
                address = place(unit, start, entries).address
                self.assertEqual(
                    table.link(place(unit, table, entries).address, addresses),
                    pack("<I", address),
                )

    def test_exception_labels(self):
        unit = "model/evaluate.cpp"
        entries = read_map(Path("config/symbols.txt"))
        parts = compile_unit(unit)
        addresses = {s: p.address for s, p in entries.items()}
        sections = {p.index: place(unit, p, entries).address for p in parts}
        cleanup = [p for p in parts if p.name == ".text$x"]
        self.assertEqual(len(cleanup), 2)
        for part in cleanup:
            name = place(unit, part, entries).symbol
            table = entries[name.replace("__unwind$", "__unwindmap$")]
            code = part.link(sections[part.index], addresses, sections)
            self.assertEqual(code[57:61], pack("<I", table.address + 32))
            info = next(p for p in parts if sections[p.index] == table.address)
            metadata = info.link(table.address, addresses, sections)
            for action in range(4):
                start = action * 8 + 4
                self.assertEqual(
                    metadata[start : start + 4],
                    pack("<I", sections[part.index] + action * 14),
                )
        self.assertFalse(any(p.name == ".sxdata" for p in parts))

    def test_aligned_frame(self):
        parts = compile_unit("math/matrix.cpp")
        self.assertFalse(any(p.name.startswith(".debug") for p in parts))
        identity = next(
            p
            for p in parts
            if any(s.name.startswith("?identityMatrix@") for s in p.symbols)
        )
        self.assertEqual(identity.size, 0x44)
        self.assertEqual(identity.data[:3], bytes.fromhex("53 8b dc"))

    @unittest.skipUnless(ORIGINAL.exists(), "requires imported retail image")
    def test_data_only(self):
        for unit, message in [
            ("items/limits.cpp", "240 data bytes"),
            ("items/inventory.cpp", "536 BSS bytes"),
        ]:
            with self.subTest(unit=unit), redirect_stdout(StringIO()) as output:
                check(unit)
                self.assertIn(message, output.getvalue())
