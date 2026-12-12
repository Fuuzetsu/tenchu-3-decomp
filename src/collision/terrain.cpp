#include "terrain.h"
#include "light_patch.h"
#include "linkage.h"

DATA_SECTION HeightMap *(*findHeightMap)(Vec4 *position) = 0;

int pointPlaneSide(const Vec4 *point, const Vec4 *origin, const Vec4 *normal)
{
    Vec4 direction;
    float projection;
    subtractVector(&direction, origin, point);
    projection = dotXYZ(&direction, normal);
    if (projection < -0.001f)
        return InFrontOfPlane;
    if (projection > 0.001f)
        return BehindPlane;
    return OnPlane;
}

// The game repeats this lookup in each query. The stage callback can
// adjust the supplied copy of the position before grid conversion.
#define FIND_CELL(noMap, missing)                                                 \
    s.map = 0;                                                                    \
    copyVector(&s.local, position);                                               \
    if (findHeightMap)                                                            \
        s.map = findHeightMap(&s.local);                                          \
    if (!s.map)                                                                   \
        return noMap;                                                             \
    s.local.x -= s.map->origin.x;                                                 \
    s.local.z -= s.map->origin.z;                                                 \
    s.offset = s.map->heightOffset;                                               \
    s.heights = (float *)((unsigned char *)s.map + s.offset);                     \
    s.grid.x = s.local.x / s.map->spacing;                                        \
    s.grid.z = -(s.local.z / s.map->spacing);                                     \
    s.cell.x = truncateFloat(s.grid.x);                                           \
    s.cell.z = truncateFloat(s.grid.z);                                           \
    if (s.cell.x < 0 || s.cell.x >= s.map->width)                                 \
        return missing;                                                           \
    if (s.cell.z < 0 || s.cell.z >= s.map->depth)                                 \
        return missing

// Only XYZ are needed until projection. W temporarily holds max height,
// min height and their difference in the first three vertices.
#define INTERPOLATE_HEIGHT(index)                                                 \
    index = (s.map->width + 1) * s.cell.z;                                        \
    index += s.cell.x;                                                            \
    floatVector(&s.grid, &s.cell);                                                \
    s.a.x = s.grid.x * s.map->spacing;                                            \
    s.a.y = s.heights[index];                                                     \
    s.a.z = s.grid.z * s.map->spacing;                                            \
    ++index;                                                                      \
    s.b.x = s.a.x + s.map->spacing;                                               \
    s.b.y = s.heights[index];                                                     \
    s.b.z = s.a.z;                                                                \
    index = (s.cell.z + 1) * (s.map->width + 1);                                  \
    index += s.cell.x;                                                            \
    s.c.x = s.a.x;                                                                \
    s.c.y = s.heights[index];                                                     \
    s.c.z = s.a.z + s.map->spacing;                                               \
    s.b.w = s.a.w = s.a.y;                                                        \
    if (s.b.y > s.a.w) s.a.w = s.b.y;                                             \
    if (s.c.y > s.a.w) s.a.w = s.c.y;                                             \
    if (s.b.w > s.b.y) s.b.w = s.b.y;                                             \
    if (s.b.w > s.c.y) s.b.w = s.c.y;                                             \
    s.c.w = s.a.w - s.b.w;                                                        \
    if (s.c.w >= 100.0f)                                                          \
        return s.a.w;                                                             \
    s.a.z *= -1.0f;                                                               \
    s.b.z *= -1.0f;                                                               \
    s.c.z *= -1.0f;                                                               \
    s.a.w = s.b.w = s.c.w = 1.0f;                                                 \
    copyVector(&s.grid, &s.local);                                                \
    projectHeight(&s.grid, &s.a, &s.b, &s.c)

float terrainHeight(const Vec4 *position)
{
    struct {
        int index;
        Vec4 grid;
        IntVec4 cell;
        float *heights;
        int offset;
        Vec4 c;
        HeightMap *map;
        Vec4 b, local, a;
    } s;
    FIND_CELL(1.0f, 1.0f);
    INTERPOLATE_HEIGHT(s.index);
    return s.grid.y;
}

float terrainMaterialHeight(const Vec4 *position, unsigned char *material)
{
    struct {
        Vec4 grid;
        IntVec4 cell;
        float *heights;
        unsigned char *materials;
        HeightMap *map;
        int offset;
        Vec4 c, b, local, a;
    } s;
    s.heights = 0;
    s.materials = 0;
    FIND_CELL(100.0f, 1.0f);
    {
        int index;
        INTERPOLATE_HEIGHT(index);
        if (s.grid.y == 1.0f)
            return 1.0f;
        // Use the third corner. Early returns above leave the material alone.
        s.a.y = s.heights[index];
        s.offset = s.map->materialOffset;
        s.materials = (unsigned char *)s.map + s.offset;
        *material = s.materials[index];
    }
    return s.grid.y;
}

#define READ_TRIANGLE(index, first, second, third)                                \
    index = (s.map->width + 1) * s.cell.z;                                        \
    index += s.cell.x;                                                            \
    floatVector(&s.grid, &s.cell);                                                \
    (first).x = s.grid.x * s.map->spacing;                                        \
    (first).y = s.heights[index];                                                 \
    (first).z = -(s.grid.z * s.map->spacing);                                     \
    (first).x += s.map->origin.x;                                                 \
    (first).z += s.map->origin.z;                                                 \
    ++index;                                                                      \
    (second).x = (first).x + s.map->spacing;                                      \
    (second).y = s.heights[index];                                                \
    (second).z = (first).z;                                                       \
    index = (s.cell.z + 1) * (s.map->width + 1);                                  \
    index += s.cell.x;                                                            \
    (third).x = (first).x;                                                        \
    (third).y = s.heights[index];                                                 \
    (third).z = (first).z - s.map->spacing

int terrainTriangleSide(const Vec4 *position, Vec4 *a, Vec4 *b, Vec4 *c, int *side)
{
    struct {
        int index;
        Vec4 grid;
        IntVec4 cell;
        Vec4 ac;
        float *heights;
        int offset;
        HeightMap *map;
        Vec4 sample, normal, ab, local;
    } s;
    FIND_CELL(0, 0);
    READ_TRIANGLE(s.index, *a, *b, *c);
    subtractVector(&s.ab, b, a);
    subtractVector(&s.ac, c, a);
    crossXYZ(&s.normal, &s.ab, &s.ac);
    normalizeXYZ(&s.normal);
    s.normal.w = 0.0f;
    subtractPosition(&s.sample, position, &s.normal);
    *side = pointPlaneSide(&s.sample, a, &s.normal);
    return 1;
}

int terrainTriangle(const Vec4 *position, Vec4 *a, Vec4 *b, Vec4 *c)
{
    struct {
        int index;
        Vec4 grid;
        IntVec4 cell;
        float *heights;
        int offset;
        HeightMap *map;
        Vec4 local;
    } s;
    FIND_CELL(0, 0);
    READ_TRIANGLE(s.index, *a, *b, *c);
    return 1;
}

int terrainQuadMaterial(const Vec4 *position, Vec4 *corners, unsigned char *material)
{
    struct {
        Vec4 grid;
        IntVec4 cell;
        float *heights;
        unsigned char *materials;
        int offset;
        HeightMap *map;
        Vec4 local;
    } s;
    FIND_CELL(0, 0);
    {
        int index;
        READ_TRIANGLE(index, corners[0], corners[1], corners[2]);
        ++index;
        corners[3].x = corners[1].x;
        corners[3].y = s.heights[index];
        corners[3].z = corners[2].z;
        if (material) {
            s.offset = s.map->materialOffset;
            s.materials = (unsigned char *)s.map + s.offset;
            *material = s.materials[index];
        }
    }
    return 1;
}

int terrainQuad(const Vec4 *position, Vec4 *corners)
{
    return terrainQuadMaterial(position, corners, 0);
}
