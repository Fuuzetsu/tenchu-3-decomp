#include "item_actions.h"
#include "model_draw.h"
#include "model_motion.h"
#include "view.h"

#define ITEM ((WorldItem *)data)

void drawSpinningItem(void *data)
{
    WorldItem *item = ITEM;
    if (worldItemVisible(ITEM)) {
        applyRotationY(&item->lighting.transform, &identity, item->rotation.y);
        applyRotationX(&item->lighting.transform, &item->lighting.transform, item->lighting.rotation.x);
        applyRotationZ(&item->lighting.transform, &item->lighting.transform, item->lighting.rotation.z);
        applyRotationY(&item->lighting.transform, &item->lighting.transform, item->lighting.rotation.y);
        translateMatrix(&item->lighting.transform, &item->lighting.transform, &item->lighting.position);
        resetJointWorld(&item->lighting);
        updateModelBounds(&item->lighting);
        if (drawModel(&item->lighting, 0x1002) != -1 && (ITEM->flags & ItemInRing))
            drawMotionTrail(&itemManager->trails[item->alternateRingIndex], &item->lighting.transform);
    }
}

void redrawSpinningItem(void *data)
{
    WorldItem *item = ITEM;
    drawSpinningItem(item);
}

void drawNeedle(void *data)
{
    WorldItem *item = ITEM;
    if (worldItemVisible(ITEM)) {
        advanceModelAnimation(&ITEM->lighting);
        updateModelBounds(&ITEM->lighting);
        if (drawModel(&item->lighting, 0x1002) != -1 && (ITEM->flags & ItemInRing))
            drawMotionTrail(&itemManager->trails[item->alternateRingIndex], &item->lighting.transform);
    }
}

void drawDart(void *data)
{
    WorldItem *item = ITEM;
    applyRotationY(&item->lighting.transform, &identity, item->lighting.rotation.y);
    translateMatrix(&item->lighting.transform, &item->lighting.transform, &item->lighting.position);
    resetJointWorld(&item->lighting);
    updateModelBounds(&item->lighting);
    if (drawModel(&item->lighting, 0x1000) != -1 && (ITEM->flags & ItemInRing))
        drawMotionTrail(&itemManager->trails[item->alternateRingIndex], &item->lighting.transform);
}

void redrawDart(void *data)
{
    WorldItem *item = ITEM;
    drawDart(item);
}
