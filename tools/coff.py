"""Read the per-function sections produced by Visual C++ 7.1 /Gy."""

from dataclasses import dataclass
from pathlib import Path
from struct import iter_unpack, unpack_from, pack_into


@dataclass(frozen=True)
class Symbol:
    name: str
    value: int
    section: int
    fallback: str | None = None


@dataclass
class Contribution:
    index: int
    name: str
    size: int
    data: bytes
    symbols: list[Symbol]
    relocations: list[tuple[int, Symbol, int]]

    def link(
        self,
        base: int,
        addresses: dict[str, int],
        sections: dict[int, int] | None = None,
    ) -> bytes:
        out = bytearray(self.data)
        for off, symbol, kind in self.relocations:
            if off + 4 > len(out):
                raise ValueError(f"{self.name}: bad relocation offset {off:#x}")
            # Local labels (including jump tables) are relative to their own
            # contribution. Other symbols require a declared virtual address.
            if symbol.section == self.index:
                target = base + symbol.value
            elif sections and symbol.section in sections:
                # The compiler can reference an interior label in a different
                # section of this object, such as an unwind action or handler.
                target = sections[symbol.section] + symbol.value
            elif symbol.section == -1:
                target = symbol.value
            elif symbol.name in addresses:
                target = addresses[symbol.name]
            elif symbol.fallback is not None and symbol.fallback in addresses:
                target = addresses[symbol.fallback]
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
    weak = {}
    i = 0
    while i < nsyms:
        off = table + 18 * i
        name, value, section, _, storage, aux = unpack_from("<8sIhHBB", data, off)
        if name[:4] == bytes(4):
            start = strings + unpack_from("<I", name, 4)[0]
            name = data[start : data.index(0, start)]
        symbol = name.rstrip(b"\0").decode("ascii")
        # Numbering restarts in each translation unit. Apply the same
        # qualification to definitions and to all relocations that use them.
        if unit and symbol.startswith(("_$E", "_$S")) and symbol[3:].isdigit():
            symbol = f"{unit}:{symbol}"
        symbols[i] = Symbol(symbol, value, section)
        if storage == 105:  # IMAGE_SYM_CLASS_WEAK_EXTERNAL
            if aux != 1 or section != 0:
                raise ValueError(f"{path}: invalid weak external {symbol}")
            weak[i] = unpack_from("<II", data, off + 18)
        i += 1 + aux
    # VC7.1 emits weak references to vector deleting destructors in
    # vtables. If absent, the auxiliary record names the scalar variant.
    for index, (target, search) in weak.items():
        sym = symbols[index]
        if search not in (1, 2, 3) or target not in symbols or target in weak:
            raise ValueError(f"{path}: invalid fallback for {sym.name}")
        symbols[index] = Symbol(sym.name, sym.value, sym.section, symbols[target].name)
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
        if name == ".sxdata":
            # The SafeSEH directive lists COFF symbol numbers for the linker.
            # The Xbox image contains the handlers but no such symbol table.
            for (number,) in iter_unpack("<I", payload):
                if number not in symbols or not symbols[number].name.startswith(
                    "__ehhandler$"
                ):
                    raise ValueError(f"{path}: unknown SafeSEH handler {number}")
            continue
        refs = []
        for j in range(nrel):
            pos, index, kind = unpack_from("<IIH", data, relocs + 10 * j)
            refs.append((pos, symbols[index], kind))
        owners = [s for s in symbols.values() if s.section == i and s.name != name]
        result.append(Contribution(i, name, size, payload, owners, refs))
    # Anonymous $L and $T label numbers change with header edits. Identify
    # the pair of compiler-generated contributions by the owning function.
    by_index = {p.index: p for p in result}
    for code in result:
        if code.name != ".text$x":
            continue
        handlers = [s.name for s in code.symbols if s.name.startswith("__ehhandler$")]
        metadata = {
            s.section
            for _, s, _ in code.relocations
            if s.section in by_index and by_index[s.section].name == ".xdata$x"
        }
        if len(handlers) != 1 or len(metadata) != 1:
            raise ValueError(f"{path}: unrecognized exception contributions")
        owner = handlers[0].removeprefix("__ehhandler$")
        table = by_index[metadata.pop()]
        code.symbols.insert(0, Symbol("__unwind$" + owner, 0, code.index))
        table.symbols.insert(0, Symbol("__unwindmap$" + owner, 0, table.index))
    return result
