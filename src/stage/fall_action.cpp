#include "actor_events.h"
#include "actor_fall.h"
#include "enemy.h"
#include "item_use.h"
#include "linkage.h"
#include "save.h"

DATA_SECTION ActorFrameEvent landingEvents[] = {
    {2, FrameEffect, 4, 1}, {2, FrameFootstep, 6, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent longFallEvents[] = {
    {2, FrameEffect, 4, 2}, {2, FrameFootstep, 7, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void stepFallAction(Actor *actor)
{
    int blendFrames;
    ActorFall *fall = &actor->fall;
    float ground;
    switch (actor->phase) {
    case 0:
        blendFrames = 8;
        if (actor->flags & 0x400000) {
            turnActor(actor, 3.1415927f);
            actor->flags &= ~0x400000;
            blendFrames = 0;
        }
        setActorBehavior(actor, 2);
        endAttack(actor);
        endGuard(actor);
        actor->stateFlags = 0x200;
        if (actor->lighting.rotation.x != 0) {
            actor->turnGoal = actor->lighting.rotation.x;
            actor->turnStep = 0.27925268f;
            actor->preAction = levelGrapplePitch;
        }
        if (actor->action == 27)
            releaseActorAnchors(actor);
        else
            copyVector(&actor->lighting.position, &actor->stagePosition);
        fall->startHeight = actor->stagePosition.y;
        if (actor->flags & 0x40) {
            applyForwardOffset(actor, &actor->lighting.position);
            actor->flags &= ~0x40;
        }
        if (actor->action != 27)
            actor->flags &= ~0x80;
        if (!(actor->flags & 0x400)) {
            actor->dropSpeed = 7.7f;
            actor->dropAcceleration = 0.2f;
        }
        actor->lighting.motionFlags &= ~1;
        actor->flags &= 0x7fefdaaf;
        actor->flags |= 0x20;
        playActorAnimation(actor, 63, blendFrames);
        actor->combatFlags &= ~64;
        ++actor->phase;
        if (isPlayerActor(actor)) {
            ground = 300;
            actor->cameraMode = probeActorGround(actor, &ground) ? 11 : 12;
        }
        actor->speedDecay = 0;
        if (!(actor->flags & 0x200000)) {
            actor->fallDelay = -1;
            actor->postAction = advanceFall;
        } else {
            actor->fallDelay = 10;
            actor->postAction = delayFall;
        }
        // The landing and attack checks also run on entry.
    case 1:
        if (actor->flags & ActorLanded) {
            actor->flags &= ~0x260000;
            actor->stateFlags &= ~0x200;
            // Effects use the current model height. The hard landing check
            // below measures the distance to the contact point instead.
            actor->events = fall->startHeight - actor->lighting.position.y < -180.0f
                ? longFallEvents : landingEvents;
            actor->lighting.position.y = actor->landingPosition.y;
            actor->postAction = idleActor;
            if (!(actor->buttons & LeftTrigger) && fall->startHeight - actor->lighting.position.y < -600.0f) {
                setActorAnchors(actor, 0);
                playActorAnimation(actor, 84, 0);
                actor->landingBlend = 68;
                actor->stateFlags |= 0x800000;
                if (isPlayerActor(actor)) {
                    vibrate(actor->playerIndex, 1, 100, 30);
                    if (gameSave.data.difficulty > 1)
                        recordNoise(&actor->lighting.position, 4000000);
                }
            } else {
                playActorAnimation(actor, 70, 0);
                actor->landingBlend = 10;
            }
            ++actor->phase;
            break;
        }
        if (actor->fallDelay < 0 && (actor->buttons & ButtonX)) {
            if (isPlayerActor(actor)) {
                if (tryAirStealthAttack(actor))
                    return;
                if (tryWallKick(actor))
                    return;
            }
            setActorAction(actor, 54);
            return;
        }
        break;
    case 2:
        playFrameEvents(actor, actor->events);
    }
}

void updateFallAttachment(Actor *actor)
{
    switch (actor->type->character) {
    case 86: case 90:
        setAttachmentVisibility(&actor->lighting, 0, 0);
        break;
    default:
        setAttachmentVisibility(&actor->lighting, 1, 0);
    }
}

void playerFallAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->flags &= ~0x2000000;
        updateFallAttachment(actor);
        if (actor->stateFlags & 32) {
            actor->stateFlags &= ~32;
            actor->lighting.rotation.x = 0;
        }
        break;
    case 2:
        if (actor->animation != 84 && actor->lighting.modelId != 43 && (actor->buttons & LeftTrigger)) {
            playActorAnimation(actor, 135, 4);
            setActorAction(actor, 16);
            return;
        }
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            actor->stateFlags &= ~0x200;
            actor->flags &= ~0x80;
            finishActorAction(actor, actor->landingBlend);
            return;
        }
    }
    stepFallAction(actor);
}

void enemyFallAction(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        if (actor->flags & AttackActive)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            actor->stateFlags &= ~0x200;
            actor->flags &= ~0x80;
            finishActorAction(actor, actor->landingBlend);
            return;
        }
    }
    stepFallAction(actor);
}
