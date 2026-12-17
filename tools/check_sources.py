"""Compile and relocate the game sources without access to any retail files."""

from concurrent.futures import ThreadPoolExecutor
from hashlib import sha256
from struct import pack
import subprocess
import sys

from assets import WARNING_SYMBOL
from boundaries import WINDOWS
from build import ROOT, compile_unit, handler_sections, place, read_map, source_units
from regions import classify, inventory

# Derived from the retail bytes at the mapped addresses, independently of
# compilation. The local retail test also checks this value against the XBE.
EXPECTED = "23840cea70a34cadbe276ca780806fab7e91eea5d68d0520812851f310b63eb9"


def fingerprint(ranges):
    """Hash each unique virtual address, size and relocated payload in order."""
    digest = sha256()
    for address, (size, payload) in sorted(ranges.items()):
        digest.update(pack("<II", address, size))
        if payload is not None:
            if len(payload) != size:
                raise ValueError(f"wrong payload size at {address:#x}")
            digest.update(payload)
    return digest.hexdigest()


def add_range(ranges, part, entry, payload):
    if part.size != entry.size:
        raise ValueError(
            f"{entry.symbol}: size {part.size:#x}, expected {entry.size:#x}"
        )
    if (payload is None) != (entry.address >= WINDOWS["storage"][0]):
        raise ValueError(f"{entry.symbol}: incorrect BSS placement")
    current = part.size, payload
    if ranges.setdefault(entry.address, current) != current:
        raise ValueError(f"{entry.symbol}: shared or folded bytes disagree")


def check_sources():
    entries = read_map(ROOT / "config/symbols.txt")
    spans = inventory()
    owners = [
        p for p in entries.values() if p.size and not p.folded and p.address in spans
    ]
    states = classify(spans, owners)
    if set(states.values()) - {"reviewed", "generated", "library"}:
        raise ValueError("incomplete function inventory")
    addresses = {name: p.address for name, p in entries.items()}
    units = source_units()
    ranges = {}
    seen = set()
    with ThreadPoolExecutor(max_workers=8) as workers:
        for unit, parts in zip(units, workers.map(compile_unit, units)):
            sections = {p.index: place(unit, p, entries).address for p in parts}
            for part in parts:
                entry = place(unit, part, entries)
                if entry.symbol in seen and entry.unit != "*":
                    raise ValueError(f"duplicate contribution {entry.symbol}")
                seen.add(entry.symbol)
                targets = sections
                if part.name == ".text$x" and entry.folded:
                    targets = handler_sections(
                        entry, parts, entries, sections, addresses
                    )
                payload = (
                    None
                    if part.name == ".bss"
                    else part.link(entry.address, addresses, targets)
                )
                add_range(ranges, part, entry, payload)

    missing = {p.symbol for p in entries.values() if p.size} - seen - {WARNING_SYMBOL}
    if missing:
        raise ValueError(f"missing contribution {min(missing)}")
    actual = fingerprint(ranges)
    if actual != EXPECTED:
        raise ValueError(
            f"source digest mismatch ({actual}). Use ./Build check-all with your retail XBE to locate the difference."
        )
    size = sum(n for n, payload in ranges.values() if payload is not None)
    print(
        f"{len(units):,} units compiled. Verified {size:,} relocated bytes and BSS layout by SHA-256."
    )
    print(f"Source digest {actual}")


if __name__ == "__main__":
    try:
        check_sources()
    except (ValueError, OSError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))
