"""Check event manager requests against the retail K2V and TCD directories."""

from struct import pack, unpack_from
import subprocess

from extract import SECTOR, read_at


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def words(data, offset, count):
    return unpack_from(f"<{count}I", data, offset)


def check_scene(disc, name, requested, stream):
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
    header = data[:SECTOR]
    count = words(header, 20, 1)[0]
    require(header[:4] == b"EVDv" and 0 < count <= (len(header) - 32) // 8, name)
    records = words(header, 32, 2 * count)
    previous = 8 * count - 1
    for offset, frames in zip(records[::2], records[1::2]):
        require(previous < offset < size - 32 and not offset % 16 and frames, name)
        previous = offset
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
    scenes, captions = {}, set()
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
    with subprocess.Popen(
        [".build/test-mission", "cuts"], stdin=subprocess.PIPE
    ) as driver:
        cuts = sum(
            check_scene(disc, name, size, driver.stdin) for name, size in scenes.items()
        )
        driver.stdin.close()
        require(driver.wait() == 0, "Scene playback")

    require(sum(size == 0 for size in scenes.values()) == 2, "Empty scene requests")
    blocks = groups = lines = 0
    banks = {}
    for name, offset, size in captions:
        if name not in banks:
            banks[name] = disc.read(name)
        data = banks[name]
        require(size and not (offset % SECTOR or size % SECTOR), name)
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
    print(
        f"{len(scenes)} K2V headers ({cuts:,} cuts, {cuts * 16:,} tracks, 2 zero-size requests) and {blocks} TCD blocks "
        f"({groups} groups, {lines:,} strings) verified. Skipped {len(absent)} empty scene requests "
        f"and {len(captions) - blocks} distinct out-of-file Japanese caption ranges."
    )
