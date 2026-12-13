#include "explosion.h"
#include "effect_surface.h"
#include "screen.h"

// The last slot controls the lifetime of the entire allocation.
#define COUNT_DOWN(count) \
    for (i = 0; i < count; ++i) { \
        particle = &emitter[i]; \
        if (particle->life > 0) \
            --particle->life; \
    } \
    if (!emitter[count - 1].life) \
        destroyTask(emitter)

void updateExplosionSmoke(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    int i;
    ExplosionParticle *particle;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        for (i = 0; i < 10; ++i) {
            particle = &emitter[i];
            copyVector(&particle->position, &emitter->origin);
            particle->velocity.x = (-0.5f + randomUnit()) * 2;
            particle->velocity.z = (-0.5f + randomUnit()) * 2;
            particle->velocity.y = -0.9f + randomUnit();
            particle->velocity.w = 0;
            particle->life = randomBelow(35) + 200;
            emitter[0].life = 200;
            emitter[9].life = 225;
            particle->size = randomUnit() * 10 + 6;
            particle->alpha = (unsigned char)(randomBelow(20) + 223);
            particle->tile = 0;
        }
        ++emitter->phase;
        break;
    case 1:
        for (i = 0; i < 10; ++i) {
            particle = &emitter[i];
            if (particle->life < 180) {
                particle->velocity.y -= 0.05f;
                if (particle->life < 177 && particle->life > 165)
                    scaleXYZ(&particle->velocity, &particle->velocity, 1.05f);
                addVector(&particle->position, &particle->position, &particle->velocity);
                if (particle->life >= 164)
                    particle->size += 2;
                else if (particle->life % 3)
                    particle->size += 1;
                if (particle->alpha > 160)
                    particle->alpha -= 1;
                else if (particle->alpha > 48)
                    particle->alpha -= 4;
                else if (particle->alpha > 0) {
                    if (!(particle->life % 3))
                        particle->alpha -= 1;
                } else {
                    particle->alpha = 0;
                }
                if (!(particle->life % 4)) {
                    ++particle->tile;
                    if (particle->tile > 3)
                        particle->tile = 0;
                }
            }
        }
        drawExplosionSmoke(task);
    }
    COUNT_DOWN(10);
}

void drawExplosionSmoke(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    int i, numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        for (i = 0; i < 10; ++i) {
            if (emitter[i].life < 180)
                renderExplosionSmoke(&emitter[i], i, screen);
        }
    }
}

void updateExplosionEmbers(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    int i;
    ExplosionParticle *particle;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        for (i = 0; i < 7; ++i) {
            particle = &emitter[i];
            particle->life = randomBelow(40) + 95;
            emitter[0].life = 95;
            emitter[6].life = 115;
            copyVector(&particle->position, &emitter->origin);
            particle->position.y = effectClearance(&emitter->origin, 1);
            if (particle->position.y > 0 && particle->position.y < 10)
                particle->position.y = 0;
            particle->position.x += (-0.5f + randomUnit()) * 250;
            particle->position.z += (-0.5f + randomUnit()) * 250;
            particle->size = randomUnit() * 64 + 64;
            particle->red = 255;
            particle->green = 176;
            particle->blue = 99;
            particle->alpha = 204;
        }
        ++emitter->phase;
        break;
    case 1:
        for (i = 0; i < 7; ++i) {
            particle = &emitter[i];
            if (particle->life < 60) {
                if (particle->life > 57)
                    particle->alpha -= 5;
                else if (particle->alpha >= 80)
                    particle->alpha -= 30;
                else if (particle->alpha > 2)
                    particle->alpha -= 2;
                else
                    particle->alpha = 0;
                if (particle->green > 176)
                    particle->green -= 7;
                if (particle->blue > 99)
                    particle->blue -= 12;
            }
        }
        drawExplosionEmbers(task);
    }
    COUNT_DOWN(7);
}

void drawExplosionEmbers(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    int i, numScreens = 1, screen;
    ExplosionParticle *particle;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        for (i = 0; i < 7; ++i) {
            particle = &emitter[i];
            if (particle->life < 60)
                renderExplosionEmber(particle, i);
        }
    }
}
