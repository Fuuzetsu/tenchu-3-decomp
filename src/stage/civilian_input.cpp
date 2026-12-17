#include "actor_events.h"
#include "civilian.h"

int tryEnemyWalk(Actor *actor)
{
    if (actor->buttons & Up) {
        setActorAction(actor, 4);
        return 1;
    }
    if (actor->buttons & Left) {
        actor->enemyDelay = 0;
        setActorAction(actor, 9);
        return 1;
    }
    if (actor->buttons & Right) {
        actor->enemyDelay = 0;
        setActorAction(actor, 10);
        return 1;
    }
    return 0;
}

int tryDirectionalJump(Actor *actor)
{
    if (actor->recentButtons & ButtonA) {
        if (actor->buttons & LeftTrigger) {
            actor->stateFlags &= ~2;
            setActorAction(actor, 17);
            return 1;
        }
        if (actor->buttons & Up) {
            setActorAction(actor, 30);
            return 1;
        }
        if (actor->buttons & Left) {
            setActorAction(actor, 33);
            return 1;
        }
        if (actor->buttons & Right) {
            setActorAction(actor, 34);
            return 1;
        }
        if (actor->buttons & Down) {
            setActorAction(actor, 32);
            return 1;
        }
        setActorAction(actor, 30);
        return 1;
    }
    return 0;
}

int tryNpc00Alarm(Actor *actor)
{
    int changed = 0;
    if (actor->buttons & LeftThumb) {
        setActorAnchors(actor, 0);
        setActorAction(actor, 0);
        actor->combatFlags |= CivilianTransition;
        changed = 1;
    }
    return changed;
}

int tryNpc00Movement(Actor *actor)
{
    int action;
    if (actor->buttons & Up) {
        action = actor->buttons & BlackButton ? 4 : 5;
        setActorAction(actor, action);
        return 1;
    }
    if (actor->buttons & Left) {
        actor->enemyDelay = 0;
        setActorAction(actor, 9);
        return 1;
    }
    if (actor->buttons & Right) {
        actor->enemyDelay = 0;
        setActorAction(actor, 10);
        return 1;
    }
    if (actor->buttons & Down) {
        setActorAction(actor, 1);
        return 1;
    }
    return 0;
}

int tryNpc00Patrol(Actor *actor)
{
    if (tryEnemyWalk(actor))
        return 1;
    return 0;
}

int tryNpc00Escape(Actor *actor)
{
    if (tryNpc00Movement(actor))
        return 1;
    return 0;
}

void stopCivilian(Actor *actor)
{
    WalkingMotion *motion = &actor->walk;
    actor->buttons = 0;
}

int tryCivilianRecovery(Actor *actor)
{
    int changed = 0;
    if (actor->buttons & LeftThumb) {
        setActorAction(actor, 3);
        actor->combatFlags |= CivilianTransition;
        changed = 1;
    } else if (actor->buttons & 0x2000000) {
        setActorAnchors(actor, 0);
        setActorAction(actor, 0);
        playActorAnimation(actor, 173, 20);
        playActorVoice(actor, 4);
        actor->combatFlags |= InhibitPatrolAction;
        actor->phase = 20;
        changed = 1;
    }
    return changed;
}

int tryCivilianMovement(Actor *actor)
{
    int action = 0;
    if (actor->buttons & Up) {
        action = actor->buttons & BlackButton ? 5 : 4;
        setActorAction(actor, action);
        return 1;
    }
    if (actor->buttons & Left) {
        actor->enemyDelay = 0;
        setActorAction(actor, 9);
        return 1;
    }
    if (actor->buttons & Right) {
        actor->enemyDelay = 0;
        setActorAction(actor, 10);
        return 1;
    }
    return 0;
}

int tryEscapeMovement(Actor *actor)
{
    int action = 0;
    if (actor->buttons & Up) {
        action = actor->buttons & BlackButton ? 4 : 5;
        setActorAction(actor, action);
        return 1;
    }
    if (actor->buttons & Left) {
        actor->enemyDelay = 0;
        setActorAction(actor, 9);
        return 1;
    }
    if (actor->buttons & Right) {
        actor->enemyDelay = 0;
        setActorAction(actor, 10);
        return 1;
    }
    if (actor->buttons & Down) {
        setActorAction(actor, 1);
        return 1;
    }
    return 0;
}

int tryCivilianPatrol(Actor *actor)
{
    if (tryDirectionalJump(actor))
        return 1;
    if (tryCivilianMovement(actor))
        return 1;
    return 0;
}

int tryCivilianEscape(Actor *actor)
{
    if (tryDirectionalJump(actor))
        return 1;
    if (tryEscapeMovement(actor))
        return 1;
    return 0;
}

void backAwayCivilian(Actor *actor)
{
    actor->buttons = Down;
}
