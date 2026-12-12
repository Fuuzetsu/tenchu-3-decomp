"""Read the per-function sections produced by Visual C++ 7.1 /Gy."""

from dataclasses import dataclass
from pathlib import Path
from struct import unpack_from, pack_into


@dataclass(frozen=True)
class Symbol:
    name: str
    value: int
    section: int


@dataclass
class Contribution:
    index: int
    name: str
    size: int
    data: bytes
    symbols: list[Symbol]
    relocations: list[tuple[int, Symbol, int]]

    def link(self, base: int, addresses: dict[str, int]) -> bytes:
        out = bytearray(self.data)
        for off, symbol, kind in self.relocations:
            if off + 4 > len(out):
                raise ValueError(f"{self.name}: bad relocation offset {off:#x}")
            # Local labels (including jump tables) are relative to their own
            # contribution. Other symbols require a declared virtual address.
            if symbol.section == self.index:
                target = base + symbol.value
            elif symbol.section == -1:
                target = symbol.value
            elif symbol.name in addresses:
                target = addresses[symbol.name]
            else:
                raise ValueError(f"Unknown symbol {symbol.name} at {base + off:#x}")
            value = unpack_from("<I", out, off)[0] + target
            if kind == 0x14:  # IMAGE_REL_I386_REL32
                value -= base + off + 4
            elif kind != 6:  # IMAGE_REL_I386_DIR32
                raise ValueError(f"Unsupported relocation {kind:#x} at {base + off:#x}")
            pack_into("<I", out, off, value & 0xFFFFFFFF)
        return bytes(out)


def read_object(path: Path, unit: str = "") -> list[Contribution]:
    data = path.read_bytes()
    machine, count, _, table, nsyms, optional, _ = unpack_from("<HHIIIHH", data)
    if machine != 0x14C or optional:
        raise ValueError(f"{path} is not an i386 COFF object")
    strings = table + 18 * nsyms
    symbols = {}
    i = 0
    while i < nsyms:
        off = table + 18 * i
        name, value, section, _, _, aux = unpack_from("<8sIhHBB", data, off)
        if name[:4] == bytes(4):
            start = strings + unpack_from("<I", name, 4)[0]
            name = data[start : data.index(0, start)]
        symbol = name.rstrip(b"\0").decode("ascii")
        # Numbering restarts in each translation unit. Apply the same
        # qualification to definitions and to all relocations that use them.
        if unit and symbol.startswith(("_$E", "_$S")) and symbol[3:].isdigit():
            symbol = f"{unit}:{symbol}"
        symbols[i] = Symbol(symbol, value, section)
        i += 1 + aux
    result = []
    for i in range(1, count + 1):
        raw, _, _, size, offset, relocs, _, nrel, _, flags = unpack_from(
            "<8s6I2HI", data, 20 + 40 * (i - 1)
        )
        name = raw.rstrip(b"\0").decode("ascii")
        if not size or name in {".drectve", ".debug$S", ".debug$T"}:
            continue
        bss = flags & 0x80
        payload = b"" if bss else data[offset : offset + size]
        if not bss and (not offset or len(payload) != size):
            raise ValueError(f"{path}: truncated {name}")
        refs = []
        for j in range(nrel):
            pos, index, kind = unpack_from("<IIH", data, relocs + 10 * j)
            refs.append((pos, symbols[index], kind))
        owners = [s for s in symbols.values() if s.section == i and s.name != name]
        result.append(Contribution(i, name, size, payload, owners, refs))
    return result
