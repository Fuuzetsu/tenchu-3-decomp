#!/usr/bin/env python3
"""Report Xbox game function coverage from metadata in objdiff v2 format."""

import argparse
from collections import Counter, defaultdict
import json
from pathlib import Path

from build import read_map
from regions import classify, inventory
from xbe import ROOT


def measures(functions):
    size = sum(c.body for c, _ in functions)
    matched = sum(c.body for c, owner in functions if owner)
    count = sum(owner is not None for _, owner in functions)
    percent = 100 * matched / size if size else 0
    return {
        "total_code": str(size),
        "matched_code": str(matched),
        "complete_code": str(matched),
        "matched_code_percent": percent,
        "complete_code_percent": percent,
        "fuzzy_match_percent": percent,
        "total_functions": len(functions),
        "matched_functions": count,
        "matched_functions_percent": 100 * count / len(functions) if functions else 0,
        "total_units": 1,
        "complete_units": int(count == len(functions)),
    }


def source_unit(unit, functions):
    counts = measures(functions)
    metadata = {
        "complete": bool(counts["complete_units"]),
        "auto_generated": False,
        "progress_categories": ["xbox"],
    }
    if unit:
        metadata["source_path"] = "src/" + unit
    return {
        "name": unit or "unassigned",
        "measures": counts,
        "metadata": metadata,
        "sections": [],
        "functions": [
            {
                "name": owner.symbol if owner else f"unassigned_{c.address:08x}",
                "size": str(c.body),
                "address": str(c.address),
                "fuzzy_match_percent": 100.0 if owner else 0.0,
            }
            for c, owner in functions
        ],
    }


def generate(root=ROOT):
    config = root / "config"
    spans = inventory(config / "functions.txt")
    entries = read_map(config / "symbols.txt")
    owners = {
        p.address: p
        for p in entries.values()
        if p.size and not p.folded and p.address in spans
    }
    states = classify(spans, owners.values(), config / "review.txt")
    grouped = defaultdict(list)
    game = []
    for va, c in spans.items():
        if states[va] in ("library", "generated"):
            continue
        owner = owners.get(va)
        if owner and not (root / "src" / owner.unit).is_file():
            raise ValueError(f"missing source {owner.unit}")
        game.append((c, owner))
        grouped[owner.unit if owner else ""].append((c, owner))

    units = [
        source_unit(unit, functions) for unit, functions in sorted(grouped.items())
    ]
    totals = measures(game)
    totals["total_units"] = len(units)
    totals["complete_units"] = sum(u["measures"]["complete_units"] for u in units)
    report = {
        "version": 2,
        "measures": totals,
        "categories": [{"id": "xbox", "name": "Xbox game code", "measures": totals}],
        "units": units,
    }
    counts = Counter(states.values())
    tables = sum(c.size - c.body for c, owner in game if owner)
    summary = [
        "# Tenchu Return from Darkness (Xbox)",
        "",
        f"**{totals['matched_functions']:,} of {len(game):,} game functions matched**",
        "",
        f"- {counts['reviewed']:,} functions marked reviewed",
        f"- {int(totals['matched_code']):,} of {int(totals['total_code']):,} instruction bytes matched",
        f"- {tables:,} embedded table bytes counted separately",
        f"- {counts['generated']:,} compiler-generated and {counts['library']:,} library entries excluded",
        "",
        "This report reads the checked-in inventories. Run `./Build check-all`",
        "with the retail Xbox executable for a fresh byte comparison.",
        "",
    ]
    return report, "\n".join(summary)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--out", type=Path, default=ROOT / ".build/progress/report.json"
    )
    parser.add_argument("--summary", type=Path)
    args = parser.parse_args()
    report, summary = generate()
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(report, indent=2) + "\n")
    if args.summary:
        args.summary.parent.mkdir(parents=True, exist_ok=True)
        args.summary.write_text(summary)
    print(summary)


if __name__ == "__main__":
    main()
