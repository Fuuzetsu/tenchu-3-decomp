#include "camera_control.h"
#include "camera_data.h"
#include "stage.h"

void shakePlayerView(int player)
{
    CameraController *control = cameraControllers[player];
    applyCameraShake(control);
}

// The midpoint between the two camera positions defines the positive side
// of each boundary. Only the XZ components affect the blend.
float distanceToCameraBoundary(const Vec4 *eye, const Vec4 *target, const Vec4 *subject,
                               const Vec4 *midpoint)
{
    Vec4 finish, position, direction, start, normal;
    float amount;
    copyVector(&start, eye);
    copyVector(&finish, target);
    copyVector(&position, subject);
    start.y = 0.0f;
    finish.y = 0.0f;
    position.y = 0.0f;
    perpendicularToEdge(&start, &finish, &position, &normal);
    normalizeXYZ(&normal);
    subtractPosition(&direction, &start, &position);
    amount = dotXYZ(&normal, &direction);
    copyVector(&position, midpoint);
    position.y = 0.0f;
    perpendicularToEdge(&start, &finish, &position, &direction);
    normalizeXYZ(&direction);
    if (dotXYZ(&normal, &direction) < 0.0f)
        amount *= -1.0f;
    return amount;
}

int cameraRegionChanged(int player)
{
    CameraController *control = cameraControllers[player];
    return control->regionChanged;
}

enum RegionMotion { FixedView, FollowSubject, CutOnEntry, RailView };

#define REGION r.zone->regions[r.index]
#define SET_TARGET_DISTANCE()                                                           \
    if (REGION.eye.w != 1.0f) {                                                         \
        subtractPosition(&r.direction, &r.target, &r.eye);                              \
        normalizeXYZ(&r.direction);                                                      \
        offsetAlong(&r.target, &r.eye, &r.direction, REGION.eye.w);                      \
        r.eye.w = 1.0f;                                                                  \
    }

void updateRegionCamera(CameraController *control, Vec4 *subject, float heading, int reset)
{
    struct {
        CameraPresets *presets;
        Vec4 eyePath;
        float blend;
        Camera *camera;
        CameraZone *zone;
        Vec4 direction, target;
        float farDistance, distance, targetStep;
        int zoneIndex;
        float eyeStep;
        Vec4 eye, targetPath;
        int index;
        StageCameras *stage;
        Vec4 delta;
        float nearDistance;
    } r;

    r.camera = control->camera;
    r.zoneIndex = cameraZone;
    control->transitionFrame = 0;
    r.stage = &stageCameras[currentStage];
    r.zone = &r.stage->zones[r.zoneIndex];
    copyVector(&control->anchor, subject);

    if (((control->buttons & WhiteButton) &&
         !((controlLocks & 0x20) | ((1 << control->player) & controlLocks))) ||
        control->mode == 36 || control->mode == 37 || control->mode == 38 ||
        control->mode == 39 || control->mode == 40 || control->mode == 41 ||
        control->mode == 42) {
        control->currentHeading = heading;
        r.presets = control->presets;
        selectCameraOffset(control, control->mode);
    }
    if (updateSpecialCamera(control))
        return;

    for (r.index = 0; r.index < r.zone->count; ++r.index) {
        if (subject->x >= REGION.min.x && subject->x <= REGION.max.x &&
            subject->z >= REGION.min.z && subject->z <= REGION.max.z)
            break;
    }
    control->regionChanged = 0;
    if (r.index < r.zone->count) {
        if (r.index != control->regionIndex) {
            control->regionChanged = 1;
            control->regionIndex = (signed char)r.index;
        }
    } else {
        control->regionIndex = -1;
    }

    // The original continues to use the loop index even on a miss.
    switch (REGION.motion) {
    case FixedView:
        copyVector(&r.eye, &REGION.eye);
        r.eye.w = 1.0f;
        copyVector(&r.target, &REGION.target);
        r.target.w = 1.0f;
        SET_TARGET_DISTANCE()
        break;
    case RailView:
        addDisplacement(&r.eyePath, &REGION.eye, &REGION.endEye);
        scaleXYZ(&r.eyePath, &r.eyePath, 0.5f);
        r.nearDistance = distanceToCameraBoundary(&REGION.eye, &REGION.target, subject, &r.eyePath);
        r.farDistance = distanceToCameraBoundary(&REGION.endEye, &REGION.endTarget, subject, &r.eyePath);
        if (r.nearDistance < 0)
            r.nearDistance = 0.0f;
        if (r.farDistance < 0)
            r.farDistance = 0.0f;
        r.farDistance = r.nearDistance + r.farDistance;
        r.blend = r.nearDistance / r.farDistance;

        subtractPosition(&r.eyePath, &REGION.endEye, &REGION.eye);
        subtractPosition(&r.targetPath, &REGION.endTarget, &REGION.target);
        r.eyeStep = length(&r.eyePath);
        r.eyeStep *= r.blend;
        copyVector(&r.direction, &r.eyePath);
        normalizeXYZ(&r.direction);
        offsetAlong(&r.eye, &REGION.eye, &r.direction, r.eyeStep);
        r.targetStep = length(&r.targetPath);
        r.targetStep *= r.blend;
        copyVector(&r.direction, &r.targetPath);
        normalizeXYZ(&r.direction);
        offsetAlong(&r.target, &REGION.target, &r.direction, r.targetStep);
        SET_TARGET_DISTANCE()
        break;
    default:
        copyVector(&r.eye, &REGION.eye);
        subject->y += control->baseOffset.y * 0.5f;
        copyVector(&r.target, subject);
        if (REGION.eye.w != 1.0f) {
            subtractPosition(&r.direction, &r.eye, &r.target);
            r.distance = length(&r.direction);
            if (r.distance > REGION.eye.w)
                r.distance = REGION.eye.w;
            normalizeXYZ(&r.direction);
            offsetAlong(&r.eye, &r.target, &r.direction, r.distance);
            r.eye.w = 1.0f;
        }
        break;
    }

    control->regionHeading = 0.017453292f * REGION.max.w;
    control->camera->focalLength = 224.0f /
        approximateTangent(wrapAngle(REGION.min.w / 2.0f / 180.0f * 3.14159265f));
    if (REGION.motion == FixedView ||
        (REGION.motion == CutOnEntry && control->regionChanged) ||
        (REGION.motion == RailView && control->regionChanged)) {
        copyVector(&control->eye, &r.eye);
        copyVector(&control->target, &r.target);
    } else {
        heading = headingTo(&control->target, &control->eye);
        control->currentHeading = headingTo(&r.target, &r.eye);
        heading = wrapAngle(heading - control->currentHeading);
        if (heading < 0)
            heading *= -1.0f;
        if (heading > 2.0943952f || reset) {
            copyVector(&control->eye, &r.eye);
            copyVector(&control->target, &r.target);
        } else {
            subtractPosition(&r.delta, &r.eye, &control->eye);
            recordCameraMotion(control, control->eyeHistory, &r.delta, REGION.target.w);
            addDisplacement(&control->eye, &control->eye, &r.delta);
            subtractPosition(&r.delta, &r.target, &control->target);
            recordCameraMotion(control, control->targetHistory, &r.delta, REGION.target.w);
            addDisplacement(&control->target, &control->target, &r.delta);
        }
    }
    copyVector(&r.camera->eye, &control->eye);
    copyVector(&r.camera->target, &control->target);
}
