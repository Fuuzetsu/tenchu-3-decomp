#include "em06_actions.h"

int tryEm06Attack(Actor *actor)
{
    if (actor->recentButtons & ButtonX) {
        if (actor->buttons & LeftTrigger) {
            setActorAction(actor, 18);
            return 1;
        }
        setActorAction(actor, 60);
        return 1;
    }
    if ((actor->recentButtons & ButtonB) && tryGrabActor(actor))
        return 1;
    return 0;
}

int tryEm06PatrolMove(Actor *actor)
{
    int action;
    if (actor->buttons & Up) {
        action = actor->buttons & BlackButton ? 5 : 4;
        setActorAction(actor, action);
        return 1;
    }
    if (actor->buttons & Left) {
        actor->enemyDelay = 10;
        setActorAction(actor, 9);
        return 1;
    }
    if (actor->buttons & Right) {
        actor->enemyDelay = 10;
        setActorAction(actor, 10);
        return 1;
    }
    return 0;
}

int tryEm06AlertMove(Actor *actor)
{
    int action;
    if (actor->buttons & Up) {
        action = actor->buttons & BlackButton ? 4 : 5;
        setActorAction(actor, action);
        return 1;
    }
    if (actor->buttons & Left) {
        actor->enemyDelay = 10;
        setActorAction(actor, 9);
        return 1;
    }
    if (actor->buttons & Right) {
        actor->enemyDelay = 10;
        setActorAction(actor, 10);
        return 1;
    }
    if (actor->buttons & Down) {
        setActorAction(actor, 1);
        return 1;
    }
    return 0;
}

int tryEm06PatrolInput(Actor *actor)
{
    if (tryEm06PatrolMove(actor))
        return 1;
    return 0;
}

int tryEm06AlertInput(Actor *actor)
{
    if (tryEm06Attack(actor))
        return 1;
    if (tryEm06AlertMove(actor))
        return 1;
    return 0;
}

int tryEm06Alert(Actor *actor)
{
    int changed = 0;
    int bit;
    if (actor->buttons & Back) {
        bit = randomBelow(13) + 19;
        actor->buttons |= 1u << bit;
    }
    if (actor->buttons & LeftThumb) {
        setActorAnchors(actor, 0);
        setActorAction(actor, 0);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        changed = 1;
    }
    return changed;
}

int tryEm06Patrol(Actor *actor)
{
    int changed = 0;
    if (actor->buttons & LeftThumb) {
        setActorAction(actor, 3);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        changed = 1;
    }
    return changed;
}
