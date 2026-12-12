#include "view.h"
#include "screen.h"
#include "projection.h"
#include "environment.h"
#include "linkage.h"

DATA_SECTION Vec4 initialEye = {0.0f, -1500.0f, -3000.0f, 1.0f};
DATA_SECTION Vec4 initialTarget = {0.0f, 0.0f, 0.0f, 1.0f};

void initCameras()
{
    int i;
    viewports[0].centerX = 2048.0f;
    viewports[0].centerY = 2048.0f;
    viewports[1].centerX = 1888.0f;
    viewports[1].centerY = 2048.0f;
    viewports[2].centerX = 2208.0f;
    viewports[2].centerY = 2048.0f;
    for (i = 0; i < 3; ++i) {
        viewports[i].scaleX = 1.0f;
        viewports[i].scaleY = 0.5f;
        viewports[i].focalLength = 800.0f;
        viewports[i].minDepth = 0.0f;
        viewports[i].maxDepth = 230000000.0f;
        viewports[i].nearPlane = 0.5f;
        viewports[i].farPlane = 6553600.0f;
    }

    primaryCamera = &cameras[0];
    secondaryCamera = &cameras[3];
    for (i = 0; i < 4; ++i) {
        cameras[i].focalLength = 800.0f;
        cameras[i].farMargin = -1.0f;
        cameras[i].farDepth = 0;
        cameras[i].nearMargin = -1.0f;
        cameras[i].nearDepth = 0;
        cameras[i].unknown60 = 0;
        copyVector(&cameras[i].eye, &initialEye);
        copyVector(&cameras[i].target, &initialTarget);
        aimCamera(&cameras[i]);
    }
    projectionDepthMax = 230000000.0f;
    stageValue1d8 = 0;
    updatePrimaryView(primaryCamera);
    selectClipBounds(0);
}
