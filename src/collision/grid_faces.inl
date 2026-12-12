// The two halves share a diagonal. The plane intersection may extend
// beyond the tile but must still fall within the original segment.
#ifdef OTHER_DIAGONAL
#define CORNER_A s.b
#define CORNER_B s.d
#define CORNER_C s.a
#define CORNER_D s.c
#else
#define CORNER_A s.a
#define CORNER_B s.b
#define CORNER_C s.c
#define CORNER_D s.d
#endif
#ifdef CHOOSE_DIAGONAL
#define SIDE(index) sides[s.diagonal][index]
#else
#define SIDE(index) sides[index]
#endif

subtractVector(&s.first, &CORNER_A, &CORNER_B);
subtractVector(&s.second, &CORNER_C, &CORNER_B);
crossXYZ(normal, &s.first, &s.second);
normalizeXYZ(normal);
s.facing = dotProduct(&s.direction, normal);
if (s.facing <= 0.0f) {
    s.plane = -dotXYZ(normal, &CORNER_A);
    s.numerator = -(dotXYZ(normal, start) + s.plane);
    s.denominator = dotXYZ(normal, &s.direction);
    s.distance = s.numerator / s.denominator;
    offsetAlong(&s.hit, start, &s.direction, s.distance);
    if (s.hit.x > s.low.x && s.hit.x < s.high.x && s.hit.z > s.low.z && s.hit.z < s.high.z) {
        subtractVector(&s.first, &s.hit, &CORNER_B);
        s.facing = dotProduct(&s.first, &SIDE(0));
        if (s.facing >= 0.0f)
            s.crossed = 1;
    }
}
if (!s.crossed) {
    subtractVector(&s.first, &CORNER_C, &CORNER_B);
    subtractVector(&s.second, &CORNER_D, &CORNER_B);
    crossXYZ(normal, &s.first, &s.second);
    normalizeXYZ(normal);
    s.facing = dotProduct(&s.direction, normal);
    if (s.facing <= 0.0f) {
#if defined(CHOOSE_DIAGONAL) && !defined(OTHER_DIAGONAL)
        // The first split repeats the projection before updating distance.
        offsetAlong(&s.hit, start, &s.direction, s.distance);
#endif
        s.plane = -dotXYZ(normal, &CORNER_B);
        s.numerator = -(dotXYZ(normal, start) + s.plane);
        s.denominator = dotXYZ(normal, &s.direction);
        s.distance = s.numerator / s.denominator;
        offsetAlong(&s.hit, start, &s.direction, s.distance);
        if (s.hit.x > s.low.x && s.hit.x < s.high.x && s.hit.z > s.low.z && s.hit.z < s.high.z) {
            subtractVector(&s.first, &s.hit, &CORNER_B);
            s.facing = dotProduct(&s.first, &SIDE(1));
            if (s.facing >= 0.0f)
                s.crossed = 1;
        }
    }
}
if (s.crossed && s.hit.x >= s.minimum.x && s.hit.x <= s.maximum.x &&
    s.hit.y >= s.minimum.y && s.hit.y <= s.maximum.y &&
    s.hit.z >= s.minimum.z && s.hit.z <= s.maximum.z) {
    s.hit.w = 1.0f;
    copyVector(out, &s.hit);
    return 1;
}
#undef SIDE
#undef CORNER_A
#undef CORNER_B
#undef CORNER_C
#undef CORNER_D
