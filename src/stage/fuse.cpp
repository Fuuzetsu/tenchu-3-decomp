#include "tracked_effects.h"
#include "tracked_packet.h"

Task *createFuse(ModelLighting *owner, Vec4 *position)
{
    Fuse *emitter;
    int i;
    emitter = (Fuse *)createTask(updateFuse, 23000, sizeof(Fuse), "douka");
    if (emitter) {
        emitter->alternate = drawFuse;
        emitter->group = 17;
        emitter->owner = owner;
        emitter->source = position;
        for (i = 0; i < 20; ++i) {
            emitter->delay[i] = (short)(i * 3);
            emitter->phase[i] = 0;
        }
        emitter->stopped = 0;
        emitter->life = 50;
        START_TRACKING(21, emitter);
    } else {
        // Same null write on failed allocation as SBall.
        emitter->id = 255;
    }
    return emitter;
}

void updateFuse(void *task)
{
    Fuse *emitter = (Fuse *)task;
    Vec4 light;
    int slot;
    if ((stageSignals & EndStage) || !emitter->life) {
        destroyTask((Task *)task);
        return;
    }
    if (onlineSessionActive()) {
        if (isSessionHost() && !emitter->stopped) {
            RECORD_TRACKED_POINT(22, emitter->id, emitter->source);
        } else if (!recordedTimers[emitter->id]) {
            emitter->stopped = 1;
        }
    }
    if (!emitter->stopped && emitter->owner && (emitter->owner->renderFlags & 0x400)) {
        emitter->stopped = 1;
        END_TRACKING(23, emitter);
    }
    if (emitter->stopped && emitter->life)
        --emitter->life;
    for (slot = 0; slot < 20; ++slot) {
        switch (emitter->phase[slot]) {
        case 0:
            if (emitter->stopped)
                break;
            if (emitter->owner && (emitter->owner->renderFlags & 0x400))
                break;
            if (emitter->delay[slot]) {
                --emitter->delay[slot];
            } else {
                emitter->velocity[slot].x = (randomUnit() + -0.5f) * 2;
                emitter->velocity[slot].y = randomUnit() + -2;
                emitter->velocity[slot].z = (randomUnit() + -0.5f) * 2;
                emitter->velocity[slot].w = 0;
                copyVector(&emitter->trail[slot][0], emitter->source);
                emitter->trail[slot][0].y -= 5;
                copyVector(&emitter->trail[slot][1], &emitter->trail[slot][0]);
                copyVector(&emitter->trail[slot][2], &emitter->trail[slot][0]);
                addVector(&emitter->trail[slot][3], &emitter->trail[slot][0], &emitter->velocity[slot]);
                emitter->alpha[slot] = (unsigned char)(randomBelow(16) + 239);
                ++emitter->phase[slot];
            }
            break;
        case 1:
            emitter->velocity[slot].y += 0.1f;
            if (emitter->velocity[slot].y < -3)
                scaleXYZ(&emitter->velocity[slot], &emitter->velocity[slot], 0.87f);
            copyVector(&emitter->trail[slot][0], &emitter->trail[slot][1]);
            copyVector(&emitter->trail[slot][1], &emitter->trail[slot][2]);
            copyVector(&emitter->trail[slot][2], &emitter->trail[slot][3]);
            addVector(&emitter->trail[slot][3], &emitter->trail[slot][3], &emitter->velocity[slot]);
            if (emitter->alpha[slot] > 16)
                emitter->alpha[slot] -= 4;
            else
                emitter->phase[slot] = 0;
        }
    }
    if (!emitter->stopped) {
        light.x = 4;
        light.y = 2.4f;
        light.z = 1.5f;
        light.w = 3;
        addDynamicLight(emitter->source, &light, 100, 1, 0);
    }
    drawFuse(task);
}
