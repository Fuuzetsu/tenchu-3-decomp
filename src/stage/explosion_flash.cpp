#include "explosion.h"
#include "effect_surface.h"
#include "screen.h"

#define INIT_FLASH() \
    emitter->red = 255; \
    emitter->green = 255; \
    emitter->blue = 255; \
    emitter->alpha = 204

#define FADE_FLASH() \
    if (emitter->life > 27) \
        emitter->alpha -= 5; \
    else if (emitter->alpha >= 80) \
        emitter->alpha -= 50; \
    else if (emitter->alpha > 7) \
        emitter->alpha -= 7; \
    else \
        emitter->alpha = 0; \
    if (emitter->green > 176) \
        emitter->green -= 7; \
    if (emitter->blue > 99) \
        emitter->blue -= 12

void updateExplosionFlare(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    Vec4 lightColor;
    if ((stageSignals & EndStage) || !emitter->life) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        emitter->life = 40;
        emitter->size = 16;
        INIT_FLASH();
        ++emitter->phase;
        break;
    case 1:
        if (emitter->life == 30) {
            lightColor.x = 2;
            lightColor.y = 1.8f;
            lightColor.z = 1.16f;
            lightColor.w = 4;
            addDynamicLight(&emitter->origin, &lightColor, 500, 1, 0);
        }
        if (emitter->life < 30) {
            emitter->size += 26;
            if (emitter->life > 22)
                emitter->size -= 7;
            FADE_FLASH();
        }
        drawExplosionFlare(task);
    }
    if (emitter->life)
        --emitter->life;
}

void drawExplosionFlare(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    int numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        if (emitter->life < 30)
            renderExplosionFlare(emitter, screen);
    }
}

#define POSITION_ON_GROUND() \
    copyVector(&emitter->position, &emitter->origin); \
    emitter->position.y = effectClearance(&emitter->origin, 1); \
    if (emitter->position.y > 0 && emitter->position.y < 10) \
        emitter->position.y = 0

#define SCALE_ON_GROUND() \
    emitter->size = 12; \
    if (emitter->position.y < 0 && emitter->position.y - emitter->origin.y != 0) \
        emitter->size /= emitter->position.y - emitter->origin.y

void updateExplosionReflection(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        emitter->life = 40;
        POSITION_ON_GROUND();
        SCALE_ON_GROUND();
        INIT_FLASH();
        ++emitter->phase;
        break;
    case 1:
        if (emitter->life < 30) {
            emitter->size += 24;
            FADE_FLASH();
        }
        drawExplosionReflection(task);
    }
    if (!emitter->life--)
        destroyTask(emitter);
}

void drawExplosionReflection(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    int numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        if (emitter->life < 30) {
            effectViewIndex = screen;
            renderExplosionReflection(emitter);
        }
    }
}

void updateExplosionGroundSmoke(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        emitter->life = 220;
        POSITION_ON_GROUND();
        SCALE_ON_GROUND();
        emitter->alpha = 48;
        ++emitter->phase;
        break;
    case 1:
        if (emitter->life < 200) {
            emitter->size += randomUnit() * 2 + 2;
            if (emitter->size > 100)
                emitter->size += 1;
            if (emitter->alpha > 1) {
                if (!(emitter->life % 4))
                    emitter->alpha -= 1;
            } else {
                emitter->alpha = 0;
            }
        }
        drawExplosionGroundSmoke(task);
    }
    if (!emitter->life--)
        destroyTask(emitter);
}

void drawExplosionGroundSmoke(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    int numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        if (emitter->life < 200) {
            effectViewIndex = screen;
            renderExplosionGroundSmoke(emitter);
        }
    }
}

void updateExplosionWave(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        emitter->life = 20;
        POSITION_ON_GROUND();
        emitter->size = 32;
        if (emitter->position.y < 0 && emitter->position.y - emitter->origin.y != 0)
            emitter->size /= (emitter->position.y - emitter->origin.y) / 4;
        emitter->alpha = 128;
        ++emitter->phase;
        break;
    case 1:
        if (emitter->size > 1)
            emitter->size += 16;
        else if (emitter->size < -1)
            emitter->size -= 16;
        if (emitter->alpha > 8)
            emitter->alpha -= 8;
        else
            emitter->alpha = 0;
        drawExplosionWave(task);
    }
    if (!emitter->life--)
        destroyTask(emitter);
}
