#include "puppet.h"
#include "screen.h"
#include "send_effect.h"

Task *createPuppet(ModelLighting *model, float *health, short duration)
{
    PuppetEffect *current;
    int i;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 32;
        event.option = effectModelId(model);
        event.value[3] = duration;
        recordEffect(&event, 1);
    }
    current = (PuppetEffect *)createTask(updatePuppet, 0x59d8, sizeof(PuppetEffect), "Puppet");
    if (current) {
        current->alternate = drawPuppet;
        current->group = 17;
        current->model = model;
        current->health = health;
        current->life = duration;
        current->duration = 0;
        for (i = 0; i < 8; ++i)
            current->phase[i] = 0;
        current->green = 0;
        current->defeated = 0;
    }
    return current;
}

void updatePuppet(void *data)
{
    PuppetEffect *current = (PuppetEffect *)data;
    int i;
    if ((stageSignals & 1) || !current->life || (current->duration && !*current->duration) ||
        (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    if (*current->health > 0.0f) {
        jointPosition(&current->center, current->model, 11);
        current->center.y -= 20.0f;
    } else {
        current->defeated = 1;
        if (current->life > 30)
            current->life = 30;
    }
    for (i = 0; i < 8; ++i) {
        switch (current->phase[i]) {
        case 0: {
            Vec4 offset;
            offset.x = (randomUnit() + -0.5f) * 50;
            offset.y = (randomUnit() + -0.5f) * 30;
            offset.z = (randomUnit() + -0.5f) * 50;
            offset.w = 0;
            addVector(&current->position[i], &current->center, &offset);
            current->size[i] = randomUnit() * 4 + 2;
            current->timer[i] = randomBelow(30);
            ++current->phase[i];
            break;
        }
        case 1:
            current->size[i] += 0.2f;
            current->alpha[i] = current->timer[i] << 1;
            if (current->timer[i])
                --current->timer[i];
            else if (current->life > 30)
                current->phase[i] = 0;
        }
    }
    if (current->life)
        --current->life;
    drawPuppet(data);
}

void drawPuppet(void *data)
{
    PuppetEffect *current = (PuppetEffect *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        drawPuppetView(current, i);
}

// The caster's joint 19 supplies a fixed point, independent of the
// longer-lived effect attached to the controlled actor.
Task *createHandle(Vec4 *position)
{
    PuppetHandle *current;
    RECORD_POINT_EFFECT(33, position);
    current = (PuppetHandle *)createTask(updateHandle, 23000, sizeof(PuppetHandle), "Handle");
    if (current) {
        current->alternate = drawHandle;
        current->group = 17;
        copyVector(&current->position, position);
        current->phase = 0;
        current->life = 30;
    }
    return current;
}

void updateHandle(void *data)
{
    PuppetHandle *current = (PuppetHandle *)data;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        current->size = 40;
        current->alpha = (unsigned char)(current->life * 3);
        if (current->life < 10)
            ++current->phase;
        break;
    case 1:
        current->size -= 0.3f;
        current->alpha = (unsigned char)(current->life * 3);
    }
    if (current->life)
        --current->life;
    drawHandle(data);
}

void drawHandle(void *data)
{
    PuppetHandle *current = (PuppetHandle *)data;
    int views = 1;
    if (!current->phase)
        return;
    if (gameFlags & SplitScreen)
        views = 2;
    for (int screen = 0; screen < views; ++screen)
        drawHandleView(current, screen);
}
