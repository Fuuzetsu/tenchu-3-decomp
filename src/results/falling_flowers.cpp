#include "ayame_scene.h"

extern "C" float sinf(float radians);
extern "C" float cosf(float radians);

void followFlowerPath(void *task)
{
    Flower *job = (Flower *)task;
    AyameScene *parent = job->scene;
    FlowerKey *dest;
    int axis;
    float frameCount, angle, at;
    if (parent->finished) {
        job->update = removeFlower;
        job->step = 0;
        return;
    }
    switch (job->step) {
    case 0:
        job->pathAngle = job->angle * 57.295776f;
        job->angle = 0.0f;
        job->path = flowerPaths[job->pathId];
        job->key = 1;
        ++job->step;
    case 1:
        dest = &job->path[job->key];
        copyVector(&job->start, &job->position);
        angle = (job->pathAngle + dest->angle) * 0.017453292f;
        job->end.x = cosine(angle) * dest->radius;
        job->end.y = dest->y;
        job->end.z = sine(angle) * dest->radius;
        subtractVector(&job->delta, &job->end, &job->start);
        job->duration = dest->frames;
        job->timer = 0;
        ++job->key;
        ++job->step;
    case 2:
        ++job->timer;
        at = (float)job->timer;
        frameCount = (float)job->duration;
        for (axis = 0; axis < 3; ++axis)
            job->coord[axis] = job->change[axis] * at / frameCount + job->startAxis[axis];
        if (job->timer >= job->duration)
            job->step = 1;
        // Crossing the surface ends playback, even partway through a segment.
        if (job->position.y > -20.0f) {
            for (axis = 0; axis < 3; ++axis)
                job->angles[axis] /= 2.0f;
            job->update = floatFlower;
            job->step = 0;
        }
    }
    tumbleFlower(job);
    drawFlower(job);
}

#define FLOWER_ABS(x) ((x) < 0.0f ? 0.0f - (x) : (x))
#define PHASE_SINE(flower) sinf((flower)->phase * 0.017453292f)

// The lead blossom crosses the axis twice. A negative radius becomes
// positive after adding half a turn to the heading at each crossing.
void spiralFlower(void *task)
{
    Flower *work = (Flower *)task;
    AyameScene *parent = work->scene;
    float localX, zPos, height;
    if (parent->finished) {
        work->update = removeFlower;
        work->step = 0;
        return;
    }
    switch (work->step) {
    case 0:
        work->offset = work->radius * 0.54f;
        work->span = work->radius + work->offset;
        work->phase = 0.0f;
        copyVector(&work->start, &work->position);
        ++work->step;
    case 1:
        work->phase += 1.42f;
        if (work->phase >= 82.0f)
            work->step = 5;
        zPos = PHASE_SINE(work) * PHASE_SINE(work);
        work->oldRadius = work->radius;
        work->radius = (1.0f - zPos) * work->span - work->offset;
        height = 205.0f;
        zPos = PHASE_SINE(work);
        work->position.y = zPos * height + work->start.y;
        work->angle = wrapAngle(work->angle + 0.0055850535f);
        break;
    case 5:
        work->span = FLOWER_ABS(work->radius - work->oldRadius);
        work->span *= 2.0f;
        work->phase = 0.0f;
        ++work->step;
    case 6:
        work->phase += 6.0f;
        if (work->phase >= 90.0f)
            work->step = 10;
        work->radius -= cosf(work->phase * 0.017453292f) * work->span;
        work->position.y += 0.021f;
        break;
    case 10:
        work->radius = 0.0f - work->radius;
        work->angle = wrapAngle(work->angle + 3.14159265f);
        work->offset = work->radius * 0.62f;
        work->span = work->radius + work->offset;
        work->phase = 0.0f;
        copyVector(&work->start, &work->position);
        ++work->step;
    case 11:
        work->phase += 1.42f;
        if (work->phase >= 90.0f)
            work->step = 20;
        zPos = PHASE_SINE(work) * PHASE_SINE(work);
        work->oldRadius = work->radius;
        work->radius = (1.0f - zPos) * work->span - work->offset;
        height = 117.14286f;
        zPos = PHASE_SINE(work);
        work->position.y = zPos * height + work->start.y;
        work->angle = wrapAngle(work->angle + 0.0090757124f);
        break;
    case 20:
        work->radius = 0.0f - work->radius;
        work->offset = work->radius / 40.0f;
        work->angle = wrapAngle(work->angle + 3.14159265f);
        work->speed = FLOWER_ABS(-560.0f - work->position.y) / 40.0f;
        copyVector(&work->start, &work->position);
        ++work->step;
    case 21:
        work->radius -= work->offset;
        if (work->radius <= 0.0f)
            work->step = 30;
        zPos = PHASE_SINE(work);
        work->position.y += work->speed;
        work->angle = wrapAngle(work->angle + 0.013124876f);
        break;
    case 30:
        work->rotation.x = 0.0f;
        work->rotation.y = FLOWER_COMPONENT(work->rotation.y);
        work->rotation.z = 0.0f;
        work->rotation.w = 1.0f;
        work->position.y = -560.0f;
        parent->flags |= SwitchToSurface;
        work->update = descendFlower;
        work->step = 0;
    }
    localX = cosine(work->angle) * work->radius;
    zPos = sine(work->angle) * work->radius;
    work->position.x = localX;
    work->position.y = FLOWER_COMPONENT(work->position.y);
    work->position.z = zPos;
    work->position.w = 1.0f;
    drawFlower(work);
}

void descendFlower(void *task)
{
    Flower *work = (Flower *)task;
    AyameScene *parent = work->scene;
    float localX, angle, z;
    if (parent->finished) {
        work->update = removeFlower;
        work->step = 0;
        return;
    }
    switch (work->step) {
    case 0:
        work->phase = 90.0f;
        work->span = 55.0f;
        work->angle = wrapAngle(work->angle + 3.14159265f);
        work->speed *= 1.1f;
        ++work->step;
    case 1:
        work->phase += 2.12f;
        if (work->phase >= 195.0f)
            work->step = 10;
        angle = wrapAngle(work->phase * 0.017453292f);
        work->radius = cosf(angle) * work->span;
        work->position.y += work->speed;
        work->angle = wrapAngle(work->angle + 0.020943953f);
        break;
    case 10:
        work->speed *= 1.1f;
        ++work->step;
    case 11:
        work->phase -= 2.12f;
        if (work->phase <= 160.0f)
            work->step = 20;
        angle = wrapAngle(work->phase * 0.017453292f);
        work->radius = cosf(angle) * work->span;
        work->position.y += work->speed;
        work->angle = wrapAngle(work->angle - 0.017453292f);
        break;
    case 20:
        work->phase = 0.0f;
        work->span = work->radius - 15.0f;
        ++work->step;
    case 21:
        work->phase += 1.6f;
        if (work->phase > 99.0f)
            work->step = 30;
        angle = wrapAngle(work->phase * 0.017453292f);
        work->radius = cosf(angle) * work->span + 15.0f;
        work->position.y += work->speed;
        work->angle = wrapAngle(work->angle - 0.017453292f);
        break;
    case 30:
        work->phase = 0.0f;
        work->offset = work->radius;
        work->span = 20.0f;
        ++work->step;
    case 31:
        work->phase += 2.1f;
        if (work->phase > 160.0f)
            work->step = 40;
        angle = wrapAngle(work->phase * 0.017453292f);
        work->radius = sinf(angle) * work->span + work->offset;
        work->position.y += work->speed;
        work->angle = wrapAngle(work->angle - 0.017453292f);
        if (work->position.y >= -20.0f) {
            work->update = floatFlower;
            work->step = 0;
        }
    }
    localX = cosine(work->angle) * work->radius;
    z = sine(work->angle) * work->radius;
    work->position.x = localX;
    work->position.y = FLOWER_COMPONENT(work->position.y);
    work->position.z = z;
    work->position.w = 1.0f;
    tumbleFlower(work);
    drawFlower(work);
}
