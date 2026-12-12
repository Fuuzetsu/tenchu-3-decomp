"""File-backed virtual addresses and retail identity for the Xbox build."""

from dataclasses import dataclass
from hashlib import sha256
from pathlib import Path
from struct import unpack_from

ROOT = Path(__file__).resolve().parents[1]
ORIGINAL = ROOT / "discs/xbox/default.xbe"
SIZE = 5251072
SHA256 = "e7a2909056a56f38f857d9abb23724a10ae377b7dc39de3522ecac9e8915faef"


def verify(data: bytes) -> None:
    digest = sha256(data).hexdigest()
    if digest != SHA256:
        raise ValueError(f"Wrong default.xbe revision: expected {SHA256}, got {digest}")


@dataclass(frozen=True)
class Section:
    name: str
    address: int
    size: int
    offset: int
    raw_size: int

    def contains(self, address: int, size: int) -> bool:
        return (
            self.address <= address and 0 < size <= self.address + self.size - address
        )

    def file_offset(self, address: int, size: int) -> int:
        if (
            not self.contains(address, size)
            or address + size > self.address + self.raw_size
        ):
            raise ValueError(f"{address:#x}+{size:#x} outside {self.name} raw extent")
        return self.offset + (address - self.address)


class Image:
    def __init__(self, data: bytes):
        verify(data)
        self.data = data
        self.sections = {}
        base = unpack_from("<I", data, 0x104)[0]
        count, table = unpack_from("<II", data, 0x11C)
        for i in range(count):
            va, size, offset, raw_size, name_va = unpack_from(
                "<5I", data, table - base + 56 * i + 4
            )
            name = data[name_va - base : data.index(0, name_va - base)].decode("ascii")
            self.sections[name] = Section(name, va, size, offset, raw_size)

    def section(self, address: int, size: int) -> Section:
        for section in self.sections.values():
            if section.contains(address, size):
                return section
        raise ValueError(f"Unmapped span {address:#x}+{size:#x}")

    def offset(self, address: int, size: int) -> int:
        return self.section(address, size).file_offset(address, size)

    def read(self, address: int, size: int) -> bytes:
        start = self.offset(address, size)
        return self.data[start : start + size]
