#include "tracked_effects.h"
#include "tracked_packet.h"
#include "screen.h"

void createSmokeBall(ModelLighting *owner, Vec4 *position)
{
    SmokeBall *emitter;
    int i;
    emitter = (SmokeBall *)createTask(updateSmokeBall, 23000, sizeof(SmokeBall), "SBall");
    if (emitter) {
        emitter->alternate = drawSmokeBall;
        emitter->group = 17;
        emitter->owner = owner;
        emitter->source = position;
        copyVector(&emitter->center, emitter->source);
        for (i = 0; i < 40; ++i) {
            emitter->remaining[i] = (short)(i * 2);
            emitter->phase[i] = 0;
        }
        emitter->life = gameFlags & Timing50Hz ? 300 : 360;
        START_TRACKING(24, emitter);
        createSmokeShadow(owner, position, emitter->life);
    } else {
        // The retail allocation failure branch still writes through the null task.
        emitter->id = 255;
    }
}

void updateSmokeBall(void *task)
{
    SmokeBall *emitter = (SmokeBall *)task;
    int i;
    if ((stageSignals & EndStage) || !emitter->life ||
        (emitter->owner && (emitter->owner->renderFlags & 0x400))) {
        END_TRACKING(26, emitter);
        destroyTask((Task *)task);
        return;
    }
    if (onlineSessionActive()) {
        if (isSessionHost()) {
            RECORD_TRACKED_POINT(25, emitter->id, emitter->source);
        } else if (!recordedTimers[emitter->id]) {
            emitter->life = 0;
        }
    }
    copyVector(&emitter->center, emitter->source);
    for (i = 0; i < 40; ++i) {
        switch (emitter->phase[i]) {
        case 0:
            copyVector(&emitter->position[i], &emitter->center);
            emitter->velocity[i].x = (randomUnit() + -0.5f) * 20;
            emitter->velocity[i].y = (randomUnit() + -2.5f) * 10;
            emitter->velocity[i].z = (randomUnit() + -0.5f) * 20;
            emitter->velocity[i].w = 0;
            emitter->tile[i] = (short)randomBelow(4);
            emitter->size[i] = randomUnit() * 8 + 12;
            emitter->alpha[i] = 0;
            ++emitter->phase[i];
            break;
        case 1:
            if (emitter->velocity[i].y < -3)
                scaleXYZ(&emitter->velocity[i], &emitter->velocity[i], 0.86f);
            if (emitter->velocity[i].y < -5)
                emitter->velocity[i].y += 1;
            addVector(&emitter->position[i], &emitter->position[i], &emitter->velocity[i]);
            if (!(emitter->remaining[i] % 4))
                emitter->tile[i] = (short)((emitter->tile[i] + 1) & 3);
            if (emitter->size[i] < 32)
                emitter->size[i] += 7;
            else if (emitter->size[i] < 96)
                emitter->size[i] += 2;
            else
                emitter->size[i] += 1;
            if (emitter->remaining[i] > 50)
                emitter->alpha[i] = (unsigned char)(emitter->remaining[i] * 2 - 75);
            else
                emitter->alpha[i] = (unsigned char)(emitter->remaining[i] / 2);
            if (emitter->remaining[i]) {
                --emitter->remaining[i];
            } else if (emitter->life > 90) {
                emitter->remaining[i] = (short)(randomBelow(10) + 70);
                emitter->phase[i] = 0;
            }
        }
    }
    if (emitter->life)
        --emitter->life;
    drawSmokeBall(task);
}
