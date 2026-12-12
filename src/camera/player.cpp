#include "camera_control.h"
#include "screen.h"

void transformCameraPose(CameraController *control, float heading, Vec4 *eye, Vec4 *target,
                         Vec4 *localEye, Vec4 *localTarget)
{
    Matrix4 rotation;
    rotateY(&rotation, &control->transform, heading);
    localEye->w = 1.0f;
    applyMatrix(eye, &rotation, localEye);
    addDisplacement(eye, &control->anchor, eye);
    localTarget->w = 1.0f;
    applyMatrix(target, &rotation, localTarget);
    addDisplacement(target, &control->anchor, target);
}

void selectCameraOffset(CameraController *control, int mode)
{
    CameraPresets *presets = control->presets;
    copyVector(&control->baseOffset, &presets->offsets[presets->modes[mode].offset]);
}

void changeCameraMode(int player, int mode, int param, const Vec4 *subject,
                      float heading, int unused, int reset)
{
    CameraController *playCam = cameraControllers[player];
    CameraPresets *table = playCam->presets;
    if (playCam->mode == EventCamera)
        return;
    playCam->modeParam = param;
    if (mode == RebaseCamera && !reset) {
        playCam->previousMode = playCam->mode;
        playCam->mode = mode;
        return;
    }

    if (mode == FollowCamera) {
        switch (playCam->mode) {
        case 21: case 22: case 23: case 24: case 25:
        case 26: case 27: case 28: case 29: case 30:
        case 31: case 32: case 33: case 34: case 35:
            setCameraHeading(playCam, headingTo(&playCam->target, &playCam->eye));
            break;
        }
    }
    playCam->previousMode = playCam->mode;
    playCam->mode = mode;
    playCam->modePhase = 0;
    copyVector(&playCam->subject, subject);
    playCam->heading = heading;
    selectCameraOffset(playCam, mode);
    if (!table->modes[playCam->previousMode].transition || reset) {
        if (playCam->viewType < 4) {
            if (playCam->mode == SwayCamera || playCam->mode == TremorCamera) {
                resetCameraController(playCam, &playCam->subject, playCam->heading, 1);
            } else {
                resetCameraController(playCam, &playCam->subject, playCam->heading, 0);
                playCam->mode = mode;
            }
        }
    }
    switch (playCam->mode) {
    case 36:
        if (!(playCam->buttons & WhiteButton))
            playCam->eyeAngles.x = -0.27925268f;
        break;
    }
}

void resetCameraController(CameraController *control, const Vec4 *position, float heading, int mode)
{
    Camera *view = control->camera;
    CameraPresets *params = control->presets;
    Vec4 point, collision, hitNormal;
    copyVector(&control->subject, position);
    copyVector(&control->anchor, position);
    copyVector(&control->previousSubject, position);
    control->currentHeading = heading;
    control->heading = heading;
    control->previousHeading = heading;
    setOrigin(&control->eyeAngles);
    setOrigin(&control->targetAngles);
    clearCameraHistory(control, control->eyeHistory);
    clearCameraHistory(control, control->targetHistory);
    setOrigin(&control->offset);
    control->clipRadius = 0.0f;
    control->pitchOffset = 0.0f;
    control->state = 0;

    switch (mode) {
    case 0: {
        control->mode = FollowCamera;
        control->previousMode = FollowCamera;
        // Take the viewing direction from pose 23 and the distance from pose 0.
        float dist = distanceXYZ(&params->poses[0].target, &params->poses[0].eye);
        Vec4 dir;
        copyVector(&control->localTarget, &params->poses[23].target);
        subtractPosition(&dir, &params->poses[23].eye, &params->poses[23].target);
        normalizeXYZ(&dir);
        offsetAlong(&control->localEye, &params->poses[23].target, &dir, dist);
        control->localEye.w = 1.0f;
        copyVector(&control->baseOffset, &params->offsets[0]);
        setCameraTransition(control, 0);
        break;
    }
    case 1:
        setCameraTransition(control, -2);
        break;
    }

    addDisplacement(&point, &control->offset, &control->baseOffset);
    translateMatrix(&control->transform, &identity, &point);
    transformCameraPose(control, control->heading, &control->eye, &control->target,
                        &control->localEye, &control->localTarget);
    if (clipCameraLine(control, &control->target, &control->eye, &collision, &hitNormal))
        copyVector(&control->eye, &collision);
    copyVector(&view->eye, &control->eye);
    copyVector(&view->target, &control->target);
    subtractVector(&view->forward, &view->eye, &view->target);
    view->up.x = 0.0f;
    view->up.y = 1.0f;
    view->up.z = 0.0f;
    view->up.w = 0.0f;
}

void createCameraController(int player, const Vec4 *position, float heading, int character)
{
    CameraController *current = (CameraController *)createTask(
        updateCameraSequence, 0, sizeof(CameraController), "PlayCam");
    Vec4 playOrigin;
    Task *work;
    CameraPresets *profile;
    cameraControllers[player] = current;
    current->previousMode = 0;
    current->mode = 0;
    if (!player) {
        current->camera = &cameras[2];
        primaryCamera = current->camera;
        if (!(gameFlags & SplitScreen))
            current->viewport = &viewports[0];
        else
            current->viewport = &viewports[1];
    } else {
        current->camera = &cameras[3];
        secondaryCamera = current->camera;
        current->viewport = &viewports[2];
    }
    setOrigin(&playOrigin);
    initBody(current, &playOrigin, &playOrigin, 1.0f, -1.0f, 10);
    current->viewType = 0;
    current->state = 0;
    setCameraTransition(current, -2);
    current->camera->focalLength = 800.0f;
    current->character = (short)character;
    current->buttons = 0;
    current->pressed = 0;
    current->sticks.all = 0;
    current->unknown23a = 0;
    current->unknown238 = 0;
    current->transitionFrame = 0;
    current->clipDelay = 0;
    current->blockedFrames = 0;
    current->player = (unsigned char)player;
    current->unknown224 = 0.0f;
    current->unknown240 = 0;
    current->unknown242 = 0;
    current->stateOverride = 0;
    work = current;
    work->group = 128;
    current->presets = &characterCameras[character];
    profile = current->presets;
    resetCameraController(current, position, heading, 0);
    resetCameraShake(player);
}
