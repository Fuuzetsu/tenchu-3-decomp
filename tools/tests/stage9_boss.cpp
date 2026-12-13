#include "clear_event.h"
#include "effect_render.h"
#include "lens_flare.h"
#include "mission_event.h"
#include "model_motion.h"
#include "screen.h"
#include "stage9_boss.h"
#include "view.h"
#include <cassert>
#include <cmath>

extern float roll;
extern int effectRoll;
static int swaps;
ClearEvent *clearEvent;

int getStageSwapCount() { return swaps; }
void subtractTextureQuads(int, unsigned) { assert(false); }

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
    assert(!effectCount[1]);
}

static const EffectWord *packet(unsigned index)
{
    assert(index < effectCount[0]);
    return EFFECT_WORDS(0) + EFFECT_OFFSETS(0)[index];
}

static void checkBoss()
{
    createStage9BossEffect();
    auto *boss = static_cast<Stage9BossEffect *>(taskHead->next);
    auto *spark = static_cast<MayuSpark *>(boss->next);
    assert(taskCount == 4 && boss->group == 17 && spark->group == 17);
    assert(boss->ringAge[1] == 40 && spark->center.z == -200);
    swaps = 1;
    tick();
    assert(!effectCount[0] && !boss->alpha && !spark->phase[0]);
    swaps = 0;
    stageEventIndex = 1;
    tick();
    assert(boss->alpha == 2 && boss->ringAge[2] == 81 && spark->life[0] == 9);
    assert(lights[4].color.x == 1.999f && effectCount[0] == 3);
    assert(packet(0)[25].bits == 0x02ff0000 && packet(2)[25].bits == 0x64400000);
    assert(packet(1)[3].bits == 4 && packet(1)[22].scalar < -490);
    stageEventIndex = 2;
    effectRoll = 0;
    tick(1);
    assert(lights[4].color.x == 0.5f && effectCount[0] == 11 && spark->life[0] == 9);
    auto *points = packet(3);
    assert(points[1].bits == EFFECT_ADDRESS(subtractTextureQuads));
    assert(points[22 + 24 * 23].bits == 23 && points[25].bits == 0x04680000);
    assert(points[22].scalar == -112 && points[70].scalar == -1612);
    assert(packet(7)[1].bits == EFFECT_ADDRESS(drawTextureQuads<InverseSourceAlpha>));
    assert(packet(7)[22 + 24 * 11].bits == 11 && packet(7)[25].bits == 0x18808080);
    effectRoll = -1;
    tick();
    assert(spark->life[0] == 8 && spark->width[0][1] == 12.5f);
    tick();
    assert(boss->active[0] && boss->tile[0] == 2 && !boss->spawnTimer);
    assert(packet(3)[25].bits == 0x10202020 && effectCount[0] == 12);
    boss->position[0] = stage9Flare;
    boss->position[0].x += 60;
    boss->position[10] = stage9Flare;
    boss->position[10].x += 180;
    boss->active[10] = 1;
    tick();
    assert(!boss->active[0] && boss->position[10].x == 1620 && effectCount[0] == 11);
    primaryCamera->target = stage9Flare;
    tick(1);
    assert(effectCount[0] == 11u + flarePatterns[7].count);
    for (int i = 4; i < 48; ++i)
        tick();
    assert(boss->alpha == 94 && boss->fading && boss->ringAge[2] == 7);
    tick();
    assert(boss->alpha == 92);
    stageSignals = EndStage;
    tick();
    tick();
    assert(taskCount == 2);
    stageSignals = 0;
}

static void checkFootprints()
{
    static Actor player, other;
    static JointPose joints[34];
    ClearEvent scene = {};
    clearEvent = &scene;
    scene.actor = &other;
    playerActors[0] = &player;
    player.lighting.joints = other.lighting.joints = joints;
    for (int i = 0; i < 34; ++i)
        joints[i].world.rows[3] = {float(i), -1125, 200, 1};
    createStage9BossEffect();
    auto *boss = static_cast<Stage9BossEffect *>(taskHead->next);
    player.stagePosition = {2000, -1035, -940, 1};
    other.stagePosition = {1490, -1036, -940, 1};
    boss->footTimer = 6;
    tick();
    assert(taskCount == 4); // Outside the radius and above the surface.
    player.stagePosition.x = 1510;
    other.stagePosition.y = -840;
    boss->footTimer = 6;
    tick();
    assert(taskCount == 6);
    auto *single = static_cast<Stage9Foot *>(boss->next);
    auto *pair = static_cast<Stage9Foot *>(single->next);
    assert(single->count == 1 && single->life == 54 && single->radius == 50.7f);
    assert(pair->count == 2 && pair->life == 24 && pair->radius == 15.7f);
    assert(pair->position[0].x == 32 && pair->position[1].x == 27);
    assert(pair->position[0].y == -1035.5f && pair->tile[1] == 2);
    resetEffectQueue();
    gameFlags = SplitScreen;
    drawStage9Foot(pair);
    assert(effectCount[0] == 4 && !effectCount[1]);
    assert(packet(0)[25].bits == 0x18202020 && packet(2)[18].scalar == 32);
    gameFlags = 0;
    missionFlags = SceneRunning;
    for (int i = 0; i < 24; ++i)
        tick();
    assert(!effectCount[0] && !(pair->taskFlags & TaskActive) && single->life == 30);
    missionFlags = 0;
    resetEffectQueue();
    drawStage9Foot(single);
    assert(packet(0)[25].bits == 0x78202020);
    playerActors[0] = nullptr;
    clearEvent = nullptr;
    stageSignals = EndStage;
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2);
}

void checkStage9Boss()
{
    auto view = firstViewMatrix, projection = firstProjection;
    auto *camera = primaryCamera;
    auto event = stageEventIndex;
    auto *player = playerActors[0];
    auto savedRoll = roll;
    int savedEffectRoll = effectRoll;
    Camera scene = {};
    scene.eye = {1500, -1548, -1000, 1};
    scene.target = {1500, -1548, -2000, 1};
    primaryCamera = &scene;
    playerActors[0] = nullptr;
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 15000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00004f;
    roll = 0.5f;
    effectRoll = -1;
    stageSignals = missionFlags = gameFlags = 0;
    checkBoss();
    checkFootprints();
    firstViewMatrix = view;
    firstProjection = projection;
    primaryCamera = camera;
    playerActors[0] = player;
    stageEventIndex = event;
    roll = savedRoll;
    effectRoll = savedEffectRoll;
}
