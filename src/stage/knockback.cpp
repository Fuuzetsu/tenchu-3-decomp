#include "enemy.h"
#include "knockback.h"

void beginKnockback(Actor *actor, ActorImpact *hit)
{
    setActorBehavior(actor, 6);
    actor->cameraMode = 0;
    actor->lighting.renderFlags |= 0x40000000;
    if (actor->flags & AnchorsSet)
        releaseActorAnchors(actor);
    actor->flags &= ~0x21f1f40;
    actor->flags |= 0x20b0;
    if (actor->combatFlags & 0x8000) {
        if (actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        endAttack(actor);
    }
    actor->lighting.motionFlags |= 1;
    actor->preAction = actor->postAction = idleActor;
    recoverEnemyAlert(actor);
    endGuard(actor);
}

void knockbackAction(Actor *actor)
{
    if ((actor->impact.source->damageFlags & 5) == 5) {
        actor->updateAction = heavyKnockback;
        heavyKnockback(actor);
    } else {
        actor->updateAction = risingHit;
        risingHit(actor);
    }
}

void heavyKnockback(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    CollisionBody *hitBody = damage->source;
    int anim, blendFrames, cry;
    float angle;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        beginKnockback(actor, damage);
        countFlameHit(actor, hitBody);
        actor->lighting.position.y = actor->stagePosition.y;
        if (actor->combatFlags & 0x40000000) {
            anim = 35;
            damage->launchAnimation = 36;
            damage->fallAnimation = 37;
            damage->downAnimation = 41;
            damage->getUpAnimation = 42;
            damage->knockedDown = 0;
            damage->drift = 3.1415927f;
            actor->speedDecay = -20;
        } else {
            anim = 29;
            damage->launchAnimation = 30;
            damage->fallAnimation = 31;
            damage->downAnimation = 43;
            damage->getUpAnimation = 44;
            damage->knockedDown = 1;
            damage->drift = 0;
            actor->speedDecay = 20;
        }
        damage->landing = landHeavyKnockback;
        damage->launchOffset = 0;
        blendFrames = 0;
        actor->fallDelay = 0;
        setActorAnchors(actor, 0);
        if (actor->stateFlags & 0x200) {
            anim = damage->launchAnimation;
            actor->phase = 2;
        } else {
            actor->phase = 1;
        }
        actor->stateFlags = 0x2801200;
        angle = headingTo(&damage->source->position, &actor->stagePosition);
        actor->lighting.rotation.y = actor->combatFlags & 0x40000000 ? wrapAngle(angle)
                                                                    : wrapAngle(angle + 3.1415927f);
        damage->drift = wrapAngle(actor->lighting.rotation.y + damage->drift);
        damage->landingPhase = 0;
        actor->slideSpeed = 0.91f;
        actor->dropSpeed = 11;
        actor->dropAcceleration = 0.6f;
        cry = 11;
        playHitAnimation(actor, damage->source, anim, cry, actor->category == 3400 ? 10 : 1, 0);
        vibrateAttacker(hitBody);
        slowHitPair(actor, hitBody);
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

void risingHit(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    int anim, blendFrames, light, heading, voice;
    float distance, sum;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x2801200;
        distance = horizontalDistanceSquared(&damage->source->position, &actor->stagePosition);
        sum = damage->source->radius + actor->radius;
        distance -= sum * sum;
        if (!damage->count) {
            actor->lighting.position.y = actor->stagePosition.y;
            beginKnockback(actor, damage);
            if (actor->combatFlags & 0x40000000) {
                anim = 187;
                actor->speedDecay = distance < 16000 ? -0.1f : 1.0f;
                damage->landing = landFrontHit;
                damage->knockedDown = 0;
            } else {
                anim = 188;
                actor->speedDecay = distance < 16000 ? 0.1f : -1.0f;
                damage->landing = landRearHit;
                damage->knockedDown = 1;
            }
            actor->dropSpeed = 7;
            actor->dropAcceleration = 0.012f;
            blendFrames = 5;
            light = ~damage->source->damageFlags & 1;
            voice = light ? 10 : 11;
        } else {
            anim = 184;
            actor->flags |= ActorInEvent;
            actor->flags &= ~0x40000;
            if (actor->flags & AnchorsSet)
                releaseHorizontalAnchors(actor);
            setActorAnchors(actor, 0);
            actor->dropSpeed = damage->count > 3 ? 3.4f : 5.0f - truncateFloat((float)damage->count);
            actor->dropAcceleration = 0.012f;
            damage->landing = landRepeatHit;
            damage->reactionDelay = 0;
            actor->postAction = moveRepeatHit;
            actor->speedDecay = actor->combatFlags & 0x40000000 ? -2.2f : 2.2f;
            blendFrames = 0;
            actor->fallDelay = 0;
            voice = -1;
            actor->lighting.position.y -= 34;
        }
        // This action truncates the heading in radians before rotating the model.
        heading = (int)headingTo(&damage->source->position, &actor->stagePosition);
        actor->lighting.rotation.y = actor->combatFlags & 0x40000000 ? wrapAngle((float)heading)
                                                                    : wrapAngle(heading + 3.1415927f);
        actor->flags |= ActorInEvent;
        playHitAnimation(actor, damage->source, anim, voice, actor->category == 3400 ? 10 : 1, blendFrames);
        damage->landingPhase = 0;
        damage->reactionDelay = 0;
        ++actor->phase;
        recoverEnemyAlert(actor);
        countFlameHit(actor, damage->source);
        vibrateAttacker(damage->source);
        slowHitPair(actor, damage->source);
        break;
    case 1:
        damage->landing(actor);
    }
}
