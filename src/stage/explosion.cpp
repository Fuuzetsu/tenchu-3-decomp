#include "explosion.h"
#include "send_effect.h"

void startExplosion(Vec4 *position)
{
    ExplosionSequence *emitter;
    RECORD_POINT_EFFECT(20, position);
    emitter = (ExplosionSequence *)createTask(updateExplosion, 0, sizeof(ExplosionSequence), "xplCre");
    if (emitter) {
        emitter->position = position;
        emitter->phase = 0;
    }
}

// The recorded path reuses the same four batches without waiting
// for the scheduler between them.
#define EXPLOSION_LAYERS \
    ExplosionParticle *groundSparks, *fireSparks, *flareTask, *expansion, *reflectedLight; \
    ExplosionParticle *stain, *puffsTask; \
    ExplosionLine *lineGroup, *outerLines

#define START_LAYER(target, record, count, layer, priority, label, init) \
    target = (record *)createTask(updateExplosion##layer, priority, sizeof(record) * count, label); \
    if (target) { \
        target->alternate = drawExplosion##layer; \
        target->group = 17; \
        copyVector(&target->origin, blastCenter); \
        init; \
        target->phase = 0; \
    }

#define START_FLASH() \
    START_LAYER(expansion, ExplosionParticle, 1, Wave, 20000, "xplWav", (void)0); \
    START_LAYER(flareTask, ExplosionParticle, 1, Flare, 23000, "xplFlr", flareTask->life = 40); \
    START_LAYER(reflectedLight, ExplosionParticle, 1, Reflection, 20000, "xplRef", (void)0)

#define START_SPARKS() \
    START_LAYER(fireSparks, ExplosionParticle, 60, Sparks, 23000, "xplSpk", (void)0)

#define START_LINES() \
    START_LAYER(groundSparks, ExplosionParticle, 7, Embers, 20000, "xplGsp", (void)0); \
    START_LAYER(lineGroup, ExplosionLine, 20, Lines, 23000, "xplLin", (void)0); \
    START_LAYER(outerLines, ExplosionLine, 20, LateLines, 23000, "xplLi2", (void)0)

#define START_SMOKE() \
    START_LAYER(puffsTask, ExplosionParticle, 10, Smoke, 23000, "xplSmk", (void)0); \
    START_LAYER(stain, ExplosionParticle, 1, GroundSmoke, 20000, "xplSms", (void)0)

void updateExplosion(void *task)
{
    ExplosionSequence *emitter = (ExplosionSequence *)task;
    Vec4 *blastCenter = emitter->position;
    EXPLOSION_LAYERS;
    if (stageSignals & EndStage) {
        destroyTask((Task *)task);
        return;
    }
    switch (emitter->phase) {
    case 0:
        START_FLASH();
        break;
    case 1:
        START_SPARKS();
        break;
    case 2:
        START_LINES();
        break;
    case 3:
        START_SMOKE();
    }
    if (emitter->phase++ > 2)
        destroyTask(emitter);
}

void createExplosion(Vec4 *blastCenter)
{
    EXPLOSION_LAYERS;
    START_FLASH();
    START_SPARKS();
    START_LINES();
    START_SMOKE();
}
