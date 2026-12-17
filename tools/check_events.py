"""Check event manager requests against the retail K2V and TCD directories."""

from pathlib import Path
from struct import pack, unpack_from
import subprocess

from build import read_map
from extract import SECTOR, read_at


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def words(data, offset, count):
    return unpack_from(f"<{count}I", data, offset)


# These two alternate Ayame scenes use delays instead of absolute stops.
# Neither name is selected by the Xbox mission tables.
RELATIVE = {"CSBIN/C00/PL01/D1/C0AS3D2.K2V", "CSJBIN/C00/PL01/D2/C0AS4D2.K2V"}


def next_frame(op, value, frame, frames, name):
    if name in RELATIVE:
        require(op == 0x99, name)
        # After the first block each new command consumes one frame.
        value += frame + (frame != 0)
    else:
        require(op == 0x98, name)
    require(frame < value <= frames, name)
    return value


def scene_commands(track, frames, name):
    """Check the manager stream independently before running the C++ reader."""
    fixed = {0x07: 7, 0x48: 3, 0x55: 3, 0x58: 3, 0x5A: 1, 0x6C: 2, 0x6D: 2, 0x74: 1}
    pos = frame = 0
    while frame < frames:
        require(pos < len(track), name)
        word = track[pos]
        op, size = word >> 24, word & 0xFFFFFF
        pos += 1
        if op in (0x98, 0x99):
            frame = next_frame(op, size, frame, frames, name)
        elif op == 0:
            require(pos + 2 <= len(track) and track[pos] == 0x764D4143, name)
            require(size == 8 + 24 * track[pos + 1], name)
            pos += size // 4
        elif op == 5:
            pos += 1 + size // 4
        elif op == 0x65:
            pos += 8 * size
        elif op == 0x66:
            require(size >= 16 and not size % 4, name)
            start = pos - 1
            require(start + size // 4 <= len(track), name)
            lines = track[pos] >> 16
            require(0 < lines <= 24 and 16 + 4 * lines <= size, name)
            offsets = track[pos + 3 : pos + 3 + lines]
            require(all(16 + 4 * lines <= offset < size for offset in offsets), name)
            pos += size // 4 - 1
        else:
            require(op not in (0x45, 0xFF), name)
            if op in (0x46, 0x47):
                require(word & 0xFFFF < 4, name)
            if op == 0x64:
                require(size >> 16 < 24, name)
            pos += fixed.get(op, 0)
    require(pos == len(track) or track[pos] == 0xFFFFFFFF, name)


def actor_commands(data, frames, stage, prop_count, name):
    """Skip motion and speech payloads, checking resource and array bounds."""
    fixed = {0x16: 12, 0x40: 16, 0x45: 16, 0x54: 8, 0x75: 28, 0x78: 12}
    pos = frame = 0
    while frame < frames:
        require(pos + 4 <= len(data), name)
        word = words(data, pos, 1)[0]
        op, arg = word >> 24, word & 0xFFFFFF
        pos += 4
        if op in (0x98, 0x99):
            if op == 0x99 and name in RELATIVE and pos == 4 and arg == frames + 1:
                # An empty actor slot holds a single delay and FF padding.
                break
            frame = next_frame(op, arg, frame, frames, name)
        elif op in (0x10, 0x11):
            require(arg and not arg % 4, name)
            pos += 12 + arg
        elif op == 0x79:
            # The final speech word has a high byte of 0 or FF. The actor
            # interpreter ignores it on the way to the next frame marker.
            require(arg >= 8 and not arg % 4, name)
            pos += arg - 4
            require(pos < len(data) and data[pos + 3] in (0, 255), name)
            pos += 4
        else:
            require(op != 0x5C, name)
            if prop_count is not None and op in (0x17, 0x45):
                require((arg & 0xFFFF) < prop_count, name)
            if op == 0x45:
                require(arg >> 16 < 4, name)
            if op in (0x46, 0x47):
                require((arg & 0xFFFF) < 4, name)
            if stage is not None and op in (0x15, 0x16, 0x78):
                require(stage < 28, name)
            if op == 0x40:
                require(abs(unpack_from("<f", data, pos + 12)[0]) < 10000, name)
            pos += fixed.get(op, 0)
    require(pos <= len(data) and data[pos:] == b"\xff" * (len(data) - pos), name)


def cut_tracks(data, name):
    size = len(data)
    header = data[:SECTOR]
    count = words(header, 20, 1)[0]
    require(header[:4] == b"EVDv" and 0 < count <= (len(header) - 32) // 8, name)
    records = words(header, 32, 2 * count)
    previous = 8 * count - 1
    for offset, frames in zip(records[::2], records[1::2]):
        require(previous < offset < size - 32 and not offset % 16 and frames, name)
        previous = offset
    for cut, (offset, frames) in enumerate(zip(records[::2], records[1::2])):
        start = 32 + offset
        end = 32 + records[2 * cut + 2] if cut + 1 < count else size
        offsets = words(data, start, 16) + (end - start,)
        first, second = offsets[:2]
        require(first == 64 and first < second <= end - start and not second % 4, name)
        length = (second - first) // 4
        scene_commands(words(data, start + first, length), frames, name)
        tracks = []
        for lo, hi in zip(offsets[1:], offsets[2:]):
            require(lo < hi <= end - start and not hi % 4, name)
            tracks.append(memoryview(data)[start + lo : start + hi])
        yield count, cut, frames, data[start + first : start + second], tracks


def check_extra_scenes(disc, requested):
    # No runtime stage or prop selection is assumed for unused files.
    # Validate each directory, command payload and frame sequence directly.
    files = cuts = relative = 0
    for path, sector, size in disc.files():
        if not path.startswith(b"media/k2/cs") or not path.endswith(b".k2v"):
            continue
        name = path.removeprefix(b"media/k2/").decode("ascii").upper()
        if name in requested:
            continue
        require(32 <= size <= 32 * 1024 * 1024, name)
        files += 1
        for _, _, frames, _, tracks in cut_tracks(
            read_at(disc.stream, sector, size), name
        ):
            for track in tracks:
                actor_commands(track, frames, None, None, name)
            cuts += 1
            relative += name in RELATIVE
    require((files, cuts, relative) == (223, 2280, 18), "Alternate scene coverage")
    print(
        f"{files} additional scene files, {cuts:,} cuts including {relative} using relative delays"
    )


def check_scene(disc, name, requested, stream, commands, actors, props, stage, player):
    sector, size = disc.locate("media/k2/" + name)
    require(size >= 32, name)
    if not requested:
        require(
            name in ("CSBIN/C02/PL00/D1/C2RS4D2.K2V", "CSBIN/C05/PL00/D1/C5RS4D2.K2V"),
            name,
        )
        require(size == 55232, name)
    else:
        require(size <= requested < size + SECTOR and requested % SECTOR == 0, name)
    require(size <= 32 * 1024 * 1024, name)
    data = read_at(disc.stream, sector, size)
    table = words(disc.image.read(0x4784E0 + 12 * stage + 4 * player, 4), 0, 1)[0]
    prop_count = props[table] if table else 0
    for count, cut, frames, manager, tracks in cut_tracks(data, name):
        commands.write(
            pack("<6I", stage, player, cut, count - 1, frames, len(manager) // 4)
        )
        commands.write(manager)
        for group, track in enumerate(tracks, 1):
            actor_commands(track, frames, stage, prop_count, name)
            actors.write(
                pack("<6I", stage, player, cut, group, frames, len(track) // 4)
            )
            actors.write(track)
    stream.write(pack("<I", size))
    stream.write(data)
    return count


def check_captions(data, name):
    count = words(data, 4, 1)[0]
    require(data[:4] == b"TCDt" and 1 <= count <= 5, name)
    total = 0
    for offset in words(data, 16, count):
        require(16 + 4 * count <= offset < len(data) and offset % 16 == 0, name)
        lines = words(data, offset, 1)[0]
        require(4 + 4 * lines <= len(data) - offset, name)
        for text in words(data, offset + 4, lines):
            require(4 + lines * 4 <= text < len(data) - offset, name)
            require(data.find(b"\0", offset + text) >= 0, name)
        total += lines
    return count, total


def check_events(disc):
    subprocess.run(["bash", "tools/tests/mission.sh"], check=True)
    output = subprocess.check_output([".build/test-mission", "disc"], text=True)
    subprocess.run(["bash", "tools/tests/event_commands.sh"], check=True)
    subprocess.run(["bash", "tools/tests/event_track.sh"], check=True)
    props = {
        entry.address: entry.size // 12
        for entry in read_map(Path("config/symbols.txt")).values()
        if entry.unit == "stage/event_prop_types.cpp"
    }
    scenes, captions = {}, set()
    layouts = {}
    absent = set()
    for request in output.splitlines():
        *args, path = request.split()
        stage, player, index, route, voice, text, offset, size = map(int, args)
        require(path.startswith("\\CSBIN\\") and path.endswith(";1"), path)
        name = path[1:-2].replace("\\", "/")
        if name.endswith(".K2V"):
            voice = 1 if voice in (3, 4) else voice
            folder = 1 if stage <= 4 else 2
            prefix = f"CSBIN/C{voice:02d}/PL{player:02d}/D{folder}/C{voice}"
            require(not offset and name.startswith(prefix), name)
            if not size and stage in (4, 29, 30):
                require(voice in (2, 5), name)
                absent.add(name)
                continue
            require(scenes.setdefault(name, size) == size, name)
            layouts.setdefault(name, (stage, player))
        else:
            require(index == 0 and name == f"CSBIN/T{text}P{player}TD.TCD", name)
            if stage in (8, 9):
                row = 8 + 2 * (stage - 8) + (1 - route)
            else:
                row = {17: 12, 26: 13, 16: 14, 28: 14, 29: 15, 30: 16}.get(stage, stage)
            table = words(disc.image.read(0x4755F8 + 4 * text, 4), 0, 1)[0]
            block = disc.image.read(table + 24 * row + 8 * player, 8)
            require((offset, size) == words(block, 0, 2), name)
            captions.add((name, offset, size))

    require(len(scenes) == 356 and len(absent) == 28, "Scene coverage")
    for name in absent:
        path = "media/k2/" + name
        try:
            disc.locate(path)
        except ValueError as exc:
            require(str(exc) == f"Missing {path}", name)
        else:
            raise ValueError(f"Unexpected zero-size scene on disc {name}")
    with (
        subprocess.Popen(
            [".build/test-mission", "cuts"], stdin=subprocess.PIPE
        ) as driver,
        subprocess.Popen(
            [".build/test-event_commands", "disc"], stdin=subprocess.PIPE
        ) as commands,
        subprocess.Popen(
            [".build/test-event_track", "disc"], stdin=subprocess.PIPE
        ) as actors,
    ):
        cuts = sum(
            check_scene(
                disc,
                name,
                size,
                driver.stdin,
                commands.stdin,
                actors.stdin,
                props,
                *layouts[name],
            )
            for name, size in scenes.items()
        )
        actors.stdin.close()
        require(actors.wait() == 0, "Actor commands")
        commands.stdin.close()
        require(commands.wait() == 0, "Scene commands")
        driver.stdin.close()
        require(driver.wait() == 0, "Scene playback")

    require(sum(size == 0 for size in scenes.values()) == 2, "Empty scene requests")
    check_extra_scenes(disc, scenes)
    blocks = groups = lines = 0
    alternate = alternate_groups = alternate_lines = 0
    banks = {}
    for name, offset, size in captions:
        if name not in banks:
            banks[name] = disc.read(name)
        data = banks[name]
        require(size and not (offset % SECTOR or size % SECTOR), name)
        if name.startswith("CSBIN/T0P"):
            # The parallel Japanese directory covers the complete index.
            # The real requests above must still point into CSBIN.
            other = name.replace("CSBIN/", "CSJBIN/")
            if other not in banks:
                banks[other] = disc.read(other)
            require(offset + size <= len(banks[other]), other)
            n, m = check_captions(banks[other][offset : offset + size], other)
            alternate += 1
            alternate_groups += n
            alternate_lines += m
        if offset + size > len(data):
            require(name.startswith("CSBIN/T0P") and len(data) <= SECTOR, name)
            continue
        count, strings = check_captions(data[offset : offset + size], name)
        blocks += 1
        groups += count
        lines += strings
    require(
        (len(captions), blocks, groups, lines, cuts) == (248, 219, 559, 7317, 3768),
        "Event coverage",
    )
    require(
        (alternate, alternate_groups, alternate_lines) == (30, 82, 1090),
        "Japanese caption index",
    )
    print(f"{alternate} alternate Japanese caption blocks, {alternate_lines:,} strings")
    print(f"{cuts * 15:,} actor tracks replayed through 61,840 scheduled stops")
    print(f"{cuts:,} scene command tracks replayed through 14,848 scheduled stops")
    print(
        f"{len(scenes)} K2V headers ({cuts:,} cuts, {cuts * 16:,} tracks, 2 zero-size requests) and {blocks} TCD blocks "
        f"({groups} groups, {lines:,} strings) verified. Skipped {len(absent)} empty scene requests "
        f"and {len(captions) - blocks} distinct out-of-file Japanese caption ranges."
    )
