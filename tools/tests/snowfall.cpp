#include "effect_render.h"
#include "snowfall.h"
#include "stage_snow.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_resources.h"
#include "view.h"
#include "wind.h"
#include <cassert>

extern int effectRoll;
extern float roll, terrainProbeY;
extern unsigned unitDraws;

template <> void drawSolidList<PointList, BlendOne>(int, unsigned) { assert(false); }

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static void stop()
{
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2);
}

static const EffectWord *packet(unsigned i)
{
    assert(i < effectCount[0]);
    return EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[i];
}

static void checkShelters()
{
    int zones[] = {4, 1, 3, 2, 2, 2, 5, 5, 5, 5};
    for (int i = 0; i < 10; ++i) {
        auto &box = snowShelters[i];
        Vec4 p = {(box.minX + box.maxX) / 2, (box.minY + box.maxY) / 2, (box.minZ + box.maxZ) / 2, 1};
        assert(snowRegion(&p) == zones[i]);
    }
    Vec4 p = {6588, -1830, -17504, 1};
    assert(snowRegion(&p) == 4);
    p.x = 10311;
    assert(!snowRegion(&p));
    p = {6500, -1250, -21700, 1};
    assert(snowRegion(&p) == 3); // Shared by boxes 2 and 3.
    p = {11200, 1, -11300, 1};
    assert(!allowSnowfall(&p));
    p.x = 14000;
    assert(allowSnowfall(&p));
    p.x = 13000;
    p.z = -7000;
    assert(allowSnowfall(&p));
}

static void checkSnow()
{
    primaryCamera->eye = {0, 1, 0, 1};
    primaryCamera->target = {0, 1, 1, 1};
    auto *snow = startSnowfall();
    tick();
    assert(snow->center.z == 400 && snow->flakes.position[0].y == 1);
    assert(snow->points.position[0].y == 100 && snow->mist.position[0].y == 100);
    assert(effectCount[0] == 141 && !effectCount[1]);
    assert(packet(0)[3].bits == 4 && packet(0)[26].scalar == 136.5f / 256);
    assert(packet(120)[1].bits == EFFECT_ADDRESS((drawSolidList<PointList, BlendOne>)));
    assert(packet(120)[21 + 70 * 4].bits == 70);
    snow->points.timer[0] = 8;
    tick();
    assert(snow->flakes.position[0].x == 1 && snow->flakes.position[0].y == 3);
    assert(snow->points.position[0].x == 8 && snow->mist.position[0].x == 8);
    assert(snow->points.alpha[0] == 188 && packet(120)[24].bits == 0x78808080);
    assert(snow->mist.size[0] == 126 && snow->points.timer[0] == 7);
    snow->flakes.position[0].y = -5;
    snow->points.position[0].y = -5;
    snow->mist.position[0].y = -5;
    tick(1);
    assert(effectCount[0] == 139 && snow->flakes.age[0] == 1);
    assert(packet(119)[21 + 69 * 4].bits == 69);
    primaryCamera->eye = {11500, 1, -11000, 1};
    primaryCamera->target = {11500, 1, -10999, 1};
    tick();
    assert(!allowSnowfall(&snow->center));
    assert(snow->flakes.age[1] == 1 && snow->points.timer[0] == 7);
    assert(!snow->mist.phase[0]);
    tick();
    assert(snow->mist.phase[0] == 1 && snow->mist.position[0].x == 11500);
    assert(!effectCount[0]);
    stop();
}

static void checkHaze()
{
    primaryCamera->eye = {0, 1, 0, 1};
    primaryCamera->target = {0, 1, 1, 1};
    auto *haze = startStageHaze();
    tick();
    assert(haze->center.z == 200 && !effectCount[0]);
    tick();
    assert(haze->particles.timer[0] == 99 && effectCount[0] == 32);
    assert(packet(0)[25].bits == 0x015a5a6e && packet(0)[3].bits == 6);
    missionFlags = 2;
    tick();
    assert(!effectCount[0] && haze->particles.timer[0] == 98);
    currentStage = 9;
    stageLayout = 1;
    stageEventIndex = 3;
    missionFlags = 1;
    tick();
    assert(!effectCount[0] && haze->particles.timer[0] == 97);
    stageEventIndex = 4;
    tick(1);
    assert(effectCount[0] == 32 && haze->particles.timer[0] == 97);
    missionFlags = 0;
    primaryCamera->eye.x = primaryCamera->target.x = 600;
    tick();
    assert(!effectCount[0] && haze->particles.phase[0] == 1);
    tick();
    assert(!haze->particles.phase[0]);
    stop();
}

static void checkPool(Actor &player)
{
    Vec4 &pos = player.stagePosition;
    pos = {5850, 0, -22500, 1};
    assert(!nearSteamPool(&pos));
    pos.z -= 1;
    assert(nearSteamPool(&pos));
    pos.x -= 1;
    assert(!nearSteamPool(&pos));
    pos.x = 8100;
    assert(!nearSteamPool(&pos));

    auto *pool = startPoolSteam();
    assert(pool->group == 17 && pool->alternate == drawPoolSteam);
    primaryCamera->eye = {7050, -889, -23850, 1};
    tick();
    assert(!pool->phase[0] && !effectCount[0]);
    pos.x = 7050;
    primaryCamera->eye.x += 2501;
    tick();
    assert(!pool->phase[0] && !effectCount[0]);
    primaryCamera->eye.x -= 1;
    auto projection = firstProjection;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00002f;
    firstProjection.rows[3].z = 0.8f;
    unsigned draws = unitDraws;
    tick();
    assert(unitDraws == draws + 600 && effectCount[0] == 100);
    assert(pool->position[199].x == 7650 && pool->position[199].z == -23175);
    assert(pool->tile[199] == 2 && pool->life[199] == 96 && pool->alpha[199] == 96);
    assert(packet(99)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    assert(packet(99)[3].bits == 6 && packet(99)[25].bits == 0x30303030);
    assert(packet(99)[26].scalar == 64.5f / 256);
    tick(1);
    assert(effectCount[0] == 100 && pool->life[0] == 96);
    tick();
    assert(pool->position[0].x == 7650.5f && pool->position[0].y == -759.05f);
    assert(pool->alpha[0] == 95 && pool->life[0] == 95);
    pool->life[1] = pool->alpha[1] = 0;
    tick();
    assert(!pool->phase[1] && effectCount[0] == 99);
    pos.x = 8200;
    tick();
    assert(!pool->phase[1] && !effectCount[0]);
    stop();
    firstProjection = projection;
}

static void checkTracks(Actor &player)
{
    JointPose joints[34] = {};
    player.lighting.joints = joints;
    joints[25].world.rows[3] = {10, 100, 300, 1};
    joints[30].world.rows[3] = {40, 100, 300, 1};
    player.lighting.position.x = 10;
    terrainProbeY = 100;
    auto *steps = startSnowTracks(&player, 1);
    assert(steps->age[127] == 762 && steps->alternate == drawSnowTracks);
    tick();
    assert(steps->grounded[0] && steps->normal[0].y && steps->foot[0].x == 10);
    assert(steps->alpha[0] == 127 && effectCount[0] == 2);
    assert(packet(0)[1].bits == EFFECT_ADDRESS(drawTextureQuad<BlendOne>));
    assert(packet(0)[3].bits == 4 && packet(0)[25].bits == 0x7f282020);
    assert(packet(0)[22].scalar == 5 && packet(0)[23].scalar == -100 && packet(0)[24].scalar == 285);
    assert(packet(1)[1].bits == EFFECT_ADDRESS(drawTextureQuad<InverseSourceAlpha>));
    assert(packet(1)[23].scalar == -95 && packet(1)[25].bits == 0x3f000000);
    player.surface = 1;
    tick(1);
    assert(!effectCount[0] && steps->age[0] == 1);
    player.surface = 0;
    for (int i = 0; i < 5; ++i)
        tick();
    assert(steps->age[127] == 0 && steps->alpha[0] == 126);
    player.lighting.position.z += 2;
    tick();
    assert(steps->grounded[127] && steps->foot[127].x == 40 && effectCount[0] == 4);
    for (int i = 0; i < 6; ++i)
        tick();
    assert(steps->age[126] == 1 && !steps->grounded[126] && effectCount[0] == 4);
    steps->alpha[0] = 0;
    steps->age[0] = 512;
    tick();
    assert(!steps->alpha[0] && packet(0)[25].bits == 0x282020);
    stop();

    // The launch call uses player zero even when its argument is null.
    for (stageLayout = 0; stageLayout < 3; ++stageLayout) {
        startPlayerSnow(nullptr);
        assert(taskCount == 5 && taskHead->next->update == updateSnowTracks);
        steps = static_cast<SnowTracks *>(taskHead->next);
        assert(steps->actor == &player && steps->scale == (stageLayout == 1 ? 0.85f : 1));
        stop();
    }
    player.lighting.joints = nullptr;
    terrainProbeY = 1;
}

void checkSnowfall()
{
    auto *savedCamera = primaryCamera;
    auto savedProjection = firstProjection;
    auto *savedWind = stageWind;
    auto savedRoll = effectRoll;
    auto unit = roll;
    auto stage = currentStage;
    auto layout = stageLayout;
    auto event = stageEventIndex;
    Camera camera = {};
    Wind wind = {};
    primaryCamera = &camera;
    stageWind = &wind;
    wind.velocity.x = 1;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    effectRoll = -1;
    roll = 0.5f;
    checkShelters();
    checkSnow();
    checkHaze();
    auto *previous = playerActors[0];
    Actor player = {};
    playerActors[0] = &player;
    checkPool(player);
    checkTracks(player);
    playerActors[0] = previous;
    stageLayout = layout;
    currentStage = stage;
    stageEventIndex = event;
    primaryCamera = savedCamera;
    firstProjection = savedProjection;
    stageWind = savedWind;
    effectRoll = savedRoll;
    roll = unit;
}
