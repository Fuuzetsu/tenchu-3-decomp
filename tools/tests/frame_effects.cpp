#include "blood_effects.h"
#include "audio.h"
#include "controller.h"
#include "effect_playback.h"
#include "effect_render.h"
#include "stage_dust.h"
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
extern unsigned splitPacketCalls;
unsigned short regionalEffectMode;
static int host, positional, global, modelEffect;
static int displayCount, displayPlayer;
static unsigned displayFlagsSeen;
static Actor actor, target;

int randomInt() { return effectRoll; }
int isSessionHost() { return host; }
void setTestSessionHost(bool value) { host = value; }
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

static CutSpray *latestCut(int joint, int flags)
{
    auto *streams = static_cast<CutStreams *>(taskHead->next);
    auto *spray = static_cast<CutSpray *>(streams->next);
    assert(streams->update == updateCutStreams && spray->update == updateCutSpray);
    assert(streams->flags == flags && spray->flags == flags);
    assert(spray->actor == &actor && spray->model == &actor.lighting && streams->model == spray->model);
    assert(streams->joint == joint && spray->joint == joint);
    return spray;
}

static void clear();

static void directedEffects()
{
    actor.shotTarget = &target;
    actor.effectFlags = 2;
    target.playerIndex = 1;
    for (int i = 0; i < 6; ++i) {
        applyFrameEffect(&actor, 5, i);
        assert(taskCount == 2 + 2*(i+1));
        latestCut(i == 1 ? 26 : i == 5 ? 8 : 31, 1);
        assert(positional == 1 && displayCount == (i == 5 ? 5 : i + 1));
        assert(displayPlayer == 1 && displayFlagsSeen == 1);
    }
    applyFrameEffect(&actor, 8, 0);
    assert(taskCount == 16 && global == 1 && displayCount == 5);
    latestCut(31, 8);
    clear();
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
    assert(taskCount == 2 && positional == 3566);
    applyFrameEffect(&actor, 9, 10);
    assert(taskCount == 2 && global == 3566);
    actor.lighting.modelId = 0;
    applyFrameEffect(&actor, 6, 10);
    assert(latestCut(10, 0)->direction.z == 1);
    applyFrameEffect(&actor, 9, 10);
    assert(latestCut(10, 8)->direction.z == 1.6f);
    clear();
    actor.shotTarget = nullptr;
    applyFrameEffect(&actor, 6, 10);
    assert(taskCount == 2 && positional == 4);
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

static void recordedEffects()
{
    clearRecordedEffects();
    assert(!longEffectCount && !shortEffectCount && !packedItemCount && !rotatedItemCount);
    LongEffect event = {11, 5, {}};
    Vec4 p = {-10.9f, 11.9f, -32768.0f, 42};
    packEffectPosition(event.value, &p);
    unpackEffectPosition(&p, event.value);
    assert(p.x == -10 && p.y == 11 && p.z == -32768 && p.w == 1);
    for (int i = 0; i < 32; ++i) {
        assert(freeLongEffect() == &longEffects[i] && freeShortEffect() == &shortEffects[i]);
        event.option = i;
        event.value[6] = 99 + i;
        recordEffect(&event, 1);
        recordEffect(&event, 0);
        assert(shortEffects[i].option == i && shortEffects[i].value[1] == 11);
        assert(longEffects[i].option == i && longEffects[i].value[6] == 99 + i);
        assert(freeRotatedItem() == &rotatedItems[i] && freePackedItem() == &packedItems[i]);
        rotatedItems[i].model = packedItems[i].model = i;
    }
    assert(!freeLongEffect() && !freeShortEffect() && !freeRotatedItem() && !freePackedItem());
    recordEffect(&event, 1);
    recordEffect(&event, 0);
    assert(longEffectCount == 32 && shortEffectCount == 32);
    clearRecordedEffects();
    assert(!shortEffectCount && !longEffectCount && shortEffects[0].type == 255);
    assert(packedItems[31].model == 65535 && rotatedItems[31].model == 65535);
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
    assert(taskCount == 6);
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
    clearRecordedEffects();
    online = host = 1;
    applyFrameEffect(&actor, 2, 29);
    online = host = 0;
    assert(taskCount == 4 && shortEffectCount == 1 && !longEffectCount);
    assert(shortEffects[0].type == 11 && shortEffects[0].value[0] == 29 && shortEffects[0].value[2] == 100);
    auto spark = static_cast<HitSpark *>(taskHead->next);
    auto groundCloud = static_cast<GroundDust *>(spark->next);
    assert(spark->update == updateHitSpark && groundCloud->update == updateGroundDust);
    tick(1);
    assert(spark->life == 16 && groundCloud->life == 39);
    auto p = EFFECT_WORDS(0);
    assert(p[0].bits == 86 && p[85].bits == 8 && p[24].bits == 0xf7ff8850 && p[28].bits == 0xffe890);
    tick(11);
    assert(!spark->head[0].y && spark->head[1].y == 0.3f);
    auto cloud = p + EFFECT_OFFSETS(0)[1];
    assert(cloud[3].bits == 6 && cloud[22].scalar == -39 && cloud[25].bits == 0x301c1a14);
    assert(cloud[26].scalar == 64.5f/256 && cloud[27].scalar == 192.5f/256);
    for (int i = 3; i <= 40; ++i) {
        tick(i <= 17 ? 11 : 10);
        if (i == 8)
            assert(p[0].bits == 22 && !p[21].bits);
    }
    tick(0);
    tick(0);
    assert(taskCount == 2);

    currentStage = 8;
    model.modelId = 18;
    applyFrameEffect(&actor, 1, 24);
    assert(taskCount == 4);
    tick(0);
    tick(20);
    clear();
    model.modelId = 27;
    applyFrameEffect(&actor, 4, 0);
    assert(taskCount == 5);
    auto colored = static_cast<ColoredDust *>(taskHead->next);
    assert(colored->update == updateColoredDust && colored->center.x == 24 && colored->color == 0x303030);
    assert(static_cast<ColoredDust *>(colored->next)->center.x == 29);
    gameFlags = SplitScreen;
    assert(!splitPacketCalls);
    tick(60);
    assert(splitPacketCalls == 2);
    gameFlags = 0;
    assert(p[22].scalar == -135 && p[25].bits == 0x303030);
    tick(60);
    assert(p[22].scalar == -135.5f && p[25].bits == 0x0e303030);
    assert(p[26].scalar == 64.5f/256 && p[27].scalar == 32.5f/256);
    for (int i = 3; i <= 120; ++i)
        tick(i <= 60 ? 60 : 0);
    clear();
    spawnMaterialEffect(&actor, &actor.position);
    assert(taskCount == 5);
    clear();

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

void checkJointFlames();
void checkSpecialDamage();
void checkWireEffects();
void checkArrowFire();
void checkKaguraWolf();
void checkJointEffect();
void checkPuppets();
void checkSkillEffects();
void checkWrath();
void checkBloodEffects();

void checkWeaponWave();
void checkGero();
void checkFireBreath(Actor &actor, int &sound);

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
    recordedEffects();
    footprints();
    online = host = 1;
    checkJointFlames();
    checkSpecialDamage();
    checkWireEffects();
    checkArrowFire();
    checkKaguraWolf();
    checkJointEffect();
    checkPuppets();
    checkSkillEffects();
    checkWrath();
    checkBloodEffects();
    online = host = 0;
    checkFireBreath(actor, positional);
    checkWeaponWave();
    checkGero();
    actor.lighting.joints = nullptr;
}
