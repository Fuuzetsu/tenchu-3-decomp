#include "collision.h"
#include "terrain.h"

// Walk in 20-unit steps. One version always splits the tile between
// B and C. The other chooses a diagonal using the four heights.
#include "grid_line.inl"
#define CHOOSE_DIAGONAL
#include "grid_line.inl"
#undef CHOOSE_DIAGONAL

// Move the sphere out of the plane through A, B and C. Several samples
// may occupy one map cell. Only the first in the run affects the center.
int clipStageRadius(const Vec4 *position, float radius, const Vec4 *offset, Vec4 *out, int option)
{
    struct {
        Vec4 minimum;
        int row, steps, index;
        Vec4 sample, grid;
        IntVec4 cell;
        Vec4 low;
        float plane;
        Vec4 second;
    } range;
    float distance;
    float *heights;
    struct {
        float denominator;
        Vec4 maximum;
        float facing;
        HeightMap *map;
        int offset;
        Vec4 normal;
        int contacts;
        Vec4 first, high;
        int valid;
        Vec4 center;
        int column;
        Vec4 local;
        float numerator;
        Vec4 a, b, c, d;
    } s;
    s.map = 0;
    struct {
        int lastX, previousColumn, lastZ, unused;
    } cellHistory = {-1, -1, -1};
    if (offset)
        addDisplacement(&s.center, position, offset);
    else
        copyVector(&s.center, position);
    s.contacts = 0;
    range.minimum.x = s.center.x - radius;
    range.minimum.y = s.center.y - radius;
    range.minimum.z = s.center.z - radius;
    s.maximum.x = s.center.x + radius;
    s.maximum.y = s.center.y + radius;
    s.maximum.z = s.center.z + radius;
    range.steps = truncateFloat(radius * 2.0f / 20.0f);
    if (range.steps < 1)
        range.steps = 1;
    ++range.steps;
    range.sample.y = range.minimum.y;
    for (s.column = 0; s.column < range.steps; ++s.column) {
        for (range.row = 0; range.row < range.steps; ++range.row) {
            range.sample.x = s.column * 20.0f + range.minimum.x;
            range.sample.z = range.row * 20.0f + range.minimum.z;
#define GRID range
#define HEIGHTS heights
#define VISIT_ONCE
#include "grid_cell.inl"
#undef VISIT_ONCE
#undef HEIGHTS
            if (!s.valid)
                continue;
#include "grid_bounds.inl"
#undef GRID
            if (!(range.low.y > s.maximum.y || range.minimum.y > s.high.y)) {
                subtractVector(&s.first, &s.a, &s.b);
                subtractVector(&range.second, &s.c, &s.b);
                crossXYZ(&s.normal, &s.first, &range.second);
                normalizeXYZ(&s.normal);
                subtractVector(&s.first, &s.center, &s.a);
                s.facing = dotProduct(&s.normal, &s.first);
                if (s.facing > -10.0f) {
                    range.plane = -dotXYZ(&s.normal, &s.a);
                    s.numerator = dotXYZ(&s.normal, &s.center) + range.plane;
                    s.denominator = lengthSquared(&s.normal);
                    distance = s.numerator / s.denominator;
                    if (distance < radius) {
                        scaleXYZInPlace(&s.normal, radius - distance);
                        addDisplacement(&s.center, &s.center, &s.normal);
                        addDisplacement(&range.minimum, &range.minimum, &s.normal);
                        addDisplacement(&s.maximum, &s.maximum, &s.normal);
                        ++s.contacts;
                    }
                }
            }
        }
        cellHistory.previousColumn = range.cell.x;
    }
    if (s.contacts) {
        copyVector(out, &s.center);
        out->w = 1.0f;
        return 1;
    }
    return 0;
}
