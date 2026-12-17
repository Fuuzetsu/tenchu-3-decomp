#include "effect_render.h"
#include "screen.h"
#include "spotlight.h"
#include "thunder.h"
#include "view.h"
#include "waterfall.h"
#include "window_lights.h"
#include <cassert>
#include <initializer_list>

void setTestPositionActive(bool value);
extern int effectViewIndex;

static void tick(unsigned count, unsigned other = 0, int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(effectCount[0] == count && effectCount[1] == other);
}

static const EffectWord *face(unsigned index, unsigned view = 0)
{
    assert(index < effectCount[view]);
    auto *p = EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[index];
    assert(p[0].bits == 46 && p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    assert(p[3].bits == 8 && p[26].scalar == 0.245f && p[33].scalar == 0.495f);
    return p;
}

static Task *start(int stage, int spots = 0)
{
    currentStage = stage;
    auto *window = startWindowLights();
    assert(activeWindow == window && window && window->group == 17);
    assert(taskCount == 3 + spots);
    for (auto *job = taskHead->next; job != window; job = job->next) {
        assert(job->update == updateSpotlight);
        auto *light = static_cast<Spotlight *>(job);
        if (stage == 3) {
            assert(light->origin.x == stage3SpotAxes[spots - 1][0].x);
            assert(light->nearRadius == stage3SpotRadii[spots - 1][0]);
            assert(light->color == 0x20303030);
        } else if (stage == 6) {
            assert(light->nearRadius == 12 && light->farRadius == 36);
        } else {
            assert(stage == 26 && light->nearRadius == light->farRadius);
            if (spots == 1)
                assert(light->origin.x == 8623.5f && light->nearRadius == 213.5f);
        }
        --spots;
    }
    assert(!spots);
    return window;
}

static void finish()
{
    stageSignals = EndStage;
    tick(0);
    assert(bool(activeWindow) == (currentStage == 1 || currentStage == 4));
    tick(0);
    assert(taskCount == 2);
    currentStage = 0;
    assert(!startWindowLights() && !activeWindow);
    missionFlags = stageSignals = 0;
}

static void panes()
{
    auto *pane = static_cast<WindowPane *>(start(1));
    primaryCamera->eye = {12183, 2506, -10724, 1};
    tick(9);
    assert(face(0)[25].bits == 0x000c0c0c && face(0)[2].scalar == -10724);
    assert(pane->u == 0.01f && pane->v == 63.9f);
    primaryCamera->eye.x -= 4000;
    tick(0);
    finish();

    pane = static_cast<WindowPane *>(start(4));
    assert(pane->areaMask == 0x1000);
    primaryCamera->eye = {11000, 4473, -6500, 1};
    activeAreaMask = 2;
    tick(0);
    activeAreaMask = 0x1000;
    tick(8);
    assert((face(0)[25].bits >> 24) > 0);
    missionFlags = 1;
    tick(0);
    finish();
}

static void thunder()
{
    auto *window = static_cast<StageWindow *>(start(2));
    primaryCamera->eye = {0, 0, 0, 1};
    setTestPositionActive(false);
    tick(0);
    setTestPositionActive(true);
    tick(164);
    assert(!window->flash);
    assert(face(0)[22].scalar == 4753.5f && face(0)[24].scalar == -1120);
    assert(face(0)[25].bits == 0x14373c41 && face(24)[25].bits == 0x0a373c41);
    assert(face(48)[25].bits == 0x00373c41 && face(72)[25].bits == 0x0a373c41);
    Thunder bolt = {};
    activeThunder = &bolt;
    window->u = 64;
    window->v = 0.1f;
    window->streak = 1.1f;
    tick(164);
    assert(window->flash && window->u < 0.011f && window->v == 64 && window->streak == 64);
    assert(face(0)[25].bits == 0x1e373c41 && face(24)[25].bits == 0x14373c41);
    assert(face(48)[25].bits == 0x1e373c41 && face(72)[25].bits == 0x14373c41);
    bolt.intensity = 2;
    tick(164, 0, 1);
    assert(window->flash && window->streak == 64);
    tick(164);
    assert(!window->flash);
    activeThunder = nullptr;
    finish();
}

static void shafts()
{
    start(3, 5);
    tick(4);
    assert(face(0)[2].scalar == 30000 - 3705 && face(0)[25].bits == 0x14606060);
    finish();
    start(5);
    tick(104);
    assert(face(0)[2].scalar == (-2337 - 2650 - 2342 - 2650) / 4.0f);
    finish();
    start(6, 2);
    setTestPositionActive(false);
    tick(0);
    setTestPositionActive(true);
    tick(64);
    finish();
    start(7);
    tick(112);
    finish();

    start(10);
    primaryCamera->eye = {4448, 705, -2662, 1};
    tick(4);
    assert(face(0)[25].bits == 0x606060 && face(0)[37].bits == 0x14606060);
    gameFlags = SplitScreen;
    tick(4, 4);
    assert(face(0, 1)[25].bits == face(0)[25].bits);
    secondViewMatrix.rows[3].z = 0;
    tick(4);
    assert(effectViewIndex == 1);
    gameFlags = 0;
    finish();

    auto *window = static_cast<StageWindow *>(start(26, 5));
    missionFlags = 1;
    tick(0);
    assert(window->v == 0.05f);
    window->v = 63.95f;
    missionFlags = 0;
    tick(24);
    assert(!window->v && face(0)[25].bits == 0x28606060);
    finish();
}

void checkWindowLights()
{
    assert(taskCount == 2 && !activeWindow && !activeThunder);
    auto *savedCamera = primaryCamera;
    auto stage = currentStage;
    auto flags = gameFlags, mission = missionFlags, mask = activeAreaMask;
    auto view = firstViewMatrix, projection = firstProjection;
    auto other = secondViewMatrix, projection2 = secondProjection;
    int screen = effectViewIndex;
    Camera camera = {};
    bool active = positionIsActive(&camera.eye);
    primaryCamera = &camera;
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 30000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 1.0f / 65536;
    secondViewMatrix = firstViewMatrix;
    secondProjection = firstProjection;
    stageSignals = missionFlags = gameFlags = 0;
    panes();
    thunder();
    shafts();
    setTestPositionActive(active);
    currentStage = stage;
    gameFlags = flags;
    missionFlags = mission;
    activeAreaMask = mask;
    primaryCamera = savedCamera;
    firstViewMatrix = view;
    firstProjection = projection;
    secondViewMatrix = other;
    secondProjection = projection2;
    effectViewIndex = screen;
}
