#include "attack_selection.h"
#include "attack_target.h"
#include "enemy_behavior.h"
#include "enemy_combo.h"
#include "item_use.h"
#include "linkage.h"
#include "revival.h"
#include "screen.h"
#include "wall_cling.h"

DATA_SECTION ActorFrameEvent em04SpecialEvents[] = {
    {1, FrameVisibility, 1, 1}, {5, FrameEffect, 1, 2}, {5, FrameFootstep, 4, 0},
    {20, FrameRandomSound, 1, 0}, {24, FrameDamage, 14, 14}, {24, FrameBeginAttack, 4, 0x10000},
    {26, FrameEffect, 1, 3}, {26, FrameFootstep, 4, 0}, {32, FrameVisibility, 1, 0},
    {32, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent em23SpecialEvents[] = {
    {1, FrameVisibility, 1, 1}, {5, FrameEffect, 1, 2}, {5, FrameFootstep, 4, 0},
    {20, FrameRandomSound, 1, 0}, {24, FrameDamage, 10, 10},
    {24, FrameBeginAttack, 0xa00004, 0x20000}, {26, FrameEffect, 1, 3},
    {26, FrameFootstep, 4, 0}, {32, FrameVisibility, 1, 0}, {32, FrameEndAttack, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent em02SpecialEvents[] = {
    {1, FrameVisibility, 1, 1}, {5, FrameEffect, 1, 2}, {5, FrameFootstep, 4, 0},
    {20, FrameRandomSound, 1, 0}, {24, FrameDamage, 12, 12}, {24, FrameBeginAttack, 4, 0x10000},
    {26, FrameEffect, 1, 3}, {26, FrameFootstep, 4, 0}, {32, FrameVisibility, 1, 0},
    {32, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void advanceGuardWallJump(Actor *actor, int animation)
{
    WallCling *wall = &actor->wall;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 1);
        if (actor->flags & 0x100) {
            actor->lighting.rotation.y = actor->viewHeading;
            actor->flags &= ~0x100;
        }
        actor->stateFlags |= 2;
        actor->stateFlags &= ~StateOnWall;
        actor->flags |= AnchorsSet;
        actor->flags |= 32;
        setActorAnchors(actor, 135);
        playActorAnimation(actor, animation, 0);
        wall->jumpSpeed = 7;
        actor->speedDecay = 0.99f;
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, actor->events);
        addActorMovement(actor, actor->lighting.rotation.y, wall->jumpSpeed);
        wall->jumpSpeed *= actor->speedDecay;
        if (actor->flags & AnimationEnded) {
            releaseActorAnchors(actor);
            actor->flags &= ~AnchorsSet;
            playActorAnimation(actor, 135, 0);
            setActorAction(actor, 18);
        }
    }
}

void guardWallJump(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->events = wallJumpEvents;
    }
    advanceGuardWallJump(actor, 142);
}

#define GUARD_SPECIAL(name, track)                    \
void name(Actor *actor)                               \
{                                                     \
    switch (actor->phase) {                           \
    case 0:                                           \
        actor->cameraMode = 0;                        \
        actor->attack.animation = 141;                \
        actor->attack.startBlend = 8;                 \
        actor->landingBlend = 54;                     \
        actor->events = track;                        \
        actor->phaseFrame = 0;                        \
        setActorAnchors(actor, 0);                    \
    }                                                 \
    stepCombo(actor);                                 \
}

GUARD_SPECIAL(em02Special, em02SpecialEvents)
GUARD_SPECIAL(em04Special, em04SpecialEvents)

void em23Attack58(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100;
        actor->flags |= 32;
        actor->flags &= ~0x400;
        actor->combatFlags |= InhibitPatrolAction;
        actor->lighting.motionFlags &= ~1;
        actor->attack.holdTime = 0;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 126, 5);
        actor->slideSpeed = 6;
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 127, 5);
        ++actor->phase;
    case 2:
        playFrameEvents(actor, actor->type->eventLists[13]);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        ++actor->attack.holdTime;
        if (actor->attack.holdTime < (gameFlags & Timing50Hz ? 50 : 60))
            break;
        playActorAnimation(actor, 128, 5);
        ++actor->phase;
    case 3:
        if (actor->lighting.frame < 18) {
            actor->slideSpeed -= 0.4f;
            if (0.0f >= actor->slideSpeed)
                actor->slideSpeed = FLOAT_COMPONENT(0.0f);
        }
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (actor->flags & AnimationEnded) {
            finishActorAction(actor, 69);
            setAttachmentVisibility(&actor->lighting, 1, 0);
            actor->flags &= ~32;
            actor->combatFlags &= ~InhibitPatrolAction;
        }
    }
}

void em23Special(Actor *actor)
{
    CollisionBody *body;
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->attack.animation = 141;
        actor->attack.startBlend = 8;
        actor->landingBlend = 54;
        actor->events = em23SpecialEvents;
        actor->phaseFrame = 0;
        aimPlayerAttack(actor);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
    }
    body = actor->contact;
    if (body && actorDamageCategory(body->category)) {
        actor->attack.specialTarget = body;
        actor->phaseFrame = 1;
    }
    if (actor->lighting.frame > 50 && actor->phaseFrame) {
        actor->stateFlags &= ~2;
        actor->flags &= ~32;
        if ((actor->recentButtons & ButtonA) && (actor->recentButtons & ButtonB)) {
            setActorAction(actor, 57);
            return;
        }
        if (actor->recentButtons & ButtonX) {
            setActorAction(actor, 60);
            return;
        }
    }
    stepCombo(actor);
}

void em23Attack59(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        setActorAnchors(actor, 0);
        actor->attack.animation = 115;
        actor->attack.startBlend = 0;
        actor->slideSpeed = 13;
        actor->events = actor->type->eventLists[7];
        actor->landingBlend = 53;
        break;
    case 1:
        if (actor->lighting.frame > 4 && actor->lighting.frame <= 56) {
            scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
            actor->slideSpeed *= 0.95f;
        }
        if (actor->lighting.frame >= 39 && actor->lighting.frame <= 50 && tryQueuedAttack58(actor))
            return;
    }
    stepCombo(actor);
    if (!actor->animation) {
        actor->flags &= ~0x40;
        releaseActorAnchors(actor);
    }
}
