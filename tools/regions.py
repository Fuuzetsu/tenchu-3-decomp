"""Recover provisional Visual C++ function extents from this Xbox image."""

from dataclasses import dataclass
from pathlib import Path
import re
from struct import iter_unpack
from typing import TYPE_CHECKING, Iterable

from xbe import Image, ROOT

if TYPE_CHECKING:
    from build import Placement

FRAMES = (b"\x55\x8b\xec", b"\x53\x8b\xdc")
RET = re.compile(rb"[\x5b\x5d](?:\xc3|\xc2.\x00)$", re.DOTALL)
# jmp dword ptr [reg*4 + table]. Tables follow the epilogue without alignment.
JUMP = re.compile(rb"\xff\x24[\x85\x8d\x95\x9d\xad\xb5\xbd](....)", re.DOTALL)


@dataclass(frozen=True)
class Candidate:
    address: int
    size: int
    body: int
    startup: bool = False


def body_size(start: int, data: bytes) -> int:
    if RET.search(data):
        return len(data)
    if start == 0x302130 and data.endswith(bytes.fromhex("e971faffff")):
        # The application loop branches back to 0x30218e and never returns.
        return len(data)
    tables = [int.from_bytes(m[1], "little") - start for m in JUMP.finditer(data)]
    if tables and 0 < min(tables) and max(tables) + 4 <= len(data):
        end = min(tables)
        if RET.search(data[:end]) and all(
            start <= int.from_bytes(data[t : t + 4], "little") < start + end
            for t in tables
        ):
            return end
    raise ValueError(f"{start:#x}: unrecognized function end")


def scan(start: int, data: bytes, startup: bool = False) -> Iterable[Candidate]:
    positions = [i for i in range(0, len(data), 16) if data[i : i + 3] in FRAMES]
    if not positions or positions[0] != 0:
        raise ValueError(f"{start:#x}: missing initial prologue")
    for first, last in zip(positions, positions[1:] + [len(data)]):
        part = data[first:last].rstrip(b"\xcc")
        if last - first - len(part) >= 16:
            raise ValueError(f"{start + first:#x}: excess padding")
        yield Candidate(
            start + first, len(part), body_size(start + first, part), startup
        )


def candidates(image: Image) -> dict[int, Candidate]:
    text = image.sections[".text"]
    ids = image.sections[".XTLID"]
    records = iter_unpack("<II", image.read(ids.address, ids.raw_size))
    first_api = min(va for key, va in records if key)
    # After the SDK, runtime and exception handlers is a separate cluster of
    # initializers and finalizers. The last byte of .text is a single zero.
    areas = [
        (text.address, first_api, False),
        (0x33ABA0, text.address + text.size - 1, True),
    ]
    return {
        c.address: c
        for lo, hi, startup in areas
        for c in scan(lo, image.read(lo, hi - lo), startup)
    }


def classify(
    spans: dict[int, Candidate],
    owned: Iterable["Placement"],
    path: Path = ROOT / "config/review.txt",
) -> dict[int, str]:
    state = {va: "startup" if c.startup else "unclassified" for va, c in spans.items()}
    for p in owned:
        if p.address not in spans or p.size != spans[p.address].size:
            raise ValueError(
                f"{p.symbol}: expected one entire function at {p.address:#x}"
            )
        # The deleting destructor wrapper and array constructor iterator
        # are emitted by Visual C++.
        generated = spans[p.address].startup or p.symbol.startswith(("??_H@", "??_G"))
        state[p.address] = "generated" if generated else "matched"

    starts = list(spans)
    for n, line in enumerate(path.read_text().splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        first, last, kind, _ = line.split(maxsplit=3)
        lo, hi = int(first, 16), int(last, 16)
        if (
            lo not in spans
            or hi not in spans
            or lo > hi
            or kind not in ("reviewed", "library", "generated")
        ):
            raise ValueError(f"{path}:{n}: bad review range")
        for va in starts[starts.index(lo) : starts.index(hi) + 1]:
            expected = "unclassified" if kind == "library" else "matched"
            if state[va] != expected:
                raise ValueError(
                    f"{path}:{n}: cannot mark {state[va]} {va:#x} as {kind}"
                )
            state[va] = kind
    return state


def audit(image: Image, entries: Iterable["Placement"]):
    spans = candidates(image)
    owned = (
        p
        for p in entries
        if p.size
        and not p.folded
        and image.sections[".text"].contains(p.address, p.size)
        # These frameless cleanup routines belong to their parent function.
        and not (p.symbol.startswith("__unwind$") and 0x33A470 <= p.address < 0x33ABA0)
    )
    return spans, classify(spans, owned)


INVENTORY = ROOT / "config/functions.txt"


def inventory_text(spans):
    """Store only function boundaries, without executable bytes or symbols."""
    rows = ["# Xbox VA, instruction bytes, embedded table bytes (hex)"]
    for c in spans.values():
        rows.append(f"{c.address:08x} {c.body:04x} {c.size - c.body:04x}")
    return "\n".join(rows) + "\n"


def inventory(path=INVENTORY):
    """Load the same two surveyed intervals on a machine without the disc."""
    result = {}
    last = 0x11000
    for line in path.read_text().splitlines():
        fields = line.partition("#")[0].split()
        if not fields:
            continue
        va, body, table = (int(value, 16) for value in fields)
        end = va + body + table
        startup = 0x33ABA0 <= va < end <= 0x33B47B
        if not (startup or 0x11000 <= va < end <= 0x3041E4):
            raise ValueError(f"outside Xbox function regions at {va:#x}")
        expected = 0x33ABA0 if last == 0x3041E4 else (last + 15) & ~15
        if va != expected or body <= 0 or table < 0:
            raise ValueError(f"bad function extent at {va:#x}")
        result[va] = Candidate(va, body + table, body, startup)
        last = end
    if last != 0x33B47B:
        raise ValueError("incomplete Xbox function inventory")
    return result
