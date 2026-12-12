#ifdef CHOOSE_DIAGONAL
int clipStageDiagonals(const Vec4 *start, const Vec4 *end, Vec4 *out, Vec4 *normal, int option)
#else
int clipStageLine(const Vec4 *start, const Vec4 *end, Vec4 *out, Vec4 *normal, int option)
#endif
{
    struct {
#ifdef CHOOSE_DIAGONAL
        int unused;
#endif
        int index;
        Vec4 hit, negative, positive, sample;
        float distance;
        Vec4 grid;
        IntVec4 cell;
        Vec4 step, low;
        float plane;
        Vec4 second;
        float *heights;
        Vec4 maximum, last;
        float denominator;
        Vec4 lower, direction;
        float facing;
        HeightMap *map;
        int offset;
        Vec4 minimum, first;
        int crossed;
        Vec4 high;
#ifdef CHOOSE_DIAGONAL
        int diagonal;
#endif
        int valid;
        float remaining;
        Vec4 local;
        float numerator;
        Vec4 a, b, c, d, upper;
    } s;
#ifdef CHOOSE_DIAGONAL
    Vec4 sides[2][2] = {
        {{-1.0f, 0.0f, 1.0f}, {1.0f, 0.0f, -1.0f}},
        {{1.0f, 0.0f, 1.0f}, {-1.0f, 0.0f, -1.0f}}
    };
#else
    Vec4 sides[2] = {{-1.0f, 0.0f, 1.0f}, {1.0f, 0.0f, -1.0f}};
#endif
    s.map = 0;
    subtractPosition(&s.step, end, start);
    s.remaining = length(&s.step);
    s.remaining += 20.0f;
    normalizeXYZ(&s.step);
    copyVector(&s.direction, &s.step);
    scaleXYZInPlace(&s.step, 20.0f);

#define ORDER_STEP(axis)                           \
    if (s.step.axis < 0.0f) {                      \
        s.negative.axis = s.step.axis;             \
        s.positive.axis = -s.step.axis;            \
    } else {                                       \
        s.negative.axis = -s.step.axis;            \
        s.positive.axis = s.step.axis;             \
    }
    ORDER_STEP(x)
    ORDER_STEP(y)
    ORDER_STEP(z)
#undef ORDER_STEP
#define ORDER_SEGMENT(axis)                        \
    if (end->axis > start->axis) {                 \
        s.minimum.axis = start->axis;              \
        s.maximum.axis = end->axis;                \
    } else {                                       \
        s.minimum.axis = end->axis;                \
        s.maximum.axis = start->axis;              \
    }
    ORDER_SEGMENT(x)
    ORDER_SEGMENT(y)
    ORDER_SEGMENT(z)
#undef ORDER_SEGMENT

    copyVector(&s.last, start);
    copyVector(&s.sample, start);
    while (s.remaining > 0.0f) {
#define GRID s
#define HEIGHTS s.heights
#include "grid_cell.inl"
#undef HEIGHTS
        if (!s.valid) {
            copyVector(&s.hit, &s.last);
            copyVector(out, &s.hit);
            copyVector(normal, &s.direction);
            scaleXYZInPlace(normal, -1.0f);
            return 2;
        }
        addDisplacement(&s.lower, &s.sample, &s.negative);
        addDisplacement(&s.upper, &s.sample, &s.positive);
#include "grid_bounds.inl"
#undef GRID
        if (!(s.low.y > s.upper.y || s.lower.y > s.high.y)) {
            s.low.x = s.a.x - 20.0f;
            s.high.x = s.b.x + 20.0f;
            s.low.z = s.c.z - 20.0f;
            s.high.z = s.a.z + 20.0f;
            s.crossed = 0;
#ifdef CHOOSE_DIAGONAL
            if ((s.b.y > s.a.y && s.c.y > s.a.y) || (s.b.y > s.d.y && s.c.y > s.d.y)) {
                s.diagonal = 0;
#endif
#include "grid_faces.inl"
#ifdef CHOOSE_DIAGONAL
            } else {
                s.diagonal = 1;
#define OTHER_DIAGONAL
#include "grid_faces.inl"
#undef OTHER_DIAGONAL
            }
#endif
        }
        addDisplacement(&s.sample, &s.sample, &s.step);
        copyVector(&s.last, &s.sample);
        s.remaining -= 20.0f;
    }
    return 0;
}
