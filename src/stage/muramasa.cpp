#include "model_draw.h"
#include "muramasa.h"
#include "screen.h"
#include "wind.h"

Muramasa *createMuramasa(EquipmentAttachment *item)
{
    Muramasa *current = (Muramasa *)createTask(updateMuramasa, 23000, sizeof(Muramasa), "Muramasa");
    int i;
    if (current) {
        current->alternate = drawMuramasa;
        current->group = 17;
        current->item = item;
        for (i = 0; i < 32; ++i)
            current->fire.phase[i] = 0;
        for (i = 0; i < 16; ++i)
            current->haze.phase[i] = 0;
    }
    return current;
}

#define CHECK_BLADE() \
    if (current->item->id != 4 && current->item->id != 6 && current->item->id != 7) \
        return; \
    if (current->item->parentModel->renderFlags & 0x80000000) \
        return; \
    if ((current->item->parentModel->submittedFrame == renderFrame) == 0) \
        return

#define LAST(item) (((item)->trailIndex - 1) & 7)
#define SECOND ((EquipmentAttachment *)current->item->children[1])

void updateMuramasa(void *data)
{
    Muramasa *current = (Muramasa *)data;
    if (stageSignals & EndStage) {
        destroyTask((Task *)data);
        return;
    }
    CHECK_BLADE();
    copyVector(&current->base, &current->item->trail[LAST(current->item)][0]);
    subtractVector(&current->reach, &current->item->trail[LAST(current->item)][1], &current->base);
    if (current->item->id == 6 || current->item->id == 7) {
        // The child base follows the parent's cursor, but its tip uses the child's cursor.
        copyVector(&current->secondBase, &SECOND->trail[LAST(current->item)][0]);
        subtractVector(&current->secondReach, &SECOND->trail[LAST(SECOND)][1], &current->secondBase);
    } else {
        copyVector(&current->secondBase, &current->base);
        copyVector(&current->secondReach, &current->reach);
    }
    updateMuramasaFire(current, &current->fire);
    updateMuramasaHaze(current, &current->haze);
}

void drawMuramasa(void *data)
{
    Muramasa *current = (Muramasa *)data;
    CHECK_BLADE();
    drawMuramasaFire(current, &current->fire);
    drawMuramasaHaze(current, &current->haze);
}

void updateMuramasaFire(Muramasa *blade, MuramasaFire *layer)
{
#define FIRE_LAYER
#define SLOTS 32
#include "muramasa_particles.inl"
    drawMuramasaFire(blade, layer);
}

void updateMuramasaHaze(Muramasa *blade, MuramasaHaze *layer)
{
#define SLOTS 16
#include "muramasa_particles.inl"
    drawMuramasaHaze(blade, layer);
}
