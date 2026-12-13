#include "arm_effect.h"
#include "lighting.h"
#include "screen.h"
#include "send_effect.h"
#include "spark_jitter.h"

Task *createArmSpark(ModelLighting *model, ModelLighting *target)
{
    ArmSpark *current;
    int i;
    if (onlineSessionActive() && isSessionHost()) {
        LongEffect event;
        memset(&event, 0, sizeof(event));
        event.type = 97;
        event.option = effectModelId(model);
        event.value[3] = effectModelId(target);
        recordEffect(&event, 1);
    }
    current = (ArmSpark *)createTask(updateArmSpark, 23000, sizeof(ArmSpark), "ArmSp");
    if (current) {
        current->alternate = drawArmSpark;
        current->group = 17;
        current->model = model;
        current->target = target;
        current->active = 1;
        current->step = 0;
        current->phase = 0;
        current->life = 200;
        for (i = 0; i < 20; ++i) {
            current->arcs.delay[i] = 0;
            current->arcs.phase[i] = 0;
        }
    }
    return current;
}

void updateArmSpark(void *data)
{
    ArmSpark *current = (ArmSpark *)data;
    Vec4 from, tip;
    if ((stageSignals & EndStage) || !current->life || (current->model->renderFlags & 0x400)) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        jointPosition(&from, current->model, 17);
        jointPosition(&tip, current->model, 18);
        subtractVector(&current->center, &tip, &from);
        scaleXYZ(&current->center, &current->center, current->step * 0.1f);
        addVector(&current->center, &current->center, &from);
        ++current->step;
        if (current->step > 9) {
            current->step = 0;
            ++current->phase;
        }
        break;
    case 1:
        jointPosition(&from, current->model, 18);
        jointPosition(&tip, current->model, 6);
        subtractVector(&current->center, &tip, &from);
        scaleXYZ(&current->center, &current->center, current->step * 0.1f);
        addVector(&current->center, &current->center, &from);
        ++current->step;
        if (current->step > 9)
            ++current->phase;
        break;
    case 2:
        jointPosition(&current->center, current->model, 6);
        break;
    }
    if (current->life && current->active)
        --current->life;
    updateArmArcs(current, &current->arcs);
    drawArmSpark(data);
}

void drawArmSpark(void *data)
{
    ArmSpark *current = (ArmSpark *)data;
    if (!current->step)
        return;
    drawArmArcs(current, &current->arcs);
}

void updateArmArcs(ArmSpark *effect, ArmArcs *bolt)
{
    int arc, j;
    Vec4 delta;
    for (arc = 0; arc < 20; ++arc) {
        switch (bolt->phase[arc]) {
        case 0:
            if (bolt->delay[arc])
                --bolt->delay[arc];
            else {
                // Both sets are updated even while the second set is hidden.
                if (arc < 10) {
                    jointPosition(&delta, effect->model, 9);
                    subtractVector(&delta, &delta, &effect->center);
                    scaleXYZ(&delta, &delta, 0.125f);
                    SPARK_JITTER(bolt->step[arc], 16);
                    addVector(&bolt->step[arc], &bolt->step[arc], &delta);
                } else {
                    jointPosition(&delta, effect->target, 20);
                    subtractVector(&delta, &delta, &effect->center);
                    scaleXYZ(&delta, &delta, 0.25f);
                    SPARK_JITTER(bolt->step[arc], 30);
                    addVector(&bolt->step[arc], &bolt->step[arc], &delta);
                }
                addVector(&bolt->point[arc][0], &effect->center, &delta);
                for (j = 1; j < 8; ++j) {
                    addVector(&bolt->point[arc][j], &bolt->point[arc][j - 1], &bolt->step[arc]);
                    SPARK_JITTER(delta, 16);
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
                SPARK_JITTER(delta, 6);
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

void drawArmArcs(ArmSpark *effect, ArmArcs *bolt)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        renderArmArcs(effect, bolt, i);
        renderArmPoints(effect, bolt, i);
    }
}
