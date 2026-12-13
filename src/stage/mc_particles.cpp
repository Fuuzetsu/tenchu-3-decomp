#include "mc_gun.h"

McSparks *createMcSparks(const Vec4 *position, const Vec4 *direction)
{
    McSparks *current = (McSparks *)createTask(updateMcSparks, 23000, sizeof(McSparks), "MGspk");
    int i;
    if (current) {
        current->alternate = drawMcSparks;
        current->group = 17;
        for (i = 0; i < 10; ++i) {
            copyVector(&current->start[i], position);
            scaleXYZ(&current->end[i], direction, 20);
            addVector(&current->end[i], &current->start[i], &current->end[i]);
        }
        current->phase = 0;
        current->timer = 10;
    }
    return current;
}

void updateMcSparks(void *data)
{
    McSparks *current = (McSparks *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        for (i = 0; i < 10; ++i) {
            delta.x = (randomUnit() + -0.5f) * 4;
            delta.y = (randomUnit() + -0.5f) * 4;
            delta.z = (randomUnit() + -0.5f) * 4;
            delta.w = 0;
            addVector(&current->start[i], &current->start[i], &delta);
            scaleXYZ(&delta, &delta, 3);
            addVector(&current->end[i], &current->end[i], &delta);
            current->alpha[i] = 100;
        }
        ++current->phase;
        break;
    case 1:
        for (i = 0; i < 10; ++i) {
            if (current->alpha[i] >= 10)
                current->alpha[i] -= 10;
            else
                current->alpha[i] = 0;
        }
    }
    if (current->timer)
        --current->timer;
    drawMcSparks(data);
}

McFlash *createMcFlash(const Vec4 *position, const Vec4 *direction)
{
    McFlash *current = (McFlash *)createTask(updateMcFlash, 23000, sizeof(McFlash), "MGfir");
    int i;
    if (current) {
        current->alternate = drawMcFlash;
        current->group = 17;
        for (i = 0; i < 4; ++i) {
            copyVector(&current->position[i], position);
            scaleXYZ(&current->velocity[i], direction, 0.5f);
        }
        current->phase = 0;
        current->timer = 30;
    }
    return current;
}

void updateMcFlash(void *data)
{
    McFlash *current = (McFlash *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        for (i = 0; i < 4; ++i) {
            delta.x = (randomUnit() + -0.5f) * 4;
            delta.y = (randomUnit() + -0.5f) * 4;
            delta.z = (randomUnit() + -0.5f) * 4;
            delta.w = 0;
            addVector(&current->position[i], &current->position[i], &delta);
            current->tile[i] = (short)randomBelow(4);
            current->radius[i] = randomUnit() * 5 + 5;
            current->alpha[i] = 100;
        }
        ++current->phase;
        break;
    case 1:
        for (i = 0; i < 4; ++i) {
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->radius[i] += 0.5f;
            if (current->alpha[i] >= 10)
                current->alpha[i] -= 10;
            else
                current->alpha[i] = 0;
        }
    }
    if (current->timer)
        --current->timer;
    drawMcFlash(data);
}

McSmoke *createMcSmoke(const Vec4 *position, const Vec4 *direction)
{
    McSmoke *current = (McSmoke *)createTask(updateMcSmoke, 23000, sizeof(McSmoke), "MGsmk");
    int i;
    if (current) {
        current->alternate = drawMcSmoke;
        current->group = 17;
        for (i = 0; i < 6; ++i) {
            copyVector(&current->position[i], position);
            copyVector(&current->velocity[i], direction);
            current->phase[i] = 0;
        }
        current->timer = 60;
    }
    return current;
}

void updateMcSmoke(void *data)
{
    McSmoke *current = (McSmoke *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 6; ++i) {
        switch (current->phase[i]) {
        case 0:
            delta.x = randomUnit() + -0.5f;
            delta.y = randomUnit() + -0.5f;
            delta.z = randomUnit() + -0.5f;
            delta.w = 0;
            addVector(&current->velocity[i], &current->velocity[i], &delta);
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->tile[i] = (short)randomBelow(4);
            current->radius[i] = randomUnit() * 10 + 15;
            current->life[i] = (short)randomBelow(current->timer);
            current->alpha[i] = (unsigned char)current->life[i];
            ++current->phase[i];
            break;
        case 1:
            current->velocity[i].y -= 0.05f;
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->radius[i] += 1;
            if (current->life[i])
                --current->life[i];
            else
                current->phase[i] = 0;
            current->alpha[i] = (unsigned char)current->life[i];
        }
    }
    if (current->timer)
        --current->timer;
    drawMcSmoke(data);
}

McGas *createMcGas(const Vec4 *position, const Vec4 *direction)
{
    McGas *current = (McGas *)createTask(updateMcGas, 23000, sizeof(McGas), "MGgas");
    int i;
    if (current) {
        current->alternate = drawMcGas;
        current->group = 17;
        for (i = 0; i < 8; ++i) {
            scaleXYZ(&current->velocity[i], direction, -3);
            addVector(&current->position[i], position, &current->velocity[i]);
            current->phase[i] = 0;
        }
        current->timer = 120;
    }
    return current;
}

void updateMcGas(void *data)
{
    McGas *current = (McGas *)data;
    int i;
    Vec4 delta;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 8; ++i) {
        switch (current->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * 2;
            delta.y = (randomUnit() + -0.5f) * 2;
            delta.z = (randomUnit() + -0.5f) * 2;
            delta.w = 0;
            addVector(&current->velocity[i], &current->velocity[i], &delta);
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->tile[i] = (short)randomBelow(4);
            current->radius[i] = randomUnit() * 15 + 15;
            current->life[i] = (short)randomBelow(current->timer);
            current->alpha[i] = (unsigned char)(current->life[i] / 2);
            ++current->phase[i];
            break;
        case 1:
            scaleXYZ(&current->velocity[i], &current->velocity[i], 0.98f);
            addVector(&current->position[i], &current->position[i], &current->velocity[i]);
            current->radius[i] += 0.5f;
            if (current->life[i])
                --current->life[i];
            else
                current->phase[i] = 0;
            current->alpha[i] = (unsigned char)(current->life[i] / 2);
        }
    }
    if (current->timer)
        --current->timer;
    drawMcGas(data);
}
