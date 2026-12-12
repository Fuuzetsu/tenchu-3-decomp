#include "camera_control.h"
#include "screen.h"

void clearCameraHistory(CameraController *, Vec4 *history)
{
    for (int i = 0; i < 3; ++i)
        setOrigin(&history[i]);
}

void filterEventMotion(CameraController *, Vec4 *history, Vec4 *motion, float rate)
{
    float scale = rate;
    int axis;
    scaleXYZ(motion, motion, scale);
    copyVector(&history[0], &history[1]);
    copyVector(&history[1], &history[2]);
    copyVector(&history[2], motion);
    for (axis = 0; axis < 3; ++axis) {
        ((float *)motion)[axis] = 0.5f * ((float *)&history[2])[axis]
                               + 0.3f * ((float *)&history[1])[axis]
                               + 0.2f * ((float *)&history[0])[axis];
    }
}

// The shot and event paths each have their own copy of this filter.
void filterShotMotion(CameraController *, Vec4 *history, Vec4 *motion, float rate)
{
    float scale = rate;
    int axis;
    scaleXYZ(motion, motion, scale);
    copyVector(&history[0], &history[1]);
    copyVector(&history[1], &history[2]);
    copyVector(&history[2], motion);
    for (axis = 0; axis < 3; ++axis) {
        ((float *)motion)[axis] = 0.5f * ((float *)&history[2])[axis]
                               + 0.3f * ((float *)&history[1])[axis]
                               + 0.2f * ((float *)&history[0])[axis];
    }
}

void filterCameraMotion(CameraController *control, Vec4 *history, Vec4 *motion, float rate)
{
    float speedFactor = (gameFlags & Timing50Hz) ? rate * 1.2f : rate;
    float speed;
    int axis;
    scaleXYZ(motion, motion, speedFactor);
    if (control->mode != 13) {
        speed = length(motion);
        if (speed > 16.0f) {
            normalizedVector(motion, motion);
            scaleXYZInPlace(motion, 16.0f);
        }
    }
    motion->w = 1.0f;
    copyVector(&history[0], &history[1]);
    copyVector(&history[1], &history[2]);
    copyVector(&history[2], motion);
    for (axis = 0; axis < 3; ++axis) {
        ((float *)motion)[axis] = 0.5f * ((float *)&history[2])[axis]
                               + 0.3f * ((float *)&history[1])[axis]
                               + 0.2f * ((float *)&history[0])[axis];
    }
}

void recordCameraMotion(CameraController *, Vec4 *history, Vec4 *motion, float rate)
{
    scaleXYZ(motion, motion, (gameFlags & Timing50Hz) ? rate * 1.2f : rate);
    motion->w = 1.0f;
    copyVector(&history[0], &history[1]);
    copyVector(&history[1], &history[2]);
    copyVector(&history[2], motion);
}
