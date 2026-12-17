#include "combo.h"
#include "combo_select.h"
#include "item_use.h"
#include "linkage.h"

DATA_SECTION ActorFrameEvent alternateSingleHit[] = {
    {2, FrameVisibility, 1, 1}, {14, FrameRandomSound, 4, 0}, {33, FrameRandomSound, 4, 0},
    {33, FrameDamage, 10, 10}, {33, FrameBeginAttack, 1, 0x10000},
    {51, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent alternateDoubleHit[] = {
    {2, FrameVisibility, 1, 1}, {14, FrameRandomSound, 4, 0}, {14, FrameDamage, 5, 5},
    {14, FrameBeginAttack, 1, 0x10000}, {20, FrameRandomSound, 4, 0},
    {35, FrameEndAttack, 0, 0}, {44, FrameDamage, 8, 8}, {44, FrameBeginAttack, 1, 0x10000},
    {60, FrameEndAttack, 0, 0}, {80, FrameVisibility, 1, 0}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent upperStraightEvents[] = {
    {15, FrameSound, 58, 0}, {18, FrameDamage, 10, 10}, {18, FrameBeginAttack, 0xc0004, 0xb0000},
    {19, FrameEffect, 1, 3}, {19, FrameFootstep, 2, 0}, {21, FrameEndAttack, 0, 0},
    {27, FrameEffect, 1, 3}, {27, FrameFootstep, 2, 0}, {31, FrameSound, 58, 0},
    {33, FrameDamage, 10, 10}, {33, FrameBeginAttack, 0xac0010, 0x20000},
    {33, FrameShake, 1, 0}, {34, FrameEffect, 1, 2}, {34, FrameFootstep, 2, 0},
    {35, FrameVoice, 17, 0}, {38, FrameEndAttack, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void alternateDoubleStrike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setJointAnchors(actor);
        actor->attack.animation = 119;
        actor->attack.startBlend = 0;
        actor->events = alternateDoubleHit;
        actor->landingBlend = 53;
    }
    stepCombo(actor);
}

void alternateSingleStrike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->cameraMode = 0;
        actor->attack.animation = 118;
        actor->attack.startBlend = 9;
        actor->landingBlend = 54;
        actor->events = alternateSingleHit;
        actor->phaseFrame = 0;
        setActorAnchors(actor, 0);
    }
    stepCombo(actor);
}

void upperStraightCombo(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        endAttack(actor);
        setAttachmentVisibility(&actor->lighting, 1, 0);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->attack.animation = 114;
        actor->attack.startBlend = 3;
        actor->landingBlend = 52;
        actor->events = upperStraightEvents;
        setActorAnchors(actor, 0);
        actor->slideSpeed = 10;
    default:
        if (actor->lighting.frame >= 16 && actor->lighting.frame <= 21) {
            scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.2f);
            actor->slideSpeed *= 0.8f;
        }
    }
    stepCombo(actor);
}

void tesshuSlidingStrike(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorAnchors(actor, 0);
        actor->attack.animation = 115;
        actor->attack.startBlend = 0;
        actor->events = actor->type->eventLists[7];
        actor->landingBlend = 53;
        actor->slideSpeed = 5;
        break;
    case 1:
        if (actor->lighting.frame >= 18 && actor->lighting.frame <= 40) {
            scaleActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed, 0.1f);
            actor->slideSpeed *= 0.98f;
        }
        if (actor->lighting.frame >= 34 && actor->lighting.frame <= 47 && tryQueuedAttack58(actor))
            return;
    }
    stepCombo(actor);
    if (!actor->animation) {
        actor->flags &= ~0x50;
        releaseActorAnchors(actor);
    }
}

SELECT_ATTACK(tesshuAttack58, upperStraightCombo, alternateDoubleStrike)
SELECT_ATTACK(tesshuAttack59, tesshuSlidingStrike, alternateSingleStrike)
