from struct import pack
import subprocess
import unittest

from check_mesh import JOINTS, MeshReader


def example():
    # Three triangles' worth of vertices with two vacant key slots.
    data = bytearray(pack("<2I", 1, 9))
    for i in range(9):
        data.extend(pack("<11f4H", i, *range(10), 0, 1, 0xFFFF, 2))
    data.extend(pack("<I3HI", 3, 2, 0, 1, 1))
    material = bytearray(76)
    material[2] = 1
    material[8] = 3
    material[14] = 1
    material[23:27] = b"Eyes"
    material[39:42] = b"eye"
    material[72] = 0b10101
    data.extend(material)
    data.extend(pack("<I", len(JOINTS)))
    for i, name in enumerate(JOINTS):
        parent = b"WORLD" if not i else JOINTS[i - 1]
        child = i + 1 if i + 1 < len(JOINTS) else -1
        data.extend(pack("<32s32s192x4i", name, parent, i - 1, child, -1, i))
    data.extend(pack("<3I", 0, 8, 2))
    for name in (b"tex2\\Eye.dds", b"EYE.DDS"):
        data.extend(pack("<I32s", 4, name))
    data.extend(b"DDS DDS ")
    return data


class MeshTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        subprocess.run(["bash", "tools/tests/mesh.sh"], check=True)

    def test_sparse_keys(self):
        result = MeshReader("example", example()).check()
        self.assertEqual(result["vertices"], 9)
        self.assertEqual(result["animated"], 1)
        self.assertEqual(result["textures"], 2)
        self.assertEqual(result["draws"], 24)

    def test_preflight(self):
        data = example()
        data[4] = 8
        for malformed in (data, example()[:-1], pack("<I", 6)):
            with self.assertRaises(ValueError):
                MeshReader("invalid", malformed).check()
