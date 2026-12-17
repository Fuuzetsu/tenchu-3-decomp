#include "item_use.h"
#include "camera_control.h"
#include "linkage.h"
#include "projection.h"
#include "screen.h"
#include "weapon_effects.h"

DATA_SECTION ActorFrameEvent blowpipeEvents[] = {
    {6, FrameEffect, 3, 3}, {6, FrameEffect, 3, 2},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent fireArrowEvents[] = {
    {8, FrameEffect, 1, 3}, {8, FrameEffect, 1, 2}, {8, FrameFootstep, 2, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

void fireLowArrow(Actor *actor)
{
    WeaponEffect *bolt;
    ItemMotion *action = &actor->itemMotion;
    float range;
    Vec4 head, delta;
#define FIRE_ARROW
#include "low_shot.inl"
#undef FIRE_ARROW
}

void fireLowDart(Actor *actor)
{
#define BLOWPIPE
#include "low_shot.inl"
#undef BLOWPIPE
}

void fireArrow(Actor *actor)
{
    enum { aimMode = 39 };
    struct {
        Matrix4 rotation;
        float padding;
        Vec4 forward;
        Actor *target;
        Vec4 direction, origin;
        float range;
        ActorAnimation *animation;
        ItemMotion *motion;
        WeaponEffect *arrow;
    } s;
    s.motion = &actor->itemMotion;
    switch (actor->phase) {
#define FIRE_ARROW
#include "ready_shot.inl"
#undef FIRE_ARROW
    case 4:
        if (actor->lighting.frame >= actor->itemMotion.releaseFrame) {
            s.range = 1000.0f;
            s.motion->arrow = allocateWeaponEffect(25, 9, &actor->lighting, actor);
            s.arrow = s.motion->arrow;
            jointPosition(&s.origin, &actor->lighting, 9);
            s.arrow->flags |= 2;
            if (actor->cameraMode == aimMode) {
                subtractVector(&s.direction, &(*actor->cameraSlot)->target, &(*actor->cameraSlot)->eye);
                normalizeXYZ(&s.direction);
                scaleXYZ(&s.arrow->target, &s.direction, s.range);
                addPosition(&s.arrow->target, &s.origin);
            } else if (!isPlayerActor(actor) && actor->enemyTarget) {
                s.target = actor->enemyTarget;
                jointPosition(&s.arrow->target, &s.target->lighting, 20);
            } else {
                zeroVector(&s.forward);
                s.forward.z = -s.range;
                applyRotationX(&s.rotation, &identity, 0.06981317f);
                applyRotationY(&s.rotation, &s.rotation, actor->lighting.rotation.y);
                setProjection(&s.rotation);
                applyProjection(&s.arrow->target, &s.forward);
                addPosition(&s.arrow->target, &s.origin);
            }
            lockPlayerView(actor->playerIndex);
            actor->lighting.renderFlags |= 0x20000000;
            actor->phase = 5;
        }
    case 5:
        playFrameEvents(actor, fireArrowEvents);
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, 33);
        return;
    case 6:
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, 34);
        return;
    }
    if (actor->recentButtons & (ButtonX | LeftTrigger)) {
        actor->lighting.motionFlags &= ~1;
        refundHeldItem(actor, ItemCodeBase + 18);
        retireHeldItem(actor);
        actor->phase = 6;
        if (actor->cameraMode == aimMode && (actor->buttons & WhiteButton))
            lockPlayerView(actor->playerIndex);
    }
    if (actor->cameraMode == aimMode)
        drawAimMarker(1, 1, actor->playerIndex);
}

void fireDart(Actor *actor)
{
    enum { aimMode = 38 };
    ActorAnimation *animation;
    switch (actor->phase) {
#include "ready_shot.inl"
    case 4:
        if (actor->lighting.frame >= actor->itemMotion.releaseFrame) {
            releaseHeldItem(actor->itemMotion.dart);
            actor->interactionItem->flags |= ItemConsumed;
            actor->phase = 5;
        }
    case 5:
        playFrameEvents(actor, blowpipeEvents);
        if (actor->flags & AnimationEnded) {
            retireHeldItem(actor);
            finishActorAction(actor, 35);
        }
        return;
    case 6:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 7;
    case 7:
        finishActorAction(actor, 36);
        return;
    }
    if (actor->recentButtons & (ButtonX | LeftTrigger)) {
        actor->lighting.motionFlags &= ~1;
        refundHeldItem(actor, ItemCodeBase + 7);
        retireHeldItem(actor);
        actor->phase = 7;
        if (actor->cameraMode == aimMode && (actor->buttons & WhiteButton))
            lockPlayerView(actor->playerIndex);
    }
    if (actor->cameraMode == aimMode)
        drawAimMarker(1, 1, actor->playerIndex);
}

void useFireArrow(Actor *actor)
{
    if (actor->stateFlags & StateLowStance) {
        actor->updateAction = fireLowArrow;
        fireLowArrow(actor);
    } else {
        actor->updateAction = fireArrow;
        fireArrow(actor);
    }
}

void useBlowpipe(Actor *actor)
{
    if (actor->stateFlags & StateLowStance) {
        actor->updateAction = fireLowDart;
        fireLowDart(actor);
    } else {
        actor->updateAction = fireDart;
        fireDart(actor);
    }
}
