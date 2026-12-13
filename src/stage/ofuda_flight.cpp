#include "audio.h"
#include "ofuda_flight.h"
#include "screen.h"
#include "send_effect.h"

extern int effectViewIndex;

Task *createOfuda(Vec4 *position, Vec4 *direction, short mode)
{
    FlyingOfuda *current = (FlyingOfuda *)createTask(updateFlyingOfuda, 23000, sizeof(FlyingOfuda), "Ohuda");
    int i, j;
    if (current) {
        current->alternate = drawFlyingOfuda;
        current->group = 17;
        current->source = position;
        normalizedVector(&current->direction, direction);
        current->mode = mode;
        copyVector(&current->previous, current->source);
        if (current->mode == 1)
            current->delay = 40;
        else
            current->delay = 0;
        current->life = 190;
        current->phase = 0;
        current->visible = 0;
        current->sphere = 0;
        for (i = 0; i < 32; ++i) {
            current->smoke.angle[i] = 0;
            current->smoke.spin[i] = 0;
            current->smoke.phase[i] = 0;
        }
        for (i = 0; i < 5; ++i) {
            current->ring.angle[i] = 0;
            for (j = 0; j < 32; ++j) {
                current->ring.smoke[i].angle[j] = 0;
                current->ring.smoke[i].spin[j] = 0;
                current->ring.smoke[i].phase[j] = 0;
            }
        }
        current->ring.phase = 0;
        if (onlineSessionActive()) {
            if (isSessionHost()) {
                current->id = allocateEffectId();
                if (current->id != 255) {
                    LongEffect event;
                    memset(&event, 0, sizeof(event));
                    event.type = 83;
                    event.option = current->id;
                    packEffectPosition(event.value, position);
                    packEffectPosition(&event.value[3], direction);
                    event.value[6] = mode;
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

void advanceOfuda(FlyingOfuda **effect)
{
    if (onlineSessionActive() && isSessionHost() && (*effect)->id != 255) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 84;
        event.option = (*effect)->id;
        recordEffect(&event, 0);
    }
    switch ((*effect)->mode) {
    case 0:
        if ((*effect)->phase <= 1) {
            (*effect)->phase = 2;
            playEffect(0xd5b, 0);
            break;
        }
        if ((*effect)->phase == 2) {
            if ((*effect)->sphere)
                (*effect)->sphere->closing = 1;
            (*effect)->phase = 3;
            createOfudaEnd(&(*effect)->position, (*effect)->mode);
            *effect = 0;
            break;
        }
        break;
    case 1:
    case 2:
        if ((*effect)->phase <= 1) {
            (*effect)->phase = 3;
            createOfudaEnd(&(*effect)->position, (*effect)->mode);
            *effect = 0;
        }
    }
}

#define SET_WIDTH() \
    across.x = FLOAT_COMPONENT(current->direction.z); \
    across.y = 0; \
    across.z = -current->direction.x; \
    across.w = 1; \
    normalizedVector(&across, &across); \
    scaleXYZ(&across, &across, 5)

#define SET_CORNERS() \
    subtractVector(&current->corners[0], &current->position, &axis); \
    subtractVector(&current->corners[0], &current->corners[0], &across); \
    subtractVector(&current->corners[1], &current->position, &axis); \
    addVector(&current->corners[1], &current->corners[1], &across); \
    addVector(&current->corners[2], &current->position, &axis); \
    subtractVector(&current->corners[2], &current->corners[2], &across); \
    addVector(&current->corners[3], &current->position, &axis); \
    addVector(&current->corners[3], &current->corners[3], &across)

void updateFlyingOfuda(void *data)
{
    FlyingOfuda *current = (FlyingOfuda *)data;
    Vec4 axis, across;
    if ((stageSignals & EndStage) || !current->life) {
        if (onlineSessionActive() && isSessionHost() && current->id != 255) {
            LongEffect event;
            freeEffectId(current->id);
            memset(&event, 0, sizeof(event));
            event.type = 86;
            event.option = current->id;
            recordEffect(&event, 0);
        }
        destroyTask((Task *)data);
        return;
    }
    if (onlineSessionActive()) {
        if (isSessionHost()) {
            if (current->id != 255 && current->phase <= 1) {
                LongEffect event;
                memset(&event, 0, sizeof(event));
                event.type = 85;
                event.option = current->id;
                packEffectPosition(event.value, current->source);
                recordEffect(&event, 0);
            }
        } else if (!recordedTimers[current->id] && current->phase <= 2) {
            FlyingOfuda *active = (FlyingOfuda *)data;
            advanceOfuda(&active);
            recordedTimers[current->id] = 300;
        }
    }
    if (current->phase <= 1)
        copyVector(&current->position, current->source);
    if (!current->delay && distanceSquared(&current->position, &current->previous) > 1) {
        subtractVector(&current->direction, &current->position, &current->previous);
        normalizedVector(&current->direction, &current->direction);
    }
    switch (current->phase) {
    case 0:
        SET_WIDTH();
        axis.x = 0;
        axis.y = 15;
        axis.z = 0;
        axis.w = 0;
        SET_CORNERS();
        if (current->delay)
            --current->delay;
        else
            ++current->phase;
        current->visible = 1;
        break;
    case 1:
        SET_WIDTH();
        scaleXYZ(&axis, &current->direction, 15);
        SET_CORNERS();
        break;
    case 2:
        if (!current->sphere)
            current->sphere = createOfudaSphere(&current->position);
        break;
    case 3:
        current->life = 0;
    }
    if (current->mode == 1)
        updateOfudaRing(current, &current->ring);
    updateFlightSmoke(current, &current->smoke);
    drawFlyingOfuda(data);
    copyVector(&current->previous, &current->position);
}

void drawFlyingOfuda(void *data)
{
    FlyingOfuda *current = (FlyingOfuda *)data;
    int count = 1, i;
    if (!current->visible)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderFlyingOfuda(current);
        renderOfudaGlow(current, i);
        if (current->mode == 1)
            drawOfudaRing(current, &current->ring, i);
        drawFlightSmoke(current, &current->smoke, i);
    }
}
