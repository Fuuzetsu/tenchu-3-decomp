#include "hit_action.h"
#include "enemy.h"

void playSimpleFlinch(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *body = damage->source;
    int location = 0;
    int anim, bone, soft, cry;
    actor->lighting.rotation.x = 0;
    actor->combatFlags |= 8;
    bone = actor->category == 3400 ? 10 : 1;
    soft = ~body->damageFlags & 1;
    cry = soft ? 8 : 9;
    actor->slideSpeed = 0;
    if (actor->stagePosition.y - 30 > body->segmentEnd.y)
        location = 1;
    if (actor->combatFlags & 0x40000000)
        location |= 2;
    switch (location) {
    default:
        bone = 9;
        anim = 25;
        actor->landingBlend = 62;
        actor->slideSpeed = 9;
        break;
    case 2:
        bone = 20;
        anim = 24;
        actor->landingBlend = 61;
        actor->slideSpeed = -9;
        break;
    case 3:
        bone = 9;
        anim = 23;
        actor->landingBlend = 60;
        actor->slideSpeed = -9;
    }
    damage->reaction = 0;
    playHitAnimation(actor, body, anim, cry, bone, 0);
}

void playFlinch(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *body = damage->source;
    int location = 0;
    int anim, bone, soft, cry;
    actor->lighting.rotation.x = 0;
    actor->combatFlags |= 8;
    bone = actor->category == 3400 ? 10 : 1;
    soft = ~body->damageFlags & 1;
    cry = soft ? 8 : 9;
    actor->slideSpeed = 0;
    switch (body->damageFlags & 0xf0000) {
    case 0x50000:
        setJointAnchors(actor);
        bone = 2;
        anim = 55;
        actor->landingBlend = 66;
        break;
    case 0xd0000:
        setJointAnchors(actor);
        bone = 9;
        anim = 215;
        actor->landingBlend = 79;
        break;
    default:
        if (actor->stagePosition.y - 30 > body->segmentEnd.y)
            location = 1;
        if (actor->combatFlags & 0x40000000)
            location |= 2;
        // Both strengths have the same slide speeds in this build.
        switch (location) {
        default:
            bone = 9;
            anim = soft ? 25 : 34;
            actor->landingBlend = soft ? 62 : 65;
            actor->slideSpeed = soft ? 9.0f : 9.0f;
            break;
        case 2:
            bone = 20;
            anim = soft ? 24 : 33;
            actor->landingBlend = soft ? 61 : 64;
            actor->slideSpeed = soft ? -9.0f : -9.0f;
            break;
        case 3:
            bone = 9;
            anim = soft ? 23 : 32;
            actor->landingBlend = soft ? 60 : 63;
            actor->slideSpeed = soft ? -9.0f : -9.0f;
        }
    }
    damage->reaction = 0;
    playHitAnimation(actor, body, anim, cry, bone, 0);
}

void flinchAction(Actor *actor)
{
    ActorImpact *state = &actor->impact;
    CollisionBody *body = state->source;
    switch (actor->phase) {
    case 0:
        beginStandingHit(actor);
        if (!(body->damageFlags & 0x800) && actor->category >= 3000 && actor->category < 5100)
            playSimpleFlinch(actor);
        else
            playFlinch(actor);
        vibrateAttacker(body);
        slowHitPair(actor, body);
        ++actor->phase;
        break;
    case 1:
        if (isPlayerActor(actor)) {
            if (actor->lighting.frame <= 16 && tryUkemi(actor)) {
                actor->impact.reactionDelay = 0;
                actor->impact.reaction = 0;
                return;
            }
            if (actor->impact.reactionDelay <= 0) {
                if (actor->impact.reaction) {
                    releaseActorAnchors(actor);
                    setActorAnchors(actor, 0);
                    playFlinch(actor);
                    break;
                }
            } else {
                --actor->impact.reactionDelay;
                actor->impact.reaction = 0;
            }
        } else {
            if (--actor->impact.reactionDelay <= 0) {
                ++actor->phase;
                if (actor->combatFlags & 0x8000)
                    actor->combatFlags |= TargetVisible;
            }
            break;
        }
    case 2:
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~0x1000;
            releaseHorizontalAnchors(actor);
            finishActorAction(actor, actor->landingBlend);
            recoverEnemyAlert(actor);
            return;
        }
    }
    addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
    actor->slideSpeed *= 0.87f;
}
