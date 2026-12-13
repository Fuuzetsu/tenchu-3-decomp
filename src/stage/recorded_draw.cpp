#include "math_api.h"
#include "model.h"
#include "recorded_frame.h"
#include "render.h"

#define ROTATED frame->rotated[frame->rotatedStart + i]
#define PACKED frame->items[frame->itemStart + i]

void drawRecordedItems()
{
    RecordedFrame *frame = &effectFrames[effectReadFrame];
    ApiMatrix world;
    ApiQuaternion rotation;
    int i;
    for (i = 0; i < frame->rotatedCount; ++i) {
        rotation.x = ROTATED.rotation[0] / 32767.0f;
        rotation.y = ROTATED.rotation[1] / 32767.0f;
        rotation.z = ROTATED.rotation[2] / 32767.0f;
        rotation.w = ROTATED.rotation[3] / 32767.0f;
        apiRotationMatrix(&world, &rotation);
        world.rows[3].x = ROTATED.position[0];
        world.rows[3].y = ROTATED.position[1];
        world.rows[3].z = ROTATED.position[2];
        SetTransform(WorldSlot, &world);
        drawLegacyItem(ROTATED.model);
    }
    apiIdentity(&world);
    for (i = 0; i < frame->itemCount; ++i) {
        world.rows[3].x = PACKED.position[0];
        world.rows[3].y = PACKED.position[1];
        world.rows[3].z = PACKED.position[2];
        SetTransform(WorldSlot, &world);
        drawLegacyItem(PACKED.model);
    }
}

#undef PACKED
#undef ROTATED
