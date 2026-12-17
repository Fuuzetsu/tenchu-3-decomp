#include "bs05_actions.h"
#include "bs02_actions.h"
#include "bs01_actions.h"
#include "bs16_actions.h"
#include "bs22_actions.h"
#include "bs21_actions.h"
#include "bs13_actions.h"
#include "duel.h"
#include "gunshot.h"
#include "enemy_behavior.h"
#include "enemy_combo.h"
#include "charm_shots.h"
#include "replay_effects.h"
#include "wall_cling.h"
#include "item_use.h"
#include "attack_selection.h"
#include "character.h"
#include "settings.h"
#include "view.h"
#include "actor_fall.h"
#include "attack_target.h"
#include "enemy.h"
#include "knockdown.h"
#include "screen.h"
#include "three_hit.h"
#include "test_vectors.h"
#include "test_view.h"
#include <initializer_list>

unsigned gameFlags;
static Actor fighter, target;
static ActorType type;
static ActorAction actions[100], behaviors[8];
static ActorFrameEvent events[17], *lists[17], *played;
static AttackWindow first = {10, 20, 3}, second = {8, 15, 6};
static int blend, contact, aim, reads, restored, tracking;

void playActorAnimation(Actor *actor, int clip, int frames)
{
    actor->animation = clip;
    actor->flags &= ~AnimationEnded;
    actor->lighting.frame = 0;
    blend = frames;
}

int playFrameEvents(Actor *, ActorFrameEvent *list)
{
    played = list;
    return 0;
}

void checkAttackContact(Actor *) { ++contact; }
void aimPlayerAttack(Actor *) { ++aim; }
void updateFallAttachment(Actor *) { ++restored; }
void turnAttackNegative(Actor *) {}
void turnAttackPositive(Actor *) {}
void idleActor(Actor *) {}
void standByAction(Actor *) {}
void jointPosition(Vec4 *, ModelLighting *, int) { assert(false); }
void approachEnemyHeading(Actor *, float limit)
{
    assert(limit == 1.3962635f || limit == 1.5707964f);
    ++tracking;
}

static void queueNext(Actor *actor)
{
    ++reads;
    actor->attack.nextWindow = &second;
    actor->attack.animation = 122;
    actor->attack.nextInput = idleActor;
    actor->attack.nextPhase = 2;
    actor->attack.followup = ChainContinue;
}

static void reset(bool player)
{
    fighter = {};
    type.actions = actions;
    behaviors[4] = idleActor;
    type.behaviors = behaviors;
    for (int i = 0; i < 17; ++i)
        lists[i] = &events[i];
    type.eventLists = lists;
    fighter.type = &type;
    fighter.playerIndex = player ? 0 : 2;
    fighter.enemyTarget = &target;
    target.position.z = -100;
    fighter.action = 60;
    fighter.attack.animation = 116;
    fighter.attack.nextWindow = &first;
    fighter.attack.readInput = queueNext;
    fighter.attack.autoAim = 1;
    fighter.attack.blend = 7;
    blend = contact = aim = reads = restored = tracking = 0;
    played = nullptr;
}

static void windows()
{
    for (bool player : {true, false}) {
        reset(player);
        fighter.grabGrace = 7;
        fighter.stateFlags = 16;
        stepAttackChain(&fighter);
        assert(fighter.behaviorId == 4 && fighter.phase == 1 && fighter.animation == 116);
        assert(fighter.stateFlags == 0x100 && blend == 3 && (fighter.flags & AnchorsSet));
        assert(aim == 1 && contact == int(player) && fighter.grabGrace == 7);
        fighter.lighting.frame = 4;
        stepAttackChain(&fighter);
        assert(!reads && fighter.phaseFrame == 1);
        fighter.lighting.frame = 5;
        stepAttackChain(&fighter);
        assert(reads == 1 && fighter.phaseFrame == 2 && fighter.animation == 116);
        assert(fighter.attack.window == &first && fighter.attack.nextWindow == &second);
        fighter.lighting.frame = 9;
        stepAttackChain(&fighter);
        assert(reads == 2 && fighter.phase == 1);
        fighter.attack.target = &target;
        fighter.attack.turn = player ? -0.5f : 0.5f;
        fighter.lighting.frame = 10;
        stepAttackChain(&fighter);
        assert(fighter.phase == 2 && !fighter.phaseFrame && fighter.animation == 122);
        assert(blend == first.blend && fighter.attack.window == &second && restored == 1);
        assert(fighter.postAction == (player ? turnAttackNegative : turnAttackPositive));

        fighter.lighting.frame = 5;
        fighter.flags |= AttackActive;
        stepAttackChain(&fighter);
        assert(fighter.attack.attackPhase == 1);
        fighter.flags &= ~AttackActive;
        fighter.lighting.frame = 15;
        fighter.grabGrace = 0;
        stepAttackChain(&fighter);
        assert(fighter.phaseFrame == 3 && fighter.grabGrace == 2 && fighter.attack.attackPhase == 2);
        fighter.grabGrace = 0;
        stepAttackChain(&fighter);
        assert(!fighter.grabGrace && fighter.attack.attackPhase == 3);
        fighter.flags |= AnimationEnded;
        fighter.attack.exitTurn = 0.5f;
        stepAttackChain(&fighter);
        assert(fighter.action == 3 && fighter.animation == 12 && blend == 7 && restored == 2);
        assert(!(fighter.flags & (32 | 0x200 | AnchorsSet)) && fighter.lighting.rotation.y == 0.5f);
    }

    reset(true);
    fighter.stateFlags = 2;
    stepAttackChain(&fighter);
    assert(blend == 4);
    fighter.stateFlags |= 0x200;
    fighter.flags |= AnimationEnded;
    fighter.lighting.frame = 10;
    stepAttackChain(&fighter);
    assert(reads == 1 && fighter.action == 28 && !restored);
}

static void interrupts()
{
    for (int keys = 0; keys < 8; ++keys) {
        reset(true);
        fighter.attack.readInput = pollChainButtons;
        stepPlayerChain(&fighter);
        fighter.queuedInput = keys & 1;
        fighter.stickSpeed = 1;
        fighter.buttons = keys & 2 ? ButtonA : 0;
        fighter.recentButtons = keys & 4 ? ButtonA | ButtonB : 0;
        fighter.lighting.frame = 5;
        stepPlayerChain(&fighter);
        if (keys)
            assert(fighter.attack.readInput == idleActor && fighter.attack.nextInput == idleActor);
        fighter.queuedInput = fighter.buttons = fighter.recentButtons = 0;
        fighter.lighting.frame = 10;
        stepPlayerChain(&fighter);
        int expected = keys & 1 ? 58 : keys & 2 ? 19 : keys & 4 ? 57 : 60;
        assert(fighter.action == expected);
        assert((fighter.flags & 0x400) == (expected == 19 ? 0u : 0x400u));
    }
    struct Command { unsigned input; int action; };
    const Command commands[] = {{1, 57}, {2, 58}, {4, 59}, {0x10000, 19}, {0x20000, 20},
                                {0x40000, 21}, {0x80000, 22}, {3, 60}, {0x30000, 60}};
    for (const Command &command : commands) {
        reset(false);
        fighter.attack.window = &first;
        stepGuardChain(&fighter);
        assert(tracking == 1 && !aim);
        fighter.queuedInput = command.input;
        fighter.lighting.frame = 10;
        stepGuardChain(&fighter);
        assert(fighter.action == command.action);
        if (command.action == 60)
            assert(fighter.phase == 2 && fighter.attack.window == &second);
    }
}

static void sequences()
{
    struct Sequence {
        ActorAction run;
        int clips[3], frames[3];
        bool guard;
    };
    const Sequence cases[] = {
        {bs08GuardCombo, {116, 117, 118}, {28, 35, 35}, true},
        {basicGuardCombo, {116, 117, 118}, {30, 36, 36}, true},
        {em02Type53Combo, {116, 117, 118}, {30, 30, 255}, true},
        {bs21GuardCombo, {116, 117, 118}, {33, 30, 35}, true},
        {bs21Combo, {116, 117, 118}, {33, 30, 35}, false},
        {em02Type52Combo, {116, 118, 120}, {16, 24, 255}, false},
        {em04Type98Combo, {116, 118, 120}, {16, 24, 255}, false},
        {em04Type99Combo, {116, 117, 118}, {30, 30, 255}, false},
        {em29Combo, {116, 117, 118}, {27, 27, 255}, false},
        {em30Combo, {116, 117, 118}, {21, 24, 255}, false},
        {em07Combo, {116, 117, 118}, {19, 14, 255}, false},
        {bs08Combo, {125, 126, 127}, {28, 35, 53}, false}
    };
    for (const Sequence &s : cases) {
        reset(false);
        s.run(&fighter);
        for (int i = 0; i < 3; ++i) {
            assert(fighter.phase == i + 1 && fighter.animation == s.clips[i]);
            assert(fighter.attack.window->firstFrame == s.frames[i]);
            assert(blend == (i ? 2 : 0));
            fighter.lighting.frame = 5;
            fighter.recentButtons = s.run == em07Combo ? ButtonX : 0;
            fighter.pressedButtons = s.run == em07Combo ? 0 : ButtonX;
            s.run(&fighter);
            assert(!fighter.attack.followup);
            if (s.run == em07Combo) {
                assert(played[0].type == FrameVoice && played[0].value == unsigned(15 + i));
                assert(played[2].type == FrameDamage && played[2].value == (i == 1 ? 4u : 6u));
            } else {
                assert(played == lists[8 + i]);
            }
            if (i < 2) {
                fighter.recentButtons = fighter.pressedButtons = ButtonX;
                fighter.lighting.frame = s.frames[i] - 1;
                s.run(&fighter);
                assert(fighter.phase == i + 1 && fighter.attack.followup == ChainContinue);
                fighter.recentButtons = fighter.pressedButtons = 0;
                ++fighter.lighting.frame;
                s.run(&fighter);
            }
        }
        fighter.flags |= AnimationEnded;
        s.run(&fighter);
        assert(fighter.action == (s.guard ? 0 : 3) && fighter.phase == 0);
        assert(!(fighter.flags & (32 | AnchorsSet | AttackActive)));
        assert(!(fighter.stateFlags & 0x100));
    }
    reset(true);
    em04Type98Combo(&fighter);
    fighter.queuedInput = 2;
    fighter.lighting.frame = 16;
    em04Type98Combo(&fighter);
    assert(fighter.action == 58);
}

unsigned short releaseLanguage, activeSkills[2];
static bool advanced;
static Camera camera, *view = &camera;
int useAlternatePlayerMoves(Actor *) { return advanced; }

static void startPlayer(ActorAction attack, bool reverse = false)
{
    reset(true);
    fighter.cameraSlot = &view;
    fighter.lighting.rotation.y = 3.1415927f;
    fighter.stickSpeed = reverse ? 2 : 0;
    fighter.buttons = reverse ? RightTrigger : 0;
    attack(&fighter);
    assert(fighter.phase == 1 && played == fighter.events);
}

static void pressX(ActorAction attack, bool directional, int window, int phase, int clip)
{
    assert(fighter.attack.window->firstFrame == window);
    fighter.pressedButtons = ButtonX;
    fighter.stickSpeed = directional ? 2 : 0;
    fighter.lighting.frame = window;
    attack(&fighter);
    assert(fighter.phase == phase && fighter.animation == clip);
    fighter.pressedButtons = fighter.stickSpeed = 0;
}

// Compare event values after the new clip's first update. On the
// transition frame the event player still sees the previous hit.
static unsigned hitFlags()
{
    for (ActorFrameEvent *e = played; e->type != FrameEnd; ++e)
        if (e->type == FrameBeginAttack)
            return e->value;
    assert(false);
    return 0;
}

static void playerChains()
{
    releaseLanguage = English;
    for (ActorAction action : {rikimaruCombo, ayameCombo, tesshuCombo}) {
        startPlayer(action, true);
        assert(fighter.attack.readInput == idleActor);
        assert(fighter.animation == (action == rikimaruCombo ? 117 : action == ayameCombo ? 125 : 122));
    }
    for (bool alternate : {false, true}) {
        advanced = alternate;
        activeSkills[0] = 0;
        startPlayer(rikimaruCombo);
        pressX(rikimaruCombo, true, 19, 4, 122);
        fighter.lighting.frame = 9;
        rikimaruCombo(&fighter);
        assert(hitFlags() == (alternate ? 0xa11009u : 0xa10008u) && fighter.slideSpeed == 8);
        fighter.lighting.frame = 10;
        rikimaruCombo(&fighter);
        assert(fighter.slideSpeed == 8 * 0.93f);

        startPlayer(rikimaruCombo);
        pressX(rikimaruCombo, false, 19, 2, 118);
        pressX(rikimaruCombo, true, 26, 3, 120);
        pressX(rikimaruCombo, true, 38, 6, 126);
        rikimaruCombo(&fighter);
        assert(hitFlags() == (alternate ? 0x1a11009u : 0x1a10009u));
        activeSkills[0] = OpeningCombo;
        startPlayer(rikimaruCombo);
        pressX(rikimaruCombo, false, 19, 2, 118);
        pressX(rikimaruCombo, true, 26, 5, 124);
        assert(fighter.slideSpeed == 7);
    }
    startPlayer(alternateCombo);
    pressX(alternateCombo, false, 33, 2, 117);
    startPlayer(rikimaruComboWithWeapon5);
    pressX(rikimaruComboWithWeapon5, false, 35, 2, 121);
    pressX(rikimaruComboWithWeapon5, false, 30, 3, 123);

    for (auto language : {Japanese, English}) {
        releaseLanguage = language;
        startPlayer(ayameCombo);
        pressX(ayameCombo, false, 18, 2, 118);
        if (language == Japanese) {
            pressX(ayameCombo, true, 13, 5, 119);
        } else {
            pressX(ayameCombo, true, 13, 3, 120);
            pressX(ayameCombo, true, 18, 7, 121);
        }
        for (bool learned : {false, true}) {
            activeSkills[0] = learned ? OpeningCombo : 0;
            startPlayer(ayameCombo);
            pressX(ayameCombo, false, 18, 2, 118);
            pressX(ayameCombo, false, 13, 3, 120);
            pressX(ayameCombo, false, 18, 4, 122);
            pressX(ayameCombo, true, 34, learned ? 6 : 4, learned ? 124 : 122);
            if (learned)
                assert(blend == 0 && fighter.attack.readInput == idleActor);
        }
    }
    for (bool overrideInput : {false, true}) {
        startPlayer(tesshuCombo);
        pressX(tesshuCombo, false, 20, 2, 117);
        fighter.pressedButtons = ButtonX;
        fighter.lighting.frame = 14;
        tesshuCombo(&fighter);
        assert(fighter.slideSpeed == 3 * 0.9f && fighter.attack.followup == ChainAction57);
        fighter.queuedInput = overrideInput ? 1 : 0;
        fighter.lighting.frame = 22;
        tesshuCombo(&fighter);
        assert(fighter.action == (overrideInput ? 58 : 57));
    }
}

static int status, sounds, released, dispatched;
static WorldItem hook;
static ActorAnimation motions[150];
static ActionBlend blends[80];
static ActorAttachment attachment;

WorldItem *spawnItem(Actor *actor, int id, int mode)
{
    assert(actor == &fighter && id == 2 && mode == 6);
    return &hook;
}

void playActorSound(unsigned short id, CollisionBody *actor)
{
    if (id == 52 || id == 0xd33 || id == 0xd5c || id == 0xd5d) {
        assert(actor == &fighter);
        ++sounds;
        return;
    }
    static const int expected[] = {26, 25, 53};
    assert(actor == &fighter && sounds < 3 && id == expected[sounds]);
    ++sounds;
}

void releaseHeldItem(void *item) { assert(item == &hook); ++released; }
int grappleStatus(WorldItem *item) { assert(item == &hook); return status; }
void oppositeMotionOffset(Actor *, int, float *, float *) { assert(false); }
static void followSpecial(Actor *actor) { assert(actor == &fighter && !actor->phase); ++dispatched; }

static void resetStrike()
{
    reset(true);
    type.actionBlends = fighter.actionBlends = blends;
    fighter.animations = motions;
    fighter.attachment = &attachment;
    behaviors[6] = idleActor;
    actions[58] = playerAttack58;
    actions[60] = followSpecial;
    advanced = false;
    sounds = released = dispatched = 0;
    status = GrappleFlying;
}

static void hookTargets()
{
    Actor foes[4] = {};
    ActorType kind = {};
    for (int i = 0; i < 4; ++i) {
        foes[i].category = 100;
        foes[i].type = &kind;
        foes[i].stateFlags = 0x2000000;
        foes[i].stagePosition.x = float(i * 2);
        foes[i].stagePosition.z = -8;
    }
    for (bool learned : {false, true}) {
        activeSkills[0] = learned ? GrapplingHookCombo : 0;
        for (int model : {0, 6, 9}) {
            resetStrike();
            motions[114].modelId = model;
            fighter.recentButtons = ButtonY;
            fighter.contact = &foes[0];
            playerAttack58(&fighter);
            assert(fighter.animation == 114 && fighter.attack.hookRequested == learned);
            played = fighter.events;
            assert(hitFlags() == (model == 9 ? 0xc0004u : (model == 6 ? 0x10000u : 0u) + (learned ? 5u : 3u)));
        }
    }
    for (int mode = 0; mode < 3; ++mode) {
        resetStrike();
        motions[114].modelId = 0;
        playerAttack58(&fighter);
        for (int i = 0; i < 4; ++i) {
            fighter.contact = &foes[i];
            fighter.lighting.frame = 29 + i;
            fighter.recentButtons = i == 1 ? ButtonY : 0;
            playerAttack58(&fighter);
        }
        assert(fighter.attack.hookSlot == 1 && fighter.attack.hookTargets[0] == &foes[3]);
        if (mode == 1)
            foes[2].stagePosition.z = 8;
        if (mode == 2)
            foes[2].stateFlags = 0;
        fighter.lighting.frame = 33;
        playerAttack58(&fighter);
        assert(fighter.updateAction == grappleFollowup && !fighter.phase);
        assert(fighter.turnGoal == headingTo(mode ? 2.0f : 4.0f, -8, 0, 0));
        assert((fighter.attack.hookTargets[2] == nullptr) == (mode == 1));
        foes[2].stagePosition.z = -8;
        grappleFollowup(&fighter);
        assert(fighter.animation == 103 && sounds == 1 && fighter.interactionItem == &hook);
        fighter.flags |= AnimationEnded;
        grappleFollowup(&fighter);
        assert(fighter.animation == 104 && fighter.phase == 2);
        fighter.lighting.frame = 13;
        grappleFollowup(&fighter);
        assert(!released);
        ++fighter.lighting.frame;
        grappleFollowup(&fighter);
        assert(released == 1 && sounds == 3);
        fighter.lighting.frame = 22;
        grappleFollowup(&fighter);
        grappleFollowup(&fighter);
        assert(fighter.phase == 4 && fighter.animation == 207);
        status = mode ? GrappleAttached : GrappleFailed;
        grappleFollowup(&fighter);
        assert(fighter.phase == 5 && fighter.animation == 204);
        fighter.lighting.frame = 20;
        fighter.flags |= AnimationEnded;
        fighter.buttons = mode == 0 ? 0 : mode == 1 ? ButtonX : ButtonX | LeftTrigger;
        grappleFollowup(&fighter);
        assert(fighter.action == (mode == 0 ? 3 : mode == 1 ? 60 : 18));
    }
}

static void specialStrikes()
{
    for (int bank : {0, 85, 9}) {
        resetStrike();
        motions[141].bank = bank;
        fighter.stateFlags = 16;
        playerSpecial(&fighter);
        int deadline = bank == 0 ? 47 : bank == 85 ? 57 : 45;
        assert(fighter.animation == 141 && blend == 6 && fighter.attack.followFrame == deadline);
        target.category = 100;
        target.type = &type;
        target.stateFlags = 0x2000000;
        fighter.contact = &target;
        playerSpecial(&fighter);
        assert(fighter.phaseFrame == 1 && fighter.attack.specialTarget == &target);
        fighter.lighting.frame = deadline - 1;
        playerSpecial(&fighter);
        assert(fighter.phaseFrame == 1);
        ++fighter.lighting.frame;
        playerSpecial(&fighter);
        assert(fighter.phaseFrame == 2);
        fighter.buttons = ButtonX;
        playerSpecial(&fighter);
        assert(dispatched == 1 && fighter.action == 60);
    }
    for (int frame : {38, 39, 50, 51}) {
        resetStrike();
        fighter.action = 59;
        slidingStrike(&fighter);
        fighter.queuedInput = 1;
        fighter.lighting.frame = frame;
        slidingStrike(&fighter);
        assert(fighter.action == (frame == 39 || frame == 50 ? 58 : 59));
    }
    resetStrike();
    slidingStrikeWithWeapon5(&fighter);
    fighter.lighting.frame = 2;
    slidingStrikeWithWeapon5(&fighter);
    assert(fighter.movement.z == -15 && fighter.slideSpeed == 15 * 0.95f);
    for (int model : {0, 6, 9}) {
        resetStrike();
        motions[134].modelId = model;
        fighter.stateFlags = 2;
        proneStrike(&fighter);
        assert(fighter.animation == 134 && blend == 9 && !(fighter.stateFlags & 2));
        assert(fighter.events->frame == (model == 0 ? 25 : model == 6 ? 1 : 38));
    }
}

ActorFrameEvent landingEvents[1], longFallEvents[1];
static int casts, shotMode, voice, warps, clips;
static Vec4 positions[2], directions[2];
static float angles[3];

void playActorVoice(Actor *actor, int sound)
{
    assert(actor == &fighter);
    voice = sound;
}
static int targetTurns;
void turnTowardTarget(Actor *actor) { assert(actor == &fighter); ++targetTurns; }
Task *createKWarp(ModelLighting *model)
{
    assert(model == &fighter.lighting);
    ++warps;
    return nullptr;
}
int clipActorStep(Actor *actor, const Vec4 *start, Vec4 *step)
{
    assert(actor == &fighter && start == &fighter.warp.destination);
    if (++clips == 2)
        step->z = -3;
    return 0;
}
int correctActorCeiling(Actor *actor, const Vec4 *at, short only)
{
    assert(actor == &fighter && at == &fighter.lighting.position && only);
    return 0;
}
void shootCharm(Actor *actor, int mode, float heading)
{
    assert(actor == &fighter && casts < 3);
    shotMode = mode;
    angles[casts++] = heading;
}
void launchCharm(Actor *actor, int mode, Vec4 *origin, Vec4 *dir)
{
    assert(actor == &fighter && mode == CharmDive && casts < 2);
    positions[casts] = *origin;
    directions[casts++] = *dir;
}

static void charmAttacks()
{
    startPlayer(bs06Combo);
    pressX(bs06Combo, false, 17, 2, 117);
    assert(fighter.attack.window->firstFrame == 42);
    bs06Combo(&fighter);
    assert(played == lists[9]);
    reset(false);
    bs06Combo(&fighter);
    fighter.pressedButtons = ButtonX;
    fighter.lighting.frame = 17;
    bs06Combo(&fighter);
    assert(fighter.attack.window->firstFrame == 17 && fighter.animation == 117);
    resetStrike();
    fighter.flags = AnchorsSet;
    bs06Attack58(&fighter);
    assert(played == lists[10] && fighter.phase == 2 && !(fighter.flags & AnchorsSet));
    fighter.lighting.frame = 49;
    bs06Attack58(&fighter);
    assert(!casts);
    ++fighter.lighting.frame;
    bs06Attack58(&fighter);
    assert(casts == 3 && shotMode == CharmSpread && !angles[0]);
    assert(angles[1] > 0.39f && angles[1] == -angles[2]);
    casts = 0;
    resetStrike();
    fighter.cameraSlot = &view;
    fighter.lighting.rotation.y = 3.1415927f;
    fighter.stickSpeed = 2;
    fighter.buttons = RightTrigger;
    selectBs06Combo(&fighter);
    assert(fighter.updateAction == bs06DelayedShot && played == lists[11]);
    fighter.lighting.frame = 50;
    fighter.updateAction(&fighter);
    assert(casts == 1 && shotMode == CharmDelayed);
    resetStrike();
    casts = 0;
    bs06Special(&fighter);
    fighter.lighting.frame = 28;
    bs06Special(&fighter);
    assert(!casts);
    ++fighter.lighting.frame;
    bs06Special(&fighter);
    assert(casts == 2 && voice == 15 && sounds == 1);
    assert(positions[0].y == -70 && positions[1].y == -110);
    assert(positions[0].x < 0 && positions[1].x > 0 && directions[1].y == -1);
    fighter.flags |= AnimationEnded;
    bs06Special(&fighter);
    assert(fighter.action == 16 && fighter.animation == 135);

    for (int height : {180, 181}) {
        resetStrike();
        casts = 0;
        bs06AirAttack(&fighter);
        fighter.lighting.motionFrame = 7;
        bs06AirAttack(&fighter);
        assert(!casts);
        fighter.lighting.motionFrame = 8;
        fighter.flags |= ActorLanded;
        fighter.landingPosition.y = (float)height;
        bs06AirAttack(&fighter);
        assert(casts == 1 && voice == 16 && sounds == 1);
        assert(positions[0].y == -120 && positions[0].z == -50 && directions[0].y == 1);
        assert(fighter.phase == 3 && fighter.animation == 106);
        assert(fighter.events == (height > 180 ? longFallEvents : landingEvents));
    }
}

static void warpAction()
{
    for (int next : {19, 57, 60}) {
        resetStrike();
        clips = 0;
        fighter.buttons = RightTrigger;
        fighter.lockTarget = &target;
        target.position = {0, 0, -100, 1};
        bs06Warp(&fighter);
        assert(voice == 24 && fighter.phase == 1 && (fighter.flags & ActorInEvent));
        bs06Warp(&fighter);
        assert(fighter.warp.destination.z == -12 && !fighter.stagePosition.z);
        fighter.flags |= AnimationEnded;
        bs06Warp(&fighter);
        assert(fighter.stagePosition.z == -15 && fighter.previousPosition.z == -15);
        assert(fighter.lighting.position.z == -15 && !(fighter.flags & ActorInEvent));
        fighter.lighting.frame = 32;
        fighter.pressedButtons = ButtonX;
        fighter.stickSpeed = next == 60 ? 0 : 2;
        fighter.buttons |= ButtonA;
        fighter.recentButtons = next == 57 ? ButtonA | ButtonB : 0;
        bs06Warp(&fighter);
        assert(fighter.action == next);
    }
    assert(warps == 3);
}

int enemyMode;
static int roll, blank, turns;
int randomBelow(int limit)
{
    assert((limit == 100 || limit == 5 || limit == 3) && roll < limit);
    return roll;
}
void fireBlank(Actor *actor) { assert(actor == &fighter); ++blank; }
void turnTowardStick(Actor *actor, float limit)
{
    assert(actor == &fighter && limit == 0.013962635f);
    ++turns;
}

static void gunAttacks()
{
    reset(false);
    fighter.buttons = ButtonA;
    enemyMode = 1;
    readBs18Guard(&fighter);
    assert(fighter.buttons == ButtonA);
    enemyMode = 0;
    readBs18Guard(&fighter);
    assert(!fighter.buttons);
    fighter.combatFlags = AlertStance;
    for (roll = 94; roll <= 95; ++roll) {
        readBs18Guard(&fighter);
        assert(fighter.buttons == (roll == 94 ? ButtonB : 0));
    }

    for (int count = 1; count <= 6; ++count) {
        for (bool player : {true, false}) {
            if (!player && count == 6)
                continue;
            reset(player);
            fighter.actionBlends = blends;
            roll = count - 1;
            ActorAction attack = player ? bs18Attack58 : bs18Volley;
            attack(&fighter);
            assert(fighter.phase == 1 && fighter.animation == 121 && blend == 6);
            assert(fighter.combatFlags & InhibitPatrolAction);
            assert(fighter.cameraMode == (player ? 6 : 0));
            turns = 0;
            for (int i = 1; i <= count; ++i) {
                fighter.pressedButtons = i < count || count == 6 ? ButtonX : 0;
                attack(&fighter);
                attack(&fighter);
                assert(played == lists[i == 1 ? 9 : 10]);
                if (player)
                    assert(fighter.shotsLeft == 6 - i - (i < count));
                fighter.flags |= AnimationEnded;
                attack(&fighter);
                assert(fighter.animation == (i < count ? 122 : 123));
            }
            assert(!fighter.cameraMode && (fighter.lighting.motionFlags & 1));
            assert(turns == (player ? count * 3 : 0));
            fighter.flags |= AnimationEnded;
            attack(&fighter);
            assert(played == lists[11] && fighter.action == 3 && !fighter.stateFlags);
            assert(!(fighter.combatFlags & InhibitPatrolAction) && !(fighter.flags & 0x30));
        }
    }

    for (int variant : {-2, -1, 0}) {
        reset(false);
        fighter.actionBlends = blends;
        fighter.attackVariant = variant;
        bs18SingleShot(&fighter);
        assert(fighter.animation == (variant < 0 ? 11 : 126));
        bs18SingleShot(&fighter);
        blank = 0;
        for (int frame : {33, 34, 35}) {
            fighter.lighting.frame = frame;
            bs18SingleShot(&fighter);
            assert(blank == (variant < 0 && frame >= 34));
            if (variant == -1)
                assert(played->frame == 34 && played->type == FrameSound);
            else
                assert(played == lists[variant < 0 ? 16 : 14]);
        }
        fighter.flags |= AnimationEnded;
        bs18SingleShot(&fighter);
        assert(!fighter.attackVariant && fighter.action == 3);
    }

    reset(false);
    fighter.actionBlends = blends;
    bs18Special(&fighter);
    bs18Special(&fighter);
    for (int i = 29; i <= 41; ++i) {
        fighter.lighting.frame = i;
        bs18Special(&fighter);
    }
    assert(played == lists[13] && fighter.movement.z == -44);

    reset(true);
    bs18Combo(&fighter);
    assert(played == lists[14] && fighter.attack.window->firstFrame == 19);
    reset(true);
    bs18Attack59(&fighter);
    assert(played == lists[8] && fighter.attack.window->firstFrame == 33);
    for (int i : {29, 30, 45, 46}) {
        fighter.lighting.frame = i;
        float speed = fighter.slideSpeed;
        bs18Attack59(&fighter);
        assert(fighter.slideSpeed == (i == 30 || i == 45 ? speed * 0.92f : speed));
    }
}

static int duelHit;
int hitPlayerBody(Actor *actor)
{
    assert(actor == &fighter);
    return duelHit;
}

static void duelDecisions()
{
    for (auto decide : {choosePl20Chain, choosePl01Chain, chooseThreeHitChain, chooseBs01Chain}) {
        bool shortChain = decide == chooseThreeHitChain;
        bool sixHits = decide == chooseBs01Chain;
        int miss = decide == choosePl01Chain ? 30 : 50;
        int down = decide == choosePl20Chain ? 70 : 50;
        for (int i = 0; i < (sixHits ? 5 : shortChain ? 2 : 3); ++i) {
            for (duelHit = 0; duelHit < 2; ++duelHit) {
                int limit = duelHit ? 95 : i == 0 ? miss : 30;
                if (sixHits)
                    limit = duelHit ? (i < 3 ? 97 : 95) : (i ? 50 : 70);
                for (roll = limit; roll <= limit + 1; ++roll) {
                    reset(false);
                    fighter.phase = i + 1;
                    fighter.behaviorPhase = 2 * i;
                    fighter.lighting.frame = first.firstFrame - 1;
                    fighter.combatFlags = InhibitPatrolAction;
                    decide(&fighter);
                    assert(!fighter.buttons && fighter.behaviorPhase == 2 * i + duelHit);
                    fighter.lighting.frame = first.firstFrame;
                    int hit = duelHit;
                    duelHit = 0;
                    decide(&fighter);
                    duelHit = hit;
                    if (roll > limit) {
                        assert(fighter.behaviorPhase == 100 && !fighter.buttons);
                        decide(&fighter);
                        assert(!(fighter.combatFlags & InhibitPatrolAction));
                    } else {
                        assert(fighter.behaviorPhase == 2 * i + 2 && (fighter.buttons & ButtonX));
                        assert(!!(fighter.buttons & Down) == (!i && !shortChain && !sixHits && roll > down));
                    }
                }
            }
        }
    }
    for (auto follow : {readDuelFollowup, readBs01Followup}) {
        reset(false);
        fighter.attackVariant = 1;
        fighter.lighting.frame = 27;
        follow(&fighter);
        assert(!fighter.buttons);
        fighter.alertState = 8;
        fighter.lighting.frame = 26;
        follow(&fighter);
        assert(!fighter.buttons);
        fighter.lighting.frame = 27;
        follow(&fighter);
        assert(fighter.buttons == ButtonX && !fighter.attackVariant);
    }
}

static void advanceDuel(ActorAction combo, ActorAction decide, int clip)
{
    fighter.lighting.frame = fighter.attack.window->firstFrame;
    decide(&fighter);
    fighter.pressedButtons = fighter.buttons;
    assert(fighter.pressedButtons & ButtonX);
    combo(&fighter);
    assert(!fighter.phaseFrame && fighter.animation == clip);
    fighter.buttons = fighter.pressedButtons = 0;
}

static void duelChains()
{
    duelHit = 1;
    for (auto combo : {pl20DuelCombo, pl01DuelCombo}) {
        bool pl20 = combo == pl20DuelCombo;
        auto decide = pl20 ? choosePl20Chain : choosePl01Chain;
        for (bool down : {false, true}) {
            reset(false);
            combo(&fighter);
            assert(fighter.animation == 116 && fighter.phase == 1 && played == lists[8]);
            roll = (pl20 ? 70 : 50) + int(down);
            advanceDuel(combo, decide, 118);
            assert(fighter.attack.window->firstFrame == (pl20 ? 24 : down ? 18 : 13));
            advanceDuel(combo, decide, down ? pl20 ? 124 : 119 : 120);
            assert(played == lists[9]);
            if (!down) {
                advanceDuel(combo, decide, pl20 ? 126 : 122);
                assert(played == lists[10]);
            }
            fighter.lighting.frame = 16;
            combo(&fighter);
            if (down && pl20)
                assert(played[3].type == FrameDamage && played[3].value == 20);
            else
                assert(played == lists[down ? 12 : 11]);
            if (down || pl20)
                assert(fighter.movement.z < 0);
        }
    }

    for (int choice : {70, 71}) {
        reset(false);
        pl02DuelCombo(&fighter);
        roll = 0;
        advanceDuel(pl02DuelCombo, chooseThreeHitChain, 117);
        fighter.lighting.frame = fighter.attack.window->firstFrame;
        chooseThreeHitChain(&fighter);
        fighter.pressedButtons = fighter.buttons;
        roll = choice;
        pl02DuelCombo(&fighter);
        assert(fighter.animation == 118);
        fighter.buttons = fighter.pressedButtons = 0;
        fighter.flags |= AnimationEnded;
        pl02DuelCombo(&fighter);
        assert(fighter.animation == 119);
        if (choice == 71) {
            played = nullptr;
            for (int i = 1; i < 30; ++i)
                pl02DuelCombo(&fighter);
            assert(!played && fighter.animation == 119 && fighter.attack.delay == 29);
        }
        pl02DuelCombo(&fighter);
        assert(fighter.animation == (choice == 71 ? 121 : 120));
        fighter.lighting.frame = 4;
        fighter.movement.z = 0;
        pl02DuelCombo(&fighter);
        assert(fighter.damage == (choice == 71 ? 50 : 20) && fighter.damage == fighter.impactTime);
        assert(fighter.movement.z == (choice == 71 ? -50 : -7));
    }
}

static void pairedStrikes()
{
    for (auto combo : {bs13Combo, bs19Attack59}) {
        for (bool player : {true, false}) {
            reset(player);
            fighter.actionBlends = blends;
            fighter.lighting.rotation.y = 1;
            target.position = {0, 0, -100, 1};
            combo(&fighter);
            assert(fighter.animation == 117 && fighter.slideSpeed == 8);
            combo(&fighter);
            fighter.flags |= AnimationEnded;
            combo(&fighter);
            assert(fighter.animation == 118 && played == lists[9]);
            assert(fighter.lighting.rotation.y == (combo == bs19Attack59 && player ? 1 : 0));
            fighter.lighting.frame = 10;
            combo(&fighter);
            assert(played == lists[10] && fighter.slideSpeed == 7.8f);
            fighter.lighting.frame = 11;
            fighter.flags |= AnimationEnded;
            combo(&fighter);
            assert(fighter.slideSpeed == 7.8f && fighter.action == 3);
        }
    }
    for (auto slide : {bs13Special, bs19Slide}) {
        reset(false);
        fighter.actionBlends = blends;
        slide(&fighter);
        for (int frame = 1; frame <= 38; ++frame) {
            fighter.lighting.frame = frame;
            float before = fighter.movement.z;
            slide(&fighter);
            bool moving = (slide == bs19Slide && frame <= 14) || (frame >= 26 && frame <= 37);
            assert((fighter.movement.z < before) == moving && played == lists[8]);
        }
        fighter.flags |= AnimationEnded;
        slide(&fighter);
        assert(fighter.action == 3);
    }

    reset(true);
    fighter.actionBlends = blends;
    targetTurns = 0;
    bs19Attack58(&fighter);
    assert(aim == 1 && played == lists[14]);
    for (int frame : {38, 39}) {
        fighter.lighting.frame = frame;
        bs19Attack58(&fighter);
        assert(targetTurns == 2);
    }
    reset(true);
    bs19Combo(&fighter);
    assert(fighter.attack.window->firstFrame == 68 && fighter.attack.window->lastFrame == 78);
    for (int frame : {40, 41, 51, 52}) {
        float before = fighter.movement.z;
        fighter.lighting.frame = frame;
        bs19Combo(&fighter);
        assert((fighter.movement.z < before) == (frame == 41 || frame == 51));
    }

    reset(false);
    fighter.combatFlags = AlertStance;
    readBs19Guard(&fighter);
    assert(fighter.buttons == ButtonB);
    fighter.combatFlags = 0;
    readBs19Guard(&fighter);
    assert(!fighter.buttons);
}

static void bossChainChoices()
{
    // Probabilities are percentages. Exercise every roll for the initial
    // length, including the fallthrough from routes 60 and 70 into 80.
    struct Route {
        ActorAction decide;
        int route, two, three, four, five;
    };
    const Route routes[] = {
        {chooseBs21Chain, 10, 15, 45, 70, 100},
        {chooseBs21Chain, 20, 20, 70, 100, 100},
        {chooseBs21Chain, 30, 0, 0, 100, 100},
        {chooseBs22Chain, 10, 15, 55, 100, 100},
        {chooseBs22Chain, 20, 10, 45, 100, 100},
        {chooseBs22Chain, 30, 5, 25, 55, 100},
        {chooseBs22Chain, 40, 0, 20, 50, 100},
        {chooseBs22Chain, 50, 0, 0, 40, 55},
        {chooseBs22Chain, 60, 0, 0, 20, 60},
        {chooseBs22Chain, 70, 0, 0, 20, 60},
        {chooseBs22Chain, 80, 0, 0, 20, 60}
    };
    duelHit = 0;
    for (auto &r : routes) {
        for (roll = 0; roll < 100; ++roll) {
            reset(false);
            fighter.attackVariant = r.route;
            fighter.lighting.frame = first.firstFrame - 1;
            r.decide(&fighter);
            assert(fighter.behaviorPhase == r.route && !fighter.buttons);
            int length = 1 + (roll >= r.two) + (roll >= r.three) + (roll >= r.four) + (roll >= r.five);
            assert(fighter.attackVariant == length);
        }
    }
    for (int route : {10, 80}) {
        int odds = route == 80 ? 95 : 80;
        for (roll = odds - 1; roll <= odds; ++roll) {
            reset(false);
            fighter.behaviorPhase = route;
            fighter.attackVariant = 1;
            duelHit = 1;
            chooseBs22Chain(&fighter);
            assert(fighter.behaviorPhase == route + 1);
            duelHit = 0;
            fighter.lighting.frame = first.firstFrame;
            chooseBs22Chain(&fighter);
            assert(fighter.attackVariant == (roll == odds ? 1 : route == 80 ? 5 : 3));
            assert(fighter.behaviorPhase == (roll == odds ? 100 : route + 2));
        }
    }
    const char *inputs[] = {"XX", "DD", "DXX", "XXD", "XXXX", "DX", "DDX", "DDDX"};
    for (int i = 0; i < 8; ++i) {
        reset(false);
        fighter.behaviorPhase = (i + 1) * 10;
        fighter.combatFlags = InhibitPatrolAction;
        fighter.lighting.frame = first.firstFrame;
        fighter.attackVariant = 5;
        fighter.phase = 1;
        for (const char *key = inputs[i]; *key; ++key) {
            fighter.buttons = 0;
            chooseBs22Chain(&fighter);
            assert(fighter.buttons == unsigned(*key == 'X' ? ButtonX : ButtonX | Down));
            ++fighter.phase;
        }
        chooseBs22Chain(&fighter);
        assert(fighter.behaviorPhase != 100);
        ++fighter.phase;
        chooseBs22Chain(&fighter);
        assert(fighter.behaviorPhase == 100);
        chooseBs22Chain(&fighter);
        assert(!fighter.combatFlags);
    }
    for (int route : {10, 20, 30}) {
        for (int alternate : {0, 1}) {
            reset(false);
            fighter.attackVariant = route;
            fighter.phase = 1;
            fighter.lighting.frame = first.firstFrame;
            roll = 99;
            chooseBs21Chain(&fighter);
            assert(fighter.buttons == ButtonX);
            fighter.buttons = 0;
            fighter.phase = 2;
            target.stateFlags = 0x4000;
            duelHit = 1;
            roll = alternate ? 9 : 10;
            chooseBs21Chain(&fighter);
            duelHit = 0;
            if (alternate && route != 30) {
                assert(fighter.queuedInput == 0x20000 && fighter.behaviorPhase == 100);
            } else if (route == 10) {
                assert(fighter.buttons == ButtonX);
                fighter.phase = 3;
                chooseBs21Chain(&fighter);
                assert(fighter.queuedInput == 2);
            } else if (route == 20) {
                assert(fighter.queuedInput == 4);
            } else {
                assert(fighter.queuedInput == 0x20000);
                targetTurns = 0;
                chooseBs21Chain(&fighter);
                assert(targetTurns == 1);
            }
        }
    }
    target.stateFlags = 0;
}

static void bs21Strikes()
{
    ActorAttachment other = {};
    for (bool paired : {false, true}) {
        reset(false);
        fighter.actionBlends = blends;
        fighter.attachment = &attachment;
        attachment.secondary = paired ? &other : nullptr;
        targetTurns = 0;
        bs21Charge(&fighter);
        assert(fighter.animation == 191 && played == lists[13] && targetTurns == 1);
        assert(attachment.captureTrail && other.captureTrail == paired);
        fighter.flags |= AnimationEnded;
        bs21Charge(&fighter);
        assert(fighter.animation == 192 && played == lists[14] && targetTurns == 2);
        assert(!attachment.captureTrail && !other.captureTrail);
        for (int frame : {13, 14}) {
            fighter.lighting.frame = frame;
            bs21Charge(&fighter);
            assert(fighter.slideSpeed == (frame == 13 ? 15 : 13.5f));
        }
        fighter.flags |= AnimationEnded;
        bs21Charge(&fighter);
        assert(fighter.action == 3 && !fighter.combatFlags);
    }
    attachment.secondary = nullptr;
    type.character = 106;
    actions[58] = bs21Attack58;
    for (int frame : {-1, 0, 34, 35, 36, 37, 60, 61}) {
        reset(false);
        fighter.actionBlends = blends;
        fighter.attachment = &attachment;
        fighter.action = 59;
        bs21Attack59(&fighter);
        assert(fighter.animation == 115 && fighter.events == lists[7]);
        fighter.lighting.frame = frame;
        fighter.queuedInput = 2;
        bs21Attack59(&fighter);
        assert((fighter.movement.z < 0) == (frame >= 0 && frame <= 36));
        assert((fighter.action == 58) == (frame >= 35 && frame <= 60));
        if (fighter.action == 58) {
            fighter.updateAction(&fighter);
            assert(fighter.animation == 114 && blend == 3 && fighter.events[1].frame == 8);
        }
    }
}

static void bs22Strikes()
{
    const struct Route {
        const char *buttons;
        int clips[5];
    } routes[] = {
        {"XXX", {116, 119, 120}},
        {"XDD", {116, 118, 118}},
        {"XDXX", {116, 118, 119, 120}},
        {"DXXD", {117, 119, 118, 120}},
        {"DXXXX", {117, 119, 118, 119, 120}},
        {"DDX", {117, 118, 120}},
        {"DDDX", {117, 118, 118, 120}},
        {"DDDDX", {117, 118, 118, 118, 120}}
    };
    const int openings[] = {26, 29, 30, 33, 255};
    const int starts[] = {8, 21, 9, 4, 28};
    for (ActorAction combo : {bs22GuardCombo, bs22Combo}) {
        bool guard = combo == bs22GuardCombo;
        for (auto &r : routes) {
            reset(!guard);
            fighter.lighting.rotation.y = 3.1415927f;
            fighter.cameraSlot = &view;
            for (int index = 0; r.buttons[index]; ++index) {
                bool back = r.buttons[index] == 'D';
                fighter.buttons = guard ? (back ? Down : 0) : RightTrigger;
                fighter.stickSpeed = !guard && back ? 2 : 0;
                fighter.pressedButtons = index ? ButtonX : 0;
                if (index)
                    fighter.lighting.frame = fighter.attack.window->firstFrame;
                combo(&fighter);
                int clip = r.clips[index];
                assert(fighter.phase == index + 1 && fighter.animation == clip);
                assert(fighter.attack.window->firstFrame == openings[clip - 116]);
                fighter.lighting.frame = 1;
                fighter.pressedButtons = 0;
                combo(&fighter);
                assert(played[0].frame == starts[clip - 116]);
                assert(hitFlags() == (clip == 120 ? 0x100002u : 0x100000u));
            }
        }
    }

    startPlayer(bs22Combo);
    fighter.lighting.frame = 26;
    fighter.queuedInput = 2;
    fighter.pressedButtons = ButtonX;
    bs22Combo(&fighter);
    assert(fighter.action == 58 && restored == 1);

    type.character = 107;
    actions[58] = bs22Attack58;
    for (int frame : {23, 24, 35, 36}) {
        reset(false);
        fighter.action = 59;
        bs22Attack59(&fighter);
        assert(fighter.animation == 115 && fighter.events == lists[7]);
        fighter.lighting.frame = frame;
        fighter.queuedInput = 2;
        bs22Attack59(&fighter);
        assert((fighter.action == 58) == (frame == 24 || frame == 35));
    }
    for (bool cancel : {false, true}) {
        reset(true);
        fighter.actionBlends = blends;
        fighter.attachment = &attachment;
        targetTurns = 0;
        bs22Attack58(&fighter);
        assert(fighter.animation == 114 && attachment.captureTrail && targetTurns == 1);
        fighter.lighting.frame = 53;
        bs22Attack58(&fighter);
        assert(fighter.animation == 114 && targetTurns == 2);
        fighter.pressedButtons = cancel ? ButtonB : 0;
        fighter.lighting.frame = 54;
        bs22Attack58(&fighter);
        assert(fighter.phase == (cancel ? 100 : 2) && targetTurns == (cancel ? 2 : 3));
        assert(fighter.animation == (cancel ? 114 : 121));
        if (!cancel) {
            assert(hitFlags() == 0x1081);
            assert(played[2].frame == 18 && played[2].type == FrameDamage && played[2].value == 40);
        }
        fighter.flags |= AnimationEnded;
        bs22Attack58(&fighter);
        assert(fighter.action == 3 && !attachment.captureTrail);
        assert(bool(fighter.flags & AnchorsSet) == cancel);
    }
}

static void slidingChains()
{
    for (bool last : {false, true}) {
        ActorAction combo = last ? bs17Combo : bs16Combo;
        reset(false);
        combo(&fighter);
        assert(fighter.animation == 116 && played == lists[8]);
        int moveFrame = last ? 20 : 19;
        for (int phase = 2; phase <= 3; ++phase) {
            fighter.pressedButtons = ButtonX;
            fighter.lighting.frame = phase == 2 ? (last ? 41 : 35) : (last ? 17 : 25);
            combo(&fighter);
            assert(fighter.phase == phase && fighter.animation == 115 + phase);
            assert(fighter.attack.hitPlayer == phase - 1);
            fighter.pressedButtons = 0;
            if (phase == (last ? 3 : 2)) {
                assert(fighter.slideSpeed == (last ? 8 : 4));
                for (int frame = moveFrame - 1; frame <= moveFrame + 7; ++frame) {
                    float speed = fighter.slideSpeed;
                    fighter.lighting.frame = frame;
                    combo(&fighter);
                    assert(played == lists[7 + phase]);
                    bool moves = frame >= moveFrame && frame < moveFrame + 7;
                    assert(fighter.slideSpeed == (moves ? speed * 0.9f : speed));
                }
            }
        }
    }
}

static void bs01Strikes()
{
    for (bool player : {false, true}) {
        reset(player);
        fighter.cameraSlot = &view;
        bs01Combo(&fighter);
        assert(fighter.animation == 116 && played == lists[8]);
        pressX(bs01Combo, false, 13, 2, 117);
        assert(fighter.attack.hitPlayer == 1 && fighter.slideSpeed == 5);
        pressX(bs01Combo, false, 15, 3, 118);
        assert(fighter.attack.hitPlayer == 2 && played == lists[9]);
        pressX(bs01Combo, false, 39, 4, 116);
        assert(!fighter.attack.hitPlayer && played == lists[10]);
        for (int frame = 5; frame <= 12; ++frame) {
            float speed = fighter.slideSpeed;
            fighter.lighting.frame = frame;
            bs01Combo(&fighter);
            assert(played == lists[8] && fighter.slideSpeed == (frame == 5 ? speed : speed * 0.9f));
        }
        pressX(bs01Combo, false, 13, 5, 117);
        pressX(bs01Combo, false, 15, 6, 119);
        bs01Combo(&fighter);
        assert(played == lists[11] && !fighter.attack.hitPlayer);
    }

    reset(false);
    enemyMode = 1;
    readBs01Guard(&fighter);
    assert(!fighter.buttons);
    enemyMode = 0;
    readBs01Guard(&fighter);
    assert(fighter.buttons == ButtonB);
    for (auto strike : {bs01DirectionalAttack, bs01Rush}) {
        reset(false);
        fighter.actionBlends = blends;
        strike(&fighter);
        if (strike == bs01Rush) {
            assert(fighter.animation == 88 && fighter.slideSpeed == 10 && hitFlags() == 641);
            for (int frame = 5; frame <= 24; ++frame) {
                float speed = fighter.slideSpeed;
                fighter.lighting.frame = frame;
                strike(&fighter);
                bool moves = frame >= 6 && frame <= 23;
                assert(fighter.slideSpeed == (moves ? speed * 0.94f : speed));
            }
            fighter.flags |= AnimationEnded;
            strike(&fighter);
            assert(fighter.animation == 91 && fighter.phase == 2);
        } else {
            assert(fighter.animation == 85 && voice == 24 && hitFlags() == 576);
        }
        fighter.flags |= AnimationEnded;
        strike(&fighter);
        assert(fighter.action == 3 && !(fighter.combatFlags & InhibitPatrolAction));
    }
}

static void bs02Decisions()
{
    struct Route {
        int variant, entry;
        int clips[4], limits[3];
    };
    const Route routes[] = {
        { 1, 0,    {117, 117, 116},      {70, 30}},
        {10, 0,    {117, 116, 121, 119}, {70, 65, 50}},
        {20, Up,   {116, 117, 116},      {80, 30}},
        {30, Up,   {116, 121, 121, 119}, {80, 40, 70}},
        {40, Down, {121, 121, 119},      {80, 65}}
    };
    for (const Route &route : routes) {
        reset(false);
        fighter.attackVariant = route.variant;
        fighter.buttons = route.entry;
        bs02GuardCombo(&fighter);
        assert(fighter.animation == route.clips[0]);
        for (int i = 0; i < 3 && route.limits[i]; ++i) {
            fighter.buttons = 0;
            fighter.lighting.frame = fighter.attack.window->firstFrame - 1;
            chooseBs02Chain(&fighter);
            assert(!fighter.buttons && fighter.behaviorPhase == route.variant + i);
            ++fighter.lighting.frame;
            roll = route.limits[i] + 1;
            chooseBs02Chain(&fighter);
            assert(!fighter.buttons && fighter.behaviorPhase == 100);
            fighter.behaviorPhase = route.variant + i;
            --roll;
            chooseBs02Chain(&fighter);
            bool up = (route.variant == 10 && !i) || (route.variant == 30 && i < 2);
            assert(fighter.buttons == unsigned(up ? Up | ButtonX : ButtonX));
            fighter.pressedButtons = ButtonX;
            bs02GuardCombo(&fighter);
            assert(fighter.animation == route.clips[i + 1]);
        }
        if (fighter.animation == 119)
            assert(fighter.phase == 5 && fighter.attack.window->firstFrame == 20);
        fighter.phase = 5;
        fighter.combatFlags = InhibitPatrolAction;
        chooseBs02Chain(&fighter);
        assert(fighter.behaviorPhase == 100);
        chooseBs02Chain(&fighter);
        assert(!(fighter.combatFlags & InhibitPatrolAction));
    }
    reset(false);
    readBs02Guard(&fighter);
    assert(!fighter.buttons);
    fighter.combatFlags = AlertStance;
    readBs02Guard(&fighter);
    assert(fighter.buttons == ButtonB);
}

static void bs02Player()
{
    for (bool forward : {false, true}) {
        for (bool slide : {false, true}) {
            startPlayer(bs02Combo, forward);
            assert(played == (forward ? bs02Forward : bs02Opening));
            pressX(bs02Combo, slide, forward ? 17 : 15, 2, slide ? (forward ? 121 : 116) : 117);
            if (slide) {
                pressX(bs02Combo, false, forward ? 20 : 17, 3, 121);
                for (int frame = 16; frame <= 17; ++frame) {
                    float speed = fighter.slideSpeed;
                    fighter.lighting.frame = frame;
                    bs02Combo(&fighter);
                    assert(played == bs02Slide && fighter.slideSpeed == (frame == 16 ? speed * 0.94f : speed));
                }
                pressX(bs02Combo, false, 20, 4, 119);
                bs02Combo(&fighter);
                assert(played == bs02Finish && fighter.attack.window->firstFrame == 60);
            } else {
                pressX(bs02Combo, false, 15, forward ? 3 : 2, 116);
                assert(played == bs02Opening);
            }
        }
    }
    for (int cancel : {0, 1, 2}) {
        startPlayer(bs02Attack58);
        if (cancel != 1)
            pressX(bs02Attack58, false, 20, 2, 121);
        fighter.lighting.frame = 20;
        fighter.buttons = cancel ? RightTrigger | ButtonA : 0;
        fighter.stickSpeed = 2;
        fighter.pressedButtons = ButtonX;
        bs02Attack58(&fighter);
        if (cancel)
            assert(fighter.action == 19);
        else
            assert(fighter.animation == 119 && fighter.phase == 4);
    }
    for (bool player : {false, true}) {
        reset(player);
        type.character = 87;
        bs02Special(&fighter);
        assert(fighter.animation == 118 && blend == 8 && aim == 1);
        fighter.queuedInput = 2;
        fighter.stateFlags |= 2;
        fighter.lighting.lastFrame = 100;
        fighter.lighting.motionFrame = fighter.lighting.lastFrame * 0.6f;
        bs02Special(&fighter);
        assert(played == bs02SpecialEvents && fighter.action == 60);
        ++fighter.lighting.motionFrame;
        bs02Special(&fighter);
        assert(fighter.action == (player ? 58 : 60));
    }
}

static void bs05Attacks()
{
    for (bool player : {false, true}) {
        ActorAction combo = player ? bs05Combo : bs05GuardCombo;
        reset(player);
        combo(&fighter);
        assert(played == lists[8] && fighter.animation == 116 && fighter.attack.window->lastFrame == 27);
        fighter.lighting.frame = 16;
        fighter.pressedButtons = ButtonX;
        combo(&fighter);
        assert(fighter.animation == 116 && fighter.attack.nextPhase == 2);
        fighter.pressedButtons = 0;
        ++fighter.lighting.frame;
        combo(&fighter);
        assert(fighter.animation == 117 && fighter.phase == 2);
        combo(&fighter);
        assert(played == lists[9] && fighter.attack.readInput == idleActor);
    }

    reset(true);
    bs05Combo(&fighter);
    fighter.queuedInput = 1;
    fighter.lighting.frame = 17;
    fighter.pressedButtons = ButtonX;
    bs05Combo(&fighter);
    assert(fighter.action == 58);

    for (auto strike : {bs05Strike, bs05Rush, bs05AlternateAttack}) {
        reset(false);
        fighter.actionBlends = blends;
        targetTurns = 0;
        strike(&fighter);
        if (strike == bs05Strike) {
            assert(fighter.animation == 119 && played == lists[11] && !targetTurns);
        } else {
            bool rush = strike == bs05Rush;
            assert(fighter.animation == (rush ? 191 : 120) && targetTurns == 1);
            fighter.flags |= AnimationEnded;
            strike(&fighter);
            assert(played == lists[14] && fighter.animation == (rush ? 192 : 121));
            assert(fighter.movement.z == (rush ? -25 : 0) && targetTurns == 2);
            if (rush) {
                fighter.flags |= AnimationEnded;
                strike(&fighter);
                assert(fighter.animation == 193 && fighter.movement.z == -47.5f);
            }
        }
        fighter.flags |= AnimationEnded;
        strike(&fighter);
        assert(fighter.action == 3 && !(fighter.combatFlags & InhibitPatrolAction));
    }
}

short currentStage;
int randomInt() { return roll; }

static void bs06Decisions()
{
    for (int hit : {0, 1}) {
        int threshold = hit ? 95 : 50;
        for (roll = threshold; roll <= threshold + 1; ++roll) {
            reset(false);
            fighter.phase = 1;
            fighter.lighting.frame = first.firstFrame - 1;
            duelHit = hit;
            chooseBs06Chain(&fighter);
            assert(!fighter.buttons && fighter.behaviorPhase == hit);
            duelHit = 0;
            ++fighter.lighting.frame;
            chooseBs06Chain(&fighter);
            assert(fighter.buttons == (roll == threshold ? ButtonX : 0));
            assert(fighter.behaviorPhase == (roll == threshold ? 2 : 100));
        }
    }
    reset(false);
    roll = 79;
    enemyMode = 0;
    readBs06Guard(&fighter);
    assert(fighter.buttons == ButtonB);
    ++roll;
    readBs06Guard(&fighter);
    assert(!fighter.buttons);

    // Expected indices for a starting position at the origin. Both
    // stages must keep point seven when no strictly farther point exists.
    const int selected[][8] = {{1, 3, 1, 5, 3, 7, 3, 7}, {1, 2, 3, 4, 7, 3, 2, 7}};
    for (int stage : {4, 6, 7}) {
        currentStage = stage;
        int group = stage == 4;
        for (int i = 0; i < 8; ++i) {
            reset(false);
            fighter.actionBlends = blends;
            sounds = 0;
            roll = 16 + i;
            bs06EnemyWarp(&fighter);
            assert(fighter.warp.point == i && fighter.warp.group == group);
            assert(fighter.animation == 123 && sounds == 1 && voice == 24);
            fighter.flags |= AnimationEnded;
            bs06EnemyWarp(&fighter);
            assert(fighter.animation == 120 && sounds == 3);
            Vec4 point = stage == 7 ? Vec4{} : bs06WarpPoints[group][selected[group][i]];
            assert(fighter.position.x == point.x && fighter.position.y == point.y);
            assert(fighter.position.z == point.z && fighter.lighting.position.z == point.z);
            assert(fighter.stagePosition.x == point.x && fighter.stagePosition.y == point.y);
            fighter.flags |= AnimationEnded;
            bs06EnemyWarp(&fighter);
            assert(fighter.action == 3 && !(fighter.combatFlags & 0x10040));
        }
    }
    currentStage = 0;
}

static void enemyCombos()
{
    struct Choice {
        ActorAction decide;
        int clip, frame[3], miss[3];
    };
    Choice choices[] = {
        {chooseEm02Type52Combo, 118, {16, 24}, {50, 10}},
        {chooseEm02Type53Combo, 117, {30, 30}, {50, 50}},
        {chooseEm04Type98Combo, 118, {16, 24}, {50, 10}},
        {chooseEm04Type99Combo, 117, {30, 30}, {10, 10}},
        {chooseEm10Combo, 117, {14, 20}, {50, 50}},
        {chooseEm23Combo, 117, {14, 20}, {50, 50}},
        {chooseEm03Combo, 117, {18, 13, 18}, {50, 10, 10}},
        {chooseEm28Combo, 117, {18, 13, 18}, {50, 10, 10}}
    };
    for (auto &choice : choices) {
        for (int i = 0; i < 3 && choice.frame[i]; ++i) {
            for (int hit : {0, 1}) {
                for (int n = 0; n < 100; ++n) {
                    reset(false);
                    fighter.behaviorPhase = 4 * i;
                    fighter.contact = hit ? &target : nullptr;
                    fighter.lighting.frame = choice.frame[i] - 1;
                    choice.decide(&fighter);
                    assert(fighter.behaviorPhase == 4 * i + hit);
                    fighter.contact = nullptr;
                    ++fighter.lighting.frame;
                    roll = n;
                    choice.decide(&fighter);
                    bool follow = n < (hit ? 90 : choice.miss[i]);
                    assert(fighter.behaviorPhase == (follow ? 4 * i + 2 : 100));
                    if (!follow)
                        continue;
                    roll = 99;
                    choice.decide(&fighter);
                    bool last = i == 2 || !choice.frame[i + 1];
                    assert(fighter.buttons == ButtonX && fighter.behaviorPhase == (last ? 100 : 4 * i + 3));
                    if (!last) {
                        fighter.animation = choice.clip + i;
                        choice.decide(&fighter);
                        assert(fighter.behaviorPhase == 4 * (i + 1));
                    }
                }
            }
        }
    }
    reset(false);
    roll = 2;
    chooseEm07Combo(&fighter);
    fighter.lighting.lastFrame = 31;
    fighter.lighting.motionFrame = 15;
    chooseEm07Combo(&fighter);
    assert(fighter.behaviorPhase == 1 && !fighter.buttons);
    fighter.lighting.motionFrame += 0.5f;
    chooseEm07Combo(&fighter);
    assert(fighter.behaviorPhase == 2 && fighter.buttons == ButtonX);
    fighter.animation = 117;
    chooseEm07Combo(&fighter);
    roll = 4;
    chooseEm07Combo(&fighter);
    assert(fighter.behaviorPhase == 5);
    for (int variant : {0, 1, 2}) {
        reset(false);
        fighter.attackVariant = variant;
        fighter.attack.window = &first;
        fighter.lighting.motionFrame = first.firstFrame;
        chooseEm29Combo(&fighter);
        chooseEm29Combo(&fighter);
        assert(fighter.behaviorPhase == 2 && bool(fighter.buttons) == bool(variant));
        fighter.buttons = 0;
        fighter.animation = 117;
        chooseEm29Combo(&fighter);
        chooseEm29Combo(&fighter);
        chooseEm29Combo(&fighter);
        assert(fighter.behaviorPhase == 5 && bool(fighter.buttons) == (variant == 2) && tracking == 5);
    }
}

static void blockDecisions()
{
    struct Block {
        ActorAction decide;
        int id, chance;
    };
    Block tests[] = {
        {chooseEm02Block, 0, 80}, {chooseEm10Block, 0, 75}, {chooseEm23Block, 0, 90},
        {chooseEm11Block, 21, 30}, {chooseEm11Block, 22, 70}, {chooseEm11Block, 0, 0},
        {chooseEm05Block, 29, 80}, {chooseEm05Block, 17, 70},
        {chooseEm18Block, 15, 80}, {chooseEm18Block, 17, 70},
        {chooseEm00Block, 15, 80}, {chooseEm00Block, 17, 70}
    };
    reset(false);
    fighter.combatFlags = AlertStance;
    for (auto &test : tests) {
        type.attachmentId = test.id;
        enemyMode = 1;
        fighter.buttons = ButtonX;
        test.decide(&fighter);
        assert(fighter.buttons == ButtonX);
        enemyMode = 0;
        for (roll = 0; roll < 100; ++roll) {
            test.decide(&fighter);
            assert(fighter.buttons == (roll < test.chance ? ButtonB : 0));
        }
    }
    type.attachmentId = 24;
    fighter.buttons = ButtonA;
    chooseEm05Block(&fighter);
    assert(fighter.buttons == ButtonA);
    chooseEm18Block(&fighter);
    assert(fighter.buttons == ButtonA);
    chooseEm00Block(&fighter);
    assert(!fighter.buttons);
}

static void guardStrikes()
{
    for (ActorAction run : {em03Combo, em28Combo}) {
        reset(false);
        run(&fighter);
        assert(fighter.animation == 116 && played == lists[8]);
        fighter.recentButtons = ButtonX;
        fighter.lighting.frame = 18;
        run(&fighter);
        assert(fighter.animation == 117 && fighter.phase == 2);
        fighter.lighting.frame = 13;
        run(&fighter);
        assert(fighter.animation == 118 && fighter.phase == 3);
        assert(played == lists[9] && fighter.movement.z == -8.5f);
    }
    for (bool directional : {false, true}) {
        startPlayer(em28Combo);
        fighter.recentButtons = ButtonX;
        pressX(em28Combo, false, 18, 2, 117);
        pressX(em28Combo, directional, 13, directional ? 5 : 3, directional ? 120 : 118);
        fighter.recentButtons = 0;
        em28Combo(&fighter);
        assert(played == lists[directional ? 12 : 10]);
    }
}

static void lunges()
{
    for (ActorAction run : {em10Combo, em23GuardCombo}) {
        for (int choice : {70, 71}) {
            reset(false);
            fighter.attack.nextWindow = nullptr;
            run(&fighter);
            assert(fighter.animation == 116 && fighter.attack.window->firstFrame == 14);
            pressX(run, false, 14, 2, 117);
            pressX(run, false, 20, 3, 118);
            fighter.flags |= AnimationEnded;
            roll = choice;
            run(&fighter);
            if (choice == 71) {
                assert(fighter.animation == 119 && played == lists[16]);
                fighter.flags |= AnimationEnded;
                run(&fighter);
            }
            assert(fighter.animation == 120 && played == lists[10]);
            fighter.lighting.frame = 17;
            run(&fighter);
            assert(fighter.movement.z == -11);
            fighter.lighting.frame = 18;
            run(&fighter);
            assert(fighter.movement.z == -11);
        }
        reset(false);
        fighter.buttons = Up;
        run(&fighter);
        assert(fighter.animation == 121 && played == lists[11]);
        fighter.lighting.frame = 11;
        run(&fighter);
        assert(fighter.movement.z == -12);
        fighter.lighting.frame = 12;
        run(&fighter);
        assert(fighter.movement.z == -12);
        pressX(run, false, 19, 4, 122);
        run(&fighter);
        assert(played == lists[12] && fighter.movement.z == -24 && fighter.slideSpeed == 12 * 0.94f);
    }
    startPlayer(em23Combo, true);
    assert(fighter.animation == 121);
    pressX(em23Combo, false, 19, 4, 122);
    for (bool directional : {false, true}) {
        startPlayer(em23Combo);
        pressX(em23Combo, false, 14, 2, 117);
        pressX(em23Combo, directional, 20, 3, directional ? 121 : 118);
        if (directional)
            pressX(em23Combo, false, 19, 4, 122);
        else
            assert(fighter.attack.window->firstFrame == 40);
    }
}

static void guardSpecials()
{
    reset(false);
    fighter.flags = 0x100;
    fighter.viewHeading = 0.0f;
    fighter.lighting.rotation.y = 1.0f;
    guardWallJump(&fighter);
    assert(fighter.animation == 142 && fighter.wall.jumpSpeed == 7 && !fighter.lighting.rotation.y);
    fighter.flags |= AnimationEnded;
    guardWallJump(&fighter);
    assert(played == wallJumpEvents && fighter.movement.z == -7);
    assert(fighter.action == 18 && fighter.animation == 135 && !(fighter.flags & AnchorsSet));

    reset(false);
    em02Special(&fighter);
    assert(fighter.animation == 141 && blend == 8 && fighter.events[4].value == 12);
    reset(false);
    em04Special(&fighter);
    assert(fighter.animation == 141 && blend == 8 && fighter.events[4].value == 14);
    for (int hz : {50, 60}) {
        resetStrike();
        gameFlags = hz == 50 ? Timing50Hz : 0;
        em23Attack58(&fighter);
        assert(fighter.animation == 126 && (fighter.combatFlags & InhibitPatrolAction));
        fighter.flags |= AnimationEnded;
        for (int i = 0; i < hz - 1; ++i)
            em23Attack58(&fighter);
        assert(fighter.animation == 127 && fighter.movement.z == -6 * (hz - 1));
        em23Attack58(&fighter);
        assert(fighter.animation == 128 && fighter.attack.holdTime == hz);
        assert(fighter.slideSpeed == 5.6f && fighter.movement.z == -6 * hz - 5.6f);
        for (int i = 1; i < 18; ++i) {
            fighter.lighting.frame = i;
            em23Attack58(&fighter);
        }
        assert(!fighter.slideSpeed);
        fighter.flags |= AnimationEnded;
        em23Attack58(&fighter);
        assert(fighter.action == 3 && !(fighter.combatFlags & InhibitPatrolAction));
    }
    gameFlags = 0;
    for (bool chord : {false, true}) {
        resetStrike();
        target.category = 100;
        em23Special(&fighter);
        fighter.contact = &target;
        fighter.lighting.frame = 50;
        fighter.recentButtons = ButtonX | (chord ? ButtonA | ButtonB : 0);
        em23Special(&fighter);
        assert(fighter.phaseFrame == 1 && fighter.attack.specialTarget == &target && fighter.events[4].value == 10);
        fighter.contact = nullptr;
        fighter.lighting.frame = 51;
        em23Special(&fighter);
        assert(fighter.action == (chord ? 57 : 60) && !fighter.phase);
    }
    for (int frame : {4, 5, 38, 39, 50, 51, 56, 57}) {
        resetStrike();
        type.character = 80;
        em23Attack59(&fighter);
        fighter.lighting.frame = frame;
        fighter.queuedInput = 1;
        em23Attack59(&fighter);
        assert(fighter.movement.z == (frame > 4 && frame <= 56 ? -13 : 0));
        assert(fighter.action == (frame >= 39 && frame <= 50 ? 58 : 60));
    }
}

int main()
{
    windows();
    interrupts();
    sequences();
    playerChains();
    hookTargets();
    specialStrikes();
    charmAttacks();
    warpAction();
    gunAttacks();
    duelDecisions();
    duelChains();
    pairedStrikes();
    bossChainChoices();
    bs21Strikes();
    bs22Strikes();
    slidingChains();
    bs01Strikes();
    bs02Decisions();
    bs02Player();
    bs05Attacks();
    bs06Decisions();
    enemyCombos();
    blockDecisions();
    guardStrikes();
    lunges();
    guardSpecials();
}
