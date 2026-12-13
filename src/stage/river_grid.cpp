#include "stage26_river.h"

// The builders assign X, Y and Z only. The renderer supplies W when
// transforming a corner, so the fourth stored component is unused.
#define RIVER_UV(quad, left, top, width, height) \
    quad->uv[0].u = quad->uv[2].u = (short)(left << 4); \
    quad->uv[1].u = quad->uv[3].u = (short)((left + width) << 4); \
    quad->uv[0].v = quad->uv[1].v = (short)(top << 4); \
    quad->uv[2].v = quad->uv[3].v = (short)((top + height) << 4)

void initFallWater(void *data)
{
    unsigned color;
    int u, z;
    FallWater *fall = (FallWater *)data;
    RiverCell *tile;
    Vec4 source;
    fall->grid.pointCount = 0;
    fall->grid.cellCount = 0;
    source.x = 5900;
    source.z = -6550;
    {
        Vec4 position;
        int v, column;
        position.y = 14080;
        position.z = source.z;
        for (z = 0; z < 19; ++z) {
            position.x = source.x;
            if (z % 2)
                position.x -= 30;
            for (column = 0; column < 19; ++column) {
                assignVector(&fall->grid.points[z * 19 + column], &position);
                position.x += 3000.0f / 18;
                ++fall->grid.pointCount;
            }
            position.z += 3000.0f / 18;
        }
        for (z = 0; z < 18; ++z) {
            v = (z * 28) % 256;
            color = 0x879bb9b9;
            for (column = 0; column < 18; ++column) {
                tile = &fall->grid.cells[fall->grid.cellCount];
                u = (column * 28) % 256;
                RIVER_UV(tile, u, v, 28, 28);
                tile->vertex[0].color = tile->vertex[1].color =
                    tile->vertex[2].color = tile->vertex[3].color = color;
                tile->texture = 328;
                ++fall->grid.cellCount;
            }
        }
    }
}

void initStage26River(void *data)
{
    unsigned firstTint, bottomTint;
    int uStart, i;
    Stage26River *mesh = (Stage26River *)data;
    RiverCell *cell;
    mesh->grid.pointCount = 0;
    mesh->grid.cellCount = 0;
    {
        Vec4 first, next;
        int textureV, j;
        unsigned char cellAlpha;
        first.x = 8300;
        first.z = -10830;
        next.y = -70;
        next.z = first.z;
        for (i = 0; i < 23; ++i) {
            next.x = first.x;
            if (i % 2)
                next.x -= 15;
            for (j = 0; j < 9; ++j) {
                assignVector(&mesh->grid.points[i * 9 + j], &next);
                next.x += 142.5f;
                ++mesh->grid.pointCount;
            }
            next.z += 2900.0f / 22;
        }
        cellAlpha = 64;
        firstTint = (unsigned(cellAlpha) << 24) | 0x808080;
        bottomTint = (unsigned(cellAlpha) << 24) | 0x808080;
        for (i = 0; i < 22; ++i) {
            textureV = (i * 162) % 256;
            for (j = 0; j < 8; ++j) {
                cell = &mesh->grid.cells[mesh->grid.cellCount];
                uStart = (j * 256) % 256;
                RIVER_UV(cell, uStart, textureV, 256, 162);
                cell->vertex[0].color = cell->vertex[1].color = firstTint;
                cell->vertex[2].color = cell->vertex[3].color = bottomTint;
                cell->texture = 328;
                ++mesh->grid.cellCount;
            }
            if (i > 19) {
                firstTint = bottomTint;
                cellAlpha -= 64;
                bottomTint = (unsigned(cellAlpha) << 24) | 0x808080;
            }
        }
    }
}

void initRiverEdge(void *data)
{
    unsigned firstTint, bottomTint;
    int uStart, i;
    RiverEdge *mesh = (RiverEdge *)data;
    Vec4 staggered;
    RiverCell *cell;
    mesh->grid.pointCount = 0;
    mesh->grid.cellCount = 0;
    {
        Vec4 first, next;
        int textureV, j;
        unsigned char cellAlpha;
        first.x = 8300;
        first.z = -8030;
        next.y = -65;
        next.z = first.z;
        for (i = 0; i < 5; ++i) {
            next.x = first.x;
            if (i % 2)
                next.x -= 15;
            for (j = 0; j < 9; ++j) {
                copyVector(&staggered, &next);
                if (j % 2)
                    staggered.z += 50;
                assignVector(&mesh->grid.points[i * 9 + j], &staggered);
                next.x += 142.5f;
                ++mesh->grid.pointCount;
            }
            next.z += 150;
        }
        cellAlpha = 0;
        firstTint = 0xa0ffff;
        bottomTint = 0xa0ffff;
        for (i = 0; i < 4; ++i) {
            textureV = (i * 256) % 256;
            for (j = 0; j < 8; ++j) {
                cell = &mesh->grid.cells[mesh->grid.cellCount];
                uStart = (j * 256) % 256;
                RIVER_UV(cell, uStart, textureV, 256, 256);
                cell->vertex[0].color = cell->vertex[1].color = firstTint;
                cell->vertex[2].color = cell->vertex[3].color = bottomTint;
                cell->texture = 328;
                ++mesh->grid.cellCount;
            }
            firstTint = bottomTint;
            cellAlpha += 41;
            bottomTint = (unsigned(cellAlpha) << 24) | 0xa0ffff;
        }
    }
}

void initRiverLip(void *data)
{
    unsigned firstTint, bottomTint;
    int uStart, i;
    RiverLip *mesh = (RiverLip *)data;
    Vec4 staggered;
    RiverCell *cell;
    mesh->grid.pointCount = 0;
    mesh->grid.cellCount = 0;
    {
        Vec4 first, next;
        int textureV, j;
        unsigned char cellAlpha;
        first.x = 8300;
        first.z = -7630;
        next.y = -75;
        next.z = first.z;
        for (i = 0; i < 2; ++i) {
            next.x = first.x;
            for (j = 0; j < 7; ++j) {
                copyVector(&staggered, &next);
                if (j % 2)
                    staggered.z += 50;
                assignVector(&mesh->grid.points[i * 7 + j], &staggered);
                next.x += 116.666664f;
                ++mesh->grid.pointCount;
            }
            next.z += 200;
        }
        cellAlpha = 0;
        firstTint = (unsigned(cellAlpha) << 24) | 0xd2f5ff;
        cellAlpha += 255;
        bottomTint = (unsigned(cellAlpha) << 24) | 0xd2f5ff;
        for (i = 0; i < 1; ++i) {
            textureV = (i * 256) % 256;
            for (j = 0; j < 6; ++j) {
                cell = &mesh->grid.cells[mesh->grid.cellCount];
                uStart = (j * 85) % 256;
                RIVER_UV(cell, uStart, textureV, 85, 170);
                cell->vertex[0].color = cell->vertex[1].color = firstTint;
                cell->vertex[2].color = cell->vertex[3].color = bottomTint;
                cell->texture = 328;
                ++mesh->grid.cellCount;
            }
            firstTint = bottomTint;
            cellAlpha += 255;
            bottomTint = (unsigned(cellAlpha) << 24) | 0xd2f5ff;
        }
    }
}
