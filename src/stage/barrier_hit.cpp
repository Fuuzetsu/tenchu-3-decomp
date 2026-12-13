#include "actor_events.h"
#include "hit_action.h"
#include "item_manager.h"

// Both reactions replace the source for the fall, but still use the
// original contact for the initial hit animation.
#define LAUNCH_FROM_BARRIER() \
    damage->source = actor; \
    anim = 29; \
    damage->launchAnimation = 30; \
    damage->fallAnimation = 31; \
    damage->downAnimation = 43; \
    damage->getUpAnimation = 44; \
    damage->knockedDown = 1; \
    actor->dropSpeed = 6; \
    actor->dropAcceleration = 1; \
    actor->speedDecay = 15; \
    actor->slideSpeed = 0.92f; \
    damage->drift = 0; \
    damage->landing = landFromHit; \
    actor->postAction = moveLaunchedActor; \
    actor->launchHeading = actor->lighting.rotation.y; \
    damage->landingPhase = 0; \
    actor->combatFlags |= 8; \
    transition = 0; \
    actor->phase = 3

void timedBarrierHitAction(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    WorldItem *body = (WorldItem *)damage->source;
    int transition = 0;
    int anim, cry;
    switch (actor->phase) {
    case 0:
        if (actor->flags & 0x400000) {
            turnActor(actor, 3.1415927f);
            actor->flags &= ~0x400000;
        }
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        if (actor->stateFlags & 0x200) {
            actor->lighting.motionFlags |= 1;
            beginFallingHit(actor);
            cry = 10;
            actor->stateFlags = 0x11200;
            LAUNCH_FROM_BARRIER();
        } else {
            beginStandingHit(actor);
            actor->stateFlags = 0x10000;
            anim = 162;
            cry = 9;
            transition = 3;
            actor->phase = 1;
        }
        actor->flags &= ~ActorInEvent;
        actor->flags |= 0xa0;
        actor->impact.reactionDelay = 0;
        actor->lighting.rotation.x = 0;
        actor->previousHealth = actor->health;
        playHitAnimation(actor, body, anim, cry, 0, transition);
        playModelChannel(&actor->lighting, 0, 3, 1);
        playModelChannel(&actor->lighting, 1, 5, 1);
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 163, 0);
            ++actor->phase;
        }
        break;
    case 2:
        if (body->areaEffect.remaining < 0) {
            actor->stateFlags &= ~0x1000;
            finishActorAction(actor, 17);
        }
        break;
    case 3:
        damage->landing(actor);
    }
}

void barrierHitAction(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *body = damage->source;
    int transition = 0;
    int anim, cry;
    switch (actor->phase) {
    case 0:
        if (actor->flags & 0x400000) {
            turnActor(actor, 3.1415927f);
            actor->flags &= ~0x400000;
        }
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->flags &= ~AttackActive;
        endAttack(actor);
        if ((actor->combatFlags & 0x8000) && actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        endGuard(actor);
        if (actor->stateFlags & 0x200) {
            actor->lighting.motionFlags |= 1;
            beginFallingHit(actor);
            actor->stateFlags = 0x11200;
            cry = 10;
            LAUNCH_FROM_BARRIER();
        } else {
            beginStandingHit(actor);
            actor->stateFlags = 0x10000;
            cry = 10;
            anim = 162;
            transition = 10;
            actor->lighting.motionFlags |= 1;
            actor->phase = 1;
        }
        actor->lighting.rotation.x = 0;
        actor->previousHealth = actor->health;
        playHitAnimation(actor, body, anim, cry, 0, transition);
        actor->flags |= 0xa0;
        actor->flags &= ~ActorInEvent;
        actor->impact.reactionDelay = 0;
        playModelChannel(&actor->lighting, 0, 3, 1);
        playModelChannel(&actor->lighting, 1, 5, 1);
        actor->repeatHit = 0;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        startActorDrop(actor);
        playActorAnimation(actor, 163, 0);
        ++actor->phase;
    case 2:
        if (actor->lighting.motionFrame > actor->lighting.lastFrame * 0.8f) {
            if (actor->source && actor->contactType && (actor->source->damageFlags & 0x20))
                actor->repeatHit = 1;
            if (actor->impact.category == ItemCodeBase + 59) {
                actor->repeatHit = 1;
                actor->impact.category = 0;
            }
        }
        if (!stepActorDrop(actor, 5, 0.2f))
            break;
        finishActorDrop(actor);
        if (actor->repeatHit) {
            startActorDrop(actor);
            playActorAnimation(actor, 163, 0);
            playActorVoice(actor, 8);
            actor->repeatHit = 0;
        } else {
            actor->flags &= ~32;
            actor->lighting.motionFlags &= ~1;
            actor->stateFlags &= ~0x10000;
            releaseHorizontalAnchors(actor);
            finishActorAction(actor, 17);
        }
        break;
    case 3:
        damage->landing(actor);
    }
}
