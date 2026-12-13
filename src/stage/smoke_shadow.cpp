#include "tracked_effects.h"
#include "effect_surface.h"
#include "screen.h"

void createSmokeShadow(ModelLighting *owner, Vec4 *position, short life)
{
    SmokeShadow *emitter = (SmokeShadow *)createTask(updateSmokeShadow, 20000, sizeof(SmokeShadow), "SShad");
    if (emitter) {
        emitter->alternate = drawSmokeShadow;
        emitter->group = 17;
        emitter->owner = owner;
        emitter->source = position;
        emitter->life = life;
        copyVector(&emitter->position, emitter->source);
        emitter->phase = 0;
    }
}

void updateSmokeShadow(void *task)
{
    SmokeShadow *emitter = (SmokeShadow *)task;
    if ((stageSignals & EndStage) || !emitter->life ||
        (emitter->owner && (emitter->owner->renderFlags & 0x400))) {
        destroyTask((Task *)task);
        return;
    }
    copyVector(&emitter->position, emitter->source);
    emitter->position.y = effectClearance(&emitter->position, 1);
    if (emitter->position.y > 0 && emitter->position.y < 10)
        emitter->position.y = 0;
    switch (emitter->phase) {
    case 0:
        emitter->size = 12;
        if (emitter->position.y < 0 && emitter->position.y - emitter->source->y != 0)
            emitter->size /= emitter->position.y - emitter->source->y;
        emitter->alpha = 32;
        ++emitter->phase;
        break;
    case 1:
        if (emitter->size < 160)
            emitter->size += randomUnit() * 2 + 2;
        if (emitter->alpha > 1 && emitter->life < 100 && !(emitter->life % 3))
            emitter->alpha -= 1;
    }
    if (emitter->life)
        --emitter->life;
    drawSmokeShadow(task);
}

void drawSmokeShadow(void *task)
{
    SmokeShadow *emitter = (SmokeShadow *)task;
    int numScreens = 1, screen;
    if (!emitter->phase)
        return;
    if (gameFlags & SplitScreen)
        numScreens = 2;
    for (screen = 0; screen < numScreens; ++screen) {
        effectViewIndex = screen;
        renderSmokeShadow(emitter);
    }
}
