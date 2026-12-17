#include "effect_render.h"
#include "effect_surface.h"
#include "ofuda.h"
#include "terrain.h"
#include "joint_flames.h"
#include "model_draw.h"
#include "model_motion.h"
#include "recorded_frame.h"
#include "screen.h"
#include <cassert>

ApiVector3 ApiVector3::operator-(const ApiVector3 &v) const { return {x-v.x, y-v.y, z-v.z}; }
ApiVector3 *apiCross3(ApiVector3 *out, const ApiVector3 *a, const ApiVector3 *b)
{
    *out = {a->y*b->z - a->z*b->y, a->z*b->x - a->x*b->z, a->x*b->y - a->y*b->x};
    return out;
}

int traceStageLine(CollisionBody *body, const Vec4 *delta, CollisionResult *hit, unsigned mask, unsigned flags)
{
    assert((body->radius == 1 || body->radius == 40) && mask == 0x20000 && !flags);
    assert(!delta->x && !delta->z && (delta->y == -body->position.y || delta->y == 5) && delta->w == 1);
    if (body->position.y == 1)
        return 0;
    hit->point.y = 13;
    hit->face.storedNormal = {0, -1, 0, 1};
    return 1;
}

extern float terrainProbeY;
int terrainTriangle(const Vec4 *position, Vec4 *a, Vec4 *b, Vec4 *c)
{
    assert(position->y == terrainProbeY);
    *a = {0, 100, 0, 1};
    *b = {0, 100, 5, 1};
    *c = {5, 100, 0, 1};
    return 1;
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
    auto paper = static_cast<FallingOfuda *>(taskHead->next);
    assert(paper->update == updateOfudaEnd && paper->position.x == 9 && paper->position.z == 200);
    assert(!paper->mode && warp->jointCount == 1 && warp->life == 20);
    assert(shortEffectCount == 1 && shortEffects[0].type == 89 && shortEffects[0].option == 1);
    Vec4 normal;
    assert(effectFloor(&paper->position, &normal) == 13 && normal.y == -1 && !normal.w);
    Vec4 test = {0, 1, 0, 1};
    assert(effectFloor(&test, &normal) == 100 && normal.y == 1 && !normal.w);
    step();
    assert(paper->phase == 1 && paper->alpha == 120 && effectCount[0] == 1);
    assert(paper->corners[0].x == 6 && paper->corners[3].z == 209);
    step();
    assert(paper->phase == 2 && paper->life == 30);
    assert(paper->position.y > 12 && paper->position.y < 12.02f);
    assert(effectCount[0] == 1 && dynamicLightCount == 1 && lights[48].color.z == 1.5f);
    model->submittedFrame = renderFrame;
    warp->alpha[0][0] = 3;
    warp->life = 12;
    step();
    assert(effectCount[0] == 39 && effectCount[1] == 39);
    assert(paper->alpha == 116 && paper->smoke.life[0] == 15);
    auto p = EFFECT_WORDS(1) + EFFECT_OFFSETS(1)[33];
    assert(!p[25].bits && p[27].scalar == 160.5f/256 && p[37].bits == 0x03101060);
    assert(warp->alpha[0][0] == 3);
    model->renderFlags = 0x400;
    step();
    assert(!(warp->taskFlags & TaskActive));
    assert(paper->life == 28 && paper->smoke.alpha[0] == 8);
    const unsigned colors[] = {0x101040, 0x401010, 0x104010, 0x965aeb};
    for (int mode = 0; mode < 4; ++mode) {
        paper->mode = mode;
        step(1);
        for (int view = 0; view < 2; ++view) {
            assert(effectCount[view] == 33);
            auto q = EFFECT_WORDS(view);
            assert(q[3].bits == 2 && q[25].bits == 0x70808080);
            for (int i = 0; i < 32; ++i) {
                auto smoke = q + EFFECT_OFFSETS(view)[i+1];
                assert(smoke[25].bits == (0x08000000 | (i < 16 ? 0 : colors[mode])));
                assert(smoke[1].bits == (i < 16 ? EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>)
                                                 : EFFECT_ADDRESS(drawTextureQuad<BlendOne>)));
            }
        }
    }
    for (int i = 0; i < 28; ++i)
        step();
    assert(!paper->life && !paper->alpha && effectCount[0] == 1);
    step();
    step();
    assert(taskCount == 2);
    stop();
    playerActors[1] = previous;
    gameFlags = 0;
}
