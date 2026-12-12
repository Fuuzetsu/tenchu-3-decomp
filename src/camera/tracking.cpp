#include "camera_control.h"
#include "stage.h"

#define WORLD_OFFSET()                                                           \
    rotateY(&s.rotation, &identity, s.control->currentHeading);                   \
    addDisplacement(&s.offset, &s.control->offset, &s.control->baseOffset);       \
    applyMatrix(&s.offset, &s.rotation, &s.offset);                               \
    addDisplacement(&s.offset, &s.offset, &s.control->anchor)

void updatePlayerCamera(int player, Vec4 *subject, float heading, int viewType)
{
    struct {
        Matrix4 rotation;
        int unused;
        Vec4 offset;
        Camera *view;
        CameraPresets *presets;
        int regionActive;
        CameraController *control;
        int overrideRegion;
    } s;

    s.control = cameraControllers[player];
    s.view = s.control->camera;
    s.presets = s.control->presets;
    switch (s.control->mode) {
    case ShotCamera:
    case EventCamera:
        return;
    }
    copyVector(&s.control->subject, subject);
    s.control->heading = heading;
    if (playerActors[player]) {
        s.control->buttons = playerActors[player]->buttons;
        s.control->pressed = playerActors[player]->pressedButtons;
        s.control->sticks = sticks[player];
    } else {
        s.control->buttons = 0;
        s.control->pressed = 0;
        s.control->sticks.all = 0;
    }

    if (s.control->mode == RebaseCamera) {
        // Preserve the view relative to the old anchor for the next follow step.
        s.control->mode = s.control->previousMode;
        clearCameraHistory(s.control, s.control->eyeHistory);
        clearCameraHistory(s.control, s.control->targetHistory);
        WORLD_OFFSET();
        subtractPosition(&s.control->eye, &s.control->eye, &s.offset);
        subtractPosition(&s.control->target, &s.control->target, &s.offset);
        rotateY(&s.rotation, &identity, -s.control->currentHeading);
        applyMatrix(&s.control->localEye, &s.rotation, &s.control->eye);
        applyMatrix(&s.control->localTarget, &s.rotation, &s.control->target);

        s.control->currentHeading = heading;
        copyVector(&s.control->anchor, subject);
        WORLD_OFFSET();
        addDisplacement(&s.control->target, &s.control->target, &s.offset);
        addDisplacement(&s.control->eye, &s.control->eye, &s.offset);
    }
    setCameraFocalLength(s.control, 0);
    if (s.control->mode == ShotCamera || s.control->mode == 46 || s.control->mode == SwayCamera) {
        s.regionActive = 0;
    } else {
        s.overrideRegion = 0;
        if (viewType == RegionView) {
            switch (s.control->mode) {
            case 6: case 7: case 8:
            case 18: case 19: case 20: case 21: case 22: case 23:
            case 24: case 25: case 26: case 27: case 28: case 29:
            case 30: case 31: case 32: case 33: case 34: case 35:
                viewType = 2;
                s.overrideRegion = 1;
                break;
            }
        }
        switch (viewType) {
        case RegionView:
            s.regionActive = 1;
            if (s.control->viewType != RegionView || s.control->previousMode == ShotCamera ||
                s.control->previousMode == 46 || s.control->previousMode == SwayCamera)
                updateRegionCamera(s.control, subject, heading, 1);
            else
                updateRegionCamera(s.control, subject, heading, 0);
            s.control->viewType = RegionView;
            break;
        default:
            s.regionActive = 0;
            if (s.control->viewType == RegionView && s.overrideRegion) {
                viewType = RegionView;
                s.control->regionChanged = 0;
            } else if (s.control->viewType == RegionView) {
                int previousMode = s.control->mode;
                resetCameraController(s.control, &s.control->anchor, s.control->regionHeading, 0);
                changeCameraMode(player, previousMode, 0, &s.control->anchor, s.control->heading,
                                 viewType, 0);
                s.control->regionChanged = 1;
            } else {
                s.control->regionChanged = 0;
            }
            s.control->regionIndex = -1;
            break;
        }
    }

    if (!s.regionActive) {
        s.control->viewType = viewType;
        switch (s.control->mode) {
        case 10:
            copyVector(&s.control->anchor, subject);
            resetCameraController(s.control, subject, heading, 0);
            updateFollowCamera(s.control);
            break;
        case 11:
        case 12:
            if (s.control->previousSubject.y == s.control->subject.y) {
                changeCameraMode(player, FollowCamera, 0, subject, heading, viewType, 0);
            } else {
                copyVector(&s.control->anchor, subject);
                updateFollowCamera(s.control);
            }
            break;
        case 43:
            updateFollowCamera(s.control);
            break;
        case SwayCamera:
            updateSwayCamera(s.control, subject, heading);
            copyVector(&s.view->eye, &s.control->eye);
            copyVector(&s.view->target, &s.control->target);
            break;
        case TremorCamera:
            updateTremorCamera(s.control, subject, heading);
            copyVector(&s.view->eye, &s.control->eye);
            copyVector(&s.view->target, &s.control->target);
            break;
        case VerticalCamera:
            updateVerticalCamera(s.control, subject, heading);
            break;
        default:
            copyVector(&s.control->anchor, subject);
            updateFollowCamera(s.control);
            break;
        }
    }
    copyVector(&s.control->previousSubject, &s.control->subject);
    s.control->previousHeading = s.control->heading;
    applyCameraShake(s.control);
    subtractVector(&s.view->forward, &s.view->eye, &s.view->target);
    s.view->up.x = 0.0f;
    s.view->up.y = 1.0f;
    s.view->up.z = 0.0f;
    s.view->up.w = 0.0f;
}

void selectCameraPose(CameraController *control, int index)
{
    CameraPresets *presets = control->presets;
    CameraPose *pose = &control->presets->poses[index];
    copyVector(&control->localEye, &pose->eye);
    copyVector(&control->localTarget, &pose->target);
}
