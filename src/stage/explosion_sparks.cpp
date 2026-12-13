#include "explosion.h"
#include "screen.h"

extern "C" void *memcpy(void *dest, const void *source, unsigned size);

void updateExplosionSparks(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    ExplosionParticle *spark;
    int i, slot, batch;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        for (batch = 0; batch < 2; ++batch) {
            for (i = 0; i < 30; ++i) {
                slot = batch * 30 + i;
                spark = &emitter[slot];
                if (!batch) {
                    copyVector(&emitter[slot].position, &emitter->origin);
                    spark->position.y -= 10;
                    spark->velocity.x = (-0.5f + randomUnit()) * 18;
                    spark->velocity.z = (-0.5f + randomUnit()) * 18;
                    spark->velocity.y = (-0.7f + randomUnit()) * 18;
                    spark->velocity.w = 0;
                    spark->life = randomBelow(30) + 70;
                    emitter[0].life = 70;
                    emitter[29].life = 90;
                    spark->size = 8;
                    spark->red = 255;
                    spark->green = 255;
                    spark->blue = 255;
                    spark->alpha = (unsigned char)(randomBelow(10) + 239);
                    spark->tile = 0;
                } else {
                    memcpy(spark, &emitter[i], sizeof(ExplosionParticle));
                }
            }
        }
        ++emitter->phase;
        break;
    case 1:
        for (batch = 0; batch < 2; ++batch) {
            for (i = 0; i < 30; ++i) {
                slot = batch * 30 + i;
                spark = &emitter[slot];
                if (spark->life < 60) {
                    if (!batch) {
                        spark->velocity.y += 0.2f;
                        if (spark->life > 44)
                            scaleXYZ(&spark->velocity, &spark->velocity, 0.92f);
                        addVector(&spark->position, &spark->position, &spark->velocity);
                        if (spark->alpha > 30)
                            spark->alpha -= 4;
                        else if (spark->alpha > 2)
                            spark->alpha -= 2;
                        else
                            spark->alpha = 0;
                        if (spark->green > 136)
                            spark->green -= 5;
                        if (spark->blue > 79)
                            spark->blue -= 8;
                        spark->size += 3;
                        if (!(spark->life % 7) && spark->tile < 3)
                            spark->tile += 1;
                    } else {
                        // The copy is regenerated after the original moves.
                        memcpy(spark, &emitter[i], sizeof(ExplosionParticle));
                        offsetExplosionSpark(spark, spark, 2, batch);
                    }
                }
            }
        }
        drawExplosionSparks(task);
    }
    for (i = 0; i < 60; ++i) {
        if (emitter[i].life > 0)
            --emitter[i].life;
    }
    if (!emitter[59].life)
        destroyTask(emitter);
}

void drawExplosionSparks(void *task)
{
    ExplosionParticle *emitter = (ExplosionParticle *)task;
    ExplosionParticle *spark;
    int i, numScreens = 1, particle, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        for (int batch = 0; batch < 2; ++batch) {
            for (i = 0; i < 30; ++i) {
                particle = batch * 30 + i;
                spark = &emitter[particle];
                if (spark->life < 60)
                    renderExplosionSpark(spark, particle, screen);
            }
        }
    }
}

void offsetExplosionSpark(ExplosionParticle *spark, ExplosionParticle *source, int count, int copy)
{
    float scale = 1 - copy * 0.5f;
    float offset = copy * 4.0f;
    (void)offset;
    scaleXYZ(&spark->velocity, &spark->velocity, scale);
    addVector(&spark->position, &spark->position, &spark->velocity);
}
