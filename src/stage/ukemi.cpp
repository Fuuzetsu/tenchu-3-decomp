#include "actor_events.h"
#include "character.h"
#include "enemy.h"
#include "hit_action.h"
#include "item_use.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION ActorFrameEvent rikimaruRoll[] = {
    {1, FrameSound, 65}, {12, FrameSound, 24}, {20, FrameFootstep, 6}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruReverseRoll[] = {
    {1, FrameSound, 65}, {13, FrameSound, 24}, {20, FrameFootstep, 6}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruUkemi[] = {
    {1, FrameSound, 24}, {24, FrameFootstep, 6}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameRoll[] = {
    {1, FrameSound, 65}, {3, FrameSound, 24}, {30, FrameFootstep, 6}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameReverseRoll[] = {
    {1, FrameSound, 65}, {5, FrameSound, 24}, {30, FrameFootstep, 6}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameUkemi[] = {
    {4, FrameSound, 24}, {19, FrameFootstep, 6}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuRoll[] = {
    {1, FrameSound, 65}, {12, FrameSound, 24}, {19, FrameFootstep, 6}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuReverseRoll[] = {
    {1, FrameSound, 65}, {8, FrameSound, 33}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuUkemi[] = {
    {1, FrameSound, 24}, {17, FrameFootstep, 6}, {-1, FrameEnd, ~0u, ~0u}
};

int canUseUkemi(Actor *actor)
{
    if (!(activeSkills[actor->playerIndex] & Ukemi))
        return 0;
    if (!hasActorAction(actor, 103))
        return 0;
    if ((actor->recentButtons & LeftTrigger) && actor->health > 0)
        return 1;
    return 0;
}

int canRollFromFall(Actor *actor)
{
    if (!(activeSkills[actor->playerIndex] & Ukemi))
        return 0;
    if (!hasActorAction(actor, 104))
        return 0;
    if ((actor->buttons & LeftTrigger) && actor->health > 0)
        return 1;
    return 0;
}

int tryUkemi(Actor *actor)
{
    if (canUseUkemi(actor)) {
        setActorAction(actor, 103);
        actor->preAction = actor->postAction = idleActor;
        return 1;
    }
    return 0;
}

int tryUkemiRoll(Actor *actor)
{
    if (canRollFromFall(actor)) {
        setActorAction(actor, 104);
        actor->preAction = actor->postAction = idleActor;
        return 1;
    }
    return 0;
}

void ukemiAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flameHits = 0;
        actor->stateFlags &= ~0x801200;
        actor->slideSpeed = 12;
        actor->ukemiHeading = actor->stickHeading;
        if (actor->stickHeading == actor->lighting.rotation.y)
            actor->slideSpeed = 0.0f - actor->slideSpeed;
        actor->lighting.motionFlags |= 1;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 237, 0);
        switch (actor->type->character) {
        default: actor->events = rikimaruUkemi; break;
        case Ayame: actor->events = ayameUkemi; break;
        case Tesshu: actor->events = tesshuUkemi;
        }
        setDamageGrace(actor, gameFlags & Timing50Hz ? 25 : 30);
        ++actor->phase;
        break;
    case 1:
        addActorMovement(actor, actor->ukemiHeading, actor->slideSpeed);
        actor->slideSpeed *= 0.94f;
        playFrameEvents(actor, actor->events);
        turnToLockTarget(actor, 0.10471976f);
        if (actor->flags & AnimationEnded) {
            actor->lighting.motionFlags &= ~1;
            releaseHorizontalAnchors(actor);
            resetActorAction(actor, 8, 8);
        }
    }
}

void ukemiRollAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flameHits = 0;
        actor->stateFlags &= ~0x801200;
        actor->flags &= ~0x20a0;
        actor->combatFlags &= ~8;
        actor->flags &= ~0x20b0;
        actor->combatFlags &= ~8;
        if (actor->stateFlags & 0x2000000) {
            actor->stateFlags &= ~0x2000000;
            actor->slideSpeed = 10;
        } else if (actor->stateFlags & 0x20000) {
            actor->stateFlags &= ~0x20000;
            actor->slideSpeed = 20;
        } else {
            actor->slideSpeed = 15;
        }
        actor->lighting.motionFlags |= 1;
        setActorAnchors(actor, 0);
        if (actor->impact.knockedDown) {
            switch (actor->type->character) {
            default: actor->events = rikimaruReverseRoll; break;
            case Ayame: actor->events = ayameReverseRoll; break;
            case Tesshu: actor->events = tesshuReverseRoll;
            }
            playActorAnimation(actor, 239, 0);
            actor->flags |= 0x400000;
        } else {
            switch (actor->type->character) {
            default: actor->events = rikimaruRoll; break;
            case Ayame: actor->events = ayameRoll; break;
            case Tesshu: actor->events = tesshuRoll;
            }
            playActorAnimation(actor, 238, 0);
            actor->slideSpeed = 0.0f - actor->slideSpeed;
        }
        setDamageGrace(actor, gameFlags & Timing50Hz ? 25 : 30);
        ++actor->phase;
        break;
    case 1:
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        actor->slideSpeed *= 0.94f;
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded) {
            if (actor->impact.knockedDown) {
                actor->flags &= ~0x400000;
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            }
            actor->lighting.motionFlags &= ~1;
            releaseHorizontalAnchors(actor);
            resetActorAction(actor, 0, 0);
        }
    }
}
