#include "camera_control.h"
#include "character.h"
#include "screen.h"
#include "stage.h"

void selectModePose(CameraController *control, int mode)
{
    CameraPresets *table = control->presets;
    int index = table->modes[mode].pose;
    CameraPose *local = &control->presets->poses[index];
    copyVector(&control->localEye, &local->eye);
    copyVector(&control->localTarget, &local->target);
}

#define FRAME_COUNT(frames) ((gameFlags & Timing50Hz) ? truncateFloat((frames) * (5.0f / 6.0f)) : (frames))
#define CONTROLS_LOCKED ((controlLocks & 0x20) | ((1 << control->player) & controlLocks))
#define REMEMBER_PITCH()                                                           \
    orbitAngles(&s.angles, &control->eye, &control->target);                       \
    s.turn = wrapAngle(control->heading - s.angles.y);                             \
    if (s.turn > -1.2217305f && s.turn < 1.2217305f)                               \
        control->entryPitch = s.angles.x;                                          \
    else                                                                           \
        control->entryPitch = 0.0f
#define UPDATE_OFFSET()                                                            \
    addDisplacement(&s.offset, &control->offset, &control->baseOffset);            \
    translateMatrix(&control->transform, &identity, &s.offset)
#define MOVE_TO_HIT(shift)                                                         \
    subtractPosition(&shift, &s.eye, &s.hit);                                      \
    copyVector(&s.eye, &s.hit);                                                    \
    subtractPosition(&s.target, &s.target, &shift)
#define PLACE_SIDE_VIEW()                                                          \
    orientCameraPose(control, &s.eye, &s.target, &control->localEye,               \
                     &control->localTarget);                                       \
    addDisplacement(&s.pivot, &control->anchor, &control->baseOffset);             \
    if (clipCameraLine(control, &s.pivot, &s.eye, &s.hit, &s.normal)) {            \
        MOVE_TO_HIT(s.pivot);                                                      \
    }

#define LIMIT_AXIS(counter, maximum, frames)                                       \
    maximum = FRAME_COUNT(frames);                                                 \
    if (control->counter > maximum)                                                \
        control->counter = (short)maximum

// Stick levels 3 through 5 are neutral. The two directions of an axis
// share one ramp, so a reversal can start at full speed.
#define LOOK_INPUT(index, counter, negative, positive)                             \
    if (control->sticks.axis[index] <= 2) {                                        \
        s.buttons |= negative;                                                     \
        ++control->counter;                                                        \
        if (control->sticks.axis[index] <= 0) {                                    \
            LIMIT_AXIS(counter, s.limit, 20);                                      \
        } else if (control->sticks.axis[index] <= 1) {                             \
            LIMIT_AXIS(counter, s.limit, 5);                                       \
        } else {                                                                   \
            LIMIT_AXIS(counter, s.limit, 2);                                       \
        }                                                                          \
    } else if (control->sticks.axis[index] >= 6) {                                 \
        s.buttons |= positive;                                                     \
        ++control->counter;                                                        \
        if (control->sticks.axis[index] >= 8) {                                    \
            LIMIT_AXIS(counter, s.limit, 20);                                      \
        } else if (control->sticks.axis[index] >= 7) {                             \
            LIMIT_AXIS(counter, s.limit, 5);                                       \
        } else {                                                                   \
            LIMIT_AXIS(counter, s.limit, 2);                                       \
        }                                                                          \
    } else {                                                                       \
        control->counter = 0;                                                      \
    }

// Clamp each direction separately, including frames with no input.
#define PAN(angles, low, high)                                                     \
    if (s.buttons & Right) control->angles.y += s.yawStep;                         \
    if (control->angles.y > high) control->angles.y = high;                        \
    if (s.buttons & Left) control->angles.y -= s.yawStep;                          \
    if (control->angles.y < low) control->angles.y = low
#define TILT(angles, low, high)                                                    \
    if (s.buttons & Up) control->angles.x += s.pitchStep;                          \
    if (control->angles.x > high) control->angles.x = high;                        \
    if (s.buttons & Down) control->angles.x -= s.pitchStep;                        \
    if (control->angles.x < low) control->angles.x = low
#define SHIFT_WITH_TILT(angles, comparison, scale)                                 \
    if (control->angles.x comparison 0.0f) {                                       \
        control->offset.y = control->angles.x * scale;                             \
        UPDATE_OFFSET();                                                           \
    } else {                                                                       \
        control->offset.y = 0.0f;                                                  \
        UPDATE_OFFSET();                                                           \
    }

enum { ClipFromPivot, ClipDisplayedEye, NoLookClip };

int updateSpecialCamera(CameraController *control)
{
    struct {
        int limit;
        float pitchStep, yawStep;
        int clipMode;
        Vec4 normal, pivot;
        CameraPresets *presets;
        Camera *view;
        float turn;
        Vec4 target, inset;
        int leave, sideView, pose;
        float sensitivity;
        Vec4 hit;
        int looking;
        Vec4 eye, offset;
        unsigned buttons;
        union { Vec4 angles, delta; };
        float distance;
    } s;
    int turnLimit;
    s.presets = control->presets;
    s.view = control->camera;
    s.leave = 0;
    s.looking = 0;
    if (control->stateOverride) {
        s.looking = 1;
        control->sticks.all = 0;
        control->sticks.axis[0] = 4;
        control->sticks.axis[1] = 4;
        control->sticks.axis[2] = 4;
        control->sticks.axis[3] = 4;
    }
    s.buttons = control->buttons;
    s.buttons &= ~(Up | Down | Left | Right);
    if ((s.buttons & WhiteButton) && !CONTROLS_LOCKED && !control->state &&
        (control->mode == FollowCamera || control->mode == 6 ||
         control->mode == 1 || control->mode == 2)) {
        // A tap recenters. Only a continued hold enters the look view.
        if (control->lookFrames < FRAME_COUNT(8)) {
            if (!control->lookFrames) {
                REMEMBER_PITCH();
            }
            ++control->lookFrames;
            s.buttons &= ~WhiteButton;
            snapCameraHeading(control);
        }
    } else {
        control->lookFrames = 0;
    }
    if (((s.buttons & WhiteButton) && !CONTROLS_LOCKED) ||
        control->mode == 36 || control->mode == 37 || control->mode == 38 ||
        control->mode == 39 || control->mode == 40 || control->mode == 41 ||
        control->mode == 42) {
        switch (control->mode) {
        case 5: case 11: case 12: case 13: case 14: case 15: case VerticalCamera: case 43:
            break;
        default:
            s.looking = 1;
        }
        control->currentHeading = control->heading;
    }

    if (s.looking) {
        if (!control->state) {
            switch (control->mode) {
            case FollowCamera: case 6:
                control->eyeAngles.x = control->entryPitch;
                break;
            case 37: case 38: case 39: case 40:
                REMEMBER_PITCH();
                control->eyeAngles.x = control->entryPitch;
                break;
            }
        }
        if (control->heading != control->previousHeading) {
            if (control->eyeAngles.y != 0.0f) {
                s.turn = wrapAngle(control->heading - control->previousHeading);
                control->eyeAngles.y = wrapAngle(control->eyeAngles.y - s.turn);
            }
            control->targetAngles.y = 0.0f;
            control->previousHeading = control->heading;
        }
        switch (control->mode) {
        case 6: selectCameraPose(control, 24); s.sideView = 0; break;
        case 21: selectCameraPose(control, 28); s.sideView = 1; break;
        case 22: selectCameraPose(control, 29); s.sideView = 1; break;
        case 23: selectCameraPose(control, 30); s.sideView = 1; break;
        case 24: selectCameraPose(control, 33); s.sideView = 1; break;
        case 25: selectCameraPose(control, 34); s.sideView = 1; break;
        case 26: selectCameraPose(control, 38); s.sideView = 1; break;
        case 28: selectCameraPose(control, 40); s.sideView = 1; break;
        case 27: selectCameraPose(control, 39); s.sideView = 1; break;
        case 29: selectCameraPose(control, 43); s.sideView = 1; break;
        case 30: selectCameraPose(control, 44); s.sideView = 1; break;
        case 31: selectCameraPose(control, 48); s.sideView = 1; break;
        case 32: selectCameraPose(control, 49); s.sideView = 1; break;
        case 33: selectCameraPose(control, 50); s.sideView = 1; break;
        case 34: selectCameraPose(control, 53); s.sideView = 1; break;
        case 35: selectCameraPose(control, 54); s.sideView = 1; break;
        case 18: selectCameraPose(control, 56); s.sideView = 0; break;
        case SwayCamera: selectCameraPose(control, 58); s.sideView = 0; break;
        case TremorCamera: selectCameraPose(control, 10); s.sideView = 0; break;
        case 36: selectModePose(control, 36); s.sideView = 0; break;
        case 37: selectModePose(control, 37); s.sideView = 0; break;
        case 38: selectModePose(control, 38); s.sideView = 0; break;
        case 39: selectModePose(control, 39); s.sideView = 0; break;
        case 40: selectModePose(control, 40); s.sideView = 0; break;
        case 41: selectModePose(control, 41); s.sideView = 0; break;
        case 42: selectModePose(control, 42); s.sideView = 0; break;
        default: selectCameraPose(control, 11); s.sideView = 0; break;
        }
        if (s.sideView) {
            if (!(s.buttons & LeftTrigger))
                s.leave = 2;
            if (control->state == 1)
                s.leave = 2;
            control->state = 2;
        } else {
            control->state = 1;
        }
    } else {
        s.leave = 1;
    }
    if (s.leave) {
        if (control->state >= 1) {
            control->state = 0;
            playerActors[control->player]->unknown4dc = 0;
            control->clipDelay = (unsigned char)FRAME_COUNT(60);
            snapCameraHeading(control);
            control->zoom = 0.0f;
        }
        setOrigin(&control->eyeAngles);
        setOrigin(&control->targetAngles);
        setOrigin(&control->offset);
        UPDATE_OFFSET();
        control->panFrames = 0;
        control->tiltFrames = 0;
        switch (control->mode) {
        case 21: case 22: case 23: case 24: case 25: case 26: case 27: case 28:
        case 29: case 30: case 31: case 32: case 33: case 34: case 35:
            followCameraHeading(control, 0.5f);
            control->clipDelay = (unsigned char)FRAME_COUNT(60);
            clearCameraHistory(control, control->eyeHistory);
            clearCameraHistory(control, control->targetHistory);
            s.pose = s.presets->modes[control->mode].pose;
            copyVector(&control->localTarget, &s.presets->poses[s.pose].target);
            copyVector(&control->localEye, &s.presets->poses[s.pose].eye);
            switch (control->mode) {
            case 26: case 31:
                pitchForTerrain(control, &control->localEye, &control->localTarget, 2);
                PLACE_SIDE_VIEW()
                if (clipCameraRadius(control, &s.eye, 20.0f, &s.hit)) {
                    MOVE_TO_HIT(s.pivot);
                }
                break;
            default:
                PLACE_SIDE_VIEW()
            }
            subtractPosition(&s.delta, &s.eye, &control->eye);
            filterCameraMotion(control, control->eyeHistory, &s.delta,
                               s.presets->modes[control->mode].motionRate);
            addDisplacement(&control->eye, &control->eye, &s.delta);
            subtractPosition(&s.delta, &s.target, &control->target);
            filterCameraMotion(control, control->targetHistory, &s.delta,
                               s.presets->modes[control->mode].motionRate);
            addDisplacement(&control->target, &control->target, &s.delta);
            copyVector(&s.view->eye, &control->eye);
            copyVector(&s.view->target, &control->target);
            return 1;
        default:
            if (s.leave > 1) {
                copyVector(&s.view->eye, &control->eye);
                copyVector(&s.view->target, &control->target);
                return 1;
            }
            return 0;
        }
    }

    setCameraFocalLength(control, 1);
    LOOK_INPUT(2, panFrames, Left, Right)
    LOOK_INPUT(3, tiltFrames, Up, Down)
    s.pitchStep = control->tiltFrames * ((gameFlags & Timing50Hz) ? 0.0027227134f : 0.0022689279f);
    s.yawStep = control->panFrames * ((gameFlags & Timing50Hz) ? 0.0041887905f : 0.0034906585f);

    if (activeSkills[control->player] & NinjaVision) {
        if (control->sticks.axis[1] <= 2) {
            ++control->turnFrames;
            if (control->sticks.axis[1] <= 0) {
                LIMIT_AXIS(turnFrames, turnLimit, 30);
            } else if (control->sticks.axis[1] <= 1) {
                LIMIT_AXIS(turnFrames, turnLimit, 20);
            } else {
                LIMIT_AXIS(turnFrames, turnLimit, 10);
            }
            control->zoom += control->turnFrames * ((gameFlags & Timing50Hz) ? 7.2f : 6.0f);
        } else if (control->sticks.axis[1] >= 6) {
            ++control->turnFrames;
            if (control->sticks.axis[1] >= 8) {
                LIMIT_AXIS(turnFrames, turnLimit, 30);
            } else if (control->sticks.axis[1] >= 7) {
                LIMIT_AXIS(turnFrames, turnLimit, 20);
            } else {
                LIMIT_AXIS(turnFrames, turnLimit, 10);
            }
            control->zoom += control->turnFrames * ((gameFlags & Timing50Hz) ? -7.2f : -6.0f);
        } else {
            control->turnFrames = 0;
        }
        if (control->zoom < cameraFocalLengths[1])
            control->zoom = cameraFocalLengths[1];
        else if (control->zoom > 3000.0f)
            control->zoom = 3000.0f;
        if (control->zoom != cameraFocalLengths[1]) {
            s.sensitivity = 1.0f - (control->zoom - cameraFocalLengths[1]) /
                                     (3000.0f - cameraFocalLengths[1]);
            if (s.sensitivity < 0.2f)
                s.sensitivity = 0.2f;
            s.pitchStep *= s.sensitivity;
            s.yawStep *= s.sensitivity;
        }
        control->camera->focalLength = control->zoom;
    }

    switch (control->mode) {
    case 26: case 31:
        s.clipMode = ClipFromPivot;
        setOrigin(&control->eyeAngles);
        if (control->mode == 26) {
            PAN(targetAngles, -2.9670596f, 1.5707964f);
        } else {
            PAN(targetAngles, -1.7453293f, 2.9670596f);
        }
        TILT(targetAngles, -1.3962635f, 1.3962635f);
        SHIFT_WITH_TILT(targetAngles, >, -100.0f)
        break;
    case 21: case 22: case 23: case 24: case 25:
    case 27: case 28: case 29: case 30:
    case 32: case 33: case 34: case 35:
        s.clipMode = ClipFromPivot;
        setOrigin(&control->eyeAngles);
        PAN(targetAngles, -1.5707964f, 1.5707964f);
        TILT(targetAngles, -1.3962635f, 1.3962635f);
        SHIFT_WITH_TILT(targetAngles, >, -150.0f)
        break;
    case 18:
        s.clipMode = ClipDisplayedEye;
        setOrigin(&control->targetAngles);
        PAN(eyeAngles, -1.3962635f, 1.3962635f);
        TILT(eyeAngles, -0.78539819f, 1.2217305f);
        SHIFT_WITH_TILT(eyeAngles, <, 100.0f)
        break;
    case SwayCamera: case 41:
        s.clipMode = ClipFromPivot;
        setOrigin(&control->eyeAngles);
        PAN(targetAngles, -1.7453293f, 1.7453293f);
        TILT(targetAngles, -0.69813168f, 0.69813168f);
        break;
    case TremorCamera: case 42:
        s.clipMode = NoLookClip;
        setOrigin(&control->eyeAngles);
        PAN(targetAngles, -1.7453293f, 1.7453293f);
        TILT(targetAngles, -1.8325957f, 0.69813168f);
        break;
    case 36:
        s.clipMode = ClipDisplayedEye;
        setOrigin(&control->targetAngles);
        PAN(eyeAngles, -1.7453293f, 1.7453293f);
        TILT(eyeAngles, -1.308997f, 1.3962635f);
        SHIFT_WITH_TILT(eyeAngles, <, 100.0f)
        break;
    default:
        s.clipMode = ClipDisplayedEye;
        setOrigin(&control->targetAngles);
        PAN(eyeAngles, -1.7453293f, 1.7453293f);
        TILT(eyeAngles, -1.308997f, 1.3962635f);
        SHIFT_WITH_TILT(eyeAngles, <, 100.0f)
    }

    orbitCameraPose(control, &s.eye, &s.target, &control->localEye, &control->localTarget);
    if (s.clipMode == ClipFromPivot) {
        addDisplacement(&s.offset, &control->anchor, &control->baseOffset);
        subtractPosition(&s.inset, &s.offset, &s.eye);
        if (clipCameraLine(control, &s.offset, &s.eye, &s.hit, &s.normal)) {
            MOVE_TO_HIT(s.offset);
        }
        normalizeXYZ(&s.inset);
        scaleXYZInPlace(&s.inset, 15.0f);
        addDisplacement(&s.eye, &s.eye, &s.inset);
        addDisplacement(&s.target, &s.target, &s.inset);
    }
    subtractPosition(&s.delta, &s.eye, &control->eye);
    recordCameraMotion(control, control->eyeHistory, &s.delta, 0.1f);
    addDisplacement(&control->eye, &control->eye, &s.delta);
    subtractPosition(&s.delta, &s.target, &control->target);
    recordCameraMotion(control, control->targetHistory, &s.delta, 0.1f);
    addDisplacement(&control->target, &control->target, &s.delta);
    copyVector(&s.view->eye, &control->eye);
    copyVector(&s.view->target, &control->target);
    if (s.clipMode == ClipDisplayedEye) {
        addDisplacement(&s.pivot, &control->anchor, &control->baseOffset);
        s.distance = distanceXYZ(&s.pivot, &control->eye);
        if (s.distance > 20.0f) {
            subtractPosition(&s.delta, &control->target, &control->eye);
            s.distance -= 20.0f;
            normalizeXYZ(&s.delta);
            offsetAlong(&s.delta, &control->eye, &s.delta, s.distance);
            s.delta.w = 1.0f;
            if (clipCameraLine(control, &s.delta, &control->eye, &s.hit, &s.normal))
                copyVector(&s.view->eye, &s.hit);
        }
    }
    if (control->mode == 36) {
        orbitAngles(&s.angles, &control->eye, &control->target);
        control->pitchOffset = s.angles.x + 0.34906584f;
    }
    return 1;
}
