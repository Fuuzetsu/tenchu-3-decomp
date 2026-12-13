#include "ayame_sparks.h"
#include "cut_lights.h"
#include "mission_event.h"

Task *createAyameSparks(ActorAttachment *item, ModelLighting *model, short joint)
{
    AyameSparks *current = (AyameSparks *)createTask(updateAyameSparks, 23000,
                                                    sizeof(AyameSparks), "AyaSpk");
    int i;
    if (current) {
        current->alternate = drawAyameSparks;
        current->group = 17;
        current->item = (EquipmentAttachment *)item;
        current->model = model;
        current->joint = joint;
        current->cut = eventCut;
        current->countdown = 0;
        current->unknown3e = 0;
        current->time = 200;
        for (i = 0; i < 20; ++i) {
            current->arcs.delay[i] = 0;
            current->arcs.phase[i] = 0;
        }
    }
    return current;
}

void updateAyameSparks(void *data)
{
    AyameSparks *current = (AyameSparks *)data;
    if ((stageSignals & EndStage) || !current->time ||
        (current->model->renderFlags & 0x400) || current->cut != eventCut) {
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&current->origin, current->model, current->joint);
    if (current->time && current->countdown)
        --current->time;
    stepSparkArcs(current, &current->arcs);
    drawAyameSparks(data);
}

void drawAyameSparks(void *data)
{
    AyameSparks *current = (AyameSparks *)data;
    drawSparkArcs(current, &current->arcs);
}

#define RANDOM_OFFSET(vector, width) \
    (vector).x = (randomUnit() + -0.5f) * width; \
    (vector).y = (randomUnit() + -0.5f) * width; \
    (vector).z = (randomUnit() + -0.5f) * width; \
    (vector).w = 0

void stepSparkArcs(AyameSparks *effect, SparkArcs *bolt)
{
    int arc, j;
    Vec4 delta;
    for (arc = 0; arc < 20; ++arc) {
        switch (bolt->phase[arc]) {
        case 0:
            if (bolt->delay[arc]) {
                --bolt->delay[arc];
            } else {
                if (arc < 10) {
                    // This effect does not wrap the trail index when it is zero.
                    copyVector(&delta, &effect->item->trail[effect->item->trailIndex - 1][1]);
                    subtractVector(&delta, &delta, &effect->origin);
                    scaleXYZ(&delta, &delta, 0.125f);
                    RANDOM_OFFSET(bolt->velocity[arc], 16);
                    addVector(&bolt->velocity[arc], &bolt->velocity[arc], &delta);
                } else {
                    jointPosition(&delta, effect->model, 9);
                    subtractVector(&delta, &delta, &effect->origin);
                    scaleXYZ(&delta, &delta, 0.125f);
                    RANDOM_OFFSET(bolt->velocity[arc], 30);
                    addVector(&bolt->velocity[arc], &bolt->velocity[arc], &delta);
                }
                addVector(&bolt->point[arc][0], &effect->origin, &delta);
                for (j = 1; j < 8; ++j) {
                    addVector(&bolt->point[arc][j], &bolt->point[arc][j - 1], &bolt->velocity[arc]);
                    RANDOM_OFFSET(delta, 16);
                    addVector(&bolt->point[arc][j], &bolt->point[arc][j], &delta);
                }
                for (j = 0; j < 8; ++j)
                    bolt->width[arc][j] = (randomUnit() + 1) * 3;
                bolt->life[arc] = (short)(randomBelow(5) + 2);
                ++bolt->phase[arc];
            }
            break;
        case 1:
            for (j = 0; j < 8; ++j) {
                RANDOM_OFFSET(delta, 6);
                addVector(&bolt->point[arc][j], &bolt->point[arc][j], &delta);
            }
            for (j = 1; j < 7; ++j)
                bolt->width[arc][j] = (randomUnit() + 1) * 3;
            if (bolt->life[arc])
                --bolt->life[arc];
            else {
                bolt->delay[arc] = (short)randomBelow(20);
                bolt->phase[arc] = 0;
            }
        }
    }
}
