"""Compare the game's S4 uploads and joint bindings with the on-disc records."""

from collections import Counter
from math import dist
from struct import iter_unpack, pack, unpack_from
import subprocess

from extract import SECTOR


JOINTS = (
    [b"root"]
    + [b"EX-%02d" % i for i in range(7)]
    + [b"%02d-jnt" % i for i in range(23)]
)
PALETTE = JOINTS[8:] + [b"EX-06"]


class MeshReader:
    def __init__(self, name, data):
        self.name = name
        self.data = bytes(data)
        self.pos = 0
        self.counts = Counter(meshes=1)

    def require(self, valid, field):
        if not valid:
            raise ValueError(f"{self.name} at {self.pos:#x}, invalid {field}")

    def take(self, size):
        self.require(0 <= size <= len(self.data) - self.pos, "size")
        self.pos += size
        return self.data[self.pos - size : self.pos]

    def count(self, field, low, high):
        n = unpack_from("<I", self.take(4))[0]
        self.require(low <= n <= high, field)
        self.counts[field] += n
        return n

    def string(self, field):
        self.require(b"\0" in field, "string")
        return field.split(b"\0")[0]

    def group(self):
        vertices = self.count("vertices", 1, 65535)
        primary, secondary = bytearray(), bytearray()
        for attributes, weights, *slots in iter_unpack(
            "<32s12s4H", self.take(vertices * 52)
        ):
            primary.extend(attributes)
            secondary.extend(pack("<4H", *((18 + 3 * s) & 0xFFFF for s in slots)))
            secondary.extend(weights)
        n = self.count("indices", 1, 65535)
        indices = self.take(2 * n)
        materials = [
            bytearray(self.take(76)) for _ in range(self.count("materials", 1, 30))
        ]
        streams = bytearray()
        mask = 0
        if materials[0][14]:
            self.counts["animated"] += 1
            mask = unpack_from("<I", materials[0], 72)[0]
            per_key = sum(unpack_from("<I", m, 8)[0] for m in materials)
            self.require(
                mask.bit_length() <= 30 and vertices == per_key * mask.bit_count(),
                "key ranges",
            )
            vertices = per_key
            cursor = 0
            for bit in range(mask.bit_length()):
                present = bool(mask & 1 << bit)
                streams.extend(pack("<I", present))
                if present:
                    streams.extend(primary[cursor : cursor + 32 * per_key])
                    cursor += 32 * per_key

        self.require(max(unpack_from(f"<{n}H", indices)) < vertices, "index")
        result = bytearray(pack("<4I", vertices, n, len(materials), mask.bit_length()))
        result.extend(primary)
        result.extend(secondary)
        result.extend(indices)
        result.extend(streams)
        for material in materials:
            self.require(material[20] <= 31, "variant")
            first, primitives, base, size = unpack_from("<HHII", material)
            self.require(material[22] in (0, 1), "primitive type")
            used = primitives + 2 if material[22] else primitives * 3
            self.require(first + used <= n and base + size <= vertices, "draw range")
            if mask:
                material[13] = 1
            if material[15] or self.string(material[23:39]) == b"Cloth":
                material[13] = 0
        return result, materials

    def rig(self):
        count = self.count("bones", 31, 31)
        bones = [self.take(272) for _ in range(count)]
        names = [self.string(b[:32]) for b in bones]
        self.require(set(names) == set(JOINTS), "joint set")
        parents = [unpack_from("<i", b, 256)[0] for b in bones]
        out = bytearray(pack("<2I", count, len(PALETTE)))
        for i, bone in enumerate(bones):
            parent = parents[i]
            parent_name = self.string(bone[32:64])
            if i == 0:
                self.require(
                    parent == -1 and parent_name in (b"WORLD", b"t_1", b"t_2"), "root"
                )
            else:
                self.require(0 <= parent < i and names[parent] == parent_name, "parent")
            child = next((k for k, p in enumerate(parents) if p == i), -1)
            sibling = next((k for k in range(i + 1, count) if parents[k] == parent), -1)
            joint = JOINTS.index(names[i])
            self.require(
                unpack_from("<3i", bone, 260) == (child, sibling, joint), "tree"
            )
            out.extend(pack("<32s32s", names[i], parent_name))
            out.extend(bone[64:192])
            out.extend(bone[240:252])
            slot = PALETTE.index(names[i]) if names[i] in PALETTE else -1
            out.extend(pack("<5i", parent, child, sibling, joint, slot))
        return out

    def cloth(self, stage=False):
        count = self.count("attachments", 0, 30)
        out = bytearray(pack("<I", count))
        for _ in range(count):
            raw = self.take(0x3224)
            vertices, indices, _, _, slot, rows, cols = unpack_from("<7I", raw, 0x3200)
            self.require(
                0 < vertices <= 128
                and 0 < indices <= 768
                and slot < 24
                and rows < 128
                and cols < 128,
                "cloth",
            )
            self.require(vertices == rows * cols and cols >= 2, "cloth grid")
            self.require(
                indices == 6 * (rows - 1) * (cols - 1)
                and max(unpack_from(f"<{indices}H", raw, 0x2C00)) < vertices,
                "cloth indices",
            )
            xyz = [unpack_from("<3f", raw, i * 24) for i in range(vertices)]
            self.counts["cloth_points"] += vertices
            for vertex in range(vertices):
                offset = 0xC00 + vertex * 64
                pin, visited = unpack_from("<BB", raw, offset + 60)
                self.require(visited == 255 and pin in (0, 1), "cloth flags")
                if vertex < cols or not stage:
                    self.require(pin == (vertex < cols), "cloth pin")
                self.counts["pins"] += pin
                self.require(
                    unpack_from("<3f", raw, offset)
                    == (xyz[vertex] if pin else (0, 0, 0)),
                    "cloth anchor or velocity",
                )
                self.require(
                    unpack_from("<3f", raw, offset + 12) == (0, 0, 0), "cloth normal"
                )
                lengths = unpack_from("<6f", raw, offset + 24)
                neighbors = unpack_from("<6H", raw, offset + 48)
                for neighbor, length in zip(neighbors, lengths):
                    if neighbor == 0xFFFF:
                        continue
                    if length == 0:
                        self.counts["coincident_links"] += 1
                    self.require(
                        neighbor < vertices
                        and neighbor != vertex
                        and length >= 0
                        and abs(dist(xyz[vertex], xyz[neighbor]) - length) < 0.0001,
                        "cloth link",
                    )
                    self.counts["cloth_links"] += 1
            out.extend(raw)
            out.extend(pack("<I", vertices == rows * cols))
        return out

    def textures(self):
        total = unpack_from("<I", self.take(4))[0]
        count = self.count("textures", 0, 32)
        entries = [unpack_from("<I32s", self.take(36)) for _ in range(count)]
        self.require(sum(size for size, _ in entries) == total, "texture bytes")
        names = [self.string(name).lower() for _, name in entries]
        out = bytearray(pack("<I", count))
        for size, _ in entries:
            data = self.take(size)
            self.require(data.startswith(b"DDS "), "texture")
            out.extend(pack("<I", size))
            out.extend(data)
        return out, names

    def draws(self, groups, names):
        def choose(request):
            for _, materials in groups:
                levels = [m[20] for m in materials if m[20] <= request]
                if levels:
                    return max(levels)
            return request

        out = bytearray()
        # The host samples 0, 999, 1000, 1799, 1800, 2499, 2500 and 4000.
        for request in (0, 0, 1, 1, 2, 2, 3, 3):
            selected = choose(request)
            out.extend(pack("<i", selected))
            for folder in (b"", b"tex1\\", b"tex2\\"):
                for group, (_, materials) in enumerate(groups):
                    for m in materials:
                        first, primitives, base, size = unpack_from("<HHII", m)
                        if not (m[20] == selected and m[13] and primitives and size):
                            continue
                        key = folder + self.string(m[39:71]).lower() + b".dds"
                        texture = names.index(key) if key in names else -1
                        cull = {0: 0, 2: 0x900}.get(m[16], 0x901)
                        out.extend(
                            pack(
                                "<8i",
                                group,
                                5 + m[22],
                                base,
                                size,
                                first,
                                primitives,
                                cull,
                                texture,
                            )
                        )
                        self.counts["draws"] += 1
        # An explicit override is consumed once, even with automatic detail disabled.
        out.extend(pack("<2i", choose(3), 0))
        return out

    def check(self):
        count = self.count("groups", 1, 5)
        groups = [self.group() for _ in range(count)]
        bones, cloth = self.rig(), self.cloth()
        textures, names = self.textures()
        self.require(len(self.data) - self.pos < SECTOR, "trailing bytes")
        expected = bytearray(pack("<I", count))
        for group, materials in groups:
            expected.extend(group)
            for material in materials:
                expected.extend(material)
                texture = self.string(material[39:71]).lower() + b".dds"
                for folder in (b"", b"tex1\\", b"tex2\\"):
                    key = folder + texture
                    expected.extend(
                        pack("<i", names.index(key) if key in names else -1)
                    )
        expected.extend(bones)
        expected.extend(cloth)
        expected.extend(textures)
        expected.extend(pack("<I", self.pos))
        expected.extend(self.draws(groups, names))
        actual = subprocess.check_output(
            [".build/test-mesh", str(len(self.data))], input=self.data, timeout=20
        )
        if expected != actual:
            first = next(
                (
                    i
                    for i, pair in enumerate(zip(expected, actual))
                    if pair[0] != pair[1]
                ),
                min(len(actual), len(expected)),
            )
            raise ValueError(f"{self.name} mesh output differs at byte {first:#x}")
        return self.counts
