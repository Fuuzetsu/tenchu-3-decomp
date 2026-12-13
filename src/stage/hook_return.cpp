#include "hook_strip.h"

#define ITEM ((WorldItem *)data)

void returnHook(void *data)
{
    WorldItem *hook = ITEM;
    Vec4 offset;
    if (itemOwnerMovedOn(ITEM)) {
        retireWorldItem(ITEM);
        return;
    }
    switch (ITEM->phase) {
    case 0: {
        float y = FLOAT_COMPONENT(hook->reel.anchor.y);
        Actor *owner = hook->owner;
        jointPosition(&hook->reel.anchor, &owner->lighting, 17);
        hook->reel.anchor.y = FLOAT_COMPONENT(y);

        Vec4 distance;
        subtractVector(&distance, &hook->reel.anchor, &hook->lighting.position);
        distance.w = 0.0f;
        normalizedVector(&hook->displacement, &distance);
        scaleXYZInPlace(&hook->displacement, hook->speed);
        // Compare signed components. Using the largest magnitude would
        // change the selected divisor for negative directions.
        if (distance.x > distance.z)
            hook->reel.frames = distance.y > distance.x
                ? distance.y / hook->displacement.y : distance.x / hook->displacement.x;
        else
            hook->reel.frames = distance.y > distance.z
                ? distance.y / hook->displacement.y : distance.z / hook->displacement.z;
        copyVector(&hook->reel.anchor, &hook->position);
        unregisterWorldItem(ITEM);
        ITEM->alternate = redrawReturningHook;
        ++ITEM->phase;
    }
    case 1:
        addPosition(&hook->reel.anchor, &hook->displacement);
        zeroVector(&offset);
        addDisplacement(&hook->position, &hook->reel.anchor, &offset);
        hook->position.w = 1.0f;
        copyVector(&hook->lighting.position, &hook->position);
    }
    drawItemModel(ITEM);
    hook->reel.frames -= 1.0f;
    if (0.0f >= hook->reel.frames) {
        ITEM->flags |= ItemConsumed;
        retireWorldItem(ITEM);
        return;
    }

    ApiMatrix world, view;
    int screen = gameFlags & SplitScreen ? 1 : 0;
    do {
        float remaining = FLOAT_COMPONENT(hook->reel.frames);
        Vec4 saved, point;
        copyVector(&saved, &hook->reel.anchor);
        copyVector(&point, &hook->reel.anchor);
        int index = 0;
        float lateral = 2.0f, lift = 2.0f;
        int written;
        BEGIN_HOOK_STRIP(screen);
        while (remaining > 0.0f) {
            point.w = 1.0f;
            APPEND_HOOK_VERTEX();
            hookDisplacement(hook, &offset, &lateral, &lift);
            subtractPositionInPlace(&point, &offset);
            point.w = 1.0f;
            ++index;
            remaining -= 1.0f;
        }
        appendEffectWord(index);
        endEffect();
    } while (screen-- > 0);
}
