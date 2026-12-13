#include "actor_events.h"
#include "enemy.h"
#include "grab_action.h"
#include "item_loss.h"
#include "knockback.h"
#include "screen.h"

// Keep the horizontal contact point on the actor and the height on its model.
#define SNAP_TO_LANDING()                                               \
    actor->stagePosition.x = actor->landingPosition.x;                   \
    actor->lighting.position.y = actor->landingPosition.y;               \
    actor->stagePosition.z = actor->landingPosition.z;                   \
    actor->preAction = actor->postAction = idleActor

#define RESET_ON_CONTACT()                                      \
    actor->flags &= ~0x62000;                                           \
    SNAP_TO_LANDING();                                                  \
    actor->flags |= ActorInEvent

#define FINISH_RISING_HIT()                                             \
    actor->flags &= ~0x80;                                              \
    releaseHorizontalAnchors(actor);                                     \
    playActorAnimation(actor, 41, 0);                                    \
    hit->downAnimation = 41;                                            \
    hit->getUpAnimation = 42;                                           \
    hit->knockedDown = 0;                                               \
    hit->drift = 0;                                                     \
    actor->phaseFrame = 0;                                              \
    setKnockdownTime(actor, isPlayerActor(actor) ? 30 : 60);            \
    ++hit->landingPhase

void landHeavyKnockback(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *body = damage->source;
    int code = 0;
    switch (damage->landingPhase) {
    case 0:
        actor->stateFlags |= 0x200;
        actor->postAction = moveHeavyKnockback;
        damage->landingPhase = 1;
    case 1:
        if (actor->flags & ActorLanded) {
            actor->flags &= ~0x60000;
            releaseActorAnchors(actor);
            SNAP_TO_LANDING();
            if (tryUkemiRoll(actor))
                break;
            tryLoseItems(actor);
            setActorAnchors(actor, 0);
            playActorAnimation(actor, actor->impact.fallAnimation, 0);
            actor->lighting.motionFlags |= 1;
            actor->stateFlags = 0x801000;
            actor->flags |= ActorInEvent;
            damage->landingPhase = 2;
            startActorDrop(actor);
        }
        break;
    case 2:
        playFrameEvents(actor, thrownLandingEvents);
        if (!stepActorDrop(actor, 5, 0.2f))
            break;
        finishActorDrop(actor);
        actor->flags &= ~ActorInEvent;
        actor->stateFlags = 0x1400;
        actor->lighting.motionFlags &= ~1;
        actor->flags &= ~0x90;
        releaseHorizontalAnchors(actor);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->stateFlags |= 0x400;
        setKnockdownTime(actor, isPlayerActor(actor) ? 30 : 60);
        damage->drift = 0;
        ++damage->landingPhase;
    case 3:
        actor->phaseFrame = 0;
        ++damage->landingPhase;
    case 4:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
    }
}

void landFrontHit(Actor *actor)
{
    ActorImpact *hit = &actor->impact;
    switch (hit->landingPhase) {
    case 0:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags |= 8;
            playActorAnimation(actor, 184, 3);
            actor->postAction = moveFirstHit;
            actor->fallDelay = 0;
            ++hit->landingPhase;
        }
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags |= 8;
            actor->flags &= ~ActorInEvent;
            playActorAnimation(actor, 185, 16);
            ++hit->landingPhase;
        }
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags |= 8;
            playActorAnimation(actor, 186, 16);
            actor->impact.reactionDelay = 0;
            ++hit->landingPhase;
        }
    case 3:
        if (actor->flags & ActorLanded) {
            actor->stateFlags &= ~0x200;
            RESET_ON_CONTACT();
            if (tryUkemiRoll(actor))
                break;
            setActorAnchors(actor, 0);
            startActorDrop(actor);
            playActorAnimation(actor, 37, 4);
            actor->lighting.motionFlags |= 1;
            actor->stateFlags = 0x801000;
            hit->landingPhase = 4;
            tryLoseItems(actor);
        }
        break;
    case 4:
        playFrameEvents(actor, thrownLandingEvents);
        if (!stepActorDrop(actor, 5, 0.2f))
            break;
        finishActorDrop(actor);
        actor->stateFlags = 0x1400;
        actor->lighting.motionFlags &= ~1;
        actor->flags &= ~ActorInEvent;
        FINISH_RISING_HIT();
    case 5:
        actor->phaseFrame = 0;
        ++hit->landingPhase;
    case 6:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
    }
}

void landRepeatHit(Actor *actor)
{
    ActorImpact *hit = &actor->impact;
    switch (hit->landingPhase) {
    case 0:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags |= 8;
            playActorAnimation(actor, 185, 24);
            ++hit->landingPhase;
        }
    case 1:
        if (hit->reactionDelay++ > (gameFlags & Timing50Hz ? 12 : 15))
            actor->flags &= ~ActorInEvent;
        if (actor->flags & ActorLanded) {
            actor->stateFlags &= ~0x200;
            RESET_ON_CONTACT();
            if (tryUkemiRoll(actor))
                break;
            setActorAnchors(actor, 0);
            startActorDrop(actor);
            actor->combatFlags |= 8;
            playActorAnimation(actor, 28, 12);
            actor->lighting.motionFlags |= 1;
            actor->stateFlags = 0x1000;
            hit->landingPhase = 2;
            actor->releasePhase = 0;
            tryLoseItems(actor);
        }
        break;
    case 2:
        if (!(actor->combatFlags & 0x40000000))
            addActorMovement(actor, actor->lighting.rotation.y, 6);
        if (!stepActorDrop(actor, 5, 0.2f))
            break;
        finishActorDrop(actor);
        actor->stateFlags = 0x801400;
        actor->lighting.motionFlags &= ~1;
        actor->flags &= ~ActorInEvent;
        FINISH_RISING_HIT();
    case 3:
        actor->phaseFrame = 0;
        ++hit->landingPhase;
    case 4:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
    }
}

void landRearHit(Actor *actor)
{
    ActorImpact *hit = &actor->impact;
    switch (hit->landingPhase) {
    case 0:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags |= 8;
            actor->flags &= ~ActorInEvent;
            playActorAnimation(actor, 184, 3);
            actor->postAction = moveFirstHit;
            actor->fallDelay = 0;
            ++hit->landingPhase;
        }
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags |= 8;
            playActorAnimation(actor, 185, 16);
            ++hit->landingPhase;
        }
        break;
    case 2:
        if (actor->flags & ActorLanded) {
            RESET_ON_CONTACT();
            if (tryUkemiRoll(actor))
                break;
            setActorAnchors(actor, 0);
            startActorDrop(actor);
            actor->combatFlags |= 8;
            playActorAnimation(actor, 28, 12);
            actor->lighting.motionFlags |= 1;
            actor->stateFlags = 0x1000;
            tryLoseItems(actor);
            hit->landingPhase = 3;
        }
        break;
    case 3:
        addActorMovement(actor, actor->lighting.rotation.y, 6);
        if (!stepActorDrop(actor, 5, 0.2f))
            break;
        finishActorDrop(actor);
        actor->stateFlags = 0x801400;
        actor->flags &= ~ActorInEvent;
        actor->lighting.motionFlags &= ~1;
        FINISH_RISING_HIT();
    case 4:
        actor->phaseFrame = 0;
        ++hit->landingPhase;
    case 5:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
    }
}
