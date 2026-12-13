#include "effect_surface.h"
#include "gatotu.h"
#include "screen.h"
#include "wind.h"

extern int effectViewIndex;

void updateGatotuSmoke(GatotuCharge *effect, GatotuSmoke *smoke)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 32; ++i) {
        switch (smoke->phase[i]) {
        case 0:
            subtractVector(&delta, &effect->tip, &effect->base);
            scaleXYZ(&smoke->position[i], &delta, randomUnit() + 0.2f);
            addVector(&smoke->position[i], &smoke->position[i], &effect->base);
            delta.x = (randomUnit() + -0.5f) * 5;
            delta.y = (randomUnit() + -1.0f) * 2;
            delta.z = (randomUnit() + -0.5f) * 5;
            delta.w = 0;
            addVector(&smoke->position[i], &smoke->position[i], &delta);
            scaleXYZ(&smoke->velocity[i], &delta, 0.5f);
            if (smoke->age < 35)
                scaleXYZ(&smoke->velocity[i], &smoke->velocity[i], 5);
            smoke->angle[i] = (randomUnit() + -0.5f) * 3.1415927f;
            smoke->spin[i] = (randomUnit() + -0.5f) * 0.5f;
            smoke->timer[i] = (short)randomBelow(20);
            smoke->radius[i] = 25;
            smoke->alpha[i] = (unsigned char)(smoke->timer[i] * 4);
            smoke->tile[i] = (short)randomBelow(4);
            ++smoke->phase[i];
            break;
        case 1:
            scaleXYZ(&smoke->velocity[i], &smoke->velocity[i], 0.95f);
            smoke->velocity[i].y -= 0.25f;
            if (stageWind)
                addVector(&smoke->position[i], &smoke->position[i], &stageWind->velocity);
            addVector(&smoke->position[i], &smoke->position[i], &smoke->velocity[i]);
            smoke->angle[i] = wrapAngle(smoke->angle[i] + smoke->spin[i]);
            if (smoke->timer[i])
                --smoke->timer[i];
            else if (!*effect->release)
                smoke->phase[i] = 0;
            smoke->radius[i] -= 0.8f;
            if (smoke->alpha[i] >= 4)
                smoke->alpha[i] -= 4;
            if (smoke->timer[i] % 6 == 0)
                ++smoke->tile[i];
            if (smoke->tile[i] > 3)
                smoke->tile[i] = 0;
        }
    }
    if (smoke->age < 35)
        ++smoke->age;
    drawGatotuSmoke(effect, smoke);
}

void updateGatotuGlow(GatotuCharge *effect, GatotuGlow *glow)
{
    switch (glow->phase) {
    case 0:
        glow->radius = 30;
        glow->alpha = 40;
        ++glow->phase;
        // Fall through to advance on the spawn frame.
    case 1:
        glow->radius += 0.2f;
        if (effect->life < 20 && glow->alpha >= 2)
            glow->alpha -= 2;
    }
    drawGatotuGlow(effect, glow);
}

void updateGatotuSparks(GatotuCharge *effect, GatotuSparks *sparks)
{
    int i;
    for (i = 0; i < 10; ++i) {
        switch (sparks->phase[i]) {
        case 0:
            sparks->radius[i] = randomUnit() * 60;
            sparks->speed[i] = randomUnit() * 2 + 2;
            sparks->angle[i] = (randomUnit() + -0.5f) * 6.2831855f;
            sparks->spin[i] = (randomUnit() + -0.5f) * 0.2f;
            sparks->rotation[i].x = (randomUnit() + -0.5f) * 6.2831855f;
            sparks->rotation[i].y = (randomUnit() + -0.5f) * 6.2831855f;
            sparks->rotation[i].z = (randomUnit() + -0.5f) * 6.2831855f;
            sparks->rotation[i].w = 0;
            ++sparks->phase[i];
            // Fall through to advance on the spawn frame.
        case 1:
            if (sparks->radius[i] >= sparks->speed[i])
                sparks->radius[i] -= sparks->speed[i];
            else if (effect->life >= 20)
                sparks->phase[i] = 0;
            sparks->angle[i] = wrapAngle(sparks->angle[i] + sparks->spin[i]);
        }
        sparks->alpha[i] = (unsigned char)(120 - sparks->radius[i] * 2);
        sparks->position[i].x = sine(sparks->angle[i]) * sparks->radius[i];
        sparks->position[i].y = 0;
        sparks->position[i].z = cosine(sparks->angle[i]) * sparks->radius[i];
        sparks->position[i].w = 0;
        orientEffectPoint(&sparks->position[i], &effect->base, &sparks->position[i], &sparks->rotation[i]);
    }
    drawGatotuSparks(effect, sparks);
}

void updateGatotuFlash(GatotuRelease *effect, GatotuFlash *flash)
{
    switch (flash->phase) {
    case 0:
        flash->radius = 50;
        flash->alpha = 0;
        flash->age = 0;
        ++flash->phase;
        // Fall through to advance on the spawn frame.
    case 1:
        if (flash->age < 10)
            copyVector(&flash->center, &effect->base);
        if (flash->age < 10)
            flash->radius -= 5;
        else
            flash->radius += 10;
        if (flash->age < 10)
            flash->alpha += 8;
        else if (flash->alpha >= 8)
            flash->alpha -= 8;
        ++flash->age;
    }
    drawGatotuFlash(effect, flash);
}

void updateGatotuFan(GatotuRelease *effect, GatotuFan *fan)
{
    Vec4 delta;
    copyVector(&fan->points[0], &effect->tip);
    subtractVector(&delta, &effect->base, &effect->tip);
    addVector(&fan->points[1], &effect->base, &delta);
    fan->points[1].y -= 30;
    addVector(&fan->points[2], &effect->base, &delta);
    fan->points[2].y += 30;
    if (!fan->phase)
        ++fan->phase;
    drawGatotuFan(effect, fan);
}

void updateGatotuBeam(GatotuRelease *effect, GatotuBeam *beam)
{
    Vec4 delta;
    switch (beam->phase) {
    case 0:
        subtractVector(&delta, &effect->tip, &effect->base);
        addVector(&beam->end, &effect->tip, &delta);
        copyVector(&beam->start, &effect->base);
        subtractVector(&beam->velocity, &beam->end, &beam->start);
        scaleXYZ(&beam->velocity, &beam->velocity, 0.1f);
        beam->alpha = 128;
        ++beam->phase;
        break;
    case 1:
        if (effect->life > 10)
            addVector(&beam->end, &beam->end, &beam->velocity);
        if (effect->life <= 5)
            beam->alpha = (unsigned char)(effect->life * 20);
    }
    drawGatotuBeam(effect, beam);
}

void drawGatotuSmoke(GatotuCharge *effect, GatotuSmoke *smoke)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGatotuSmoke(effect, smoke, i);
}

void drawGatotuGlow(GatotuCharge *effect, GatotuGlow *glow)
{
    int count = 1, i;
    if (!glow->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGatotuGlow(effect, glow, i);
}

void drawGatotuSparks(GatotuCharge *effect, GatotuSparks *sparks)
{
    int count = 1, i;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGatotuSparks(effect, sparks, i);
}

void drawGatotuFlash(GatotuRelease *effect, GatotuFlash *flash)
{
    int count = 1, i;
    if (!flash->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i)
        renderGatotuFlash(effect, flash, i);
}

void drawGatotuFan(GatotuRelease *effect, GatotuFan *fan)
{
    int count = 1, i;
    if (!fan->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderGatotuFan(effect, fan);
    }
}

void drawGatotuBeam(GatotuRelease *effect, GatotuBeam *beam)
{
    int count = 1, i;
    if (!beam->phase)
        return;
    if (gameFlags & SplitScreen)
        count = 2;
    for (i = 0; i < count; ++i) {
        effectViewIndex = i;
        renderGatotuBeam(effect, beam);
    }
}
