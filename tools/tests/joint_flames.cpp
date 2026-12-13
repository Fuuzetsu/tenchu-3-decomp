#include "effect_render.h"
#include "joint_flames.h"
#include "model_draw.h"
#include "model_motion.h"
#include "recorded_frame.h"
#include "screen.h"
#include <cassert>

static int paper;
Task *createOfudaEnd(Vec4 *p, short mode)
{
    assert(p->x == 9 && p->z == 200 && !mode);
    ++paper;
    return nullptr;
}

static void step(int alternate = 0)
{
    resetEffectQueue();
    clearDynamicLights();
    runTasks(alternate);
}

static void stop()
{
    stageSignals = EndStage;
    step();
    step();
    assert(!burningManager && taskCount == 2);
    stageSignals = 0;
}

void checkJointFlames()
{
    static Actor actors[11];
    JointPose joints[34] = {};
    for (int i = 0; i < 34; ++i)
        joints[i].world.rows[3] = {float(i), 10, 200, 1};
    Actor *previous = playerActors[1];
    playerActors[1] = &actors[0];
    for (int i = 0; i < 11; ++i) {
        actors[i].lighting.joints = joints;
        actors[i].lighting.modelId = 41;
    }
    ModelLighting *model = &actors[0].lighting;
    model->modelId = 0;
    clearRecordedEffects();
    secondViewMatrix = firstViewMatrix;
    secondProjection = firstProjection;
    gameFlags = SplitScreen;
    assert(createBurningManager());
    auto fire = static_cast<JointFlames *>(startBurning(model));
    assert(fire && fire->life == 120 && fire->jointCount == 11 && model->lightScale.x == 32);
    assert(shortEffectCount == 1 && shortEffects[0].type == 2 && shortEffects[0].option == 1);
    step();
    assert(!effectCount[0] && fire->phase == 1 && fire->life == 119);
    assert(dynamicLightCount == 1 && lights[48].position.x == 20 && lights[48].color.x == 0.617f);
    assert(fire->center[10].x == 29 && fire->center[10].y == 5);
    step();
    for (int i = 0; i < 2; ++i) {
        assert(effectCount[i] == 66);
        auto p = EFFECT_WORDS(i);
        assert(p[0].bits == 46 && p[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
        assert(p[22].scalar == -23 && p[25].bits == 0x707070);
        assert(p[27].scalar == 96.5f/256 && p[37].bits == 0x6e808080);
    }

    fire->life = 12;
    fire->alpha[0][0] = 3;
    step();
    assert(!fire->alpha[0][0] && model->lightScale.z == 40 && effectCount[0] == 65);
    assert(startBurning(model) == fire && fire->life == 120);
    for (int i = 1; i < 10; ++i)
        assert(startBurning(&actors[i].lighting));
    assert(!startBurning(&actors[10].lighting));
    assert(taskCount == 13 && shortEffectCount == 12);
    fire->life = 1;
    step();
    assert(!burningManager->active[0] && model->lightScale.x == 128);
    assert(burningManager->fires[1]->center[0].x == 11 && burningManager->fires[1]->center[0].y == 10);
    auto replacement = startBurning(&actors[10].lighting);
    assert(replacement && burningManager->fires[0] == replacement);
    stop();

    clearRecordedEffects();
    model->modelId = 56;
    model->submittedFrame = renderFrame - 1;
    auto warp = static_cast<JointFlames *>(createKWarp(model));
    assert(paper == 1 && warp->jointCount == 1 && warp->life == 20);
    assert(shortEffectCount == 1 && shortEffects[0].type == 89 && shortEffects[0].option == 1);
    step();
    step();
    assert(!effectCount[0] && dynamicLightCount == 1 && lights[48].color.z == 1.5f);
    model->submittedFrame = renderFrame;
    warp->alpha[0][0] = 3;
    warp->life = 12;
    step();
    assert(effectCount[0] == 6 && effectCount[1] == 6);
    auto p = EFFECT_WORDS(1);
    assert(!p[25].bits && p[27].scalar == 160.5f/256 && p[37].bits == 0x03101060);
    assert(warp->alpha[0][0] == 3);
    model->renderFlags = 0x400;
    step();
    assert(!(warp->taskFlags & TaskActive));
    stop();
    playerActors[1] = previous;
    gameFlags = 0;
}
