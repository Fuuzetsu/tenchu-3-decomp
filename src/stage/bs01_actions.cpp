#include "bs01_actions.h"
#include "enemy.h"
#include "linkage.h"
#include "three_hit.h"

DATA_SECTION AttackWindow bs01First = {13, 23, 2};
DATA_SECTION AttackWindow bs01SecondWindow = {15, 35, 2};
DATA_SECTION AttackWindow bs01ThirdWindow = {39, 49, 2};

DATA_SECTION ActorFrameEvent bs01DirectionalEvents[] = {
    {1, FrameEnterEvent, 0, 0}, {46, FrameDamage, 5, 5}, {46, FrameBeginAttack, 576, 0x70000},
    {60, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent bs01RushEvents[] = {
    {0, FrameEnterEvent, 0, 0}, {36, FrameDamage, 5, 5}, {36, FrameBeginAttack, 641, 0x70000},
    {40, FrameLeaveEvent, 0, 0}, {42, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

// The fourth and fifth swings reuse the opener and second clip.
// Only the first two transitions increment the contact field.
#define FOLLOWUP(name, clip, reader, frames, number, contact)     \
    void name(Actor *actor) {                                    \
        if (!tryPlayerChainAction(actor) && (actor->pressedButtons & ButtonX)) { \
            actor->attack.animation = clip;                      \
            actor->attack.nextInput = reader;                    \
            actor->attack.nextWindow = &frames;                  \
            actor->attack.nextPhase = number;                    \
            actor->attack.followup = ChainContinue;              \
            actor->attack.blend = 10;                            \
            contact;                                             \
        }                                                        \
    }

FOLLOWUP(bs01Sixth, 119, idleActor, bs01First, 6, actor->attack.hitPlayer = 0)
FOLLOWUP(bs01Fifth, 117, bs01Sixth, bs01SecondWindow, 5, actor->attack.hitPlayer = 0)
FOLLOWUP(bs01Fourth, 116, bs01Fifth, bs01First, 4, actor->attack.hitPlayer = 0)
FOLLOWUP(bs01Third, 118, bs01Fourth, bs01ThirdWindow, 3, ++actor->attack.hitPlayer)
FOLLOWUP(bs01Second, 117, bs01Third, bs01SecondWindow, 2, ++actor->attack.hitPlayer)

void bs01Combo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->attack.animation = 116;
        actor->attack.readInput = bs01Second;
        actor->attack.nextWindow = &bs01First;
        actor->attack.window = &bs01First;
        actor->attack.counters[3] = 0;
        actor->attack.counters[2] = 0;
        actor->attack.counters[1] = 0;
        actor->attack.counters[0] = 0;
        actor->attack.delay = 0;
        actor->attack.autoAim = 1;
        actor->attack.holdTime = 0;
        actor->attack.hitPlayer = 0;
        actor->attack.blend = 0;
        actor->slideSpeed = 5;
        actor->events = actor->type->eventLists[8];
        break;
    case 2: case 3: case 4: case 5: case 6:
        switch (actor->animation) {
        case 116:
            actor->events = actor->type->eventLists[8];
            if (actor->lighting.frame >= 6 && actor->lighting.frame <= 23) {
                addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
                actor->slideSpeed *= 0.9f;
            }
            break;
        case 117: actor->events = actor->type->eventLists[9]; break;
        case 118: actor->events = actor->type->eventLists[10]; break;
        case 119: actor->events = actor->type->eventLists[11];
        }
    }
    playFrameEvents(actor, actor->events);
    if (isPlayerActor(actor))
        stepAttackChain(actor);
    else
        stepGuardChain(actor);
}

void bs01DirectionalAttack(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 85, 6);
        ++actor->phase;
    case 1:
        playActorVoice(actor, 24);
        ++actor->phase;
    case 2:
        playFrameEvents(actor, bs01DirectionalEvents);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        releaseActorAnchors(actor);
        finishActorAction(actor, 52);
    }
}

void bs01Rush(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->slideSpeed = 10;
        actor->phaseFrame = 0;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 88, 6);
        ++actor->phase;
    case 1:
        playFrameEvents(actor, bs01RushEvents);
        if (actor->lighting.frame >= 6 && actor->lighting.frame <= 23) {
            addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
            actor->slideSpeed *= 0.94f;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        releaseActorAnchors(actor);
        playActorAnimation(actor, 91, 6);
        setJointAnchors(actor);
        ++actor->phase;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        releaseActorAnchors(actor);
        finishActorAction(actor, 52);
    }
}
