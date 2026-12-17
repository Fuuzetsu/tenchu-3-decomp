#include "linkage.h"
#include "mission_event.h"
#include "screen.h"
#include "view.h"

extern "C" void *memcpy(void *dest, const void *src, unsigned size);

DATA_SECTION float lastEventEye[3] = {};
DATA_SECTION float lastEventTarget[3] = {};

#define OFFSET_CAMERA() \
    primaryCamera->eye.x += eventOrigin[0] + eventCamera[0]; \
    primaryCamera->eye.y += eventOrigin[1] + eventCamera[1]; \
    primaryCamera->eye.z += eventOrigin[2] + eventCamera[2]; \
    primaryCamera->target.x += eventOrigin[0] + eventCamera[0]; \
    primaryCamera->target.y += eventOrigin[1] + eventCamera[1]; \
    primaryCamera->target.z += eventOrigin[2] + eventCamera[2]; \
    memcpy(lastEventEye, &primaryCamera->eye, 12); \
    memcpy(lastEventTarget, &primaryCamera->target, 12)

#define HOLD_CAMERA() \
    memcpy(&primaryCamera->eye, lastEventEye, 12); \
    memcpy(&primaryCamera->target, lastEventTarget, 12)

int moveEventCamera(void *task)
{
    int cursor;
    EventManager *manager = (EventManager *)task;
    if (gameFlags & Timing50Hz) {
        float t;
        Vec4 firstEye;
        int keyIndex;
        Vec4 firstTarget, target2, eye2;
        setOrigin(&firstEye);
        setOrigin(&eye2);
        setOrigin(&firstTarget);
        setOrigin(&target2);
        primaryCamera->focalLength = manager->focalLength;
        if (manager->cameraDuration > manager->cameraFrame + 0.005f) {
            // Interpolate between even frames of the original 60 Hz track.
            keyIndex = ((truncateFloat(manager->cameraFrame * 1000) + 5) / 1000) >> 1;
            cursor = keyIndex * 12;
            memcpy(&firstEye, manager->cameraData + cursor, 12);
            memcpy(&firstTarget, manager->cameraData + cursor + 3, 12);
            if (manager->cameraDuration - 2 > manager->cameraFrame) {
                memcpy(&eye2, manager->cameraData + cursor + 12, 12);
                memcpy(&target2, manager->cameraData + cursor + 15, 12);
            } else {
                copyVector(&eye2, &firstEye);
                copyVector(&target2, &firstTarget);
            }
            t = ((int)(manager->cameraFrame * 50 + 0.5f) % 100) * 0.01f;
            interpolateVector(&primaryCamera->eye, &firstEye, &eye2, t);
            interpolateVector(&primaryCamera->target, &firstTarget, &target2, t);
            OFFSET_CAMERA();
            manager->cameraFrame = ((int)((manager->cameraFrame + 1.2f) * 1000) + 5.0f) * 0.001f;
            return 0;
        } else {
            HOLD_CAMERA();
            return 1;
        }
    } else {
        primaryCamera->focalLength = manager->focalLength;
        if (manager->cameraTime < manager->cameraKeys) {
            cursor = manager->cameraTime * 6;
            memcpy(&primaryCamera->eye, manager->cameraData + cursor, 12);
            memcpy(&primaryCamera->target, manager->cameraData + cursor + 3, 12);
            OFFSET_CAMERA();
            advanceEventCamera(manager);
            return 0;
        } else {
            HOLD_CAMERA();
            return 1;
        }
    }
}
