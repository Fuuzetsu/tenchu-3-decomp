#include "linkage.h"
#include "sky_mesh.h"

DATA_SECTION int skyLayer = 0;

int splitSkyCell(const Vec4 *corners, int slot, int *count, int divisions)
{
    struct {
        Vec4 cell[4];
        int written;
        float stepZ, stepX, nearSlope, farSlope, rise;
        int row;
        float slope;
    } s;
    s.stepX = (corners[1].x - corners[0].x) / divisions;
    s.stepZ = (corners[2].z - corners[0].z) / divisions;
    s.nearSlope = (corners[1].y - corners[0].y) / divisions;
    s.farSlope = (corners[3].y - corners[2].y) / divisions;
    s.rise = corners[2].y - corners[0].y;
    s.written = 0;
    s.cell[0].w = s.cell[1].w = s.cell[2].w = s.cell[3].w = 1.0f;
    s.cell[0].z = s.cell[1].z = corners[0].z;
    s.cell[2].z = s.cell[3].z = corners[0].z + s.stepZ;
    for (s.row = 0; s.row < divisions; ++s.row) {
        int col;
        if (s.row == divisions - 1)
            s.cell[2].z = s.cell[3].z = corners[2].z;
        s.cell[0].x = s.cell[2].x = corners[0].x;
        s.cell[1].x = s.cell[3].x = corners[0].x + s.stepX;
        for (col = 0; col < divisions; ++col) {
            if (col == divisions - 1)
                s.cell[1].x = s.cell[3].x = corners[1].x;
            s.slope = (col * s.farSlope + s.rise - col * s.nearSlope) / divisions;
            s.cell[0].y = col * s.nearSlope + corners[0].y + s.row * s.slope;
            s.cell[2].y = s.cell[0].y + s.slope;
            s.slope = ((col + 1) * s.farSlope + s.rise - (col + 1) * s.nearSlope) / divisions;
            s.cell[1].y = (col + 1) * s.nearSlope + corners[0].y + s.row * s.slope;
            s.cell[3].y = s.cell[1].y + s.slope;
            indexSkyPoint(&s.cell[0], slot, count);
            indexSkyPoint(&s.cell[1], slot + 1, count);
            indexSkyPoint(&s.cell[2], slot + 2, count);
            indexSkyPoint(&s.cell[3], slot + 3, count);
            slot += 4;
            s.written += 4;
            s.cell[0].x += s.stepX;
            s.cell[1].x += s.stepX;
            s.cell[2].x += s.stepX;
            s.cell[3].x += s.stepX;
        }
        s.cell[0].z += s.stepZ;
        s.cell[1].z += s.stepZ;
        s.cell[2].z += s.stepZ;
        s.cell[3].z += s.stepZ;
    }
    return s.written;
}

#define CORNER(n) skyVertices[(skyFaceCount + s.quads) * 4 + n]

int mapSkyCell(int layer, int u, int v, int width, int height, int divisions)
{
    struct {
        int left, stepU, stepV, top, row, quads;
    } s;
    s.stepU = width / divisions;
    s.stepV = height / divisions;
    s.quads = 0;
    s.top = v;
    for (s.row = 0; s.row < divisions; ++s.row) {
        int col;
        s.left = u;
        for (col = 0; col < divisions; ++col) {
            CORNER(0).u = CORNER(3).u = s.left / 256.0f;
            CORNER(1).u = CORNER(2).u = (s.left + s.stepU) / 256.0f;
            CORNER(0).v = CORNER(1).v = s.top / 256.0f;
            CORNER(2).v = CORNER(3).v = (s.top + s.stepV) / 256.0f;
            ++s.quads;
            s.left += s.stepU;
        }
        s.top += s.stepV;
    }
    return s.quads;
}

#undef CORNER

#define SKY_CELL_WIDTH (skyPresets[skyIndex].repeatU * 256 / SkyGridSize)
#define SKY_CELL_HEIGHT (skyPresets[skyIndex].repeatV * 256 / SkyGridSize)
#define SKY_CORNER_COLOR(i, x, y) \
    skyGridColor(SkyGridSize, &s.colors[i], skyPresets[skyIndex].innerColor, skyPresets[skyIndex].outerColor, x, y)

void buildSkyGrid()
{
    struct {
        Vec4 corners[4];
        int padding;
        int v, divisions, written, count, row, quads, u;
        unsigned colors[4];
    } s;
    skyPointCount = 0;
    skyLayer = 0;
    skyFaceCount = 0;
    s.count = 0;
    for (s.row = 0; s.row < SkyGridSize; ++s.row) {
        int col;
        s.v = SKY_CELL_HEIGHT * s.row % 256;
        for (col = 0; col < SkyGridSize; ++col) {
            s.u = SKY_CELL_WIDTH * col % 256;
            skyGridPoint(&s.corners[0], SkyGridSize, 0.22f, col, s.row);
            skyGridPoint(&s.corners[1], SkyGridSize, 0.22f, col + 1, s.row);
            skyGridPoint(&s.corners[2], SkyGridSize, 0.22f, col, s.row + 1);
            skyGridPoint(&s.corners[3], SkyGridSize, 0.22f, col + 1, s.row + 1);
            s.divisions = skySubdivisions(col, s.row);
            s.written = splitSkyCell(s.corners, s.count, &skyPointCount, s.divisions);
            s.quads = mapSkyCell(0, s.u, s.v, SKY_CELL_WIDTH, SKY_CELL_HEIGHT, s.divisions);
            SKY_CORNER_COLOR(0, col, s.row);
            SKY_CORNER_COLOR(1, col + 1, s.row);
            SKY_CORNER_COLOR(2, col, s.row + 1);
            SKY_CORNER_COLOR(3, col + 1, s.row + 1);
            shadeSkyCell(0, s.colors, s.divisions);
            skyFaceCount += s.quads;
            s.count += s.written;
        }
    }
    expandSkyGrid(s.count);
}

#undef SKY_CORNER_COLOR
#undef SKY_CELL_HEIGHT
#undef SKY_CELL_WIDTH
