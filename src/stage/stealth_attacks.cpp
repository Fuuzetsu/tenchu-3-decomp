#include "actor_events.h"
#include "character.h"
#include "enemy.h"
#include "linkage.h"
#include "stealth.h"

DATA_SECTION ActorFrameEvent rikimaruFrontKill[] = {
    {26, FrameSound, 29, 0}, {97, FrameEffect, 7, 1}, {100, FrameUnpair, 0, 0},
    {184, FrameSound, 58, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruRearKill[] = {
    {136, FrameEffect, 7, 1}, {140, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruLeftKill[] = {
    {73, FrameSound, 58, 0}, {73, FrameEffect, 7, 1}, {80, FrameUnpair, 0, 0},
    {120, FrameEffect, 7, 1}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruRightKill[] = {
    {85, FrameEffect, 7, 1}, {145, FrameEffect, 7, 1}, {163, FrameUnpair, 0, 0},
    {228, FrameSound, 58, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent rikimaruAirKill[] = {
    {103, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameFrontKill[] = {
    {114, FrameEffect, 7, 1}, {115, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameRearKill[] = {
    {89, FrameUnpair, 0, 0}, {94, FrameEffect, 7, 1}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameLeftKill[] = {
    {63, FrameEffect, 7, 1}, {67, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameRightKill[] = {
    {115, FrameEffect, 7, 1}, {136, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameAirKill[] = {
    {117, FrameEffect, 7, 1}, {120, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuRearKill[] = {
    {119, FrameXRay, 0, 0}, {184, FrameHeart, 5, 120}, {236, FrameUnpair, 0, 0},
    {284, FrameSound, 3, 0}, {284, FrameBlendRightHand, 4, 1}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuFrontKill[] = {
    {109, FrameXRay, 3, 0}, {165, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuLeftKill[] = {
    {30, FrameNegative, 1, 10}, {33, FrameXRay, 1, 0}, {114, FrameNegative, 1, 10},
    {115, FrameXRay, 2, 0}, {200, FrameNegative, 1, 10}, {201, FrameXRay, 5, 0},
    {231, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuRightKill[] = {
    {171, FrameNegative, 1, 10}, {172, FrameXRay, 4, 0}, {229, FrameUnpair, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

// Each of the five entry points takes the address of the motion
// block but writes the fields directly through the actor.
#define KILL_TIMING(list, angle)     \
    actor->events = list;            \
    actor->stealth.turn = angle;     \
    break

void rearStealth(Actor *actor)
{
    StealthMotion *motion = &actor->stealth;
    Actor *victim;
    (void)motion;
    switch (actor->phase) {
    case 0:
        actor->stealth.animation = 87;
        actor->stealth.restoreHeading = 1;
        actor->shotId = 1;
        actor->landingBlend = 12;
        switch (actor->type->character) {
        default: KILL_TIMING(rikimaruRearKill, 0);
        case Ayame: KILL_TIMING(ayameRearKill, 2.6703539f);
        case Tesshu: KILL_TIMING(tesshuRearKill, 0);
        }
        victim = actor->stealth.other;
        victim->lighting.rotation.y = headingXZ(victim->stagePosition.x - actor->stagePosition.x,
                                                victim->stagePosition.z - actor->stagePosition.z);
        actor->lighting.rotation.y = victim->lighting.rotation.y;
        actor->flags |= 0x100;
        actor->viewHeading = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
        actor->flags |= 0x400000;
        break;
    case 1: case 2:
        if (actor->events)
            playFrameEvents(actor, actor->events);
    }
    stepGroundStealth(actor);
}

void frontStealth(Actor *actor)
{
    StealthMotion *motion = &actor->stealth;
    Actor *victim;
    (void)motion;
    switch (actor->phase) {
    case 0:
        actor->stealth.animation = 85;
        actor->stealth.restoreHeading = 0;
        actor->shotId = 0;
        actor->landingBlend = 13;
        switch (actor->type->character) {
        default: KILL_TIMING(rikimaruFrontKill, 0);
        case Ayame: KILL_TIMING(ayameFrontKill, -0.62831855f);
        case Tesshu:
            createStealthNeedle(actor, 5);
            blendModelChannel(&actor->lighting, 2, 4, 10);
            KILL_TIMING(tesshuFrontKill, 0);
        }
        victim = actor->stealth.other;
        victim->lighting.rotation.y = headingXZ(actor->stagePosition.x - victim->stagePosition.x,
                                                actor->stagePosition.z - victim->stagePosition.z);
        actor->lighting.rotation.y = victim->lighting.rotation.y;
        actor->viewHeading = actor->lighting.rotation.y;
        break;
    case 1: case 2:
        if (actor->events)
            playFrameEvents(actor, actor->events);
    }
    stepGroundStealth(actor);
}

#define FROM_LEFT
#include "side_stealth.inl"
#undef FROM_LEFT
#include "side_stealth.inl"

void airStealth(Actor *actor)
{
    StealthMotion *motion = &actor->stealth;
    (void)motion;
    switch (actor->phase) {
    case 0:
        actor->flags &= ~0x460000;
        actor->lighting.motionFlags &= ~1;
        actor->preAction = actor->postAction = idleActor;
        actor->stealth.animation = 93;
        actor->stealth.finishAnimation = 94;
        actor->stealth.restoreHeading = 1;
        actor->shotId = 4;
        actor->landingBlend = 16;
        actor->phaseFrame = 0;
        switch (actor->type->character) {
        default: KILL_TIMING(rikimaruAirKill, 0);
        case Ayame: KILL_TIMING(ayameAirKill, 2.4434609f);
        case Tesshu: actor->events = 0;
        }
        break;
    case 3: case 4: case 5:
        if (actor->events)
            playFrameEvents(actor, actor->events);
    }
    stepAirStealth(actor);
}
