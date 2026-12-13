#include "mission_event.h"
#include "water_pillar.h"

Task *createWaterfallSpray()
{
    WaterfallSpray *current = (WaterfallSpray *)createTask(updateWaterfallSpray, 23010, sizeof(WaterfallSpray), "Fsb26");
    int i;
    if (current) {
        current->alternate = drawWaterfallSpray;
        current->group = 17;
        for (i = 0; i < 100; ++i)
            current->phase[i] = 0;
    }
    return current;
}

void updateWaterfallSpray(void *data)
{
    WaterfallSpray *current = (WaterfallSpray *)data;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 100; ++i) {
        switch (current->phase[i]) {
        case 0:
            copyVector(&current->position[i], &waterfallSource);
            current->position[i].x += (randomUnit() + -0.5f) * 300;
            current->position[i].y += randomUnit() * 10;
            current->position[i].z -= randomUnit() * 100;
            current->velocity[i].x = 0;
            current->velocity[i].y = 0;
            current->velocity[i].z = randomUnit() * 2 + 2.6f;
            current->velocity[i].w = 0;
            current->tile[i] = (short)randomBelow(6);
            current->size[i] = randomUnit() * 6 + 10;
            current->timer[i] = (short)randomBelow(50);
            ++current->phase[i];
            break;
        case 1:
            current->velocity[i].y += 0.2f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            if (!(current->timer[i] % 10) && current->tile[i] < 3)
                ++current->tile[i];
            current->size[i] += 2;
            current->alpha[i] = (unsigned char)current->timer[i];
            if (current->timer[i])
                --current->timer[i];
            else
                current->phase[i] = 0;
        }
    }
    drawWaterfallSpray(data);
}

void drawWaterfallSpray(void *data)
{
    WaterfallSpray *current = (WaterfallSpray *)data;
    renderWaterfallSpray(current);
}
