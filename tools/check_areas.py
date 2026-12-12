"""Validate the stage geometry requests and the draw bindings inside SMP files."""

from collections import Counter
from io import BytesIO
from struct import pack, unpack_from
import subprocess

from extract import SECTOR


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def check_areas(disc, geometry):
    image = disc.image
    requests = BytesIO()
    groups = {name.lower() for name in geometry}
    blocks = {}
    files = set()
    counts = Counter()

    def words(address, n=1):
        return unpack_from(f"<{n}I", image.read(address, 4 * n))

    def string(address):
        return image.read(address, 64).split(b"\0")[0].decode("ascii")

    def emit(stage, table, entry):
        slot, offset, size, mesh = words(table + entry * 16, 4)
        require(slot < 8 and size > 0, "Empty geometry request")
        paths = words(0x4B5590 + stage * 4)[0]
        name = string(words(paths + 4 * mesh)[0]).lower()
        require(name.startswith("stg_model\\") and name.endswith(".bgm"), name)
        first = name[10:-4] + "_00.bgm"
        require(first in groups, first)
        files.add(first)
        if stage >= 29:
            counts["bonus"] += 1
            return
        smp = string(words(0x4C0860 + 4 * stage)[0])
        path = "media/k2/" + smp[1:-2].replace("\\", "/")
        sector, length = disc.locate(path)
        require(256 <= size <= length - offset, f"{path} range {offset} + {size}")
        disc.stream.seek(sector * SECTOR + offset)
        header = disc.stream.read(256)
        n, reserved = unpack_from("<Ii", header)
        require(0 < n < 32 and reserved == -1, f"{path} bindings")
        used = set()
        for i in range(n):
            start, target, model, mode = unpack_from("<IBBH", header, 8 * (i + 1))
            require(8 * (n + 1) <= start < size, f"{path} data start")
            require(
                target < 8 and target not in used and mode <= 3, f"{path} draw slot"
            )
            if not i:
                # The second stage 7 replacement draws through slots 3 and 6
                # while loading into slot 0.
                primary = 3 if (stage, slot, mesh) == (7, 0, 0) else slot
                require((target, model) == (primary, mesh), f"{path} base slot")
            used.add(target)
        blocks[path, offset] = n
        requests.write(pack("<4I", stage, offset, slot, mesh))
        requests.write(header)

    layouts = words(0x4C0B18, 31)
    for stage, base in enumerate(layouts):
        if stage in (16, 19, 27):
            require(not words(0x4B5590 + stage * 4)[0], "Unexpected mesh table")
            continue
        for layout in range(3):
            count, first, table, slots = words(base + 16 * layout, 4)
            require(1 <= count <= 8, "Stage slot count")
            for i in range(count):
                flags = words(slots + 12 * i + 8)[0]
                if not flags & 16:
                    emit(stage, table, first + i)
                    counts["initial"] += 1
    for stage in range(10):
        first, last = image.read(0x4C0C90 + stage * 2, 2)
        table = words(layouts[stage] + 8)[0]
        if stage == 9:
            # The six records end at the layout table. The map-zero
            # request path subtracts one before testing the upper bound.
            require(last == 6 and layouts[9] == table + 16 * last, "Stage 9 range")
            index = words(0x4C0960 + 4 * stage)[0]
            offset, size = words(index, 2)
            sector, _ = disc.locate("media/k2/STG/STG09.SMP")
            disc.stream.seek(sector * SECTOR + offset)
            data = disc.stream.read(size)
            require(7 not in data[48:], "Stage 9 request beyond descriptor table")
            last -= 1
        for entry in range(first, last + 1):
            if words(table + 16 * entry + 8)[0]:
                emit(stage, table, entry)
                counts["dynamic"] += 1
    for stage, changes, length in (
        (0, 0x4B5A60, 4),
        (0, 0x4B62E0, 1),
        (1, 0x4B6308, 1),
        (2, 0x4B76F8, 3),
        (3, 0x4B8508, 3),
        (5, 0x4BB890, 1),
        (6, 0x4BCB68, 4),
        (7, 0x4BD6E8, 2),
        (8, 0x4BE990, 1),
        (9, 0x4BEF58, 1),
        (17, 0x4BF320, 1),
        (29, 0x4BFBB0, 2),
    ):
        for j in range(length):
            count, table = words(changes + j * 8, 2)
            for entry in range(count):
                emit(stage, table, entry)
                counts["replacement"] += 1
    subprocess.run(["bash", "tools/tests/areas.sh"], check=True)
    subprocess.run([".build/test-areas", "disc"], input=requests.getvalue(), check=True)
    print(
        f"{counts['initial']} initial, {counts['dynamic']} dynamic and {counts['replacement']} replacement area requests, "
        f"{len(files)} mesh names and {sum(blocks.values())} draw bindings in {len(blocks)} SMP blocks verified"
    )
