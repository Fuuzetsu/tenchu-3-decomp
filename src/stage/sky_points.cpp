#include "linkage.h"
#include "sky_mesh.h"

extern "C" float cosf(float angle);
extern "C" float sinf(float angle);

DATA_SECTION Vec4 skyPoints[SkyVertexCapacity] = {};
DATA_SECTION short skyIndices[SkyVertexCapacity] = {};
DATA_SECTION TexturedPoint skyVertices[SkyVertexCapacity] = {};
DATA_SECTION int skyPointCount = 0;
DATA_SECTION int skyFaceCount = 0;
DATA_SECTION int skyBandCount = 0;
DATA_SECTION int skyCapCount = 0;

int skySubdivisions(int col, int row)
{
    if (col >= 3 && col < 5 && row >= 3 && row < 5)
        return 4;
    if (col >= 2 && col < 6 && row >= 2 && row < 6)
        return 4;
    if (col >= 1 && col < 7 && row >= 1 && row < 7)
        return 2;
    return 1;
}

void skyGridPoint(Vec4 *point, int size, float height, int col, int row)
{
    float angle = wrapAngle((180.0f - 180.0f / size * col) * 0.017453292f);
    point->x = cosf(angle) * 400.0f;
    point->y = (400.0f * height) * sinf(angle);
    angle = wrapAngle((180.0f - 180.0f / size * row) * 0.017453292f);
    point->z = cosf(angle) * 400.0f;
    point->y *= -sinf(angle);
    point->w = 1.0f;
}

void indexSkyPoint(const Vec4 *point, int slot, int *count)
{
    int i;
    for (i = 0; i < *count; ++i) {
        if (skyPoints[i].x == point->x && skyPoints[i].y == point->y && skyPoints[i].z == point->z) {
            skyIndices[slot] = (short)i;
            return;
        }
    }
    copyVector(&skyPoints[i], point);
    skyIndices[slot] = (short)i;
    ++*count;
}

#define SKY_VERTEX(source) \
    skyVertices[cursor].x = skyPoints[source].x; \
    skyVertices[cursor].y = -skyPoints[source].y; \
    skyVertices[cursor].z = skyPoints[source].z; \
    ++cursor

void expandSkyGrid(int count)
{
    int cursor = 0;
    int face;
    for (face = 0; face < skyFaceCount; ++face) {
        SKY_VERTEX(skyIndices[cursor]);
        SKY_VERTEX(skyIndices[cursor]);
        SKY_VERTEX(skyIndices[cursor + 1]);
        SKY_VERTEX(skyIndices[cursor - 1]);
    }
    skyReady = 1;
}

void expandSkyRings(int count)
{
    int cursor = 0;
    int row, k, adjacent, face;
    for (row = 0; row < 8; ++row) {
        for (k = 0; k < 20; ++k) {
            adjacent = k + 1 == 20 ? 0 : k + 1;
            face = cursor / 4;
            SKY_VERTEX((row + 1) * 20 + k);
            SKY_VERTEX((row + 1) * 20 + adjacent);
            SKY_VERTEX(row * 20 + adjacent);
            SKY_VERTEX(row * 20 + k);
        }
    }
    skyBandCount = cursor / 4;
    for (k = 0; k < 20; ++k) {
        adjacent = (k + 1) % 20;
        SKY_VERTEX(180);
        SKY_VERTEX(160 + k);
        SKY_VERTEX(160 + adjacent);
    }
    skyCapCount = (cursor - skyBandCount * 4) / 3;
    skyReady = 1;
}

#undef SKY_VERTEX
