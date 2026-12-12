// Run the recovered HCM parser and player against the original stage data.
// Supply deterministic draws, simple world-space rotations and scripted hits.
#include "camera_control.h"
#include "camera_data.h"
#include "screen.h"
#include "stage.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

unsigned gameFlags;
Matrix4 identity;
CameraController *cameraControllers[2];
static int draw, weightSum, draws, hits;
static bool blocked;

int randomBelow(int limit)
{
    assert(limit == weightSum && draw >= 0 && draw < limit);
    ++draws;
    return draw;
}

int clipCameraShot(CameraController *, const Vec4 *, const Vec4 *eye, Vec4 *out, Vec4 *, int enabled)
{
    *out = *eye;
    if (enabled && blocked) {
        ++hits;
        out->y = -12345;
        return 1;
    }
    return 0;
}

void normalizeXYZ(Vec4 *v)
{
    float norm = length(v);
    if (norm > 0)
        scaleXYZInPlace(v, 1.0f / norm);
}

void rotateX(Matrix4 *out, const Matrix4 *in, float angle)
{
    *out = *in;
    for (Vec4 &row : out->rows) {
        float y = row.y;
        row.y = y * std::cos(angle) - row.z * std::sin(angle);
        row.z = y * std::sin(angle) + row.z * std::cos(angle);
    }
}

void rotateY(Matrix4 *out, const Matrix4 *in, float angle)
{
    *out = *in;
    for (Vec4 &row : out->rows) {
        float x = row.x;
        row.x = x * std::cos(angle) + row.z * std::sin(angle);
        row.z = row.z * std::cos(angle) - x * std::sin(angle);
    }
}

void translateMatrix(Matrix4 *out, const Matrix4 *in, const Vec4 *shift)
{
    *out = *in;
    addDisplacement(&out->rows[3], shift, &out->rows[3]);
}

void applyMatrix(Vec4 *out, const Matrix4 *matrix, const Vec4 *v)
{
    Vec4 p = *v;
    Vec4 result = matrix->rows[3];
    offsetAlong(&result, &result, &matrix->rows[0], p.x);
    offsetAlong(&result, &result, &matrix->rows[1], p.y);
    offsetAlong(&result, &result, &matrix->rows[2], p.z);
    result.w = 1;
    *out = result;
}

static void checkView(const Camera &view, const CameraShot &shot)
{
    assert(std::isfinite(length(&view.eye)) && std::isfinite(length(&view.target)));
    assert(view.up.y == 1 && view.up.w == 0);
    assert(view.forward.z == view.eye.z - view.target.z);
    float expected = 224.0f / std::tan(shot.fieldOfView * 3.14159265f / 360.0f);
    assert(std::abs(view.focalLength - expected) < 0.01f);
}

static int checkBank(ShotBank &bank, bool shared)
{
    Camera view = {};
    CameraController control = {};
    control.camera = &view;
    const Vec4 a = {0, 0, 0, 1}, b = {500, 0, 0, 1}, alternate = {250, 0, 50, 1};
    const float left = -1, right = 1;
    setShotAnchors(&control, &a, &b, &left, &right, &alternate);
    int choices = 0;
    for (int id = 0; id < bank.header->sequenceCount; ++id) {
        const ShotSequence &entry = bank.sequences[id];
        ShotPlayback &state = control.shot;
        state.sequence = (unsigned char)(id + (shared ? 23 : 0));
        if (!entry.phaseCount) {
            state.frame = 0;
            updateCameraShot(&control);
            assert(!state.frame);
        }
        for (int phase = 0; phase < entry.phaseCount; ++phase) {
            const ShotPhase &p = bank.phases[entry.firstPhase + phase];
            const int end = p.firstShot + p.shotCount;
            weightSum = 0;
            for (int i = p.firstShot; i < end; ++i)
                weightSum += bank.shots[i].weight;
            draw = 0;
            for (int i = p.firstShot; i < end; ++i) {
                const CameraShot &shot = bank.shots[i];
                if (!shot.weight)
                    continue;
                state.phase = (unsigned char)phase;
                state.frame = state.elapsed = 0;
                state.collision = 0;
                draws = 0;
                updateCameraShot(&control);
                assert(draws == 1 && state.shot == i);
                assert(!state.collision && state.frame == 1 && state.elapsed == 1);
                assert(control.anchor.x == (shot.anchor == 4 ? 250 : (shot.anchor & 1) ? 500 : 0));
                checkView(view, shot);
                // Advance the motion to its clamped endpoint independently of
                // the sequence timer. No new selection should occur.
                state.frame = 30000;
                state.elapsed = 0;
                updateCameraShot(&control);
                assert(draws == 1 && state.shot == i);
                checkView(view, shot);
                draw += shot.weight;
                ++choices;
            }
            assert(draw == weightSum);
            // Isolate the transition clock by selecting the fixed unclipped
            // camera. Two shared sequences continue beyond the declared count.
            state.collision = 2;
            state.frame = 1;
            if (p.endFrame) {
                int endFrame = gameFlags & Timing50Hz ? p.endFrame * 5 / 6 : p.endFrame;
                state.elapsed = (short)(endFrame - 1);
                updateCameraShot(&control);
                assert(state.phase == phase && state.frame == 2);
                updateCameraShot(&control);
                assert(state.phase == phase + 1 && state.frame == 1);
            } else {
                state.elapsed = 32000;
                updateCameraShot(&control);
                assert(state.phase == phase && state.frame == 1 && state.elapsed == 32000);
            }
        }
    }
    return choices;
}

static void checkFallback(ShotBank &bank)
{
    // The opening phase of CAMALL has three candidates with ordinary clipping.
    const ShotPhase &phase = bank.phases[bank.sequences[0].firstPhase];
    assert(phase.shotCount == 3);
    draw = 0;
    weightSum = 0;
    for (int i = 0; i < phase.shotCount; ++i)
        weightSum += bank.shots[phase.firstShot + i].weight;
    CameraController control = {};
    Camera view = {};
    control.camera = &view;
    cameraControllers[0] = &control;
    Vec4 a = {0, 0, 0, 1};
    float heading = 0;
    blocked = true;
    startCameraShot(0, 23, 0, &a, &a, &heading, &heading, &a);
    assert(control.shot.shot == 255 && control.shot.collision == 1);
    assert(hits == 5 && view.eye.y == -12345);
    disableShotCollision(0);
    updateCameraShot(&control);
    assert(hits == 5 && view.eye.y != -12345);
    stageActors.jointSceneActive = 1;
    startCameraShot(0, 23, 0, &a, &a, &heading, &heading, &a);
    assert(!control.shot.collision && hits == 5);
    stageActors.jointSceneActive = 0;
    blocked = false;
}

int main(int argc, char **argv)
{
    assert(argc == 2);
    const bool shared = std::strcmp(argv[1], "CAMALL") == 0;
    for (int i = 0; i < 4; ++i)
        identity.elements[i][i] = 1;
    std::vector<unsigned char> file(65536);
    size_t bytes = std::fread(file.data(), 1, file.size(), stdin);
    assert(bytes > 12 && bytes < file.size());
    ShotBank &bank = shotBanks[shared ? 2 : 0];
    bank.buffer = file.data();
    parseShotBanks();
    assert((unsigned char *)(bank.orbits + bank.header->orbitCount) == file.data() + bytes);
    int choices = checkBank(bank, shared);
    gameFlags = Timing50Hz;
    assert(checkBank(bank, shared) == choices);
    if (shared)
        checkFallback(bank);
    std::printf("%d\n", choices);
}
