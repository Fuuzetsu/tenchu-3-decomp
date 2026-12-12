"""Compare legacy item and stage geometry with the two on-disc MSH layouts."""

from collections import Counter
from struct import pack, unpack_from
import subprocess

from extract import SECTOR


def layout(raw, stride):
    # There is no format tag. Vertex size determines material record size.
    vertices = unpack_from("<I", raw)[0]
    pos = 4 + vertices * stride
    if not vertices or pos + 4 > len(raw):
        return
    indices = unpack_from("<I", raw, pos)[0]
    start = pos + 4
    end = start + 2 * indices
    if not indices or indices % 3 or end + 4 > len(raw):
        return
    if max(unpack_from(f"<{indices}H", raw, start)) >= vertices:
        return
    count = unpack_from("<I", raw, end)[0]
    size = 56 if stride == 24 else 120
    pos = end + 4
    if not 0 < count <= 16 or not 0 <= len(raw) - pos - count * size < SECTOR:
        return
    records = [raw[i : i + size] for i in range(pos, pos + count * size, size)]
    return stride, vertices, indices, raw[4 : start - 4], raw[start:end], records


def legacy_mesh(name, raw, slot, totals):
    formats = [result for stride in (24, 32) if (result := layout(raw, stride))]
    if len(formats) != 1:
        raise ValueError(f"{name} has {len(formats)} plausible mesh layouts")
    stride, vertices, indices, vertex_data, index_data, records = formats[0]
    totals[stride] += 1
    totals["vertices"] += vertices
    totals["indices"] += indices
    totals["materials"] += len(records)
    expected = bytearray(pack("<2I", vertices, indices) + vertex_data + index_data)
    names = []
    draws = []
    for material in records:
        start, triangles, base, count, texture = unpack_from("<5I", material)
        if (
            start + triangles > indices // 3
            or base + count > vertices
            or texture >= len(records)
            or 0 not in material[20:52]
        ):
            raise ValueError(f"Invalid material in {name}")
        tag = material[20:52].split(b"\0")[0].lower()
        if not tag or len(tag) > 27:
            raise ValueError(f"Invalid texture name in {name}")
        names.append(tag + b".dds")
        expected.extend(material[:52])
        if stride == 24:
            expected.extend(material[52:] + bytes(68))
        else:
            # Normal-bearing meshes leave the color word empty and replace
            # the RGB components of diffuse and ambient, preserving both alphas.
            expected.extend(bytes(4) + pack("<3f", 0.5, 0.5, 0.5))
            expected.extend(material[64:68] + pack("<3f", 0.25, 0.25, 0.25))
            expected.extend(material[80:])
        if count and triangles:
            draws.append((base, count, start * 3, triangles, texture, tag == b"weap01"))
    slots = [names.index(tag) for tag in names]
    expected.extend(pack(f"<{len(slots)}I", *slots))
    for highlight in (False, True):
        for base, count, start, triangles, texture, special in draws:
            overlay = highlight and special
            expected.extend(
                pack("<6I", base, count, start, triangles, slots[texture], overlay)
            )
            totals["draws"] += 1
            totals["overlays"] += overlay
    source = (
        pack("<3Ii44s", len(raw), stride, len(records), slot, name.encode("ascii"))
        + b"".join(pack("<32s", tag) for tag in names).ljust(512, b"\0")
        + raw
    )
    return source, expected


def check_meshes(files, paths):
    totals = Counter()
    source, expected = bytearray(), bytearray()
    spans = []
    keys = [name.lower() for name in paths]
    for name, data in files:
        if name == "ST04\\1wa.msh":
            if data != bytes(SECTOR) or name.lower() in keys:
                raise ValueError(f"Unexpected contents or reference for {name}")
            totals["empty"] += 1
            continue
        slot = keys.index(name.lower()) if name.lower() in keys else -1
        record, result = legacy_mesh(name, data, slot, totals)
        source.extend(record)
        expected.extend(result)
        spans.append((len(expected), name))
    if totals != Counter(
        {
            24: 445,
            32: 117,
            "vertices": 168116,
            "indices": 409155,
            "materials": 729,
            "draws": 1456,
            "overlays": 19,
            "empty": 1,
        }
    ):
        raise ValueError(f"Legacy geometry totals differ {totals}")
    actual = subprocess.check_output([".build/test-legacy"], input=source, timeout=30)
    if actual != expected:
        pos = next(
            (i for i, (a, b) in enumerate(zip(actual, expected)) if a != b),
            min(len(actual), len(expected)),
        )
        bad = next((name for end, name in spans if pos < end), "trailing bytes")
        raise ValueError(f"{bad} legacy output differs at byte {pos:#x}")
    print(
        f"{len(spans)} legacy meshes, {totals['vertices']:,} vertices, {totals['materials']} materials and {totals['draws']:,} test draws verified"
    )
