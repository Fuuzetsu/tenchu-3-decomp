#include "effect_surface.h"
#include "enchantment.h"
#include "wind.h"

void stepEnchantSparks(Enchantment *effect, CutSprites<40> *sprites)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 40; ++i) {
        switch (sprites->phase[i]) {
        case 0:
            delta.x = (randomUnit() + -0.5f) * (effect->radius * 0.5f);
            delta.y = (randomUnit() + -0.5f) * (effect->radius * 0.4f);
            delta.z = (randomUnit() + -0.5f) * (effect->radius * 0.5f);
            delta.w = 0;
            addVector(&sprites->position[i], &effect->center, &delta);
            scaleXYZ(&sprites->velocity[i], &delta, 0.02f);
            sprites->velocity[i].y -= effect->radius * 0.2f * 0.02f;
            sprites->tile[i] = (short)randomBelow(4);
            sprites->radius[i] = randomUnit() * 10 + 15;
            sprites->alpha[i] = 0;
            sprites->life[i] = (short)randomBelow(20);
            ++sprites->phase[i];
            break;
        case 1:
            sprites->velocity[i].y -= 0.1f;
            if (stageWind)
                addVector(&sprites->position[i], &sprites->position[i], &stageWind->velocity);
            addVector(&sprites->position[i], &sprites->position[i], &sprites->velocity[i]);
            if (!(sprites->life[i] % 5))
                sprites->tile[i] = (short)((sprites->tile[i] + 1) & 3);
            sprites->radius[i] -= 1;
            sprites->alpha[i] = (unsigned char)(sprites->life[i] * 2);
            if (sprites->life[i])
                --sprites->life[i];
            else if (effect->mode != EnchantFading || effect->time >= 20)
                sprites->phase[i] = 0;
        }
    }
}

void stepEnchantArcs(Enchantment *effect, EnchantArcs *bolt)
{
    int arc, j;
    Vec4 delta;
    for (arc = 0; arc < 10; ++arc) {
        switch (bolt->phase[arc]) {
        case 0:
            bolt->rotation[arc].x = (randomUnit() + -0.5f) * 6.2831855f;
            bolt->rotation[arc].y = (randomUnit() + -0.5f) * 6.2831855f;
            bolt->rotation[arc].z = (randomUnit() + -0.5f) * 6.2831855f;
            bolt->rotation[arc].w = 0;
            bolt->angle[arc] = (randomUnit() + -0.5f) * 6.2831855f;
            bolt->speed[arc] = (randomUnit() + -0.5f) * 0.6f;
            for (j = 0; j < 8; ++j) {
                bolt->angle[arc] = wrapAngle(bolt->angle[arc] + bolt->speed[arc]);
                copyVector(&bolt->point[arc][j], &effect->center);
                bolt->point[arc][j].x += (effect->radius * 0.3f) * sine(bolt->angle[arc]);
                bolt->point[arc][j].z += (effect->radius * 0.3f) * cosine(bolt->angle[arc]);
                alignEffectCorner(&bolt->point[arc][j], &effect->center, &bolt->point[arc][j], &bolt->rotation[arc]);
            }
            bolt->width[arc][0] = 0.1f;
            for (j = 1; j < 8; ++j)
                bolt->width[arc][j] = randomUnit() * 2 + 0.2f;
            bolt->life[arc] = (short)(randomBelow(5) + 5);
            ++bolt->phase[arc];
            break;
        case 1:
            for (j = 0; j < 8; ++j) {
                delta.x = (randomUnit() + -0.5f) * 2;
                delta.y = (randomUnit() + -0.5f) * 2;
                delta.z = (randomUnit() + -0.5f) * 2;
                delta.w = 0;
                addVector(&bolt->point[arc][j], &bolt->point[arc][j], &delta);
            }
            if (bolt->life[arc])
                --bolt->life[arc];
            else if (effect->mode != EnchantFading)
                bolt->phase[arc] = 0;
        }
    }
}
