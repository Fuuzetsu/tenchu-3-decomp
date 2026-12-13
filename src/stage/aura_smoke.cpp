#include "enemy_aura.h"
#include "wind.h"

Task *createAuraSmoke(Vec4 *source, short life)
{
    AuraSmoke *emitter = (AuraSmoke *)createTask(updateAuraSmoke, 23000, sizeof(AuraSmoke), "BigSt");
    int i;
    if (emitter) {
        emitter->alternate = drawAuraSmoke;
        emitter->group = 17;
        emitter->source = source;
        emitter->life = life;
        for (i = 0; i < 8; ++i)
            emitter->phase[i] = 0;
        emitter->stop = 0;
    }
    return emitter;
}

void updateAuraSmoke(void *task)
{
    AuraSmoke *emitter = (AuraSmoke *)task;
    int i;
    Vec4 offset;
    if ((stageSignals & EndStage) || !emitter->life || emitter->stop) {
        destroyTask((Task *)task);
        return;
    }
    copyVector(&emitter->center, emitter->source);
    for (i = 0; i < 8; ++i) {
        switch (emitter->phase[i]) {
        case 0:
            offset.x = (-0.5f + randomUnit()) * 10;
            offset.y = (-0.5f + randomUnit()) * 10;
            offset.z = (-0.5f + randomUnit()) * 10;
            offset.w = 0;
            addVector(&emitter->position[i], &emitter->center, &offset);
            emitter->velocity[i].x = 0;
            emitter->velocity[i].y = (-2.0f + randomUnit()) * 1.0f;
            emitter->velocity[i].z = 0;
            emitter->velocity[i].w = 0;
            emitter->tile[i] = randomBelow(4);
            emitter->size[i] = randomUnit() * 10 + 10;
            emitter->alpha[i] = 0;
            emitter->timer[i] = randomBelow(60);
            ++emitter->phase[i];
            break;
        case 1:
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
            if (stageWind)
                addVector(&emitter->position[i], &emitter->position[i], &stageWind->velocity);
            emitter->size[i] += 0.05f;
            emitter->alpha[i] = (unsigned char)emitter->timer[i];
            if (emitter->timer[i])
                --emitter->timer[i];
            else if (emitter->life > 60)
                emitter->phase[i] = 0;
            break;
        }
    }
    if (emitter->life)
        --emitter->life;
    drawAuraSmoke(task);
}
