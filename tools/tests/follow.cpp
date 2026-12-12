// Exercise the real camera timers with a flat stage, unrotated poses and
// repeatable line hits. Keep platform transforms and networking out of this test.
#include "camera_control.h"
#include "screen.h"
#include "stage.h"
#include <cassert>

unsigned gameFlags, controlLocks;
Matrix4 identity;
static bool client, blocked, special;
static Camera view;
static CameraController control;

int onlineSessionActive() { return client; }
int isSessionHost() { return 0; }
int updateSpecialCamera(CameraController *) { return special; }
float pitchForTerrain(CameraController *, Vec4 *, const Vec4 *, int) { return 0; }
void pitchCameraEye(Vec4 *, const Vec4 *, float) {}
int clipFollowCamera(CameraController *, Vec4 *, Vec4 *, const Vec4 *, const Vec4 *) { return 0; }
float orbitAngles(Vec4 *angles, const Vec4 *, const Vec4 *) { *angles = {}; return 0; }
void normalizeXYZ(Vec4 *v) { scaleXYZInPlace(v, 1 / length(v)); }
void normalizedVector(Vec4 *v, const Vec4 *in) { *v = *in; normalizeXYZ(v); }
void translateMatrix(Matrix4 *, const Matrix4 *, const Vec4 *) {}
void resetCameraController(CameraController *, const Vec4 *, float, int) { assert(false); }
int randomBelow(int limit) { assert(limit == 4); return 0; }

void orientCameraPose(CameraController *, Vec4 *eye, Vec4 *target, Vec4 *from, Vec4 *to)
{
    *eye = *from;
    *target = *to;
}

void transformCameraPose(CameraController *, float, Vec4 *, Vec4 *, Vec4 *, Vec4 *)
{
    assert(false);
}

int clipCameraLine(CameraController *, const Vec4 *, const Vec4 *, Vec4 *hit, Vec4 *)
{
    hit->x = 1234;
    return blocked;
}

static void start(int mode)
{
    view = {};
    control = {};
    control.presets = &characterCameras[0];
    control.camera = &view;
    control.poseIndex = -2;
    control.mode = mode;
    control.sticks.all = 0x04040404;
}

static void checkTurn(bool pal)
{
    gameFlags = pal ? Timing50Hz : 0;
    for (int axis = 0; axis <= 8; ++axis) {
        start(FollowCamera);
        control.sticks.axis[0] = axis;
        for (int i = 0; i < 65; ++i)
            updateFollowCamera(&control);
        const int limits[] = {60, 30, 15, 0, 0, 0, 15, 30, 60};
        int limit = pal ? limits[axis] * 5 / 6 : limits[axis];
        assert(control.turnFrames == limit);
        float initial = control.currentHeading;
        updateFollowCamera(&control);
        float step = (axis < 4 ? -1 : 1) * limit * (pal ? 0.0010471976f : 0.00087266462f);
        assert(absoluteValue(control.currentHeading - initial - step) < 1e-6f);
        control.sticks.axis[0] = 4;
        updateFollowCamera(&control);
        assert(!control.turnFrames);
    }
}

int main()
{
    checkTurn(false);
    checkTurn(true);
    gameFlags = 0;
    start(2);
    client = true;
    updateFollowCamera(&control);
    assert(control.poseIndex == -2);
    client = false;
    blocked = true;
    for (int i = 0; i < 4; ++i) {
        updateFollowCamera(&control);
        assert(view.eye.x != 1234);
    }
    updateFollowCamera(&control);
    assert(view.eye.x == 1234 && control.eye.x != 1234);
    blocked = false;
    updateFollowCamera(&control);
    assert(!control.blockedFrames && view.eye.x == control.eye.x);

    special = true;
    start(SwayCamera);
    control.modePhase = 2;
    Vec4 subject = {1, 0, 0, 1};
    for (int i = 0; i < 21; ++i)
        updateSwayCamera(&control, &subject, 0);
    assert(control.sway.step == -21 && control.sway.increasing);
    subject.x = 0;
    subject.y = 10;
    updateSwayCamera(&control, &subject, 0);
    assert(control.sway.step == -21);
    subject.z = 1;
    for (int i = 0; i < 42; ++i)
        updateSwayCamera(&control, &subject, 0);
    assert(control.sway.step == 21 && !control.sway.increasing);

    start(TremorCamera);
    control.modePhase = 2;
    control.modeParam = 10;
    for (int i = 0; i < 10; ++i)
        updateTremorCamera(&control, &subject, 0);
    assert(control.anchor.x == 0);
    for (int i = 0; i < 9; ++i)
        updateTremorCamera(&control, &subject, 0);
    assert(control.tremor.direction == 1 && control.anchor.x == -0.5f);
    for (int i = 0; i < 400; ++i)
        updateTremorCamera(&control, &subject, 0);
    assert(control.tremor.elapsed == 370 && control.tremor.interval == 3);
    assert(absoluteValue(control.anchor.x) == 20);
}
