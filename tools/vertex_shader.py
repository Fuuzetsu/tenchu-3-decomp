"""Assemble the subset of NV2A vertex instructions used by the models."""

from pathlib import Path
import re

MAC = "nop mov mul add mad dp3 dph dp4 dst min max slt sge arl".split()
ILU = "nop imov rcp rcc rsq exp log lit".split()
OUTPUT = {"oPos": 0, "oD0": 3, "oD1": 4, "oFog": 5, "oT0": 9, "oT1": 10}
CHANNELS = "xyzw"
OPERAND = re.compile(
    r"(-?)(?:([rv])(\d+)|c(-?\d+)|c\[a0\.x\+(\d+)\])(?:\.([xyzw]{1,4}))?"
)
TARGET = re.compile(r"(r\d+|o\w+)(?:\.([xyzw]{1,4}))?(?:@r(\d+))?")


def check(condition, message):
    if not condition:
        raise ValueError(message)


class Instruction:
    """One vector operation and/or one parallel inverse logic operation."""

    def __init__(self):
        self.mac = self.ilu = 0
        self.inputs = [2, 2, 2]  # Unused ports select v0.x.
        self.vertex = self.constant = self.temp = None
        self.result = 0

    def source(self, text):
        match = OPERAND.fullmatch(text)
        check(match, f"Invalid source {text}")
        negative, bank, register, direct, indexed, swizzle = match.groups()
        if bank == "r":
            number = int(register)
            check(number <= 12, text)
            mux = 1
        elif bank == "v":
            number = int(register)
            check(number <= 15 and self.vertex in (None, number), text)
            self.vertex = number
            mux = 2
        else:
            number = int(direct or indexed) + 96
            relative = indexed is not None
            check(
                0 <= number < 192 and self.constant in (None, (number, relative)), text
            )
            self.constant = (number, relative)
            mux = 3
        channels = swizzle or CHANNELS
        check(len(channels) in (1, 4), text)
        if len(channels) == 1:
            channels *= 4
        code = int(bool(negative))
        for channel in channels:
            code = (code << 2) | CHANNELS.index(channel)
        # The original assembler also filled the register field of v/c operands.
        return code << 6 | (number & 15) << 2 | mux

    def temporary(self, number):
        check(number < 12 and self.temp is None, "Conflicting temporary registers")
        self.temp = number

    def destination(self, text, scalar):
        for target in text.split("+"):
            match = TARGET.fullmatch(target)
            check(match, f"Invalid destination {target}")
            register, mask, unused = match.groups()
            mask = mask or CHANNELS
            check("".join(c for c in CHANNELS if c in mask) == mask, mask)
            bits = sum(8 >> CHANNELS.index(c) for c in mask)
            if register.startswith("r"):
                check(unused is None, target)
                if scalar and self.mac:
                    check(register == "r1", "Paired ILU writes r1")
                else:
                    self.temporary(int(register[1:]))
                shift = 16 if scalar else 24
                check(not (self.result & (15 << shift)), "Repeated temporary write")
                self.result |= bits << shift
            else:
                check(register in OUTPUT and not (self.result & 0x800), target)
                if unused is not None:
                    self.temporary(int(unused))
                self.result |= (
                    bits << 12 | 0x800 | OUTPUT[register] << 3 | int(scalar) << 2
                )

    def issue(self, statement):
        opcode, args = statement.strip().split(None, 1)
        dest, *operands = (arg.strip() for arg in args.split(","))
        check(opcode != "nop", opcode)
        if opcode in MAC:
            check(not self.mac and not self.ilu, "MAC must be first")
            self.mac = MAC.index(opcode)
            ports = {"arl": [0], "mov": [0], "add": [0, 2], "mad": [0, 1, 2]}.get(
                opcode, [0, 1]
            )
            if opcode == "arl":
                check(dest == "a0.x", dest)
            else:
                self.destination(dest, False)
        else:
            check(opcode in ILU and not self.ilu, opcode)
            check(MAC[self.mac] not in ("add", "mad"), "Port C already in use")
            self.ilu = ILU.index(opcode)
            self.destination(dest, True)
            ports = [2]
        for port, operand in zip(ports, operands, strict=True):
            self.inputs[port] = self.source(operand)

    def encode(self):
        a, b, c = self.inputs
        constant, relative = self.constant or (0, False)
        ops = self.ilu << 25 | self.mac << 21 | constant << 13 | (self.vertex or 0) << 9
        output = (self.temp or 0) << 20 | self.result | int(relative) << 1
        return (
            0,
            ops | a >> 6,
            (a & 63) << 26 | b << 11 | c >> 4,
            (c & 15) << 28 | output,
        )


def assemble(source):
    words = []
    for line_number, line in enumerate(source.splitlines(), 1):
        line = line.partition("//")[0].strip()
        if not line:
            continue
        slot = Instruction()
        try:
            for op in line.split("|"):
                slot.issue(op)
        except ValueError as error:
            raise ValueError(f"line {line_number} ({line}) {error}") from error
        words.extend(slot.encode())
    count = len(words) // 4
    check(1 <= count <= 136, f"Invalid program length {count}")
    words[-1] |= 1
    return [count << 16 | 0x2078, *words]


def build_shaders():
    output = Path(".build/shaders")
    output.mkdir(parents=True, exist_ok=True)
    for path in sorted(Path("src/model/shaders").glob("*.vsh")):
        try:
            program = assemble(path.read_text())
        except ValueError as error:
            raise ValueError(f"{path} {error}") from error
        words = [f"0x{word:08x}," for word in program]
        lines = [words[0]] + [
            " ".join(words[i : i + 4]) for i in range(1, len(words), 4)
        ]
        (output / path.with_suffix(".inc").name).write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    build_shaders()
