#include "actor_events.h"
#include "actor_fall.h"
#include "civilian.h"
#include "guard_stance.h"

int tryGuardAttack(Actor *actor)
{
    if (actor->recentButtons & ButtonX) {
        if (!tryJumpAttack(actor)) {
            if (actor->buttons & LeftTrigger) {
                setActorAction(actor, 18);
                return 1;
            }
            setActorAction(actor, 60);
        }
        return 1;
    }
    if (actor->recentButtons & ButtonB) {
        if (tryGrabActor(actor))
            return 1;
    }
    return 0;
}

int tryPatrolGesture(Actor *actor)
{
    int changed = 0;
    if (actor->buttons & LeftThumb) {
        setActorAnchors(actor, 12);
        setActorAction(actor, 0);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        changed = 1;
    } else if (actor->buttons & 0x8000000) {
        setActorAction(actor, 3);
        playActorAnimation(actor, 1, 8);
        actor->combatFlags |= InhibitPatrolAction;
        actor->phase = 4;
        changed = 1;
    } else if (actor->buttons & 0x10000000) {
        setActorAction(actor, 3);
        playActorAnimation(actor, 165, 12);
        playModelChannel(&actor->lighting, 0, 7, 0);
        playModelChannel(&actor->lighting, 1, 6, 0);
        playActorVoice(actor, 6);
        actor->combatFlags |= InhibitPatrolAction;
        actor->phase = 4;
        changed = 1;
    }
    return changed;
}

int tryAlertGesture(Actor *actor)
{
    unsigned short *voiceId;
    int stance;
    int handled = 0;
    if (actor->buttons & LeftThumb) {
        setActorAction(actor, 3);
        actor->combatFlags |= InhibitPatrolAction | MovementChanging;
        handled = 1;
    } else if (actor->buttons & 0x40000000) {
        switch (actor->lighting.modelId) {
        default:
            setActorAnchors(actor, 0);
            setActorAction(actor, 0);
            playActorAnimation(actor, 11, 10);
            actor->combatFlags |= InhibitPatrolAction | MovementChanging;
            playModelChannel(&actor->lighting, 1, 4, 1);
            playActorVoice(actor, 4);
            actor->phase = 4;
            handled = 1;
            break;
        case 21:
            stance = randomInt() & 1 ? 11 : 121;
            setActorAnchors(actor, 0);
            setActorAction(actor, 0);
            playActorAnimation(actor, stance, 10);
            actor->combatFlags |= InhibitPatrolAction | MovementChanging;
            playModelChannel(&actor->lighting, 1, 4, 1);
            if (stance != 121) {
                voiceId = &actor->type->voices[16];
                playActorSound(*voiceId, actor);
                actor->phase = 4;
            } else {
                actor->phase = 10;
            }
            handled = 1;
            break;
        case 12: case 15: case 18: case 27: case 102: case 103:
            setActorAnchors(actor, 0);
            setActorAction(actor, 0);
            playActorAnimation(actor, 11, 10);
            actor->combatFlags |= InhibitPatrolAction | MovementChanging;
            playModelChannel(&actor->lighting, 1, 4, 1);
            actor->phase = 10;
            handled = 1;
        }
    }
    return handled;
}

int tryPatrolMovement(Actor *actor)
{
    int action;
    if (actor->buttons & Up) {
        action = actor->buttons & BlackButton ? 5 : 4;
        setActorAction(actor, action);
        return 1;
    }
    if (actor->buttons & Left) {
        actor->enemyDelay = 4;
        setActorAction(actor, 9);
        return 1;
    }
    if (actor->buttons & Right) {
        actor->enemyDelay = 4;
        setActorAction(actor, 10);
        return 1;
    }
    if (actor->buttons & LeftTrigger) {
        playActorAnimation(actor, 135, 4);
        setActorAction(actor, 16);
        return 1;
    }
    if (actor->recentButtons & ButtonY) {
        if (useEnemyItem(actor))
            return 1;
    }
    return 0;
}

int tryAlertMovement(Actor *actor)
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
    if (actor->buttons & LeftTrigger) {
        playActorAnimation(actor, 135, 4);
        setActorAction(actor, 16);
        return 1;
    }
    if (actor->recentButtons & ButtonY) {
        if (useEnemyItem(actor))
            return 1;
    }
    return 0;
}

int tryPatrolInput(Actor *actor)
{
    if (tryDirectionalJump(actor))
        return 1;
    if (tryPatrolMovement(actor))
        return 1;
    return 0;
}

int tryAlertInput(Actor *actor)
{
    if (tryGuardAttack(actor))
        return 1;
    if (tryDirectionalJump(actor))
        return 1;
    if (tryAlertMovement(actor))
        return 1;
    return 0;
}
