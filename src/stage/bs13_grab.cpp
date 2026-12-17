#include "actor_events.h"
#include "bs13_actions.h"
#include "camera_control.h"
#include "controller.h"
#include "enemy.h"
#include "grab_action.h"
#include "linkage.h"
#include "replay_effects.h"
#include "stealth.h"

DATA_SECTION ActorFrameEvent bs13GrabEvents[] = {
    {12, FrameSound, 67, 0}, {13, FrameEffect, 1, 2}, {13, FrameFootstep, 4, 0},
    {14, FrameVoice, 15, 0}, {17, FrameEffect, 1, 3}, {17, FrameFootstep, 4, 0},
    {72, FrameSound, 48, 0}, {74, FrameVoice, 17, 0}, {75, FrameEffect, 1, 3},
    {75, FrameFootstep, 4, 0}, {80, FrameEffect, 1, 2}, {80, FrameFootstep, 4, 0},
    {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent bs19GrabEvents[] = {
    {12, FrameSound, 67, 0}, {13, FrameEffect, 1, 2}, {13, FrameFootstep, 4, 0},
    {14, FrameVoice, 22, 0}, {17, FrameEffect, 1, 3}, {17, FrameFootstep, 4, 0},
    {72, FrameSound, 48, 0}, {75, FrameEffect, 1, 3}, {75, FrameFootstep, 4, 0},
    {80, FrameEffect, 1, 2}, {80, FrameFootstep, 4, 0}, {-1, FrameEnd, ~0u, ~0u}
};

#include "bs13_grab.inl"
#define BS19_GRAB
#include "bs13_grab.inl"
#undef BS19_GRAB

void bs19ArmCapture(Actor *actor)
{
    Actor *target = 0;
    target = actor->shotSubject;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        endAttack(actor);
        releaseHorizontalAnchors(actor);
        playActorAnimation(actor, 191, 8);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame == 75)
            createArmSpark(&actor->lighting, &target->lighting);
        playFrameEvents(actor, actor->type->eventLists[15]);
        if (actor->lighting.frame < 321 && target->action != 39) {
            actor->phase = 100;
            break;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        unpairActors(actor);
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        finishActorAction(actor, 59);
    }
}

void bs19ArmVictim(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 64;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->cameraMode = 49;
        actor->shotId = 44;
        actor->flags &= ~AnchorsSet;
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 192, 8);
        ++actor->phase;
        break;
    case 2:
        if (holder->phase == 1 && holder->action != 38) {
            ++actor->phase;
            break;
        }
        if (!(actor->flags & AnimationEnded))
            break;
        ++actor->phase;
    case 3:
        actor->lighting.rotation.x = 0;
        actor->impact.reaction = 1;
        actor->actorSerial = 0;
        setActorAction(actor, 85);
    }
}
