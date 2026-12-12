#include "view.h"
#include "screen.h"
#include "environment.h"

void updatePrimaryView(Camera *camera)
{
    Matrix4 cullProjection, nearView, viewportMatrix;
    int index = 0;
    if (gameFlags & SplitScreen)
        index = 1;

    camera->target.w = 1.0f;
    viewports[index].maxDepth = projectionDepthMax;
    viewMatrix(&primaryView.view, &camera->eye, &camera->forward, &camera->up);
    makeScreenProjection(&viewports[index].screenProjection, camera->focalLength,
                         viewports[index].scaleX, viewports[index].scaleY,
                         viewports[index].centerX, viewports[index].centerY,
                         viewports[index].minDepth, viewports[index].maxDepth,
                         viewports[index].nearPlane, viewports[index].farPlane);
    if (gameFlags & SplitScreen) {
        makeClipProjection(&cullProjection, &viewportMatrix, camera->focalLength,
                           viewports[index].scaleX, viewports[index].scaleY,
                           viewports[index].centerX, viewports[index].centerY,
                           viewports[index].minDepth, viewports[index].maxDepth,
                           viewports[index].nearPlane, viewports[index].farPlane,
                           3776.0f, 4000.0f);
    } else {
        makeClipProjection(&cullProjection, &viewportMatrix, camera->focalLength,
                           viewports[index].scaleX, viewports[index].scaleY,
                           viewports[index].centerX, viewports[index].centerY,
                           viewports[index].minDepth, viewports[index].maxDepth,
                           viewports[index].nearPlane, viewports[index].farPlane,
                           4000.0f, 4000.0f);
    }

    makeClipProjection(&nearView, &viewportMatrix, camera->focalLength,
                       viewports[index].scaleX, viewports[index].scaleY,
                       viewports[index].centerX, viewports[index].centerY,
                       viewports[index].minDepth, viewports[index].maxDepth,
                       16.0f, viewports[index].farPlane * 2.0f, 648.0f, 452.0f);
    multiplyMatrices(&primaryView.viewProjection, &viewports[index].screenProjection, &primaryView.view);
    multiplyMatrices(&camera->wideViewProjection, &cullProjection, &primaryView.view);
    multiplyMatrices(&camera->clipViewProjection, &nearView, &primaryView.view);
    invertMatrix(&camera->clipViewProjection, &camera->clipToScreen);
    multiplyMatrices(&camera->clipToScreen, &primaryView.viewProjection, &camera->clipToScreen);
    invertMatrix(&primaryView.viewProjection, &camera->inverseViewProjection);

    viewports[index].focalLength = camera->focalLength;
    primaryView.eye = camera->eye;
    primaryView.target = camera->target;
    primaryView.forward = camera->forward;
    primaryView.up = camera->up;
    updateCameraDepth(camera);
}

void updateSecondaryView(Camera *camera)
{
    Matrix4 cullProjection, nearView, viewportMatrix;
    int index = 2;

    camera->target.w = 1.0f;
    viewports[index].maxDepth = projectionDepthMax;
    viewMatrix(&secondaryView.view, &camera->eye, &camera->forward, &camera->up);
    makeScreenProjection(&viewports[index].screenProjection, camera->focalLength,
                         viewports[index].scaleX, viewports[index].scaleY,
                         viewports[index].centerX, viewports[index].centerY,
                         viewports[index].minDepth, viewports[index].maxDepth,
                         viewports[index].nearPlane, viewports[index].farPlane);
    makeClipProjection(&cullProjection, &viewportMatrix, camera->focalLength,
                       viewports[index].scaleX, viewports[index].scaleY,
                       viewports[index].centerX, viewports[index].centerY,
                       viewports[index].minDepth, viewports[index].maxDepth,
                       viewports[index].nearPlane, viewports[index].farPlane,
                       3776.0f, 4000.0f);

    makeClipProjection(&nearView, &viewportMatrix, camera->focalLength,
                       viewports[index].scaleX, viewports[index].scaleY,
                       viewports[index].centerX, viewports[index].centerY,
                       viewports[index].minDepth, viewports[index].maxDepth,
                       16.0f, viewports[index].farPlane * 2.0f, 648.0f, 452.0f);
    multiplyMatrices(&secondaryView.viewProjection, &viewports[index].screenProjection, &secondaryView.view);
    multiplyMatrices(&camera->wideViewProjection, &cullProjection, &secondaryView.view);
    multiplyMatrices(&camera->clipViewProjection, &nearView, &secondaryView.view);
    invertMatrix(&camera->clipViewProjection, &camera->clipToScreen);
    multiplyMatrices(&camera->clipToScreen, &secondaryView.viewProjection, &camera->clipToScreen);
    invertMatrix(&secondaryView.viewProjection, &camera->inverseViewProjection);

    viewports[2].focalLength = camera->focalLength;
    secondaryView.eye = camera->eye;
    secondaryView.target = camera->target;
    secondaryView.forward = camera->forward;
    secondaryView.up = camera->up;
    updateCameraDepth(camera);
}
