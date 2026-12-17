#include "em15_actions.h"
#include "em22_actions.h"
#include "hit_action.h"
#include "em12_actions.h"
#include "em09_actions.h"
#include "em08_actions.h"
#include "bs05_actions.h"
#include "em04_actions.h"
#include "bs01_actions.h"
#include "bs16_actions.h"
#include "bs00_actions.h"
#include "bs22_actions.h"
#include "bs21_actions.h"
#include "bs13_actions.h"
#include "duel.h"
#include "attack_selection.h"
#include "bs11_actions.h"
#include "replay_effects.h"
#include "grab_action.h"
#include "camera_control.h"

unsigned inputCodes;
static int shakes, defeatVoices;
static float grabDamage;
static int hitVoice, vibrationMask;
static Actor *drainSource;
static bool bs02CaptureActive, holdCutActive;
static int captureCuts;
static int holdJoint = 10;
static bool surviveGrab, bs11Pair, duelPair, captureFinish;
void vibrate(int slot, short low, short high, int frames)
{
    if (drainSource) {
        assert(slot == first.playerIndex && low == 1 && high == 100 && frames == 5);
    } else if (duelPair) {
        assert(slot == 1 && low == 1 && high == 100 && frames == 3);
    } else if (bs11Pair) {
        assert(slot == 1 && low == 1);
        assert((high == 60 && frames == 5) || (high == 110 && frames == 15));
    } else {
        assert((slot == 0 || slot == 1) && high == 100);
        assert((low == 0 && frames == 18) || (low == 1 && frames == 30));
    }
    vibrationMask |= 1 << slot;
}
void shakeCamera(int player, int index, int type, const Vec4 *point)
{
    if (bs02CaptureActive) {
        assert(player == -1 && !index && !type && point == &::player.stagePosition);
        ++shakes;
        return;
    }
    if (duelPair || captureFinish) {
        assert(player == -1 && index == 2 && type == 0);
        assert(point == (captureFinish ? &::player.stagePosition : &first.stagePosition));
        ++shakes;
        return;
    }
    if (bs11Pair) {
        assert(player == -1 && type == 0);
        assert(point == &::player.stagePosition || point == &first.stagePosition);
        assert(index == (point == &first.stagePosition || shakes ? 2 : 0));
        ++shakes;
        return;
    }
    assert(player == -1 && index == 1 && type == 0);
    assert(point == &first.lighting.position || point == &first.stagePosition || point == &::player.lighting.position);
    ++shakes;
}
void playActorVoice(Actor *actor, int voice)
{
    if (bs02CaptureActive) {
        assert(actor == &player && (voice == 21 || voice == 24));
        hitVoice = voice;
    } else if (voice == 12)
        ++defeatVoices;
    else if (voice == 8 || voice == 9 || (actor == &player && (voice == 10 || voice == 11 || voice == 19)))
        hitVoice = voice;
    else
        assert(actor == &first && voice == 10);
}
int damageActor(Actor *target, float amount, CollisionBody *source)
{
    assert(target == &first && source == (drainSource ? drainSource : &player));
    grabDamage += amount;
    return !surviveGrab;
}
int damageActor(Actor *target, float amount, CollisionBody *source, unsigned flags)
{
    if (flags == 16) {
        assert(amount == 2000 && source == &player && target->action == 53);
        target->previousHealth = target->health;
        target->health -= amount;
        return target->health < 1;
    }
    if (flags == 48) {
        assert(amount == 5 && source == (target->action == 91 ? target->effectSource : nullptr));
        target->health -= amount;
        return target->health < 1;
    }
    assert(!flags);
    return damageActor(target, amount, source);
}

static void grabPair(ActorAction holder, ActorAction held, bool pal = false, bool versus = false)
{
    reset();
    if (pal)
        gameFlags |= Timing50Hz;
    if (versus) {
        first.playerIndex = 1;
        first.category = 2;
        playerActors[1] = &first;
    }
    shakes = 0;
    first.knockdownTime = -1;
    grabDamage = 0;
    actions[73] = active;
    actions[76] = holder;
    actions[77] = held;
    player.buttons = ButtonB;
    assert(tryGrabActor(&player) && player.grabPartner == &first);
    player.updateAction(&player);
    first.updateAction(&first);
    assert(first.phase == 1 && player.phase == 1);
}

static void grabActions()
{
    animations[197].bank = 3;
    animations[197].offset = 7;
    grabPair(rikimaruGrabAction, rikimaruHeldAction);
    assert(first.partner == &player && first.animation == 193 && player.grabTimer == 120);
    player.flags |= AnimationEnded;
    player.updateAction(&player);
    first.updateAction(&first);
    assert(player.animation == 191 && first.animation == 195);
    player.stickSpeed = 1;
    player.stickHeading = 0.1f;
    player.updateAction(&player);
    assert(player.phase == 3 && std::fabs(player.lighting.rotation.y - 0.08726647f) < 0.0001f);
    player.updateAction(&player);
    first.updateAction(&first);
    assert(first.phase == 4 && first.animation == 199);
    player.buttons = 0;
    player.updateAction(&player);
    first.updateAction(&first);
    assert(first.phase == 5 && first.animation == 194 && player.movement.z < -1.3f);
    assert(player.cameraMode == 49 && first.shotId == 7);
    player.lighting.frame = 32;
    player.updateAction(&player);
    assert(player.partner == &first);
    player.lighting.frame = 33;
    player.updateAction(&player);
    first.updateAction(&first);
    assert(!player.partner && lastSound == 48 && player.phase == 6);
    assert(first.flags & AttackActive);
    assert(first.damage == 5 && first.damageFlags == 0x860082 && first.impactTime == 40);
    first.flags |= AnimationEnded;
    first.updateAction(&first);
    assert(first.phase == 7 && first.postAction == stepThrownActor);
    first.postAction(&first);
    assert(std::fabs(first.dropSpeed - 7.9f) < 0.001f && !first.speedDecay);
    first.flags |= ActorLanded;
    first.landingPosition = {17, 25, 30, 1};
    first.updateAction(&first);
    assert(shakes == 1 && healthCalls == 1 && grabDamage == 10 && lastSound == 8);
    assert(!(first.flags & AttackActive) && first.phase == 8 && first.animation == 197);
    assert(first.stagePosition.x == 17 && first.stagePosition.z == 30 && first.lighting.position.y == 25);
    first.flags |= AnimationEnded;
    first.updateAction(&first);
    assert(first.phase == 10 && first.animation == 41 && first.phaseFrame == 1 && first.grabTimer == 119);

    grabPair(rikimaruGrabAction, rikimaruHeldAction, true);
    assert(player.grabTimer == 100);
    player.flags |= AnimationEnded;
    player.updateAction(&player);
    first.updateAction(&first);
    player.grabTimer = 0;
    player.updateAction(&player);
    first.updateAction(&first);
    assert(!first.partner && player.animation == 183 && first.phase == 12);
    first.updateAction(&first);
    assert(first.action == 73 && player.damageFlags == 0x8f0002);

    for (bool pal : {false, true}) {
        for (bool versus : {false, true}) {
            grabPair(ayameGrabAction, ayameHeldAction, pal, versus);
            player.updateAction(&player);
            assert(player.partner == &first && player.animation == 189 && first.animation == 191);
            first.lighting.frame = 53;
            first.updateAction(&first);
            assert(!shakes && !grabDamage);
            first.lighting.frame = 54;
            first.updateAction(&first);
            assert(shakes == 1 && grabDamage == 10 && healthCalls == !versus);
            player.lighting.frame = 56;
            player.updateAction(&player);
            assert(!first.partner && player.phase == 3);
            first.flags |= ActorLanded | AnimationEnded;
            first.updateAction(&first);
            assert(first.phase == 3 && first.animation == 43 && first.impact.getUpAnimation == 44);
            assert(first.knockdownTime == (versus ? (pal ? 41 : 60) : (pal ? 83 : 120)));
            first.updateAction(&first);
            assert(first.phaseFrame == 1 && first.knockdownTime == -1);
            assert(first.grabTimer == (versus ? (pal ? 40 : 59) : (pal ? 82 : 119)));
        }
    }

    for (int power : {0, 1}) {
        grabPair(tesshuGrabAction, tesshuHeldAction);
        player.updateAction(&player);
        first.updateAction(&first);
        assert(player.partner == &first && first.animation == 190);
        first.enrageTime = power;
        first.flags |= AnimationEnded;
        first.updateAction(&first);
        assert(first.action == 73 && shakes == 1 && grabDamage == (power ? 31.25f : 25));
        assert(player.damageFlags == (power ? 0xe20003u : 0xa20003u));
    }
}

static int throwWires, nakSparks, gunFlashes, landings;
Task *createNakSpark(ModelLighting *model)
{
    assert(model == &player.lighting);
    ++nakSparks;
    return nullptr;
}
void createGunFire(ModelLighting *model, Vec4 *axis)
{
    assert(model == &player.lighting && axis->z == -1 && !axis->x && !axis->y && !axis->w);
    ++gunFlashes;
}
void spawnMaterialEffect(Actor *actor, const Vec4 *position)
{
    assert(actor == &first && position == &first.position);
    ++landings;
}

static void bossGrabs()
{
    ActorFrameEvent events[] = {{0, FrameVoice}, {0, FrameShake}};
    ActorFrameEvent *lists[16] = {};
    lists[12] = events;
    lists[15] = events + 1;
    ActorAttachment weapon = {};
    for (int release : {0, 149, 150}) {
        reset();
        player.type->eventLists = lists;
        player.grabPartner = player.shotSubject = &first;
        actions[77] = selectBs18Held;
        beginGrabbedAction(&first, &player);
        player.action = 76;
        player.attachment = &weapon;
        actions[81] = active;
        grabDamage = shakes = 0;
        bs18Grab(&player);
        assert(player.animation == 189 && lastEvent == FrameVoice);
        first.updateAction(&first);
        assert(first.updateAction == bs18Held);
        first.updateAction(&first);
        assert(first.partner == &player && first.shotId == 27 && first.cameraMode == 49);
        assert(first.animation == 190 && first.phase == 2);
        if (!release) {
            first.flags |= AnimationEnded;
            first.updateAction(&first);
            assert(grabDamage == 25 && gunFlashes == 1 && shakes == 1 && first.action == 81);
        } else {
            player.action = 3;
            first.updateAction(&first);
            assert(first.phase == 13);
            first.updateAction(&first);
            assert(first.action == 3 && !grabDamage);
        }
        player.lighting.frame = release;
        bs18Grab(&player);
        if (release == 150) {
            assert(player.phase == 50);
            player.flags |= AnimationEnded;
            bs18Grab(&player);
        }
        assert(player.phase == 100);
        bs18Grab(&player);
        assert(player.action == 3 && !(player.combatFlags & 0x30040));
    }

    for (int id : {17, 21}) {
        reset();
        player.grabPartner = player.shotSubject = &first;
        actions[77] = selectBs18Held;
        beginGrabbedAction(&first, &player);
        player.attachment = &weapon;
        weapon.id = id;
        player.action = 76;
        surviveGrab = id == 17;
        first.playerIndex = 1;
        first.statusFlags = 1;
        grabDamage = shakes = vibrationMask = 0;
        standardEnemyGrab(&player);
        first.updateAction(&first);
        assert(first.updateAction == standardEnemyHeld);
        first.updateAction(&first);
        assert(first.partner == &player && first.phase == 2);
        for (int frame : {17, 18, 37, 38, 41, 42}) {
            first.lighting.frame = frame;
            first.updateAction(&first);
            assert(bool(first.partner) == (frame < 38));
            assert(grabDamage == (frame == 42 ? 10.5f : 0));
        }
        assert(shakes == 1 && vibrationMask == 2);
        if (surviveGrab) {
            first.flags |= ActorLanded | AnimationEnded;
            first.updateAction(&first);
            assert(first.action == 3 && !first.phase);
        } else {
            assert(first.action == 23);
        }
        player.flags |= AnimationEnded;
        standardEnemyGrab(&player);
        assert(player.action == 3);
    }
    surviveGrab = false;
    reset();
    first.sharedAnimations = player.animations;
    player.shotSubject = &first;
    player.type->eventLists = lists;
    first.shotTarget = &player;
    bs18WireThrow(&player);
    bs18WireVictim(&first);
    bs18WireVictim(&first);
    assert(player.animation == 87 && nakSparks == 1 && first.animation == 88 && first.shotId == 26);
    first.flags |= AnimationEnded;
    bs18WireVictim(&first);
    assert(first.phase == 3 && first.cameraMode == 49 && !throwWires);
    first.flags |= ActorLanded;
    bs18WireVictim(&first);
    assert(first.animation == 89 && first.phase == 4 && throwWires == 1);
    player.flags |= AnimationEnded;
    bs18WireThrow(&player);
    assert(player.action == 3 && !first.cameraMode);
    first.flags |= AnimationEnded;
    bs18WireVictim(&first);
    assert(first.phase == 5 && first.animation == 43 && first.enemyDelay == 120);
    assert(first.impact.getUpAnimation == 44 && landings == 1);
}

static void bs11Grabs()
{
    ActorFrameEvent event = {0, FrameVoice};
    ActorFrameEvent *lists[15] = {};
    lists[13] = lists[14] = &event;
    bs11Pair = true;
    for (bool escaped : {true, false}) {
        reset();
        player.type->eventLists = lists;
        player.grabPartner = player.shotSubject = &first;
        player.action = 76;
        first.playerIndex = 1;
        first.knockdownTime = -1;
        actions[73] = active;
        actions[77] = bs11Held;
        beginGrabbedAction(&first, &player);
        grabDamage = landings = shakes = vibrationMask = 0;
        bs11Grab(&player);
        bs11Held(&first);
        bs11Held(&first);
        assert(first.partner == &player && player.shotTarget == &first && player.shotSubject == &player);
        assert(first.animation == 190 && player.animation == 189);
        if (escaped) {
            player.action = 3;
            bs11Held(&first);
            assert(first.phase == 13);
            bs11Held(&first);
            assert(first.action == 73 && player.damageFlags == 0x8f0002 && !grabDamage);
            continue;
        }
        for (int frame : {45, 46, 47, 151, 152, 153}) {
            player.lighting.frame = first.lighting.frame = frame;
            bs11Grab(&player);
            bs11Held(&first);
            assert(grabDamage == (frame < 46 ? 0 : frame < 152 ? 10 : 30));
            assert(landings == (frame == 153 ? 2 : 1));
        }
        assert(shakes == 2 && vibrationMask == 2 && player.phase == 2);
        player.flags |= AnimationEnded;
        first.flags |= AnimationEnded;
        bs11Held(&first);
        assert(!first.partner && first.phase == 3);
        bs11Grab(&player);
        assert(player.action == 3 && !(player.combatFlags & 0x30040));
        bs11Held(&first);
        bs11Held(&first);
        assert(first.phase == 7 && first.animation == 41 && first.impact.getUpAnimation == 42);
    }

    reset();
    player.shotSubject = &first;
    first.shotTarget = &player;
    player.type->eventLists = lists;
    first.sharedAnimations = player.animations;
    shakes = 0;
    grabDamage = 0;
    bs11Throw(&player);
    bs11Thrown(&first);
    bs11Thrown(&first);
    assert(first.partner == &player && first.shotId == 33 && first.animation == 86);
    player.flags |= AnimationEnded;
    bs11Throw(&player);
    assert(!player.partner && player.action == 3);
    first.flags |= AnimationEnded;
    bs11Thrown(&first);
    assert(first.phase == 3 && !first.cameraMode && first.animation == 87);
    first.flags |= ActorLanded | AnimationEnded;
    first.landingPosition.y = 26;
    bs11Thrown(&first);
    assert(first.animation == 88 && first.lighting.position.y == 26 && grabDamage == 30 && shakes == 1);
    first.flags |= AnimationEnded;
    bs11Thrown(&first);
    assert(first.animation == 41 && first.knockdownTime == 120);
    bs11Thrown(&first);
    assert(first.phaseFrame == 1 && first.enemyDelay == 119);
    bs11Pair = false;
}

static void duelGrabs()
{
    duelPair = true;
    animations[195].bank = 3;
    animations[195].offset = 7;
    grabPair(pl20Grab, pl20Held);
    assert(first.partner == &player && first.animation == 192);
    player.flags |= AnimationEnded;
    player.updateAction(&player);
    first.updateAction(&first);
    assert(first.animation == 193 && player.animation == 190);
    player.updateAction(&player);
    first.updateAction(&first);
    assert(!first.partner && first.animation == 194 && player.animation == 191);
    first.updateAction(&first);
    first.flags |= AnimationEnded;
    first.updateAction(&first);
    assert(first.phase == 5 && first.postAction == stepThrownActor);
    first.postAction(&first);
    assert(std::fabs(first.dropSpeed - 7.9f) < 0.0001f);
    first.flags |= ActorLanded;
    first.landingPosition = {7, 11, 13, 1};
    first.updateAction(&first);
    assert(first.phase == 6 && first.animation == 195 && grabDamage == 10);
    assert(first.stagePosition.x == 7 && first.lighting.position.y == 11 && first.stagePosition.z == 13);
    assert(shakes == 1 && healthCalls == 1 && first.postAction == idleActor);
    first.flags |= AnimationEnded;
    first.updateAction(&first);
    assert(first.phase == 7 && first.animation == 41);
    player.flags |= AnimationEnded;
    player.updateAction(&player);
    assert(player.action == 3 && !(player.combatFlags & 0x30040));

    grabPair(pl20Grab, pl20Held);
    player.action = 3;
    first.updateAction(&first);
    assert(first.phase == 13);
    first.updateAction(&first);
    assert(first.action == 73 && player.damageFlags == 0x8f0002);

    for (bool ended : {true, false}) {
        grabPair(pl20Grab, pl20Held);
        first.action = 3;
        if (ended)
            player.flags |= AnimationEnded;
        player.updateAction(&player);
        assert(player.phase == (ended ? 101 : 100));
        player.updateAction(&player);
        assert(ended ? player.phase == 101 : player.action == 3);
    }
    duelPair = false;
}

static int armSparks;
Task *createArmSpark(ModelLighting *source, ModelLighting *target)
{
    assert(source == &player.lighting && target == &first.lighting);
    ++armSparks;
    return nullptr;
}

static void sharedGrabs()
{
    for (bool bs19 : {false, true}) {
        for (int mode : {0, 1, 2}) {
            grabPair(bs19 ? bs19Grab : bs13Grab, bs19 ? bs19Held : bs13Held, false, mode != 0);
            online = mode == 2;
            first.updateAction(&first);
            assert(first.partner == &player && first.animation == 190);
            for (int frame : {56, 57}) {
                player.lighting.frame = frame;
                player.updateAction(&player);
                assert(player.phase == (frame == 57 ? 2 : 1));
            }
            player.lighting.position.x += 30;
            first.lighting.frame = 69;
            first.updateAction(&first);
            assert(first.phase == 2 && (first.lighting.position.x == player.lighting.position.x) == bs19);
            first.lighting.frame = 70;
            first.updateAction(&first);
            assert(first.phase == 3 && !player.partner && !first.partner);
            landings = healthCalls = 0;
            first.flags |= ActorLanded | AnimationEnded;
            first.updateAction(&first);
            assert(first.phase == 4 && first.animation == 199 && grabDamage == (bs19 ? 20 : 15));
            assert(healthCalls == (!mode || (bs19 && online)) && landings == !bs19);
            first.flags |= ActorLanded | AnimationEnded;
            first.updateAction(&first);
            assert(first.phase == 5 && first.animation == 43 && first.impact.getUpAnimation == 44);
            player.flags |= AnimationEnded;
            player.updateAction(&player);
            assert(player.action == 3 && !(player.combatFlags & 0x30040));
        }
    }

    ActorFrameEvent event = {0, FrameVoice};
    ActorFrameEvent *lists[16] = {};
    lists[15] = &event;
    for (int frame : {320, 321}) {
        armSparks = 0;
        reset();
        player.type->eventLists = lists;
        player.shotSubject = &first;
        first.shotTarget = &player;
        first.sharedAnimations = player.animations;
        player.action = 38;
        first.action = 39;
        bs19ArmCapture(&player);
        bs19ArmVictim(&first);
        bs19ArmVictim(&first);
        assert(first.animation == 192 && first.cameraMode == 49 && first.shotId == 44);
        player.lighting.frame = 75;
        bs19ArmCapture(&player);
        assert(armSparks == 1);
        first.actorSerial = 7;
        first.flags |= AnimationEnded;
        bs19ArmVictim(&first);
        assert(first.action == 85 && first.impact.reaction == 1 && !first.actorSerial);
        player.lighting.frame = frame;
        bs19ArmCapture(&player);
        assert(player.phase == (frame == 320 ? 100 : 1));
        player.flags |= AnimationEnded;
        bs19ArmCapture(&player);
        assert(player.action == 3 && !player.partner);
    }
}

static int captureFlashes;

static void bs21Captures()
{
    ActorAttachment weapon = {};
    for (int id : {15, 17, 21}) {
        reset();
        player.attachment = &weapon;
        weapon.id = id;
        player.grabPartner = player.shotSubject = &first;
        actions[77] = selectBs21Held;
        beginGrabbedAction(&first, &player);
        first.updateAction(&first);
        if (id != 15) {
            assert(first.updateAction == standardEnemyHeld);
            continue;
        }
        assert(first.updateAction == bs21Held && first.phase == 1);
        bs21Grab(&player);
        bs21Held(&first);
        assert(player.partner == &first && first.animation == 190);
        hitVoice = 0;
        for (int frame : {1, 2}) {
            player.lighting.frame = frame;
            bs21Grab(&player);
            assert(hitVoice == (frame == 1 ? 0 : 19));
        }
        sounds = 0;
        for (int frame : {12, 13, 99, 100}) {
            first.lighting.frame = frame;
            bs21Held(&first);
            assert(bool(first.partner) == (frame < 100));
            assert(sounds == (frame >= 13));
            if (sounds)
                assert(lastSound == 33);
        }
        first.flags |= ActorLanded | AnimationEnded;
        player.flags |= AnimationEnded;
        bs21Held(&first);
        bs21Grab(&player);
        assert(first.action == 3 && player.action == 3 && !(player.combatFlags & 0x30040));
    }
    ActorFrameEvent event = {0, FrameVoice};
    ActorFrameEvent *lists[16] = {};
    lists[15] = &event;
    for (int interrupted : {0, 1, 2}) {
        reset();
        player.type->eventLists = lists;
        player.shotSubject = &first;
        first.shotTarget = first.grabPartner = &player;
        first.sharedAnimations = player.animations;
        player.action = 38;
        first.action = 39;
        bs21Capture(&player);
        bs21CaptureVictim(&first);
        bs21CaptureVictim(&first);
        assert(first.animation == 194 && first.cameraMode == 49 && first.shotId == 53);
        captureFlashes = 0;
        for (int frame : {6, 7, 8}) {
            player.lighting.frame = frame;
            bs21Capture(&player);
            assert(captureFlashes == (frame >= 7));
        }
        if (interrupted == 1) {
            first.action = 3;
            bs21Capture(&player);
            assert(player.phase == 100);
            bs21Capture(&player);
            assert(player.animation == 5 && player.phase == 101);
        } else {
            player.lighting.frame = first.lighting.frame = 349;
            landings = 0;
            if (interrupted == 2)
                player.action = 3;
            bs21CaptureVictim(&first);
            assert(!landings);
            if (interrupted == 2) {
                assert(first.phase == 100);
                actions[73] = active;
                bs21CaptureVictim(&first);
                assert(first.action == 73 && player.damageFlags == 0x8f0002);
                continue;
            }
            assert(first.phase == 2);
            player.lighting.frame = first.lighting.frame = 350;
            first.flags |= AnimationEnded;
            bs21CaptureVictim(&first);
            assert(landings == 1 && first.phase == 4 && first.animation == 41);
            assert(first.impact.getUpAnimation == 42 && first.enemyDelay == 59);
        }
        player.flags |= AnimationEnded;
        bs21Capture(&player);
        assert(player.action == 3 && !(player.combatFlags & 0x30040));
        if (!interrupted)
            assert(!player.partner);
    }
}

static void bs22Throws()
{
    for (bool pal : {false, true}) {
        for (int mode : {0, 1, 2}) {
            grabPair(bs22Grab, bs22Held, pal, mode != 0);
            online = mode == 2;
            bs22Grab(&player);
            assert(first.partner == &player && first.animation == 190 && first.shotId == 54);
            for (int frame : {71, 72, 73}) {
                first.lighting.frame = player.lighting.frame = frame;
                bs22Grab(&player);
                bs22Held(&first);
                assert(bool(first.partner) == (frame < 72));
                assert(grabDamage == (frame < 72 ? 0 : 15));
                assert(healthCalls == (frame >= 72 && (!mode || online)));
            }
            first.flags |= AnimationEnded;
            bs22Held(&first);
            assert(shakes == 1 && first.phase == 3 && first.animation == 41);
            assert(first.knockdownTime == (mode ? (pal ? 41 : 60) : (pal ? 83 : 120)));
            player.flags |= AnimationEnded;
            bs22Grab(&player);
            assert(player.action == 3 && !(player.combatFlags & 64));
        }
    }
    for (bool released : {false, true}) {
        grabPair(bs22Grab, bs22Held);
        bs22Grab(&player);
        if (released) {
            player.action = 3;
            bs22Held(&first);
            assert(first.phase == 13);
            bs22Held(&first);
            assert(first.action == 3 && !grabDamage);
        } else {
            first.action = 3;
            bs22Grab(&player);
            assert(player.phase == 4);
            bs22Grab(&player);
            assert(player.action == 3 && !grabDamage);
        }
    }
}

static void bs00Throw()
{
    grabPair(bs00Grab, bs00Held);
    player.type->eventLists = bs00Events;
    bs00Grab(&player);
    bs00Held(&first);
    assert(first.animation == 190 && first.partner == &player);
    for (int frame : {67, 68, 69, 222, 223, 224}) {
        first.lighting.frame = frame;
        bs00Held(&first);
        assert(grabDamage == (frame < 68 ? 0 : frame < 223 ? 10 : 20));
    }
    first.flags |= AnimationEnded;
    bs00Held(&first);
    assert(first.phase == 4 && first.animation == 43 && first.enemyDelay == 19);
    player.flags |= AnimationEnded;
    bs00Grab(&player);
    assert(!player.partner && player.action == 3 && !(player.combatFlags & 0x30040));
}

static void slidingBossGrabs()
{
    grabPair(bs16Grab, bs16Held);
    player.type->eventLists = bs16Events;
    bs16Grab(&player);
    bs16Held(&first);
    assert(first.animation == 190 && first.partner == &player);
    for (int frame = 86; frame <= 116; ++frame) {
        float before = grabDamage;
        first.lighting.frame = frame;
        bs16Held(&first);
        bool hit = frame >= 88 && frame <= 114 && !(frame & 1);
        assert(grabDamage == before + (hit ? 2 : 0));
    }
    assert(grabDamage == 28);
    first.damageFlags = player.damageFlags = ~0u;
    first.flags |= AnimationEnded;
    bs16Held(&first);
    assert(first.action == 81 && !first.damageFlags && !player.damageFlags);
    player.flags |= AnimationEnded;
    bs16Grab(&player);
    assert(!player.partner && player.action == 3);

    assert(bs17Events[14] == bs17Events[13] + 3);
    for (bool pal : {false, true}) {
        grabPair(bs17Grab, bs17Held, pal);
        player.type->eventLists = bs17Events;
        bs17Held(&first);
        assert(first.partner && first.animation == 196 && first.shotId == 40);
        player.flags |= AnimationEnded;
        first.flags |= AnimationEnded;
        bs17Held(&first);
        assert(first.phase == 3 && first.animation == 197);
        for (int tick = 0; tick < (pal ? 50 : 60); ++tick) {
            bs17Grab(&player);
            bs17Held(&first);
            assert(grabDamage == (tick < 30 ? 10 : 20));
            if (player.phase < 3)
                assert(first.phase == 3);
        }
        assert(first.phase == 4 && player.animation == 195);
        first.flags |= AnimationEnded;
        bs17Held(&first);
        assert(first.animation == 198);
        landings = 0;
        first.lighting.frame = 39;
        bs17Held(&first);
        assert(landings == 1);
        first.lighting.frame = 40;
        first.flags |= AnimationEnded;
        player.flags |= AnimationEnded;
        bs17Held(&first);
        bs17Grab(&player);
        assert(first.animation == 41 && first.phase == 6 && !player.partner);
    }

    for (int path : {0, 1, 2, 3}) {
        reset();
        player.type->eventLists = bs17Events;
        player.shotSubject = &first;
        first.shotTarget = first.grabPartner = &player;
        first.sharedAnimations = player.animations;
        player.action = 38;
        first.action = 39;
        bs17Capture(&player);
        bs17CaptureVictim(&first);
        bs17CaptureVictim(&first);
        assert(first.animation == 192 && player.shotId == 32 && first.shotId == 38);
        if (path == 2) {
            actions[75] = active;
            player.action = 3;
            bs17CaptureVictim(&first);
            assert(first.phase == 100);
            bs17CaptureVictim(&first);
            assert(first.action == 75 && player.damageFlags == 0x8f0004);
            continue;
        }
        if (path == 3) {
            first.action = 3;
            bs17Capture(&player);
            assert(player.phase == 100);
        } else {
            first.statusFlags = path;
            grabDamage = 0;
            int count = 0;
            const int frames[] = {99, 131, 152, 178};
            // The original event record stores a 32-bit callback.
            for (ActorFrameEvent *event = bs17Events[16]; event->type != FrameEnd; ++event) {
                if (event->type != FrameParamCallback)
                    continue;
                assert(count < 4 && event->frame == frames[count++]);
                auto callback = (ActorParamAction)(unsigned long)event->value;
                assert(callback == damageShotSubject);
                first.impact.reaction = 1;
                callback(&player, &event->param);
                assert(!first.impact.reaction);
            }
            assert(count == 4 && grabDamage == (path ? 28 : 40));
            first.flags |= AnimationEnded;
            bs17CaptureVictim(&first);
            assert(first.animation == 41 && first.phase == 3);
            player.flags |= AnimationEnded;
        }
        bs17Capture(&player);
        assert(player.action == 3 && !player.partner);
    }
}

static void bs01Pairs()
{
    assert(bs01Events[16] == bs01Events[14] + 16 && bs01Events[16]->frame == 45);
    grabPair(bs01Grab, bs01Held);
    player.type->eventLists = bs01Events;
    bs01Grab(&player);
    bs01Held(&first);
    assert(player.animation == 189 && first.animation == 190 && first.partner == &player);
    landings = 0;
    for (int frame : {47, 48, 49, 81, 82, 83, 85}) {
        first.lighting.frame = frame;
        bs01Held(&first);
        assert(grabDamage == (frame < 48 ? 0 : frame < 82 ? 5 : 15));
        assert(landings == (frame == 85));
    }
    first.flags |= AnimationEnded;
    bs01Held(&first);
    assert(first.phase == 2);
    first.flags |= ActorLanded;
    bs01Held(&first);
    assert(first.phase == 4 && first.animation == 41);
    player.flags |= AnimationEnded;
    bs01Grab(&player);
    assert(!player.partner && player.action == 3);

    for (int path : {0, 1, 2, 3}) {
        bool throwing = path == 3;
        reset();
        grabDamage = 0;
        shakes = landings = 0;
        player.type->eventLists = bs01Events;
        player.shotSubject = &first;
        first.shotTarget = first.grabPartner = &player;
        first.sharedAnimations = player.animations;
        player.action = throwing ? 52 : 38;
        first.action = throwing ? 53 : 39;
        ActorAction holder = throwing ? bs01Throw : bs01Capture;
        ActorAction held = throwing ? bs01Thrown : bs01CaptureVictim;
        holder(&player);
        held(&first);
        held(&first);
        assert(player.shotId == 32 && first.shotId == (throwing ? 36 : 35));
        assert(player.animation == (throwing ? 89 : 86) && first.animation == player.animation + 1);
        if (throwing) {
            // Neither side of the contradictory escape test can trigger it.
            player.action = 3;
            for (int phase : {1, 2}) {
                player.phase = phase;
                held(&first);
                assert(first.phase == 2);
            }
            player.phase = 1;
            first.lighting.frame = 83;
            held(&first);
            assert(landings == 1 && !grabDamage);
            first.lighting.frame = 86;
            duelPair = true;
            held(&first);
            duelPair = false;
            assert(shakes == 1 && grabDamage == 20);
            first.lighting.frame = 87;
        } else if (path == 2) {
            actions[73] = active;
            player.action = 3;
            held(&first);
            assert(first.phase == 100);
            held(&first);
            assert(first.action == 73 && player.damageFlags == 0x8f0002);
            continue;
        } else {
            first.statusFlags = path;
            int count = 0;
            float expected = 0;
            for (ActorFrameEvent *event = bs01Events[13]; event->type != FrameEnd; ++event) {
                if (event->type != FrameCallback)
                    continue;
                auto callback = (ActorAction)(unsigned long)event->value;
                assert(callback == bs01CaptureHit);
                roll = count++ & 1;
                first.impact.reaction = 1;
                callback(&player);
                expected += path ? 0.7f : 1.0f;
                assert(grabDamage == expected && !first.impact.reaction && hitVoice == 9 - roll);
            }
            assert(count == 21 && !shakes);
            player.lighting.frame = 201;
            captureFinish = true;
            holder(&player);
            captureFinish = false;
            assert(shakes == 1 && grabDamage == expected + 15);
            player.lighting.frame = 202;
            first.lighting.frame = 219;
            held(&first);
            assert(first.phase == 2);
            first.lighting.frame = 220;
            held(&first);
            assert(first.phase == 3);
            first.lighting.frame = 263;
            held(&first);
            assert(landings == 1);
            first.lighting.frame = 264;
        }
        first.flags |= AnimationEnded;
        held(&first);
        assert(first.animation == 41 && first.phase == (throwing ? 3 : 4));
        player.flags |= AnimationEnded;
        holder(&player);
        assert(!player.partner && player.action == 3 && !first.cameraMode);
    }
}

static void bs05Pairs()
{
    for (int slot = 0; slot < 18; ++slot)
        assert((bs05Events[slot] != bs05AlternateEvents[slot]) == (slot == 14 || slot == 15));
    for (int path : {0, 1, 2, 3}) {
        reset();
        player.type->eventLists = bs05Events;
        player.shotSubject = &first;
        first.shotTarget = first.grabPartner = &player;
        first.sharedAnimations = player.animations;
        player.action = 38;
        first.action = 39;
        bs05Capture(&player);
        bs05CaptureVictim(&first);
        bs05CaptureVictim(&first);
        assert(player.animation == 195 && first.animation == 196 && first.shotId == 46);
        if (path == 2) {
            actions[73] = active;
            player.action = 3;
            player.lighting.frame = 429;
            bs05CaptureVictim(&first);
            assert(first.phase == 100);
            bs05CaptureVictim(&first);
            assert(first.action == 73 && player.damageFlags == 0x8f0002);
        } else if (path == 3) {
            first.action = 3;
            player.flags |= AnimationEnded;
            bs05Capture(&player);
            assert(player.phase == 100);
            bs05Capture(&player);
            assert(player.phase == 101 && player.animation == 194);
            player.flags |= AnimationEnded;
            bs05Capture(&player);
            assert(player.action == 3);
        } else {
            grabDamage = 0;
            first.statusFlags = path;
            player.lighting.frame = 375;
            bs05Capture(&player);
            assert(lastTrack == bs05Events[15]);
            for (ActorFrameEvent *event = lastTrack; event->type != FrameEnd; ++event) {
                if (event->type != FrameParamCallback)
                    continue;
                auto callback = (ActorParamAction)(unsigned long)event->value;
                assert(event->frame == 375 && callback == bs05CaptureHit);
                callback(&player, &event->param);
            }
            assert(grabDamage == (path ? 17.5f : 25.0f) && healthCalls == 1);
            player.lighting.frame = 430;
            player.action = 3;
            bs05CaptureVictim(&first);
            assert(first.phase == 3);
            landings = 0;
            first.lighting.frame = 447;
            first.flags |= AnimationEnded;
            bs05CaptureVictim(&first);
            assert(landings == 1 && first.animation == 43 && first.phase == 4);
            player.action = 38;
            player.flags |= AnimationEnded;
            bs05Capture(&player);
            assert(!player.partner && player.action == 3 && !(player.combatFlags & 0x30040));
        }
    }
}

static void em04Pairs()
{
    ActorFrameEvent track[1] = {};
    ActorFrameEvent *lists[16] = {};
    lists[15] = track;
    for (int path : {0, 1, 2, 3}) {
        reset();
        player.type->eventLists = lists;
        player.shotSubject = &first;
        first.shotTarget = first.grabPartner = &player;
        first.sharedAnimations = player.animations;
        player.action = 38;
        first.action = 39;
        em04Capture(&player);
        em04CaptureVictim(&first);
        em04CaptureVictim(&first);
        assert(player.animation == 87 && first.animation == 88 && first.shotId == 45);
        if (path == 2) {
            player.action = 3;
            em04CaptureVictim(&first);
            assert(first.phase == 100);
            em04CaptureVictim(&first);
            assert(first.action == 3 && !(first.flags & AnchorsSet));
        } else if (path == 3) {
            first.action = 3;
            player.lighting.frame = 179;
            em04Capture(&player);
            assert(player.phase == 100);
            em04Capture(&player);
            assert(player.action == 3 && !player.partner && !first.cameraMode);
        } else {
            unsigned damage = 20;
            player.playerIndex = path ? 2 : 0;
            grabDamage = 0;
            em04CaptureHit(&player, &damage);
            assert(grabDamage == (path ? 20 : 10) && healthCalls == 1);
            first.health = 1;
            player.action = 3;
            landings = 0;
            first.lighting.frame = 153;
            first.flags |= AnimationEnded;
            em04CaptureVictim(&first);
            assert(landings == 1 && first.animation == 43 && first.phase == 3);
            player.action = 38;
            first.action = 3;
            player.lighting.frame = 180;
            em04Capture(&player);
            assert(lastTrack == track && player.phase == 1);
            player.flags |= AnimationEnded;
            em04Capture(&player);
            assert(player.action == 3 && !player.partner && !first.cameraMode);
        }
    }
}

static void em05Grabs()
{
    for (int frame : {46, 47, 70, 71}) {
        reset();
        ActorFrameEvent track[1] = {};
        ActorFrameEvent *lists[8] = {};
        lists[7] = track;
        first.type->eventLists = lists;
        first.lighting.rotation.y = 0;
        em05Slide(&first);
        first.lighting.frame = frame;
        em05Slide(&first);
        assert(lastTrack == track && first.animation == 115);
        assert(first.movement.z == (frame == 47 || frame == 70 ? -5.9f : 0));
    }
    for (int path : {0, 1, 2}) {
        grabPair(em05Grab, em05Held);
        em05Held(&first);
        assert(first.partner == &player && player.animation == 189 && first.animation == 192);
        if (path == 1) {
            first.action = 3;
            em05Grab(&player);
            assert(player.phase == 4 && player.animation == 191);
            player.flags |= AnimationEnded;
            em05Grab(&player);
            assert(!player.partner && player.action == 3);
            continue;
        }
        if (path == 2) {
            player.action = 3;
            em05Held(&first);
            assert(first.action == 3 && !(first.combatFlags & 0x30040));
            continue;
        }
        holdCutActive = true;
        captureCuts = landings = 0;
        for (int pass = 0; pass < 3; ++pass) {
            player.lighting.frame = 50;
            player.flags |= AnimationEnded;
            first.flags |= AnimationEnded;
            em05Grab(&player);
            em05Held(&first);
            assert(player.animation == 190 && first.animation == 193);
            assert(player.phase == 2 && first.phase == 3);
            player.lighting.frame = 28;
            player.flags |= AnimationEnded;
            first.flags |= AnimationEnded;
            em05Grab(&player);
            em05Held(&first);
            if (pass < 2)
                assert(player.phase == 1 && first.phase == 2);
        }
        holdCutActive = false;
        assert(captureCuts == 6 && grabDamage == 60 && lastSound == 3);
        assert(player.animation == 191 && first.animation == 194);
        first.lighting.frame = 50;
        first.flags |= AnimationEnded;
        em05Held(&first);
        assert(first.phase == 6 && first.animation == 41 && landings == 1);
        player.flags |= AnimationEnded;
        em05Grab(&player);
        assert(!player.partner && !first.partner && player.action == 3);
    }
}

static void em08Grabs()
{
    for (int path : {0, 1, 2}) {
        reset();
        ActorFrameEvent track[1] = {};
        ActorFrameEvent *lists[11] = {};
        lists[10] = track;
        player.type->eventLists = lists;
        actions[76] = em08Grab;
        actions[77] = em08Held;
        player.buttons = ButtonB;
        assert(tryGrabActor(&player));
        if (path == 1) {
            em08Held(&first);
            assert(first.phase == 1);
        }
        em08Grab(&player);
        em08Held(&first);
        assert(first.partner == &player && player.animation == 189 && first.animation == 190);
        if (path) {
            first.playerIndex = 1;
            first.category = 2;
            playerActors[1] = &first;
            online = path == 2;
        }
        holdCutActive = true;
        captureCuts = healthCalls = landings = 0;
        grabDamage = 0;
        first.lighting.frame = 30;
        em08Held(&first);
        assert(first.phase == 2 && landings == 1);
        for (int frame = 79; frame <= 121; ++frame) {
            player.lighting.frame = frame;
            em08Grab(&player);
            assert(lastTrack == track);
            assert(captureCuts == (frame >= 80) + (frame >= 108) + (frame >= 120));
        }
        holdCutActive = false;
        assert(grabDamage == 15 && healthCalls == (path == 1 ? 0 : 3));
        player.flags |= AnimationEnded;
        first.flags |= AnimationEnded;
        em08Grab(&player);
        em08Held(&first);
        assert(!player.partner && !first.partner);
        assert(player.animation == 41 && first.animation == 41);
        assert(player.impact.knockedDown && first.impact.knockedDown);
        assert(player.enemyDelay == 30 && first.enemyDelay == 30);
    }
}

unsigned stickPressed[2];

static void em09Captures()
{
    for (int path : {0, 1, 2, 3, 4}) {
        reset();
        player.enemyTarget = &first;
        player.playerIndex = 2;
        first.playerIndex = 0;
        first.category = 1;
        first.sharedAnimations = player.animations;
        player.contact = &first;
        first.position.y = 20;
        em09Capture(&player);
        player.flags |= AnimationEnded;
        em09Capture(&player);
        assert(player.phase == 2 && (player.flags & AttackActive));
        if (path == 1 || path == 2) {
            if (path == 1)
                player.flags |= MovementBlocked;
            int ticks = path == 1 ? 11 : 90;
            for (int i = 0; i < ticks; ++i) {
                assert(player.phase == 2);
                em09Capture(&player);
            }
            assert(player.phase == 50 && player.animation == (path == 1 ? 192 : 190));
            continue;
        }
        first.position.y = 19;
        first.action = 39;
        em09Capture(&player);
        assert(player.phase == 3 && player.animation == 191 && stageActors.pairedAttackDelay == 180);
        em09Captured(&first);
        assert(first.animation == 193 && first.phase == 1);
        captureCuts = 0;
        grabDamage = 0;
        holdCutActive = true;
        surviveGrab = path != 4;
        if (path == 3) {
            first.pressedButtons = ButtonY;
            for (int i = 0; i < 3; ++i)
                em09Captured(&first);
            assert(first.attack.escapePresses == 3 && stageActors.pairedAttackDelay == 177);
            first.pressedButtons = 0;
            stickPressed[0] = Left;
            em09Captured(&first);
            stickPressed[0] = 0;
            assert(!first.attack.escapePresses && stageActors.pairedAttackDelay == 168);
            first.action = 3;
            em09Capture(&player);
            assert(!stageActors.pairedAttackDelay && captureCuts == 1);
        } else {
            for (int i = 180; i >= 0; --i) {
                em09Capture(&player);
                if (path == 4 && i == 160) {
                    assert(first.action == 23 && captureCuts == 1);
                    break;
                }
                em09Captured(&first);
                assert(first.phase == 1 && stageActors.pairedAttackDelay == i - 1);
            }
            if (path == 0) {
                assert(captureCuts == 6 && grabDamage == 18 && player.phase == 50);
                em09Captured(&first);
                assert(first.phase == 51 && first.animation == 194);
                first.flags |= AnimationEnded;
                player.flags |= AnimationEnded;
                em09Captured(&first);
                em09Capture(&player);
                assert(first.action == 3 && player.action == 3);
            }
        }
        surviveGrab = holdCutActive = false;
    }
}

static void em12Grabs()
{
    ActorFrameEvent tracks[5] = {};
    ActorFrameEvent *lists[13] = {};
    for (int i = 8; i <= 12; ++i)
        lists[i] = &tracks[i - 8];
    for (bool direct : {false, true}) {
        ActorAction grab = direct ? em12Type68Grab : em12Grab;
        ActorAction held = direct ? em12Type68Held : em12Held;
        for (int presses : {0, 4, 5, 9, 10, 19, 20}) {
            grabPair(grab, held);
            player.type->eventLists = lists;
            held(&first);
            assert(first.partner == &player && first.animation == 192);
            captureCuts = sounds = 0;
            holdCutActive = true;
            holdJoint = direct ? 4 : 10;
            player.lighting.frame = 29;
            grab(&player);
            if (!direct) {
                assert(lastTrack == lists[8]);
                em12GrabHit(&player);
            } else {
                assert(!grabDamage);
                player.lighting.frame = 30;
                grab(&player);
            }
            assert(grabDamage == 5);
            player.flags |= AnimationEnded;
            first.flags |= AnimationEnded;
            grab(&player);
            held(&first);
            assert(first.animation == 193 && player.animation == 190);
            player.lighting.frame = 58;
            grab(&player);
            assert(grabDamage == 5);
            if (!direct) {
                assert(lastTrack == lists[9]);
                em12GrabHit(&player);
            } else {
                player.lighting.frame = 59;
                grab(&player);
            }
            assert(grabDamage == 10 && captureCuts == (direct ? 2 : 0));
            holdCutActive = false;
            holdJoint = 10;
            first.pressedButtons = ButtonA | ButtonX;
            for (int i = 0; i < presses; ++i)
                held(&first);
            first.pressedButtons = 0;
            assert(first.impact.escapePresses == unsigned(presses));
            int threshold = presses < 5 ? 30 : presses < 10 ? 50 : presses < 20 ? 70 : 90;
            scriptDraws({{100, threshold}, {100, threshold - 1}});
            for (int attempt = 0; attempt < 2; ++attempt) {
                first.flags |= AnimationEnded;
                held(&first);
                assert(first.phase == 3 && (first.flags & AnimationEnded));
                held(&first);
                assert(first.phase == 3 + attempt && !(first.flags & AnimationEnded));
            }
            assert(first.animation == 194 && first.impact.holdCycles == 4);
            assert(sounds == (direct ? 0 : 5));
            grab(&player);
            assert(player.phase == 5 && player.animation == 191);
            held(&first);
            assert(!first.partner && !player.partner);
            first.flags |= AnimationEnded;
            player.flags |= AnimationEnded;
            held(&first);
            grab(&player);
            assert(first.action == 3 && player.action == 3);
        }
        grabPair(grab, held);
        held(&first);
        player.action = 3;
        held(&first);
        assert(first.phase == 4 && first.animation == 194);
    }
}

static void em15Attacks()
{
    for (ActorAction attack : {em15Lunge, em15LeftLunge, em15RightLunge, em15BackLunge, em15Charge}) {
        reset();
        bool charge = attack == em15Charge;
        attack(&player);
        for (int frame : {8, 9, 27, 28}) {
            player.lighting.frame = frame;
            player.movement = {};
            attack(&player);
            if (frame == 8 || frame == 28 || charge || attack == em15Lunge)
                assert(!player.movement.x && !player.movement.z);
            else if (attack == em15BackLunge)
                assert(player.movement.z > 0);
            else
                assert((attack == em15LeftLunge ? 1 : -1) * player.movement.x > 17);
        }
        player.flags |= AnimationEnded;
        attack(&player);
        assert(lastTrack[0].frame == (charge ? 1 : 8));
        player.lighting.frame = charge ? 2 : 4;
        attack(&player);
        assert(!player.movement.z);
        ++player.lighting.frame;
        attack(&player);
        assert(player.movement.z == (charge ? -60 : -70));
        player.flags |= AnimationEnded;
        attack(&player);
        assert(player.phase == 3);
        player.movement = {};
        player.lighting.frame = charge ? 30 : 5;
        player.flags |= AnimationEnded;
        attack(&player);
        assert(!player.movement.z && player.action == 3);
        assert(player.lighting.rotation.y == (charge ? -1.5707964f : 0));
    }

    grabPair(em15Grab, em15Held);
    em15Held(&first);
    assert(first.shotId == 42 && first.animation == 190 && player.partner == &first);
    first.lighting.frame = 131;
    em15Held(&first);
    assert(!grabDamage && lastTrack[12].frame == 129);
    ++first.lighting.frame;
    em15Held(&first);
    assert(grabDamage == 20 && first.phase == 3);
    first.flags |= AnimationEnded;
    em15Held(&first);
    assert(first.phase == 4 && first.movement.y == 10);
    player.flags |= AnimationEnded;
    em15Grab(&player);
    assert(!first.partner && player.action == 3);
    first.flags |= ActorLanded;
    landings = 0;
    em15Held(&first);
    assert(first.phase == 6 && first.animation == 43 && landings == 1);
}

static void em22Attacks()
{
    for (ActorAction strike : {em22DoubleStrike, em22Strike}) {
        reset();
        strike(&first);
        strike(&first);
        if (strike == em22Strike)
            assert(lastTrack[0].frame == 26 && lastTrack[3].frame == 35);
        else
            assert(lastTrack[0].frame == 30 && lastTrack[4].frame == 61);
        first.flags |= AnimationEnded;
        strike(&first);
        assert(first.action == 3 && !(first.flags & AnchorsSet));
    }
    for (int path : {0, 1, 2}) {
        grabPair(em22Grab, em22Held, false, true);
        assert(first.shotSubject == &first && first.partner == &player);
        first.flags |= AnimationEnded;
        em22Held(&first);
        assert(first.animation == 193 && first.holdTicks == 119 && lastSound == 0x3eb);
        player.flags |= AnimationEnded;
        em22Grab(&player);
        assert(player.animation == 190 && player.phase == 2);
        if (path == 1) {
            player.action = 3;
            em22Held(&first);
            assert(first.phase == 50 && first.animation == 194);
            continue;
        }
        if (path == 2) {
            first.pressedButtons = ButtonA;
            for (int i = 0; i < 4; ++i)
                em22Held(&first);
            assert(first.holdTicks == 107 && !first.attack.escapePresses);
        }
        captureCuts = landings = 0;
        holdCutActive = true;
        drainSource = &first;
        // Four presses skip eight ticks. With input every update, only 32 is reached.
        while (first.holdTicks >= 0)
            em22Held(&first);
        assert(first.phase == 2 && captureCuts == (path ? 1 : 4));
        assert(grabDamage == 5 * captureCuts);
        em22Held(&first);
        drainSource = nullptr;
        holdCutActive = false;
        assert(first.phase == 51 && first.animation == 194);
        em22Grab(&player);
        assert(!player.partner && player.animation == 191);
        first.lighting.frame = 65;
        first.flags |= AnimationEnded;
        em22Held(&first);
        em22Held(&first);
        em22Held(&first);
        assert(landings == 1 && first.phase == 54 && first.postAction == moveLaunchedActor);
        assert(first.dropSpeed == 13.5f && first.animation == 27);
    }
}
