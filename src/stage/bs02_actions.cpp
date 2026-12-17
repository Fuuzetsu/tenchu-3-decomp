#include "attack_target.h"
#include "bs02_actions.h"
#include "enemy_behavior.h"
#include "item_use.h"
#include "linkage.h"

// The initial route comes from rollBs02Attack, rollBs02ForwardAttack
// or startBs02BackAttack. Each accepted input advances one step.
#define TRY_FOLLOWUP(limit, command)                                    \
    if (actor->lighting.frame < actor->attack.nextWindow->firstFrame)    \
        break;                                                          \
    if (randomBelow(100) > limit) {                                     \
        actor->behaviorPhase = 100;                                     \
        break;                                                          \
    }                                                                   \
    actor->buttons = command;                                           \
    ++actor->behaviorPhase;                                             \
    break

#define NEXT_INPUT(route, phaseNumber, limit, command)         \
    case route:                                               \
        if (actor->phase < phaseNumber)                        \
            break;                                            \
        TRY_FOLLOWUP(limit, command)

#define WAIT_FOR_END(route, last)                  \
    case route:                                    \
        if (actor->phase > last)                   \
            actor->behaviorPhase = 100;            \
        break

void chooseBs02Chain(Actor *actor)
{
    if (!actor->behaviorPhase)
        actor->behaviorPhase = actor->attackVariant;
    switch (actor->behaviorPhase) {
    case 1: TRY_FOLLOWUP(70, ButtonX);
    NEXT_INPUT(2, 2, 30, ButtonX);
    WAIT_FOR_END(3, 3);

    case 10: TRY_FOLLOWUP(70, ButtonX | Up);
    NEXT_INPUT(11, 2, 65, ButtonX);
    NEXT_INPUT(12, 3, 50, ButtonX);
    WAIT_FOR_END(13, 4);

    case 20: TRY_FOLLOWUP(80, ButtonX);
    NEXT_INPUT(21, 2, 30, ButtonX);
    WAIT_FOR_END(22, 3);

    case 30: TRY_FOLLOWUP(80, ButtonX | Up);
    NEXT_INPUT(31, 2, 40, ButtonX | Up);
    NEXT_INPUT(32, 3, 70, ButtonX);
    WAIT_FOR_END(33, 4);

    case 40: TRY_FOLLOWUP(80, ButtonX);
    NEXT_INPUT(41, 2, 65, ButtonX);
    WAIT_FOR_END(42, 3);
    case 100:
        actor->combatFlags &= ~InhibitPatrolAction;
    }
}

void readBs02Guard(Actor *actor)
{
    if (!enemyMode && (actor->combatFlags & AlertStance))
        actor->buttons = ButtonB;
}

void bs02Special(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->attack.animation = 118;
        actor->attack.startBlend = 8;
        actor->landingBlend = 54;
        actor->events = bs02SpecialEvents;
        actor->phaseFrame = 0;
        setActorAnchors(actor, 0);
        aimPlayerAttack(actor);
    }
    stepCombo(actor);
    if (isPlayerActor(actor) && actor->lighting.motionFrame > actor->lighting.lastFrame * 0.6f) {
        actor->stateFlags &= ~2;
        tryQueuedAttack58(actor);
    }
}

DATA_SECTION AttackWindow bs02OpenWindow = {15, 24, 2};
DATA_SECTION AttackWindow bs02ForwardWindow = {17, 27, 2};
DATA_SECTION AttackWindow bs02SlideWindow = {20, 40, 2};
DATA_SECTION AttackWindow bs02FinishWindow = {60, 60, 2};

#define SET_FOLLOWUP(reader, frames, number, transition)   \
    actor->attack.nextInput = reader;                     \
    actor->attack.nextWindow = &frames;                   \
    actor->attack.nextPhase = number;                     \
    actor->attack.followup = ChainContinue;               \
    actor->attack.blend = transition

// The guard's finisher still uses the slide window. The player
// versions below have a separate frame-60 window for this clip.
void bs02GuardFinish(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 119;
        SET_FOLLOWUP(idleActor, bs02SlideWindow, 5, 16);
    }
}

void bs02GuardSlide(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 121;
        actor->attack.readInput = idleActor;
        SET_FOLLOWUP(bs02GuardFinish, bs02SlideWindow, 4, 10);
        actor->slideSpeed = 6.5f;
    }
}

void bs02GuardThird(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 116;
        SET_FOLLOWUP(idleActor, bs02ForwardWindow, 3, 10);
    }
}

void bs02GuardSecond(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        if ((actor->buttons & Up) && actor->attack.holdTime) {
            actor->attack.animation = 116;
            actor->attack.readInput = idleActor;
            SET_FOLLOWUP(bs02GuardSlide, bs02ForwardWindow, 2, 10);
        } else if (actor->buttons & Up) {
            actor->attack.animation = 121;
            actor->attack.readInput = idleActor;
            SET_FOLLOWUP(bs02GuardSlide, bs02SlideWindow, 2, 12);
            actor->slideSpeed = 6.5f;
        } else {
            actor->attack.animation = 117;
            actor->attack.readInput = idleActor;
            SET_FOLLOWUP(bs02GuardThird, bs02OpenWindow, 2, 8);
        }
    }
}

#define PLAYER_FOLLOWUP(clip, reader, frames, number, transition)  \
    actor->attack.animation = clip;                               \
    actor->attack.readInput = pollChainAction;                    \
    SET_FOLLOWUP(reader, frames, number, transition)

void bs02Third(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        PLAYER_FOLLOWUP(116, idleActor, bs02ForwardWindow, 3, 10);
    }
}

void bs02FinishChain(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        PLAYER_FOLLOWUP(119, idleActor, bs02FinishWindow, 4, 16);
    }
}

void bs02SlideChain(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        PLAYER_FOLLOWUP(121, bs02FinishChain, bs02SlideWindow, 3, 12);
        actor->slideSpeed = 6.5f;
    }
}

void bs02AfterForward(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        if (useDirectionalAttack(actor)) {
            PLAYER_FOLLOWUP(121, bs02SlideChain, bs02SlideWindow, 2, 12);
            actor->slideSpeed = 6.5f;
        } else {
            PLAYER_FOLLOWUP(117, bs02Third, bs02OpenWindow, 2, 8);
        }
    }
}

void bs02RepeatForward(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        PLAYER_FOLLOWUP(116, idleActor, bs02ForwardWindow, 2, 10);
    }
}

void bs02AfterOpening(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        if (useDirectionalAttack(actor)) {
            PLAYER_FOLLOWUP(116, bs02SlideChain, bs02ForwardWindow, 2, 10);
        } else {
            PLAYER_FOLLOWUP(117, bs02RepeatForward, bs02OpenWindow, 2, 8);
        }
    }
}

#define CANCEL_SLIDE()                               \
    actor->attack.followup = ChainAction19;           \
    actor->attack.nextInput = idleActor;              \
    actor->attack.readInput = idleActor

void bs02SlideFinish(Actor *actor)
{
    if ((actor->buttons & RightTrigger) && actor->stickSpeed > 0 && (actor->buttons & ButtonA)) {
        CANCEL_SLIDE();
    } else if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 119;
        actor->attack.readInput = idleActor;
        SET_FOLLOWUP(idleActor, bs02FinishWindow, 4, 16);
    }
}

void bs02RepeatSlide(Actor *actor)
{
    if ((actor->buttons & RightTrigger) && actor->stickSpeed > 0 && (actor->buttons & ButtonA)) {
        CANCEL_SLIDE();
    } else if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 121;
        actor->attack.readInput = idleActor;
        SET_FOLLOWUP(bs02SlideFinish, bs02SlideWindow, 2, 10);
        actor->slideSpeed = 6.5f;
    }
}

#define START_CHAIN(clip, reader, frames)                 \
    actor->attack.animation = clip;                      \
    actor->attack.readInput = reader;                    \
    actor->attack.nextWindow = &frames;                  \
    actor->attack.window = &frames;                      \
    actor->attack.nextPhase = 1

#define START_FORWARD(reader)                            \
    START_CHAIN(116, reader, bs02ForwardWindow);          \
    actor->attack.holdTime = 0;                         \
    actor->attack.blend = 10;                           \
    actor->events = bs02Forward

#define START_SLIDE(reader)                              \
    START_CHAIN(121, reader, bs02SlideWindow);            \
    actor->attack.blend = 12;                           \
    actor->slideSpeed = 6.5f;                           \
    actor->events = bs02Slide

#define START_OPENING(reader)                            \
    START_CHAIN(117, reader, bs02OpenWindow);             \
    actor->attack.holdTime = 1;                         \
    actor->attack.blend = 8;                            \
    actor->events = bs02Opening

// Each version supplies its own opening and chain driver.
#define BS02_GUARD
#include "bs02_chain.inl"
#undef BS02_GUARD
#define BS02_ATTACK58
#include "bs02_chain.inl"
#undef BS02_ATTACK58
#include "bs02_chain.inl"
