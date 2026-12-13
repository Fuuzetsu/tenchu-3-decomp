#include "cut_sprites.h"
#include "mission_event.h"

Task *createCurse(ActorAttachment *item)
{
    Curse *current = (Curse *)createTask(updateCurse, 23000, sizeof(Curse), "Curse");
    int i;
    if (current) {
        current->alternate = drawCurse;
        current->group = 17;
        current->item = (EquipmentAttachment *)item;
        current->time = 0;
        for (i = 0; i < 32; ++i)
            current->sprites.phase[i] = 0;
    }
    return current;
}

void updateCurse(void *data)
{
    Curse *effect = (Curse *)data;
    if ((stageSignals & EndStage) || !(missionFlags & SceneRunning)) {
        destroyTask((Task *)data);
        return;
    }
    // The cut reads the preceding pair directly, with no ring wrap at zero.
    copyVector(&effect->base, &effect->item->trail[effect->item->trailIndex - 1][0]);
    copyVector(&effect->span, &effect->item->trail[effect->item->trailIndex - 1][1]);
    subtractVector(&effect->span, &effect->span, &effect->base);
    if (effect->time < 60)
        ++effect->time;
    stepCurse(effect, &effect->sprites);
    drawCurse(data);
}

void stepCurse(Curse *effect, CutSprites<32> *sprites)
{
    int i;
    Vec4 delta;
    for (i = 0; i < 32; ++i) {
        switch (sprites->phase[i]) {
        case 0:
            scaleXYZ(&delta, &effect->span, randomUnit());
            addVector(&sprites->position[i], &effect->base, &delta);
            delta.x = (randomUnit() + -0.5f) * 10;
            delta.y = (randomUnit() + -0.8f) * 10;
            delta.z = (randomUnit() + -0.5f) * 10;
            delta.w = 0;
            addVector(&sprites->position[i], &sprites->position[i], &delta);
            sprites->velocity[i].x = 0;
            sprites->velocity[i].y = randomUnit() * 0.3f;
            sprites->velocity[i].z = 0;
            sprites->velocity[i].w = 0;
            sprites->tile[i] = (short)randomBelow(4);
            sprites->radius[i] = randomUnit() * 8 + 8;
            sprites->alpha[i] = 0;
            sprites->life[i] = (short)randomBelow(40);
            ++sprites->phase[i];
            break;
        case 1:
            sprites->velocity[i].y += 0.02f;
            addVector(&sprites->position[i], &sprites->position[i], &sprites->velocity[i]);
            if (!(sprites->life[i] % 10))
                sprites->tile[i] = (short)((sprites->tile[i] + 1) & 3);
            sprites->radius[i] += 0.1f;
            if (sprites->alpha[i] < effect->time * 3)
                sprites->alpha[i] += 3;
            else
                sprites->alpha[i] = (unsigned char)(effect->time * 3);
            if (sprites->life[i])
                --sprites->life[i];
            else
                sprites->phase[i] = 0;
        }
    }
}
