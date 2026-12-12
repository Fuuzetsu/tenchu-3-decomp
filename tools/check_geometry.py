"""Check g.con batches, triangle strips, material slots and texture substitutions."""

from collections import Counter
from struct import pack, unpack_from
import subprocess

from extract import SECTOR


def draw_records(base, animated, groups, stats):
    """Predict a fully visible view, followed by its transparent suffix."""
    stage = int(base[2:4]) if base.startswith("ST") else 0
    queued = None
    slot = None
    water = Counter()
    for g, (start_slot, parts) in enumerate(groups):
        for index, part in enumerate(parts):
            start, length, first, size, texture, name, cutoff = part
            if not size or not length:
                continue
            if texture >= 0:
                slot = start_slot + texture
            grass = name in (b"0kusa_anim", b"zsusuki")
            surface = name == b"yajirusi"
            if queued is None and (
                grass
                or (name.startswith(b"z") and 1 <= stage <= 4)
                or (surface and animated not in (b"ayougan1", b"st03suimen"))
            ):
                queued = index
                stats["deferred"] += 1
                if texture < 0 and stage == 3:
                    slot = groups[0][1][209][4]
            deferred = int(queued is not None)
            if surface and animated == b"st01sea" and queued == 12:
                break
            info = (
                deferred,
                g,
                first,
                size,
                start,
                length - 2,
                slot,
                128 if cutoff else 1,
            )
            additive = name.startswith(b"~")
            layers = [(additive, 0.0)]
            if surface:
                water[deferred] += 1
                additive = animated not in (b"st01sea", b"ayougan1", b"st03suimen")
                layers = [
                    (additive, -0.0032 * water[deferred]),
                    (True, -0.0016 * water[deferred]),
                ]
            for blend, scroll in layers:
                stats["draws"] += 1
                yield pack(
                    "<12I2f",
                    *info,
                    1 if blend else 0x303,
                    int(not (blend or grass)),
                    0 if grass else 0x901,
                    2 if grass or surface else 0,
                    0,
                    scroll,
                )


def check_geometry(directory, entries):
    stats = Counter()
    base = None
    for path, offset, encrypted, data in entries:
        pos = 0
        if base is None:
            base = path.removesuffix("_00.bgm")
            group = 0
            groups = []
            slots = 0
            source = bytearray(directory)
            expected = bytearray()
            animated, last = unpack_from("<32sI", data)
            animated = animated.split(b"\0")[0]
            if last >= 6:
                raise ValueError(f"Bad final group in {path}")
            pos = 36
        if path != f"{base}_{group:02}.bgm":
            raise ValueError(f"Out of order stage group {path}")
        source += pack("<II", offset, len(encrypted)) + encrypted
        vertices = unpack_from("<I", data, pos)[0]
        pos += 4 + vertices * 24
        indices = unpack_from("<I", data, pos)[0]
        pos += 4
        strips = unpack_from(f"<{indices}H", data, pos)
        pos += 2 * indices
        count = unpack_from("<I", data, pos)[0]
        pos += 4
        end = pos + 80 * count
        if not 0 <= len(data) - end < SECTOR or group * 300 + count > 1800:
            raise ValueError(f"Stage part extent in {path}")
        expected += data[:end]
        parts = []
        groups.append((slots, parts))
        slots += count
        for part in range(count):
            start, length, first, size, texture, name, cutoff, *box = unpack_from(
                "<5i32si6f", data, pos + part * 80
            )
            if not (
                0 <= first <= first + size <= vertices
                and 0 <= start <= start + length <= indices
                and texture < count
                and cutoff in (0, 255)
                and all(a <= b for a, b in zip(box, box[3:]))
            ):
                raise ValueError(f"Invalid part {part} in {path}")
            if length:
                strip = strips[start : start + length]
                if length < 3 or min(strip) < first or max(strip) >= first + size:
                    raise ValueError(f"Invalid strip {part} in {path}")
                stats["strips"] += 1
            name = name.split(b"\0")[0]
            parts.append((start, length, first, size, texture, name, cutoff))
            if name in (b"yajirusi", b"0kusa_anim", b"zsusuki"):
                if animated == b"NONE":
                    raise ValueError(f"Missing animated texture in {path}")
                name = animated
                stats["animated"] += 1
            expected += name + b".dds\0"
        stats.update(
            groups=1,
            vertices=vertices,
            indices=indices,
            parts=count,
            batches=(vertices + 8191) // 8192,
        )
        if group == last:
            expected += b"".join(draw_records(base, animated, groups, stats))
            result = subprocess.check_output(
                [".build/test-geometry", base], input=source, timeout=20
            )
            if result != expected:
                raise ValueError(f"Stage geometry mismatch for {base}")
            stats["stages"] += 1
            base = None
        group += 1
    if base is not None or stats != Counter(
        stages=121,
        groups=161,
        vertices=3509476,
        indices=6351963,
        batches=509,
        parts=9372,
        strips=7938,
        animated=28,
        deferred=53,
        draws=7957,
    ):
        raise ValueError(f"Unexpected stage coverage {stats}")
    print(
        f"{stats['stages']} stage meshes in {stats['groups']} groups, "
        f"{stats['vertices']:,} vertices in {stats['batches']} batches, "
        f"{stats['indices']:,} indices in {stats['strips']:,} strips, "
        f"{stats['parts']:,} materials and {stats['animated']} animated substitutions verified"
    )
    print(
        f"{stats['draws']:,} stage draws including {stats['deferred']} deferred sections verified"
    )
