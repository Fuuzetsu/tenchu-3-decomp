"""Keep the disc-free report in step with the retail survey."""

from pathlib import Path
from tempfile import TemporaryDirectory
from unittest import TestCase, skipUnless

from progress import generate
from regions import inventory, inventory_text, candidates, INVENTORY
from xbe import Image, ORIGINAL


class ProgressTest(TestCase):
    def test_game_only(self):
        report, summary = generate()
        self.assertEqual(report["version"], 2)
        counts = report["measures"]
        self.assertEqual(counts["total_functions"], 5899)
        self.assertEqual(counts["matched_functions"], 5899)
        self.assertEqual(counts["total_code"], "2956680")
        self.assertEqual(counts["matched_code"], "2956680")
        rows = [f for unit in report["units"] for f in unit["functions"]]
        self.assertEqual(len(rows), len({f["address"] for f in rows}))
        self.assertEqual(len(rows), counts["total_functions"])
        self.assertEqual(sum(int(f["size"]) for f in rows), int(counts["total_code"]))
        self.assertIn("5,899 functions marked reviewed", summary)
        self.assertIn("53,995 embedded table bytes", summary)
        self.assertIn("109 compiler-generated and 397 library", summary)

    def test_incomplete_inventory(self):
        rows = INVENTORY.read_text().splitlines()
        with TemporaryDirectory() as tmp:
            path = Path(tmp) / "functions.txt"
            for index in (1, len(rows) // 2, len(rows) - 1):
                path.write_text("\n".join(rows[:index] + rows[index + 1 :]))
                with self.assertRaises(ValueError):
                    inventory(path)

    @skipUnless(ORIGINAL.exists(), "requires imported retail image")
    def test_retail_survey(self):
        spans = candidates(Image(ORIGINAL.read_bytes()))
        self.assertEqual(inventory(), spans)
        self.assertEqual(inventory_text(spans), INVENTORY.read_text())
