#include "controller.h"
#include "effect_playback.h"
#include "stage_dust.h"

extern "C" void *memset(void *dest, int value, unsigned size);

Task *createHitSpark(Vec4 *position)
{
    HitSpark *spray;
    int i;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 11;
        packEffectPosition(event.value, position);
        recordEffect(&event, 0);
    }
    spray = (HitSpark *)createTask(updateHitSpark, 23000, sizeof(HitSpark), "HtSpk");
    if (spray) {
        spray->alternate = drawHitSpark;
        spray->group = 17;
        copyVector(&spray->center, position);
        spray->life = 17;
        for (i = 0; i < 8; ++i)
            spray->phase[i] = 0;
    }
    return spray;
}

void updateHitSpark(void *task)
{
    HitSpark *spray = (HitSpark *)task;
    int i;
    if ((stageSignals & EndStage) || !spray->life) {
        destroyTask((Task *)task);
        return;
    }
    for (i = 0; i < 8; ++i) {
        switch (spray->phase[i]) {
        case 0:
            spray->velocity[i].x = (randomUnit() + -0.5f) * 8;
            spray->velocity[i].y = (randomUnit() + -0.5f) * 8;
            spray->velocity[i].z = (randomUnit() + -0.5f) * 8;
            spray->velocity[i].w = 0;
            addVector(&spray->tail[i], &spray->center, &spray->velocity[i]);
            addVector(&spray->head[i], &spray->tail[i], &spray->velocity[i]);
            spray->alpha[i] = (unsigned char)(randomBelow(16) + 239);
            spray->remaining[i] = (short)randomBelow(15);
            ++spray->phase[i];
            break;
        case 1:
            if (i % 2)
                spray->velocity[i].y += 0.3f;
            subtractVector(&spray->tail[i], &spray->head[i], &spray->velocity[i]);
            addVector(&spray->head[i], &spray->head[i], &spray->velocity[i]);
            if (spray->remaining[i])
                --spray->remaining[i];
            else if (spray->life > 15)
                spray->phase[i] = 0;
            if (spray->alpha[i] >= 16)
                spray->alpha[i] -= 16;
            else
                spray->alpha[i] = 0;
        }
    }
    drawHitSpark(task);
    if (spray->life)
        --spray->life;
}
