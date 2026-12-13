#include "blood_effects.h"
#include "effect_surface.h"
#include "math_api.h"

// The input windows overlap. Each advances one float, even though
// the caller supplies three four-component points.
void bloodWallAxis(Vec4 *out, const float *points)
{
    ApiVector3 triangle[3];
    int i;
    for (i = 0; i < 3; ++i) {
        triangle[i].x = points[i];
        triangle[i].y = points[i+1];
        triangle[i].z = points[i+2];
    }
    triangle[1] = triangle[1] - triangle[0];
    triangle[2] = triangle[2] - triangle[0];
    apiCross3(&triangle[0], &triangle[1], &triangle[2]);
    apiNormalize3(&triangle[0], &triangle[0]);
    out->x = triangle[0].x;
    out->y = triangle[0].y;
    out->z = triangle[0].z;
    out->w = 0;
}

void stepBloodMark(BloodMarks *marks, BloodMark *mark)
{
    struct {
        float radius;
        union { Vec4 basis[3]; float samples[12]; };
        float horizontal;
        Vec4 shift, axis;
        int i;
        float vertical;
        Vec4 offset;
    } s;
    int vertexIndex;

    switch (mark->phase) {
    case 0:
        if (mark->surface == BloodWall) {
            // The original reads the previous contents of the first corner.
            copyVector(&s.basis[0], &mark->corners[0][0]);
            addVector(&s.basis[1], &mark->normal, &mark->corners[0][0]);
            s.basis[2].x = 0;
            s.basis[2].y = 1;
            s.basis[2].z = 0;
            s.basis[2].w = 1;
            addVector(&s.basis[2], &s.basis[2], &s.basis[0]);
            bloodWallAxis(&s.axis, s.samples);
        }

#define POINT(n) mark->corners[s.i][n]
        for (s.i = 0; s.i < 6; ++s.i) {
            s.horizontal = (-0.5f + randomUnit()) * 80;
            s.vertical = (-0.5f + randomUnit()) * 80;
            if (mark->normal.x != 0 || mark->normal.z != 0)
                s.radius = randomUnit() * 12 + 3;
            else
                s.radius = randomUnit() * 36 + 4;
            if (mark->surface == BloodWall) {
                for (vertexIndex = 0; vertexIndex < 4; ++vertexIndex)
                    copyVector(&POINT(vertexIndex), &mark->position);
                scaleXYZ(&s.offset, &s.axis, s.horizontal);
                addVector(&POINT(0), &POINT(0), &s.offset);
                addVector(&POINT(3), &POINT(3), &s.offset);
                scaleXYZ(&s.offset, &s.axis, s.horizontal - s.radius);
                addVector(&POINT(1), &POINT(1), &s.offset);
                scaleXYZ(&s.offset, &s.axis, s.horizontal + s.radius);
                addVector(&POINT(2), &POINT(2), &s.offset);
                POINT(0).y += s.vertical - s.radius;
                POINT(1).y += s.vertical;
                POINT(2).y += s.vertical;
                POINT(3).y += s.vertical + s.radius;
            } else if (mark->surface == BloodGround) {
                // The extra stage offset accumulates across all six quads.
                if (currentStage == 0 || currentStage == 5 || currentStage == 28)
                    mark->position.y -= 2;
                s.offset.x = FLOAT_COMPONENT(s.horizontal);
                s.offset.y = 0;
                s.offset.z = FLOAT_COMPONENT(s.vertical);
                s.offset.w = 0;
                for (vertexIndex = 0; vertexIndex < 4; ++vertexIndex)
                    addVector(&POINT(vertexIndex), &mark->position, &s.offset);
                POINT(0).x -= s.radius;
                POINT(1).z -= s.radius;
                POINT(2).z += s.radius;
                POINT(3).x += s.radius;
                alignEffectCorner(&POINT(0), &mark->position, &POINT(0), &mark->normal);
                alignEffectCorner(&POINT(1), &mark->position, &POINT(1), &mark->normal);
                alignEffectCorner(&POINT(2), &mark->position, &POINT(2), &mark->normal);
                alignEffectCorner(&POINT(3), &mark->position, &POINT(3), &mark->normal);
            }
            if (mark->surface == BloodWall) {
                mark->drift[s.i].x = 0;
                mark->drift[s.i].y = s.radius * 0.01f;
                mark->drift[s.i].z = 0;
                mark->drift[s.i].w = 0;
            }
            mark->tile[s.i] = randomBelow(12);
            mark->delay[s.i] = randomBelow(20);
        }
        mark->alpha = 90;
        ++mark->phase;
        break;
    case 1:
        for (s.i = 0; s.i < 6; ++s.i) {
            if (mark->delay[s.i]) {
                --mark->delay[s.i];
            } else if (mark->surface != BloodGround) {
                for (vertexIndex = 1; vertexIndex < 4; ++vertexIndex) {
                    if (POINT(vertexIndex).y >= mark->ground - 3) {
                        POINT(vertexIndex).y = mark->ground - 3;
                        if (vertexIndex == 3) {
                            normalizedVector(&s.shift, &mark->normal);
                            scaleXYZ(&s.shift, &s.shift, 0.03f);
                            s.shift.w = 0;
                            addVector(&POINT(vertexIndex), &POINT(vertexIndex), &s.shift);
                        }
                    } else {
                        addVector(&POINT(vertexIndex), &POINT(vertexIndex), &mark->drift[s.i]);
                    }
                }
            }
        }
        if (mark->life < 90)
            mark->alpha = (unsigned char)mark->life;
        break;
    }
    if (mark->life)
        --mark->life;
}
