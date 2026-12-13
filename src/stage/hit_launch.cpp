#include "actor_events.h"
#include "hit_action.h"

void launchHitAction(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *hitBody = damage->source;
    int location = 0;
    int anim, bone, light, cry;
    float yaw;
    switch (actor->phase) {
    case 0:
        actor->phase = actor->stateFlags & 0x200 ? 2 : 1;
        bone = actor->category == 3400 ? 10 : 1;
        beginFallingHit(actor);
        if (actor->combatFlags & 0x40000000)
            ++location;
        light = ~hitBody->damageFlags & 1;
        cry = light ? 10 : 11;
        countFlameHit(actor, hitBody);
        switch (location) {
        default:
            if (!light) {
                anim = 38;
                damage->launchAnimation = 39;
                damage->fallAnimation = 40;
                damage->downAnimation = 43;
                damage->getUpAnimation = 44;
                damage->knockedDown = 1;
                actor->dropSpeed = 13.5f;
                actor->dropAcceleration = 1;
                actor->speedDecay = 24;
                actor->slideSpeed = 0.9f;
            } else {
                anim = 29;
                damage->launchAnimation = 30;
                damage->fallAnimation = 31;
                damage->downAnimation = 43;
                damage->getUpAnimation = 44;
                damage->knockedDown = 1;
                actor->dropSpeed = 13;
                actor->dropAcceleration = 1;
                actor->speedDecay = 15;
                actor->slideSpeed = 0.92f;
            }
            damage->drift = 0;
            damage->landing = landFromHit;
            break;
        case 1:
            if (light) {
                anim = 26;
                damage->launchAnimation = 27;
                damage->fallAnimation = 28;
                damage->downAnimation = 41;
                damage->getUpAnimation = 42;
                damage->knockedDown = 0;
                actor->dropSpeed = 13.5f;
                actor->dropAcceleration = 1;
                actor->speedDecay = -24;
                actor->slideSpeed = 0.9f;
            } else {
                anim = 35;
                damage->launchAnimation = 36;
                damage->fallAnimation = 37;
                damage->downAnimation = 41;
                damage->getUpAnimation = 42;
                damage->knockedDown = 0;
                actor->dropSpeed = 13;
                actor->dropAcceleration = 1;
                actor->speedDecay = -15;
                actor->slideSpeed = 0.92f;
            }
            damage->drift = 0;
            damage->landing = landFromHit;
        }
        yaw = headingTo(&damage->source->position, &actor->stagePosition);
        actor->lighting.rotation.y = actor->combatFlags & 0x40000000 ? wrapAngle(yaw)
                                                                    : wrapAngle(yaw + 3.1415927f);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->combatFlags |= 8;
        if (actor->phase == 2) {
            playHitAnimation(actor, hitBody, damage->launchAnimation, cry, bone, 0);
            actor->lighting.position.y = actor->stagePosition.y;
        } else {
            playHitAnimation(actor, hitBody, anim, cry, bone, 0);
        }
        vibrateAttacker(hitBody);
        slowHitPair(actor, hitBody);
        actor->postAction = moveLaunchedActor;
        actor->launchHeading = actor->lighting.rotation.y;
        damage->landing = landFromHit;
        damage->landingPhase = 0;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            setActorAnchors(actor, 0);
            playActorAnimation(actor, actor->impact.launchAnimation, 0);
            ++actor->phase;
        }
        break;
    case 2:
        damage->landing(actor);
    }
}

void spinningHitAction(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *hitBody = damage->source;
    int location = 0;
    int anim, bone, cry;
    float yaw;
    switch (actor->phase) {
    case 0:
        actor->phase = actor->stateFlags & 0x200 ? 2 : 1;
        bone = actor->category == 3400 ? 10 : 1;
        countFlameHit(actor, hitBody);
        beginFallingHit(actor);
        if (actor->combatFlags & 0x40000000)
            ++location;
        cry = 10;
        switch (location) {
        default:
            anim = 159;
            damage->launchAnimation = 160;
            damage->fallAnimation = 161;
            damage->downAnimation = 43;
            damage->getUpAnimation = 44;
            damage->drift = 1.2915437f;
            damage->knockedDown = 1;
            damage->landing = landFromSpin;
            actor->dropSpeed = 12;
            actor->dropAcceleration = 0.73f;
            actor->speedDecay = 6;
            actor->slideSpeed = 0.994f;
            break;
        case 1:
            anim = 159;
            damage->launchAnimation = 160;
            damage->fallAnimation = 161;
            damage->downAnimation = 43;
            damage->getUpAnimation = 44;
            damage->drift = 1.2915437f;
            damage->knockedDown = 1;
            damage->landing = landFromSpin;
            actor->dropSpeed = 12;
            actor->dropAcceleration = 0.73f;
            actor->speedDecay = -6;
            actor->slideSpeed = 0.994f;
        }
        yaw = headingTo(&damage->source->position, &actor->stagePosition);
        actor->lighting.rotation.y = actor->combatFlags & 0x40000000 ? wrapAngle(yaw)
                                                                    : wrapAngle(yaw + 3.1415927f);
        actor->combatFlags |= 8;
        if (actor->phase == 2) {
            playHitAnimation(actor, hitBody, damage->launchAnimation, cry, bone, 0);
            actor->lighting.position.y = actor->stagePosition.y;
        } else {
            playHitAnimation(actor, hitBody, anim, cry, bone, 0);
        }
        vibrateAttacker(hitBody);
        slowHitPair(actor, hitBody);
        actor->postAction = moveLaunchedActor;
        actor->launchHeading = wrapAngle(actor->lighting.rotation.y + 0.7853982f);
        damage->landingPhase = 0;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, actor->impact.launchAnimation, 0);
            ++actor->phase;
        }
        break;
    case 2:
        damage->landing(actor);
    }
}

void droppedHitAction(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *body = damage->source;
    int soft, cry;
    switch (actor->phase) {
    case 0:
        countFlameHit(actor, body);
        beginFallingHit(actor);
        actor->cameraMode = 17;
        soft = ~body->damageFlags & 1;
        cry = soft ? 10 : 11;
        damage->fallAnimation = 31;
        damage->downAnimation = 43;
        damage->getUpAnimation = 44;
        damage->landing = landFromHit;
        damage->knockedDown = 1;
        damage->drift = 0;
        damage->landingPhase = 0;
        actor->dropSpeed = -6;
        actor->dropAcceleration = 1;
        actor->speedDecay = 0;
        actor->slideSpeed = 0;
        actor->lighting.motionFlags |= 1;
        actor->combatFlags |= 8;
        playHitAnimation(actor, body, 170, cry, 1, 10);
        actor->lighting.position.y = actor->stagePosition.y + 40;
        vibrateAttacker(body);
        slowHitPair(actor, body);
        actor->postAction = moveLaunchedActor;
        actor->launchHeading = actor->lighting.rotation.y;
        ++actor->phase;
        break;
    case 1:
        damage->landing(actor);
    }
}
