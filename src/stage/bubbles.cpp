#include "model_draw.h"
#include "model_effects.h"
#include "stage.h"
#include "surface_effects.h"

Bubbles *createBubbles(ModelLighting *model, float *health)
{
    Bubbles *bubbles;
    if (currentStage == 26)
        return 0;
    if (currentStage == 27)
        return 0;
    bubbles = (Bubbles *)createTask(updateBubbles, 23000, sizeof(Bubbles), "bubble");
    if (bubbles) {
        bubbles->group = 17;
        bubbles->model = model;
        bubbles->health = health;
        bubbles->timer = 0;
    }
    return bubbles;
}

void updateBubbles(void *task)
{
    Bubbles *bubbles = (Bubbles *)task;
    float height;
    if ((stageSignals & EndStage) || (bubbles->model->renderFlags & 0x400)) {
        destroyTask((Task *)task);
        return;
    }
    if ((bubbles->model->submittedFrame == renderFrame) == 0)
        return;
    if (*bubbles->health < 1)
        return;
    if (++bubbles->timer >= 20)
        bubbles->timer = 0;
    if (!bubbles->timer && waterRegion(&bubbles->model->position, &height) > 0)
        createFootWaterSplash(&bubbles->model->position, height - 1, bubbles->model, 0, 0);
}
