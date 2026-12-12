"""Cross-check the map loader's requests and the grids used by collision and AI."""

from io import BytesIO
from struct import pack, unpack_from
import subprocess


def require(ok, detail):
    if not ok:
        raise ValueError(detail)


def height_grid(data):
    magic, version, width, depth, reserved = unpack_from("<4s4H", data)
    require((magic, version, reserved) == (b"THIT", 1, 0), "Height map signature")
    scale_x, scale_y, scale_z, spacing = unpack_from("<4f", data, 12)
    require(
        scale_x == scale_y == scale_z == 100 and spacing in (20, 25, 45),
        "Height map scale",
    )
    vertices = (width + 1) * (depth + 1)
    material = (64 + 4 * vertices + 15) & ~15
    require(
        unpack_from("<6i", data, 40) == (-1, -1, 64, material, -1, -1), "THIT planes"
    )
    require(len(data) == (material + vertices + 2047) & ~2047, "THIT length")
    return width * depth


def area_grid(data):
    width, step, depth, size, layers, _, _, reserved = unpack_from("<7fi", data)
    require(step > 0 and layers in (1, 2, 3, 4) and reserved == -1, "Area layers")
    require(
        size in (50, 100) and not width % size and not depth % size,
        "Area grid dimensions",
    )
    cells = int(width / size) * int(-depth / size)
    stride = (cells + 15) & ~15
    offsets = tuple(48 + i * stride if i < layers else -1 for i in range(4))
    require(
        unpack_from("<4i", data, 32) == offsets and len(data) == 48 + layers * stride,
        "Area offsets",
    )
    return int(layers) * cells


def check_maps(disc):
    image = disc.image
    requests = BytesIO()
    heights = {}
    areas = {}

    def pointer(address):
        return unpack_from("<I", image.read(address, 4))[0]

    def submit(address, start, size, capacity, is_height):
        name = image.read(pointer(address), 40).split(b"\0")[0]
        require(name.startswith(b"\\STG\\") and name.endswith(b";1"), "Stage path")
        path = name[1:-2].decode("ascii").replace("\\", "/")
        sector, length = disc.locate("media/k2/" + path)
        require(0 <= start < start + size <= length and size <= capacity, path)
        disc.stream.seek(sector * 2048 + start)
        data = disc.stream.read(size)
        require(len(data) == size, path)
        if is_height:
            heights[path, start] = height_grid(data)
        else:
            areas[path, start] = area_grid(data)
        requests.write(pack("<40s3i", name, start, size, capacity))
        requests.write(data)

    for stage in range(31):
        height_count = image.read(0x4C0AF8 + stage, 1)[0]
        area_count = image.read(0x4C09DC + stage, 1)[0]
        height_blocks, *layouts = unpack_from(
            "<I4b", image.read(0x4C0A00 + 8 * stage, 8)
        )
        area_blocks = pointer(0x4C0960 + 4 * stage)
        if stage in (19, 27):
            require(
                not (height_blocks or area_blocks or height_count or area_count),
                "Unused slot",
            )
            continue
        for layout in (0, 2) if stage == 0 else (0,):
            for i in range(height_count):
                address = height_blocks + 12 * (layouts[layout] + i)
                offset, size, capacity = unpack_from("<3I", image.read(address, 12))
                submit(0x4C08E0 + 4 * stage, offset, size, capacity, True)
            if stage in (29, 30):
                require(not pointer(0x4C0860 + 4 * stage), "Bonus stage area path")
                continue
            for i in range(area_count):
                offset, size = unpack_from("<2I", image.read(area_blocks + 8 * i, 8))
                submit(0x4C0860 + 4 * stage, offset, size, size, False)
            if stage == 0 and layout == 0:
                for j in range(4):
                    count, block = unpack_from("<2I", image.read(0x4B5AA4 + 8 * j, 8))
                    offset, size, slot = unpack_from("<3I", image.read(block, 12))
                    require(count == 1 and slot == 3, "Stage 0 height change")
                    submit(
                        0x4C08E0,
                        offset,
                        size,
                        pointer(height_blocks + slot * 12 + 8),
                        True,
                    )
    require(len(heights) == 32 and len(areas) == 55, "Distinct stage maps")
    subprocess.run(["bash", "tools/tests/maps.sh"], check=True)
    subprocess.run([".build/test-maps", "disc"], input=requests.getvalue(), check=True)
    print(
        f"{len(heights)} height maps with {sum(heights.values()):,} cells and "
        f"{len(areas)} area maps with {sum(areas.values()):,} cells verified"
    )
