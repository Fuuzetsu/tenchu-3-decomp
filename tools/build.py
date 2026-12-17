"""Compile, relocate and verify complete source contributions in default.xbe."""

import argparse
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass
from pathlib import Path
import subprocess
import sys

from assets import WARNING_SYMBOL, place_warning
from boundaries import References, account, template, totals
from coff import Contribution, read_object
from library_probe import verify_library
from regions import audit, inventory
from vertex_shader import build_shaders
from xbe import Image, ORIGINAL, ROOT, verify

BUILD = Path(".build")
FLAGS = ["/nologo", "/c", "/Od", "/Z7", "/arch:SSE", "/Gy", "/GF", "/Iinclude", "/W3"]
UNIT_FLAGS = {
    "audio/bank_loader.cpp": ["/EHsc", "/GS"],
    "audio/bank_paths.cpp": ["/EHsc", "/GS"],
    "audio/init.cpp": ["/EHsc"],
    "audio/mixer_create.cpp": ["/EHsc"],
    "audio/mixer_init.cpp": ["/EHsc"],
    "audio/sound.cpp": ["/EHsc"],
    "audio/stream.cpp": ["/EHsc"],
    "audio/thread.cpp": ["/EHsc"],
    "audio/track_cache.cpp": ["/EHsc"],
    "results/mission.cpp": ["/GS"],
    "save/storage.cpp": ["/GS"],
    "stage/area_meshes.cpp": ["/EHsc"],
    "stage/arm_spark.cpp": ["/GS"],
    "stage/bo_blood.cpp": ["/GS"],
    "stage/bs02_capture.cpp": ["/GS"],
    "stage/burning.cpp": ["/GS"],
    "stage/cut_spray.cpp": ["/GS"],
    "stage/death.cpp": ["/GS"],
    "stage/effect_surface.cpp": ["/GS"],
    "stage/event_track.cpp": ["/GS"],
    "stage/enemy_floor.cpp": ["/GS"],
    "stage/explosion.cpp": ["/GS"],
    "stage/fire_burst.cpp": ["/GS"],
    "stage/g_effect.cpp": ["/GS"],
    "stage/gero_ground.cpp": ["/GS"],
    "stage/grapple_draw.cpp": ["/GS"],
    "stage/enchantment.cpp": ["/GS"],
    "stage/enchant_burst.cpp": ["/GS"],
    "stage/fuse.cpp": ["/GS"],
    "stage/friend_labels.cpp": ["/GS"],
    "stage/player_lists.cpp": ["/GS"],
    "stage/friend_feedback.cpp": ["/GS"],
    "stage/feedback_menu.cpp": ["/GS"],
    "stage/invite_account.cpp": ["/GS"],
    "stage/lobby_notice.cpp": ["/GS"],
    "stage/online_lobby.cpp": ["/GS"],
    "stage/gun_effect.cpp": ["/GS"],
    "stage/gun_hit.cpp": ["/GS"],
    "stage/guard_cancel.cpp": ["/GS"],
    "stage/item_light.cpp": ["/GS"],
    "stage/blow_effect.cpp": ["/GS"],
    "stage/charge.cpp": ["/GS"],
    "stage/tesshu_skills.cpp": ["/GS"],
    "stage/hadou.cpp": ["/GS"],
    "stage/hit_spark.cpp": ["/GS"],
    "stage/hook_draw.cpp": ["/GS"],
    "stage/item_loss.cpp": ["/GS"],
    "stage/item_sound.cpp": ["/GS"],
    "stage/wire_effect.cpp": ["/GS"],
    "stage/karyu.cpp": ["/GS"],
    "stage/ice_effect.cpp": ["/GS"],
    "stage/kim_to.cpp": ["/GS"],
    "stage/magic_guard.cpp": ["/GS"],
    "stage/magic_spark.cpp": ["/GS"],
    "stage/ofuda_flight.cpp": ["/GS"],
    "stage/player_load.cpp": ["/GS"],
    "stage/poison_effect.cpp": ["/GS"],
    "stage/rising_rock.cpp": ["/GS"],
    "stage/mc_gun.cpp": ["/GS"],
    "stage/recorded_effects.cpp": ["/GS"],
    "stage/stage26_flare.cpp": ["/GS"],
    "stage/special_damage.cpp": ["/GS"],
    "stage/puppet.cpp": ["/GS"],
    "stage/sound_frame.cpp": ["/GS"],
    "stage/send_input.cpp": ["/GS"],
    "stage/send_world.cpp": ["/GS"],
    "stage/send_menu.cpp": ["/GS"],
    "stage/session_open.cpp": ["/GS"],
    "stage/session_transport.cpp": ["/GS"],
    "stage/session_dispatch.cpp": ["/GS"],
    "stage/session_join.cpp": ["/GS"],
    "stage/session_update.cpp": ["/GS"],
    "stage/sinm.cpp": ["/GS"],
    "stage/spout.cpp": ["/GS"],
    "stage/skill_cast.cpp": ["/GS"],
    "stage/smoke_ball.cpp": ["/GS"],
    "stage/wrath.cpp": ["/GS"],
    "results/flower.cpp": ["/GS"],
    "model/shaders.cpp": ["/I.build/shaders"],
    "model/evaluate.cpp": ["/EHsc"],
    "model/pool_init.cpp": ["/EHsc"],
    "model/cloth_init.cpp": ["/EHsc"],
    "model/stage_cloth_init.cpp": ["/EHsc"],
    "model/detached.cpp": ["/GS"],
    "model/floor.cpp": ["/GS"],
    "model/fit_pose.cpp": ["/GS"],
    "model/legacy_init.cpp": ["/EHsc"],
    "stage/scenery.cpp": ["/EHsc"],
    "model/legacy_slots.cpp": ["/EHsc"],
    "model/legacy_item.cpp": ["/GS"],
    "model/legacy_mesh.cpp": ["/GS"],
    "model/stage_mesh.cpp": ["/GS"],
    "model/stage_draw.cpp": ["/EHsc"],
    "model/stage_geometry.cpp": ["/GS"],
    "model/mesh.cpp": ["/GS"],
    "collision/surface.cpp": ["/GS"],
    "draw/textures.cpp": ["/GS"],
    "system/archive.cpp": ["/GS"],
    "system/dashboard.cpp": ["/GS"],
    "system/main.cpp": ["/GS"],
    "system/resource.cpp": ["/GS"],
    "system/shared_input.cpp": ["/GS"],
    "system/texture_index.cpp": ["/GS"],
    "system/update_input.cpp": ["/GS"],
    "title/character_scenery.cpp": ["/GS"],
    "title/character_pose.cpp": ["/GS"],
    "title/character_shadow.cpp": ["/GS"],
}


@dataclass(frozen=True)
class Placement:
    address: int
    size: int
    unit: str
    symbol: str
    folded: bool = False


def read_map(path: Path) -> dict[str, Placement]:
    entries = {}
    for number, line in enumerate(path.read_text().splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        va, size, unit, symbol = line.split()
        entry = Placement(
            int(va, 16),
            int(size, 16),
            unit.removeprefix("="),
            symbol,
            unit.startswith("="),
        )
        if entry.folded and entry.unit in ("", "-", "*"):
            raise ValueError(f"{path}:{number}: folded definitions need a source unit")
        if symbol in entries or (entry.size == 0) != (unit == "-") or entry.size < 0:
            raise ValueError(
                f"{path}:{number}: invalid or duplicate entry for {symbol}"
            )
        entries[symbol] = entry
    # Identical COMDAT folding can leave two differently named contributions
    # at exactly the same address. Check each body against the image, including
    # its relocations. Only a single, explicitly identified owner counts.
    owners = {(p.address, p.size) for p in entries.values() if p.size and not p.folded}
    previous = None
    for entry in sorted(entries.values(), key=lambda e: e.address):
        if entry.folded:
            if (entry.address, entry.size) not in owners:
                raise ValueError(
                    f"{entry.symbol}: no matching owner for folded contribution"
                )
            continue
        if not entry.size:
            continue
        if previous and previous.address + previous.size > entry.address:
            raise ValueError(f"{entry.symbol} overlaps {previous.symbol}")
        previous = entry
    return entries


def compile_unit(unit: str) -> list[Contribution]:
    if unit == "model/shaders.cpp":
        build_shaders()
    obj = BUILD / (unit + ".obj")
    obj.parent.mkdir(parents=True, exist_ok=True)
    flags = FLAGS.copy()
    if unit == "stage/leaderboard.cpp":
        # Both win percentages use x87 fild/fidiv/fmul followed by __ftol2.
        flags.remove("/arch:SSE")
    command = ["cl71", *flags, *UNIT_FLAGS.get(unit, ()), f"/Fo{obj}", f"src/{unit}"]
    proc = subprocess.run(command, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    log = proc.stdout.decode("utf8", "replace").strip()
    if proc.returncode or log != Path(unit).name:
        print(log, file=sys.stderr)
    proc.check_returncode()
    return read_object(obj, unit)


def disassembly(data: bytes, base: int) -> list[str]:
    from capstone import Cs, CS_ARCH_X86, CS_MODE_32

    engine = Cs(CS_ARCH_X86, CS_MODE_32)
    engine.skipdata = True
    return [
        f"{mnemonic:8} {op}\n" for _, _, mnemonic, op in engine.disasm_lite(data, base)
    ]


def compare(entry: Placement, original: bytes, actual: bytes, detail: bool) -> bool:
    if actual == original:
        return True
    offset = next(
        (i for i, (a, b) in enumerate(zip(original, actual)) if a != b),
        min(len(original), len(actual)),
    )
    print(
        f"{entry.symbol}: first difference at {entry.address + offset:#x} (+{offset:#x}), "
        f"expected {len(original):#x} bytes, built {len(actual):#x}"
    )
    if detail:
        from difflib import unified_diff

        print(
            "".join(
                unified_diff(
                    disassembly(original, entry.address),
                    disassembly(actual, entry.address),
                    "retail",
                    "compiled",
                    n=2,
                )
            ),
            end="",
        )
    return False


def place(unit: str, part: Contribution, entries: dict[str, Placement]) -> Placement:
    names = [s.name for s in part.symbols if s.value == 0]
    # MSVC emits an anonymous contribution for each global initializer table.
    names.append(f"{unit}:{part.name}")
    found = [
        entries[s] for s in names if s in entries and entries[s].unit in (unit, "*")
    ]
    if len(found) != 1:
        raise ValueError(
            f"{unit}: unmapped or ambiguous {part.name} size {part.size:#x} ({', '.join(names)})"
        )
    return found[0]


def handler_sections(entry, parts, entries, sections, addresses, image=None):
    """A shared exception handler points at the first of two identical maps."""
    owner = next(
        e
        for e in entries.values()
        if not e.folded and e.size and e.address == entry.address
    )
    owner_map = entries[owner.symbol.replace("__unwind$", "__unwindmap$", 1)]
    name = entry.symbol.replace("__unwind$", "__unwindmap$", 1)
    if entries[name].address == owner_map.address:
        return sections

    # The two maps can both survive code folding. Check the second one
    # relocated to the first address before sharing the handler. The main
    # link still emits and compares each map at its own address.
    table = next(p for p in parts if any(s.name == name for s in p.symbols))
    linked = table.link(owner_map.address, addresses, sections)
    if image is None:
        # In the disc-free build both maps are emitted in the same unit.
        first = next(
            p for p in parts if any(s.name == owner_map.symbol for s in p.symbols)
        )
        expected = first.link(owner_map.address, addresses, sections)
    else:
        expected = image.read(owner_map.address, owner_map.size)
    if linked != expected:
        raise ValueError(f"{name}: different exception maps for a shared handler")
    return {**sections, table.index: owner_map.address}


def source_units():
    return sorted(
        p.relative_to("src").as_posix()
        for p in Path("src").rglob("*")
        if p.suffix in (".cpp", ".c")
    )


def check(selected: str | None = None) -> None:
    if not ORIGINAL.exists():
        raise ValueError(
            "Missing discs/xbox/default.xbe. Import your copy with tools/extract.py "
            "or run ./Build check-sources without game files."
        )
    image = Image(ORIGINAL.read_bytes())
    entries = read_map(ROOT / "config/symbols.txt")
    spans, states = audit(image, entries.values())
    if selected:
        rebuilt = bytearray(image.data)
    else:
        if inventory() != spans:
            raise ValueError(
                "config/functions.txt differs from the Xbox function survey"
            )
        layout = account(image, entries, spans, states)
        rebuilt = template(image, layout)
        counts = totals(layout)
        refs = References(layout)
        verify_library(image, spans, FLAGS, BUILD)
    addresses = {s: p.address for s, p in entries.items()}
    units = source_units()
    if selected:
        selected = selected.removeprefix("src/")
        if selected not in units:
            raise ValueError(f"No source unit {selected}")
        units = [selected]
    seen = set()
    if not selected:
        asset_size = place_warning(image, entries, rebuilt)
        seen.add(WARNING_SYMBOL)
    functions = code = data = bss = unwind = 0
    errors = 0
    with ThreadPoolExecutor(max_workers=8) as workers:
        for unit, parts in zip(units, workers.map(compile_unit, units)):
            sections = {p.index: place(unit, p, entries).address for p in parts}
            for part in parts:
                try:
                    entry = place(unit, part, entries)
                    va = entry.address
                    duplicate = entry.symbol in seen
                    if duplicate and entry.unit != "*":
                        raise ValueError(f"Duplicate contribution {entry.symbol}")
                    seen.add(entry.symbol)
                    section = image.section(va, entry.size)
                    if part.name == ".bss":
                        if (
                            entry.folded
                            or part.size != entry.size
                            or va < section.address + section.raw_size
                            or section.name != ".data"
                        ):
                            raise ValueError(
                                f"{entry.symbol}: invalid BSS placement or size"
                            )
                        bss += entry.size
                        continue
                    is_code = part.name.startswith(".text")
                    if is_code != (section.name == ".text"):
                        raise ValueError(
                            f"{entry.symbol}: wrong section {section.name}"
                        )
                    targets = sections
                    if part.name == ".text$x" and entry.folded:
                        targets = handler_sections(
                            entry, parts, entries, sections, addresses, image
                        )
                    linked = part.link(va, addresses, targets)
                    if not compare(
                        entry, image.read(va, entry.size), linked, bool(selected)
                    ):
                        errors += 1
                        continue
                    if not selected:
                        refs.check(part, linked)
                    if duplicate or entry.folded:
                        continue
                    start = image.offset(va, entry.size)
                    rebuilt[start : start + entry.size] = linked
                    if part.name in (".text$x", ".xdata$x"):
                        unwind += len(linked)
                    elif is_code:
                        functions += 1
                        code += len(linked)
                    else:
                        data += len(linked)
                except ValueError as error:
                    errors += 1
                    print(error, file=sys.stderr)
    for p in entries.values():
        if p.size and p.symbol not in seen and (not selected or selected == p.unit):
            print(
                f"Missing compiled contribution {p.symbol} from {p.unit}",
                file=sys.stderr,
            )
            errors += 1
    if errors or not seen or (not selected and not functions):
        raise ValueError(
            f"Verification failed ({errors} errors, {functions} functions matched)"
        )
    if not selected:
        refs.finish()
        if (code, data, bss, unwind, asset_size) != (
            counts["reviewed"] + counts["generated"],
            counts["data"],
            counts["BSS"],
            counts["unwind"],
            counts["asset"],
        ):
            raise ValueError("compiled sizes differ from the coverage report")
    verify(rebuilt)
    if not selected:
        (BUILD / "default.xbe").write_bytes(rebuilt)
    print(
        f"{functions} functions, {code} code/table bytes, {data} data bytes, {bss} BSS bytes verified"
    )
    if unwind:
        print(
            f"{unwind} compiler-generated exception code and table bytes verified separately"
        )
    if not selected:
        print(
            f"{asset_size} embedded DDS bytes verified separately using original image blocks"
        )
        print(f"{counts['padding']} alignment and zero-fill bytes rebuilt")
        print(
            f"{counts['reserved']} anonymous BSS bytes and {counts['BSS gap']} small gap bytes excluded"
        )
        print(f"{refs.count} absolute relocations checked against gaps")
        print("default.xbe matches exactly with platform and container spans preserved")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("unit", nargs="?")
    args = parser.parse_args()
    try:
        check(args.unit)
    except (ValueError, OSError, subprocess.CalledProcessError) as error:
        sys.exit(str(error))


if __name__ == "__main__":
    main()
