#include "actor_events.h"
#include "enemy.h"
#include "grab_action.h"
#include "hit_action.h"
#include "item_loss.h"
#include "model_motion.h"
#include "projection.h"
#include "screen.h"
#include "view.h"

void alignLandingMotion(Actor *actor, int animation)
{
    struct {
        Matrix4 rotation;
        float unused;
        Vec4 offset, inset, point;
        ActorAnimation *motion;
    } s;
    s.motion = &actor->animations[animation];
    actorMotionPosition(&s.point, s.motion->bank, &actor->lighting, s.motion->offset, 0);
    applyRotationY(&s.rotation, &identity, actor->lighting.rotation.y);
    setProjection(&s.rotation);
    transformVector(&s.offset, &s.point);
    s.offset.y = s.offset.w = 0;
    normalizeIntoXYZ(&s.inset, &s.offset);
    scaleXYZInPlace(&s.inset, 4);
    actor->lighting.position.x = actor->landingPosition.x - s.offset.x + s.inset.x;
    actor->lighting.position.z = actor->landingPosition.z - s.offset.z + s.inset.z;
}

void moveLaunchedActor(Actor *actor)
{
    actor->movement.y -= actor->dropSpeed;
    if (-(gameFlags & Timing50Hz ? 35.0f : 45.0f) > actor->dropSpeed)
        actor->dropSpeed = -(gameFlags & Timing50Hz ? 35.0f : 45.0f);
    actor->dropSpeed -= gameFlags & Timing50Hz ? actor->dropAcceleration * 6.0f / 5.0f : actor->dropAcceleration;
    if (actor->movement.y > 0)
        actor->flags |= 0x40000;
    addActorMovement(actor, actor->launchHeading, actor->speedDecay);
    actor->speedDecay *= actor->slideSpeed;
}

void landFromHit(Actor *actor)
{
    ActorImpact *state = &actor->impact;
    CollisionBody *body = state->source;
    switch (state->landingPhase) {
    case 0:
        if (actor->lighting.frame > 12) {
            actor->flags &= ~ActorInEvent;
            ++state->landingPhase;
        }
    case 1: case 2:
        if (actor->flags & ActorLanded) {
            actor->flags &= ~0x60000;
            actor->flags |= ActorInEvent;
            actor->lighting.position.y = actor->landingPosition.y;
            actor->preAction = actor->postAction = idleActor;
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, state->drift);
            state->drift = 0;
            if (tryUkemiRoll(actor))
                break;
            setActorAnchors(actor, 0);
            playActorAnimation(actor, actor->impact.fallAnimation, 0);
            state->landingPhase = 3;
            startActorDrop(actor);
            actor->lighting.motionFlags |= 1;
            actor->stateFlags = 0x801000;
            tryLoseItems(actor);
        }
        break;
    case 3:
        playFrameEvents(actor, thrownLandingEvents);
        if (!stepActorDrop(actor, 5, 0.2f))
            break;
        finishActorDrop(actor);
        actor->flags &= ~ActorInEvent;
        actor->stateFlags = 0x801400;
        actor->lighting.motionFlags &= ~1;
        actor->flags &= ~0x80;
        releaseHorizontalAnchors(actor);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        setKnockdownTime(actor, isPlayerActor(actor) ? 60 : 90);
        ++state->landingPhase;
    case 4:
        actor->phaseFrame = 0;
        ++state->landingPhase;
    case 5:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
    }
}

void landFromSpin(Actor *actor)
{
    ActorImpact *hit = &actor->impact;
    switch (hit->landingPhase) {
    case 0:
        if (actor->lighting.frame >= 10) {
            actor->flags &= ~ActorInEvent;
            ++hit->landingPhase;
        }
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        hit->landingPhase = 2;
    case 2:
        if (actor->flags & ActorLanded) {
            actor->flags &= ~0x60000;
            actor->flags |= ActorInEvent;
            actor->preAction = actor->postAction = idleActor;
            actor->lighting.position.y = actor->landingPosition.y;
            setActorAnchors(actor, 0);
            playActorAnimation(actor, 161, 0);
            alignLandingMotion(actor, 161);
            actor->lighting.motionFlags |= 1;
            startActorDrop(actor);
            actor->stateFlags = 0x801000;
            hit->landingPhase = 3;
            tryLoseItems(actor);
        }
        break;
    case 3:
        if (actor->lighting.frame >= 30 && !(actor->stateFlags & 0x200)) {
            actor->stateFlags = 0x1400;
            actor->flags &= ~0x2080;
            ++hit->landingPhase;
        }
    case 4:
        playFrameEvents(actor, thrownLandingEvents);
        if (!stepActorDrop(actor, 5, 0.2f))
            break;
        finishActorDrop(actor);
        actor->stateFlags = 0x801400;
        actor->lighting.motionFlags &= ~1;
        releaseHorizontalAnchors(actor);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, hit->drift);
        actor->impact.drift = 0;
        playActorAnimation(actor, hit->downAnimation, 0);
        setKnockdownTime(actor, isPlayerActor(actor) ? 60 : 60);
        ++hit->landingPhase;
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
