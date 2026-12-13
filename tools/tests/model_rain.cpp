#include "effect_render.h"
#include "model_draw.h"
#include "model_motion.h"
#include "model_rain.h"
#include "screen.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_resources.h"
#include "view.h"
#include <cassert>

unsigned renderFrame = 77;

static void tick(int redraw, unsigned packets)
{
    resetEffectQueue();
    runTasks(redraw);
    assert(effectCount[0] == packets && !effectCount[1]);
    for (unsigned i = 0; i < packets; ++i) {
        auto p = EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
        assert(p[0].bits == 59 && p[58].bits == 6);
        assert(p[1].bits == EFFECT_ADDRESS((drawTextureMesh<TriangleFan, BlendOne>)));
        assert(p[25].bits == 0x2a808080 && p[31].bits == 0x202020);
    }
}

void checkModelRain()
{
    initTasks();
    ModelLighting model = {};
    JointPose joints[34] = {};
    model.joints = joints;
    model.submittedFrame = renderFrame;
    joints[16].world.rows[3] = {20, 40, 60, 1};
    joints[17].world.rows[3] = {30, 60, 80, 1};
    firstViewMatrix = identity;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.01f;
    currentStage = 2;
    stageLayout = stageViewMode = stageSignals = 0;
    gameFlags = SplitScreen;
    assert(!createRain(8, &model) && taskCount == 2);
    gameFlags = 0;
    auto rain = static_cast<ModelRain *>(createRain(8, &model));
    assert(rain->count == 5 && rain->source == &model && rain->priority == 23000 && rain->group == 17);
    tick(0, 5);
    auto p = EFFECT_WORDS(0);
    assert(p[18].scalar == 25 && p[19].scalar == -40 && p[20].scalar == 70);
    assert(p[32].scalar == 512.0f/4096 && p[33].scalar == 1544.0f/4096);
    assert(p[28].scalar == -27.5f * 0.33f);
    joints[16].world.rows[3].x = 50;
    tick(1, 5);
    assert(p[18].scalar == 25 && !p[32].scalar && p[33].scalar == 1032.0f/4096);
    currentStage = 4;
    tick(0, 5);
    assert(p[18].scalar == 40 && !p[32].scalar && p[33].scalar == 0.75f);
    rain->drops[2].position.z = -1;
    tick(1, 2);
    assert(rain->drops[3].position.z == 70);

    model.viewDetail[0] = 2;
    tick(0, 0);
    model.viewDetail[0] = 1;
    stageViewMode = 1;
    tick(0, 0);
    stageViewMode = 0;
    model.renderFlags = 0x200;
    tick(0, 0);
    model.renderFlags = 0;
    ++renderFrame;
    tick(0, 0);
    model.submittedFrame = renderFrame;
    currentStage = 0;
    model.position = {9000, 0, -3000, 1};
    tick(0, 0);
    model.position = {4000, 0, -7000, 1};
    tick(0, 1);
    model.renderFlags = 0x400;
    tick(0, 0);
    tick(0, 0);
    assert(taskCount == 2);
    rain = static_cast<ModelRain *>(createRain(1, &model));
    assert(rain->count == 2);
    model.renderFlags = 0;
    stageSignals = EndStage;
    tick(0, 0);
    tick(0, 0);
    assert(taskCount == 2);
}
