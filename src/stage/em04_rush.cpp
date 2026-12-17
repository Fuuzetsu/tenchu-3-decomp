#include "attack_target.h"
#include "em04_actions.h"
#include "enemy_behavior.h"
#include "guard_defeat.h"
#include "screen.h"

void em04Rush(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        actor->slideSpeed = 25;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 121, 6);
        ++actor->phase;
    case 1:
        turnTowardTarget(actor);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 122, 0);
        ++actor->phase;
    case 2:
        playFrameEvents(actor, actor->type->eventLists[14]);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        actor->slideSpeed *= 0.9f;
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 123, 0);
        ++actor->phase;
    case 3:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x100;
        actor->flags &= ~32;
        actor->combatFlags &= ~InhibitPatrolAction;
        releaseActorAnchors(actor);
        finishActorAction(actor, 52);
    }
}

void em04BlastRush(Actor *actor)
{
    unsigned contactMask = 0x1000000;
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x100;
        actor->flags |= 32;
        actor->combatFlags |= InhibitPatrolAction;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->slideSpeed = 7;
        actor->phaseFrame = 0;
        actor->lighting.motionFlags &= ~1;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 191, 6);
        actor->actionItem = 0;
        actor->interactionItem = 0;
        giveTwinBlastItems(actor);
        ++actor->phase;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 192, 3);
        ++actor->phase;
    case 2:
        if (isPlayerActor(actor)) {
            turnTowardStick(actor, 0.05235988f);
            contactMask |= 0x2000000;
        } else {
            turnTowardTarget(actor);
        }
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (actor->flags & MovementBlocked) {
            if (++actor->attack.step > (gameFlags & Timing50Hz ? 8 : 10)) {
                retireBlastItems(actor);
                createLargeGuardBlast(actor);
                ++actor->phase;
                break;
            }
        }
        if (actor->combatFlags & contactMask) {
            retireBlastItems(actor);
            createLargeGuardBlast(actor);
            ++actor->phase;
            break;
        }
        if (++actor->attack.timer < (gameFlags & Timing50Hz ? 100 : 120))
            break;
        retireBlastItems(actor);
        createLargeGuardBlast(actor);
        ++actor->phase;
    case 3:
        ++actor->phase;
    }
}
