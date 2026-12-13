#include "actor_events.h"
#include "linkage.h"
#include "oni_effect.h"
#include "screen.h"

extern int effectViewIndex;
DATA_SECTION OniAura *oniAuras[2];

OniAura *createOniAura(ModelLighting *model)
{
    OniAura *current;
    if (oniAuras[0] && oniAuras[1])
        return 0;
    current = (OniAura *)createTask(updateOniAura, 23000, sizeof(OniAura), "oniKK");
    if (current) {
        current->alternate = drawOniAura;
        current->group = 17;
        current->model = model;
        current->enabled[1] = 0;
        current->enabled[0] = 0;
        current->phase = 0;
        if (!oniAuras[0])
            current->slot = 0;
        else if (!oniAuras[1])
            current->slot = 1;
    }
    oniAuras[current->slot] = current;
    return current;
}

void setModelEffect(ModelLighting *model, short first, short second)
{
    if (oniAuras[0] && oniAuras[0]->model == model) {
        oniAuras[0]->enabled[0] = first;
        oniAuras[0]->enabled[1] = second;
    } else if (oniAuras[1] && oniAuras[1]->model == model) {
        oniAuras[1]->enabled[0] = first;
        oniAuras[1]->enabled[1] = second;
    }
}

#define COPY_SAMPLE(i) \
    copyVector(&current->tip[0][i], &current->tip[0][i - 1]); \
    copyVector(&current->inner[0][i], &current->inner[0][i - 1]); \
    copyVector(&current->tip[1][i], &current->tip[1][i - 1]); \
    copyVector(&current->inner[1][i], &current->inner[1][i - 1])

void updateOniAura(void *data)
{
    OniAura *current = (OniAura *)data;
    int i;
    if ((stageSignals & EndStage) || (current->model->renderFlags & 0x400)) {
        oniAuras[current->slot] = 0;
        destroyTask((Task *)data);
        return;
    }
    jointPosition(&current->tip[0][0], current->model, 30);
    jointPosition(&current->inner[0][0], current->model, 28);
    jointPosition(&current->tip[1][0], current->model, 25);
    jointPosition(&current->inner[1][0], current->model, 23);
    switch (current->phase) {
    case 0:
        for (i = 1; i < 8; ++i) {
            COPY_SAMPLE(i);
        }
        current->subdivisions = 6;
        ++current->phase;
        break;
    case 1:
        for (i = 7; i > 0; --i) {
            COPY_SAMPLE(i);
        }
    }
    drawOniAura(data);
}

void drawOniAura(void *data)
{
    OniAura *current = (OniAura *)data;
    int count = 1, i;
    if (!current->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        if (current->enabled[0])
            renderOniAura(current, 0);
        if (current->enabled[1])
            renderOniAura(current, 1);
    }
}
