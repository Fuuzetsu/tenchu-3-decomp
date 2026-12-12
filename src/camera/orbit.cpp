#include "camera_control.h"

void orbitCameraPose(CameraController *control, Vec4 *eye, Vec4 *target,
                     const Vec4 *localEye, const Vec4 *localTarget)
{
    Vec4 pitchYaw;
    Matrix4 rotate;
    Vec4 offset;
    Matrix4 camera;
    float depth = orbitAngles(&pitchYaw, localEye, localTarget);
    rotateY(&camera, &control->transform, control->currentHeading);
    rotateX(&rotate, &identity, wrapAngle(pitchYaw.x + control->eyeAngles.x));
    rotateY(&rotate, &rotate, wrapAngle(pitchYaw.y + control->eyeAngles.y));
    translateMatrix(&rotate, &rotate, localTarget);
    combineMatrices(&rotate, &camera, &rotate);
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = depth;
    offset.w = 1.0f;
    applyMatrix(eye, &rotate, &offset);
    addDisplacement(eye, &control->anchor, eye);

    rotateX(&rotate, &identity, wrapAngle(pitchYaw.x + control->eyeAngles.x + control->targetAngles.x));
    rotateY(&rotate, &rotate, wrapAngle(pitchYaw.y + control->eyeAngles.y + control->targetAngles.y
                                       + control->currentHeading));
    translateMatrix(&rotate, &rotate, eye);
    if (control->targetAngles.x != 0.0f || control->targetAngles.y != 0.0f) {
        normalizeXYZ(&offset);
        scaleXYZ(&offset, &offset, -200.0f);
    } else {
        scaleXYZ(&offset, &offset, -1.0f);
    }
    applyMatrix(target, &rotate, &offset);
}

void orientCameraPose(CameraController *control, Vec4 *eye, Vec4 *target,
                      Vec4 *localEye, Vec4 *localTarget)
{
    Matrix4 rotation;
    rotateY(&rotation, &control->transform, control->currentHeading);
    localEye->w = 1.0f;
    applyMatrix(eye, &rotation, localEye);
    addDisplacement(eye, &control->anchor, eye);
    localTarget->w = 1.0f;
    applyMatrix(target, &rotation, localTarget);
    addDisplacement(target, &control->anchor, target);
}

void pitchCameraEye(Vec4 *eye, const Vec4 *target, float pitch)
{
    Matrix4 rotation;
    subtractPosition(eye, eye, target);
    rotateX(&rotation, &identity, pitch);
    translateMatrix(&rotation, &rotation, target);
    applyMatrix(eye, &rotation, eye);
}
