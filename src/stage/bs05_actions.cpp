#include "attack_target.h"
#include "bs05_actions.h"
#include "enemy.h"
#include "linkage.h"

DATA_SECTION AttackWindow bs05Window = {17, 27, 2};

void readBs05GuardChain(Actor *actor)
{
    if (actor->pressedButtons & ButtonX) {
        actor->attack.animation = 117;
        actor->attack.nextInput = idleActor;
        actor->attack.nextWindow = &bs05Window;
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
        actor->attack.blend = 10;
        actor->attack.hitPlayer = 0;
    }
}

void readBs05Chain(Actor *actor)
{
    if (!tryChainAction(actor) && (actor->pressedButtons & ButtonX)) {
        actor->attack.animation = 117;
        actor->attack.readInput = pollChainAction;
        actor->attack.nextInput = idleActor;
        actor->attack.nextWindow = &bs05Window;
        actor->attack.nextPhase = 2;
        actor->attack.followup = ChainContinue;
        actor->attack.blend = 10;
        actor->attack.hitPlayer = 0;
    }
}

#define BS05_GUARD
#include "bs05_combo.inl"
#undef BS05_GUARD
#include "bs05_combo.inl"

#define START_STRIKE(clip)                           \
    actor->stateFlags |= 0x100;                      \
    actor->flags |= 32;                              \
    actor->combatFlags |= InhibitPatrolAction;       \
    actor->attack.timer = 0;                         \
    actor->attack.step = 0;                          \
    actor->phaseFrame = 0;                           \
    actor->slideSpeed = 25;                          \
    setActorAnchors(actor, 0);                       \
    playActorAnimation(actor, clip, 6);              \
    ++actor->phase

#define FINISH_STRIKE()                              \
    if (!(actor->flags & AnimationEnded))            \
        break;                                       \
    actor->stateFlags &= ~0x100;                     \
    actor->flags &= ~32;                             \
    actor->combatFlags &= ~InhibitPatrolAction;      \
    releaseActorAnchors(actor);                      \
    finishActorAction(actor, 52)

void bs05Strike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_STRIKE(119);
    case 1:
        playFrameEvents(actor, actor->type->eventLists[11]);
        FINISH_STRIKE();
    }
}

void bs05Rush(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_STRIKE(191);
    case 1:
        turnTowardTarget(actor);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 192, 0);
        ++actor->phase;
    case 2:
        playFrameEvents(actor, actor->type->eventLists[14]);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        actor->slideSpeed *= 0.9f;
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 193, 0);
        ++actor->phase;
    case 3:
        FINISH_STRIKE();
    }
}

void bs05AlternateAttack(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        START_STRIKE(120);
    case 1:
        turnTowardTarget(actor);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 121, 0);
        ++actor->phase;
    case 2:
        playFrameEvents(actor, actor->type->eventLists[14]);
        FINISH_STRIKE();
    }
}
