#include "cut_explosion.h"
#include "lighting.h"

CutExplosion *createCutExplosion(const Vec4 *position, short delay)
{
    CutExplosion *current = (CutExplosion *)createTask(updateCutExplosion, 23000, sizeof(CutExplosion), "cExpl");
    int i;
    if (current) {
        current->alternate = drawCutExplosion;
        current->group = 17;
        copyVector(&current->position, position);
        current->time = (short)(delay + 90);
        current->extent.x = 30;
        current->extent.y = 30;
        current->extent.z = 30;
        current->extent.w = 0;
        current->stop = 0;
        for (i = 0; i < 20; ++i)
            current->fire.phase[i] = 0;
        for (i = 0; i < 12; ++i) {
            current->haze.life[i] = 5;
            current->haze.phase[i] = 0;
        }
        for (i = 0; i < 20; ++i) {
            current->smoke.life[i] = 10;
            current->smoke.phase[i] = 0;
        }
        for (i = 0; i < 12; ++i)
            current->shadows.phase[i] = 0;
    }
    return current;
}

void updateCutExplosion(void *data)
{
    Vec4 color;
    CutExplosion *effect = (CutExplosion *)data;
    if ((stageSignals & EndStage) || !effect->time || effect->stop) {
        destroyTask((Task *)data);
        return;
    }
    if (effect->time)
        --effect->time;
    if (effect->time > 90 && currentStage != 7) {
        color.x = 1;
        color.y = 0.8f;
        color.z = 0;
        color.w = 1;
        addDynamicLight(&effect->position, &color, 800, 1, 0);
    }
    stepBlastHaze(effect, &effect->haze);
    stepBlastFire(effect, &effect->fire);
    stepBlastSmoke(effect, &effect->smoke);
    stepBlastShadows(effect, &effect->shadows);
    drawCutExplosion(data);
}

void drawCutExplosion(void *data)
{
    CutExplosion *effect = (CutExplosion *)data;
    drawBlastHaze(effect, &effect->haze);
    drawBlastFire(effect, &effect->fire);
    drawBlastSmoke(effect, &effect->smoke);
    drawBlastShadows(effect, &effect->shadows);
}
