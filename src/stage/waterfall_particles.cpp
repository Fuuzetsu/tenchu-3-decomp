#include "mission_event.h"
#include "waterfall.h"

void updateWaterfallMist(Waterfall *fall, WaterfallMist *mist)
{
    int i;
    Vec4 drift;
    for (i = 0; i < 200; ++i) {
        switch (mist->phase[i]) {
        case 0:
            drift.x = (randomUnit() + -0.5f) * 3000;
            drift.y = 300;
            drift.z = (randomUnit() + -0.5f) * 3000;
            drift.w = 0;
            addVector(&mist->position[i], &fall->pool, &drift);
            mist->radius[i] = distanceXZ(&fall->pool, &mist->position[i]);
            if (mist->radius[i] > 1600)
                break;
            mist->velocity[i].x = 0;
            mist->velocity[i].y = -randomUnit() * 5 - 3;
            mist->velocity[i].z = 0;
            mist->velocity[i].w = 0;
            mist->size[i] = randomUnit() * 200 + 200;
            mist->timer[i] = (short)randomBelow(400);
            ++mist->phase[i];
            break;
        case 1:
            addVector(&mist->position[i], &mist->position[i], &mist->velocity[i]);
            mist->size[i] -= 0.1f;
            if (mist->timer[i])
                --mist->timer[i];
            else
                mist->phase[i] = 0;
            mist->alpha[i] = (unsigned char)truncateFloat(mist->timer[i] / 5.0f * ((1800 - mist->radius[i]) / 1800));
        }
    }
    drawWaterfallMist(fall, mist);
}

void drawWaterfallMist(Waterfall *fall, WaterfallMist *mist)
{
    if (eventCut == 2)
        return;
    renderWaterfallMist(fall, mist, 0);
}

void updateWaterfallHaze(Waterfall *fall, WaterfallHaze *haze)
{
    int i;
    Vec4 drift;
    for (i = 0; i < 600; ++i) {
        switch (haze->phase[i]) {
        case 0:
            drift.x = (randomUnit() + -0.5f) * 8000;
            drift.y = 400;
            drift.z = (randomUnit() + -0.5f) * 8000;
            drift.w = 0;
            addVector(&haze->position[i], &fall->pool, &drift);
            haze->radius[i] = distanceXZ(&fall->pool, &haze->position[i]);
            if (haze->radius[i] > 4200)
                break;
            haze->velocity[i].x = randomUnit() + -0.5f;
            haze->velocity[i].y = -randomUnit() * 2 - 1;
            haze->velocity[i].z = randomUnit() + -0.5f;
            haze->velocity[i].w = 0;
            haze->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            haze->spin[i] = (randomUnit() + -0.5f) * 0.01f;
            haze->size[i] = randomUnit() * 100 + 500;
            haze->timer[i] = (short)randomBelow(1600);
            ++haze->phase[i];
            break;
        case 1:
            addVector(&haze->position[i], &haze->position[i], &haze->velocity[i]);
            haze->angle[i] = wrapAngle(haze->angle[i] + haze->spin[i]);
            haze->size[i] += 0.5f;
            if (haze->timer[i])
                --haze->timer[i];
            else
                haze->phase[i] = 0;
            haze->alpha[i] = (unsigned char)truncateFloat(haze->timer[i] / 16.0f * ((4400 - haze->radius[i]) / 4400));
        }
    }
    drawWaterfallHaze(fall, haze);
}

void drawWaterfallHaze(Waterfall *fall, WaterfallHaze *haze)
{
    renderWaterfallHaze(fall, haze, 0);
}

void updateWaterfallFoam(Waterfall *fall, WaterfallFoam *foam)
{
    int i;
    Vec4 drift;
    for (i = 0; i < 100; ++i) {
        switch (foam->phase[i]) {
        case 0:
            drift.x = (randomUnit() + -0.5f) * 900;
            drift.y = 0;
            drift.z = (randomUnit() + -0.5f) * 900;
            drift.w = 0;
            addVector(&foam->position[i], &fall->pool, &drift);
            if (horizontalDistanceSquared(&fall->pool, &foam->position[i]) > 360000)
                break;
            foam->velocity[i].x = 0;
            foam->velocity[i].y = -randomUnit() * 3 - 3;
            foam->velocity[i].z = 0;
            foam->velocity[i].w = 0;
            foam->size[i] = randomUnit() * 200 + 300;
            foam->timer[i] = (short)randomBelow(80);
            ++foam->phase[i];
            break;
        case 1:
            foam->velocity[i].y += 0.5f;
            addVector(&foam->position[i], &foam->position[i], &foam->velocity[i]);
            foam->size[i] -= 0.1f;
            if (foam->timer[i])
                --foam->timer[i];
            else
                foam->phase[i] = 0;
            foam->alpha[i] = (unsigned char)(foam->timer[i] / 4);
        }
    }
    drawWaterfallFoam(fall, foam);
}

void drawWaterfallFoam(Waterfall *fall, WaterfallFoam *foam)
{
    if (fall->ending)
        return;
    renderWaterfallFoam(fall, foam);
}
