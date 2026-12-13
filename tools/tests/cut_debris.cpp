#include "cut_debris.h"
#include "effect_render.h"
#include "mission_event.h"
#include "screen.h"
#include "screen_capture.h"
#include "stage_props.h"
#include "view.h"
#include "wind.h"
#include <cassert>

extern float roll;
extern int effectRoll;

ApiVector3::operator float *()
{
    static float values[3];
    values[0] = x;
    values[1] = y;
    values[2] = z;
    return values;
}

static void tick(int alternate = 0)
{
    resetEffectQueue();
    clearDynamicLights();
    runTasks(alternate);
    assert(!effectCount[1]);
}

static const EffectWord *packet(unsigned index)
{
    assert(index < effectCount[0]);
    return EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[index];
}

static void finish()
{
    stageSignals = EndStage;
    tick();
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
}

static void checkExplosion()
{
    currentStage = 0;
    Vec4 position = {0, 0, 200, 1};
    auto *blast = createCutExplosion(&position, 50);
    assert(blast->extent.x == 30 && blast->time == 140);
    blast->extent = {60, 60, 60, 0};
    tick();
    assert(dynamicLightCount == 1 && lights[FirstDynamicLight].radius == 800);
    assert(effectCount[0] == 44);
    assert(blast->haze.phase[0] == 1 && blast->haze.life[0] == 15);
    assert(!blast->smoke.phase[0] && blast->smoke.life[0] == 9);
    assert(blast->fire.radius[19] == 90 && blast->shadows.radius[11] == 45);
    assert(packet(21)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    assert(packet(22)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    assert(packet(32)[1].bits == EFFECT_ADDRESS(subtractTextureQuad));
    tick();
    assert(blast->haze.phase[0] == 2 && blast->haze.life[0] == 15);
    assert(packet(12)[25].bits == 0x3c703010 && blast->fire.radius[0] == 102);
    assert(blast->shadows.tile[0] == 3);
    for (int i = 2; i < 11; ++i)
        tick();
    assert(blast->smoke.phase[0] == 1 && !blast->smoke.life[0]);
    tick();
    assert(blast->smoke.phase[0] == 2 && blast->smoke.life[0] == 45);
    assert(effectCount[0] == 44 && packet(12)[25].bits == 0xa0a0a);
    blast->smoke.radius[0] = 1001;
    blast->shadows.radius[1] = 1001;
    tick(1);
    assert(effectCount[0] == 42 && blast->time == 128);
    for (int i = 12; i < 140; ++i) {
        tick();
        assert(dynamicLightCount == (i < 49));
    }
    tick();
    assert(!effectCount[0]);
    finish();

    currentStage = 7;
    blast = createCutExplosion(&position, 240);
    blast->extent = {40, 40, 40, 0};
    tick();
    assert(!dynamicLightCount && blast->time == 329 && blast->fire.radius[0] == 60);
    blast->stop = 1;
    tick();
    assert(!effectCount[0]);
    finish();
}

static void checkDistortion()
{
    Vec4 direction = {1, 0, 0, 0};
    auto *shimmer = static_cast<Shimmer *>(createShimmer(&direction));
    tick();
    assert(shimmer->center.z == 30 && shimmer->radius[19] == 24 && effectCount[0] == 20);
    assert(packet(0)[1].bits == EFFECT_ADDRESS(drawCaptureQuad) && packet(0)[24].bits == 0x80ffffff);
    shimmer->position[0].x = -990;
    tick(1);
    assert(packet(0)[25].scalar < 0 && shimmer->life[0] == 15);
    tick();
    assert(shimmer->position[0].x == -989 && shimmer->life[0] == 14);
    ++eventCut;
    tick();
    assert(!effectCount[0]);
    finish();

    Vec4 center = {0, 0, 200, 1};
    Wind wind = {};
    wind.velocity = {5, 0, 0, 0};
    stageWind = &wind;
    auto *low = static_cast<RingDust *>(createRingDust(&center, 350, 0));
    auto *high = static_cast<RingDust *>(createRingDust(&center, 50, 1));
    tick();
    assert(effectCount[0] == 80 && low->sprites.position[0].y == -175);
    assert(high->sprites.position[0].y == -25 && high->sprites.velocity[0].y == -3);
    tick();
    assert(low->sprites.velocity[0].y > 0 && high->sprites.velocity[0].y < 0);
    assert(low->sprites.position[39].x == 1 && packet(0)[25].bits == 0x01383830);
    stageWind = nullptr;
    ++eventCut;
    tick();
    assert(!effectCount[0]);
    finish();
}

static void checkRubble()
{
    static unsigned char data[0x62000];
    auto *saved = stageEffectData;
    stageEffectData = data;
    currentStage = 9;
    stageLayout = 0;
    createRubbleGroup();
    assert(taskCount == 2);
    stageLayout = 1;
    createRubbleGroup();
    assert(taskCount == 9);
    firstViewMatrix.rows[3] = {-1500, -1800, 2300, 1};
    auto *last = static_cast<Rubble *>(taskHead->next);
    assert(last->model.modelId == 447 && last->model.position.y == -3200);
    auto *first = last;
    for (int file = 446; file >= 441; --file) {
        first = static_cast<Rubble *>(first->next);
        assert(first->model.modelId == file);
    }
    assert(first->model.modelId == 441 && first->model.position.x == 1450);
    tick();
    assert(first->velocity.y == 0.4f && first->sprites.phase[7] == 1);
    assert(first->sprites.position[7].y == first->model.position.y);
    assert(effectCount[0] && packet(0)[25].bits == 0x282820);
    first->model.position.y = -1001;
    first->velocity.y = 20;
    tick();
    assert(first->model.position.y == -981);
    tick();
    assert(first->model.position.y == -981);
    missionFlags = 0;
    tick();
    assert(last->phase == 101 && effectCount[0] && taskCount == 9);
    tick();
    assert(!effectCount[0]);
    finish();
    stageEffectData = saved;
}

void checkCutDebris()
{
    Camera camera = {};
    camera.eye = {0, 0, 0, 1};
    camera.target = {0, 0, 200, 1};
    auto *savedCamera = primaryCamera;
    auto savedView = firstViewMatrix, savedProjection = firstProjection;
    auto savedStage = currentStage, savedCut = eventCut;
    auto savedLayout = stageLayout;
    auto savedRoll = roll;
    auto savedEffectRoll = effectRoll;
    primaryCamera = &camera;
    firstViewMatrix = firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    missionFlags = SceneRunning;
    roll = 0.5f;
    effectRoll = -1;
    assert(!stageSignals && !gameFlags && !stageWind);
    checkExplosion();
    checkDistortion();
    checkRubble();
    primaryCamera = savedCamera;
    firstViewMatrix = savedView;
    firstProjection = savedProjection;
    currentStage = savedStage;
    stageLayout = savedLayout;
    eventCut = savedCut;
    roll = savedRoll;
    effectRoll = savedEffectRoll;
}
