#include "camera_control.h"
#include "camera_data.h"
#include "linkage.h"
#include "camera_timing.h"
#include "stage.h"

DATA_SECTION signed char jointSceneActive = 0;

DATA_SECTION CameraShot fallbackShot = {
    100, 0, 2, 2, {0, -320, -50, 0}, {0, -160, 0, 0}, 60.0f, 0, 0
};

DATA_SECTION CameraShot unclippedShot = {
    100, 0, 2, 1, {0, -160, -200, 0}, {0, -160, 0, 0}, 40.0f, 0, 0
};

enum ShotMode { AuthoredShot, FallbackShot, UnclippedShot };
enum ShotMotion { StaticShot, PathShot, OrbitShot };
enum ShotFlags { IgnoreBlockers = 1, ClipOnContact = 2 };

#define PHASE s.phases[s.state->phase]
#define SELECTED s.bank->shots[s.state->shot]
#define NEXT_SHOT()                                                               \
    ++s.state->shot;                                                               \
    if (s.state->shot >= PHASE.firstShot + PHASE.shotCount)                        \
        s.state->shot = (unsigned char)PHASE.firstShot
#define LOAD_OFFSET(out, from)                                                    \
    out.x = (float)from.x;                                                         \
    out.y = (float)from.y;                                                         \
    out.z = (float)from.z;                                                         \
    out.w = 1.0f
#define PLACE_SHOT(from, to)                                                      \
    positionCameraShot(control, &control->anchor, control->currentHeading,          \
                       &s.eye, &s.target, &from, &to, &s.angles)
#define BLOCKED() clipCameraShot(control, &s.target, &s.eye, &s.hit, &s.normal, s.collision)
#define PATH_DELTA()                                                              \
    offsetAlong(&s.eye, &s.startEye, &s.eye, (float)s.frame);                       \
    offsetAlong(&s.target, &s.startTarget, &s.target, (float)s.frame);              \
    subtractVector(&s.eye, &s.eye, &control->localEye);                            \
    subtractVector(&s.target, &s.target, &control->localTarget)
#define APPLY_DELTA()                                                             \
    addDisplacement(&control->localEye, &control->localEye, &s.eye);               \
    addDisplacement(&control->localTarget, &control->localTarget, &s.target)

int updateCameraShot(CameraController *control)
{
    struct {
        Vec4 normal;
        CameraShot *shot;
        int sequence;
        Camera *view;
        short weight, unused;
        short frame;
        int duration;
        Vec4 eye;
        short draw;
        int collision;
        Vec4 startEye, hit, startTarget;
        int i;
        ShotPhase *phases;
        CameraPath *path;
        ShotPlayback *state;
        float distance;
        ShotSequence *entry;
        Vec4 endEye;
        ShotBank *bank;
        CameraOrbit *orbit;
        Vec4 endTarget, target, angles;
    } s;
    int testClip;
    s.state = &control->shot;
    s.view = control->camera;
    s.collision = 1;
    if (jointSceneActive)
        s.collision = 0;
    if (s.state->sequence < 23) {
        s.bank = &shotBanks[control->player];
        s.sequence = s.state->sequence;
    } else {
        s.bank = &shotBanks[2];
        s.sequence = s.state->sequence - 23;
    }
    s.angles.x = s.angles.y = s.angles.z = 0.0f;
    s.angles.w = 1.0f;
    s.entry = &s.bank->sequences[s.sequence];
    if (!s.entry->phaseCount)
        return 0;
    s.phases = &s.bank->phases[s.entry->firstPhase];
    if (s.state->elapsed >= CAMERA_FRAMES(PHASE.endFrame) && PHASE.endFrame) {
        ++s.state->phase;
        s.state->frame = 0;
    }
    if (!s.state->frame && s.state->collision < UnclippedShot) {
        s.state->collision = AuthoredShot;
        clearCameraHistory(control, control->eyeHistory);
        clearCameraHistory(control, control->targetHistory);
        s.shot = &s.bank->shots[PHASE.firstShot];

        // Pick a weighted starting point. On a blocked view walk forward
        // around this phase's list, testing each candidate at most once.
        s.weight = 0;
        for (s.i = 0; s.i < PHASE.shotCount; ++s.i)
            s.weight += s.shot[s.i].weight;
        s.draw = (short)randomBelow(s.weight);
        s.weight = 0;
        for (s.i = 0; s.i < PHASE.shotCount; ++s.i) {
            if (s.shot[s.i].weight) {
                s.weight += s.shot[s.i].weight;
                if (s.draw < s.weight)
                    break;
            }
        }
        s.state->shot = (unsigned char)(PHASE.firstShot + s.i);
        for (s.i = 0; s.i < PHASE.shotCount; ++s.i) {
            selectShotAnchor(control, SELECTED.anchor);
            LOAD_OFFSET(s.startEye, SELECTED.eye);
            LOAD_OFFSET(s.startTarget, SELECTED.target);
            copyVector(&control->localEye, &s.startEye);
            copyVector(&control->localTarget, &s.startTarget);
            PLACE_SHOT(control->localEye, control->localTarget);
            s.shot = &SELECTED;
            if (s.shot->weight) {
                switch (SELECTED.flags & 3) {
                case IgnoreBlockers:
                    testClip = 0;
                    break;
                case ClipOnContact:
                    testClip = 0;
                    break;
                default:
                    testClip = 1;
                }
                if (testClip && BLOCKED()) {
                    NEXT_SHOT();
                } else {
                    if (testClip && s.shot->motion == PathShot) {
                        s.path = &s.bank->paths[s.shot->motionIndex];
                        LOAD_OFFSET(s.startEye, s.path->eye);
                        LOAD_OFFSET(s.startTarget, s.path->target);
                        PLACE_SHOT(s.startEye, s.startTarget);
                        if (BLOCKED()) {
                            NEXT_SHOT();
                        } else {
                            break;
                        }
                    } else {
                        break;
                    }
                }
            } else {
                NEXT_SHOT();
            }
        }
        if (s.i == PHASE.shotCount) {
            s.state->shot = 255;
            s.state->collision = FallbackShot;
        }
    }
    if (s.state->collision < UnclippedShot) {
        if (!s.state->collision) {
            s.shot = &SELECTED;
        } else {
            s.shot = &fallbackShot;
            if (s.state->shot == 255)
                s.shot->anchor = 2;
            else if (SELECTED.anchor == 4)
                s.shot->anchor = 2;
            else
                s.shot->anchor = SELECTED.anchor;
        }
    } else {
        s.shot = &unclippedShot;
    }

    if (s.state->elapsed < 32000) {
        ++s.state->elapsed;
        ++s.state->frame;
    }
    selectShotAnchor(control, s.shot->anchor);
    LOAD_OFFSET(s.startEye, s.shot->eye);
    LOAD_OFFSET(s.startTarget, s.shot->target);
    switch (s.shot->motion) {
    case OrbitShot:
        s.orbit = &s.bank->orbits[s.shot->motionIndex];
        s.duration = CAMERA_FRAMES(s.orbit->duration);
        if (s.state->frame > s.duration)
            s.frame = (short)s.duration;
        else
            s.frame = s.state->frame;
        subtractVector(&s.eye, &s.startEye, &s.startTarget);
        s.distance = length(&s.eye);
        normalizeXYZ(&s.eye);
        s.distance += s.orbit->distance / s.duration * s.frame;
        if (s.distance < 1.0f)
            s.distance = 1.0f;
        offsetAlong(&control->localEye, &s.startTarget, &s.eye, s.distance);
        copyVector(&control->localTarget, &s.startTarget);
        switch (s.orbit->mode) {
        case 0:
            s.angles.x = wrapAngle(s.frame * (s.orbit->pitch / s.duration * 0.017453292f));
            s.angles.y = wrapAngle(s.frame * (s.orbit->yaw / s.duration * 0.017453292f));
            break;
        }
        break;
    case PathShot:
        s.path = &s.bank->paths[s.shot->motionIndex];
        s.duration = CAMERA_FRAMES(s.path->duration);
        LOAD_OFFSET(s.endEye, s.path->eye);
        LOAD_OFFSET(s.endTarget, s.path->target);
        subtractVector(&s.eye, &s.endEye, &s.startEye);
        subtractVector(&s.target, &s.endTarget, &s.startTarget);
        s.eye.x /= s.duration;
        s.eye.y /= s.duration;
        s.eye.z /= s.duration;
        s.target.x /= s.duration;
        s.target.y /= s.duration;
        s.target.z /= s.duration;
        if (s.state->frame > s.duration)
            s.frame = (short)s.duration;
        else
            s.frame = s.state->frame;
        switch (s.path->motion) {
        case 0:
            offsetAlong(&control->localEye, &s.startEye, &s.eye, (float)s.frame);
            offsetAlong(&control->localTarget, &s.startTarget, &s.target, (float)s.frame);
            break;
        case 1:
            PATH_DELTA();
            scaleXYZ(&s.eye, &s.eye, s.path->rate);
            scaleXYZ(&s.target, &s.target, s.path->rate);
            s.eye.w = 1.0f;
            s.target.w = 1.0f;
            APPLY_DELTA();
            break;
        case 2:
            PATH_DELTA();
            filterShotMotion(control, control->eyeHistory, &s.eye, s.path->rate);
            filterShotMotion(control, control->targetHistory, &s.target, s.path->rate);
            APPLY_DELTA();
            break;
        case 3:
            if (s.frame != s.duration) {
                subtractVector(&s.eye, &s.endEye, &control->localEye);
                subtractVector(&s.target, &s.endTarget, &control->localTarget);
                offsetAlong(&control->localEye, &control->localEye, &s.eye, s.path->rate);
                offsetAlong(&control->localTarget, &control->localTarget, &s.target, s.path->rate);
                control->localEye.w = 1.0f;
                control->localTarget.w = 1.0f;
            }
            break;
        }
        break;
    }

    if (s.state->collision == UnclippedShot) {
        copyVector(&control->localEye, &s.startEye);
        copyVector(&control->localTarget, &s.startTarget);
    } else if (s.state->collision) {
        copyVector(&control->localEye, &s.startEye);
        copyVector(&control->localTarget, &s.startTarget);
    }
    PLACE_SHOT(control->localEye, control->localTarget);
    if (s.state->collision < UnclippedShot && BLOCKED()) {
        if (s.state->collision) {
            if (BLOCKED())
                copyVector(&s.eye, &s.hit);
        } else {
            switch (s.shot->flags & 3) {
            case IgnoreBlockers:
                break;
            case ClipOnContact:
                copyVector(&s.eye, &s.hit);
                break;
            default:
                s.state->collision = FallbackShot;
            }
        }
    }
    control->camera->focalLength = 224.0f /
        approximateTangent(wrapAngle(s.shot->fieldOfView / 2.0f / 180.0f * 3.14159265f));
    copyVector(&s.view->eye, &s.eye);
    copyVector(&s.view->target, &s.target);
    subtractVector(&s.view->forward, &s.view->eye, &s.view->target);
    s.view->up.x = 0.0f;
    s.view->up.y = 1.0f;
    s.view->up.z = 0.0f;
    s.view->up.w = 0.0f;
    return 0;
}
