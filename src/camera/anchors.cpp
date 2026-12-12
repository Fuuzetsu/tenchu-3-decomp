#include "camera_control.h"

void startCameraShot(int player, int id, int, const Vec4 *first, const Vec4 *second,
                     const float *firstHeading, const float *secondHeading, const Vec4 *alternate)
{
    CameraController *playCam = cameraControllers[player];
    ShotPlayback *state = &playCam->shot;
    if (playCam->mode == EventCamera)
        return;
    playCam->previousMode = playCam->mode;
    playCam->mode = ShotCamera;
    setShotAnchors(playCam, first, second, firstHeading, secondHeading, alternate);
    state->sequence = (unsigned char)id;
    state->phase = 0;
    state->elapsed = 0;
    state->frame = 0;
    state->collision = 0;
    updateCameraShot(playCam);
}

void setShotAnchors(CameraController *control, const Vec4 *first, const Vec4 *second,
                    const float *firstHeading, const float *secondHeading, const Vec4 *alternate)
{
    ShotPlayback *state = &control->shot;
    state->first = first;
    state->second = second;
    state->firstHeading = firstHeading;
    state->secondHeading = secondHeading;
    state->alternate = alternate;
}

void disableShotCollision(int player)
{
    CameraController *playCam = cameraControllers[player];
    ShotPlayback *state = &playCam->shot;
    state->collision = 2;
}

void selectShotAnchor(CameraController *control, unsigned char mode)
{
    ShotPlayback *state = &control->shot;
    switch (mode) {
    case 0:
        if (!state->frame) {
            copyVector(&control->anchor, state->first);
            control->currentHeading = *state->firstHeading;
        }
        break;
    case 1:
        if (!state->frame) {
            copyVector(&control->anchor, state->second);
            control->currentHeading = *state->secondHeading;
        }
        break;
    case 2:
        copyVector(&control->anchor, state->first);
        control->currentHeading = *state->firstHeading;
        break;
    case 3:
        copyVector(&control->anchor, state->second);
        control->currentHeading = *state->secondHeading;
        break;
    case 4:
        copyVector(&control->anchor, state->alternate);
        control->currentHeading = *state->firstHeading;
        break;
    }
}

float orbitAngles(Vec4 *angles, const Vec4 *eye, const Vec4 *target)
{
    Matrix4 level;
    Vec4 ray;
    subtractPosition(&ray, eye, target);
    ray.w = 1.0f;
    angles->y = wrapAngle(headingXZ(ray.x, ray.z));
    rotateY(&level, &identity, -angles->y);
    applyMatrix(&ray, &level, &ray);
    angles->x = wrapAngle(headingXZ(-ray.y, ray.z));
    return squareRoot(lengthSquared(&ray));
}

void positionCameraShot(CameraController *, const Vec4 *anchor, float heading,
                        Vec4 *eye, Vec4 *target, const Vec4 *localEye, const Vec4 *localTarget,
                        const Vec4 *angles)
{
    Vec4 direction, eyeShift;
    float angle, span;
    Matrix4 rotationMatrix;
    copyVector(eye, localEye);
    copyVector(target, localTarget);
    span = orbitAngles(&direction, eye, target);
    angle = wrapAngle(direction.x + angles->x);
    rotateX(&rotationMatrix, &identity, angle);
    angle = wrapAngle(direction.y + angles->y);
    rotateY(&rotationMatrix, &rotationMatrix, angle);
    translateMatrix(&rotationMatrix, &rotationMatrix, target);
    eyeShift.x = 0.0f;
    eyeShift.y = 0.0f;
    eyeShift.z = span;
    eyeShift.w = 1.0f;
    applyMatrix(eye, &rotationMatrix, &eyeShift);

    rotateY(&rotationMatrix, &identity, heading);
    applyMatrix(eye, &rotationMatrix, eye);
    addDisplacement(eye, anchor, eye);
    applyMatrix(target, &rotationMatrix, target);
    addDisplacement(target, anchor, target);
}
