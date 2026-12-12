#include "water.h"

void initWaterGrid(Water *water)
{
    int y, n;
    for (y = 0; y <= 64; ++y) {
        for (n = 0; n <= 64; ++n) {
            water->points[y][n].x = n * 4 - 128.0f;
            water->points[y][n].y = 0.0f;
            water->points[y][n].z = y * -4 + 128.0f;
            water->points[y][n].w = 1.0f;
        }
    }
    for (y = 0; y < 256; ++y)
        water->wave[y] = -sine(y * 3.14159265f / 128.0f);
    for (y = 0; y <= 129; ++y) {
        for (n = 0; n <= 129; ++n)
            water->distances[y][n] = (int)squareRoot((float)((64 - y) * (64 - y) + (64 - n) * (64 - n)));
    }
}

void updateWaterUVs(Water *water)
{
    int y, n;
    for (y = 0; y <= 64; ++y)
        for (n = 0; n <= 64; ++n)
            waterTexcoord(&water->texcoords[y][n], &water->normals[y][n], (float)(n * 4), (float)(y * 4));
}

void waterTexcoord(WaterUV *out, const Vec4 *normal, float baseX, float baseY)
{
    float ratio, x, t;
    if (normal->x == 0.0f)
        x = baseX;
    else {
        ratio = normal->y / normal->x;
        x = 12.0f / ratio + baseX;
    }
    if (normal->z == 0.0f)
        t = baseY;
    else {
        ratio = normal->y / normal->z;
        t = 12.0f / ratio + baseY;
    }
    if (x < 1.0f)
        x = 1.0f;
    if (x > 255.0f)
        x = 255.0f;
    if (t < 1.0f)
        t = 1.0f;
    if (t > 255.0f)
        t = 255.0f;
    out->u = (32.0f + x) / 512.0f;
    out->v = t / 256.0f;
}

void updateWaterNormals(Water *water)
{
    int v, x;
    Vec4 diagonal, edge2, c;
    for (v = 0; v <= 64; ++v) {
        for (x = 0; x <= 64; ++x) {
            water->normals[v][x].x = 0.0f;
            water->normals[v][x].y = -1.0f;
            water->normals[v][x].z = 0.0f;
            water->normals[v][x].w = 1.0f;
        }
    }

    // Each fan shares the center vertex. Alternate the two radii as we
    // walk the perimeter so only one subtraction changes per triangle.
#define RADIUS(edge, row, col) \
    subtractPosition(&edge, &water->points[row][col], &water->points[v][x])
#define ACCUMULATE(row, col) \
    addDisplacement(&water->normals[row][col], &water->normals[row][col], &c)
#define FACE(start, end, dy, dx, sy, sx) \
    crossXYZ(&c, &start, &end);          \
    ACCUMULATE(v, x);                    \
    ACCUMULATE(dy, dx);                  \
    ACCUMULATE(sy, sx)
    for (v = 1; v < 64; v += 2) {
        for (x = 1; x < 64; x += 2) {
            RADIUS(diagonal, v - 1, x - 1);
            RADIUS(edge2, v - 1, x);
            FACE(diagonal, edge2, v - 1, x - 1, v - 1, x);
            RADIUS(diagonal, v - 1, x + 1);
            FACE(edge2, diagonal, v - 1, x + 1, v - 1, x);
            RADIUS(edge2, v, x + 1);
            FACE(diagonal, edge2, v - 1, x + 1, v, x + 1);
            RADIUS(diagonal, v + 1, x + 1);
            FACE(edge2, diagonal, v + 1, x + 1, v, x + 1);
            RADIUS(edge2, v + 1, x);
            FACE(diagonal, edge2, v + 1, x + 1, v + 1, x);
            RADIUS(diagonal, v + 1, x - 1);
            FACE(edge2, diagonal, v + 1, x - 1, v + 1, x);
            RADIUS(edge2, v, x - 1);
            FACE(diagonal, edge2, v + 1, x - 1, v, x - 1);
            RADIUS(diagonal, v - 1, x - 1);
            FACE(edge2, diagonal, v - 1, x - 1, v, x - 1);
        }
    }
#undef FACE
#undef ACCUMULATE
#undef RADIUS
}
