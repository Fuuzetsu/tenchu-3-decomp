"""Check recovered Xbox asset readers against independent disc indexes and decoders."""

import argparse
from collections import Counter
from io import BytesIO
from pathlib import Path
import re
from struct import pack, unpack_from
import subprocess

from build import read_map
from check_areas import check_areas
from check_events import check_events
from check_geometry import check_geometry
from check_maps import check_maps
from check_mesh import MeshReader
from check_legacy import check_meshes
from extract import SECTOR, entries, extract, read_at
from xbe import Image


def require(ok, message):
    if not ok:
        raise ValueError(message)


class Disc:
    def __init__(self, stream):
        self.stream = stream
        self.image = Image(extract(stream))
        self.root = unpack_from("<II", read_at(stream, 32, SECTOR), 20)
        self.directories = {}

    def directory(self, location):
        if location not in self.directories:
            require(0 < location[1] <= 0x40000, "Invalid directory size")
            items = {}
            for name, pos, size, folder in entries(read_at(self.stream, *location)):
                require(name not in items, "Duplicate directory entry")
                items[name] = pos, size, folder
            self.directories[location] = items
        return self.directories[location]

    def files(self):
        pending = [(b"", self.root)]
        seen = set()
        while pending:
            prefix, location = pending.pop()
            require(location not in seen, "Repeated disc directory")
            seen.add(location)
            for name, (pos, size, folder) in self.directory(location).items():
                path = prefix + name
                if folder:
                    pending.append((path + b"/", (pos, size)))
                else:
                    yield path, pos, size

    def locate(self, path):
        location = self.root
        parts = path.lower().encode("ascii").split(b"/")
        for i, part in enumerate(parts):
            directory = self.directory(location)
            require(part in directory, f"Missing {path}")
            sector, size, folder = directory[part]
            require(folder == (i + 1 < len(parts)), f"Invalid path {path}")
            location = sector, size
        return location

    def read(self, path):
        location = self.locate("media/k2/" + path)
        require(location[1] <= 64 * 1024 * 1024, f"Oversized file {path}")
        return read_at(self.stream, *location)


def executable(name, prefix):
    return name.lower().endswith((b".xbe", b".elf", b".exe", b".dll")) or prefix in (
        b"XBEH",
        b"\x7fELF",
    )


def check_scope(disc):
    found = []
    files = list(disc.files())
    for name, sector, size in files:
        if executable(name, read_at(disc.stream, sector, min(4, size))):
            found.append(name)
    require(len(files) == 738, f"Unexpected disc file count {len(files)}")
    require(found == [b"default.xbe"], f"Unexpected executables {found}")
    print(f"{len(files)} disc files checked for executables, only default.xbe found")


def shot_harness():
    harness = Path(".build/test-shots")
    harness.parent.mkdir(exist_ok=True)
    subprocess.run(
        [
            "g++",
            "-O2",
            "-std=c++17",
            "-fno-strict-aliasing",
            "-fno-builtin",
            "-ffunction-sections",
            "-Wl,--gc-sections",
            "-Iinclude",
            "-D__stdcall=",
            "-D__declspec(x)=",
            "tools/tests/shots.cpp",
            "src/stage/actors.cpp",
            *(
                f"src/camera/{unit}.cpp"
                for unit in ("anchors", "data", "shots", "motion")
            ),
            *(
                f"src/math/{unit}.cpp"
                for unit in ("angles", "copy", "distance", "truncate", "vector")
            ),
            "-o",
            harness,
        ],
        check=True,
    )
    return harness


def check_shots(data, name, harness):
    _, s, p, n, q, r, _ = unpack_from("<BBhhhhh", data)
    require(min(s, p, n, q, r) >= 0, name)
    phases = 12 + s * 4
    shots = phases + p * 8
    paths = shots + n * 28
    orbits = paths + q * 24
    require(orbits + r * 16 == len(data), name)
    for i in range(n):
        _, motion, anchor, _ = unpack_from("<4B", data, shots + i * 28)
        index = unpack_from("<h", data, shots + i * 28 + 24)[0]
        require(anchor <= 4 and motion <= 2, name)
        if motion == 1:
            require(0 <= index < q, name)
        if motion == 2:
            require(0 <= index < r, name)
    choices = 0
    for i in range(s):
        count, _, start = unpack_from("<BBh", data, 12 + i * 4)
        require(0 <= start <= p - count, name)
        for j in range(start, start + count):
            end, length, _, _, first = unpack_from("<hBBhh", data, phases + j * 8)
            require(end >= 0 and 0 <= first < first + length <= min(n, 255), name)
            weights = [data[shots + k * 28] for k in range(first, first + length)]
            require(0 < sum(weights) < 32768, name)
            choices += sum(w > 0 for w in weights)
    played = subprocess.check_output([harness, name], input=data)
    require(int(played) == choices, name)
    return choices


def camera_data(disc):
    harness = shot_harness()
    choices = 0
    archive = disc.read("BIN/CAM.BIN")
    header = disc.read("CAMERA/CAM.H").decode("ascii")
    events = unpack_from("<30i", disc.image.read(0x4DB248, 120))
    shots = unpack_from("<4i", disc.image.read(0x4DB2C4, 16))
    index = re.findall(r"FPOSI_CAM_(\w+)_(HCM|CAM) (\d+)", header)
    require(len(index) == 15, "Unexpected camera index")
    for name, ext, offset in index:
        data = disc.read(f"CAMERA/{name}.{ext}")
        pos = int(offset)
        require(archive[pos : pos + len(data)] == data, name)
        if ext == "HCM":
            require(pos == shots[3 if name == "CAMALL" else int(name[-2:])], name)
            choices += check_shots(data, name, harness)
        else:
            # The stage 17 offset in the XBE is one byte early.
            require(pos == events[int(name[-2:])] + (name == "EVSTG17"), name)
            c, n = unpack_from("<hh", data)
            require(((4 * c + 19) & ~15) + n * 80 == len(data), name)
            for i in range(c):
                _, count, start, _ = unpack_from("<BBBB", data, 4 + i * 4)
                require(start + count <= n, name)
    require(choices == 639, "Unexpected number of weighted shot references")
    print(f"{choices} shot references selected and played at both 50 and 60 Hz")
    print(f"{len(index)} camera files match CAM.BIN and the expected sequence layouts")


def reference(data, size):
    """Use distances into prior output instead of the game's wrapping window."""
    require(len(data) >= 8, "Missing stream header")
    literals, pairs = unpack_from("<II", data)
    require(
        8 <= literals <= pairs <= len(data) and pairs % 2 == 0, "Bad stream offsets"
    )
    limit = pairs
    out = bytearray()
    for pos in range(8, literals - 3, 4):
        word = unpack_from("<I", data, pos)[0]
        for shift in range(31, -1, -1):
            if word & (1 << shift):
                require(literals < limit, "Missing literal")
                out.append(data[literals])
                literals += 1
            else:
                require(pairs + 2 <= len(data), "Missing pair")
                pair = unpack_from("<H", data, pairs)[0]
                pairs += 2
                start = pair >> 4
                if not start:
                    require(len(out) == size, "Wrong expanded length")
                    return out
                distance = (len(out) - start) % 4096 + 1
                require(distance <= len(out), "Uninitialized dictionary read")
                for _ in range((pair & 15) + 2):
                    out.append(out[-distance])
            require(len(out) <= size, "Output exceeds declared length")
    raise ValueError("Missing terminator")


def result_archives(disc, harness):
    """Check every localized results group, including the release 6 alternate art."""
    monzen = Path(".build/disc-monzen")
    subprocess.run(
        [
            "g++",
            "-O2",
            "-std=c++17",
            "-fno-builtin",
            "-fno-strict-aliasing",
            "-Iinclude",
            "-D__stdcall=",
            "-D__declspec(x)=",
            "tools/tests/monzen.cpp",
            "src/results/monzen.cpp",
            "src/math/copy.cpp",
            "-o",
            monzen,
        ],
        check=True,
    )
    tracks = 0
    seen = {}
    total = count = 0
    for language in range(3):
        path = unpack_from("<I", disc.image.read(0x4DB468 + 4 * language, 4))[0]
        name = disc.image.read(path, 20).split(b"\0")[0].decode("ascii")
        require(name.endswith(";1"), name)
        archive = disc.read(name[1:-2].replace("\\", "/"))
        cursor = 0
        for character in range(3):
            slot = language * 3 + character
            for group in range(13):
                start, length = unpack_from(
                    "<II", disc.image.read(0x4DB480 + (slot * 13 + group) * 8, 8)
                )
                if group < 11:
                    table, n = 0x4DBC10 + (slot * 11 + group) * 304, 19
                elif group == 11:
                    table, n = 0x4EA730 + slot * 224, 12
                else:
                    table, n = 0x4EB990 + slot * 192, 9 if character == 2 else 12
                if start == 0xFFFFFFFF:
                    require(length == start and group < 11, name)
                    require(
                        disc.image.read(table, n * 16)
                        == pack("<4I", start, start, start, 0) * n,
                        "Missing stage",
                    )
                    continue
                require(start == cursor and length % SECTOR == 0, name)
                cursor += length
                spans = [disc.image.read(table + i * 16, 16) for i in range(n)]
                if group == 11 and language == 1:
                    # The last row reuses ten English pages. Its other two
                    # entries start immediately after the regular twelve.
                    extra = 0x4EA730 + (6 * 3 + character) * 224
                    alternate = [disc.image.read(extra + i * 16, 16) for i in range(n)]
                    require(
                        [i for i in range(n) if alternate[i] != spans[i]] == [7, 8],
                        name,
                    )
                    spans.extend(alternate[7:9])
                end = 0
                for member, row in enumerate(spans):
                    off, packed, size, _ = unpack_from("<4I", row)
                    require(off == end and 0 < packed <= length - off, name)
                    end += packed
                    data = archive[start + off : start + end]
                    require(len(data) == packed, name)
                    if data not in seen:
                        expected = reference(data, size)
                        actual = subprocess.check_output(
                            [harness, str(packed), str(size)], input=data
                        )
                        require(
                            actual == expected,
                            f"{name} group {group} at {off} mismatch",
                        )
                        seen[data] = size
                    require(seen[data] == size, name)
                    if group == 12 and character < 2 and member == 7:
                        camera = reference(data, size)
                        frames = unpack_from("<I", camera)[0]
                        require(
                            frames == 240 and size == 16 + frames * 32, "Monzen track"
                        )
                        for last, addr in [(frames, 0x40A49C), (frames * 2, 0x40A490)]:
                            xyz = b"".join(
                                disc.image.read(addr - i * 4, 4) for i in range(3)
                            )
                            require(
                                camera[last * 16 : last * 16 + 16]
                                == xyz + pack("<f", 1.0),
                                "Monzen skip pose",
                            )
                        subprocess.run([monzen, "disc"], input=camera, check=True)
                        tracks += 1
                    total += size
                    count += 1
                require(0 <= length - end < SECTOR, name)
        require(cursor == len(archive), name)
    require(tracks == 6, "Monzen camera track coverage")
    print("Six 240-frame Monzen tracks matched in full and skipped playback")
    require((count, len(seen)) == (1752, 165), "Results archive coverage")
    print(
        f"{count} results entries ({len(seen)} distinct) verified across three archives, {total} expanded bytes"
    )


def check_archives(disc):
    harness = Path(".build/decode-entry")
    harness.parent.mkdir(exist_ok=True)
    subprocess.run(
        [
            "g++",
            "-O2",
            "-fno-strict-aliasing",
            "-ffunction-sections",
            "-Wl,--gc-sections",
            "-Iinclude",
            "tools/tests/decode_entry.cpp",
            "src/system/archive.cpp",
            "-o",
            harness,
        ],
        check=True,
    )
    game_over(disc, harness)
    character_selection(disc, harness)
    item_selection(disc, harness)
    result_archives(disc, harness)


def item_selection(disc, harness):
    """Check every physical page, including the two alternate English textures."""
    subprocess.run(["bash", "tools/tests/item_selection.sh", "disc"], check=True)
    offsets = set(unpack_from("<60i", disc.image.read(0x4F54D0, 240))) - {-1}
    require(len(offsets) == 34, "Item model offsets")
    pages = 0

    def directory(language):
        start = 0x4F3C40 + 23 * 16 * language
        return [
            unpack_from("<4I", disc.image.read(start + 16 * i, 16)) for i in range(23)
        ]

    for lang in range(3):
        path, length = unpack_from("<II", disc.image.read(0x4F3C10 + 8 * lang, 8))
        name = disc.image.read(path, 24).split(b"\0")[0].decode("ascii")
        require(name.endswith(";1"), name)
        data = disc.read(name[1:-2].replace("\\", "/"))
        require(len(data) <= length < len(data) + SECTOR, name)
        records = directory(lang)
        if lang == 1:
            alternate = directory(6)
            changes = [i for i in range(23) if records[i] != alternate[i]]
            require(changes == [3, 5], name)
            records.extend(alternate[i] for i in changes)
        spans = []
        for i, (start, packed, size, reserved) in enumerate(records):
            if i in (21, 22):
                require(not any(records[i]), name)
                continue
            require(not reserved and start + packed <= len(data), name)
            compressed = data[start : start + packed]
            actual = subprocess.check_output(
                [harness, str(packed), str(size)], input=compressed
            )
            require(actual == reference(compressed, size), name)
            if i == 11:
                require(actual.count(b"KMDv") == len(offsets), name)
                for offset in offsets:
                    require(actual[4 * offset : 4 * offset + 4] == b"KMDv", name)
            elif i == 12:
                require(actual.startswith(b"TEXx"), name)
            elif 13 <= i <= 17:
                require(actual.startswith(b"Activision PS2 MDL V.00\0"), name)
            elif i in (18, 19):
                require(
                    unpack_from("<I", actual)[0] == 90 and size == 16 + 180 * 16, name
                )
                for point in range(180):
                    require(unpack_from("<f", actual, 28 + 16 * point)[0] == 1, name)
            else:
                require(actual.startswith(b"K2Tx"), name)
            spans.append((start, start + packed))
            pages += 1
        spans.sort()
        require(
            spans[0][0] == 0
            and spans[-1][1] == len(data)
            and all(a[1] == b[0] for a, b in zip(spans, spans[1:])),
            name,
        )
        subprocess.run(
            [".build/test-item_selection-disc", str(lang)],
            input=data.ljust(length, b"\0"),
            check=True,
        )
    print(
        f"{pages} item selection pages, 34 model offsets and six 90-frame camera paths verified"
    )


def character_selection(disc, harness):
    """Verify the three shipped SELCHR directories and their legacy motion banks."""
    tags = [b"K2Tx"] * 5 + [b"KMDv", b"TEXx", b"MTLt"]
    motions = entries = 0
    shared = None
    subprocess.run(["bash", "tools/tests/character_menu.sh"], check=True)
    for lang in range(3):
        path, length = unpack_from("<II", disc.image.read(0x4F32A8 + 8 * lang, 8))
        name = disc.image.read(path, 24).split(b"\0")[0].decode("ascii")
        require(name.endswith(";1"), name)
        archive = disc.read(name[1:-2].replace("\\", "/"))
        require(len(archive) <= length < len(archive) + SECTOR, name)
        spans = []
        for i, tag in enumerate(tags):
            off, packed, size, _ = unpack_from(
                "<4I", disc.image.read(0x4F32D8 + (lang * 8 + i) * 16, 16)
            )
            spans.append((off, off + packed))
            data = archive[off : off + packed]
            require(len(data) == packed, name)
            actual = subprocess.check_output(
                [harness, str(packed), str(size)], input=data
            )
            require(actual[:4] == tag and actual == reference(data, size), name)
            entries += 1
            if tag != b"MTLt":
                continue
            count = unpack_from("<I", actual, 4)[0]
            require(count == (16 if lang == 0 else 15), name)
            offsets = unpack_from(f"<{count}I", actual, 8)
            require(offsets[0] == 80, name)
            tracks = []
            for start, end in zip(offsets, offsets[1:] + (len(actual),)):
                marker, last, frames = unpack_from("<4sHH", actual, start)
                require(marker == b"KMTv" and frames == last + 2, name)
                require(end - start == 16 + 240 * ((frames + 1) // 2), name)
                tracks.append(actual[start:end])
                motions += 1
            if lang == 0:
                shared = tracks[:15]
                require(tracks[15] != tracks[10], name)
            else:
                require(tracks == shared, name)
            subprocess.run(
                [".build/test-character_menu", str(lang)], input=actual, check=True
            )
            # The fourth list substitutes a Japanese-only Tesshu confirmation.
            for actor in (0, 1, 3 if lang == 0 else 2):
                table = unpack_from("<I", disc.image.read(0x4F3954 + 4 * actor, 4))[0]
                for j in range(5):
                    index = unpack_from("<I", disc.image.read(table + 8 * j, 4))[0]
                    require(2 <= index < count + 2, name)
        if lang == 0:
            # SELCHRJ has a ninth packed texture beyond its eight directory entries.
            start = max(end for _, end in spans)
            tail = archive[start:]
            require(len(tail) == 0x229B0, name)
            decoded = subprocess.check_output(
                [harness, str(len(tail)), str(0x46480)], input=tail
            )
            require(decoded == reference(tail, 0x46480), name)
            require(
                decoded[:4] == b"K2Tx"
                and unpack_from("<HH", decoded, 16) == (640, 448),
                name,
            )
            spans.append((start, len(archive)))
        spans.sort()
        require(
            spans[0][0] == 0
            and spans[-1][1] == len(archive)
            and all(a[1] == b[0] for a, b in zip(spans, spans[1:])),
            name,
        )
    print(
        f"{entries} character selection entries, one extra texture and {motions} motion tracks verified"
    )


def game_over(disc, harness):
    tesshu = Path(".build/disc-tesshu")
    subprocess.run(
        [
            "g++",
            "-O2",
            "-std=c++17",
            "-fno-builtin",
            "-fno-strict-aliasing",
            "-Iinclude",
            "-D__stdcall=",
            "-D__declspec(x)=",
            "-DDISC_ARCHIVE",
            "tools/tests/tesshu.cpp",
            "src/results/game_over_data.cpp",
            "src/results/tesshu_load.cpp",
            "src/results/tesshu_scene.cpp",
            "src/results/crows.cpp",
            "src/model/mark_motion.cpp",
            "src/system/archive.cpp",
            "src/math/copy.cpp",
            "-o",
            tesshu,
        ],
        check=True,
    )
    count = total = 0
    for files, table, n in [
        (0x4A6F90, 0x4A6FC0, 3),
        (0x4A89D0, 0x4A8A00, 4),
        (0x4A8C30, 0x4A8C60, 9),
    ]:
        for lang in range(3):
            path, length = unpack_from("<II", disc.image.read(files + 8 * lang, 8))
            name = disc.image.read(path, 20).split(b"\0")[0].decode("ascii")
            require(name.endswith(";1"), name)
            archive = disc.read(name[1:-2].replace("\\", "/"))
            require(len(archive) <= length < len(archive) + SECTOR, name)
            if table == 0x4A8C60:
                subprocess.run(
                    [tesshu, str(lang)],
                    input=archive.ljust(length, bytes(1)),
                    check=True,
                )
            spans = []
            for i in range(n):
                off, packed, size, _ = unpack_from(
                    "<4I", disc.image.read(table + (lang * n + i) * 16, 16)
                )
                spans.append((off, off + packed))
                data = archive[off : off + packed]
                require(len(data) == packed, name)
                expected = reference(data, size)
                actual = subprocess.check_output(
                    [harness, str(packed), str(size)], input=data
                )
                require(actual == expected, f"{name} entry {i} mismatch")
                count += 1
                total += size
            spans.sort()
            require(
                spans[0][0] == 0
                and spans[-1][1] == len(archive)
                and all(a[1] == b[0] for a, b in zip(spans, spans[1:])),
                name,
            )
    print("Tesshu scene verified on three 540-frame tracks for each shipped language")
    print(f"{count} Game Over entries match the independent decoder ({total:,} bytes)")


def xor_words(data, key):
    mask = pack("<I", key ^ 0xFFFFFFFF) * (len(data) // 4)
    return (int.from_bytes(data, "little") ^ int.from_bytes(mask, "little")).to_bytes(
        len(data), "little"
    )


def media_archive(disc, name, harness):
    sector, size = disc.locate(f"media/{name}.con")
    require(size >= 0x81400, "Short container")
    raw = read_at(disc.stream, sector, 0x81400)
    key = unpack_from("<I", raw)[0]
    header = raw[:24] + xor_words(raw[24:], key)
    end, count = unpack_from("<II", header, 24)
    stride = 56 if name == "t" else 52
    require(
        0 < count <= 10000 and 32 + stride * count <= end <= len(raw), "Bad index size"
    )
    lengths = unpack_from(f"<{count}I", header, 32)
    offsets = unpack_from(f"<{count}I", header, 32 + count * 4)
    cursor = end
    names = []
    for index, (offset, length) in enumerate(zip(offsets, lengths)):
        require(
            offset == cursor and offset % SECTOR == 0 and length > 0,
            "Noncontiguous entries",
        )
        cursor += length
        pos = 32 + 8 * count + 44 * index
        field = header[pos : pos + 44]
        require(field[0] and 0 in field, "Bad entry name")
        names.append(field.split(b"\0")[0].decode("ascii"))
    require(
        cursor == size and len(set(names)) == count,
        "Bad directory extent or duplicate path",
    )

    # Check the first decoded word in every entry, independently of its
    # filename. A full extraction is unnecessary for a signature check.
    for path, offset, length in zip(names, offsets, lengths):
        prefix = read_at(disc.stream, sector + offset // SECTOR, 4)
        require(
            not executable(path.encode("ascii"), xor_words(prefix, length)),
            f"Possible executable in {name}.con: {path}",
        )

    # The largest samples exercise repeated reads and writes in the two sound archives.
    index = lengths.index(max(lengths))
    require(lengths[index] <= 0x800000, "Oversize sample")
    sample = read_at(disc.stream, sector + offsets[index] // SECTOR, lengths[index])
    result = subprocess.check_output(
        [harness, str(index)], input=raw + sample, timeout=30
    )
    require(result[:end] == header[:end], "Directory mismatch")
    require(
        result[end:] == xor_words(sample, len(sample)),
        f"Entry mismatch for {names[index]}",
    )
    if name == "g":

        def stage_entries():
            for path, offset, length in zip(names, offsets, lengths):
                data = read_at(disc.stream, sector + offset // SECTOR, length)
                yield path, offset, data, xor_words(data, length)

        check_geometry(raw, stage_entries())
    if name in ("e", "s"):
        check_samples(disc, sector, dict(zip(names, zip(offsets, lengths))))
    if name == "i":
        check_legacy(disc, sector, dict(zip(names, zip(offsets, lengths))))
    if name == "m":
        check_models(disc, sector, dict(zip(names, zip(offsets, lengths))))
    return set(names)


def check_legacy(disc, sector, entries):
    image = disc.image
    ptrs = unpack_from("<543I", image.read(0x458C70, 543 * 4))
    paths = [image.read(p, 44).split(b"\0")[0].decode("ascii") for p in ptrs]
    names = {name.lower(): name for name in entries}
    used = {path.lower() for path in paths if path}
    require(len(used) == 505 and used <= names.keys(), "Legacy mesh files")
    require(paths.count("") == 18, "Empty model slots")

    def meshes():
        for name, (offset, length) in entries.items():
            if name.lower().endswith(".msh"):
                raw = read_at(disc.stream, sector + offset // SECTOR, length)
                yield name, xor_words(raw, length)

    check_meshes(meshes(), paths)
    banks = unpack_from("<32I", image.read(0x459CD0, 32 * 4))
    seen = set()
    checked = set()
    totals = Counter()
    for stage, table in enumerate(banks):
        if table in seen:
            continue
        seen.add(table)
        expected = bytearray()
        source = bytearray()
        if table:
            ids = unpack_from("<3i", image.read(table, 12))
            require(-1 in ids, "Missing cloth sentinel")
            for slot in ids[: ids.index(-1)]:
                require(536 <= slot < 543, "Stage cloth identifier")
                name = names[paths[slot].lower()]
                checked.add(name)
                offset, size = entries[name]
                raw = read_at(disc.stream, sector + offset // SECTOR, size)
                data = xor_words(raw, size)
                source.extend(pack("<I", size) + data)
                expected.extend(paths[slot].encode("ascii") + b"\0")
                reader = MeshReader(name, data)
                grids = reader.cloth(stage=True)
                totals.update(reader.counts)
                anchor = reader.take(12)
                texture = reader.string(reader.take(32)) + b".dds\0"
                reader.require(len(texture) <= 32, "stage cloth texture name")
                expected.extend(grids[:4])
                for start in range(4, len(grids), 0x3228):
                    expected.extend(grids[start : start + 0x3228] + anchor)
                expected.extend(texture)
                length = unpack_from("<I", reader.take(4))[0]
                dds = reader.take(length)
                reader.require(
                    dds.startswith(b"DDS ") and size - reader.pos < SECTOR,
                    "stage cloth texture",
                )
                expected.extend(pack("<I", length) + dds)
        actual = subprocess.check_output(
            [".build/test-mesh", "stage", str(stage)], input=source, timeout=20
        )
        require(actual == expected, f"Stage cloth mismatch for stage {stage}")
    require(
        checked == {name for name in entries if name.endswith(".nu")}, "Stage cloth set"
    )
    require(
        totals["attachments"] == 28
        and totals["pins"] == 128
        and totals["coincident_links"] == 96
        and totals["cloth_links"] == 4088,
        "Stage cloth geometry",
    )
    print(
        f"{len(used)} distinct paths in 543 legacy model slots, {len(checked)} stage cloth files and {totals['attachments']} textured grids verified"
    )


def check_actor_profiles(image, models, motions):
    """Follow actor records and equipment choices to the original motion lists."""

    def pointers(address, count):
        return unpack_from(f"<{count}I", image.read(address, 4 * count))

    def pointer(address):
        return pointers(address, 1)[0]

    actors = pointers(0x49BDC8, 114)
    require(all(actors[:113]) and not actors[113], "Actor directory")
    animations = {pointer(p + 28) for p in actors if p}
    blends = {pointer(p + 16) for p in actors if p}
    require((len(animations), len(blends)) == (59, 60), "Base profile sharing")

    # The three leads use direct references. The two equipment pairs
    # below are indexed by character minus 86.
    animations.update((0x4CCC38, 0x4D0D88, 0x4D2E40))
    blends.update((0x4CD1D8, 0x4D1328, 0x4D33E0))
    for index, row in enumerate(
        zip(*(pointers(0x474990 + n * 80, 20) for n in range(4))), 86
    ):
        if index in (88, 89, 97):
            require(not any(row), f"Empty equipment slot {index}")
            continue
        actor = actors[index]
        require(
            row[:2] == (pointer(actor + 28), pointer(actor + 16)),
            f"Standard equipment {index}",
        )
        animations.add(row[2])
        blends.add(row[3])

    profiles = read_map(Path("config/symbols.txt")).values()
    for found, size, kind in (
        (animations, 240 * 6, "ActorAnimation"),
        (blends, 80 * 4, "ActionBlend"),
    ):
        mapped = {
            p.address
            for p in profiles
            if p.unit.endswith("_profiles.cpp")
            and p.size == size
            and f"PAU{kind}@@" in p.symbol
        }
        require(found == mapped, f"{kind} coverage")

    outside = Counter()
    for address in animations:
        for i in range(240):
            offset, bank, pose = unpack_from("<3H", image.read(address + i * 6, 6))
            require(
                bank < len(models) and pose < len(models),
                f"Profile {address:x} row {i}",
            )
            name = models[bank][1]
            require(name in motions, f"Animation bank {bank}")
            if not 2 <= offset < len(motions[name]) + 2:
                outside[bank, offset, pose] += 1

    # These selections already exceed their .v2 directory on the disc.
    # Keep their actual values and multiplicities in the regression check.
    require(
        outside
        == {
            (86, 25, 2): 270,
            (32, 43, 2): 29,
            (86, 48, 2): 3,
            (32, 27, 32): 2,
            (86, 66, 2): 1,
            (7, 20, 7): 1,
        },
        f"Motion index exceptions {outside}",
    )
    unequal = Counter()
    for address in blends:
        for i in range(80):
            normal, alternate = unpack_from("<HH", image.read(address + i * 4, 4))
            require(max(normal, alternate) <= 40, f"Blend duration {address:x} row {i}")
            if normal != alternate:
                unequal[normal, alternate] += 1
    require(unequal == {(16, 32): 61}, "Alternate blend durations")
    print(
        f"{len(animations) * 240:,} animation records checked against the motion banks "
        f"({sum(outside.values())} known out-of-range indices), {len(blends) * 80:,} blend pairs verified"
    )


def check_models(disc, sector, entries):
    def path(ptr):
        if not ptr:
            return ""
        return disc.image.read(ptr, 44).split(b"\0")[0].decode("ascii")

    table = [
        tuple(map(path, unpack_from("<4I", disc.image.read(0x458018 + 16 * i, 16))))
        for i in range(107)
    ]
    files = {p for row in table for p in row if p and p not in ("tex1", "tex2")}
    variants = {f"NPC090{i}\\NPC09.v2" for i in (1, 2)}
    require(files | variants == set(entries) and len(files) == 149, "Model names")
    # Cache hits compare only the length of the requested name.
    names = sorted(name.lower() for name in entries)
    require(
        not any(b.startswith(a) for a, b in zip(names, names[1:])),
        "Ambiguous model cache key",
    )
    require(table[92][1] == "COMON\\MULTI.v2", "Joint motion bank")
    subprocess.run(["bash", "tools/tests/motion.sh"], check=True)
    geometry = Counter()
    keys = 0
    motions = {}
    for name, (offset, length) in entries.items():
        raw = read_at(disc.stream, sector + offset // SECTOR, length)
        bank = xor_words(raw, length)
        if name.endswith(".s4"):
            geometry.update(MeshReader(name, bank).check())
            continue
        require(name.endswith(".v2"), name)
        magic, count = unpack_from("<4sI", bank)
        require(magic == b"MLTt" and 0 < count < length // 4 - 2, name)
        offsets = unpack_from(f"<{count}I", bank, 8)
        end = 8 + count * 4
        require(offsets[0] == end, name)
        frames = []
        expected = bytearray()
        for start, limit in zip(offsets, offsets[1:] + (length,)):
            require(end == start and start + 140 <= limit <= length, name)
            tag, joints, duration, repeat = unpack_from("<4sHH4s", bank, start)
            require(tag == repeat == b"KMTv" and joints == 31 and duration, name)
            frames.append(duration)
            expected.extend(pack("<H", duration))
            end = start + 16 + 4 * joints
            for track in unpack_from("<31I", bank, start + 16):
                require(track == end and track + 18 <= limit, name)
                translation, rotation = unpack_from("<BB", bank, track)
                require(translation <= 1 and rotation <= 1, name)
                positions = (duration + 1) // 2 if translation else 1
                rotations = (duration + 1) // 2 if rotation else 1
                keys += positions + rotations
                expected.extend(
                    pack(
                        "<4I",
                        track + 2,
                        track + 2 + 8 * positions,
                        positions,
                        rotations,
                    )
                )
                end = track + 2 + 8 * (positions + rotations)
            require(end <= limit, name)
        require(0 <= length - end < SECTOR, name)
        result = subprocess.check_output(
            [".build/test-motion", str(length)], input=bank, timeout=20
        )
        require(result == expected, f"Motion tracks in {name}")
        motions[name] = frames

    require(
        geometry
        == Counter(
            meshes=82,
            groups=251,
            vertices=397848,
            indices=646384,
            animated=169,
            materials=752,
            draws=9288,
            bones=2542,
            attachments=56,
            cloth_points=1768,
            pins=221,
            cloth_links=8044,
            textures=268,
        ),
        "Mesh totals",
    )
    print(
        f"{geometry['meshes']} meshes, {geometry['vertices']:,} vertices, "
        f"{geometry['indices']:,} indices, {geometry['textures']} textures and {geometry['draws']:,} test draws verified"
    )

    print(
        f"{geometry['attachments']} cloth grids, {geometry['cloth_points']:,} vertices, "
        f"{geometry['pins']} pins and {geometry['cloth_links']:,} rest lengths verified"
    )

    check_actor_profiles(disc.image, table, motions)
    # Indices 0 and 1 are the bank tag and count. Each action triplet
    # selects lead, partner and victim from the lead's motion table.
    selected = []
    for base, lead in ((0x4CC530, 2), (0x4D0680, 6), (0x4D2738, 9)):
        for first in (9, 12, 20, 110):
            actors = []
            for i in range(first, first + 3):
                index, slot, actor = unpack_from(
                    "<3H", disc.image.read(base + 6 * i, 6)
                )
                require(
                    slot == 92 and 2 <= index < len(motions[table[slot][1]]) + 2,
                    "Joint index",
                )
                actors.append(actor)
                selected.append(index)
            require(
                actors[0] == lead
                and actors[1] in {2, 6, 9} - {lead}
                and actors[2] == 32,
                "Joint cast",
            )
    require(sorted(selected) == list(range(2, 38)), "Joint motion coverage")
    total = sum(map(len, motions.values()))
    require(len(motions) == 69 and total == 1499, "Motion count")
    require(keys == 1495996, "Motion keys")
    print(
        f"{len(files)} model paths, {total:,} motion headers, {keys:,} keys and all 36 joint motion indices verified"
    )


def check_samples(disc, sector, entries):
    """Reconcile the preload headers with every aligned stream tail."""
    banks = count = streamed = total = 0
    for name, (offset, length) in entries.items():
        if not name.endswith(".mlp"):
            continue
        _, stream_length = entries[name[:-1] + "s"]
        raw = read_at(disc.stream, sector + offset // SECTOR, length)
        data = xor_words(raw, length)
        n = unpack_from("<I", data)[0]
        cursor = 4 + n * 36
        require(0 < n and cursor <= length, f"Invalid sound directory in {name}")
        stream_cursor = 0
        decoded = 0
        for i in range(n):
            record = unpack_from("<IIIHHIIHHHHI", data, 4 + 36 * i)
            start, resident, stream, tag, channels, rate, bps = record[:7]
            width, bits, extra, format_size, frames = record[7:]
            require(
                (tag, channels, width, bits, extra, format_size) == (1, 1, 2, 16, 0, 18)
                and bps == rate * width,
                f"Unexpected PCM format at {name} sample {i}",
            )
            size = frames * channels * (bits // 8)
            require(
                start == cursor and 0 < resident <= size and stream == stream_cursor,
                f"Invalid sound extent at {name} sample {i}",
            )
            cursor += resident
            if size > resident:
                require(resident % 512 == 0, f"Unaligned split at {name} sample {i}")
                stream_cursor += (size - resident + 511) & ~511
                streamed += 1
            decoded += size
        require(
            cursor <= length and stream_cursor <= stream_length, f"Overrun in {name}"
        )
        result = subprocess.check_output(
            [".build/test-bank_loader", "disc"], input=data, timeout=30
        )
        require(
            tuple(map(int, result.split())) == (n, decoded), f"Bank mismatch in {name}"
        )
        count += n
        total += decoded
        banks += 1
    print(
        f"{banks} banks, {count} samples, {streamed} streamed, {total} PCM bytes verified"
    )


def check_movies(disc):
    paths = set()
    for address, count in [(0x45A490, 6), (0x4F5FF8, 31), (0x4FA8F0, 27)]:
        table = disc.image.read(address, count * 4)
        for pointer in unpack_from(f"<{count}I", table):
            name = disc.image.read(pointer, 80).split(b"\0")[0]
            if name:
                require(name.startswith(b"D:\\media\\movie\\"), "Unexpected film path")
                paths.add(name[3:].lower().replace(b"\\", b"/"))

    def movies(root, location):
        for name, sector, size, folder in entries(read_at(disc.stream, *location)):
            path = root + name
            if folder:
                yield from movies(path + b"/", (sector, size))
            elif name.endswith(b".xmv"):
                yield path, sector, size

    headers = bytearray()
    seen = set()
    formats = Counter()
    for path, sector, size in movies(b"", disc.root):
        require(size >= 4096, f"Truncated movie {path}")
        seen.add(path)
        data = read_at(disc.stream, sector, 4096)
        first, capacity, magic, version, width, height = unpack_from(
            "<II4sIII", data, 4
        )
        streams = unpack_from("<H", data, 32)[0]
        require(magic == b"xobX" and version == 4, f"Unexpected XMV header {path}")
        require(0 < first <= capacity <= size, f"Invalid XMV packet size {path}")
        formats[width, height, streams] += 1
        headers.extend(data)
    require(paths == seen | {b"media/movie/ntsc/from.xmv"}, "Movie reference mismatch")
    require(
        formats
        == {(144, 96, 0): 12, (224, 168, 0): 25, (640, 480, 0): 2, (640, 480, 1): 3},
        "Unexpected preview or movie counts",
    )
    harness = Path(".build/test-movie")
    harness.parent.mkdir(exist_ok=True)
    subprocess.run(
        [
            "g++",
            "-O2",
            "-std=c++17",
            "-fno-builtin",
            "-ffunction-sections",
            "-Wl,--gc-sections",
            "-Iinclude",
            "-D__stdcall=",
            "-D__declspec(x)=",
            "tools/tests/movie.cpp",
            "src/draw/movie.cpp",
            "src/draw/movie_open.cpp",
            "src/draw/movie_draw.cpp",
            "src/draw/movie_paths.cpp",
            "src/draw/instance.cpp",
            "src/draw/queue.cpp",
            "src/draw/packet_api.cpp",
            "src/draw/submit.cpp",
            "src/draw/color.cpp",
            "src/draw/flush.cpp",
            "src/audio/volume.cpp",
            "src/audio/level.cpp",
            "-o",
            harness,
        ],
        check=True,
    )
    subprocess.run([harness, "disc"], input=headers, check=True)
    print(
        "42 XMV headers verified through 37 direct and 5 streamed opens. Only from.xmv is absent."
    )


def check_audio(image, contents):
    def names(va, count):
        addresses = unpack_from(f"<{count}I", image.read(va, count * 4))
        return {
            image.read(p, 40).split(b"\0")[0].decode("ascii") for p in addresses if p
        }

    stages = names(0x455310, 69)
    scenes = names(0x455430, 3 * 31 * 7)
    players = names(0x455E60, 18)
    tracks = names(0x455EA8, 66)
    tables = unpack_from("<3I", image.read(0x455424, 12))
    # Stages 20 through 25 use slots 10 through 15 in every character table.
    selected = set()
    for p in tables:
        variants = image.read(p, 31 * 3)
        require(variants[60:78] == variants[30:48], "Stage aliases")
        selected.update(variants)
    require(selected == set(range(69)) - set(range(20, 26)), "Stage variants")
    require(
        stages == names(0x455310, 20) | names(0x455310 + 26 * 4, 43), "Stage coverage"
    )

    def banks(folder, entries):
        return {f"{folder}\\{n}.{ext}" for n in entries for ext in ("mls", "mlp")}

    for folder, key, common in (("English", "e", "Common"), ("Japan", "s", "step")):
        expected = banks(folder, stages | scenes | players | {common})
        expected.update(f"{folder}\\{n}.ext" for n in stages)
        if key == "s":
            expected.add("xbox\\ten3fx.bin")
            expected.update(f"BGM\\{n}" for n in tracks)
        else:
            expected.update(banks("English2", scenes))
        require(expected == contents[key], f"Unexpected files in {key}.con")
    print(
        f"{len(tracks)} tracks and {len(stages)} stage, {len(scenes)} scene and {len(players)} player bank names verified"
    )


def check_enemies(disc):
    data = disc.read("ARC/EN_SDATA.BIN")
    expected = bytearray()
    spans = []
    actors = scripts = bindings = commands = 0
    mismatches = []
    for player in range(3):
        for variant in range(3):
            for stage in (*range(10), 29, 30):
                row = 3 * player + variant
                if stage < 10:
                    address = 0x4A6248 + (row * 10 + stage) * 8
                else:
                    address = 0x4A6518 + (row * 2 + stage - 29) * 8
                offset, size = unpack_from("<ii", disc.image.read(address, 8))
                if player == 2 and stage in (1, 7, 8, 9):
                    require((offset, size) == (-1, -1), "Absent enemy layout")
                    continue
                spans.append((offset, offset + size))
                count, routes = unpack_from("<hh", data, offset)
                actors += count
                scripts += routes
                expected.extend(pack("<ii", count, routes))
                links = offset + 4 + 964 * routes
                records = (links + 4 * count + 15) & ~15
                require(records + 64 * count == offset + size, "Enemy block length")
                for i in range(count):
                    used, a, b = unpack_from("<hbb", data, links + 4 * i)
                    require(0 <= used <= 2, "Script slot count")
                    bindings += used
                    ids = [a, b][:used]
                    require(all(0 <= v < routes for v in ids), "Script binding")
                    actor, model = unpack_from("<BB", data, records + 64 * i)
                    ids.extend([-1] * (2 - used))
                    expected.extend(pack("<4i", actor, model, *ids))
                for i in range(routes):
                    pos = offset + 4 + i * 964
                    count_field = unpack_from("<i", data, pos)[0]
                    points = []
                    for j in range(48):
                        flags, x, z = unpack_from("<Ihh", data, pos + 12 + 20 * j)
                        if flags & 1:
                            points.append(((10 * x - 42) ** 2 + (10 * z + 91) ** 2, j))
                        if flags & 2:
                            break
                    else:
                        raise ValueError("Enemy script without end flag")
                    if j + 1 != count_field:
                        mismatches.append(
                            (player, variant, stage, i, count_field, j + 1)
                        )
                    commands += j + 1
                    nearest = min(points)[1] if points else 0
                    expected.extend(pack("<ii", j + 1, nearest))

    spans.sort()
    require(
        spans[0][0] == 0
        and spans[-1][1] == len(data)
        and all(end == start for (_, end), (start, _) in zip(spans, spans[1:])),
        "Enemy archive coverage",
    )
    require(
        sorted(mismatches)
        == [(0, 2, 30, 0, 49, 43), (1, 2, 30, 10, 28, 24), (2, 1, 2, 8, 12, 5)],
        "Enemy script end flags",
    )
    subprocess.run(["bash", "tools/tests/enemies.sh"], check=True)
    actual = subprocess.check_output(
        [".build/test-enemies", "disc"], input=data, timeout=30
    )
    require(actual == expected, "Enemy placements, script bindings or nearest points")
    print(
        f"{len(spans)} enemy layouts, {actors:,} placements, {bindings:,} bindings, "
        f"{scripts:,} scripts and {commands:,} commands through their end flags verified"
    )


def check_scene_loads(disc, textures):
    # The file tasks request sector-rounded buffers. The last message
    # selections copy a complete 256-byte window across the file tail.
    normal = disc.read("ARC/AL0000.BIN")
    extra = disc.read("ARC/PAUSE_X.BIN")
    require(len(normal) == 23088 and len(extra) == 1936, "Pause banks")
    normal = normal.ljust(0x6000, b"\0")
    extra = extra.ljust(0x800, b"\0")
    subprocess.run(["bash", "tools/tests/loading.sh"], check=True)
    result = BytesIO(
        subprocess.check_output(
            [".build/test-loading", "disc"], input=normal + extra, timeout=30
        )
    )
    groups, messages = set(), []
    while tag := result.read(1):
        if tag == b"G":
            groups.add(result.readline().rstrip(b"\n").decode("ascii"))
        else:
            require(tag == b"M", "Scene harness record")
            messages.append(result.read(256))
    directory = {name.split("\\", 1)[0] for name in textures}
    require(len(groups) == 141 and groups <= directory, "Scene texture groups")

    expected = []
    for stage in (*range(10), 29, 30):
        if stage < 10:
            bank, table, count, index = normal, 0x4F1F48, 9, min(stage, 8)
        else:
            bank, table, count, index = extra, 0x4F2240, 2, stage - 29
        for player in range(3):
            address = table + (count * player + index) * 28
            offsets = unpack_from("<7I", disc.image.read(address, 28))
            for offset in offsets:
                require(offset % 16 == 0 and offset + 256 <= len(bank), "Pause offset")
                expected.append(bank[offset : offset + 256])
    require(messages == expected, "Pause message selection")
    print(
        f"{len(groups)} scene texture groups and {len(messages)} pause messages verified"
    )


def media(disc):
    harness = Path(".build/media-archive")
    harness.parent.mkdir(exist_ok=True)
    subprocess.run(
        [
            "g++",
            "-O2",
            "-fno-strict-aliasing",
            "-fno-builtin",
            "-Iinclude",
            "-D_stricmp=strcasecmp",
            "tools/tests/media_archive.cpp",
            "src/system/media_index.cpp",
            "src/system/media_archive.cpp",
            "src/system/media_read.cpp",
            "-o",
            harness,
        ],
        check=True,
    )
    subprocess.run(["bash", "tools/tests/mesh.sh"], check=True)
    subprocess.run(
        [
            "g++",
            "-O2",
            "-fno-strict-aliasing",
            "-fno-builtin",
            "-Iinclude",
            "-D__stdcall=",
            "-D__declspec(x)=",
            "tools/tests/bank_loader.cpp",
            "src/audio/bank_loader.cpp",
            "src/audio/sample.cpp",
            "-o",
            ".build/test-bank_loader",
        ],
        check=True,
    )
    contents = {k: media_archive(disc, k, harness) for k in "egimst"}
    total = sum(map(len, contents.values()))
    require(total == 8466, "Unexpected media entry count")
    print(
        f"{total:,} media entries verified in six directories and six extracted samples match"
    )
    check_audio(disc.image, contents)
    check_areas(disc, contents["g"])
    check_scene_loads(disc, contents["t"])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("iso", type=Path)
    args = parser.parse_args()
    with args.iso.open("rb") as stream:
        disc = Disc(stream)
        check_scope(disc)
        check_movies(disc)
        camera_data(disc)
        check_archives(disc)
        check_enemies(disc)
        check_events(disc)
        check_maps(disc)
        media(disc)
        subprocess.run(["bash", "tools/tests/collision.sh"], check=True)
        subprocess.run(
            [".build/test-collision", "disc"],
            input=disc.read("STG/BOH.BIN"),
            check=True,
        )


if __name__ == "__main__":
    main()
