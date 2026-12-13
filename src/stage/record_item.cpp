#include "controller.h"
#include "effect_queue.h"
#include "model.h"
#include "recorded_frame.h"

// Position only, suppressed, or position with a packed orientation.
int recordedItemFormat(unsigned short model)
{
    switch (model) {
    case 67: case 68:
    case 71: case 72: case 73: case 74: case 75: case 76: case 77: case 78:
    case 79: case 80: case 81: case 82: case 83: case 84: case 85: case 86:
    case 87: case 88: case 89: case 90: case 91: case 92: case 93:
    case 97: case 98: case 99: case 100: case 101: case 102: case 103: case 104: case 105: case 106:
        return -1;
    case 8: case 9: case 10: case 11: case 15: case 53:
        return 0;
    default:
        return 1;
    }
}

#define STORE_ITEM(slot) \
    slot->model = model; \
    slot->position[0] = (short)(world.rows[3].x + 0.5f); \
    slot->position[1] = (short)(world.rows[3].y + 0.5f); \
    slot->position[2] = (short)(world.rows[3].z - 0.5f)

void recordLegacyItem(ModelLighting *item)
{
    if (onlineSessionActive() && isSessionHost()) {
        ApiMatrix world, view, projection;
        ApiQuaternion orientation;
        ApiVector4 point(0, 0, 0, 1);
        LegacyModel *legacy = item->legacy;
        if (legacy) {
            apiIdentity(&world);
            world.rows[3].x = FLOAT_COMPONENT(item->transform.rows[3].x);
            world.rows[3].y = -item->transform.rows[3].y;
            world.rows[3].z = FLOAT_COMPONENT(item->transform.rows[3].z);
            effectView(1, &view);
            effectProjection(1, &projection);
            apiTransform4(&point, &point, &world);
            apiTransform4(&point, &point, &view);
            apiTransform4(&point, &point, &projection);
            if (point.w != 0) {
                point.w = 1.0f / point.w;
                point.x *= point.w;
                point.y *= point.w;
                point.z *= point.w;
            }
            if (point.x <= -1.1f || point.x >= 1.1f)
                return;
            if (point.y <= -1.1f || point.y >= 1.1f)
                return;
            if (point.z <= 0 || point.z >= 1)
                return;

            unsigned short model = (unsigned short)legacyFileIndex(legacy);
            if (recordedItemFormat(model) == 1) {
                RotatedItem *slot = freeRotatedItem();
                if (slot) {
                    STORE_ITEM(slot);
                    world.rows[0].x = FLOAT_COMPONENT(item->transform.rows[0].x);
                    world.rows[0].y = -item->transform.rows[0].y;
                    world.rows[0].z = FLOAT_COMPONENT(item->transform.rows[0].z);
                    world.rows[0].w = 0;
                    world.rows[1].x = -item->transform.rows[1].x;
                    world.rows[1].y = FLOAT_COMPONENT(item->transform.rows[1].y);
                    world.rows[1].z = -item->transform.rows[1].z;
                    world.rows[1].w = 0;
                    world.rows[2].x = FLOAT_COMPONENT(item->transform.rows[2].x);
                    world.rows[2].y = -item->transform.rows[2].y;
                    world.rows[2].z = FLOAT_COMPONENT(item->transform.rows[2].z);
                    world.rows[2].w = 0;
                    world.rows[3].x = 0;
                    world.rows[3].y = 0;
                    world.rows[3].z = 0;
                    world.rows[3].w = 0;
                    apiRotationFromMatrix(&orientation, &world);
                    slot->rotation[0] = (short)(orientation.x * 32767);
                    slot->rotation[1] = (short)(orientation.y * 32767);
                    slot->rotation[2] = (short)(orientation.z * 32767);
                    slot->rotation[3] = (short)(orientation.w * 32767);
                    ++rotatedItemCount;
                }
            } else if (recordedItemFormat(model) == 0) {
                PackedItem *slot = freePackedItem();
                if (slot) {
                    STORE_ITEM(slot);
                    ++packedItemCount;
                }
            }
        }
    }
}

#undef STORE_ITEM
