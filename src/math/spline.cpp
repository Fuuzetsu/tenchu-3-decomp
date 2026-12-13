#include "game_math.h"
#include "linkage.h"

// Uniform cubic B-spline coefficients in descending powers of t.
DATA_SECTION Matrix4 splineBasis[] = {
    {{{
        {-1.0f/6, 0.5f, -0.5f, 1.0f/6},
        {0.5f, -1, 0.5f, 0},
        {-0.5f, 0, 0.5f, 0},
        {1.0f/6, 4.0f/6, 1.0f/6, 0}
    }}}
};

#define WEIGHT(column) (s.powers[0] * splineBasis[s.basis].elements[0][column] + \
                        s.powers[1] * splineBasis[s.basis].elements[1][column] + \
                        s.powers[2] * splineBasis[s.basis].elements[2][column] + \
                        s.powers[3] * splineBasis[s.basis].elements[3][column])

void cubicSpline(Vec4 *out, float t, const Vec4 *a, const Vec4 *b, const Vec4 *c, const Vec4 *d)
{
    struct {
        float weightB, weightD;
        int basis;
        float weightC, powers[4], weightA;
    } s;
    s.basis = 0;
    s.powers[0] = t * t * t;
    s.powers[1] = t * t;
    s.powers[2] = FLOAT_COMPONENT(t);
    s.powers[3] = 1;
    s.weightA = WEIGHT(0);
    s.weightB = WEIGHT(1);
    s.weightC = WEIGHT(2);
    s.weightD = WEIGHT(3);
    out->x = a->x * s.weightA + b->x * s.weightB + c->x * s.weightC + d->x * s.weightD;
    out->y = a->y * s.weightA + b->y * s.weightB + c->y * s.weightC + d->y * s.weightD;
    out->z = a->z * s.weightA + b->z * s.weightB + c->z * s.weightC + d->z * s.weightD;
    out->w = a->w * s.weightA + b->w * s.weightB + c->w * s.weightC + d->w * s.weightD;
}
