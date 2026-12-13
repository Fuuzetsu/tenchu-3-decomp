#include "item_hook.h"
#include "screen.h"

void stepRetrievingHook(WorldItem *hook)
{
    int hit;
    // This compounds the 50 Hz speed increase made during launch.
    if (gameFlags & Timing50Hz)
        scaleXYZInPlace(&hook->displacement, 1.2f);
    hit = moveWorldItem(hook, &hook->displacement, &hook->lighting.position,
                        &hook->surfaceNormal, 0.0f, &hook->lowFlags);
    copyVector(&hook->position, &hook->lighting.position);
    if (hit) {
        hook->flags |= ItemCanBounce;
        setItemAction(hook, returnHook);
    }
    drawItemModel(hook);
}

#define ITEM ((WorldItem *)data)
void stopHook(void *data)
{
    WorldItem *hook = ITEM;
    switch (ITEM->phase) {
    case 0:
        ITEM->flags |= ItemCanBounce;
        ITEM->bodyType = 0;
        ITEM->shape = 0;
        ++ITEM->phase;
    }
    retireWorldItem(ITEM);
}

void hookDisplacement(WorldItem *hook, Vec4 *out, float *lateral, float *lift)
{
    float angle;
    scaleXYZ(out, &hook->velocity, hook->speed);
    out->w = 0.0f;
    angle = wrapAngle(hook->lighting.rotation.y + 1.5707964f);
    *lateral -= 0.1f * (gameFlags & Timing50Hz ? 1.2f : 1.0f);
    out->x += sine(angle) * *lateral;
    out->z += cosine(angle) * *lateral;
    *lift -= 0.1f * (gameFlags & Timing50Hz ? 1.2f : 1.0f);
    out->y -= *lift;
}

void launchHook(void *data)
{
#define COLLECT_ITEMS
#include "hook_launch.inl"
#undef COLLECT_ITEMS
}

void throwIronSpike(void *data)
{
#include "hook_launch.inl"
}
