#include "lava.h"
#include "screen.h"
#include "stage.h"
#include "view.h"

LavaSpray *createLavaSpray(const Vec4 *center, short life)
{
    LavaSpray *current = (LavaSpray *)createTask(updateLavaSpray, 23000, sizeof(LavaSpray), "LvSpr");
    int i;
    if (current) {
        current->alternate = drawLavaSpray;
        current->group = 17;
        copyVector(&current->center, center);
        for (i = 0; i < 16; ++i) {
            current->angle[i] = 0;
            current->spin[i] = 0;
            current->phase[i] = 0;
        }
        current->life = life;
    }
    return current;
}

void updateLavaSpray(void *data)
{
    LavaSpray *current = (LavaSpray *)data;
    int i;
    Vec4 drift;
    if ((stageSignals & EndStage) || !current->life) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 16; ++i) {
        switch (current->phase[i]) {
        case 0:
            drift.x = (randomUnit() + -0.5f) * 50;
            drift.y = 0;
            drift.z = (randomUnit() + -0.5f) * 50;
            drift.w = 0;
            addVector(&current->position[i], &current->center, &drift);
            current->velocity[i].x = (randomUnit() + -0.5f) * 3;
            current->velocity[i].y = (randomUnit() + -2.0f) * 1.5f;
            current->velocity[i].z = (randomUnit() + -0.5f) * 3;
            current->velocity[i].w = 0;
            current->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            current->spin[i] = (randomUnit() + -0.5f) * 0.02f;
            current->tile[i] = (short)randomBelow(3);
            current->size[i] = randomUnit() * 5 + 5;
            current->alpha[i] = 0;
            current->timer[i] = (short)randomBelow(60);
            ++current->phase[i];
            break;
        case 1:
            scaleXYZ(&current->velocity[i], &current->velocity[i], 0.95f);
            current->velocity[i].y += 0.05f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->angle[i] = wrapAngle(current->angle[i] + current->spin[i]);
            if (current->tile[i] < 3 && !(current->timer[i] % 15))
                ++current->tile[i];
            current->size[i] += 0.6f;
            current->alpha[i] = (unsigned char)(current->timer[i] * 4);
            if (current->timer[i])
                --current->timer[i];
            else if (current->life > 60)
                current->phase[i] = 0;
        }
    }
    if (current->life)
        --current->life;
    drawLavaSpray(data);
}

void drawLavaSpray(void *data)
{
    LavaSpray *current = (LavaSpray *)data;
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderLavaSpray(current, i);
}

LavaSmoke *startLavaSmoke()
{
    LavaSmoke *current = (LavaSmoke *)createTask(updateLavaSmoke, 23000, sizeof(LavaSmoke), "lavaS");
    int i;
    if (current) {
        current->alternate = drawLavaSmoke;
        current->group = 17;
        for (i = 0; i < 50; ++i) {
            current->timer[i] = (short)(i * 4);
            current->phase[i] = 0;
        }
    }
    return current;
}

void updateLavaSmoke(void *data)
{
    LavaSmoke *current = (LavaSmoke *)data;
    int i;
    Vec4 drift;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    if (primaryCamera->target.y < -1250)
        return;
    if (primaryCamera->eye.z < -2700) {
        current->center.x = 1500;
        current->center.y = -50;
        current->center.z = -4200;
        current->center.w = 1;
    } else {
        current->center.x = 2150;
        current->center.y = -630;
        current->center.z = -2300;
        current->center.w = 1;
    }
    for (i = 0; i < 50; ++i) {
        switch (current->phase[i]) {
        case 0:
            drift.x = (randomUnit() + -0.5f) * 60;
            drift.y = 0;
            drift.z = (randomUnit() + -0.5f) * 60;
            drift.w = 0;
            addVector(&current->position[i], &current->center, &drift);
            current->velocity[i].x = (randomUnit() + -0.5f) * 1;
            current->velocity[i].y = (randomUnit() + -1.5f) * 2;
            current->velocity[i].z = (randomUnit() + -0.5f) * 2;
            current->velocity[i].w = 0;
            current->tile[i] = (short)randomBelow(4);
            current->size[i] = randomUnit() * 30 + 60;
            current->alpha[i] = 0;
            ++current->phase[i];
            break;
        case 1:
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->size[i] += 0.8f;
            current->alpha[i] = (unsigned char)(current->timer[i] / 4);
            if (current->timer[i])
                --current->timer[i];
            else {
                current->timer[i] = 200;
                current->phase[i] = 0;
            }
        }
    }
    drawLavaSmoke(data);
}

void drawLavaSmoke(void *data)
{
    LavaSmoke *current = (LavaSmoke *)data;
    if (primaryCamera->target.y < -1250)
        return;
    renderLavaSmoke(current);
}
