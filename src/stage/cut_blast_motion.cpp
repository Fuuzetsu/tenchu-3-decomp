#include "cut_explosion.h"

void stepBlastFire(CutExplosion *effect, BlastSprites<20> *layer)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 20; ++i) {
        switch (layer->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * effect->extent.x;
            delta.y = (randomUnit() + -0.7f) * effect->extent.y;
            delta.z = (randomUnit() + -0.5f) * effect->extent.z;
            delta.w = 0;
            addVector(&layer->position[i], &effect->position, &delta);
            scaleXYZ(&layer->velocity[i], &delta, 0.4f);
            layer->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            layer->spin[i] = (randomUnit() + -0.5f) * 0.05f;
            layer->tile[i] = (short)randomBelow(4);
            layer->radius[i] = randomUnit() * effect->extent.x + effect->extent.x;
            layer->alpha[i] = 0;
            layer->life[i] = (short)randomBelow(20);
            ++layer->phase[i];
            break;
        case 1:
            layer->velocity[i].y -= 0.05f;
            scaleXYZ(&layer->velocity[i], &layer->velocity[i], 0.9f);
            addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]);
            layer->angle[i] = wrapAngle(layer->angle[i] + layer->spin[i]);
            if (!(layer->life[i] % 5))
                layer->tile[i] = (short)((layer->tile[i] + 1) & 3);
            layer->radius[i] += effect->extent.x * 0.2f;
            layer->alpha[i] = (unsigned char)(layer->life[i] * 2 + 40);
            if (layer->life[i])
                --layer->life[i];
            else if (effect->time >= 100)
                layer->phase[i] = 0;
        }
    }
}

void stepBlastHaze(CutExplosion *effect, BlastSprites<12> *layer)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 12; ++i) {
        switch (layer->phase[i]) {
        case 0:
            // The original falls through even while the initial timer is positive.
            if (layer->life[i])
                --layer->life[i];
            else
                ++layer->phase[i];
        case 1:
            delta.x = (randomUnit() + -0.5f) * (effect->extent.x * 1.2f);
            delta.y = (randomUnit() + -0.7f) * (effect->extent.y * 1.2f);
            delta.z = (randomUnit() + -0.5f) * (effect->extent.z * 1.2f);
            delta.w = 0;
            addVector(&layer->position[i], &effect->position, &delta);
            scaleXYZ(&layer->velocity[i], &delta, 0.1f);
            layer->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            layer->spin[i] = (randomUnit() + -0.5f) * 0.05f;
            layer->tile[i] = (short)randomBelow(4);
            layer->radius[i] = randomUnit() * effect->extent.x + effect->extent.x;
            layer->alpha[i] = 0;
            layer->life[i] = (short)randomBelow(30);
            ++layer->phase[i];
            break;
        case 2:
            layer->velocity[i].y -= 0.05f;
            addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]);
            layer->angle[i] = wrapAngle(layer->angle[i] + layer->spin[i]);
            if (!(layer->life[i] % 5))
                layer->tile[i] = (short)((layer->tile[i] + 1) & 3);
            layer->radius[i] += effect->extent.x * 0.2f;
            layer->alpha[i] = (unsigned char)(layer->life[i] * 2 + 10);
            if (layer->life[i])
                --layer->life[i];
            else if (effect->time >= 95)
                layer->phase[i] = 1;
        }
    }
}

void stepBlastSmoke(CutExplosion *effect, CutSprites<20> *layer)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 20; ++i) {
        switch (layer->phase[i]) {
        case 0:
            if (layer->life[i])
                --layer->life[i];
            else
                ++layer->phase[i];
            break;
        case 1:
            delta.x = (randomUnit() + -0.5f) * (effect->extent.x * 2);
            delta.y = (randomUnit() + -0.7f) * (effect->extent.y * 2);
            delta.z = (randomUnit() + -0.5f) * (effect->extent.z * 2);
            delta.w = 0;
            addVector(&layer->position[i], &effect->position, &delta);
            scaleXYZ(&layer->velocity[i], &delta, 0.08f);
            layer->tile[i] = (short)randomBelow(4);
            layer->radius[i] = randomUnit() * effect->extent.x * 0.5f + effect->extent.x;
            layer->alpha[i] = 0;
            layer->life[i] = (short)randomBelow(90);
            ++layer->phase[i];
            break;
        case 2:
            layer->velocity[i].y -= 0.07f;
            addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]);
            if (!(layer->life[i] % 15))
                layer->tile[i] = (short)((layer->tile[i] + 1) & 3);
            layer->radius[i] += effect->extent.x * 0.2f;
            layer->alpha[i] = (unsigned char)layer->life[i];
            if (layer->life[i])
                --layer->life[i];
            else if (effect->time >= 90)
                layer->phase[i] = 1;
        }
    }
}

void stepBlastShadows(CutExplosion *effect, CutSprites<12> *layer)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 12; ++i) {
        switch (layer->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * (effect->extent.x * 2);
            delta.y = (randomUnit() + -0.7f) * (effect->extent.y * 2);
            delta.z = (randomUnit() + -0.5f) * (effect->extent.z * 2);
            delta.w = 0;
            addVector(&layer->position[i], &effect->position, &delta);
            scaleXYZ(&layer->velocity[i], &delta, 0.01f);
            layer->tile[i] = (short)randomBelow(4);
            layer->radius[i] = randomUnit() * effect->extent.x * 0.5f + effect->extent.x * 0.5f;
            layer->alpha[i] = 0;
            layer->life[i] = (short)randomBelow(60);
            ++layer->phase[i];
            break;
        case 1:
            layer->velocity[i].y += 0.1f;
            scaleXYZ(&layer->velocity[i], &layer->velocity[i], 0.95f);
            addVector(&layer->position[i], &layer->position[i], &layer->velocity[i]);
            if (!(layer->life[i] % 15) && layer->tile[i] < 3)
                ++layer->tile[i];
            layer->radius[i] += effect->extent.x * 0.2f;
            layer->alpha[i] = (unsigned char)(layer->life[i] * 2);
            if (layer->life[i])
                --layer->life[i];
            else if (effect->time >= 150)
                layer->phase[i] = 0;
        }
    }
}
