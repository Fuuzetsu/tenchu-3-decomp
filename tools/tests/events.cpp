// Exercise the game's frame scripts with deterministic audio and effects.
#include "actor_events.h"
#include "audio.h"
#include "camera_control.h"
#include "character.h"
#include "controller.h"
#include "model_channel.h"
#include "results.h"
#include "screen.h"
#include "settings.h"
#include "stealth.h"
#include <cassert>

short currentStage;
unsigned short releaseLanguage;
static int sounds, lastSound, globalSound, voices, effects, breaks, poems, roll;
static int callbacks, shakes, discharges, modelEffects, negatives, hearts, xRays;
static int vibrations[2];
static Actor *speaker;
static bool online, host;
static Vec4 cutAxis, materialPoint;
static Actor actor, subject;

int randomBelow(int limit) { return roll % limit; }
int randomInt() { return roll; }
int onlineSessionActive() { return online; }
int isSessionHost() { return host; }
void playActorSound(unsigned short id, CollisionBody *) { ++sounds; lastSound = id; }
int playEffect(unsigned short id, unsigned char) { globalSound = id; return 1; }
void playActorVoice(Actor *source, int) { speaker = source; ++voices; }
void applyFrameEffect(Actor *, unsigned short, unsigned short) { ++effects; }
void breakModelApart(ModelLighting *) { ++breaks; }
void shakeCamera(int player, int index, int type, const Vec4 *source)
{
    assert(player == -1 && index == 2 && type == 3 && source == &actor.stagePosition);
    ++shakes;
}
void startJointDischarge(Actor *, float scale) { assert(scale == 7); ++discharges; }
void vibrate(int player, short small, short large, int frames)
{
    assert(small == 1 && large == 50 && frames == 9);
    ++vibrations[player];
}
void createCutEffect(Actor *target, ModelLighting *model, unsigned short joint, const Vec4 *dir, short flags)
{
    assert(target == &subject && model == &subject.lighting && joint == 7 && flags == 41);
    cutAxis = *dir;
}
void setModelEffect(ModelLighting *, short a, short b) { assert(a == 4 && b == 7); ++modelEffects; }
void startNegative(Actor *, unsigned short pause, int frames) { assert(pause == 4 && frames == 8); ++negatives; }
void stopNegative(int player) { assert(player == 1); --negatives; }
Task *createHeart(Actor *, int joint, float duration) { assert(joint == 3 && duration == 6); ++hearts; return 0; }
Task *createXRay(short type) { assert(type == 5); ++xRays; return 0; }
void jointPosition(Vec4 *out, ModelLighting *, int joint) { out->x = (float)joint; }
void spawnMaterialEffect(Actor *, const Vec4 *point) { materialPoint = *point; }
Task *createPoem() { ++poems; return 0; }
static void callback(Actor *source) { assert(source == &actor); ++callbacks; }
static void withParam(Actor *source, unsigned *param)
{
    assert(source == &actor && *param == 33);
    *param = 44;
    ++callbacks;
}

static void checkSceneScripts()
{
    extern ActorFrameEvent rikimaruAyamePositive[], rikimaruAyameNegative[];
    extern ActorFrameEvent ayameRikimaruPositive[], ayameRikimaruNegative[];
    extern ActorFrameEvent ayameTesshuPositive[], ayameTesshuNegative[];
    extern ActorFrameEvent tesshuAyamePositive[], tesshuAyameNegative[];
    extern ActorFrameEvent rikimaruTesshuPositive[], rikimaruTesshuNegative[];
    extern ActorFrameEvent tesshuRikimaruPositive[], tesshuRikimaruNegative[];
    ActorFrameEvent *tables[] = {
        rikimaruAyamePositive, rikimaruAyameNegative,
        ayameRikimaruPositive, ayameRikimaruNegative,
        ayameTesshuPositive, ayameTesshuNegative,
        tesshuAyamePositive, tesshuAyameNegative,
        rikimaruTesshuPositive, rikimaruTesshuNegative,
        tesshuRikimaruPositive, tesshuRikimaruNegative,
    };
    int events = 0;
    roll = 80;
    for (ActorFrameEvent *table : tables) {
        Actor lead = {};
        ModelChannel eyes = {}, mouth = {};
        lead.lighting.channels[Eyes] = &eyes;
        lead.lighting.channels[Mouth] = &mouth;
        for (int frame = 1; table[lead.eventIndex].frame != -1; frame += 2) {
            assert(frame <= 651);
            lead.lighting.frame = frame;
            assert(playFrameEvents(&lead, table));
        }
        events += lead.eventIndex;
        assert(!playFrameEvents(&lead, table) && !lead.eventIndex);
        assert(eyes.to == 7 && mouth.to == 1 && eyes.speed == 0.1f && mouth.speed == 0.1f);
    }
    assert(events == 247 && sounds == 176 && voices == 37 && effects == 9 && breaks == 1);
}

static void checkFootsteps()
{
    Actor player = {};
    playFootstep(&player, 0);
    assert(lastSound == 3019 && player.foot);
    playFootstep(&player, 0);
    assert(lastSound == 3833 && !player.foot);
    currentStage = 4;
    player.surface = 5;
    player.lighting.modelId = 54;
    roll = 4;
    playFootstep(&player, 2);
    assert(lastSound == 3175);
    roll = 5;
    playFootstep(&player, 2);
    assert(lastSound == 3176 && !stageActors.noiseIndex);
    currentStage = 7;
    playFootstep(&player, 0);
    assert(lastSound == 3014);
    for (int i = 0; i < 5; ++i) {
        player.stagePosition.z = (float)i;
        gameFlags = i == 4 ? Timing50Hz : 0;
        playFootstep(&player, 4);
        assert(lastSound == 3255 && stageActors.noiseActive[i % 4]);
        assert(stageActors.noiseTime[i % 4] == (i == 4 ? 4 : 5));
        assert(stageActors.noiseRangeSquared[i % 4] == 6250000.0f);
    }
    assert(stageActors.noiseIndex == 1 && stageActors.noisePosition[0].z == 4);
    player.statusFlags = 32;
    player.category = 9000;
    playFootstep(&player, 6);
    assert(globalSound == 3255 && stageActors.noiseIndex == 1);
    online = host = true;
    player.stateFlags = 2;
    playFootstep(&player, 7);
    assert(lastSound == 3014 && stageActors.noiseIndex == 1);
    currentStage = gameFlags = 0;
}

float randomUnit() { return 0.5f; }

static void checkAttacks()
{
    ActorType type = {};
    type.guardDuration = 15;
    Actor attacker = {};
    attacker.type = &type;
    attacker.guardFrame = 35;
    attacker.timer55a = 1;
    attacker.statusFlags = 2 | 4 | 0x40;
    attacker.shape = 1;
    missionStats[0].stealthGauge = 50;
    inputCodes = MultiplyFirst;
    actorSerial = 49999;
    ActorFrameEvent attack[] = {
        {2, FrameDamage, 8, 5}, {3, FrameBeginAttack, 0x100001, 0x30000},
        {3, FrameBeginGuard}, {4, FrameEndAttack}, {4, FrameEndGuard}, {-1, FrameEnd}
    };
    attacker.lighting.frame = 1;
    assert(playFrameEvents(&attacker, attack) && !attacker.eventIndex);
    attacker.lighting.frame = 3;
    assert(playFrameEvents(&attacker, attack) && attacker.eventIndex == 3);
    assert((attacker.flags & AttackActive) && (attacker.flags & GuardActive));
    assert(attacker.guardTime == 120 && !attacker.guardFrame);
    assert(!actorSerial && !attacker.serial && attacker.impactTime == 120);
    assert(attacker.damage == 270 && attacker.damageFlags == 0x500001);
    assert(attacker.lighting.renderFlags == 0x1430000);
    attacker.lighting.frame = 4;
    assert(playFrameEvents(&attacker, attack));
    assert(!(attacker.flags & (AttackActive | GuardActive)) && !attacker.shape);
    assert(attacker.damageFlags == 0x400001 && attacker.lighting.renderFlags == 0x5030000);
    attacker.flags |= AnimationBlending;
    assert(!playFrameEvents(&attacker, attack) && !attacker.eventIndex);
    attacker = {};
    currentStage = 9;
    rikimaruStage9Phase = 4;
    missionStats[0].character = Rikimaru;
    inputCodes = MultiplySecond | BoostDamage;
    attacker.playerIndex = 1;
    beginAttack(&attacker, 2, 0, 1, 1);
    assert(attacker.damage == 2050 && attacker.serial == 1);
    attacker.playerIndex = 2;
    beginAttack(&attacker, 2, 0, 1, 1);
    assert(attacker.damage == 2 && attacker.serial == 2);
    currentStage = inputCodes = 0;
}

static void fire(unsigned short type, unsigned value = 0, unsigned param = 0)
{
    ActorFrameEvent events[] = {{2, type, value, param}, {-1, FrameEnd}};
    actor.lighting.frame = 2;
    assert(playFrameEvents(&actor, events) && actor.eventIndex == 1);
    assert(!playFrameEvents(&actor, events) && !actor.eventIndex);
    if (type == FrameParamCallback)
        assert(events[0].param == 44);
}

static void checkChannels()
{
    ModelLighting *model = &actor.lighting;
    assert(!blendModelChannel(model, Eyes, 7, 5));
    playModelChannel(model, Mouth, 0, 1);
    ModelChannel eyes = {}, mouth = {}, right = {}, left = {};
    model->channels[Eyes] = &eyes;
    model->channels[Mouth] = &mouth;
    model->channels[RightHand] = &right;
    model->channels[LeftHand] = &left;
    fire(FramePlayEyes, 0, 1);
    fire(FramePlayMouth, 2);
    fire(FrameBlendRightHand, 3);
    fire(FrameBlendLeftHand, 4, 2);
    assert(right.to == 3 && right.weight == 1 && right.speed == 0);
    assert(left.to == 4 && !updateModelChannel(&left) && left.weight == 0.5f);
    assert(!updateModelChannel(&left) && updateModelChannel(&left) && left.weight == 1);
    assert(eyes.flags == (ChannelOption | ChannelPlaying) && mouth.flags == ChannelPlaying);
    for (int i = 0; i < 11; ++i)
        updateModelChannel(&eyes);
    assert(eyes.commandIndex == 1 && eyes.from == 0 && eyes.to == 1 && eyes.weight == 1);
    updateModelChannel(&eyes);
    assert(eyes.commandIndex == 2 && eyes.from == 1 && eyes.to == 0 && eyes.weight == 0.1f);
    for (int i = 0; i < 132; ++i)
        updateModelChannel(&eyes);
    assert(!eyes.commandIndex && !eyes.delay);
    for (int i = 0; i < 62; ++i)
        updateModelChannel(&mouth);
    assert(mouth.flags & ChannelEnded);
    assert(mouth.commandIndex == 1 && !advanceChannelSequence(&mouth));
    eyes.flags |= ChannelReset;
    assert(!advanceChannelSequence(&eyes) && eyes.delay == 10 && (eyes.flags & ChannelReturning));
    for (int i = 0; i < 10; ++i)
        assert(!advanceChannelSequence(&eyes));
    assert(advanceChannelSequence(&eyes) && eyes.flags == ChannelEnded);
    playModelChannel(model, Mouth, 3, 0);
    mouth.flags |= ChannelTimed;
    assert(!advanceChannelSequence(&mouth) && mouth.to == 6 && mouth.timeLeft == -1);
    assert(advanceChannelSequence(&mouth) && mouth.to == 6 && mouth.speed == 0.25f);
    for (ModelChannel *&channel : model->channels)
        channel = 0;
}

static void checkOtherEvents()
{
    actor.playerIndex = 1;
    actor.lighting.modelId = 54;
    roll = 6;
    fire(FrameRandomSound, 0);
    assert(lastSound == 3565);
    fire(FrameRandomSound, 1);
    assert(lastSound == 62);
    fire(FrameModelSound, 3);
    assert(lastSound == 3566);
    fire(FrameChooseSound, 8, 9);
    assert(lastSound == 9);
    actor.category = 9200;
    fire(FrameSound, 52);
    assert(globalSound == 52);
    fire(FrameRandomSound);
    assert(globalSound == 5);
    actor.category = 0;
    fire(FrameFootstep);
    assert(lastSound == 3019);
    fire(FrameGlobalSound, 33);
    assert(globalSound == 33);
    fire(FrameBreakApart);
    assert(breaks == 1);
    fire(FrameVisibility, 0, 1);
    assert(actor.lighting.renderFlags == 0x300000);
    fire(FrameVisibility, 1);
    assert(!actor.lighting.renderFlags);

    assert((unsigned long)callback <= 0xffffffff && (unsigned long)withParam <= 0xffffffff);
    fire(FrameCallback, (unsigned long)callback);
    fire(FrameParamCallback, (unsigned long)withParam, 33);
    assert(callbacks == 2);
    fire(FrameShake, 2, 3);
    fire(FrameJointEffect, 7);
    assert(shakes == 1 && discharges == 1);
    fire(FrameVibrate, 50, 9);
    fire(FrameSubjectVibrate, 50, 9);
    fire(FrameOriginalVibrate, 50, 9);
    assert(!vibrations[0] && vibrations[1] == 1);
    actor.original = actor.shotSubject = actor.shotTarget = &subject;
    actor.partner = &subject;
    subject.partner = &actor;
    fire(FrameUnpair);
    assert(!actor.partner && !subject.partner);
    fire(FrameSubjectVibrate, 50, 9);
    fire(FrameOriginalVibrate, 50, 9);
    assert(vibrations[0] == 2);
    fire(FrameSubjectVoice, 8);
    assert(speaker == &subject);
    ActorAttachment attachment = {};
    attachment.id = 6;
    subject.attachment = &attachment;
    playerActors[0] = &subject;
    subject.health = healthAfterChange[0] = 60;
    fire(FrameHealTarget, 16);
    assert(subject.health == 70);

    actor.position = {12, 4, 9, 1};
    subject.position = {2, 6, 4, 1};
    Vec4 axes[] = {{10, -2, 5, 0}, {0, -1, 0, 1}, {-1, 0, 0, 1},
                   {1, 0, 0, 1}, {0, 0, -1, 1}, {0, 0, 1, 1}};
    for (unsigned i = 0; i < 6; ++i) {
        fire(FrameCutEffect, 7, (i << 16) | 41);
        assert(cutAxis.x == axes[i].x && cutAxis.y == axes[i].y);
        assert(cutAxis.z == axes[i].z && cutAxis.w == axes[i].w);
    }
    fire(FrameMaterialEffect, 999);
    assert(materialPoint.x == 12);
    fire(FrameMaterialEffect, 3);
    assert(materialPoint.x == 3 && materialPoint.w == 1);
    fire(FrameModelEffect, 4, 7);
    actor.lighting.modelId = 16;
    fire(FrameModelEffect, 4, 7);
    assert(modelEffects == 1);
    fire(FrameNegative, 4, 8);
    assert(negatives == 1);
    fire(FrameStopNegative);
    fire(FrameHeart, 3, 6);
    fire(FrameXRay, 5);
    assert(!negatives && hearts == 1 && xRays == 1);
    fire(FrameCamera, 3, 7);
    assert(actor.cameraMode == 3 && actor.shotId == 7);
    fire(FrameEnterEvent);
    fire(FrameSetFlags, ActorReady);
    fire(FrameSetState, 0x80);
    fire(FrameChange);
    assert(actor.flags == (ActorInEvent | ActorReady) && actor.stateFlags == 0x80);
    assert(actor.changeFlags & 0x20);
    fire(FrameLeaveEvent);
    fire(FrameClearFlags, ActorReady);
    fire(FrameClearState, 0x80);
    assert(!actor.flags && !actor.stateFlags);
    releaseLanguage = 1;
    fire(FramePoem);
    releaseLanguage = 0;
    gameFlags = SplitScreen;
    fire(FramePoem);
    gameFlags = 0;
    fire(FramePoem);
    assert(poems == 1);
}

int main()
{
    checkSceneScripts();
    checkFootsteps();
    checkAttacks();
    checkChannels();
    checkOtherEvents();
}
