#include "attachment_dust.h"
#include "effect_surface.h"
#include "stage_ripple.h"

AttachmentDust *createAttachmentSpray(EquipmentAttachment *item, unsigned *flags, float scale)
{
    AttachmentDust *current = (AttachmentDust *)createTask(updateAttachmentSpray, 23000, sizeof(AttachmentDust), "wDust");
    int i;
    if (current) {
        current->item = item;
        current->flags = flags;
        current->scale = scale;
        current->reach = distanceXYZ(&item->trail[item->trailIndex & 7][1], &item->trail[item->trailIndex & 7][0]) / 80;
        copyVector(&current->tip, &item->trail[item->trailIndex & 7][1]);
        copyVector(&current->previous, &current->tip);
        current->slot = 0;
        for (i = 0; i < 16; ++i)
            current->active[i] = 0;
    }
    return current;
}

#define LAST_SAMPLE current->item->trail[(current->item->trailIndex - 1) & 7]

void updateAttachmentSpray(void *data)
{
    AttachmentDust *current = (AttachmentDust *)data;
    Vec4 source;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    copyVector(&current->tip, &LAST_SAMPLE[1]);
    if (*current->flags & AttackActive) {
        copyVector(&source, &current->tip);
        waterRegion(&source, &source.y);
        source.x += (randomUnit() + -0.5f) * 10;
        source.z += (randomUnit() + -0.5f) * 10;
        if (distanceXYZ(&current->tip, &current->previous) > 10 &&
            source.y - current->tip.y < 100 * current->scale) {
            if (currentStage == 16)
                createStageRipple(&source);
            else
                createWideRipple(&source);
            createFineSpray(&source);
            createStandingSpray(&source);
            ++current->slot;
            if (current->slot >= 16)
                current->slot = 0;
            current->active[current->slot] = 0;
        }
    }
    copyVector(&current->previous, &current->tip);
}

AttachmentDust *createAttachmentDust(EquipmentAttachment *item, unsigned *flags, float scale)
{
    AttachmentDust *current = (AttachmentDust *)createTask(updateAttachmentDust, 23000, sizeof(AttachmentDust), "wDust");
    int i;
    if (current) {
        current->item = item;
        current->flags = flags;
        current->scale = scale;
        current->reach = distanceXYZ(&item->trail[(item->trailIndex - 1) & 7][1],
                                     &item->trail[(item->trailIndex - 1) & 7][0]) / 80;
        copyVector(&current->tip, &item->trail[(item->trailIndex - 1) & 7][1]);
        copyVector(&current->previous, &current->tip);
        current->slot = 0;
        for (i = 0; i < 16; ++i)
            current->active[i] = 0;
    }
    return current;
}

void updateAttachmentDust(void *data)
{
    AttachmentDust *current = (AttachmentDust *)data;
    Vec4 normal, delta, source;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    copyVector(&current->tip, &LAST_SAMPLE[1]);
    if (*current->flags & AttackActive) {
        copyVector(&source, &current->tip);
        source.y = effectFloor(&current->tip, &normal);
        source.x += (randomUnit() + -0.5f) * 20;
        source.z += (randomUnit() + -0.5f) * 20;
        copyVector(&delta, &LAST_SAMPLE[0]);
        subtractVector(&delta, &current->tip, &delta);
        delta.y = 0;
        scaleXYZ(&delta, &delta, current->scale);
        scaleXYZ(&delta, &delta, 0.05f);
        if (distanceXYZ(&current->tip, &current->previous) > 10 &&
            source.y - current->tip.y < 100 * current->scale) {
            current->reach = distanceXYZ(&LAST_SAMPLE[1], &LAST_SAMPLE[0]) / 80;
            createWeaponDustCloud(&source, &delta, current, &current->active[current->slot]);
            ++current->slot;
            if (current->slot >= 16)
                current->slot = 0;
            current->active[current->slot] = 0;
        }
    }
    copyVector(&current->previous, &current->tip);
}

#undef LAST_SAMPLE
