#include "ayame_scene.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"

extern "C" int sprintf(char *out, const char *format, ...);
extern "C" float sinf(float radians);

DATA_SECTION float flowerHeading = 0.0f;
DATA_SECTION float tumbleRange = 12.0f;
DATA_SECTION int tumbleFrames = 20;
DATA_SECTION int minTumbleFrames = 4;

Flower *createFlower(AyameScene *scene, int index, int path)
{
    Flower *work;
    int orderId = index + 0x2000;
    float posX, pointZ, heading;
    char label[8];
    sprintf(label, "flwr%d", path);
    work = (Flower *)createTask(spreadFlowers, (short)orderId, sizeof(Flower), label);
    work->step = 0;
    work->scene = scene;
    work->index = (short)index;
    work->pathId = (short)path;
    work->contact = 0;
    work->unknown7a = 0;
    if (index == 0)
        flowerHeading = randomUnit() * 360.0f;
    work->radius = randomUnit() * 3.0f + 17.0f;
    heading = index * 72.0f + randomUnit() * 30.0f;
    work->angle = wrapAngle((flowerHeading + heading) * 0.017453292f);
    posX = cosine(work->angle) * work->radius;
    pointZ = sine(work->angle) * work->radius;
    work->position.x = posX;
    work->position.y = -970.0f;
    work->position.z = pointZ;
    work->position.w = 1.0f;
    work->rotation.x = 0.0f;
    work->rotation.y = FLOWER_COMPONENT(work->angle);
    work->rotation.z = 0.0f;
    work->rotation.w = 1.0f;
    for (orderId = 0; orderId < 3; ++orderId) {
        work->tumble[orderId] = (randomUnit() * tumbleRange - tumbleRange / 2.0f) * 0.017453292f;
        work->tumbleTime[orderId] = randomBelow(tumbleFrames) + minTumbleFrames;
        work->driftAxis[orderId] = 0.0f;
    }
    work->tumble[3] = 0.0f;
    initLegacyItem(&work->model, 0, 0, 490, 0);
    initBaseMotion(&work->model, 0);
    return work;
}

void spreadFlowers(void *task)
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
        work->phase = 0.0f;
        work->unknown58 = 0.0f;
        work->orbitSpeed = (float)((randomUnit() * 0.2 + 0.67f) * (3.14159265f / 180.0));
        work->span = 120.0f;
        ++work->step;
    case 1:
        if (!(parent->flags & ReleaseFlowers))
            break;
        work->drift.x = -(randomUnit() * 0.5f * 0.017453292f);
        work->drift.y = randomUnit() * 0.4f * 0.017453292f;
        work->drift.z = randomUnit() * 0.4f * 0.017453292f;
        ++work->step;
    case 2:
        angle = sinf(work->phase * 0.017453292f) * 90.0f;
        work->radius = sinf(angle * 0.017453292f) * work->span;
        work->phase += 1.6666666f;
        angle = wrapAngle(work->phase * 0.017453292f);
        if (work->phase >= 90.0f)
            work->step = 1000;
        work->angle = wrapAngle(work->angle - work->orbitSpeed);
        work->rotation.x = wrapAngle(work->rotation.x + work->drift.x);
        work->rotation.y = wrapAngle(work->rotation.y + work->drift.y);
        work->rotation.z = wrapAngle(work->rotation.z + work->drift.z);
        break;
    case 1000:
        work->update = work->index ? followFlowerPath : spiralFlower;
        work->unknown30 = 0;
        work->step = 0;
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

void removeFlower(void *task)
{
    Flower *flower = (Flower *)task;
    switch (flower->step) {
    case 0:
        ++flower->step;
        break;
    case 1:
        releaseLegacyModel(&flower->model);
        destroyTask(flower);
    }
}

void tumbleFlower(Flower *flower)
{
    int axis;
    for (axis = 0; axis < 3; ++axis) {
        --flower->tumbleTime[axis];
        if (flower->tumbleTime[axis] < 0) {
            flower->tumble[axis] = (randomUnit() - 0.5f) * tumbleRange * 0.017453292f;
            flower->tumbleTime[axis] = randomBelow(tumbleFrames) + minTumbleFrames;
        }
        flower->angles[axis] = wrapAngle(flower->angles[axis] + flower->tumble[axis]);
    }
}

void drawFlower(Flower *flower)
{
    flower->model.nearest[0] = 1;
    flower->model.nearest[1] = 2;
    flower->model.nearest[2] = 0;
    flower->model.nearest[3] = 0;
    flower->model.ambientIndex = 0;
    assignVector(&flower->model.position, &flower->position);
    assignVector(&flower->model.rotation, &flower->rotation);
    advanceModelAnimation(&flower->model);
    scaleMatrix(&flower->model.transform, &flower->model.transform, 12.0f);
    setJointMatrices(&flower->model);
    copyVector(&flower->model.origin, &flower->model.position);
    drawModel(&flower->model, 0x1002);
}
