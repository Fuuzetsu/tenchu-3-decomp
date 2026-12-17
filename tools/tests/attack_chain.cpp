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
static ActorFrameEvent events[12], *lists[12], *played;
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
void jointPosition(Vec4 *, ModelLighting *, int) { assert(false); }
void approachEnemyHeading(Actor *, float limit)
{
    assert(limit == 1.3962635f);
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
    for (int i = 0; i < 12; ++i)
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

int main()
{
    windows();
    interrupts();
    sequences();
    playerChains();
}
