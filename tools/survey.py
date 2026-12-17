"""Show candidate extents, source coverage, instructions or direct callers."""

import argparse
from collections import Counter
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

from build import read_map
from platform_audit import external_calls, platform_dependencies
from regions import Candidate, audit, inventory_text
from xbe import Image, ORIGINAL, ROOT


def instructions(engine: Cs, image: Image, c: Candidate):
    end = c.address
    for address, size, op, args in engine.disasm_lite(
        image.read(c.address, c.body), c.address
    ):
        end = address + size
        yield address, op, args
    if end != c.address + c.body:
        raise ValueError(f"undecoded bytes at {end:#x}")


def calls(image: Image, spans: dict[int, Candidate]):
    engine = Cs(CS_ARCH_X86, CS_MODE_32)
    for c in spans.values():
        for address, op, args in instructions(engine, image, c):
            if op == "call" and args.startswith("0x"):
                yield c.address, address, int(args, 16)


def audit_calls(image: Image, spans: dict[int, Candidate], state, entries):
    # A prologue match alone could split a function, miss a frameless routine
    # or mistake an instruction operand for a function. Cross-check direct
    # targets and require the body before each table to decode in full.
    ranges = []
    for startup in (False, True):
        group = [c for c in spans.values() if c.startup == startup]
        ranges.append((group[0].address, group[-1].address + group[-1].size))
    inbound = Counter()
    count = 0
    external = Counter()
    for _, site, target in calls(image, spans):
        if target in spans:
            inbound[target] += 1
        elif any(lo <= target < hi for lo, hi in ranges):
            raise ValueError(f"{site:#x} calls unclassified entry {target:#x}")
        else:
            external[target] += 1
        count += 1
    totals = external_calls(image, entries, external)
    checked = platform_dependencies(image, spans, state, entries)
    print(
        f"{count} direct calls, {len(inbound)} distinct candidate targets, {external.total()} calls outside surveyed ranges"
    )
    print(
        f"{len(external)} distinct external targets, {checked} platform exclusions checked for game dependencies"
    )
    for family, n in sorted(totals.items()):
        print(f"{family:20s} {n:5d}")


def summary(spans: dict[int, Candidate], states: dict[int, str]):
    print("status           entries     instructions (bytes)     tables (bytes)")
    for name in (
        "reviewed",
        "matched",
        "library",
        "unclassified",
        "generated",
        "startup",
    ):
        group = [c for va, c in spans.items() if states[va] == name]
        body = sum(c.body for c in group)
        tables = sum(c.size for c in group) - body
        print(f"{name:16} {len(group):7,}     {body:20,}     {tables:14,}")
    print(
        "Counts cover surveyed regions only. Library ownership includes inferred framework boundaries."
    )


def hex_va(arg):
    return int(arg, 16)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    action = parser.add_mutually_exclusive_group()
    action.add_argument(
        "--list",
        nargs=2,
        metavar=("START", "END"),
        type=hex_va,
        help="list candidates in [start,end), hex",
    )
    action.add_argument(
        "--function", type=hex_va, help="disassemble one candidate at a hex VA"
    )
    action.add_argument("--callers", type=hex_va, help="direct calls to a hex VA")
    action.add_argument(
        "--audit-calls",
        action="store_true",
        help="decode all bodies and check direct targets",
    )
    action.add_argument(
        "--inventory",
        action="store_true",
        help="print function sizes for the disc-free report",
    )
    args = parser.parse_args()
    image = Image(ORIGINAL.read_bytes())
    entries = read_map(ROOT / "config/symbols.txt")
    spans, state = audit(image, entries.values())
    names = {p.address: p.symbol for p in entries.values() if p.size and not p.folded}
    if args.inventory:
        print(inventory_text(spans), end="")
    elif args.list:
        for va, c in spans.items():
            if args.list[0] <= va < args.list[1]:
                print(f"{va:08x} {c.size:05x} {state[va]:14} {names.get(va, '')}")
    elif args.function is not None:
        if args.function not in spans:
            parser.error(f"no candidate at {args.function:#x}")
        c = spans[args.function]
        for va, op, operands in instructions(Cs(CS_ARCH_X86, CS_MODE_32), image, c):
            print(f"{va:08x}  {op:8} {operands}")
        if c.size > c.body:
            print(f"{c.address + c.body:08x}  {c.size - c.body} bytes of switch tables")
    elif args.callers is not None:
        for caller, site, target in calls(image, spans):
            if target == args.callers:
                print(f"{site:08x} in {caller:08x} {names.get(caller, '')}")
    elif args.audit_calls:
        audit_calls(image, spans, state, entries)
    else:
        summary(spans, state)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, OSError) as error:
        sys.exit(str(error))
