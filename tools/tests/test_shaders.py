"""Evaluate assembled model programs on finite synthetic inputs.

This checks arithmetic and register flow. It doesn't attempt GPU precision,
saturation, exceptional operands or rasterization.
"""

from math import sqrt
from pathlib import Path
import unittest

from vertex_shader import assemble


def vector_op(op, a, b, c):
    if op in (1, 13):
        return a
    if op == 2:
        return [x * y for x, y in zip(a, b)]
    if op == 3:
        return [x + z for x, z in zip(a, c)]
    if op == 4:
        return [x * y + z for x, y, z in zip(a, b, c)]
    if op in (5, 6, 7):
        dot = sum(x * y for x, y in zip(a[:3], b))
        return [dot + (0, b[3], a[3] * b[3])[op - 5]] * 4
    if op == 9:
        return [min(x, y) for x, y in zip(a, b)]
    if op == 11:
        return [int(x < y) for x, y in zip(a, b)]
    if op == 12:
        return [int(x >= y) for x, y in zip(a, b)]
    raise ValueError(op)


def scalar_op(op, c):
    if op == 1:
        return c
    if op in (2, 3):
        return [1 / c[0]] * 4
    if op == 4:
        return [1 / sqrt(abs(c[0]))] * 4
    if op == 7:
        return [1, max(0, c[0]), max(0, c[1]) ** c[3] if c[0] > 0 else 0, 1]
    raise ValueError(op)


def evaluate(name, v, constants):
    words = assemble(Path(f"src/model/shaders/{name}.vsh").read_text())
    registers = [[0] * 4 for _ in range(13)]
    outputs = [[0, 0, 0, 1] for _ in range(16)]
    registers[12] = outputs[0]
    address = 0

    def read(port):
        selector = port & 3
        if selector == 1:
            source = registers[port >> 2 & 15]
        elif selector == 2:
            source = v[vertex]
        else:
            assert selector == 3
            source = constants[constant]
        sign = -1 if port & 0x4000 else 1
        return [sign * source[(port >> shift) & 3] for shift in (12, 10, 8, 6)]

    def write(target, mask, values):
        for k in range(4):
            if mask & (8 >> k):
                target[k] = values[k]

    for i in range(1, len(words), 4):
        zero, high, middle, low = words[i : i + 4]
        assert not zero and bool(low & 1) == (i + 4 == len(words))
        vertex = high >> 9 & 15
        constant = (high >> 13 & 255) - 96 + (address if low & 2 else 0)
        mac, ilu = high >> 21 & 15, high >> 25 & 7
        ports = ((high & 511) << 36) | (middle << 4) | (low >> 28)
        a, b, c = [read((ports >> shift) & 0x7FFF) for shift in (30, 15, 0)]
        # Read both operations before writing either result.
        vector = vector_op(mac, a, b, c) if mac else None
        scalar = scalar_op(ilu, c) if ilu else None
        temp = low >> 20 & 15
        if mac == 13:
            address = int(a[0])
        write(registers[temp], low >> 24, vector)
        write(registers[1 if mac else temp], low >> 16, scalar)
        if low & 0x800:
            write(outputs[low >> 3 & 15], low >> 12, scalar if low & 4 else vector)
    return outputs


class ShaderTest(unittest.TestCase):
    def setUp(self):
        self.v = [
            (1, 2, 3, 1),
            (0, 0, 1, 1),
            (0.25, 0.75, 0, 1),
            (30, 33, 0, 36),
            (0.75, 0.25, 0, 1),
            (9, 2, 3, 1),
            (0, 0, 1, 1),
            (0.75, 0.25, 0, 1),
        ]
        self.c = {
            -38: (2, 2, 2, 1),
            -37: (0, 0, 0, 0),
            0: (1, 0, 0, 0),
            1: (0, 1, 0, 0),
            2: (0, 0, 1, 0),
            3: (0, 0, 0, 2),
            4: (0, 0.5, 1, 1),
            5: (0.1, 0.2, 0.3, 0.4),
            7: (1, 0, 0, 1),
            9: (0, 1, 0, 1),
            11: (0, 0, 1, 1),
            16: (27, 30, 0, 0),
            17: (0.75, 0.25, 0, 0),
        }
        for offset, x in ((27, 16), (30, 4), (33, 8), (36, 12)):
            self.c[offset] = (1, 0, 0, x)
            self.c[offset + 1] = (0, 1, 0, 0)
            self.c[offset + 2] = (0, 0, 1, 0)

    def lit(self, name, x, lights=3):
        self.c[6] = (x, 2, 23, 0.5)
        for k in (8, 10, 12):
            self.c[k] = (x, 2, 13, 20)
        out = evaluate(name, self.v, self.c)
        self.assertEqual(out[0], [x, 2, 3, 2])
        # Axial lights at half range contribute a quarter of their color.
        for k in range(3):
            self.assertAlmostEqual(
                out[3][k], self.c[5][k] + (0.25 if k < lights else 0)
            )
            self.assertAlmostEqual(out[4][k], 0.25)
        self.assertEqual(out[3][3], self.c[5][3])
        return out

    def test_skin_and_pose(self):
        for name in ("actor", "pose"):
            self.assertEqual(self.lit(name, 6)[9], list(self.v[2]))
        # Pose redirects to the fourth offset when any tested joint is in [27,30).
        self.v[3] = (30, 27, 0, 36)
        self.lit("pose", 13)
        out = evaluate("distant", self.v, self.c)
        self.assertEqual(out[0], [8, 2, 3, 2])
        self.assertEqual(out[3], list(self.c[5]))

    def test_keys_and_props(self):
        out = self.lit("key_blend", 7)
        self.assertEqual(out[9][:2], [0.375, 0.625])
        self.lit("legacy", 1, 2)
        self.c[17] = (0.125, 0, 0, 0)
        out = self.lit("highlight", 1)
        self.assertEqual(out[10][:2], [0.375, 0.75])
        self.c[17] = (0.5, 1, 0.25, 0.5)
        self.v[1] = (1, 0.5, 1, 0.5)
        out = evaluate("vertex_color", self.v, self.c)
        self.assertEqual(out[3], [0.5, 0.5, 0.25, 0.25])

    def test_shadow_and_capture(self):
        self.c.update({4: (0, 0.5, 1, 400), 5: (0, 0, -1, 0), 6: (0, 0, 0, 0)})
        self.assertEqual(evaluate("shadow", self.v, self.c)[0], [6, 2, -397, 2])
        self.c[5] = (0, 0, 1, 0)
        self.assertEqual(evaluate("shadow", self.v, self.c)[0], [6, 2, 3, 2])
        self.c.update(
            {
                4: (1, 0, 0, 0),
                5: (0, 1, 0, 0),
                6: (0, 0, 1, 0),
                11: (1, 0.5, 0, 2),
                12: (1, 1, 0, 0),
                13: (640, 480, 1, 1),
                14: (1, 1, 1, 1),
            }
        )
        self.v[1] = (1, 0, 0, 1)
        out = evaluate("camouflage", self.v, self.c)
        self.assertEqual(out[9][:2], [1279, 0])
        self.assertEqual(out[3], [1, 1, 1, 1])

    def test_invalid_slots(self):
        for text in (
            "",
            "mul r1, v0, v1",
            "dp3 r1, c2, c3",
            "arl r2, v3.x",
            "mov oD0, r1 | imov oT0, r2",
            "mad r3, v0, r2, r1 | rsq r1, r2",
            "mul r5, r4, r2 | rcp r3.x, c4.z",
            "mov r2, c96",
        ):
            with self.subTest(source=text), self.assertRaises(ValueError):
                assemble(text)
