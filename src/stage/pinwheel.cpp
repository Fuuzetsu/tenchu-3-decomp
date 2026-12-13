#include "item_actions.h"
#include "model.h"
#include "model_draw.h"
#include "model_motion.h"
#include "view.h"

void setupPinwheelBlade(void *data)
{
    WorldItem *current = (WorldItem *)data;
    WorldItem *base;
    switch (current->phase) {
    case 0:
        initSharedModel(&current->lighting, 0, 0, &legacyItems[60], 0);
        ++current->phase;
        current->lighting.unknown166 = 30;
    case 1:
        initBaseMotion(&current->lighting, 0);
        base = current->parentItem;
        attachModel(&current->lighting, base->lighting.parent, base->lighting.parentJoint, 0);
        zeroVector(&current->lighting.rotation);
        setOrigin(&current->lighting.position);
        current->lighting.viewDetail[1] = 128;
        current->lighting.viewDetail[0] = 128;
        current->update = updatePinwheelBlade;
        current->alternate = drawPinwheelBlade;
        current->phase = 0;
        current->spawnMode = 0;
        current->action = drawHeldBlade;
        current->targetSpin = (randomUnit() - 0.5f) * 0.34906587f;
        current->spin = current->targetSpin;
    }
}

void updatePinwheelBlade(void *data)
{
    WorldItem *current = (WorldItem *)data;
    WorldItem *base = current->parentItem;
    float delta;
    if ((base->flags & (0x10000 | FallenItem | RetireItem)) || (stageSignals & EndStage) ||
        (base->lighting.renderFlags & 0x400)) {
        current->update = shutdownWorldItem;
        current->phase = 0;
        shutdownWorldItem(data);
        return;
    }
    if (current->spinTime <= 0) {
        current->spinTime = randomBelow(40) + 40;
        current->targetSpin = randomUnit() * 0.34906587f;
    }
    // The hold timer only ticks when the blade has reached its target speed.
    delta = current->targetSpin - current->spin;
    if (delta > 0.0034906587f)
        current->spin += 0.0034906587f;
    else if (-0.0034906587f > delta)
        current->spin -= 0.0034906587f;
    else {
        current->spin = current->targetSpin;
        --current->spinTime;
    }
    current->lighting.rotation.y = wrapAngle(current->lighting.rotation.y + current->spin);
    current->action(current);
}

void drawPinwheelBlade(void *data)
{
    WorldItem *item = (WorldItem *)data;
    item->action(item);
}

void drawAttachedBlade(void *data)
{
    WorldItem *current = (WorldItem *)data;
    WorldItem *source = current->parentItem;
    Matrix4 matrix;
    attachmentMatrix(&matrix, current->lighting.parent, current->lighting.parentJoint,
                     current->lighting.attachmentMode);
    multiplyMatrices(&current->lighting.transform, &matrix, &current->lighting.joints->current);
    applyRotationY(&matrix, &identity, current->lighting.rotation.y);
    multiplyMatrices(&current->lighting.transform, &current->lighting.transform, &matrix);
    if (!(source->flags & ItemCulled)) {
        updateModelBounds(&current->lighting);
        setJointMatrices(&current->lighting);
        drawModel(&current->lighting, 0x1002);
    }
}

void drawFreeBlade(void *data)
{
    WorldItem *current = (WorldItem *)data;
    WorldItem *base = current->parentItem;
    if (base->lighting.parent) {
        ((WorldItem *)data)->action = drawAttachedBlade;
        ((WorldItem *)data)->phase = 0;
        attachModel(&current->lighting, base->lighting.parent, base->lighting.parentJoint, 0);
        copyMatrix(&current->lighting.joints->current, &base->lighting.joints->current);
        drawAttachedBlade(data);
        return;
    }
    copyVector(&current->lighting.position, &base->lighting.position);
    copyVector(&current->position, &current->lighting.position);
    current->lighting.rotation.x = wrapAngle(base->lighting.rotation.x);
    applyRotationY(&current->lighting.transform, &identity, current->lighting.rotation.y);
    applyRotationX(&current->lighting.transform, &current->lighting.transform, current->lighting.rotation.x);
    applyRotationY(&current->lighting.transform, &current->lighting.transform, base->lighting.rotation.y);
    translateMatrix(&current->lighting.transform, &current->lighting.transform, &current->lighting.position);
    if (!(base->flags & ItemCulled)) {
        resetJointWorld(&current->lighting);
        updateModelBounds(&current->lighting);
        drawModel(&current->lighting, 0x1002);
    }
}

void drawHeldBlade(void *data)
{
    WorldItem *current = (WorldItem *)data;
    WorldItem *base = current->parentItem;
    switch (((WorldItem *)data)->phase) {
    case 0:
        attachModel(&current->lighting, base->lighting.parent, base->lighting.parentJoint, 0);
        copyVector(&current->lighting.position, &base->lighting.position);
        ++((WorldItem *)data)->phase;
    case 1:
        if (!base->lighting.parent) {
            attachModel(&current->lighting, 0, 0, 0);
            ((WorldItem *)data)->action = drawFreeBlade;
            ((WorldItem *)data)->phase = 0;
            break;
        }
        if (!(base->flags & ItemCulled)) {
            advanceModelAnimation(&((WorldItem *)data)->lighting);
            updateModelBounds(&((WorldItem *)data)->lighting);
            drawModel(&((WorldItem *)data)->lighting, 0x1002);
        }
    }
}
