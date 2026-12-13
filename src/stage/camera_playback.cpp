#include "linkage.h"
#include "recorded_frame.h"
#include "view.h"

DATA_SECTION RecordedView recordedViews[PlaybackFrames] = {};

void recordCameraStart()
{
    RecordedView *view = &recordedViews[recordingFrame];
    view->startEye[0] = secondaryCamera->eye.x;
    view->startEye[1] = secondaryCamera->eye.y;
    view->startEye[2] = secondaryCamera->eye.z;
    view->startTarget[0] = secondaryCamera->target.x;
    view->startTarget[1] = secondaryCamera->target.y;
    view->startTarget[2] = secondaryCamera->target.z;
}

void playCameraStart()
{
    RecordedView *view = &recordedViews[viewPlaybackFrame];
    secondaryCamera->eye.x = view->startEye[0];
    secondaryCamera->eye.y = view->startEye[1];
    secondaryCamera->eye.z = view->startEye[2];
    secondaryCamera->target.x = view->startTarget[0];
    secondaryCamera->target.y = view->startTarget[1];
    secondaryCamera->target.z = view->startTarget[2];
    viewports[2].centerX = 2208.0f;
    viewports[2].centerY = 2048.0f;
}

void recordCameraEnd()
{
    RecordedView *view = &recordedViews[recordingFrame];
    view->focalLength = secondaryCamera->focalLength;
    view->endEye[0] = secondaryCamera->eye.x;
    view->endEye[1] = secondaryCamera->eye.y;
    view->endEye[2] = secondaryCamera->eye.z;
    view->endTarget[0] = secondaryCamera->target.x;
    view->endTarget[1] = secondaryCamera->target.y;
    view->endTarget[2] = secondaryCamera->target.z;
}

void playCameraEnd()
{
    RecordedView *view = &recordedViews[viewPlaybackFrame];
    secondaryCamera->focalLength = view->focalLength;
    secondaryCamera->eye.x = view->endEye[0];
    secondaryCamera->eye.y = view->endEye[1];
    secondaryCamera->eye.z = view->endEye[2];
    secondaryCamera->target.x = view->endTarget[0];
    secondaryCamera->target.y = view->endTarget[1];
    secondaryCamera->target.z = view->endTarget[2];
    viewports[2].centerX = 2208.0f;
    viewports[2].centerY = 2048.0f;
}
