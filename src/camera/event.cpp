#include "input.h"
#include "camera_control.h"
#include "camera_data.h"
#include "screen.h"

#define PI 3.14159265f
#define FRAME_COUNT(frames) ((gameFlags & Timing50Hz) ? truncateFloat((frames) * (5.0f / 6.0f)) : (frames))

void startCameraEvent(int player, int id, unsigned char *finished, Vec4 *eye, unsigned char skippable)
{
    CameraController *playCam = cameraControllers[player];
    EventPlayback *event = &playCam->event;
    event->previousMode = playCam->mode;
    playCam->mode = EventCamera;
    event->finished = finished;
    event->eye = eye;
    event->elapsed = 0;
    event->frame = 0;
    event->keyIndex = 0;
    event->skippable = skippable;
    for (int j = 0; j < eventCameraBank.header->sequenceCount; ++j) {
        if (eventCameraBank.sequences[j].id == id) {
            event->sequence = (unsigned char)j;
            break;
        }
    }
    event->key = eventCameraBank.sequences[event->sequence].firstKey;
}

void updateCameraEvent(CameraController *control)
{
    Vec4 eyeStep, aimStep;
    EventPlayback *sequence = &control->event;
    Camera *view = control->camera;
    EventCameraKey *key;
    short frameCount, progress;

    if (sequence->skippable && (releasedButtons[control->player] & 0x10))
        *sequence->finished = 1;
    if (!*sequence->finished) {
        ++sequence->elapsed;
        if (sequence->frame >= FRAME_COUNT(eventCameraBank.keys[sequence->key].duration)) {
            if (sequence->keyIndex == eventCameraBank.sequences[sequence->sequence].keyCount - 1) {
                *sequence->finished = 1;
            } else {
                ++sequence->key;
                ++sequence->keyIndex;
                sequence->frame = 0;
            }
        }
    } else {
        return;
    }

    key = &eventCameraBank.keys[sequence->key];
    if (!sequence->frame) {
        copyVector(&view->eye, &key->eye);
        copyVector(&view->target, &key->target);
        clearCameraHistory(control, control->eyeHistory);
        clearCameraHistory(control, control->targetHistory);
    }
    if (!*sequence->finished)
        ++sequence->frame;

    if (sequence->frame < FRAME_COUNT(key->duration)) {
        switch (key->motion) {
        case LinearMotion:
            subtractVector(&eyeStep, &key->endEye, &key->eye);
            subtractVector(&aimStep, &key->endTarget, &key->target);
            frameCount = key->duration - (key->duration - key->moveFrames);
            frameCount = (short)FRAME_COUNT(frameCount);
            eyeStep.x /= frameCount;
            eyeStep.y /= frameCount;
            eyeStep.z /= frameCount;
            aimStep.x /= frameCount;
            aimStep.y /= frameCount;
            aimStep.z /= frameCount;
            if (sequence->frame <= frameCount) {
                addDisplacement(&view->eye, &view->eye, &eyeStep);
                addDisplacement(&view->target, &view->target, &aimStep);
            }
            break;
        case FilteredMotion:
            subtractVector(&eyeStep, &key->endEye, &key->eye);
            subtractVector(&aimStep, &key->endTarget, &key->target);
            frameCount = key->duration - (key->duration - key->moveFrames);
            frameCount = (short)FRAME_COUNT(frameCount);
            eyeStep.x /= frameCount;
            eyeStep.y /= frameCount;
            eyeStep.z /= frameCount;
            aimStep.x /= frameCount;
            aimStep.y /= frameCount;
            aimStep.z /= frameCount;
            if (sequence->frame > frameCount)
                progress = frameCount;
            else
                progress = sequence->frame;
            offsetAlong(&eyeStep, &key->eye, &eyeStep, (float)progress);
            offsetAlong(&aimStep, &key->target, &aimStep, (float)progress);
            eyeStep.w = 1.0f;
            aimStep.w = 1.0f;
            subtractVector(&eyeStep, &eyeStep, &view->eye);
            subtractVector(&aimStep, &aimStep, &view->target);
            filterEventMotion(control, control->eyeHistory, &eyeStep, key->rate);
            filterEventMotion(control, control->targetHistory, &aimStep, key->rate);
            addDisplacement(&view->eye, &view->eye, &eyeStep);
            addDisplacement(&view->target, &view->target, &aimStep);
            break;
        case ScaledMotion:
            subtractVector(&eyeStep, &key->endEye, &key->eye);
            subtractVector(&aimStep, &key->endTarget, &key->target);
            frameCount = key->duration - (key->duration - key->moveFrames);
            frameCount = (short)FRAME_COUNT(frameCount);
            eyeStep.x /= frameCount;
            eyeStep.y /= frameCount;
            eyeStep.z /= frameCount;
            aimStep.x /= frameCount;
            aimStep.y /= frameCount;
            aimStep.z /= frameCount;
            if (sequence->frame > frameCount)
                progress = frameCount;
            else
                progress = sequence->frame;
            offsetAlong(&eyeStep, &key->eye, &eyeStep, (float)progress);
            offsetAlong(&aimStep, &key->target, &aimStep, (float)progress);
            eyeStep.w = 1.0f;
            aimStep.w = 1.0f;
            subtractVector(&eyeStep, &eyeStep, &view->eye);
            subtractVector(&aimStep, &aimStep, &view->target);
            scaleXYZ(&eyeStep, &eyeStep, key->rate);
            scaleXYZ(&aimStep, &aimStep, key->rate);
            eyeStep.w = 1.0f;
            aimStep.w = 1.0f;
            addDisplacement(&view->eye, &view->eye, &eyeStep);
            addDisplacement(&view->target, &view->target, &aimStep);
            break;
        }
    }

    control->camera->focalLength = 224.0f / approximateTangent(wrapAngle(key->fieldOfView / 2.0f / 180.0f * PI));
    copyVector(sequence->eye, &view->eye);
    subtractVector(&view->forward, &view->eye, &view->target);
    view->up.x = 0.0f;
    view->up.y = 1.0f;
    view->up.z = 0.0f;
    view->up.w = 0.0f;
}

void endCameraEvent(int player)
{
    CameraController *playCam = cameraControllers[player];
    EventPlayback *event = &playCam->event;
    playCam->camera->focalLength = cameraFocalLengths[0];
    if (event->previousMode != ShotCamera) {
        playCam->mode = event->previousMode;
    } else {
        playCam->mode = FollowCamera;
        changeCameraMode(playCam->player, FollowCamera, 0, &playCam->subject, playCam->heading, 0, 1);
    }
    clearCameraHistory(playCam, playCam->eyeHistory);
    clearCameraHistory(playCam, playCam->targetHistory);
}
