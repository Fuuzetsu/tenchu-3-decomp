"""Check the VC7.1 standard library exclusions against compiler output."""

from collections import defaultdict
from pathlib import Path
from shutil import which
from struct import unpack_from
import subprocess

from coff import Contribution, read_object
from regions import Candidate
from xbe import Image, ROOT

# These addresses also have non-library uses. They can satisfy references
# from the probe but the probe does not classify them.
FOLDED = {0x13C50, 0x41A20, 0x2AA5D0, 0x301F00}

# Boundary calls, CRT helpers and exception metadata outside the probes.
EXTERNAL = {
    0: "__except_list",
    0x2A590: "??8Entry@@",
    0x30C730: "_memcpy",
    0x30CA6D: "??2@",
    0x30CA7B: "??3@",
    0x30CA80: "_memmove",
    0x30D2D0: "_strlen",
    0x30D87E: "__CxxThrowException",
    0x30D8B7: "??0exception@@QAE@XZ",
    0x30D8C8: "??0exception@@QAE@ABV0@@Z",
    0x30D917: "??1exception@@",
    0x30D9CC: "_cos",
    0x30DA7C: "_sin",
    0x30DB16: "_fabs",
    0x30E0B4: "_log10",
    0x30E1A4: "_acos",
    0x30E270: "_sqrt",
    0x30E318: "_atan2",
    0x30E32C: "_atan",
    0x30E4CC: "_modf",
    0x315480: "?_Xran@",
    0x3154C0: "?_Xlen@",
    0x4032D8: "??_7length_error@",
    0x4032E0: "??_7logic_error@",
    0x40BFD0: "??_7out_of_range@",
    0x4341D8: "__TI3?AVlength_error@",
    0x43481C: "__TI3?AVout_of_range@",
}


MATH_INLINES = {
    "_cosf",
    "_sinf",
    "_fabsf",
    "?fabs@@YAMM@Z",
    "_log10f",
    "?log10@@YAMM@Z",
    "_acosf",
    "_sqrtf",
    "_atan2f",
    "_atanf",
    "_modff",
}


def exclusions(spans: dict[int, Candidate]) -> set[int]:
    result = set()
    for row in (ROOT / "config/review.txt").read_text().splitlines():
        fields = row.split("#", 1)[0].split()
        if fields[2:5] in (["library", "VC7.1", "STL"], ["library", "VC7.1", "math"]):
            first, last = (int(x, 16) for x in fields[:2])
            result.update(a for a in spans if first <= a <= last)
    if not result:
        raise ValueError("missing standard library review evidence")
    return result


def references(
    image: Image,
    start: int,
    code: bytes,
    part: Contribution,
    sections: dict[int, Contribution],
):
    """Match one whole function and recover requirements on its callees."""
    fixed = bytearray(part.data)
    for off, _, _ in part.relocations:
        fixed[off : off + 4] = code[off : off + 4]
    if fixed != code:
        return None
    calls = set()
    for off, symbol, kind in part.relocations:
        if kind not in (6, 0x14):
            raise ValueError(f"unexpected library relocation {kind:#x}")
        target = unpack_from("<I", code, off)[0] - unpack_from("<I", part.data, off)[0]
        if kind == 0x14:
            target += start + off + 4
        target &= 0xFFFFFFFF
        name = symbol.name
        if symbol.section == part.index:
            if target != start + symbol.value:
                return None
        elif target in EXTERNAL:
            if not name.startswith(EXTERNAL[target]):
                return None
        elif name.startswith("__ehhandler$"):
            if not 0x33A4B0 <= target < 0x33ABA0:
                return None
        elif name.startswith(("??_C@", "?npos@")):
            data = sections[symbol.section].data
            try:
                actual = image.read(target, len(data))
            except ValueError:
                return None
            if not data or data != actual:
                return None
        else:
            calls.add((target, name))
    return frozenset(calls)


def resolve(matches):
    """Discard alternatives whose named dependencies cannot match together."""
    while True:
        names = {(a, name) for a, choices in matches.items() for name, _ in choices}
        invalid = [
            (a, item)
            for a, choices in matches.items()
            for item in choices
            if not item[1] <= names
        ]
        if not invalid:
            return
        for a, item in invalid:
            matches[a].remove(item)


def verify_library(image: Image, spans: dict[int, Candidate], flags, build: Path):
    compiler = which("cl71")
    if not compiler:
        raise ValueError("cl71 is missing")
    headers = Path(compiler).resolve().parent.parent / "lib" / "include"
    required = exclusions(spans)
    by_size = defaultdict(list)
    for a in required | FOLDED:
        size = spans[a].size
        by_size[size].append((a, image.read(a, size)))

    matches = defaultdict(set)
    build.mkdir(exist_ok=True)
    for n, opts in enumerate(([], ["/DCONSTANT_NPOS"])):
        obj = build / f"library_probe{n}.obj"
        command = [
            compiler,
            *flags,
            "/EHsc",
            f"/I{headers}",
            *opts,
            f"/Fo{obj}",
            "tools/library_probe.cpp",
        ]
        result = subprocess.run(
            command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT
        )
        if result.returncode:
            raise ValueError(result.stdout.decode(errors="replace"))
        sections = {part.index: part for part in read_object(obj)}
        for part in sections.values():
            if part.name != ".text" or not part.symbols:
                continue
            name = part.symbols[0].name
            if (
                "@std@@" not in name
                and name != "??2@YAPAXIPAX@Z"
                and name not in MATH_INLINES
            ):
                continue
            for a, code in by_size[part.size]:
                calls = references(image, a, code, part, sections)
                if calls is not None:
                    matches[a].add((name, calls))
    resolve(matches)
    missing = sorted(a for a in required if not matches[a])
    if missing:
        raise ValueError(
            "unconfirmed VC7.1 library exclusions at "
            + ", ".join(f"{a:#x}" for a in missing)
        )
    print(
        f"{len(required)} VC7.1 standard library exclusions checked against compiler probes"
    )
