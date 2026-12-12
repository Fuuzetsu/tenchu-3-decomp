"""Check camera indices and compare the game decoder against an independent reader."""

import argparse
from pathlib import Path
import re
from struct import unpack_from
import subprocess

from extract import SECTOR, entries, extract, read_at
from xbe import Image


def require(ok, message):
    if not ok:
        raise ValueError(message)


class Disc:
    def __init__(self, stream):
        self.stream = stream
        self.image = Image(extract(stream))
        self.root = unpack_from("<II", read_at(stream, 32, SECTOR), 20)
        self.directories = {}

    def read(self, path):
        location = self.root
        parts = ("media/k2/" + path).lower().encode("ascii").split(b"/")
        for i, part in enumerate(parts):
            if location not in self.directories:
                require(0 < location[1] <= 0x40000, "Invalid directory size")
                self.directories[location] = {
                    name: (pos, size, directory)
                    for name, pos, size, directory in entries(
                        read_at(self.stream, *location)
                    )
                }
            directory = self.directories[location]
            require(part in directory, f"Missing {path}")
            sector, size, folder = directory[part]
            require(folder == (i + 1 < len(parts)), f"Invalid path {path}")
            location = sector, size
        require(location[1] <= 64 * 1024 * 1024, f"Oversized file {path}")
        return read_at(self.stream, *location)


def camera_data(disc):
    archive = disc.read("BIN/CAM.BIN")
    header = disc.read("CAMERA/CAM.H").decode("ascii")
    events = unpack_from("<30i", disc.image.read(0x4DB248, 120))
    shots = unpack_from("<4i", disc.image.read(0x4DB2C4, 16))
    index = re.findall(r"FPOSI_CAM_(\w+)_(HCM|CAM) (\d+)", header)
    require(len(index) == 15, "Unexpected camera index")
    for name, ext, offset in index:
        data = disc.read(f"CAMERA/{name}.{ext}")
        pos = int(offset)
        require(archive[pos : pos + len(data)] == data, name)
        if ext == "HCM":
            require(pos == shots[3 if name == "CAMALL" else int(name[-2:])], name)
            _, s, p, n, q, r, _ = unpack_from("<BBhhhhh", data)
            require(12 + s * 4 + p * 8 + n * 28 + q * 24 + r * 16 == len(data), name)
            for i in range(s):
                count, _, start = unpack_from("<BBh", data, 12 + i * 4)
                require(0 <= start <= p - count, name)
        else:
            # The stage 17 offset in the XBE is one byte early.
            require(pos == events[int(name[-2:])] + (name == "EVSTG17"), name)
            c, n = unpack_from("<hh", data)
            require(((4 * c + 19) & ~15) + n * 80 == len(data), name)
            for i in range(c):
                _, count, start, _ = unpack_from("<BBBB", data, 4 + i * 4)
                require(start + count <= n, name)
    print(f"{len(index)} camera files match CAM.BIN and the expected sequence layouts")


def reference(data, size):
    """Use distances into prior output instead of the game's wrapping window."""
    require(len(data) >= 8, "Missing stream header")
    literals, pairs = unpack_from("<II", data)
    require(
        8 <= literals <= pairs <= len(data) and pairs % 2 == 0, "Bad stream offsets"
    )
    limit = pairs
    out = bytearray()
    for pos in range(8, literals - 3, 4):
        word = unpack_from("<I", data, pos)[0]
        for shift in range(31, -1, -1):
            if word & (1 << shift):
                require(literals < limit, "Missing literal")
                out.append(data[literals])
                literals += 1
            else:
                require(pairs + 2 <= len(data), "Missing pair")
                pair = unpack_from("<H", data, pairs)[0]
                pairs += 2
                start = pair >> 4
                if not start:
                    require(len(out) == size, "Wrong expanded length")
                    return out
                distance = (len(out) - start) % 4096 + 1
                require(distance <= len(out), "Uninitialized dictionary read")
                for _ in range((pair & 15) + 2):
                    out.append(out[-distance])
            require(len(out) <= size, "Output exceeds declared length")
    raise ValueError("Missing terminator")


def game_over(disc):
    harness = Path(".build/decode-entry")
    harness.parent.mkdir(exist_ok=True)
    subprocess.run(
        [
            "g++",
            "-O2",
            "-fno-strict-aliasing",
            "-ffunction-sections",
            "-Wl,--gc-sections",
            "-Iinclude",
            "tools/tests/decode_entry.cpp",
            "src/system/archive.cpp",
            "-o",
            harness,
        ],
        check=True,
    )
    count = total = 0
    for files, table, n in [
        (0x4A6F90, 0x4A6FC0, 3),
        (0x4A89D0, 0x4A8A00, 4),
        (0x4A8C30, 0x4A8C60, 9),
    ]:
        for lang in range(3):
            path, length = unpack_from("<II", disc.image.read(files + 8 * lang, 8))
            name = disc.image.read(path, 20).split(b"\0")[0].decode("ascii")
            require(name.endswith(";1"), name)
            archive = disc.read(name[1:-2].replace("\\", "/"))
            require(len(archive) <= length < len(archive) + SECTOR, name)
            spans = []
            for i in range(n):
                off, packed, size, _ = unpack_from(
                    "<4I", disc.image.read(table + (lang * n + i) * 16, 16)
                )
                spans.append((off, off + packed))
                data = archive[off : off + packed]
                require(len(data) == packed, name)
                expected = reference(data, size)
                actual = subprocess.check_output(
                    [harness, str(packed), str(size)], input=data
                )
                require(actual == expected, f"{name} entry {i} mismatch")
                count += 1
                total += size
            spans.sort()
            require(
                spans[0][0] == 0
                and spans[-1][1] == len(archive)
                and all(a[1] == b[0] for a, b in zip(spans, spans[1:])),
                name,
            )
    print(f"{count} Game Over entries match the independent decoder ({total:,} bytes)")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("iso", type=Path)
    args = parser.parse_args()
    with args.iso.open("rb") as stream:
        disc = Disc(stream)
        camera_data(disc)
        game_over(disc)


if __name__ == "__main__":
    main()
