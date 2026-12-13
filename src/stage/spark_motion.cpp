#include "magic_spark.h"
#include "screen.h"

#define JITTER(scale) \
    offset.x = (randomUnit() + -0.5f) * scale; \
    offset.y = (randomUnit() + -0.5f) * scale; \
    offset.z = (randomUnit() + -0.5f) * scale; \
    offset.w = 0

void updateSparkRays(MagicSpark *effect, SparkRays *rays)
{
    int i, j;
    Vec4 offset;
    float halfRadius = effect->radius * 0.5f;
    for (i = 0; i < 10; ++i) {
        switch (rays->phase[i]) {
        case 0:
            if (rays->delay[i])
                --rays->delay[i];
            else {
                offset.x = (randomUnit() + -0.5f) * 5;
                offset.y = (randomUnit() + -1.0f) * 2;
                offset.z = (randomUnit() + -0.5f) * 5;
                offset.w = 0;
                normalizedVector(&rays->step[i], &offset);
                scaleXYZ(&rays->step[i], &rays->step[i], (halfRadius * 0.02f) * ((randomUnit() + 1) * 6));
                addVector(&rays->point[i][0], &effect->center, &offset);
                for (j = 1; j < 10; ++j) {
                    addVector(&rays->point[i][j], &rays->point[i][j - 1], &rays->step[i]);
                    JITTER(6);
                    addVector(&rays->point[i][j], &rays->point[i][j], &offset);
                }
                for (j = 0; j < 10; ++j)
                    rays->width[i][j] = (randomUnit() + 1) * 3;
                rays->life[i] = (short)(randomBelow(6) + 2);
                ++rays->phase[i];
            }
            break;
        case 1:
            for (j = 0; j < 10; ++j) {
                JITTER(6);
                addVector(&rays->point[i][j], &rays->point[i][j], &offset);
            }
            for (j = 1; j < 9; ++j)
                rays->width[i][j] = (randomUnit() + 1) * 3;
            if (rays->life[i])
                --rays->life[i];
            else {
                rays->delay[i] = (short)randomBelow(20);
                rays->phase[i] = 0;
            }
        }
    }
}

void drawSparkRays(MagicSpark *effect, SparkRays *rays)
{
    int count = 1, i;
    if (!effect->visible)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        renderSparkRays(effect, rays, i);
        renderRayPoints(effect, rays, i);
    }
}

void updateSparkBolts(MagicSpark *effect, SparkBolts *bolts)
{
    int i, j;
    Vec4 offset;
    for (i = 0; i < 4; ++i) {
        switch (bolts->phase[i]) {
        case 0:
            offset.x = (randomUnit() + -0.5f) * 20;
            offset.y = 0;
            offset.z = (randomUnit() + -0.5f) * 20;
            offset.w = 0;
            addVector(&bolts->point[i][0], &effect->center, &offset);
            for (j = 1; j < 12; ++j) {
                offset.x = (randomUnit() + -0.5f) * 20;
                offset.y = (randomUnit() + -1.5f) * 30;
                offset.z = (randomUnit() + -0.5f) * 20;
                offset.w = 0;
                addVector(&bolts->point[i][j], &bolts->point[i][j - 1], &offset);
            }
            for (j = 0; j < 11; ++j)
                bolts->width[i][j] = (randomUnit() + 1) * 4;
            bolts->width[i][11] = 1;
            bolts->life[i] = (short)(randomBelow(6) + 2);
            ++bolts->phase[i];
            break;
        case 1:
            for (j = 0; j < 12; ++j) {
                JITTER(10);
                addVector(&bolts->point[i][j], &bolts->point[i][j], &offset);
            }
            for (j = 0; j < 11; ++j)
                bolts->width[i][j] += (randomUnit() + -0.5f) * 2;
            if (bolts->life[i])
                --bolts->life[i];
        }
    }
}

void drawSparkBolts(MagicSpark *effect, SparkBolts *bolts)
{
    int count = 1, i;
    if (!effect->visible)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        renderSparkBolts(effect, bolts, i);
        renderBoltPoints(effect, bolts, i);
    }
}

void updateSparkEmbers(MagicSpark *effect, SparkEmbers *embers)
{
    int i;
    switch (embers->phase) {
    case 0:
        for (i = 0; i < 6; ++i) {
            embers->velocity[i].x = (randomUnit() + -0.5f) * 10;
            embers->velocity[i].y = (randomUnit() + -2.0f) * 4;
            embers->velocity[i].z = (randomUnit() + -0.5f) * 10;
            embers->velocity[i].w = 0;
            addVector(&embers->position[i], &effect->center, &embers->velocity[i]);
            embers->size[i] = randomUnit() * 1.5f + 0.5f;
            embers->timer[i] = (short)randomBelow(effect->life);
            embers->alpha[i] = 0;
        }
        ++embers->phase;
        break;
    case 1:
        for (i = 0; i < 6; ++i) {
            embers->velocity[i].y += 0.2f;
            addVector(&embers->position[i], &embers->position[i], &embers->velocity[i]);
            embers->alpha[i] = (unsigned char)(embers->timer[i] * 2);
            if (embers->timer[i])
                --embers->timer[i];
        }
    }
}

void drawSparkEmbers(MagicSpark *effect, SparkEmbers *embers)
{
    int count = 1, i;
    if (!effect->visible)
        return;
    if (!embers->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderSparkEmbers(effect, embers, i);
}
