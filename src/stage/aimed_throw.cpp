#include "item_use.h"
#include "camera_control.h"
#include "screen.h"

void resetAimView(Actor *actor)
{
    if (!(playerCameraFlags(actor->playerIndex) & (LockView | ManualLook | WaitWhiteRelease)))
        actor->cameraMode = 0;
    else
        unlockPlayerView(actor->playerIndex);
}

void throwProjectile(Actor *actor)
{
    ProjectileAction *shot = actor->projectile;
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 16;
        resetAimView(actor);
        actor->flags |= 32;
        actor->lighting.motionFlags |= 1;
        playActorAnimation(actor, shot->readyAnimation, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, shot->item, 0);
        playActorSound(shot->readySound, actor);
        ++actor->phase;
        actor->phaseFrame = 0;
        actor->itemMotion.aimTime = 0;
        return;
    case 1:
        if (actor->itemMotion.aimTime++ > (gameFlags & Timing50Hz ? 50 : 60) / 12) {
            actor->cameraMode = 37;
            actor->phase = 2;
            break;
        }
        if (!(actor->buttons & ButtonY))
            actor->phase = 2;
    case 2:
        if (actor->flags & AnimationEnded)
            actor->phase = 3;
        break;
    case 3:
        if (!(actor->buttons & ButtonY) || actor->cameraMode != 37) {
            playActorSound(shot->releaseSound, actor);
            playActorAnimation(actor, shot->releaseAnimation, 0);
            actor->lighting.motionFlags &= ~1;
            actor->phase = 4;
            if (isPlayerActor(actor)) {
                actor->flags |= 0x100;
                actor->viewHeading = actor->lighting.rotation.y;
                if (actor->playerIndex < 2) {
                    if (actor->cameraMode == 37)
                        lockPlayerView(actor->playerIndex);
                    if (cameraState(actor->playerIndex) == 2) {
                        actor->turnGoal = headingTo((*actor->cameraSlot)->target.x, (*actor->cameraSlot)->target.z,
                                                    (*actor->cameraSlot)->eye.x, (*actor->cameraSlot)->eye.z);
                        turnToAim(actor);
                    }
                } else if (actor->enemyTarget) {
                    actor->turnGoal = headingTo(actor->enemyTarget->position.x, actor->enemyTarget->position.z,
                                                actor->stagePosition.x, actor->stagePosition.z);
                    turnToAim(actor);
                }
            }
            if (shot->releaseAnimation == 220)
                actor->itemMotion.releaseFrame = 2;
            else {
                animation = &actor->animations[actor->animation];
                switch (animation->modelId) {
                default: actor->itemMotion.releaseFrame = 14; break;
                case 6: actor->itemMotion.releaseFrame = 12; break;
                case 9: actor->itemMotion.releaseFrame = 15;
                }
            }
            return;
        }
        break;
    case 4:
        if (actor->lighting.frame >= actor->itemMotion.releaseFrame) {
            releaseHeldItem(actor->interactionItem);
            ++actor->phase;
        }
    case 5:
        playFrameEvents(actor, hookEvents);
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, actor->landingBlend);
        return;
    case 6:
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, actor->itemMotion.cancelBlend);
        return;
    }
    if (actor->recentButtons & (ButtonX | LeftTrigger)) {
        actor->lighting.motionFlags &= ~1;
        refundHeldItem(actor, actor->interactionItem->category);
        retireHeldItem(actor);
        actor->phase = 6;
        if (actor->cameraMode == 37 && (actor->buttons & WhiteButton))
            lockPlayerView(actor->playerIndex);
    }
    if (actor->cameraMode == 37)
        drawAimMarker(1, 1, actor->playerIndex);
}

void throwLowProjectile(Actor *actor)
{
    ProjectileAction *shot = actor->projectile;
#include "low_shot.inl"
}

void resumeLowStance(Actor *actor)
{
    setActorAction(actor, 8);
    actor->cameraMode = 9;
    actor->stateFlags = StateLowStance;
    actor->phase = 13;
}
