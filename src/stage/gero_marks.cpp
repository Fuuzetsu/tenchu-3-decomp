#include "gero.h"
#include "blood_effects.h"
#include "effect_surface.h"

GeroMarks *createGeroMarks(const Vec4 *position, const Vec4 *normal, float height)
{
    GeroMarks *emitter;
    int i, j;
    Vec4 offset;
    emitter = (GeroMarks *)createTask(updateGeroMarks, 23000, sizeof(GeroMarks), "GeroG");
    if (emitter) {
        emitter->alternate = drawGeroMarks;
        emitter->group = 17;
        for (j = 0; j < 6; ++j) {
            for (i = 0; i < 4; ++i)
                copyVector(&emitter->corners[j][i], position);
            emitter->delay[j] = randomBelow(30) + 60;
        }
        copyVector(&emitter->normal, normal);
        emitter->height = FLOAT_COMPONENT(height);
        emitter->life = 90;
        emitter->phase = 0;
    }
    // The bound is rolled again after each puff.
    for (i = 0; i < randomBelow(4) + 2; ++i) {
        copyVector(&offset, position);
        offset.x += (-0.5f + randomUnit()) * 80;
        offset.z += (-0.5f + randomUnit()) * 80;
        createOniMist(&offset);
    }
    return emitter;
}

void updateGeroMarks(void *data)
{
    struct {
        float z;
        int j;
        float x;
        union { Vec4 basis[3]; float samples[12]; };
        Vec4 axis;
        int i;
        float radius;
        GeroMarks *marks;
        Vec4 offset;
    } s;
    s.marks = (GeroMarks *)data;
    if ((stageSignals & EndStage) || !s.marks->life) {
        destroyTask((Task *)data);
        return;
    }
    switch (s.marks->phase) {
    case 0:
        copyVector(&s.basis[0], &s.marks->corners[0][0]);
        addVector(&s.basis[1], &s.marks->normal, &s.marks->corners[0][0]);
        s.basis[2].x = 0;
        s.basis[2].y = 1;
        s.basis[2].z = 0;
        s.basis[2].w = 1;
        addVector(&s.basis[2], &s.basis[2], &s.basis[0]);
        bloodWallAxis(&s.axis, s.samples);
        // The draw pass visits six slots. Only five are expanded and aged.
        for (s.i = 0; s.i < 5; ++s.i) {
            s.x = (-0.5f + randomUnit()) * 80;
            s.z = (-0.5f + randomUnit()) * 80;
            s.radius = randomUnit() * 36 + 4;
            s.offset.x = FLOAT_COMPONENT(s.x);
            s.offset.y = 0;
            s.offset.z = FLOAT_COMPONENT(s.z);
            s.offset.w = 0;
#define CORNER(n) s.marks->corners[s.i][n]
            copyVector(&s.basis[0], &CORNER(0));
            for (s.j = 0; s.j < 4; ++s.j)
                addVector(&CORNER(s.j), &CORNER(s.j), &s.offset);
            CORNER(0).x -= s.radius;
            CORNER(1).z -= s.radius;
            CORNER(2).z += s.radius;
            CORNER(3).x += s.radius;
            alignEffectCorner(&CORNER(0), &s.basis[0], &CORNER(0), &s.marks->normal);
            alignEffectCorner(&CORNER(1), &s.basis[0], &CORNER(1), &s.marks->normal);
            alignEffectCorner(&CORNER(2), &s.basis[0], &CORNER(2), &s.marks->normal);
            alignEffectCorner(&CORNER(3), &s.basis[0], &CORNER(3), &s.marks->normal);
#undef CORNER
            s.marks->tile[s.i] = randomBelow(12);
        }
        s.marks->alpha = 128;
        ++s.marks->phase;
        break;
    case 1:
        for (s.i = 0; s.i < 5; ++s.i) {
            if (s.marks->delay[s.i])
                --s.marks->delay[s.i];
        }
        if (s.marks->life <= 12)
            s.marks->alpha = (unsigned char)(s.marks->life * 10);
        if (s.marks->life)
            --s.marks->life;
        break;
    }
    drawGeroMarks(data);
}
