"""Import the verified executable only. No Xbox SDK or disc utilities needed."""

import argparse
from pathlib import Path
from struct import unpack_from
from typing import BinaryIO

from xbe import ORIGINAL, SIZE, SHA256, verify

SECTOR = 2048
MAGIC = b"MICROSOFT*XBOX*MEDIA"


def read_at(stream: BinaryIO, sector: int, size: int) -> bytes:
    stream.seek(sector * SECTOR)
    data = stream.read(size)
    if len(data) != size:
        raise ValueError(f"Truncated disc at sector {sector}")
    return data


def entries(directory: bytes):
    pending = [0]
    seen = set()
    while pending:
        off = pending.pop()
        if off in seen or off + 14 > len(directory):
            raise ValueError("Invalid XDVDFS directory link")
        seen.add(off)
        left, right, sector, size, flags, length = unpack_from(
            "<HHIIBB", directory, off
        )
        if not length or off + 14 + length > len(directory):
            raise ValueError("Invalid XDVDFS filename")
        name = directory[off + 14 : off + 14 + length]
        yield name.lower(), sector, size, bool(flags & 0x10)
        pending.extend(child * 4 for child in (left, right) if child)


def find_default(directory: bytes) -> tuple[int, int]:
    matches = [
        (sector, size)
        for name, sector, size, is_dir in entries(directory)
        if name == b"default.xbe" and not is_dir
    ]
    if len(matches) != 1:
        raise ValueError("Expected one default.xbe in XDVDFS root")
    return matches[0]


def extract(stream: BinaryIO) -> bytes:
    if stream.read(4) == b"XBEH":
        data = read_at(stream, 0, SIZE)
        if stream.read(1):
            raise ValueError("Unexpected bytes after default.xbe")
    else:
        header = read_at(stream, 32, SECTOR)
        if not header.startswith(MAGIC) or not header.endswith(MAGIC):
            raise ValueError("Expected a game-partition XISO or default.xbe")
        sector, size = unpack_from("<II", header, len(MAGIC))
        if size > 0x40000:
            raise ValueError("Invalid XDVDFS root size")
        start, length = find_default(read_at(stream, sector, size))
        if length != SIZE:
            raise ValueError(
                f"Unexpected default.xbe length {length} (expected {SIZE})"
            )
        data = read_at(stream, start, length)
    verify(data)
    return data


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("path", type=Path)
    args = parser.parse_args()
    try:
        with args.path.open("rb") as stream:
            data = extract(stream)
        ORIGINAL.parent.mkdir(parents=True, exist_ok=True)
        if ORIGINAL.exists():
            verify(ORIGINAL.read_bytes())
        else:
            with ORIGINAL.open("xb") as dest:
                dest.write(data)
        print(f"{SHA256}  {ORIGINAL}")
    except (OSError, ValueError) as exc:
        parser.error(str(exc))


if __name__ == "__main__":
    main()
