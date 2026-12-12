#include "camera_control.h"
#include "screen.h"

CameraController *cameraControllers[2];
float cameraFocalLengths[2] = {500.0f, 500.0f};

void updateCameraSequence(void *task)
{
    CameraController *control = (CameraController *)task;
    switch (control->mode) {
    case EventCamera:
        updateCameraEvent(control);
        applyCameraShake(control);
        break;
    case ShotCamera:
        updateCameraShot(control);
        applyCameraShake(control);
        break;
    }
}

void setCameraFocalLength(CameraController *control, int index)
{
    control->camera->focalLength = cameraFocalLengths[index];
}

void setCameraHeading(CameraController *control, float heading)
{
    control->heading = heading;
    control->currentHeading = heading;
}

void snapCameraHeading(CameraController *control)
{
    control->currentHeading = control->heading;
}

float followCameraHeading(CameraController *control, float rate)
{
    float difference = wrapAngle(control->heading - control->currentHeading);
    difference = wrapAngle(difference * ((gameFlags & Timing50Hz) ? rate * 1.2f : rate));
    control->currentHeading = wrapAngle(control->currentHeading + difference);
    return difference;
}

void setCameraTransition(CameraController *control, int transition)
{
    control->transition = transition;
    control->transitionFrame = 0;
}

int cameraState(int player)
{
    CameraController *playCam = cameraControllers[player];
    int state;
    if (playCam->mode == ShotCamera || playCam->mode == EventCamera)
        state = 0;
    else if (playCam->state == 2 || playCam->stateOverride == 1)
        state = 1;
    else if (playCam->stateOverride == 2)
        state = 2;
    else
        state = playCam->state;
    return state;
}

void overrideCameraState(int player, unsigned char state)
{
    CameraController *control = cameraControllers[player];
    control->stateOverride = state;
}

void clearCameraControllers()
{
    for (int i = 0; i < 2; ++i)
        cameraControllers[i] = 0;
}

void destroyTask(void *task);

void releaseCameraControllers()
{
    for (int i = 0; i < 2; ++i) {
        if (cameraControllers[i]) {
            destroyTask(cameraControllers[i]);
            cameraControllers[i] = 0;
        }
    }
    primaryCamera = &cameras[0];
}
