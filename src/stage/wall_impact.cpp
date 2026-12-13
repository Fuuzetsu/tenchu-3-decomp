#include "actor_events.h"
#include "camera_control.h"
#include "enemy.h"
#include "grab_action.h"
#include "item_loss.h"
#include "item_use.h"
#include "knockback.h"
#include "linkage.h"
#include "model_motion.h"
#include "replay_effects.h"
#include "screen.h"
#include "timed_flash.h"

DATA_SECTION ActorFrameEvent tumbleEvents[] = {
    {3, FrameMaterialEffect, 999}, {4, FrameFootstep, 8}, {22, FrameMaterialEffect, 999},
    {40, FrameMaterialEffect, 999}, {41, FrameFootstep, 8}, {63, FrameMaterialEffect, 999},
    {80, FrameMaterialEffect, 999}, {110, FrameFootstep, 8}, {115, FrameMaterialEffect, 999},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent wallImpactEvents[] = {
    {2, FrameMaterialEffect, 999}, {7, FrameFootstep, 8}, {30, FrameMaterialEffect, 999},
    {-1, FrameEnd, ~0u, ~0u}
};

void beginWallImpact(Actor *actor)
{
    setActorBehavior(actor, 6);
    actor->lighting.renderFlags |= 0x40000000;
    if (actor->flags & AnchorsSet)
        releaseActorAnchors(actor);
    actor->flags &= 0x7de160bf;
    actor->flags |= 0x20a0;
    actor->preAction = actor->postAction = idleActor;
    if (actor->combatFlags & 0x8000) {
        if (actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        endAttack(actor);
    }
    recoverEnemyAlert(actor);
    endGuard(actor);
}

void moveToWallImpact(Actor *actor)
{
    ActorImpact *hit = &actor->impact;
    addActorMovement(actor, actor->lighting.rotation.y, actor->speedDecay);
    actor->speedDecay *= 0.98f;
    switch (hit->landingPhase) {
    case 0:
        actor->dropAcceleration -= gameFlags & Timing50Hz ? 0.006f : 0.005f;
        actor->dropSpeed = 0;
        ++hit->landingPhase;
    case 1:
        actor->dropAcceleration *= 2;
        actor->dropSpeed += actor->dropAcceleration;
        actor->movement.y = actor->dropSpeed;
        if (actor->dropAcceleration < -8)
            ++hit->landingPhase;
        break;
    case 2:
        actor->dropAcceleration += gameFlags & Timing50Hz ? 0.4f * 1.2f : 0.4f;
        actor->movement.y = actor->dropAcceleration;
    }
    if (actor->movement.y > 0)
        actor->flags |= 0x40000;
}

void wallImpactAction(Actor *actor)
{
    int anim;
    struct {
        Vec4 root;
        ActorAnimation *motion;
        Vec4 point;
        float delta, angle;
        ActorImpact *hit;
    } local;
    local.hit = &actor->impact;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->lighting.motionFlags &= ~1;
        beginWallImpact(actor);
        actor->lighting.position.y = actor->stagePosition.y;
        actor->previousPosition.y = actor->stagePosition.y;
        if (actor->combatFlags & 0x40000000) {
            anim = 208;
            local.hit->launchAnimation = 209;
            local.hit->fallAnimation = 210;
            local.hit->downAnimation = 43;
            local.hit->getUpAnimation = 44;
            local.hit->knockedDown = 1;
        } else {
            anim = 211;
            local.hit->launchAnimation = 212;
            local.hit->fallAnimation = 213;
            local.hit->downAnimation = 41;
            local.hit->getUpAnimation = 42;
            local.hit->knockedDown = 0;
        }
        actor->stateFlags = 0x821200;
        local.hit->drift = headingTo(&local.hit->source->position, &actor->stagePosition);
        if (actor->combatFlags & 0x40000000) {
            actor->lighting.rotation.y = wrapAngle(local.hit->drift);
            local.hit->drift = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            actor->speedDecay = -18;
        } else {
            actor->lighting.rotation.y = wrapAngle(local.hit->drift + 3.1415927f);
            local.hit->drift = actor->lighting.rotation.y;
            actor->speedDecay = 18;
        }
        local.hit->landingPhase = 0;
        actor->dropAcceleration = 0;
        playHitAnimation(actor, local.hit->source, anim, 8, actor->category == 3400 ? 10 : 1, 0);
        playModelChannel(&actor->lighting, 0, 3, 1);
        playModelChannel(&actor->lighting, 1, 5, 1);
        countFlameHit(actor, local.hit->source);
        ++actor->phase;
        startTimedFlash(1, 1);
        break;
    case 1:
        if (actor->flags & ActorLanded) {
            actor->flags &= ~ActorLanded;
            actor->stagePosition.x = actor->landingPosition.x;
            actor->lighting.position.y = actor->landingPosition.y;
            actor->stagePosition.z = actor->landingPosition.z;
            if (actor->animation == 208)
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            if (tryUkemiRoll(actor))
                break;
            setActorAnchors(actor, 0);
            playActorAnimation(actor, 214, 3);
            actor->lighting.motionFlags |= 1;
            startActorDrop(actor);
            ++actor->phase;
            tryLoseItems(actor);
            break;
        }
        if (actor->flags & MovementBlocked) {
            local.angle = headingFromOffset(actor->contactNormal.x, actor->contactNormal.z);
            if (actor->animation == 211)
                local.angle = wrapAngle(local.angle + 3.1415927f);
            local.delta = wrapAngle(local.angle - actor->lighting.rotation.y);
            if (absoluteValue(local.delta) < 0.7853982f) {
                actor->lighting.rotation.y = local.angle;
                shakeCamera(-1, 1, 0, &actor->lighting.position);
                playActorAnimation(actor, local.hit->launchAnimation, 0);
                actor->lighting.motionFlags |= 1;
                actor->flags |= 0x40000;
                actor->dropSpeed = 0;
                actor->phase = 10;
                actor->flags &= ~ActorInEvent;
                playActorSound(68, actor);
                actor->contactNormal.w = 0;
                normalizeIntoXYZ(&actor->contactNormal, &actor->contactNormal);
                jointPosition(&local.point, &actor->lighting, 1);
                local.point.x += (0.0f - actor->radius) * actor->contactNormal.x;
                local.point.z += (0.0f - actor->radius) * actor->contactNormal.z;
                createWireEffect(&local.point, &actor->contactNormal, &actor->lighting);
                break;
            }
        }
        moveToWallImpact(actor);
        break;
    case 2:
        if (actor->lighting.motionFrame > actor->lighting.lastFrame * 0.5f)
            actor->flags |= ActorInEvent;
        playFrameEvents(actor, tumbleEvents);
        if (!stepActorDrop(actor, 5, 0.2f))
            break;
        finishActorDrop(actor);
        actor->flags |= 0x400000;
        local.hit->downAnimation = 43;
        local.hit->getUpAnimation = 44;
        local.hit->knockedDown = 1;
        ++actor->phase;
    case 3:
        actor->flags &= ~ActorInEvent;
        actor->stateFlags = 0x801400;
        if (actor->flags & 0x400000) {
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            actor->flags &= ~0x400000;
        }
        local.hit->drift = 0;
        releaseHorizontalAnchors(actor);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        setKnockdownTime(actor, isPlayerActor(actor) ? 30 : 60);
        ++actor->phase;
        break;
    case 4:
        ++actor->phase;
    case 5:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
        break;
    case 10:
        // Engage the anchors once the root has crossed the wall in local Z.
        local.motion = 0;
        local.motion = &actor->animations[actor->animation];
        actorMotionPosition(&local.root, local.motion->bank, &actor->lighting, local.motion->offset, actor->lighting.frame);
        if (actor->animation == 209) {
            if (local.root.z < 0) {
                setJointAnchors(actor);
                ++actor->phase;
            }
        } else if (local.root.z > 0) {
            setJointAnchors(actor);
            ++actor->phase;
        }
    case 11:
        if (actor->lighting.motionFrame > actor->lighting.lastFrame * 0.7f)
            actor->flags |= ActorInEvent;
        if (actor->flags & AnimationEnded) {
            if (actor->animation == 209) {
                actor->speedDecay = 0;
                actor->dropSpeed = 8.2f;
            } else {
                actor->speedDecay = 4;
                actor->dropSpeed = 8;
            }
            ++actor->phase;
        }
        break;
    case 12:
        if (!(actor->flags & AnimationEnded)) {
            actor->flags &= ~ActorLanded;
            break;
        }
        ++actor->phase;
    case 13:
        if (actor->flags & ActorLanded) {
            actor->flags &= ~0x60000;
            actor->stateFlags &= ~0x200;
            actor->lighting.position.y = actor->landingPosition.y;
            actor->stagePosition.y = actor->landingPosition.y;
            playActorAnimation(actor, local.hit->fallAnimation, 0);
            startActorDrop(actor);
            ++actor->phase;
        } else {
            actor->dropSpeed += gameFlags & Timing50Hz ? 0.1f * 1.2f : 0.1f;
            actor->movement.y = actor->dropSpeed;
            actor->speedDecay *= 0.98f;
            addActorMovement(actor, actor->lighting.rotation.y, 0.0f - actor->speedDecay);
        }
        break;
    case 14:
        playFrameEvents(actor, wallImpactEvents);
        if (stepActorDrop(actor, 5, 0.2f)) {
            finishActorDrop(actor);
            actor->phase = 3;
        }
    }
}
