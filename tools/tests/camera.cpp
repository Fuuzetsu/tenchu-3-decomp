#include "camera_control.h"
#include "camera_data.h"
#include "math_api.h"
#include "stage.h"
#include "screen.h"
#include <cassert>

unsigned gameFlags;
Camera *primaryCamera, *secondaryCamera;

short currentStage;
unsigned controlLocks;

int updateSpecialCamera(CameraController *) { return 0; }

// Use host arithmetic at the platform boundary.
ApiVector3::ApiVector3() {}
float apiDot3(const ApiVector3 *a, const ApiVector3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

ApiVector3 *apiNormalize3(ApiVector3 *out, const ApiVector3 *in)
{
    float scale = squareRoot(apiDot3(in, in));
    assert(scale > 0);
    out->x = in->x / scale;
    out->y = in->y / scale;
    out->z = in->z / scale;
    return out;
}

ApiVector3 *apiCross3(ApiVector3 *out, const ApiVector3 *a, const ApiVector3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    return out;
}

static void checkRegions()
{
    assert(stageCameras[0].zones == stageCameras[16].zones);
    assert(stageCameras[0].zones == stageCameras[28].zones);
    Camera view = {};
    CameraController controller = {};
    controller.camera = &view;
    controller.regionIndex = -1;
    currentStage = 26;
    Vec4 subject = {8500, 0, -9654, 1};
    // At the boundary shared with the fixed view, the rail wins by table order.
    updateRegionCamera(&controller, &subject, 0, 1);
    assert(controller.regionIndex == 1 && controller.regionChanged);
    assert(view.eye.x == 7750 && view.eye.z == -9359);
    assert(absoluteValue(distanceXYZ(&view.eye, &view.target) - 400) < 0.001f);
    subject.z -= 1;
    updateRegionCamera(&controller, &subject, 0, 0);
    assert(controller.regionIndex == 2 && controller.regionChanged);
    assert(view.eye.x == 8243 && view.eye.z == -9584);
    updateRegionCamera(&controller, &subject, 0, 0);
    assert(!controller.regionChanged);

    currentStage = 0;
    subject = {2510, 0, -10090, 1};
    controller.baseOffset.y = -100;
    updateRegionCamera(&controller, &subject, 0, 1);
    assert(subject.y == -50 && view.target.y == -50 && controller.anchor.y == 0);
    assert(absoluteValue(distanceXYZ(&view.eye, &view.target) - 300) < 0.001f);
}

int main()
{
    checkRegions();
    assert(characterCameras[0].poses == characterCameras[2].poses);
    assert(characterCameras[1].poses != characterCameras[0].poses);
    for (CameraPresets &presets : characterCameras) {
        CameraController controller = {};
        controller.presets = &presets;
        for (int i = 0; i < 51; ++i) {
            const CameraModeSettings &mode = presets.modes[i];
            assert(mode.pose < 62 && mode.offset < 8);
            selectCameraPose(&controller, mode.pose);
            assert(distanceXYZ(&controller.localEye, &presets.poses[mode.pose].eye) == 0);
            assert(distanceXYZ(&controller.localTarget, &presets.poses[mode.pose].target) == 0);
            selectCameraOffset(&controller, i);
            const Vec4 &offset = presets.offsets[mode.offset];
            assert(controller.baseOffset.x == offset.x && controller.baseOffset.y == offset.y);
            assert(controller.baseOffset.z == offset.z && controller.baseOffset.w == offset.w);
        }
    }

    Camera first = {}, second = {};
    first.target.z = 1;
    second.target.z = -1;
    primaryCamera = &first;
    secondaryCamera = &second;
    gameFlags = SplitScreen;
    buildViewBoxes(5000, 5);
    Vec4 point = {0, 0, 999, 1};
    assert(viewBoxIndex(0, &point) == 1 && !viewBoxIndex(1, &point));
    point.z = 1000;
    assert(viewBoxIndex(0, &point) == 2);
    point.z = -4500;
    assert(viewBoxIndex(-1, &point) == 5 && !viewBoxIndex(0, &point));
    point.z = -5000;
    assert(!viewBoxIndex(-1, &point));
    clearViewBoxes();
    point.z = 10;
    assert(!viewBoxIndex(-1, &point));
}
