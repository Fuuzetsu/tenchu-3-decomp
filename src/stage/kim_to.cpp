#include "kim_to.h"
#include "send_effect.h"

Task *createKimTo(ModelLighting *model)
{
    KimTo *current = (KimTo *)createTask(updateKimTo, 23000, sizeof(KimTo), "KimTo");
    int i;
    if (current) {
        current->alternate = drawKimTo;
        current->group = 17;
        current->model = model;
        current->stop = 0;
        current->ribbons.phase = 0;
        current->ring.phase = 0;
        for (i = 0; i < 20; ++i)
            current->dust.phase[i] = 0;
        if (onlineSessionActive()) {
            if (isSessionHost()) {
                current->id = allocateEffectId();
                if (current->id != 255) {
                    LongEffect event;
                    memset(&event, 0, sizeof(event));
                    event.type = 87;
                    event.option = effectModelId(model);
                    event.value[0] = current->id;
                    recordEffect(&event, 0);
                }
            } else {
                current->id = recordedEffectId;
            }
        }
    } else {
        // Retail stores the invalid ID on the failed allocation path.
        current->id = 255;
    }
    for (i = 0; i < 4; ++i)
        createTornado(&model->position, &model->rotation, &current->stop);
    return current;
}

void stopKimTo(KimTo *effect)
{
    effect->stop = 1;
    if (onlineSessionActive() && isSessionHost() && effect->id != 255) {
        LongEffect event;
        freeEffectId(effect->id);
        memset(&event, 0, sizeof(event));
        event.type = 88;
        event.value[0] = effect->id;
        recordEffect(&event, 0);
    }
}

void updateKimTo(void *data)
{
    KimTo *current = (KimTo *)data;
    if ((stageSignals & EndStage) || current->stop || (current->model->renderFlags & 0x400)) {
        if (!current->stop)
            current->stop = 1;
        destroyTask((Task *)data);
        return;
    }
    if (onlineSessionActive() && !isSessionHost() && !recordedTimers[current->id])
        stopKimTo(current);
    copyVector(&current->center, &current->model->position);
    updateKimRibbons(current, &current->ribbons);
    updateKimRing(current, &current->ring);
    updateKimDust(current, &current->dust);
}

void drawKimTo(void *data)
{
    KimTo *current = (KimTo *)data;
    drawKimRibbons(current, &current->ribbons);
    drawKimRing(current, &current->ring);
    drawKimDust(current, &current->dust);
}
