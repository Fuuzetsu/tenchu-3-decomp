#include "magic_spark.h"
#include "screen.h"
#include "send_effect.h"
#include "view.h"

extern int effectViewIndex;

void startMagicWarp(ModelLighting *model)
{
    createKWarp(model);
}

Task *createMagicSpark(ModelLighting *model)
{
    MagicSpark *current;
    int i;
    RECORD_MODEL_EFFECT(95, model);
    current = (MagicSpark *)createTask(updateMagicSpark, 23000, sizeof(MagicSpark), "Spark");
    if (current) {
        current->alternate = drawMagicSpark;
        current->group = 17;
        copyVector(&current->center, &model->position);
        current->radius = 0;
        current->flashTime = 20;
        current->life = current->flashTime + 30;
        for (i = 0; i < 10; ++i) {
            current->rays.delay[i] = 0;
            current->rays.phase[i] = 0;
        }
        for (i = 0; i < 4; ++i)
            current->bolts.phase[i] = 0;
        current->embers.phase = 0;
        createMagicCircle(&current->center);
        createSparkSmoke(&current->center);
    }
    return current;
}

Task *createCutSpark(const Vec4 *position)
{
    MagicSpark *current = (MagicSpark *)createTask(updateMagicSpark, 23000, sizeof(MagicSpark), "Spark");
    int i;
    if (current) {
        current->alternate = drawMagicSpark;
        current->group = 17;
        copyVector(&current->center, position);
        current->radius = 0;
        current->flashTime = 20;
        current->life = current->flashTime + 30;
        current->visible = 0;
        for (i = 0; i < 10; ++i) {
            current->rays.delay[i] = 0;
            current->rays.phase[i] = 0;
        }
        for (i = 0; i < 4; ++i)
            current->bolts.phase[i] = 0;
        current->embers.phase = 0;
        createMagicCircle(&current->center);
        createSparkSmoke(&current->center);
    }
    return current;
}

void updateMagicSpark(void *data)
{
    MagicSpark *current = (MagicSpark *)data;
    Vec4 color;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    if (current->flashTime) {
        color.x = 1;
        color.y = 0;
        color.z = 0;
        color.w = 1;
        addDynamicLight(&current->center, &color, 300, 1, 0);
    }
    if (current->radius < 200)
        current->radius += 20;
    if (current->flashTime)
        --current->flashTime;
    if (current->life)
        --current->life;
    if (!current->visible)
        current->visible = 1;
    if (current->flashTime) {
        updateSparkSphere(current, &current->sphere);
        updateSparkRays(current, &current->rays);
        updateSparkBolts(current, &current->bolts);
    }
    updateSparkEmbers(current, &current->embers);
    drawMagicSpark(data);
}

void drawMagicSpark(void *data)
{
    MagicSpark *current = (MagicSpark *)data;
    if (current->flashTime) {
        drawSparkSphere(current, &current->sphere);
        drawSparkRays(current, &current->rays);
        drawSparkBolts(current, &current->bolts);
    }
    drawSparkEmbers(current, &current->embers);
}

void updateSparkSphere(MagicSpark *effect, SparkSphere *sphere)
{
    sphere->radius[0] = effect->radius * 0.968f;
    sphere->radius[1] = effect->radius * 0.866f;
    sphere->radius[2] = effect->radius * 0.661f;
    if (effect->flashTime >= 10)
        sphere->alpha = 40;
    else
        sphere->alpha = (unsigned char)(effect->flashTime * 4);
}

void drawSparkSphere(MagicSpark *effect, SparkSphere *sphere)
{
    int count = 1, i;
    Vec4 axis;
    if (!effect->visible)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        if (!i)
            subtractVector(&axis, &primaryCamera->eye, &effect->center);
        else
            subtractVector(&axis, &secondaryCamera->eye, &effect->center);
        normalizedVector(&axis, &axis);
        scaleXYZ(&axis, &axis, effect->radius * 0.25f);
        addVector(&sphere->center[0], &effect->center, &axis);
        addVector(&sphere->center[1], &sphere->center[0], &axis);
        addVector(&sphere->center[2], &sphere->center[1], &axis);
        effectViewIndex = i;
        renderSparkCore(effect, sphere);
        renderSparkSphere(effect, sphere, i);
    }
}
