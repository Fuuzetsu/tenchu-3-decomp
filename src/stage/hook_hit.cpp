#include "actor_events.h"
#include "camera_control.h"
#include "enemy.h"
#include "hit_action.h"
#include "hook_hit.h"
#include "item_loss.h"
#include "item_manager.h"
#include "knockback.h"
#include "grab_action.h"
#include "screen.h"

void hookedActorAction(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *hook = damage->source;
    Actor *master;
    int code;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        beginKnockback(actor, damage);
        countFlameHit(actor, hook);
        actor->lighting.position.y = actor->stagePosition.y;
        if (actor->combatFlags & 0x40000000) {
            damage->launchAnimation = 30;
            damage->fallAnimation = 31;
            damage->downAnimation = 43;
            damage->getUpAnimation = 44;
            damage->knockedDown = 1;
            damage->drift = 0;
        } else {
            damage->launchAnimation = 36;
            damage->fallAnimation = 37;
            damage->downAnimation = 41;
            damage->getUpAnimation = 42;
            damage->knockedDown = 0;
            damage->drift = 0;
        }
        damage->landing = landHookedActor;
        damage->launchOffset = 0;
        code = 0;
        actor->fallDelay = 0;
        setActorAnchors(actor, 0);
        if (actor->stateFlags & 0x200) {
            playActorAnimation(actor, damage->launchAnimation, 0);
            actor->phase = 2;
        } else {
            playActorAnimation(actor, 70, 0);
            actor->phase = 1;
        }
        actor->stateFlags = 0x10801200;
        master = ((WorldItem *)damage->source)->owner;
        damage->angle = headingTo(&master->position, &actor->stagePosition);
        actor->lighting.rotation.y = actor->combatFlags & 0x40000000 ? wrapAngle(damage->angle)
                                                                    : wrapAngle(damage->angle + 3.1415927f);
        damage->drift = wrapAngle(actor->lighting.rotation.y + damage->drift);
        setHookVelocity(actor);
        playActorVoice(actor, 8);
        playHitEffects(actor, hook, 0);
        playModelChannel(&actor->lighting, 0, 3, 1);
        playModelChannel(&actor->lighting, 1, 5, 1);
        damage->count = 0;
        damage->landingPhase = 0;
        shakeCamera(-1, 1, 0, &actor->lighting.position);
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, damage->launchAnimation, 3);
            ++actor->phase;
        }
        break;
    case 2:
        damage->landing(actor);
    }
}

void setHookVelocity(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    Actor *owner = ((WorldItem *)damage->source)->owner;
    actor->dropAcceleration = gameFlags & Timing50Hz ? 50.0f : 60.0f;
    actor->dropAcceleration *= 0.82f;
    actor->dropSpeed = owner->position.y - actor->stagePosition.y;
    actor->dropSpeed /= actor->dropAcceleration;
    actor->speedDecay = distanceXZ(&actor->stagePosition, &owner->position);
    actor->speedDecay -= actor->radius + owner->radius - 10;
    // Only the vertical speed uses the shorter 50 Hz duration.
    actor->dropAcceleration = 60;
    actor->dropAcceleration *= 0.82f;
    actor->speedDecay /= actor->dropAcceleration;
}

void moveHookedActor(Actor *actor)
{
    ActorImpact *hit = &actor->impact;
    addActorMovement(actor, hit->angle, actor->speedDecay);
    if (-(gameFlags & Timing50Hz ? 35.0f : 45.0f) > actor->dropSpeed)
        actor->dropSpeed = -(gameFlags & Timing50Hz ? 35.0f : 45.0f);
    actor->movement.y += actor->dropSpeed;
    actor->dropAcceleration -= gameFlags & Timing50Hz ? 2.4f : 2.0f;
    actor->movement.y -= 0.26f * actor->dropAcceleration;
    if (actor->movement.y > 0) {
        actor->flags |= 0x40000;
        actor->flags &= ~ActorInEvent;
    }
}

void landHookedActor(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *body = damage->source;
    int code = 0;
    switch (damage->landingPhase) {
    case 0:
        actor->stateFlags |= 0x200;
        actor->postAction = moveHookedActor;
        damage->landingPhase = 1;
    case 1:
        if (actor->flags & ActorLanded) {
            actor->flags &= ~0x60000;
            actor->stagePosition.x = actor->landingPosition.x;
            actor->lighting.position.y = actor->landingPosition.y;
            actor->stagePosition.z = actor->landingPosition.z;
            actor->preAction = actor->postAction = idleActor;
            if (damage->landingPhase == 1)
                goto landed;
            damage->landingPhase = 2;
            tryLoseItems(actor);
        }
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
landed:
            releaseHorizontalAnchors(actor);
            setActorAnchors(actor, 0);
            playActorAnimation(actor, actor->impact.fallAnimation, 0);
            actor->flags |= ActorInEvent;
            startActorDrop(actor);
            actor->lighting.motionFlags |= 1;
            actor->stateFlags = 0x801000;
            damage->landingPhase = 3;
            actor->releasePhase = 0;
        }
        break;
    case 3:
        playFrameEvents(actor, thrownLandingEvents);
        if (!stepActorDrop(actor, 5, 0.2f))
            break;
        finishActorDrop(actor);
        actor->flags &= ~ActorInEvent;
        actor->stateFlags = 0x1400;
        actor->lighting.motionFlags &= ~1;
        actor->flags &= ~0x90;
        releaseHorizontalAnchors(actor);
        actor->stateFlags |= 0x400;
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        setKnockdownTime(actor, isPlayerActor(actor) ? 0 : 20);
        ++damage->landingPhase;
    case 4:
        actor->phaseFrame = 0;
        ++damage->landingPhase;
    case 5:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
    }
}
