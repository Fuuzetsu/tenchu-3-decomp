#include "pool_area.h"
#include "view.h"
#include "waterfall.h"

#define START_PARTICLES(type, updateFn, drawFn, name, count) \
    type *current = (type *)createTask(updateFn, 23000, sizeof(type), name); \
    int i; \
    if (current) { \
        if (currentStage == 4) \
            current->areaMask = stage4EffectMask(center); \
        else \
            current->areaMask = 0; \
        current->alternate = drawFn; \
        current->group = 17; \
        copyVector(&current->center, center); \
        current->center.w = 1; \
        for (i = 0; i < count; ++i) \
            current->phase[i] = 0; \
    } \
    return current

PoolSpray *createPoolSpray(const Vec4 *center)
{
    START_PARTICLES(PoolSpray, updatePoolSpray, drawPoolSpray, "fallSP", 15);
}

void updatePoolSpray(void *data)
{
    PoolSpray *current = (PoolSpray *)data;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 2500) {
        for (i = 0; i < 15; ++i) {
            switch (current->phase[i]) {
            case 0:
                copyVector(&current->position[i], &current->center);
                current->position[i].x += (randomUnit() + -0.5f) * 200;
                current->position[i].z += (randomUnit() + -0.5f) * 200;
                current->velocity[i].x = randomUnit() + -0.5f;
                current->velocity[i].y = randomUnit() + -1;
                current->velocity[i].z = randomUnit() + -0.5f;
                current->velocity[i].w = 0;
                current->life[i] = (short)randomBelow(40);
                current->size[i] = randomUnit() * 90 + 90;
                current->tile[i] = (short)randomBelow(4);
                current->alpha[i] = (unsigned char)(current->life[i] * 2);
                ++current->phase[i];
                break;
            case 1:
                current->velocity[i].y += 0.2f;
                addVector(&current->position[i], &current->position[i], &current->velocity[i]);
                if (current->life[i])
                    --current->life[i];
                current->size[i] += 4;
                if (!(current->life[i] % 10)) {
                    current->tile[i] += 1;
                    if (current->tile[i] > 3)
                        current->tile[i] = 0;
                }
                if (current->alpha[i] >= 2)
                    current->alpha[i] -= 2;
                if (!current->life[i])
                    current->phase[i] = 0;
            }
        }
        drawPoolSpray(data);
    }
}

void drawPoolSpray(void *data)
{
    PoolSpray *current = (PoolSpray *)data;
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 2500)
        renderPoolSpray(current);
}

PoolMist *createPoolMist(const Vec4 *center)
{
    START_PARTICLES(PoolMist, updatePoolMist, drawPoolMist, "fallMist", 10);
}

void updatePoolMist(void *data)
{
    PoolMist *current = (PoolMist *)data;
    int i;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 2500) {
        for (i = 0; i < 10; ++i) {
            switch (current->phase[i]) {
            case 0:
                copyVector(&current->position[i], &current->center);
                current->position[i].x += (randomUnit() + -0.5f) * 300;
                current->position[i].z += (randomUnit() + -0.5f) * 300;
                current->velocity[i].x = randomUnit() + -0.5f;
                current->velocity[i].y = (randomUnit() + -1) * 2;
                current->velocity[i].z = randomUnit() + -0.5f;
                current->velocity[i].w = 0;
                current->life[i] = (short)(randomBelow(200) + 200);
                current->size[i] = randomUnit() * 100 + 200;
                current->tile[i] = (short)randomBelow(4);
                current->alpha[i] = (unsigned char)(current->life[i] / 20);
                ++current->phase[i];
                break;
            case 1:
                addVector(&current->position[i], &current->position[i], &current->velocity[i]);
                if (current->life[i])
                    --current->life[i];
                if (!(current->life[i] % 4)) {
                    ++current->tile[i];
                    if (current->tile[i] > 3)
                        current->tile[i] = 0;
                }
                if (current->alpha[i] >= 1 && !(current->life[i] % 20))
                    current->alpha[i] -= 1;
                if (!current->life[i])
                    current->phase[i] = 0;
            }
        }
        drawPoolMist(data);
    }
}

void drawPoolMist(void *data)
{
    PoolMist *current = (PoolMist *)data;
    CHECK_POOL_AREA(current);
    if (distanceXYZ(&current->center, &primaryCamera->eye) < 2500)
        renderPoolMist(current);
}
