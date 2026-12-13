#include "effect_render.h"
#include "ice_effect.h"
#include "model_motion.h"
#include "poison_effect.h"
#include "recorded_frame.h"
#include "screen.h"
#include "view.h"
#include <cassert>

extern int online, effectRoll;
extern float roll;
extern ModelLighting *testLegacyModel;
extern int legacyDraws, legacyReleases;
void setTestSessionHost(bool value);
template <> void drawSolidFace<TriangleList, BlendOne>(int, unsigned) { assert(false); }

static void tick(int alternate = 0)
{
    resetEffectQueue();
    runTasks(alternate);
}

static const EffectWord *packet(unsigned view, unsigned i)
{
    assert(i < effectCount[view]);
    return EFFECT_WORDS(view) + EFFECT_OFFSETS(view)[i];
}

static void poison()
{
    Actor actor = {};
    JointPose pose[11] = {};
    actor.lighting.joints = pose;
    actor.lighting.jointCount = 11;
    pose[10].world.rows[3] = {0, 10, 500, 1};
    auto *saved = playerActors[1];
    playerActors[1] = &actor;
    auto *cloud = static_cast<PoisonCloud *>(createPoison(&actor.lighting, 12));
    assert(longEffectCount == 1 && longEffects[0].type == 91 && longEffects[0].option == 1);
    assert(longEffects[0].value[3] == 12 && cloud->life == 72);
    tick();
    assert(cloud->life == 71 && cloud->position[0].z == 492 && cloud->timer[0] == 30);
    for (int v = 0; v < 2; ++v) {
        assert(effectCount[v] == 60 && packet(v, 0)[25].bits == 0x3c104020);
        assert(packet(v, 30)[25].bits == 0x1e101810 && packet(v, 45)[25].bits == 0x1e101810);
        assert(packet(v, 30)[27].scalar == 64.5f / 256 && packet(v, 45)[27].scalar == 224.5f / 256);
    }
    stopPoison(cloud);
    tick(1);
    assert(cloud->life == 60 && effectCount[1] == 60);
    tick();
    tick();
    assert(cloud->life == 58 && cloud->alpha[0] == 55 && cloud->alpha[30] == 27);
    assert(cloud->position[0].z == 476 && cloud->size[0] == 12.5f);
    for (int i = 0; i < 58; ++i)
        tick();
    assert(!effectCount[0] && !effectCount[1] && !cloud->life);
    tick();
    tick();
    assert(taskCount == 2);
    playerActors[1] = saved;
    clearRecordedEffects();
}

static void hostIce()
{
    Vec4 center = {3, 0, 200, 1}, direction = {0, 0, 10, 0};
    recordedEffectMask = 1;
    auto *ice = createIceEffect(&center, &direction);
    testLegacyModel = &ice->model;
    assert(ice->id == 1 && recordedEffectMask == 3 && longEffectCount == 1);
    assert(longEffects[0].type == 92 && longEffects[0].option == 1 && longEffects[0].value[5] == 10);
    tick();
    assert(legacyDraws == 1 && testLegacyModel->modelId == 67 && !testLegacyModel->rotation.y);
    assert(ice->mist.timer[29] == 20 && ice->chips.size[15] == 7.5f);
    center.x = 7;
    tick();
    assert(legacyDraws == 2 && ice->direction.x == 1 && testLegacyModel->rotation.y > 1.57f);
    assert(shortEffectCount == 2 && shortEffects[1].type == 93 && shortEffects[1].value[0] == 7);
    assert(effectCount[0] == 46 && effectCount[1] == 46);
    assert(packet(1, 0)[3].bits == 6 && packet(1, 0)[25].bits == 0x14808080);
    assert(packet(1, 30)[3].bits == 2 && packet(1, 30)[25].bits == 0x3c808080);
    shatterIce(ice);
    auto *fragments = static_cast<IceFragments *>(taskHead->next);
    assert(recordedEffectMask == 1 && shortEffects[2].type == 94 && shortEffects[2].option == 1);
    assert(fragments->update == updateIceFragments && fragments->center.x == 7);
    roll = 0.25f;
    tick();
    assert(fragments->position[0].x == 2 && fragments->timer[0] == 30);
    tick();
    assert(fragments->position[0].x == 1 && fragments->timer[0] == 29);
    assert(effectCount[0] == 66 && packet(0, 0)[1].bits == EFFECT_ADDRESS((drawSolidFace<TriangleList, BlendOne>)));
    assert(packet(0, 0)[24].bits == 0x1e808080 && packet(0, 0)[28].bits == 0x3c808080);
    for (int i = 2; i < 40; ++i)
        tick();
    assert(!ice->life && legacyDraws == 6 && !legacyReleases && !effectCount[1]);
    tick();
    assert(ice->phase == 101 && !legacyReleases);
    tick();
    assert(legacyReleases == 1);
    testLegacyModel = nullptr;
    for (int i = 0; i < 20; ++i)
        tick();
    assert(taskCount == 2);
    clearRecordedEffects();
}

static void clientIce()
{
    setTestSessionHost(false);
    Vec4 center = {1, 2, 200, 1}, direction = {1, 0, 0, 0};
    recordedEffectId = 4;
    recordedTimers[4] = 1;
    auto *ice = createIceEffect(&center, &direction);
    testLegacyModel = &ice->model;
    tick();
    recordedTimers[4] = 0;
    center.x = 9;
    tick();
    auto *fragments = static_cast<IceFragments *>(taskHead->next);
    assert(fragments->update == updateIceFragments && fragments->center.x == 1);
    assert(ice->position.x == 9 && ice->life == 39 && ice->shattered);
    stageSignals = EndStage;
    tick();
    tick();
    tick();
    stageSignals = 0;
    assert(taskCount == 2 && legacyReleases == 2 && !shortEffectCount && !longEffectCount);
    testLegacyModel = nullptr;
}

void checkIce()
{
    int session = online, savedRoll = effectRoll, timer = recordedTimers[4];
    auto mask = recordedEffectMask;
    auto id = recordedEffectId;
    auto first = firstProjection, second = secondProjection;
    float unit = roll;
    firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    secondProjection = firstProjection;
    gameFlags = SplitScreen;
    roll = 0.5f;
    effectRoll = -1;
    online = 1;
    setTestSessionHost(true);
    clearRecordedEffects();
    poison();
    hostIce();
    clientIce();
    gameFlags = 0;
    recordedTimers[4] = timer;
    recordedEffectMask = mask;
    recordedEffectId = id;
    online = session;
    effectRoll = savedRoll;
    roll = unit;
    firstProjection = first;
    secondProjection = second;
}
