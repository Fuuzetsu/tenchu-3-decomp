#include "camera_control.h"
#include "screen.h"
#include "stage.h"

#define HALF_PI 1.57079633f
#define TURN_85 1.4835298f
#define TURN_175 3.0543261f
#define FRAME_COUNT(frames) ((gameFlags & Timing50Hz) ? truncateFloat((frames) * (5.0f / 6.0f)) : (frames))
#define TURN_STEP(step) ((gameFlags & Timing50Hz) ? (step) * 1.2f : (step))
#define CONTROLS_LOCKED ((controlLocks & 0x20) | ((1 << control->player) & controlLocks))
#define LIMIT_TURN(frames)                                                        \
    turnLimit = FRAME_COUNT(frames);                                               \
    if (control->turnFrames > turnLimit)                                          \
        control->turnFrames = (short)turnLimit

int updateFollowCamera(CameraController *control)
{
    struct {
        float angle;
        Vec4 normal, pivot, localEye;
        float turnStep;
        CameraPresets *presets;
        Camera *view;
        Vec4 direction, worldTarget, nextEye;
        float initialHeading, distance;
        Vec4 adjustedEye;
        union { Vec4 viewAngles, targetDelta; };
        float fullDistance;
        int pose;
        float ratio;
        Vec4 adjustedTarget, clipped;
        int unused;
        Vec4 worldEye, nextTarget;
        union { int manualTurn, obstruction; };
        union { Vec4 angles, delta; };
        Vec4 localTarget;
        float pitch;
    } s;
    int turnLimit;
    if (onlineSessionActive() && !isSessionHost())
        return 0;
    s.presets = control->presets;
    s.view = control->camera;
    s.unused = 0;
    if (updateSpecialCamera(control))
        return 0;

    s.initialHeading = control->currentHeading;
    s.manualTurn = 0;
    if ((control->buttons & RightTrigger) && !CONTROLS_LOCKED) {
        followCameraHeading(control, 0.2f);
    } else {
        if (control->mode != FollowCamera)
            control->unknown240 = 0;
        switch (control->mode) {
        case FollowCamera:
            s.manualTurn = 1;
            break;
        case 1:
        case 2:
            s.angle = wrapAngle(control->heading - control->currentHeading);
            if (s.angle < HALF_PI && s.angle > -HALF_PI) {
                s.angle = wrapAngle(s.angle * ((gameFlags & Timing50Hz) ? 0.036f : 0.03f));
                control->currentHeading = wrapAngle(control->currentHeading + s.angle);
            } else if (s.angle < TURN_175 && s.angle > -TURN_175) {
                // Behind the subject, use the distance to the 175-degree
                // limit. Leave the final five degrees alone.
                if (s.angle < 0.0f) {
                    s.angle = wrapAngle(s.angle + HALF_PI);
                    s.angle = wrapAngle(-TURN_85 - s.angle);
                } else {
                    s.angle = wrapAngle(s.angle - HALF_PI);
                    s.angle = wrapAngle(TURN_85 - s.angle);
                }
                s.angle = wrapAngle(s.angle * TURN_STEP(0.02f));
                control->currentHeading = wrapAngle(control->currentHeading + s.angle);
            }
            s.manualTurn = 1;
            break;
        case 6: case 7: case 8:
        case 18: case 19: case 20: case 21: case 22: case 23:
        case 24: case 25: case 26: case 27: case 28: case 29:
        case 30: case 31: case 32: case 33: case 34: case 35:
            followCameraHeading(control, 0.2f);
            break;
        case 5:
            followCameraHeading(control, 0.2f);
            break;
        }
    }
    if (s.manualTurn && !CONTROLS_LOCKED) {
        if (control->sticks.axis[0] <= 2) {
            control->currentHeading = s.initialHeading;
            ++control->turnFrames;
            control->unknown240 = 0;
            if (control->sticks.axis[0] <= 0) {
                LIMIT_TURN(60);
            } else if (control->sticks.axis[0] <= 1) {
                LIMIT_TURN(30);
            } else {
                LIMIT_TURN(15);
            }
            s.turnStep = control->turnFrames * TURN_STEP(-0.00087266462f);
            control->currentHeading = wrapAngle(control->currentHeading + s.turnStep);
        } else if (control->sticks.axis[0] >= 6) {
            control->currentHeading = s.initialHeading;
            ++control->turnFrames;
            control->unknown240 = 0;
            if (control->sticks.axis[0] >= 8) {
                LIMIT_TURN(60);
            } else if (control->sticks.axis[0] >= 7) {
                LIMIT_TURN(30);
            } else {
                LIMIT_TURN(15);
            }
            s.turnStep = control->turnFrames * TURN_STEP(0.00087266462f);
            control->currentHeading = wrapAngle(control->currentHeading + s.turnStep);
        } else {
            control->turnFrames = 0;
        }
    }

    s.pose = s.presets->modes[control->mode].pose;
    if (control->mode == 2) {
        control->transitionFrame = 0;
        s.pose = 0;
    } else {
        control->transitionFrame = 0;
    }
    if (control->viewType == 2 && s.pose == 0)
        s.pose = 1;
    if (control->poseIndex < 0) {
        control->clipDelay = 0;
        copyVector(&control->localTarget, &s.presets->poses[s.pose].target);
        copyVector(&control->localEye, &s.presets->poses[s.pose].eye);
        if (control->poseIndex == -2)
            orientCameraPose(control, &control->eye, &control->target,
                             &control->localEye, &control->localTarget);
        control->poseIndex = s.pose;
    }
    if (control->poseIndex != s.pose)
        control->poseIndex = s.pose;
    copyVector(&s.localTarget, &s.presets->poses[control->poseIndex].target);
    copyVector(&s.localEye, &s.presets->poses[control->poseIndex].eye);
    s.pitch = 0.0f;
    switch (control->mode) {
    case FollowCamera: case 1: case 2: case 3: case 4: case 6: case 7: case 8:
        orbitAngles(&s.angles, &s.localEye, &s.localTarget);
        orbitAngles(&s.viewAngles, &control->eye, &control->target);
        control->pitchOffset = s.viewAngles.x - s.angles.x;
        s.pitch = pitchForTerrain(control, &s.localEye, &s.localTarget, 0);
        break;
    case 11: case 12: case VerticalCamera:
        pitchForTerrain(control, &s.localEye, &s.localTarget, 1);
        control->clipDelay = 1;
        control->pitchOffset = 0.0f;
        break;
    case 14: case 15:
        pitchCameraEye(&s.localEye, &s.localTarget, control->pitchOffset);
        break;
    case 13:
        pitchCameraEye(&s.localEye, &s.localTarget, control->pitchOffset);
        break;
    default:
        control->pitchOffset = 0.0f;
    }

    if (s.presets->modes[control->mode].track == 1 &&
        s.presets->modes[control->previousMode].transition == 2) {
        subtractPosition(&s.delta, &s.localTarget, &control->localTarget);
        offsetAlong(&s.localTarget, &control->localTarget, &s.delta, s.presets->modes[control->mode].poseStep);
        subtractPosition(&s.delta, &s.localEye, &control->localEye);
        offsetAlong(&s.localEye, &control->localEye, &s.delta, s.presets->modes[control->mode].poseStep);
    }
    orientCameraPose(control, &s.worldEye, &s.worldTarget, &s.localEye, &s.localTarget);
    addDisplacement(&s.pivot, &control->anchor, &control->baseOffset);
    s.fullDistance = distanceXZ(&s.pivot, &s.worldEye);
    copyVector(&control->localTarget, &s.localTarget);
    copyVector(&control->localEye, &s.localEye);
    if (clipFollowCamera(control, &s.worldEye, &s.worldTarget, &s.worldEye, &s.worldTarget)) {
        if ((control->mode == 2 && s.pose == 2) || control->mode == 13 || control->mode == 43 ||
            control->mode == 11 || control->mode == 12 || control->mode == VerticalCamera) {
            // Keep the clipped pose in these modes.
        } else {
            // Blend from the close-up pose to the requested one according
            // to how much of the original horizontal distance is available.
            orbitAngles(&s.angles, &s.worldEye, &s.worldTarget);
            s.distance = distanceXZ(&s.pivot, &s.worldEye);
            if (s.distance > s.fullDistance)
                s.distance = s.fullDistance;
            s.ratio = s.distance / s.fullDistance;
            subtractPosition(&s.direction, &s.localEye, &s.localTarget);
            normalizeXYZ(&s.direction);
            offsetAlong(&s.localEye, &s.localTarget, &s.direction, s.distance);
            s.localEye.w = 1.0f;
            copyVector(&s.worldTarget, &s.presets->poses[23].target);
            copyVector(&s.worldEye, &s.presets->poses[23].eye);
            pitchCameraEye(&s.worldEye, &s.worldTarget, s.pitch);
            subtractPosition(&s.direction, &s.worldEye, &s.worldTarget);
            normalizeXYZ(&s.direction);
            offsetAlong(&s.worldEye, &s.worldTarget, &s.direction, s.distance);
            s.worldEye.w = 1.0f;

            subtractPosition(&s.adjustedTarget, &s.localTarget, &s.worldTarget);
            s.distance = length(&s.adjustedTarget);
            normalizeXYZ(&s.adjustedTarget);
            offsetAlong(&s.adjustedTarget, &s.worldTarget, &s.adjustedTarget, s.distance * s.ratio);
            s.adjustedTarget.w = 1.0f;
            subtractPosition(&s.adjustedEye, &s.localEye, &s.worldEye);
            s.distance = length(&s.adjustedEye);
            normalizeXYZ(&s.adjustedEye);
            offsetAlong(&s.adjustedEye, &s.worldEye, &s.adjustedEye, s.distance * s.ratio);
            s.adjustedEye.w = 1.0f;
            transformCameraPose(control, s.angles.y, &s.worldEye, &s.worldTarget,
                                &s.adjustedEye, &s.adjustedTarget);
            s.distance = distanceXYZ(&s.pivot, &s.worldEye);
            if (s.distance > 10.0f)
                s.distance -= 10.0f;
            subtractPosition(&s.direction, &s.worldTarget, &s.worldEye);
            normalizeXYZ(&s.direction);
            offsetAlong(&s.worldTarget, &s.worldEye, &s.direction, s.distance);
            s.worldTarget.w = 1.0f;
        }
    }

    subtractPosition(&s.delta, &s.worldEye, &control->eye);
    recordCameraMotion(control, control->eyeHistory, &s.delta, s.presets->modes[control->mode].motionRate);
    addDisplacement(&s.nextEye, &control->eye, &s.delta);
    subtractPosition(&s.targetDelta, &s.worldTarget, &control->target);
    recordCameraMotion(control, control->targetHistory, &s.targetDelta, s.presets->modes[control->mode].motionRate);
    addDisplacement(&s.nextTarget, &control->target, &s.targetDelta);
    if (control->mode == 18 || control->mode == 19 || control->mode == 20)
        control->clipDelay = (unsigned char)FRAME_COUNT(60);

    s.obstruction = 0;
    if (!control->clipDelay) {
        s.obstruction = clipCameraLine(control, &s.nextTarget, &s.nextEye, &s.clipped, &s.normal);
        if (s.obstruction == 1) {
            if (control->mode == 2) {
                if (control->blockedFrames < 4) {
                    ++control->blockedFrames;
                    s.obstruction = 0;
                } else {
                    copyVector(&s.view->eye, &s.clipped);
                    copyVector(&s.view->target, &s.nextTarget);
                }
            } else {
                control->blockedFrames = 0;
                copyVector(&s.view->eye, &s.clipped);
                copyVector(&s.view->target, &s.nextTarget);
            }
        } else {
            if (s.obstruction) {
                s.distance = distanceXYZ(&s.nextEye, &s.nextTarget);
                subtractPosition(&s.direction, &s.clipped, &s.nextTarget);
                s.ratio = length(&s.direction);
                normalizeXYZ(&s.direction);
                s.distance -= (s.distance - s.ratio) * 0.04f;
                offsetAlong(&s.nextEye, &s.nextTarget, &s.direction, s.distance);
                s.nextEye.w = 1.0f;
                control->blockedFrames = 0;
            } else {
                control->blockedFrames = 0;
            }
        }
    } else {
        --control->clipDelay;
        control->blockedFrames = 0;
    }
    copyVector(&control->eye, &s.nextEye);
    copyVector(&control->target, &s.nextTarget);
    if (s.obstruction != 1) {
        copyVector(&s.view->eye, &control->eye);
        copyVector(&s.view->target, &control->target);
    }
    return 0;
}
