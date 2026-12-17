#include "item_light.h"
#include "lighting.h"
#include "screen.h"
#include "send_effect.h"

void createItemLight(Vec4 *position)
{
    int p;
    ItemFragments *flakes;
    ItemSparks *lines;
    ItemSmoke *haze;
    ItemFlash *flash;
    RECORD_POINT_EFFECT(6, position);
    flash = (ItemFlash *)createTask(updateItemFlash, 23000, sizeof(ItemFlash), "ItmLi");
    if (flash) {
        flash->alternate = drawItemFlash;
        flash->group = 17;
        copyVector(&flash->origin, position);
        flash->timer = 4;
        flash->phase = 0;
    }
    haze = (ItemSmoke *)createTask(updateItemSmoke, 23000, sizeof(ItemSmoke), "ItmHS");
    if (haze) {
        haze->alternate = drawItemSmoke;
        haze->group = 17;
        copyVector(&haze->origin, position);
        haze->timer = 25;
        for (p = 0; p < 5; ++p)
            haze->phase[p] = 0;
    }
    lines = (ItemSparks *)createTask(updateItemSparks, 23000, sizeof(ItemSparks), "ItmSp");
    if (lines) {
        lines->alternate = drawItemSparks;
        lines->group = 17;
        copyVector(&lines->origin, position);
        lines->timer = 17;
        for (p = 0; p < 20; ++p)
            lines->phase[p] = 0;
    }
    // Only the first ten phase flags count toward the requested task size.
    flakes = (ItemFragments *)createTask(updateItemFragments, 23000,
                                        sizeof(ItemFragments) - 10 * sizeof(short), "ItmHK");
    if (flakes) {
        flakes->alternate = drawItemFragments;
        flakes->group = 17;
        copyVector(&flakes->origin, position);
        flakes->timer = 34;
        for (p = 0; p < 10; ++p)
            flakes->phase[p] = 0;
    }
}

void updateItemFlash(void *data)
{
    ItemFlash *current = (ItemFlash *)data;
    Vec4 color;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    switch (current->phase) {
    case 0:
        color.x = 2.4f;
        color.y = 2.4f;
        color.z = 2;
        color.w = 3;
        addDynamicLight(&current->origin, &color, 100, 1, 0);
        current->alpha = 200;
        current->radius = 16;
        ++current->phase;
        break;
    case 1:
        current->alpha -= 50;
        current->radius -= 2;
    }
    drawItemFlash(data);
    if (current->timer)
        --current->timer;
}

void updateItemSmoke(void *data)
{
    ItemSmoke *current = (ItemSmoke *)data;
#define RISE_BIAS -0.8f
#define PUFF_LIFE 15
#define MIN_ALPHA 10
#define PUFF_RADIUS randomUnit() * 20 + 10
#include "impact_smoke.inl"
    drawItemSmoke(data);
    if (current->timer)
        --current->timer;
}

void updateItemSparks(void *data)
{
    ItemSparks *current = (ItemSparks *)data;
#define SPARK_SPEED 6
#define SPARK_LIFE 15
#include "impact_sparks.inl"
    drawItemSparks(data);
    if (current->timer)
        --current->timer;
}

void updateItemFragments(void *data)
{
    ItemFragments *current = (ItemFragments *)data;
    int i;
    if ((stageSignals & EndStage) || !current->timer) {
        destroyTask((Task *)data);
        return;
    }
    for (i = 0; i < 10; ++i) {
        switch (current->phase[i]) {
        case 0:
            current->velocity[i].x = (randomUnit() + -0.5f) * 5;
            current->velocity[i].y = (randomUnit() + -0.5f) * 5;
            current->velocity[i].z = (randomUnit() + -0.5f) * 5;
            current->velocity[i].w = 0;
            copyVector(&current->point[i][0], &current->origin);
            addVector(&current->point[i][1], &current->point[i][0], &current->velocity[i]);
            current->alpha[i] = (unsigned char)(randomBelow(16) + 239);
            current->life[i] = randomBelow(28);
            ++current->phase[i];
            break;
        case 1:
            current->velocity[i].y += 0.1f;
            if (current->velocity[i].y < -1)
                scaleXYZ(&current->velocity[i], &current->velocity[i], 0.9f);
            copyVector(&current->point[i][0], &current->point[i][1]);
            addVector(&current->point[i][1], &current->point[i][1], &current->velocity[i]);
            if (current->life[i])
                --current->life[i];
            else if (current->timer > 28)
                current->phase[i] = 0;
            if (current->alpha[i] >= 5)
                current->alpha[i] -= 5;
            else
                current->alpha[i] = 0;
        }
    }
    drawItemFragments(data);
    if (current->timer)
        --current->timer;
}
