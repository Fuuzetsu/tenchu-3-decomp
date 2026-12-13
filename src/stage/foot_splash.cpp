#include "model_motion.h"
#include "screen.h"
#include "stage.h"
#include "surface_effects.h"

extern int effectViewIndex;

void createFootWaterSplash(const Vec4 *position, float height, ModelLighting *model, unsigned char direction, unsigned char mode)
{
    FootWaterSplash *ripples;
    float amount, angle, heightScale, delta;
    if (height > position->y)
        return;
    ripples = (FootWaterSplash *)createTask(updateFootWaterSplash, 23000, sizeof(FootWaterSplash), "FootWaterSplash");
    if (ripples) {
        ripples->alternate = drawFootWaterSplash;
        ripples->group = 17;
        ripples->direction = direction;
        ripples->mode = mode;
        delta = height - position->y;
        jointPosition(&ripples->position[0], model, 8);
        heightScale = (ripples->position[0].y - position->y) / 90;
        if (delta > 65 * heightScale) {
            ripples->life = 40;
            ripples->count = 2;
            if (delta > 35 * heightScale) {
                jointPosition(&ripples->position[0], model, 29);
                jointPosition(&ripples->position[1], model, 24);
                ripples->radius = 15;
                ripples->growth = 0.5f;
            } else {
                jointPosition(&ripples->position[0], model, 28);
                jointPosition(&ripples->position[1], model, 23);
                ripples->radius = 30;
                ripples->growth = 0.5f;
            }
            ripples->position[0].y = height;
            ripples->position[1].y = height;
            ripples->tile[0] = (unsigned char)randomBelow(4);
            ripples->tile[1] = (unsigned char)randomBelow(4);
        } else {
            ripples->life = 60;
            ripples->count = 1;
            ripples->position[0].y = height;
            ripples->radius = 45;
            ripples->growth = 0.5f;
            ripples->tile[0] = (unsigned char)randomBelow(4);
        }
        if (ripples->direction) {
            angle = (ripples->direction - 1) * 0.78539819f;
            amount = 1;
            ripples->drift.x = sine(angle) * amount;
            ripples->drift.y = 0;
            ripples->drift.z = cosine(angle) * amount;
            ripples->drift.w = 1;
        }
    }
}

void updateFootWaterSplash(void *task)
{
    FootWaterSplash *ripples = (FootWaterSplash *)task;
    --ripples->life;
    ripples->radius += ripples->growth;
    if (ripples->direction) {
        if (ripples->count > 1) {
            addVector(&ripples->position[0], &ripples->position[0], &ripples->drift);
            addVector(&ripples->position[1], &ripples->position[1], &ripples->drift);
        } else
            addVector(&ripples->position[0], &ripples->position[0], &ripples->drift);
    }
    drawFootWaterSplash(task);
}

void drawFootWaterSplash(void *task)
{
    FootWaterSplash *ripples = (FootWaterSplash *)task;
    if ((stageSignals & EndStage) || !ripples->life) {
        destroyTask(ripples);
        return;
    }
    if (!(gameFlags & SplitScreen)) {
        effectViewIndex = 0;
        renderFootWaterSplash(ripples);
    } else {
        effectViewIndex = 0;
        renderFootWaterSplash(ripples);
        effectViewIndex = 1;
        renderFootWaterSplash(ripples);
    }
}
