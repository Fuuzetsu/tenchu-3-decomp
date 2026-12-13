#include "audio.h"
#include "controller.h"
#include "effect_render.h"
#include "frame_effects.h"
#include "model_motion.h"
#include "screen.h"
#include "settings.h"
#include "stage_snow.h"
#include "view.h"
#include "wind.h"
#include <cassert>
#include <initializer_list>

extern int online, effectRoll;
unsigned short regionalEffectMode;
static int host, positional, global, ground, paleDust, sparks, darkDust, modelEffect;
static int cuts, jointIndex, cutFlags, displayCount, displayPlayer;
static unsigned displayFlagsSeen;
static Vec4 cutDirection, dustPoint;
static Actor actor, target;

int randomInt() { return effectRoll; }
int isSessionHost() { return host; }
void playActorSound(unsigned short id, CollisionBody *source)
{
    assert(source == &actor);
    positional = id;
}
int playEffect(unsigned short id, unsigned char source)
{
    assert(source == 0);
    global = id;
    return 1;
}
void createCutEffect(Actor *source, ModelLighting *model, unsigned short joint, const Vec4 *direction, short flags)
{
    assert(source == &actor && model == &actor.lighting);
    ++cuts;
    jointIndex = joint;
    cutFlags = flags;
    cutDirection = *direction;
}
void queueHealthDisplay(int mode, Actor *source, int extended, unsigned flags)
{
    assert(source == &actor && !extended);
    ++displayCount;
    displayPlayer = mode;
    displayFlagsSeen = flags;
}
void requestModelEffect(ModelLighting *model, int enable)
{
    assert(model == &actor.lighting);
    modelEffect = enable;
}
void createGroundDust(Vec4 *) { ++ground; }
void createGroundDust2(Vec4 *) { ++paleDust; }
Task *createHitSpark(Vec4 *) { ++sparks; return nullptr; }
Task *createColoredDust(Vec4 *position, unsigned color)
{
    assert(color == 0x303030);
    ++darkDust;
    dustPoint = *position;
    return nullptr;
}

static void voices()
{
    ActorType type = {};
    unsigned short bank[21 * 4];
    for (int i = 0; i < 84; ++i)
        bank[i] = 1000 + i;
    actor.type = &type;
    actor.enemyTarget = &target;
    playActorVoice(&actor, 0);
    assert(!positional && !stageActors.voiceCooldowns[0]);
    type.voices = bank;
    for (int group = 0; group < 8; ++group) {
        effectRoll = 7;
        playActorVoice(&actor, group);
        assert(stageActors.voiceCooldowns[group] == 97);
        assert(positional == 1000 + group * 4 + (group == 3 ? 1 : 3));
        positional = 0;
        playActorVoice(&actor, group);
        assert(!positional);
    }
    for (int character : {45, 46, 53, 54, 107, 108, 110, 111}) {
        type.character = character;
        bool weighted = (character >= 46 && character <= 53) || (character >= 108 && character <= 110);
        for (int roll : {30, 31, 70, 71}) {
            stageActors.voiceCooldowns[1] = 0;
            effectRoll = roll;
            playActorVoice(&actor, 1);
            int choice = weighted ? (roll > 70 ? 0 : roll > 30 ? 1 : 2) : roll % 4;
            assert(positional == 1004 + choice);
        }
    }
    type.character = 46;
    stageActors.voiceCooldowns[0] = 0;
    target.category = 4;
    playActorVoice(&actor, 0);
    assert(positional == 1002);
    target.category = 3;
    playActorVoice(&actor, 20);
    assert(positional == 1083);
    for (int category : {8999, 9000, 9200, 9201}) {
        actor.category = category;
        for (int mode = 0; mode < 3; ++mode) {
            online = mode > 0;
            host = mode == 2;
            positional = global = 0;
            playActorVoice(&actor, 8);
            bool local = category >= 9000 && category <= 9200 && !host;
            assert(positional == (local ? 0 : 1035) && global == (local ? 1035 : 0));
        }
    }
    online = host = positional = global = 0;
    bank[35] = 0xffff;
    playActorVoice(&actor, 8);
    assert(!positional && !global);
    effectRoll = -1;
    actor.type = nullptr;
}

static void directedEffects()
{
    actor.shotTarget = &target;
    actor.effectFlags = 2;
    target.playerIndex = 1;
    for (int i = 0; i < 6; ++i) {
        applyFrameEffect(&actor, 5, i);
        assert(cuts == i + 1 && cutFlags == 1);
        assert(jointIndex == (i == 1 ? 26 : i == 5 ? 8 : 31));
        assert(positional == 1 && displayCount == (i == 5 ? 5 : i + 1));
        assert(displayPlayer == 1 && displayFlagsSeen == 1);
    }
    applyFrameEffect(&actor, 8, 0);
    assert(cuts == 7 && cutFlags == 8 && global == 1 && displayCount == 5);
    for (int model : {43, 44, 54}) {
        actor.lighting.modelId = model;
        positional = global = 0;
        applyFrameEffect(&actor, 5, 5);
        applyFrameEffect(&actor, 8, 5);
        assert(!positional && !global);
    }
    target.position = {3, 4, 0, 1};
    actor.lighting.joints[10].world.rows[3] = {3, 4, 10, 1};
    applyFrameEffect(&actor, 6, 10);
    assert(cutDirection.z == 1 && jointIndex == 10 && !cutFlags && positional == 3566);
    applyFrameEffect(&actor, 9, 10);
    assert(cutDirection.z == 1 && cutFlags == 8 && global == 3566);
    actor.shotTarget = nullptr;
    actor.lighting.modelId = 0;
    int before = cuts;
    applyFrameEffect(&actor, 6, 10);
    assert(cuts == before && positional == 4);
    applyFrameEffect(&actor, 7, 17);
    assert(modelEffect == 17);
    applyFrameEffect(&actor, 10, 23);
    assert(modelEffect == 17);
}

static void tick(int count)
{
    resetEffectQueue();
    runTasks(0);
    assert(effectCount[0] == unsigned(count) && !effectCount[1]);
}

static void clear()
{
    stageSignals = EndStage;
    tick(0);
    tick(0);
    assert(taskCount == 2);
    stageSignals = 0;
}

static void footprints()
{
    currentStage = 1;
    ModelLighting &model = actor.lighting;
    model.joints[24].world.rows[3] = {24, 0, 100, 1};
    model.joints[29].world.rows[3] = {29, 0, 100, 1};
    model.cameraDistanceSquared = 1300 * 1300;
    applyFrameEffect(&actor, 1, 24);
    assert(taskCount == 2);
    model.cameraDistanceSquared -= 1;
    applyFrameEffect(&actor, 1, 24);
    assert(taskCount == 6 && !ground);
    tick(0);
    // The water and ripple tasks are outside the stage 1 pools.
    auto dust = static_cast<SnowDust *>(taskHead->next);
    auto spray = static_cast<WaterSpray *>(dust->next);
    assert(dust->update == updateSnowDust && dust->life == 39 && dust->group == 17);
    assert(spray->update == updateFineSnow && spray->life[0] == 45 && spray->tile[0] == 2);
    Wind wind = {};
    wind.velocity = {2, 0, 0, 0};
    stageWind = &wind;
    tick(7);
    stageWind = nullptr;
    auto words = EFFECT_WORDS(0);
    assert(words[18].scalar == 28 && words[25].bits == 0x50606060);
    auto sheet = words + EFFECT_OFFSETS(0)[6];
    assert(sheet[18].scalar == 24 && sheet[25].bits == 0x50202020);
    assert(sheet[26].scalar == 192.5f/256 && sheet[32].scalar == 224.0f/256);
    for (int i = 2; i <= 45; ++i)
        tick((i <= 39 ? 6 : 0) + (i < 5 ? 1 : 4));
    tick(0);
    assert(taskCount == 2);
    spawnMaterialEffect(&actor, &model.joints[24].world.rows[3]);
    assert(taskCount == 8);
    tick(0);
    tick(21);
    clear();
    gameFlags = SplitScreen;
    spawnMaterialEffect(&actor, &actor.position);
    assert(taskCount == 2);
    gameFlags = 0;

    currentStage = 2;
    model.modelId = 19;
    applyFrameEffect(&actor, 2, 29);
    assert(taskCount == 2 && ground == 1 && sparks == 1);
    currentStage = 8;
    model.modelId = 18;
    applyFrameEffect(&actor, 1, 24);
    assert(ground == 2 && paleDust == 1);
    model.modelId = 27;
    applyFrameEffect(&actor, 4, 0);
    assert(darkDust == 2 && dustPoint.x == 24);
    spawnMaterialEffect(&actor, &actor.position);
    assert(paleDust == 4);

    currentStage = 7;
    actor.viewType = 3;
    model.joints[24].world.rows[3] = {2165, 0, -6750, 1};
    applyFrameEffect(&actor, 3, 24);
    assert(taskCount == 2);
    actor.viewType = 0;
    applyFrameEffect(&actor, 3, 24);
    assert(taskCount == 3 && taskHead->next->update == updateWideRipple);
    clear();
}

void checkFrameEffects()
{
    JointPose joints[34] = {};
    actor.lighting.joints = joints;
    initTasks();
    gameFlags = stageSignals = 0;
    firstViewMatrix = firstProjection = identity;
    firstProjection.rows[0].x = firstProjection.rows[1].y = firstProjection.rows[2].z = 0.001f;
    voices();
    directedEffects();
    footprints();
    actor.lighting.joints = nullptr;
}
