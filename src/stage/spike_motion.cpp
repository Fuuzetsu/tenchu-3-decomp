#include "stage_traps.h"
#include "projection.h"
#include "view.h"

void offsetTrapTip(TrapBody *trap)
{
    Vec4 local = {0, 10, -150};
    Vec4 delta;
    Matrix4 matrix;
    rotateXYZ(&matrix, &identity, &trap->model->rotation);
    setProjection(&matrix);
    applyProjection(&delta, &local);
    addVectorInPlace(&trap->position, &delta);
}

void startSpikeWobble(TrapBody *trap)
{
    float extra = randomUnit() * 2;
    trap->verticalAmplitude = 7 + extra;
    trap->sideAmplitude = 7 + extra;
    trap->verticalPhase = 0;
    trap->sidePhase = 0;
    trap->sideStep = 1.1170107f;
    if (randomBelow(10) < 5)
        trap->sideStep = -trap->sideStep;
    copyVector(&trap->position, &trap->model->position);
    copyVector(&trap->rotation, &trap->model->rotation);
}

void wobbleSpike(TrapBody *trap)
{
    float x, angle, z;
    Vec4 delta;
    float side;

    trap->verticalPhase = wrapAngle(trap->verticalPhase + 1.1170107f);
    trap->model->position.y = trap->position.y - sine(trap->verticalPhase) * trap->verticalAmplitude;
    trap->verticalAmplitude *= 0.9f;
    if (0.1f > absoluteValue(trap->verticalAmplitude))
        trap->verticalAmplitude = 0;
    trap->sidePhase = wrapAngle(trap->sidePhase + trap->sideStep);
    side = cosine(trap->sidePhase) * trap->sideAmplitude;
    trap->sideAmplitude *= 0.9f;
    if (0.1f > absoluteValue(trap->sideAmplitude))
        trap->sideAmplitude = 0;

    angle = wrapAngle(trap->rotation.y + 1.5707964f);
    x = sine(angle) * side;
    z = cosine(angle) * side;
    trap->model->position.x = trap->position.x + x;
    trap->model->position.z = trap->position.z + z;
    subtractVector(&delta, &trap->model->position, trap->end);
    delta.w = 0;
    normalizeXYZ(&delta);
    scaleXYZInPlace(&delta, 190);
    addVector(&trap->model->position, &delta, trap->end);
    anglesBetween(&trap->model->rotation, &trap->model->position, trap->end);
}
