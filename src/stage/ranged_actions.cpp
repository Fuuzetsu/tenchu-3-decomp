#include "item_use.h"
#include "camera_control.h"
#include "replay_effects.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent bambooGunEvents[] = {
    {22, FrameSound, 67, 0}, {49, FrameSound, 3129, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

#define FACE_CAMERA()                                                                     \
    actor->flags |= 0x100;                                                                \
    actor->viewHeading = actor->lighting.rotation.y;                                       \
    if (actor->playerIndex < 2) {                                                         \
        if (cameraState(actor->playerIndex) == 1)                                         \
            lockPlayerView(actor->playerIndex);                                           \
        if (cameraState(actor->playerIndex)) {                                            \
            actor->turnGoal = headingTo((*actor->cameraSlot)->target.x,                   \
                                        (*actor->cameraSlot)->target.z,                   \
                                        (*actor->cameraSlot)->eye.x,                      \
                                        (*actor->cameraSlot)->eye.z);                     \
            turnToAim(actor);                                                             \
        }                                                                                 \
    }

void useBambooGun(Actor *actor)
{
    Vec4 muzzle, flare;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 16;
        actor->cameraMode = 0;
        actor->flags |= 32;
        actor->lighting.motionFlags |= 1;
        playActorAnimation(actor, 219, actor->itemMotion.blendFrames);
        actor->interactionItem = spawnItem(actor, 26, 0);
        ++actor->phase;
        actor->phaseFrame = 0;
        actor->itemMotion.aimTime = 0;
        break;
    case 1:
        if (actor->lighting.frame > 20) {
            actor->interactionItem->flags &= ~ItemCulled;
            FACE_CAMERA();
            ++actor->phase;
        }
    case 2:
        playFrameEvents(actor, bambooGunEvents);
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, 220, 0);
            actor->lighting.motionFlags &= ~1;
            actor->phase = 3;
        }
        break;
    case 3:
        if (actor->lighting.frame >= 2) {
            jointPosition(&muzzle, &actor->lighting, 4);
            muzzle.x = actor->stagePosition.x;
            muzzle.z = actor->stagePosition.z;
            createRangedShot(actor, &muzzle);
            actor->interactionItem->flags |= ItemConsumed;
            ++actor->phase;
        }
    case 4:
        if (actor->lighting.frame >= 8) {
            jointPosition(&flare, &actor->lighting, 4);
            createGunHit(&flare);
            actor->interactionItem->flags |= RetireItem;
            ++actor->phase;
        }
    case 5:
        playFrameEvents(actor, hookEvents);
        if (actor->flags & AnimationEnded) {
            retireHeldItem(actor);
            finishActorAction(actor, 39);
        }
        break;
    case 6:
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, 40);
    }
}

void useSpreadShot(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->flags |= 32;
        actor->lighting.motionFlags |= 1;
        playActorAnimation(actor, 103, actor->itemMotion.blendFrames);
        actor->spread = createSpreadGroup(actor, actor->actionItemCode);
        playActorSound(25, actor);
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            playActorSound(54, actor);
            playActorAnimation(actor, 104, 0);
            FACE_CAMERA();
            actor->lighting.motionFlags &= ~1;
            ++actor->phase;
            animation = &actor->animations[actor->animation];
            switch (animation->modelId) {
            default: actor->itemMotion.releaseFrame = 14; break;
            case 6: actor->itemMotion.releaseFrame = 12; break;
            case 9: actor->itemMotion.releaseFrame = 16;
            }
        }
        break;
    case 2:
        if (actor->lighting.frame >= actor->itemMotion.releaseFrame) {
            actor->spread->flags |= ItemTriggered;
            ++actor->phase;
        }
        break;
    case 3:
        playFrameEvents(actor, hookEvents);
        if (actor->flags & AnimationEnded) {
            actor->flags &= ~0x100;
            finishActorAction(actor, 37);
        }
    }
}
