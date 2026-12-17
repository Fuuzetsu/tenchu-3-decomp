"""Account for the retail game's code, data, alignment and storage."""

from bisect import bisect_right
from collections import Counter
from dataclasses import dataclass
from struct import unpack_from

from assets import WARNING_SYMBOL
from xbe import Image, ROOT

# Windows are half-open. Three room presets are inside the sound section.
# The remaining sections, imports, XBE headers and file alignment belong to
# the original container and platform. See docs/BOUNDARIES.md.
WINDOWS = {
    "text": (0x11000, 0x33B47C),
    "rooms": (0x377358, 0x3773E8),
    "constants": (0x401490, 0x40C020),
    "exception tables": (0x433FC4, 0x434B8C),
    "globals": (0x434BA0, 0x4FBC30),
    "storage": (0x500EF8, 0x1BD1294),
}

# Exclusions within the windows. Functions before the first XTL entry
# are classified separately by config/review.txt and the library probes.
EXCLUSIONS = (
    (0x3041E4, 0x33A470, "platform and runtime"),
    (0x33A590, 0x33A640, "library handlers"),
    (0x33A880, 0x33A8E0, "library handlers"),
    (0x33A9E0, 0x33AA70, "library handlers"),
    (0x33AB50, 0x33ABA0, "library handlers"),
    (0x4032C0, 0x4032E8, "STL constants"),
    (0x4032EC, 0x4032F0, "runtime constant"),
    (0x40A540, 0x40A544, "pad normalization"),
    (0x40BFB4, 0x40C000, "STL constants"),
    (0x4340F0, 0x4343C8, "library exception tables"),
    (0x4345EC, 0x4346C0, "library exception tables"),
    (0x4347F0, 0x434964, "library exception tables"),
    (0x434B0C, 0x434B8C, "library exception tables"),
    (0x434BA0, 0x434BB8, "runtime startup"),
    (0x434CA4, 0x434D24, "runtime startup"),
    (0x455FB0, 0x456008, "STL type descriptors"),
    (0x4FBBDC, 0x4FBBFC, "STL type descriptors"),
)


@dataclass(frozen=True)
class Span:
    start: int
    end: int
    kind: str
    name: str

    @property
    def size(self):
        return self.end - self.start


def reservations(path=ROOT / "config/storage.txt"):
    rows = {}
    for line in path.read_text().splitlines():
        fields = line.partition("#")[0].split()
        if not fields:
            continue
        address, size, left, right = fields
        va = int(address, 16)
        if va in rows:
            raise ValueError(f"duplicate BSS reservation at {va:#x}")
        rows[va] = (int(size, 16), left, right)
    return rows


def short_name(symbol):
    return symbol.lstrip("?").split("@")[0]


def gap(image, window, start, end, left, right, reserved):
    size = end - start
    if window == "storage":
        if size < 8:
            return Span(start, end, "BSS gap", "small gap")
        neighbors = short_name(left), short_name(right)
        if reserved.pop(start, None) != (size, *neighbors):
            raise ValueError(
                f"unknown BSS span {start:#x}+{size:#x} between {left} and {right}"
            )
        return Span(start, end, "reserved", " to ".join(neighbors))
    if window == "text" and start != 0x33B47B:
        expected = b"\xcc"
        limit = 15
    else:
        expected = b"\0"
        limit = 8
    if size > limit or image.read(start, size) != expected * size:
        raise ValueError(f"unexplained bytes in {window} at {start:#x}+{size:#x}")
    return Span(start, end, "padding", "int3" if expected == b"\xcc" else "zero")


def account(image: Image, entries, spans, states, storage=ROOT / "config/storage.txt"):
    """Every byte of every window must have exactly one explanation."""
    parts = [Span(a, b, "excluded", name) for a, b, name in EXCLUSIONS]
    for va, c in spans.items():
        state = states[va]
        if state == "library":
            parts.append(Span(va, va + c.size, "excluded", "surveyed library"))
        elif state not in ("reviewed", "generated"):
            raise ValueError(f"{state} function at {va:#x}")
    for p in entries.values():
        if p.folded or not p.size:
            continue
        va = p.address
        if p.symbol == WARNING_SYMBOL:
            kind = "asset"
        elif va in spans:
            kind = states[va]
        elif 0x33A470 <= va < 0x33ABA0 or 0x433FC4 <= va < 0x434B8C:
            kind = "unwind"
        elif va >= WINDOWS["storage"][0]:
            kind = "BSS"
        else:
            kind = "data"
        parts.append(Span(va, va + p.size, kind, p.symbol))

    reserved = reservations(storage)
    parts.sort(key=lambda p: p.start, reverse=True)
    result = []
    for window, (start, end) in WINDOWS.items():
        cursor = start
        left = "BSS" if window == "storage" else window
        while parts and parts[-1].start < end:
            part = parts.pop()
            if not cursor <= part.start < part.end <= end:
                raise ValueError(
                    f"overlap or invalid placement at {part.start:#x} ({part.name})"
                )
            if part.start > cursor:
                result.append(
                    gap(image, window, cursor, part.start, left, part.name, reserved)
                )
            result.append(part)
            cursor = part.end
            left = part.name
        if cursor < end:
            result.append(gap(image, window, cursor, end, left, window, reserved))
    if parts or reserved:
        raise ValueError("unaccounted source or stale BSS reservation")
    return result


def totals(layout):
    counts = Counter()
    for p in layout:
        counts[p.kind] += p.size
    return counts


def template(image: Image, layout):
    """Retain only excluded spans, unexamined sections and container bytes.

    The source and DDS slots are initially empty. Generate alignment bytes
    separately, including the final zero after the startup routines.
    """
    result = bytearray(len(image.data))
    cursor = 0
    for part in layout:
        if part.start >= WINDOWS["storage"][0]:
            continue
        offset = image.offset(part.start, part.size)
        if offset < cursor:
            raise ValueError("file order differs from the retail section order")
        if offset > cursor:
            result[cursor:offset] = image.data[cursor:offset]
        cursor = offset + part.size
        if part.kind == "excluded":
            result[offset:cursor] = image.data[offset:cursor]
        elif part.kind == "padding" and part.name == "int3":
            result[offset:cursor] = b"\xcc" * part.size
    result[cursor:] = image.data[cursor:]
    return result


# Indexed operands can use a displacement just below the actual array.
# Check the relocation symbol as well as the address before accepting one.
BIASED = {
    (0x500FA4, "effectWords"): 17,
    (0x8DF11E, "skyIndices"): 3,
    (0x8E0F0C, "stageActors"): 1,
}


class References:
    def __init__(self, layout):
        self.gaps = [p for p in layout if p.kind in ("padding", "reserved", "BSS gap")]
        self.starts = [p.start for p in self.gaps]
        self.count = 0
        self.biased = Counter()

    def check(self, part, linked):
        for offset, symbol, kind in part.relocations:
            if kind != 6:  # IMAGE_REL_I386_DIR32
                continue
            self.count += 1
            target = unpack_from("<I", linked, offset)[0]
            index = bisect_right(self.starts, target) - 1
            if index < 0 or self.gaps[index].end <= target:
                continue
            key = target, short_name(symbol.name)
            if key not in BIASED:
                raise ValueError(f"{symbol.name} points into a gap at {target:#x}")
            self.biased[key] += 1

    def finish(self):
        if self.biased != BIASED:
            raise ValueError(f"changed indexed displacements: {self.biased}")
