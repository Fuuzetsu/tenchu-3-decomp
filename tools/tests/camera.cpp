// Use axis-aligned unit view directions to test box placement independently
// of platform math. No platform libraries are linked.
#include "camera_control.h"
#include "screen.h"
#include <cassert>

unsigned gameFlags;
Camera *primaryCamera, *secondaryCamera;

void normalizeXYZ(Vec4 *direction)
{
    assert(direction->x == 0 && direction->y == 0);
    assert(direction->z == 1 || direction->z == -1);
}

int main()
{
    assert(characterCameras[0].poses == characterCameras[2].poses);
    assert(characterCameras[1].poses != characterCameras[0].poses);
    for (CameraPresets &presets : characterCameras) {
        CameraController controller = {};
        controller.presets = &presets;
        for (int i = 0; i < 51; ++i) {
            const CameraModeSettings &mode = presets.modes[i];
            assert(mode.pose < 62 && mode.offset < 8);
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
