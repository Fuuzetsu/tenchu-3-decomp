#include "item_manager.h"
#include "model_draw.h"
#include "screen.h"
#include "view.h"

void flashItemKey(WorldItem *item)
{
    ++item->flashTime;
    if (!(item->flashTime % (gameFlags & Timing50Hz ? 150 : 180))) {
        item->lighting.lightScale.x = 255.0f;
        item->lighting.lightScale.y = 255.0f;
        item->lighting.lightScale.z = 255.0f;
        item->flashTime = 0;
    } else {
        item->lighting.lightScale.x = 128.0f;
        item->lighting.lightScale.y = 128.0f;
        item->lighting.lightScale.z = 128.0f;
    }
}

int worldItemVisible(WorldItem *item)
{
    struct {
        const Vec4 *position;
        float distance, z, limit, x, height;
    } s;
    s.position = item->flags & ItemAttached ? &item->owner->position : &item->lighting.position;
    s.distance = absoluteValue(primaryCamera->eye.y - s.position->y);
    if (gameFlags & SplitScreen) {
        s.limit = 9000000.0f;
        s.height = 2800.0f;
    } else if (missionFlags & 1) {
        s.limit = 1000000.0f;
        s.height = 700.0f;
    } else {
        s.limit = 6250000.0f;
        s.height = 1500.0f;
    }
    // The height test only uses the first view and leaves the cull flag alone.
    if (s.distance > s.height)
        return 0;
    s.x = primaryCamera->eye.x - s.position->x;
    s.z = primaryCamera->eye.z - s.position->z;
    s.distance = s.x * s.x + s.z * s.z;
    if (gameFlags & SplitScreen) {
        float x = secondaryCamera->eye.x - s.position->x;
        float z = secondaryCamera->eye.z - s.position->z;
        float distance = x * x + z * z;
        if (s.distance > distance)
            s.distance = distance;
    }
    if (areaIsActive(s.position, &item->areaLayer) && s.limit > s.distance) {
        item->flags &= ~ItemCulled;
        return 1;
    }
    item->flags |= ItemCulled;
    return 0;
}

void drawItemModel(WorldItem *item)
{
    if (worldItemVisible(item)) {
        advanceModelAnimation(&item->lighting);
        updateModelBounds(&item->lighting);
        drawModel(&item->lighting, 0x1002);
    }
}

void drawWorldItem(void *data)
{
    WorldItem *item = (WorldItem *)data;
    if (!(item->flags & ItemCulled)) {
        drawItemModel(item);
        reuseItemShadow(item);
    }
}

void drawWorldKey(void *data)
{
    WorldItem *item = (WorldItem *)data;
    if (item->category == ItemCodeBase + ItemId::DoorKey)
        flashItemKey(item);
    drawItemModel(item);
    reuseItemShadow(item);
}
