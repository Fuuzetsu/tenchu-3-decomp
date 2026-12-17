#include "player_motion.h"
#include "actor_events.h"
#include "actor_fall.h"
#include "enemy.h"
#include "item_manager.h"
#include "item_use.h"
#include "save.h"
#include "screen.h"
#include "wall_cling.h"

void ceilingCling(Actor *actor)
{
    int anim, input;
    float rotation, angle;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = StateOnCeiling | 0x200;
        actor->flags |= 0x100080;
        actor->flags &= ~0x160000;
        releaseActorAnchors(actor);
        actor->lighting.position.y = actor->landingPosition.y;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 166, 0);
        actor->lighting.motionFlags &= ~1;
        actor->ceilingCost = gameFlags & Timing50Hz ? 6 : 5;
        actor->cameraMode = 16;
        // Start warning pulses with about six seconds of grip left.
        actor->warningDelay = actor->ceilingStamina / actor->ceilingCost - (gameFlags & Timing50Hz ? 50 : 60) * 6;
        if (actor->warningDelay < 0)
            actor->warningDelay = 0;
        actor->warningPhase = 0;
        ++actor->phase;
        return;
    case 1:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 168, 0);
            ++actor->phase;
        }
        break;
    case 2:
        input = 0;
        if (actor->stickAxes.axis[0] <= 0)
            input = 1;
        else if (actor->stickAxes.axis[0] >= 7)
            input = 2;
        if (actor->stickSpeed > 0) {
            angle = wrapAngle(actor->lastStickHeading - 3.1415927f);
            if (angle >= -2.3561945f && angle <= -0.7853982f)
                input = 2;
            else if (angle >= 0.7853982f && angle <= 2.3561945f)
                input = 1;
        }
        switch (input) {
        default:
            anim = 168;
            break;
        case 1:
            rotation = -(gameFlags & Timing50Hz ? 0.031415928f : 0.02617994f);
            turnActor(actor, rotation);
            anim = 168;
            break;
        case 2:
            rotation = gameFlags & Timing50Hz ? 0.031415928f : 0.02617994f;
            turnActor(actor, rotation);
            anim = 168;
            break;
        }
        if (actor->animation != anim)
            playActorAnimation(actor, anim, 8);
        break;
    case 20:
        actor->viewHeight = actor->lighting.position.y + 50;
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~StateOnCeiling;
            actor->flags |= 0x40000;
            actor->flags &= ~0x2002000;
            actor->dropSpeed = 7.7f;
            actor->speedDecay = 0;
            actor->dropAcceleration = 0.2f;
            actor->postAction = advanceFall;
            ++actor->phase;
        }
        return;
    case 21:
        if (tryWallKick(actor))
            return;
        if (actor->buttons & ButtonX) {
            if (isPlayerActor(actor) && tryAirStealthAttack(actor))
                return;
            setActorAction(actor, 54);
            return;
        }
        if (actor->flags & ActorLanded) {
            actor->flags &= ~0x260000;
            actor->stateFlags &= ~0x200;
            releaseActorAnchors(actor);
            actor->events = actor->ceilingDropHeight - actor->lighting.position.y < -180.0f
                ? longFallEvents : landingEvents;
            actor->lighting.position.y = actor->landingPosition.y;
            actor->postAction = idleActor;
            if (!(actor->buttons & LeftTrigger) &&
                actor->ceilingDropHeight - actor->lighting.position.y < -600.0f) {
                setActorAnchors(actor, 0);
                playActorAnimation(actor, 84, 0);
                actor->landingBlend = 68;
                actor->stateFlags |= 0x800000;
                if (isPlayerActor(actor)) {
                    vibrate(actor->playerIndex, 1, 100, 30);
                    if (gameSave.data.difficulty > 1)
                        recordNoise(&actor->lighting.position, 4000000);
                }
            } else {
                playActorAnimation(actor, 70, 0);
                actor->landingBlend = 10;
            }
            ++actor->phase;
        }
        return;
    case 22:
        if (actor->animation != 84 && (actor->buttons & LeftTrigger)) {
            playActorAnimation(actor, 135, 4);
            setActorAction(actor, 16);
            return;
        }
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            finishActorAction(actor, actor->landingBlend);
        }
        return;
    case 100:
        playActorAnimation(actor, 171, 4);
        ++actor->phase;
        break;
    case 101:
        if (actor->lighting.frame > 32) {
            playItemAlert(actor, actor->playerIndex);
            ++actor->phase;
        }
        break;
    case 102:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 168, 0);
            actor->phase = 2;
        }
        break;
    }

    actor->ceilingStamina -= actor->ceilingCost;
    if ((!(actor->buttons & LeftTrigger) && actor->phase >= 2) || actor->ceilingStamina < 0) {
        actor->cameraMode = 17;
        playActorAnimation(actor, 167, 0);
        actor->lighting.motionFlags |= 1;
        actor->flags |= 0x2002000;
        actor->phase = 20;
        actor->ceilingDropHeight = actor->stagePosition.y;
        vibrate(actor->playerIndex, 0, 0, 1);
        playActorSound(67, actor);
        return;
    }
    if (actor->phase >= 2 && actor->phase < 100) {
        if (wantsAnimalCall(actor)) {
            actor->phase = 100;
            return;
        }
        if (actor->recentButtons & ButtonY) {
            actor->itemMotion.side = 8;
            actor->itemMotion.animation = 169;
            actor->itemMotion.resumeAnimation = 168;
            // The original writes the item side again after the animation pair.
            actor->itemMotion.side = 8;
            actor->itemMotion.resumeState = 2;
            if (useActorItem(actor))
                return;
        }
    }
    switch (actor->warningPhase) {
    case 0:
        actor->warningStrength = 50;
        ++actor->warningPhase;
    case 1:
        if (--actor->warningDelay >= 0)
            break;
        ++actor->warningPhase;
    case 2:
        actor->warningDelay = gameFlags & Timing50Hz ? 50 : 60;
        vibrate(actor->playerIndex, 0, actor->warningStrength, actor->warningDelay);
        actor->warningStrength += 15;
        actor->warningPhase = 1;
        break;
    }
}
