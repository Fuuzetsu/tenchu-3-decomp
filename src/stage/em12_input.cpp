#include "actor_contact.h"
#include "actor_events.h"
#include "civilian.h"
#include "em12_actions.h"

int tryEm12Alert(Actor *actor)
{
    int changed = 0;
    if (actor->buttons & LeftThumb) {
        setActorAction(actor, 0);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        changed = 1;
    } else if (actor->buttons & 0x8000000) {
        setActorAction(actor, 3);
        playActorAnimation(actor, 11, 12);
        actor->combatFlags |= InhibitPatrolAction;
        actor->phase = 4;
        changed = 1;
    }
    return changed;
}

int tryEm12Patrol(Actor *actor)
{
    int changed = 0;
    if (actor->buttons & LeftThumb) {
        setActorAction(actor, 3);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        changed = 1;
    } else if (actor->buttons & 0x40000000) {
        setActorAnchors(actor, 0);
        setActorAction(actor, 0);
        playActorAnimation(actor, 11, 10);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        playModelChannel(&actor->lighting, 1, 4, 1);
        playActorVoice(actor, 4);
        actor->phase = 4;
        changed = 1;
    }
    return changed;
}

int tryEm12PatrolInput(Actor *actor)
{
    int changed = 0;
    if (tryEnemyWalk(actor))
        changed = 1;
    return changed;
}

int tryEm12AlertInput(Actor *actor)
{
    if (actor->recentButtons & ButtonX) {
        setActorAction(actor, 60);
        return 1;
    }
    if ((actor->recentButtons & ButtonB) && tryGrabActor(actor))
        return 1;
    if (tryNpc00Movement(actor))
        return 1;
    return 0;
}
