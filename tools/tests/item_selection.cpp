#include "block_pool.h"
#include "effect_render.h"
#include "game_state.h"
#include "item_window.h"
#include "test_view.h"
#include "view.h"
#include <cassert>

unsigned stageSignals;
static Camera camera;
Camera *primaryCamera = &camera;
static int outside, corners;

ApiMatrix *apiIdentity(ApiMatrix *out)
{
    static_cast<Matrix4 &>(*out) = identity;
    return out;
}
void effectView(int view, Matrix4 *matrix) { assert(!view); *matrix = identity; }
template <> void drawTextureQuad<BlendOne>(int, unsigned) { assert(false); }
int rejectEffect(int view, ApiVector4 point)
{
    assert(!view && point.w == 1);
    return corners++ % 4 < outside;
}

static void checkWindow()
{
    ItemWindow *window = startItemWindow();
    assert(window == itemWindow && window->group == 17 && window->priority == 23000);
    for (outside = 0; outside <= 4; ++outside) {
        corners = 0;
        resetEffectQueue();
        runTasks(0);
        assert(corners == 160);
        assert(effectCount[0] == (outside == 4 ? 0 : 40));
        for (unsigned i = 0; i < effectCount[0]; ++i) {
            EffectWord *p = effectWords + effectOffsets[i];
            assert(p[0].bits == 46 && p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
            assert(p[3].bits == 8 && p[4].bits == WorldTextureFormat && p[5].bits == 24);
            float depth = 0;
            for (int j = 0; j < 4; ++j) {
                auto &point = windowBeams[i / 4][(i * 2 + j) % 8];
                auto *v = p + 22 + j * 6;
                assert(v[0].scalar == point.x && v[1].scalar == -point.y && v[2].scalar == point.z);
                depth += point.z;
                assert(v[4].scalar == (j < 2 ? .245f : .495f));
                assert(v[5].scalar == (j % 2 ? .495f : .245f));
                if (j & 1)
                    assert(v[3].bits == 0x808080);
            }
            assert(p[2].scalar == depth / 4);
        }
    }
    outside = 0;
    window->u = 63.995f;
    window->v = .1f;
    missionFlags = 1;
    resetEffectQueue();
    runTasks(0);
    assert(!effectCount[0] && window->u < .01f && window->v == 64);
    missionFlags = 0;
    for (int distance = 0; distance <= 320; distance += 20) {
        camera.eye = {82.0f + distance, 176, 59, 1};
        resetEffectQueue();
        runTasks(1);
        assert(effectCount[0] == 40 && window->v == 64);
        // At distance 260 the single-precision ramp truncates to seven.
        // The base color already sets the bottom three alpha bits.
        unsigned alpha = distance <= 260 ? 7 : 15;
        assert(effectWords[25].bits == (0x00606060 | (alpha << 24)));
    }
    stopItemWindow(window);
    runTasks(0);
    runTasks(0);
    assert(!itemWindow && taskCount == 2);
    stageSignals = 1;
    startItemWindow();
    runTasks(0);
    runTasks(0);
    assert(!itemWindow && taskCount == 2);
    stageSignals = 0;
}

int main()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initView();
    checkWindow();
}
