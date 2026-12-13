#include "effect_render.h"
#include "model_motion.h"
#include "water_pillar.h"
#include "mission_event.h"
#include "screen.h"
#include "stage.h"
#include "view.h"
#include <cassert>

extern int effectRoll;
extern float roll;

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

static void checkSpray()
{
    eventCut = 2;
    auto *current = (WaterfallSpray *)createWaterfallSpray();
    tick();
    assert(effectCount[0] == 25 && current->timer[99] == 25);
    assert(current->position[99].x == 7501 && current->position[99].y == -39);
    assert(current->tile[0] == 3 && current->size[0] == 13);
    assert(packet(0)[26].scalar == 208.5f / 256);
    current->tile[0] = 5;
    eventCut = 3;
    tick();
    assert(effectCount[0] == 50 && packet(0)[25].bits == 0x32666678);
    assert(packet(0)[26].scalar == 0.5f / 256 && packet(0)[27].scalar == 128.5f / 256);
    assert(current->position[0].y == -38.8f && current->size[99] == 15);
    current->timer[0] = 1;
    tick();
    assert(effectCount[0] == 49 && current->phase[0]);
    tick();
    assert(!current->phase[0]);
    tick();
    assert(effectCount[0] == 50 && current->timer[0] == 25);
    stop();
}

static void checkPillar()
{
    Vec4 origin = {20, 30, 400, 1};
    auto *pillar = (WaterPillar *)createWaterPillar(&origin);
    auto *rings = (PillarRings *)pillar->prev;
    assert(rings->update == updatePillarRings);
    tick();
    assert(effectCount[0] == 76 && rings->life == 99 && pillar->life == 79);
    assert(rings->timer[0] == 30 && rings->size[0] == 120 && rings->alpha[0] == 120);
    assert(packet(0)[25].bits == 0xf0666678 && packet(0)[23].scalar == -20);
    assert(packet(12)[3].bits == 235 && packet(44)[3].bits == 4);
    assert(pillar->jets.position[31].z == 500 && pillar->jets.position[31].y == 80);
    assert(pillar->jets.velocity[0].y == -21 && pillar->jets.size[0] == 70);
    assert(pillar->spray.timer[31] == 30 && pillar->spray.velocity[31].y == -4);
    tick();
    assert(packet(12)[25].bits == 0x32808080 && packet(44)[25].bits == 0x78808080);
    assert(rings->size[0] == 136 && rings->alpha[0] == 116);
    assert(pillar->jets.position[0].y == 55.6f && pillar->jets.base[0].y == 80);
    assert(pillar->spray.tile[31] == 3);
    rings->life = 40;
    pillar->life = 60;
    rings->timer[0] = pillar->spray.timer[0] = pillar->jets.timer[0] = 0;
    tick();
    assert(!rings->phase[0] && !pillar->spray.phase[0] && !pillar->jets.phase[0]);
    rings->timer[1] = pillar->spray.timer[1] = pillar->jets.timer[1] = 0;
    tick();
    assert(rings->phase[1] && pillar->spray.phase[1] && !pillar->jets.phase[1]);
    pillar->life = 50;
    pillar->jets.timer[2] = 0;
    tick();
    assert(pillar->jets.phase[2]);
    for (int i = 0; i < 52; ++i)
        tick();
    assert(taskCount == 2);
}

static void checkJoints()
{
    JointPose joints[30] = {};
    ModelLighting model = {};
    model.joints = joints;
    model.jointCount = 30;
    joints[19].world.rows[3] = {50, 10, 150, 1};
    joints[23].world.rows[3] = {30, -150, 240, 1};
    joints[28].world.rows[3] = {40, -151, 200, 1};
    eventCut = 2;
    auto *spray = (Stage26Spray *)startStage26Spray(&model, 2);
    auto *fall = (Stage26Fall *)startStage26Fall(&model, 2);
    tick();
    assert(effectCount[0] == 40 && spray->life == 150);
    assert(spray->position[9].x == 30 && spray->position[10].x == 40);
    assert(spray->timer[0] == 10 && spray->alpha[0] == 30);
    assert(fall->timer[31] == 15 && fall->position[31].y == 15);
    assert(packet(20)[25].bits == 0x3c786666 && packet(20)[26].scalar == 0.5f / 256);
    tick();
    assert(spray->position[9].y == -151 && spray->position[9].z == 237);
    assert(spray->life == 150 && spray->tile[0] == 3 && spray->alpha[0] == 27);
    assert(fall->position[31].y == 15.5f && packet(0)[25].bits == 0x3c786666);
    assert(packet(0)[26].scalar == 160.5f / 256);
    eventCut = 6;
    tick();
    assert(effectCount[0] == 20 && fall->tile[0] == 3);
    eventCut = 7;
    tick();
    tick();
    assert(taskCount == 2);

    auto *feet = (FootEmitter *)attachWaterfallSpray(&model);
    missionFlags = SceneRunning;
    tick();
    assert(feet->delay[0] == 4);
    missionFlags = 0;
    for (int i = 0; i < 5; ++i)
        tick();
    assert(feet->delay[0] == 4 && feet->delay[1] == 2 && taskCount == 4);
    auto *drop = (Stage26FootSplash *)feet->prev;
    assert(drop->update == updateStage26FootSplash && drop->life == 20);
    assert(drop->position.x == 30 && drop->position.y == -70);
    assert(drop->velocity.y == -1 && drop->drift == 1.5f);
    // Avoid consuming the indeterminate clipping point in the original renderer.
    drop->life = 1;
    model.renderFlags |= 0x400;
    tick();
    assert(!drop->life && drop->position.y == -71 && drop->ringLife == 19);
    assert(drop->surface.z == 241.5f && !effectCount[0]);
    tick();
    assert(taskCount == 3);
    stop();
}

static void checkRiver()
{
    createStage26RiverFlash();
    auto *flash = (RiverFlash *)taskHead->next;
    missionFlags = 0;
    eventCut = 1;
    tick();
    assert(!effectCount[0]);
    missionFlags = SceneRunning;
    tick();
    assert(effectCount[0] == 3 && flash->frame == 0);
    assert(packet(0)[25].bits == 0x405c5253 && packet(2)[22].scalar == -320);
    assert(packet(0)[18].scalar == 9600 && packet(0)[19].scalar == -14000);
    eventCut = 2;
    flash->frame = 109;
    tick();
    assert(packet(0)[25].bits == 0x405c5253);
    tick(1);
    assert(flash->frame == 111 && packet(0)[25].bits == 0x495c5253);
    flash->frame = 129;
    tick();
    assert(packet(0)[25].bits == 0xff5c5253);
    gameFlags = SplitScreen;
    tick();
    assert(flash->frame == 132 && effectCount[0] == 6 && !effectCount[1]);
    assert(packet(0)[25].bits == 0xf65c5253 && packet(3)[25].bits == 0xec5c5253);
    gameFlags = 0;
    flash->frame = 149;
    tick();
    assert(packet(0)[25].bits == 0x405c5253);
    eventCut = 3;
    tick();
    assert(packet(0)[25].bits == 0xff5c5253);
    eventCut = 4;
    tick();
    assert(!effectCount[0]);
    stop();
}

void checkWaterPillar()
{
    auto cut = eventCut;
    auto flags = gameFlags;
    auto mission = missionFlags;
    auto view = firstViewMatrix, projection = firstProjection;
    auto unit = roll;
    auto random = effectRoll;
    firstViewMatrix = firstProjection = identity;
    firstViewMatrix.rows[3].z = 12000;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.00005f;
    roll = 0.5f;
    effectRoll = -1;
    gameFlags = 0;
    checkSpray();
    checkPillar();
    checkJoints();
    checkRiver();
    eventCut = cut;
    gameFlags = flags;
    missionFlags = mission;
    firstViewMatrix = view;
    firstProjection = projection;
    roll = unit;
    effectRoll = random;
}
