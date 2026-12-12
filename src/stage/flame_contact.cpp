#include "body_list.h"
#include "stage.h"
#include "stage_lights.h"

// One body visits the points in order, advancing before the copy.
// A negative count waits for placement, while zero disables the shape.
void updateFlameContact(void *task)
{
    FlameContact *body = (FlameContact *)task;
    if (stageSignals & EndStage) {
        unregisterActor((Actor *)body);
        destroyTask((Task *)task);
        return;
    }
    switch (body->phase) {
    case 0:
        if (body->count < 0)
            return;
        ++body->phase;
    default:
        if (body->count <= 0) {
            body->shape = 0;
            body->phase = 0;
            return;
        }
        if (++body->index >= body->count)
            body->index = 0;
        copyVector(&body->position, &body->positions[body->index]);
    }
}

FlameContact *createFlameContact(Vec4 *positions, short count)
{
    FlameContact *body = (FlameContact *)createTask(updateFlameContact, 20000, sizeof(FlameContact), "KA_HIT");
    if (body) {
        zeroVector(&body->rotation);
        initBody(body, &body->rotation, &body->rotation, 40.0f, -80.0f, 12000);
        body->bodyType = 0;
        body->shape = 2;
        body->collisionFlags = 0;
        body->damageFlags = 0xcf0002;
        body->damage = 5.0f;
        body->serial = 50000;
        registerActor((Actor *)body);
        body->positions = positions;
        body->count = count;
        body->index = 0;
        body->phase = 0;
        body->alternate = emptyTask;
        body->group = 17;
    }
    return body;
}
