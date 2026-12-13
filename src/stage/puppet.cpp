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
