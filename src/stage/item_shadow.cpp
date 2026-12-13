#include "item_manager.h"
#include "linkage.h"
#include "terrain.h"

DATA_SECTION ItemShadowQueue *itemShadows = 0;

ItemShadowQueue *startItemShadows()
{
    itemShadows = (ItemShadowQueue *)createTask(drawItemShadows, 22000, sizeof(ItemShadowQueue), "I-sdw");
    if (itemShadows) {
        itemShadows->alternate = drawItemShadows;
        itemShadows->count = 0;
    }
    return itemShadows;
}

void initItemShadow(ItemShadow *shadow, const Vec4 *position, float scale)
{
    copyVector(&shadow->center, position);
    shadow->riseX = 0;
    shadow->riseZ = 0;
    shadow->scale = FLOAT_COMPONENT(scale);
    shadow->ready = 0;
}

int itemShadowSpace()
{
    if (itemShadows && itemShadows->count < 24)
        return 1;
    return 0;
}

void enqueueItemShadow(ItemShadow *shadow)
{
    itemShadows->entries[itemShadows->count] = shadow;
    ++itemShadows->count;
}

int projectItemShadow(WorldItem *item)
{
    struct {
        ItemShadow *shadow;
        Vec4 ground[3];
        Vec4 *vertex[3];
        float minZ;
        int right, back;
        float height;
        Vec4 down;
        float maxX, minX;
        CollisionResult hit;
        int padding;
        int left;
        float maxZ;
        int front;
    } s;
    s.down.x = 0;
    s.down.y = 300;
    s.down.z = 0;
    s.down.w = 0;
    if (!itemShadowSpace())
        return 0;
    if (item->flags & (ItemCulled | NoItemShadow))
        return 0;
    if (item->lighting.cameraDistanceSquared < 1500)
        return 0;
    s.shadow = &item->shadow;
    if (traceBody(item, &s.down, &s.hit, 0x20000, 0)) {
        if (s.hit.count) {
            s.vertex[0] = &s.hit.face.a;
            s.vertex[1] = &s.hit.face.b;
            s.vertex[2] = &s.hit.face.c;
            s.shadow->center.x = FLOAT_COMPONENT(s.hit.point.x);
            s.shadow->center.y = FLOAT_COMPONENT(s.hit.point.y);
            s.shadow->center.z = FLOAT_COMPONENT(s.hit.point.z);
            s.shadow->center.w = FLOAT_COMPONENT(s.hit.point.w);
        }
    } else {
        s.height = terrainHeight(&item->position);
        terrainTriangle(&item->position, &s.ground[0], &s.ground[1], &s.ground[2]);
        s.vertex[0] = &s.ground[0];
        s.vertex[1] = &s.ground[1];
        s.vertex[2] = &s.ground[2];
        if (item->position.y - s.height < -300)
            return 0;
        s.shadow->center.x = item->position.x;
        s.shadow->center.y = FLOAT_COMPONENT(s.height);
        s.shadow->center.z = item->position.z;
    }
    s.shadow->center.w = 1;

    // Estimate the rise over each five-unit half span from the extreme
    // vertices. Retail compares the third coordinate with the maximum
    // using less-than too, so it can replace a maximum with a smaller value.
    s.minX = s.maxX = FLOAT_COMPONENT(s.vertex[0]->x);
    s.left = s.right = 0;
    if (s.vertex[1]->x < s.minX) {
        s.minX = FLOAT_COMPONENT(s.vertex[1]->x);
        s.left = 1;
    } else if (s.vertex[1]->x > s.maxX) {
        s.maxX = FLOAT_COMPONENT(s.vertex[1]->x);
        s.right = 1;
    }
    if (s.vertex[2]->x < s.minX) {
        s.minX = FLOAT_COMPONENT(s.vertex[2]->x);
        s.left = 2;
    } else if (s.vertex[2]->x < s.maxX) {
        s.maxX = FLOAT_COMPONENT(s.vertex[2]->x);
        s.right = 2;
    }
    s.minZ = s.maxZ = FLOAT_COMPONENT(s.vertex[0]->z);
    s.front = s.back = 0;
    if (s.vertex[1]->z < s.minZ) {
        s.minZ = FLOAT_COMPONENT(s.vertex[1]->z);
        s.front = 1;
    } else if (s.vertex[1]->z > s.maxZ) {
        s.maxZ = FLOAT_COMPONENT(s.vertex[1]->z);
        s.back = 1;
    }
    if (s.vertex[2]->z < s.minZ) {
        s.minZ = FLOAT_COMPONENT(s.vertex[2]->z);
        s.front = 2;
    } else if (s.vertex[2]->z < s.maxZ) {
        s.maxZ = FLOAT_COMPONENT(s.vertex[2]->z);
        s.back = 2;
    }
    s.shadow->riseX = s.vertex[s.right]->y - s.vertex[s.left]->y;
    s.shadow->riseZ = s.vertex[s.back]->y - s.vertex[s.front]->y;
    s.shadow->riseX = s.maxX - s.minX == 0 ? 0.0f : 5 * s.shadow->riseX / (s.maxX - s.minX);
    s.shadow->riseZ = s.maxZ - s.minZ == 0 ? 0.0f : 5 * s.shadow->riseZ / (s.maxZ - s.minZ);
    if (absoluteValue(s.shadow->riseX) > 20 || absoluteValue(s.shadow->riseZ) > 20)
        return 0;
    enqueueItemShadow(s.shadow);
    s.shadow->ready = 1;
    return 1;
}

int reuseItemShadow(WorldItem *item)
{
    ItemShadow *shadow;
    if (!itemShadowSpace())
        return 0;
    shadow = &item->shadow;
    if (item->flags & (ItemCulled | NoItemShadow))
        return 0;
    if (item->lighting.cameraDistanceSquared < 1500)
        return 0;
    if (absoluteValue(shadow->riseX) > 20 || absoluteValue(shadow->riseZ) > 20)
        return 0;
    enqueueItemShadow(shadow);
    return 1;
}
