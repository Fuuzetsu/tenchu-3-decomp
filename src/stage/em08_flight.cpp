#include "enemy.h"
#include "actor_contact.h"
#include "actor_fall.h"
#include "camera_control.h"
#include "em08_actions.h"
#include "item_manager.h"
#include "player_motion.h"
#include "revival.h"

void em08Flight(Actor *actor)
{
    float angle;
    ActorJump *jump = &actor->jump;
    float rate;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x200;
        actor->cameraMode = 14;
        actor->flags |= 0x80;
        actor->lighting.motionFlags |= 1;
        actor->thrustTime = 400;
        actor->dropSpeed = 2;
        actor->dropAcceleration = 0.585f;
        playActorAnimation(actor, 0, 0);
        actor->lighting.rotation.x = 0.5235988f;
        jump->firePhase = 0;
        ++actor->phase;
        return;
    case 1:
        if (actor->flags & ActorLanded) {
            actor->preAction = actor->postAction = idleActor;
            actor->flags &= ~0x60000;
            actor->stateFlags &= ~0x200;
            actor->lighting.rotation.x = FLOAT_COMPONENT(0.0f);
            playActorAnimation(actor, 70, 0);
            ++actor->phase;
            return;
        }
        switch (jump->firePhase) {
        case 0:
            if (actor->pressedButtons & ButtonX) {
                playActorAnimation(actor, 118, 8);
                ++jump->firePhase;
            }
            break;
        case 1:
            playFrameEvents(actor, actor->type->eventLists[11]);
            if (actor->flags & AnimationEnded) {
                playActorAnimation(actor, 119, 0);
                actor->enemyDelay = 0;
                ++jump->firePhase;
            }
            break;
        case 2:
            if (!(actor->enemyDelay++ % 10)) {
                fireEm08Shot(actor, 15);
                fireEm08Shot(actor, 19);
            }
            if (actor->flags & AnimationEnded) {
                playActorAnimation(actor, 120, 0);
                ++jump->firePhase;
            }
            break;
        case 3:
            if (actor->flags & AnimationEnded) {
                playActorAnimation(actor, 0, 0);
                jump->firePhase = 0;
            }
        }
        break;
    case 2:
        playFrameEvents(actor, landingEvents);
        if (actor->flags & AnimationEnded)
            resetActorAction(actor, 4, 4);
        return;
    }
    actor->movement.y = -actor->dropSpeed;
    if (actor->movement.y > 0)
        actor->flags |= 0x40000;
    else
        actor->flags &= ~0x40000;
    if ((actor->buttons & ButtonA) && actor->thrustTime > 0) {
        actor->dropSpeed += 2;
        if (actor->dropSpeed > 2)
            actor->dropSpeed = 2;
        actor->thrustTime -= 2;
        playItemSound(actor, 7, 2, 18);
    } else {
        actor->dropSpeed -= actor->dropAcceleration;
        // The countdown starts only after the first use of thrust.
        if (actor->thrustTime >= 0 && 400 > actor->thrustTime)
            actor->thrustTime -= 1;
    }
    turnToLockTarget(actor, 0.05235988f);
    if (actor->stickSpeed > 0) {
        angle = wrapAngle(actor->stickHeading - actor->lighting.rotation.y);
        if (actor->buttons & RightTrigger) {
            addActorMovement(actor, wrapAngle(angle + actor->lighting.rotation.y), 3);
        } else {
            if (-0.05235988f >= angle)
                rate = -0.05235988f;
            else if (angle >= 0.05235988f)
                rate = 0.05235988f;
            else
                rate = angle;
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + rate);
            addActorMovement(actor, wrapAngle(angle + actor->lighting.rotation.y), 3);
        }
    }
}

void em08Idle(Actor *actor)
{
    int anim;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 0);
        actor->stateFlags = 0;
        resetActionState(actor);
        ++actor->phase;
    }
    tryModel43Input(actor, actor->buttons & RightTrigger);
    if (actor->stickSpeed > 0 && !(actor->buttons & WhiteButton)) {
        setActorAction(actor, 5);
        return;
    }
    if (!turnToLockTarget(actor, 0.41887903f)) {
        anim = actor->animation == 1;
        if ((actor->buttons & RightTrigger) && !cameraState(actor->playerIndex)) {
            if (actor->stickAxes.axis[0] <= 0) {
                turnActor(actor, -0.02617994f);
                anim = 3;
            } else if (actor->stickAxes.axis[0] >= 7) {
                turnActor(actor, 0.02617994f);
                anim = 4;
            }
        }
        if (actor->animation != anim)
            playActorAnimation(actor, anim, 8);
    }
}
