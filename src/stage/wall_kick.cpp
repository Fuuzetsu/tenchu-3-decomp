#include "actor_events.h"
#include "actor_fall.h"
#include "camera_control.h"
#include "character.h"
#include "enemy.h"
#include "frame_effects.h"
#include "item_use.h"
#include "linkage.h"
#include "math_api.h"
#include "screen.h"
#include "view.h"

DATA_SECTION ActorFrameEvent wallKickEvents[] = {
    {4, FrameEffect, 2, 3}, {4, FrameSound, 3008, 0}, {5, FrameEffect, 2, 2},
    {-1, FrameEnd, ~0u, ~0u}
};

int prepareWallKick(Actor *actor)
{
    struct {
        Matrix4 rotation;
        float reserved;
        Vec4 joint;
        int aimed;
        float heading, limit;
        Vec4 angles;
        float difference;
        Actor *target;
    } s;
    s.aimed = 0;
    if (!(activeSkills[actor->playerIndex] & WallKick))
        return 0;
    if (actor->changeFlags & 2)
        return 0;
    if ((actor->recentButtons & ButtonX) && (actor->flags & MovementBlocked) &&
        !(actor->stateFlags & 4) && !(actor->flags & ActorLanded)) {
        s.heading = wrapAngle(headingFromOffset(actor->contactNormal.x, actor->contactNormal.z) + 3.1415927f);
        s.difference = absoluteValue(wrapAngle(s.heading - actor->rotation.y));
        if (s.difference < 2.792527f) {
            actor->wallKick.heading = s.heading;
            actor->wallKick.pitch = sine(0.7853982f);
            s.target = findWallTarget(actor, actor->wallKick.heading);
            if (s.target) {
                zeroVector(&actor->wallKick.direction);
                jointPosition(&s.joint, &s.target->lighting, 1);
                subtractVector(&actor->wallKick.direction, &s.joint, &actor->stagePosition);
                normalizeIntoXYZ(&actor->wallKick.direction, &actor->wallKick.direction);
                directionAngles(&s.angles, &actor->wallKick.direction);
                actor->wallKick.heading = wrapAngle(s.angles.y + 3.1415927f);
                actor->wallKick.pitch = wrapAngle(s.angles.x);
                s.aimed = 1;
                // Retail compares the angle with sines of 30 and 80 degrees.
                s.limit = sine(0.5235988f);
                if (actor->wallKick.pitch < s.limit) {
                    actor->wallKick.pitch = s.limit;
                    s.aimed = 0;
                } else {
                    s.limit = sine(1.3962635f);
                    if (actor->wallKick.pitch > s.limit) {
                        actor->wallKick.pitch = s.limit;
                        s.aimed = 0;
                    }
                }
            }
            if (!s.aimed) {
                zeroVector(&s.joint);
                s.joint.y = 100;
                applyRotationX(&s.rotation, &identity, wrapAngle(1.5707964f - actor->wallKick.pitch));
                applyRotationY(&s.rotation, &s.rotation, actor->wallKick.heading);
                applyMatrix(&s.joint, &s.rotation, &s.joint);
                normalizeIntoXYZ(&actor->wallKick.direction, &s.joint);
            }
            return 1;
        }
    }
    return 0;
}

void wallKickAction(Actor *actor)
{
    Vec4 oldPosition, joint;
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x300;
        if (actor->flags & 0x400000)
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        playActorAnimation(actor, 73, 0);
        actor->flags |= 0x80;
        actor->flags &= ~0x460000;
        actor->preAction = actor->postAction = idleActor;
        actor->lighting.rotation.y = actor->wallKick.heading;
        actor->wallKick.speed = 8;
        jointPosition(&joint, &actor->lighting, 1);
        vectorToApi((ApiVector3 *)&oldPosition, &actor->lighting.position);
        vectorToApi((ApiVector3 *)&actor->lighting.position, &joint);
        actor->lighting.position.w = 1;
        correctActorCeiling(actor, &oldPosition, 1);
        actor->phaseFrame = 0;
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, wallKickEvents);
        if (actor->flags & AnimationEnded) {
            actor->cameraMode = 5;
            actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
            playActorAnimation(actor, 74, 0);
            playActorSound(24, actor);
            actor->flags |= 0x40000;
            ++actor->phase;
        }
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 75, 0);
            animation = &actor->animations[actor->animation];
            switch (animation->modelId) {
            default:
                actor->lighting.rotation.x = actor->wallKick.pitch;
                beginAttack(actor, 10, 0xa11041, 0xc0000, 10);
                break;
            case 6:
                actor->lighting.motionFlags &= ~1;
                beginAttack(actor, 10, 0x1040, 0x10000, 10);
            }
            actor->combatFlags |= 64;
            playActorVoice(actor, 17);
            ++actor->phase;
        }
        break;
    case 3:
        scaleXYZ(&actor->movement, &actor->wallKick.direction, actor->wallKick.speed);
        if (actor->wallKick.speed > (gameFlags & Timing50Hz ? 35.0f : 45.0f))
            actor->wallKick.speed = gameFlags & Timing50Hz ? 35.0f : 45.0f;
        else
            actor->wallKick.speed += 0.8f;
        actor->movement.w = 0;
        if (actor->flags & ActorLanded) {
            actor->cameraMode = 0;
            actor->flags &= ~0x60000;
            actor->stateFlags &= ~0x200;
            playActorAnimation(actor, 76, 0);
            endAttack(actor);
            actor->combatFlags &= ~64;
            shakeCamera(-1, 1, 0, &actor->stagePosition);
            actor->lighting.position.y = actor->landingPosition.y;
            actor->lighting.rotation.x = 0;
            actor->phase = 4;
            actor->slideSpeed = 9;
            actor->slideTime = 0;
            playFootstep(actor, 7);
        } else {
            actor->movement.y += 2;
            if (actor->movement.y > (gameFlags & Timing50Hz ? 35.0f : 45.0f))
                actor->movement.y = gameFlags & Timing50Hz ? 35.0f : 45.0f;
        }
        break;
    case 4:
        if (!(actor->slideTime % 3))
            dustyJointEffect(actor, 3);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        actor->slideSpeed *= 0.94f;
        ++actor->slideTime;
        if (actor->slideTime > (gameFlags & Timing50Hz ? 10 : 12)) {
            actor->lighting.motionFlags |= 1;
            setActorAnchors(actor, 0);
            playActorAnimation(actor, 77, 0);
            ++actor->phase;
        }
        break;
    case 5:
        if (actor->flags & AnimationEnded) {
            actor->lighting.motionFlags &= ~1;
            releaseActorAnchors(actor);
            resetActorAction(actor, 0, 0);
        }
    }
}
