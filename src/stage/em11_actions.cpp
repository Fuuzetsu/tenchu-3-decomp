#include "actor_events.h"
#include "bs03_actions.h"
#include "em11_actions.h"
#include "enemy.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent em11StrikeEvents[] = {
    {16, FrameVisibility, 1, 1}, {16, FrameRandomSound, 1, 0}, {16, FrameDamage, 10, 10},
    {16, FrameBeginAttack, 0, 0x10000}, {21, FrameEndAttack, 0, 0}, {21, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

// Five character types share this action. A zero variant permits a
// second swing, while the explicit variants select a single clip.
void em11Melee(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->combatFlags |= InhibitPatrolAction;
        setActorAnchors(actor, 0);
        actor->phase = actor->attackVariant;
        if (!actor->attackVariant)
            ++actor->phase;
        break;
    case 1:
        playActorAnimation(actor, 116, 10);
        if (randomInt() & 1)
            ++actor->phase;
        else
            actor->phase = 500;
        break;
    case 2:
        playFourAttackEvents(actor);
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            playActorAnimation(actor, 117, 10);
            actor->phase = 500;
        }
        break;
    case 50:
        playActorAnimation(actor, 117, 10);
        actor->phase = 500;
        break;
    case 100:
        playActorAnimation(actor, 118, 10);
        actor->phase = 500;
        break;
    case 150:
        playActorAnimation(actor, 119, 10);
        actor->phase = 500;
        break;
    case 500:
        playFourAttackEvents(actor);
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            finishActorAction(actor, 69);
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}

void em11Volley(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.holdTime = 0;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 116, 5);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 117, 5);
        ++actor->phase;
    case 2:
        turnTowardTarget(actor);
        if (actor->lighting.frame == 30)
            fireEm11Shot(actor, 10);
        if (actor->lighting.frame < (int)(actor->lighting.lastFrame - 1))
            break;
        switch (actor->attack.holdTime) {
        case 0:
            if (randomInt() & 1)
                ++actor->phase;
            break;
        case 1:
            if (randomBelow(100) > 70)
                ++actor->phase;
            break;
        case 2:
            if (randomBelow(100) > 30)
                ++actor->phase;
        }
        break;
    case 3:
        playActorAnimation(actor, 118, 5);
        ++actor->phase;
    case 4:
        if (actor->flags & AnimationEnded) {
            finishActorAction(actor, 69);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->flags &= ~32;
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}

void em11SingleShot(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.holdTime = 0;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 116, 5);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 117, 5);
        ++actor->phase;
    case 2:
        if (actor->lighting.frame == 30)
            fireEm11Shot(actor, 10);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 118, 5);
        ++actor->phase;
    case 3:
        if (actor->flags & AnimationEnded) {
            finishActorAction(actor, 69);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->flags &= ~32;
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}

void em11Strike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.holdTime = 0;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 119, 5);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, em11StrikeEvents);
        if (!(actor->flags & AnimationEnded))
            break;
        releaseActorAnchors(actor);
        finishActorAction(actor, 69);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
    }
}
