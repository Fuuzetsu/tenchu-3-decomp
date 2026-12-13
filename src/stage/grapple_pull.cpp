#include "enemy.h"
#include "item_use.h"
#include "model_motion.h"

extern "C" float acosf(float x);

void levelGrapplePitch(Actor *actor)
{
    actor->lighting.rotation.x -= actor->turnStep;
    if (0.0f >= actor->lighting.rotation.x) {
        actor->lighting.rotation.x = 0.0f;
        actor->preAction = idleActor;
    }
}

int dropFromGrapple(Actor *actor)
{
    float height = 70;
    if ((actor->recentButtons & ButtonY) && !probeActorGround(actor, &height)) {
        actor->combatFlags |= 8;
        playActorAnimation(actor, 71, 32);
        setActorAction(actor, 32);
        actor->lighting.rotation.x = 0.0f;
        actor->flags &= ~0x200000;
        clearActorCeiling(actor);
        return 1;
    }
    return 0;
}

void pullToGrapple(Actor *actor)
{
    struct {
        int grounded;
        Vec4 joint, vertical;
        GrappleTarget *hook;
        float offset, angle;
        Vec4 direction, step;
        float ground;
        ActorAnimation *motion;
    } s;

    s.hook = &actor->grapple;
    s.vertical.x = 0;
    s.vertical.y = 1;
    s.vertical.z = 0;
    s.vertical.w = 0;
    switch (actor->phase) {
    case 0:
        jointPosition(&s.joint, &actor->lighting, 20);
        actor->grappleHeight = FLOAT_COMPONENT(s.joint.y);
        actor->cameraMode = 13;
        actor->postAction = idleActor;
        actor->lighting.rotation.y = headingTo(s.hook->position.x, s.hook->position.z,
                                               actor->lighting.position.x, actor->lighting.position.z);
        s.motion = &actor->animations[155];
        actorMotionPosition(&s.joint, s.motion->bank, &actor->lighting, s.motion->offset, 0);
        actor->lighting.position.y -= s.joint.y;
        playActorSound(64, actor);
        actor->flags |= 0x200000 | AnchorsSet;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 155, 12);
        s.hook->targetHeight = s.hook->position.y;
        s.hook->position.x += sine(actor->lighting.rotation.y) * 30;
        s.hook->position.z += cosine(actor->lighting.rotation.y) * 30;
        subtractVector(&s.joint, &s.hook->position, &actor->lighting.position);
        normalizedVector(&s.direction, &s.joint);
        copyVector(&s.hook->direction, &s.direction);
        s.angle = dotXYZ(&s.direction, &s.vertical);
        actor->turnGoal = acosf(-s.angle);
        actor->turnStep = 0.34906587f;
        actor->stateFlags |= 0x200;
        actor->flags |= 0x40000;
        actor->flags &= ~0x2000000;
        actor->lighting.position.y += 94;
        actor->pullFrames = 0;
        ++actor->phase;
        break;
    case 1:
        actor->lighting.rotation.x += actor->turnStep;
        actor->turnStep *= 0.9f;
        actor->lighting.position.y -= 20;
        if (actor->lighting.rotation.x >= actor->turnGoal) {
            actor->lighting.rotation.x = wrapAngle(actor->turnGoal);
            actor->turnGoal = actor->lighting.rotation.y;
            ++actor->phase;
        }
        break;
    case 2:
        if (!(actor->flags & AnimationBlending)) {
            actor->flags |= 0x100000;
            actor->flags &= ~0x60000;
            ++actor->phase;
            actor->pullFrames = 0;
            switch (currentStage) {
            default:
                s.offset = sine(actor->turnGoal) * 30;
                startForwardOffset(actor, s.offset, s.offset);
                actor->postAction = advanceForwardOffset;
            case 4:
                break;
            }
        }
        break;
    case 3:
        if (actor->viewHeight > (*actor->cameraSlot)->target.y) {
            actor->flags &= ~0x2000080;
            ++actor->phase;
        }
        // Fall through while the view is catching up.
    case 4:
        ++actor->pullFrames;
        if (actor->pullFrames >= 10 && dropFromGrapple(actor))
            return;
        subtractVector(&s.step, &s.hook->position, &actor->lighting.position);
        normalizedVector(&s.direction, &s.step);
        scaleXYZ(&s.step, &s.direction, 20);
        copyVector(&actor->interactionItem->displacement, &s.step);
        if (actor->flags & MovementBlocked) {
            actor->lighting.rotation.y = headingTo(s.hook->position.x, s.hook->position.z,
                                                   actor->lighting.position.x, actor->lighting.position.z);
            s.angle = dotXYZ(&s.direction, &s.vertical);
            s.angle = acosf(-s.angle);
            actor->lighting.rotation.x = wrapAngle(s.angle);
            s.angle = wrapAngle(actor->lighting.rotation.y - actor->turnGoal);
            if (absoluteValue(s.angle) > 0.5235988f)
                actor->pullFrames = 5000;
            ++actor->pullFrames;
        }
        if ((actor->combatFlags & 0x2000000) || s.step.y >= -0.05f || actor->pullFrames > 120) {
            actor->stateFlags &= ~32;
            actor->flags &= ~0xc0;
            setActorAction(actor, 28);
            actor->cameraMode = 12;
            actor->stateFlags |= 0x200;
            actor->flags |= 0x40000;
            actor->combatFlags |= 8;
            retireHeldItem(actor);
        } else {
            offsetActorMovement(actor, &s.step);
            actor->lighting.position.w = 1;
            jointPosition(&s.joint, &actor->lighting, 4);
            if (s.hook->targetHeight >= s.joint.y) {
                actor->flags &= ~0xc0;
                actor->combatFlags |= 8;
                actor->stateFlags &= ~32;
                s.ground = 50;
                s.grounded = probeActorGround(actor, &s.ground);
                if (!s.grounded || -50.0f > s.ground) {
                    if (!reachFromGrapple(actor, s.hook->targetHeight)) {
                        setActorAction(actor, 28);
                        actor->cameraMode = 12;
                    }
                    actor->flags &= ~AnchorsSet;
                    actor->flags |= 0x40000;
                    actor->stateFlags |= 0x200;
                } else {
                    actor->stateFlags &= ~0x200;
                    actor->cameraMode = 0;
                    playActorAnimation(actor, 70, 4);
                    ++actor->phase;
                }
                actor->turnGoal = actor->lighting.rotation.x;
                actor->turnStep = 0.69813174f;
                actor->preAction = levelGrapplePitch;
                retireHeldItem(actor);
            }
        }
        break;
    case 5:
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~0x200000;
            actor->lighting.rotation.x = 0;
            finishActorAction(actor, 10);
        }
    }
}
