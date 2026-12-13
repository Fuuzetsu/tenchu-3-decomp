#include "blood_effects.h"
#include "hya_effects.h"
#include "mission_event.h"

Task *createHyaBlood(const Vec4 *position)
{
    HyaBlood *emitter;
    int i;
    if (!bloodEffectMode())
        return 0;
    emitter = (HyaBlood *)createTask(updateHyaBlood, 23000, sizeof(HyaBlood), "HyaBl");
    if (emitter) {
        emitter->alternate = drawHyaBlood;
        emitter->group = 17;
        for (i = 0; i < 30; ++i) {
            copyVector(&emitter->position[i], position);
            emitter->phase[i] = 0;
        }
        emitter->life = 90;
    }
    return emitter;
}

void updateHyaBlood(void *task)
{
    HyaBlood *emitter = (HyaBlood *)task;
    int i;
    Vec4 offset;
    if ((stageSignals & EndStage) || !emitter->life || !(missionFlags & 1)) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 30; ++i) {
        switch (emitter->phase[i]) {
        case 0:
            offset.x = (-0.5f + randomUnit()) * 8;
            offset.y = (-0.5f + randomUnit()) * 8;
            offset.z = (-0.5f + randomUnit()) * 8;
            offset.w = 0;
            addVector(&emitter->position[i], &emitter->position[i], &offset);
            emitter->velocity[i].x = 83;
            emitter->velocity[i].y = 36.5f;
            emitter->velocity[i].z = -19.5f;
            emitter->velocity[i].w = 0;
            normalizedVector(&emitter->velocity[i], &emitter->velocity[i]);
            scaleXYZ(&emitter->velocity[i], &emitter->velocity[i], 4);
            addVector(&emitter->velocity[i], &emitter->velocity[i], &offset);
            scaleXYZ(&emitter->velocity[i], &emitter->velocity[i], 0.2f);
            emitter->tile[i] = randomBelow(4);
            emitter->size[i] = randomUnit() * 6;
            ++emitter->phase[i];
            break;
        case 1:
            if (!randomBelow(4))
                ++emitter->phase[i];
            break;
        case 2:
            emitter->velocity[i].y += 0.1f;
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
            if (!(emitter->life % 2) && emitter->tile[i] < 3)
                ++emitter->tile[i];
            emitter->size[i] += 1;
            break;
        }
    }
    if (emitter->life)
        --emitter->life;
    drawHyaBlood(task);
}

void drawHyaBlood(void *task)
{
    HyaBlood *effect = (HyaBlood *)task;
    renderHyaBlood(effect);
}

Task *createHyaDrops(const Vec4 *position)
{
    HyaDrops *emitter;
    int i;
    if (!bloodEffectMode())
        return 0;
    emitter = (HyaDrops *)createTask(updateHyaDrops, 23000, sizeof(HyaDrops), "HyaB2");
    if (emitter) {
        emitter->alternate = drawHyaDrops;
        emitter->group = 17;
        for (i = 0; i < 10; ++i)
            copyVector(&emitter->position[i], position);
        emitter->phase = 0;
        emitter->cut = eventCut;
    }
    return emitter;
}

// These drops stay in place until the next cut.
void updateHyaDrops(void *task)
{
    HyaDrops *emitter = (HyaDrops *)task;
    int i;
    if ((stageSignals & EndStage) || emitter->cut != eventCut) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        for (i = 0; i < 10; ++i) {
            emitter->position[i].x += (-0.5f + randomUnit()) * 70;
            emitter->position[i].z += (-0.5f + randomUnit()) * 70;
            emitter->tile[i] = randomBelow(2);
            emitter->size[i] = randomUnit() * 6 + 2;
        }
        ++emitter->phase;
    }
    drawHyaDrops(task);
}

void drawHyaDrops(void *task)
{
    HyaDrops *effect = (HyaDrops *)task;
    renderHyaDrops(effect);
}
