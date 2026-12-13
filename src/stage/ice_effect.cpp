#include "ice_effect.h"
#include "model_draw.h"
#include "model_motion.h"
#include "send_effect.h"

extern "C" float atan2f(float y, float x);

IceEffect *createIceEffect(const Vec4 *source, const Vec4 *direction)
{
    IceEffect *current = (IceEffect *)createTask(updateIce, 23000, sizeof(IceEffect), "TeIce");
    int i;
    if (current) {
        current->alternate = drawIce;
        current->group = 17;
        current->source = source;
        copyVector(&current->direction, direction);
        current->life = 40;
        current->phase = 0;
        current->shattered = 0;
        for (i = 0; i < 30; ++i)
            current->mist.phase[i] = 0;
        for (i = 0; i < 16; ++i)
            current->chips.phase[i] = 0;
        if (onlineSessionActive()) {
            if (isSessionHost()) {
                current->id = allocateEffectId();
                if (current->id != 255) {
                    LongEffect event;
                    memset(&event, 0, sizeof(event));
                    event.type = 92;
                    event.option = current->id;
                    packEffectPosition(event.value, source);
                    packEffectPosition(&event.value[3], direction);
                    recordEffect(&event, 1);
                }
            } else {
                current->id = recordedEffectId;
            }
        }
    } else {
        current->id = 255;
    }
    return current;
}

void shatterIce(IceEffect *effect)
{
    effect->shattered = 1;
    createIceFragments(&effect->position);
    if (onlineSessionActive() && isSessionHost() && effect->id != 255) {
        freeEffectId(effect->id);
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 94;
        event.option = effect->id;
        recordEffect(&event, 0);
    }
}

void updateIce(void *data)
{
    IceEffect *current = (IceEffect *)data;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->life) {
        if (current->phase < 100)
            current->phase = 100;
    }
    if (onlineSessionActive() && !current->shattered) {
        if (isSessionHost()) {
            if (current->id != 255) {
                LongEffect event;
                memset(&event, 0, sizeof(event));
                event.type = 93;
                event.option = current->id;
                packEffectPosition(event.value, current->source);
                recordEffect(&event, 0);
            }
        } else if (!recordedTimers[current->id]) {
            current->shattered = 1;
            createIceFragments(&current->position);
        }
    }
    copyVector(&current->position, current->source);
    switch (current->phase) {
    case 0:
        initLegacyItem(&current->model, 0, 0, 67, 0);
        copyVector(&current->model.position, &current->position);
        normalizedVector(&current->direction, &current->direction);
        copyVector(&delta, &current->direction);
        current->model.rotation.y = atan2f(delta.x, delta.z);
        current->model.rotation.x = current->model.rotation.z = current->model.rotation.w = 0;
        ++current->phase;
        break;
    case 1:
        if (!current->shattered) {
            subtractVector(&delta, &current->position, &current->model.position);
            normalizedVector(&delta, &delta);
            copyVector(&current->direction, &delta);
            current->model.rotation.y = atan2f(delta.x, delta.z);
            current->model.rotation.x = current->model.rotation.z = current->model.rotation.w = 0;
            copyVector(&current->model.position, &current->position);
        } else if (current->life)
            --current->life;
        break;
    case 100:
        ++current->phase;
        break;
    case 101:
        releaseLegacyModel(&current->model);
        destroyTask((Task *)data);
        return;
    }
    updateIceMist(current, &current->mist);
    updateIceChips(current, &current->chips);
    drawIce(data);
}

void drawIce(void *data)
{
    IceEffect *current = (IceEffect *)data;
    if (!current->phase)
        return;
    if (current->phase >= 100)
        return;
    if (current->life > 35) {
        advanceModelAnimation(&current->model);
        updateModelBounds(&current->model);
        drawModel(&current->model, 2);
    }
    drawIceMist(current, &current->mist);
    drawIceChips(current, &current->chips);
}
