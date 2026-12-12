#include "ayame_scene.h"

extern "C" float sinf(float radians);
extern "C" float cosf(float radians);

#define FLOWER_ABS(x) ((x) < 0.0f ? 0.0f - (x) : (x))

// The first drift state wraps repeatedly. Later states take a single
// step in each direction. On the water, speed is a divisor.
#define DRIFT(wrap)                                                     \
    job->phase = job->turn / job->speed + job->phase;                   \
    wrap (job->phase < 0.0f)                                            \
        job->phase += 360.0f;                                           \
    wrap (job->phase > 360.0f)                                          \
        job->phase -= 360.0f;                                           \
    angle = wrapAngle(job->phase * 0.017453292f);                       \
    xPos = cosf(angle) / job->speed;                                    \
    z = sinf(angle) / job->speed;                                       \
    job->position.x += xPos;                                            \
    job->position.z += z

void floatFlower(void *task)
{
    Flower *job = (Flower *)task;
    AyameScene *manager = job->scene;
    int axis;
    float xPos, angle, z;
    Flower *otherFlower;
    Vec4 axisVector, between;

    if (manager->finished) {
        job->update = removeFlower;
        job->step = 0;
        return;
    }
    copyVector(&job->start, &job->position);
    switch (job->step) {
    case 0:
        job->position.y = -20.0f;
        job->angle = job->rotation.y * 57.295776f;
        job->spin = (randomUnit() - 0.5f) * 1.0f;
        job->speed = randomUnit() * 3.0f + 3.0f;
        queueFlowerWave(job, manager, 0, 0, 0);
        queueFlowerWave(job, manager, 1, 20, 1);
        queueFlowerWave(job, manager, 1, 39, 1);
        queueFlowerWave(job, manager, 2, 57, 1);
        queueFlowerWave(job, manager, 2, 74, 1);
        queueFlowerWave(job, manager, 3, 90, 1);
        queueFlowerWave(job, manager, 3, 105, 1);

        // Pick the nearest horizontal orientation on each tilt axis.
        for (axis = 0; axis < 3; axis += 2) {
            job->landingAngles[axis] = wrapAngle(job->angles[axis]) * 57.295776f;
            if (job->landingAngles[axis] < 0.0f)
                job->landingAngles[axis] += 360.0f;
            if (job->landingAngles[axis] < 90.0f)
                job->targetAngles[axis] = 0.0f;
            else if (job->landingAngles[axis] > 270.0f)
                job->targetAngles[axis] = 360.0f;
            else
                job->targetAngles[axis] = 180.0f;
            job->tilt[axis] = job->targetAngles[axis] - job->landingAngles[axis];
        }
        job->timer = 25;
        ++job->step;
    case 1:
        --job->timer;
        if (job->timer < 0) {
            job->rotation.x = wrapAngle(job->targetAngles[0]);
            job->rotation.z = wrapAngle(job->targetAngles[2]);
            job->step = 10;
        }
        for (axis = 0; axis < 3; axis += 2) {
            job->tilt[axis] /= 1.1052001f;
            angle = job->targetAngles[axis] + job->tilt[axis];
            job->angles[axis] = wrapAngle(angle * 0.017453292f);
        }
        break;
    case 10:
        job->phase = randomUnit() * 360.0f;
        job->turn = (randomUnit() - 0.5f) * 1.0f;
        job->speed = randomUnit() * 3.0f + 3.0f;
        ++job->step;
        break;
    case 11:
        job->timer = randomBelow(500) + 300;
        ++job->step;
    case 12:
        --job->timer;
        if (job->timer < 0)
            job->step = 20;
        DRIFT(while);
        break;
    case 20:
        job->speed *= 1.00792f;
        if (job->speed > 20.0f)
            job->step = 30;
        DRIFT(if);
        break;
    case 30:
        job->timer = randomBelow(500) + 20;
        job->spin *= 0.65f;
        ++job->step;
    case 31:
        --job->timer;
        if (job->timer < 0)
            job->step = 40;
        break;
    case 40:
        job->phase = randomUnit() * 360.0f;
        job->turn = (randomUnit() - 0.5f) * 1.0f;
        job->spin *= 1.16f;
        ++job->step;
    case 41:
        job->speed *= 0.98730081f;
        if (job->speed < 6.0f)
            job->step = 11;
        DRIFT(if);
        break;
    case 50:
        job->turn = (randomUnit() - 0.5f) * 1.0f;
        job->speed *= 2.1213078f;
        ++job->step;
    case 51:
        job->speed *= 1.2102053f;
        if (job->speed > 20.0f)
            job->step = 60;
        DRIFT(if);
        break;
    case 60:
        otherFlower = manager->flowers[job->contact];
        subtractVector(&between, &job->position, &otherFlower->position);
        normalizeIntoXYZ(&between, &between);
        // The contact test passes the degree heading directly to cosf and sinf.
        axisVector.x = cosf(job->phase);
        axisVector.z = sinf(job->phase);
        axisVector.y = axisVector.w = 0.0f;
        normalizeIntoXYZ(&axisVector, &axisVector);
        if (matrixDot(&between, &axisVector) < 0.0f) {
            if (job->index < job->contact - 1) {
                angle = (randomUnit() - 0.5f) * 60.0f + 180.0f;
                job->phase = wrapAngle(angle * 0.017453292f + job->phase);
                // Only the lower index emits a wave at the midpoint.
                copyVector(&between, &job->position);
                subtractVector(&axisVector, &otherFlower->position, &job->position);
                divideVector(&axisVector, &axisVector, 2.0f);
                addVector(&job->position, &axisVector, &between);
                queueFlowerWave(job, manager, 2, 0, 0);
                copyVector(&job->position, &between);
            } else {
                angle = (otherFlower->phase * 57.295776f + 180.0f) + (randomUnit() - 0.5f) * 100.0f;
                job->phase = wrapAngle(angle * 0.017453292f);
            }
        }
        // Both deflection headings above are replaced before drifting again.
        job->speed *= 0.85173923f;
        job->phase = randomUnit() * 360.0f;
        job->turn = (randomUnit() - 0.5f) * 1.0f;
        ++job->step;
    case 61:
        job->speed *= 0.96873009f;
        if (job->speed < 6.0f) {
            job->contact = 0;
            job->step = 11;
        }
        DRIFT(if);
    }

    if (job->step != 1) {
        xPos = job->position.x;
        z = job->position.z;
        for (axis = 0; axis < 5; ++axis) {
            if (job->index == axis)
                continue;
            otherFlower = manager->flowers[axis + 1];
            if (FLOWER_ABS(otherFlower->position.x - xPos) < 25.0f &&
                FLOWER_ABS(otherFlower->position.z - z) < 25.0f) {
                if (!job->contact) {
                    job->contact = (short)(axis + 1);
                    copyVector(&job->position, &job->start);
                    job->step = 50;
                }
                break;
            }
        }
    }
    job->angle += job->spin;
    job->rotation.y = wrapAngle(job->angle * 0.017453292f);
    drawFlower(job);
}
