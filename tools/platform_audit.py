"""Check the dependencies of the Xbox platform exclusions without rebuilding them."""

from collections import Counter
from struct import iter_unpack

from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

from library_probe import EXTERNAL, exclusions
from regions import Candidate
from xbe import Image

# The framework uses virtual calls on the base application. The only derived
# methods it dispatches are initialize, update and render (twice on one path).
CALLBACKS = Counter(
    {
        (0x302030, "dword ptr [eax]"): 1,
        (0x302130, "dword ptr [edx + 4]"): 1,
        (0x302130, "dword ptr [edx + 8]"): 2,
    }
)

# Calls outside .text must land in an executable library section. Within
# .text, XTL entries, imported runtime helpers and the voice engine are
# interspersed with implementation details that the title never calls.
MODULES = {"D3D", "D3DX", "DSOUND", "WMADEC", "XMV", "XONLINE", "XNET", "XPP"}
VOICE_START, VOICE_END = 0x31698A, 0x316CD7

# Static references in the framework and forwarding inlines. Ordinary
# float constants can be shared between applications and libraries.
PLATFORM_DATA = {
    0x4010A8,
    0x4011C0,
    0x4012C8,  # indexed D3D table bases, including biased addresses
    0x401438,
    0x40143C,  # D3D tables
    0x40A540,
    0x40C048,  # pad normalization constants
    0x40C020,
    0x40C030,  # base vtable and frame rate format
    0x4FBC30,  # pad polling parameters
    0x1BD1290,
    0x1BD1294,  # application and device
    0x1BD1298,
    0x1BD129C,  # frame rate counters
    0x1BD12A8,
    0x1BD12AC,
    0x1BD12AE,  # raw pad states
    0x1BD1300,
    0x1BD1324,
    0x1BD1328,
    0x1BD13B6,
    0x1BD13D0,  # controller ports
}


def external_calls(image: Image, entries, targets: Counter) -> Counter:
    ids = image.sections[".XTLID"]
    tagged = {
        va
        for key, va in iter_unpack("<II", image.read(ids.address, ids.raw_size))
        if key
    }
    named = {p.address for p in entries.values() if not p.size}
    totals = Counter()
    for target, count in targets.items():
        section = image.section(target, 1).name
        if section in MODULES:
            family = section
        elif section != ".text":
            raise ValueError(f"call into {section} at {target:#x}")
        elif target in tagged:
            family = "XTL"
        elif VOICE_START <= target <= VOICE_END:
            family = "voice engine"
        elif target in EXTERNAL or 0x30C680 <= target <= 0x30ED24 and target in named:
            family = "VC7.1 runtime"
        elif 0x30B1E6 <= target <= 0x30C055 and target in named:
            family = "graphics math"
        elif 0x3041E4 <= target <= 0x306850 and target in named:
            family = "system API"
        elif target == 0x315500 and target in named:
            family = "link status"
        else:
            raise ValueError(
                f"unknown direct call outside surveyed regions at {target:#x}"
            )
        totals[family] += count
    return totals


def platform_dependencies(image: Image, spans: dict[int, Candidate], state, entries):
    """Flag hidden game calls and static dependencies in non-CRT exclusions."""
    probes = exclusions(spans)
    platform = {a for a in spans if state[a] == "library"} - probes
    engine = Cs(CS_ARCH_X86, CS_MODE_32)
    engine.detail = True
    callbacks = Counter()
    shared = {p.address for p in entries.values() if p.symbol.startswith("__real@")}
    for start in sorted(platform):
        c = spans[start]
        for ins in engine.disasm(image.read(start, c.body), start):
            if ins.mnemonic == "call":
                if ins.operands[0].type != X86_OP_IMM:
                    callbacks[start, ins.op_str] += 1
                    continue
                target = ins.operands[0].imm
                # Folded empty constructors also serve the lobby data getter.
                if (
                    target in spans
                    and state[target] != "library"
                    and not (target == 0x301F00 and start in {0x4FEB0, 0x52AB0})
                ):
                    raise ValueError(
                        f"platform entry {start:#x} calls game code {target:#x}"
                    )
                continue
            for operand in ins.operands:
                if operand.type == X86_OP_MEM:
                    address = operand.mem.disp
                elif operand.type == X86_OP_IMM:
                    address = operand.imm
                else:
                    continue
                if image.sections[".rdata"].contains(address, 1) or image.sections[
                    ".data"
                ].contains(address, 1):
                    if address not in PLATFORM_DATA and address not in shared:
                        raise ValueError(
                            f"platform entry {start:#x} refers to {address:#x}"
                        )
    if callbacks != CALLBACKS:
        raise ValueError(f"unexpected framework callbacks {callbacks}")
    return len(platform)
