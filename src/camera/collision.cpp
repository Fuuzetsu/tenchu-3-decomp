#include "camera_control.h"
#include "stage.h"
#include "linkage.h"

DATA_SECTION Vec4 stage4Probe = {11620.0f, -3569.0f, -7410.0f, 1.0f};

signed char areaIsActive(const Vec4 *position, const int *context);

int clipCameraShot(CameraController *control, const Vec4 *target, const Vec4 *eye,
                   Vec4 *out, Vec4 *normal, int enabled)
{
    int response = 0;
    float level, margin;
    unsigned char attribute;
    if (!enabled) {
        copyVector(out, eye);
        response = 0;
    } else {
        response = clipCameraLine(control, target, eye, out, normal);
        if (!response) {
            switch (currentStage) {
            case 0:
            case 28:
                margin = 20.0f;
                break;
            case 1:
                margin = 60.0f;
                break;
            case 3:
                margin = 80.0f;
                break;
            case 4:
                if (areaIsActive(&stage4Probe, 0))
                    margin = 30.0f;
                else
                    margin = 80.0f;
                break;
            case 7:
                margin = 20.0f;
                break;
            default:
                margin = 30.0f;
            }
            if (querySurface(eye, margin, &level, &attribute) &&
                attribute >= 13 && eye->y > level - margin)
                response = 2;
        }
    }
    return response;
}

int clipCameraLine(CameraController *control, const Vec4 *target, const Vec4 *eye, Vec4 *out, Vec4 *normal)
{
    CollisionResult intersect;
    Vec4 position, toEye;
    int response = 0;
    copyVector(&position, eye);
    intersect.count = 0;
    subtractPosition(&toEye, eye, target);
    copyVector(&control->position, target);
    if (traceBody(control, &toEye, &intersect, 0xffffff, 0x2050) && intersect.count) {
        faceNormal(normal, &intersect.face);
        copyVector(&position, &intersect.point);
        position.w = 1.0f;
        if (intersect.face.flags & 4)
            response = 2;
        else
            response = 1;
    }
    if (clipStageLine(target, &position, &position, normal, 0))
        response = 1;
    if (response) {
        float distance = distanceXYZ(&position, target);
        normalizeXYZ(&toEye);
        offsetAlong(&position, target, &toEye, distance);
        position.w = 1.0f;
    }
    copyVector(out, &position);
    return response;
}

int clipCameraRadius(CameraController *control, const Vec4 *eye, float radius, Vec4 *out)
{
    CollisionResult intersect;
    int response = 0;
    copyVector(out, eye);
    intersect.count = 0;
    setBodyHeading(control, eye, control->currentHeading);
    if (checkBodyRadius(control, radius, 0, &intersect, 0xffffff, 0x2050) && intersect.count) {
        copyVector(out, &intersect.point);
        response = 1;
    }
    if (clipStageRadius(out, radius, 0, out, 0))
        response = 1;
    return response;
}

int clipFollowCamera(CameraController *control, Vec4 *outputEye, Vec4 *target,
                     const Vec4 *inputEye, const Vec4 *inputTarget)
{
    Vec4 eye, newPoint, look, rayDir, playerPos, plane;
    float margin, distance;
    int obstructed = 0;
    copyVector(&eye, inputEye);
    copyVector(&look, inputTarget);
    addDisplacement(&playerPos, &control->anchor, &control->baseOffset);
    distance = distanceXYZ(&eye, &playerPos);
    if (distance > 10.0f)
        distance -= 10.0f;
    subtractPosition(&rayDir, &look, &eye);
    normalizeXYZ(&rayDir);
    offsetAlong(&look, &eye, &rayDir, distance);
    if (clipCameraLine(control, &look, &eye, &newPoint, &plane)) {
        copyVector(&eye, &newPoint);
        obstructed = 1;
    }
    distance = distanceXYZ(&playerPos, &eye);
    if (distance < 70.0f) {
        margin = 0.0f;
    } else if (distance < 400.0f) {
        distance -= 70.0f;
        margin = (60.0f / 330.0f) * distance;
        margin += 0.0f;
    } else {
        margin = 60.0f;
    }
    // Shrink the collision sphere immediately, but ease back out.
    if (margin > control->clipRadius)
        control->clipRadius = (margin - control->clipRadius) * 0.1f + control->clipRadius;
    else
        control->clipRadius = margin;

    if (control->clipRadius > 0.0f && clipCameraRadius(control, &eye, control->clipRadius, &newPoint)) {
        copyVector(&eye, &newPoint);
        obstructed = 1;
    }
    copyVector(outputEye, &eye);
    copyVector(target, &look);
    return obstructed;
}
