"""Rebuild the embedded warning DDS using the user's compressed image blocks."""

from hashlib import sha256
from struct import pack

from xbe import Image

WARNING_SYMBOL = "?warningDDS@@3QBEB"
WARNING_UNIT = "assets/warning.dds"
BLOCKS_SHA256 = "4184b6f732e43bc1530d13f2601af1d22f299ab9e7a0149de8f09bc3bc4bedbc"
WIDTH = 512
HEIGHT = 256
HEADER = 128
# DXT5 stores 16 bytes for each 4 x 4 block. There is one level.
PAYLOAD = WIDTH // 4 * (HEIGHT // 4) * 16


def warning_texture(blocks: bytes) -> bytes:
    if len(blocks) != PAYLOAD or sha256(blocks).hexdigest() != BLOCKS_SHA256:
        raise ValueError("warning texture block data mismatch")
    # Size, dimensions, pixel format and linear size.
    flags = 0x1 | 0x2 | 0x4 | 0x1000 | 0x80000
    header = pack("<4s5I52x", b"DDS ", 124, flags, HEIGHT, WIDTH, PAYLOAD)
    pixel_format = pack("<II4s20x", 32, 4, b"DXT5")
    caps = pack("<I16x", 0x1000)
    return header + pixel_format + caps + blocks


def place_warning(image: Image, entries, rebuilt: bytearray) -> int:
    entry = entries[WARNING_SYMBOL]
    if entry.unit != WARNING_UNIT or entry.size != HEADER + PAYLOAD or entry.folded:
        raise ValueError("invalid warning texture placement")
    start = image.offset(entry.address, entry.size)
    dds = warning_texture(image.read(entry.address + HEADER, PAYLOAD))
    if image.read(entry.address, entry.size) != dds:
        raise ValueError("warning DDS header mismatch")
    rebuilt[start : start + entry.size] = dds
    return len(dds)
