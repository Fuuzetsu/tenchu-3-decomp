#include "camera_control.h"

// The three modes share the same filtered pose update. Each reads the
// rate of its own mode, even if the current mode changed during setup.
#define FILTER_POSE(mode)                                                           \
    orientCameraPose(control, &viewpoint, &desiredTarget,                           \
                     &control->localEye, &control->localTarget);                    \
    subtractPosition(&eyeDelta, &viewpoint, &control->eye);                         \
    subtractPosition(&deltaToTarget, &desiredTarget, &control->target);               \
    filterCameraMotion(control, control->eyeHistory, &eyeDelta,                     \
                       setup->modes[mode].motionRate);                              \
    filterCameraMotion(control, control->targetHistory, &deltaToTarget,               \
                       setup->modes[mode].motionRate);                              \
    addDisplacement(&control->eye, &control->eye, &eyeDelta);                       \
    addDisplacement(&control->target, &control->target, &deltaToTarget)

void updateSwayCamera(CameraController *control, const Vec4 *subject, float heading)
{
    CameraSway *phase = &control->sway;
    CameraPresets *setup = control->presets;
    Vec4 worldOffset, eyeDelta, viewpoint, deltaToTarget, desiredTarget;
    float sway;
    copyVector(&control->anchor, subject);
    switch (control->modePhase) {
    case 0:
        phase->delay = 0;
        phase->increasing = 0;
        phase->step = 0;
        control->currentHeading = heading;
        selectCameraPose(control, 57);
        if (control->previousMode == 41) {
            control->modePhase = 2;
        } else if (control->viewType == RegionView || control->previousMode == ShotCamera) {
            resetCameraController(control, &control->anchor, control->currentHeading, 1);
            control->modePhase = 2;
        } else {
            ++control->modePhase;
        }
        break;
    case 1:
        control->currentHeading = heading;
        addDisplacement(&worldOffset, &control->offset, &control->baseOffset);
        translateMatrix(&control->transform, &identity, &worldOffset);
        ++phase->delay;
        if (phase->delay > 60)
            ++control->modePhase;
        break;
    case 2:
        if (control->currentHeading != heading || control->previousSubject.x != subject->x ||
            control->previousSubject.z != subject->z) {
            if (phase->increasing) {
                ++phase->step;
                if (phase->step > 20)
                    phase->increasing ^= 1;
            } else {
                --phase->step;
                if (phase->step < -20)
                    phase->increasing ^= 1;
            }
        }
        control->currentHeading = heading;
        selectCameraPose(control, 57);
        sway = phase->step * 0.3f;
        control->localEye.x += sway;
        control->localTarget.x += sway;
        if (sway < 0.0f)
            sway *= -1.0f;
        control->localEye.y += sway;
        control->localTarget.y += sway;
        if (updateSpecialCamera(control))
            return;
        break;
    }
    FILTER_POSE(SwayCamera);
}

void updateTremorCamera(CameraController *control, const Vec4 *subject, float heading)
{
    CameraTremor *phase = &control->tremor;
    CameraPresets *setup = control->presets;
    Vec4 worldOffset, eyeDelta, viewpoint, deltaToTarget, desiredTarget;
    float amplitude;
    unsigned char axisChoice;
    copyVector(&control->anchor, subject);
    switch (control->modePhase) {
    case 0:
        phase->delay = 0;
        control->currentHeading = heading;
        selectCameraPose(control, 6);
        if (control->previousMode == 42) {
            control->modePhase = 2;
        } else if (control->viewType == RegionView || control->previousMode == ShotCamera) {
            selectCameraPose(control, 6);
            resetCameraController(control, &control->anchor, control->currentHeading, 1);
            control->modePhase = 2;
            phase->elapsed = 0;
        } else {
            ++control->modePhase;
            phase->elapsed = 0;
        }
        if (!phase->elapsed) {
            phase->frame = 0;
            phase->direction = 0;
            phase->interval = 0;
            phase->unknown07 = 0;
        }
        break;
    case 1:
        control->currentHeading = heading;
        addDisplacement(&worldOffset, &control->offset, &control->baseOffset);
        translateMatrix(&control->transform, &identity, &worldOffset);
        ++phase->delay;
        if (phase->delay > 60)
            ++control->modePhase;
        else
            selectCameraPose(control, 7);
        break;
    case 2:
        control->currentHeading = heading;
        // Ramp up to a twenty-unit offset, changing axis more often as
        // the tremor intensifies. Never repeat the preceding direction.
        if (phase->elapsed < control->modeParam + 360)
            ++phase->elapsed;
        if (phase->elapsed > control->modeParam) {
            amplitude = (phase->elapsed - control->modeParam) * (20.0f / 360.0f);
            phase->interval = (unsigned char)(8 - (phase->elapsed - control->modeParam) / 72);
            ++phase->frame;
            if (phase->frame > phase->interval) {
                phase->frame = 0;
                axisChoice = (unsigned char)randomBelow(4);
                if (phase->direction != axisChoice) {
                    phase->direction = axisChoice;
                } else {
                    ++phase->direction;
                    if (phase->direction > 3)
                        phase->direction = 0;
                }
            }
            switch (phase->direction) {
            case 0: control->anchor.x += amplitude; break;
            case 1: control->anchor.x -= amplitude; break;
            case 2: control->anchor.z += amplitude; break;
            case 3: control->anchor.z -= amplitude; break;
            }
        }
        selectCameraPose(control, 6);
        if (updateSpecialCamera(control))
            return;
        break;
    }
    FILTER_POSE(TremorCamera);
}

void updateVerticalCamera(CameraController *control, const Vec4 *subject, float heading)
{
    short *phase = &control->verticalDelay;
    Camera *activeView = control->camera;
    CameraPresets *setup = control->presets;
    Vec4 worldOffset, eyeDelta, viewpoint, deltaToTarget, desiredTarget;
    copyVector(&control->anchor, subject);
    switch (control->modePhase) {
    case 0:
        *phase = 0;
        control->currentHeading = heading;
        selectCameraPose(control, 8);
        if (control->previousMode == 42) {
            control->modePhase = 2;
        } else if (control->viewType == RegionView) {
            resetCameraController(control, &control->anchor, control->currentHeading, 1);
            control->modePhase = 2;
        } else {
            ++control->modePhase;
        }
        break;
    case 1:
        control->currentHeading = heading;
        addDisplacement(&worldOffset, &control->offset, &control->baseOffset);
        translateMatrix(&control->transform, &identity, &worldOffset);
        ++*phase;
        if (*phase > 50)
            ++control->modePhase;
        FILTER_POSE(VerticalCamera);
        control->clipRadius = 0.0f;
        clipFollowCamera(control, &control->eye, &control->target, &control->eye, &control->target);
        copyVector(&activeView->eye, &control->eye);
        copyVector(&activeView->target, &control->target);
        break;
    case 2:
        if (control->previousSubject.y == control->subject.y) {
            changeCameraMode(control->player, FollowCamera, 0, subject, heading, control->viewType, 0);
        } else {
            control->currentHeading = heading;
            updateFollowCamera(control);
        }
        break;
    }
}
