#include "actor_contact.h"
#include "enemy_behavior.h"
#include "item_use.h"
#include "linkage.h"
#include "player_motion.h"

// Each turn can exit to a left or right step, a stop, or a straight retreat.
DATA_SECTION int backActions[] = {9, 10, 0, 1};
DATA_SECTION int backAnimations[] = {8, 20, 21, 0};
DATA_SECTION int crouchBackActions[] = {14, 15, 16, 13};
DATA_SECTION int crouchBackAnimations[] = {137, 138, 139, 135};

void stepBackwardTurn(Actor *actor)
{
    BackwardStep *motion = &actor->backward;
    switch (actor->phase) {
    case 0:
        playActorAnimation(actor, motion->animations[0], 4);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->buttons & Down)) {
            if (actor->buttons & Left) {
                actor->stanceTime = 8;
                playActorAnimation(actor, motion->animations[1], 8);
                setActorAction(actor, motion->actions[0]);
                break;
            }
            if (actor->buttons & Right) {
                actor->stanceTime = 8;
                playActorAnimation(actor, motion->animations[2], 8);
                setActorAction(actor, motion->actions[1]);
                break;
            }
            playActorAnimation(actor, motion->animations[3], 8);
            setActorAction(actor, motion->actions[2]);
            break;
        }
        if (actor->buttons & Left) {
            turnActor(actor, -motion->turn);
            break;
        }
        if (actor->buttons & Right) {
            turnActor(actor, motion->turn);
            break;
        }
        setActorAction(actor, motion->actions[3]);
    }
}

void turnBackward(Actor *actor)
{
    if (!actor->phase) {
        actor->cameraMode = 4;
        actor->backward.animations = backAnimations;
        actor->backward.actions = backActions;
        actor->backward.turn = 0.091629788f;
    }
    if (actor->phase == 1) {
        if (tryStrideInput(actor))
            return;
        if (isPlayerActor(actor) && (actor->buttons & ButtonB)) {
            if (actor->buttons & Left) {
                setActorAction(actor, 6);
                return;
            }
            if (actor->buttons & Right) {
                setActorAction(actor, 7);
                return;
            }
        }
        if (actor->buttons & LeftTrigger) {
            playActorAnimation(actor, 135, 4);
            setActorAction(actor, 16);
            return;
        }
        if ((actor->recentButtons & ButtonY) && useActorItem(actor))
            return;
        playFrameEvents(actor, actor->type->eventLists[3]);
    }
    stepBackwardTurn(actor);
}

void turnCrouchingBack(Actor *actor)
{
    if (!actor->phase) {
        actor->cameraMode = 8;
        actor->backward.animations = crouchBackAnimations;
        actor->backward.actions = crouchBackActions;
        actor->backward.turn = 0.02617994f;
    }
    if (actor->phase == 1) {
        if (tryCrouchStrideInput(actor))
            return;
        if (isPlayerActor(actor) && (actor->buttons & ButtonB)) {
            if (actor->buttons & Left) {
                setActorAction(actor, 6);
                return;
            }
            if (actor->buttons & Right) {
                setActorAction(actor, 7);
                return;
            }
        }
        if ((actor->recentButtons & ButtonY) && useActorItem(actor))
            return;
        if (!(actor->buttons & LeftTrigger)) {
            resetActorAction(actor, 4, 4);
            return;
        }
        playFrameEvents(actor, sneakTurnEvents);
    }
    stepBackwardTurn(actor);
}

void stepHeldDirection(Actor *actor, int clip, unsigned button, int blend)
{
    switch (actor->phase) {
    case 0:
        if (actor->flags & AnimationBlending)
            break;
        ++actor->phase;
        // Fall through once the previous blend finishes.
    case 1:
        playActorAnimation(actor, clip, blend);
        ++actor->phase;
        break;
    case 2:
        if (!(actor->buttons & button))
            finishActorAction(actor, actor->landingBlend);
    }
}

void walkBackward(Actor *actor)
{
    actor->cameraMode = 3;
    actor->landingBlend = 28;
    if (actor->recentButtons & ButtonA) {
        setActorAction(actor, 32);
        return;
    }
    if (actor->recentButtons & ButtonX) {
        if (actor->buttons & LeftTrigger)
            setActorAction(actor, 18);
        else
            setActorAction(actor, 60);
        return;
    }
    if ((actor->recentButtons & ButtonB) && tryGrabActor(actor))
        return;
    if ((actor->recentButtons & ButtonY) && useEnemyItem(actor))
        return;
    if (actor->buttons & LeftTrigger) {
        playActorAnimation(actor, 135, 4);
        setActorAction(actor, 16);
        return;
    }
    playFrameEvents(actor, actor->type->eventLists[3]);
    stepHeldDirection(actor, 8, Down, 8);
    addActorMovement(actor, actor->lighting.rotation.y, actor->type->lockedBackSpeed);
}
