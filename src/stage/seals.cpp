#include "linkage.h"
#include "seals.h"
#include "stage_resources.h"
#include "view.h"

DATA_SECTION Vec4 sealSites[5] = {
    {5946, -1227, -4135, 1}, {7846, -320, -12533, 1}, {9242, -466, -8841, 1},
    {4853, -1223.3f, -11338, 1}, {3140, -1223, -9938, 1}
};

Seals *startSeals()
{
    Seals *current;
    int i, j;
    if (stageLayout != 1)
        return 0;
    current = (Seals *)createTask(updateSeals, 23000, sizeof(Seals), "SealS");
    if (current) {
        current->alternate = drawSeals;
        current->group = 17;
        for (i = 0; i < 5; ++i) {
            for (j = 0; j < 6; ++j)
                current->smoke[i].phase[j] = 0;
            current->lights[i].phase = 0;
            current->glow[i] = createFixedSphere(&sealSites[i], 80, 0x08000f78, 0);
        }
    }
    return current;
}

void updateSeals(void *data)
{
    Seals *current = (Seals *)data;
    int i;
    if (stageSignals & EndStage) {
        for (i = 0; i < 5; ++i)
            current->glow[i]->stop = 1;
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 5; ++i) {
        updateSealSmoke(current, &current->smoke[i], i);
        updateSealLights(current, &current->lights[i], i);
    }
    drawSeals(data);
}

void drawSeals(void *data)
{
    Seals *current = (Seals *)data;
    int i;
    for (i = 0; i < 5; ++i) {
        drawSealSmoke(current, &current->smoke[i], i);
        drawSealLights(current, &current->lights[i], i);
    }
}

void updateSealSmoke(Seals *, SealSmoke *smoke, int site)
{
    int i;
    Vec4 offset;
    if (distanceSquared(&sealSites[site], &primaryCamera->target) > 9000000)
        return;
    for (i = 0; i < 6; ++i) {
        switch (smoke->phase[i]) {
        case 0:
            offset.x = (randomUnit() + -0.5f) * 30;
            offset.y = 0;
            offset.z = (randomUnit() + -0.5f) * 30;
            offset.w = 0;
            addVector(&smoke->position[i], &sealSites[site], &offset);
            smoke->velocity[i].x = 0;
            smoke->velocity[i].y = -randomUnit() * 0.5f - 0.4f;
            smoke->velocity[i].z = 0;
            smoke->velocity[i].w = 0;
            smoke->tile[i] = randomBelow(4);
            smoke->radius[i] = randomUnit() * 16 + 20;
            smoke->alpha[i] = 0;
            smoke->life[i] = randomBelow(20);
            ++smoke->phase[i];
            break;
        case 1:
            smoke->velocity[i].y -= 0.05f;
            smoke->velocity[i].x += (randomUnit() + -0.5f) * 0.4f;
            smoke->velocity[i].z += (randomUnit() + -0.5f) * 0.4f;
            addVector(&smoke->position[i], &smoke->position[i], &smoke->velocity[i]);
            if (!(smoke->life[i] % 5))
                ++smoke->tile[i];
            if (smoke->tile[i] > 3)
                smoke->tile[i] -= 4;
            smoke->alpha[i] += 2;
            if (smoke->alpha[i] > smoke->life[i] * 2)
                smoke->alpha[i] = (unsigned char)(smoke->life[i] * 2);
            if (smoke->life[i])
                --smoke->life[i];
            else
                smoke->phase[i] = 0;
        }
    }
}

void updateSealLights(Seals *, SealLights *lights, int site)
{
    int i;
    if (distanceSquared(&sealSites[site], &primaryCamera->target) > 9000000)
        return;
    switch (lights->phase) {
    case 0:
        for (i = 0; i < 6; ++i) {
            lights->distance[i] = 20;
            lights->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            lights->speed[i] = 0;
            lights->height[i] = -20;
            lights->rise[i] = 0;
            lights->radius[i] = randomUnit() * 6 + 6;
            lights->position[i].w = 1;
            lights->frame[i] = randomBelow(10);
        }
        ++lights->phase;
        break;
    case 1:
        for (i = 0; i < 6; ++i) {
            lights->distance[i] += randomUnit() + -0.5f;
            if (lights->distance[i] > 120)
                lights->distance[i] = 120;
            if (lights->distance[i] < 50)
                lights->distance[i] = 50;
            lights->speed[i] += (randomUnit() + -0.5f) * 0.02f;
            if (lights->speed[i] > 0.1f)
                lights->speed[i] -= 0.01f;
            if (lights->speed[i] < 0.01f)
                lights->speed[i] += 0.01f;
            lights->angle[i] = wrapAngle(lights->angle[i] + lights->speed[i]);
            lights->rise[i] += randomUnit() + -0.5f;
            lights->height[i] += lights->rise[i];
            if (lights->height[i] > 0)
                lights->height[i] = 0;
            if (lights->height[i] < -50)
                lights->height[i] = -50;
            lights->position[i].x = sealSites[site].x + cosine(lights->angle[i]) * lights->distance[i];
            lights->position[i].z = sealSites[site].z + sine(lights->angle[i]) * lights->distance[i];
            lights->position[i].y = sealSites[site].y + lights->height[i];
            if (lights->frame[i] < 9)
                ++lights->frame[i];
            else
                lights->frame[i] = 0;
        }
    }
}
