#include "bs22_actions.h"
#include "camera_control.h"
#include "enemy.h"
#include "grab_action.h"
#include "linkage.h"
#include "screen.h"
#include "stealth.h"

DATA_SECTION ActorFrameEvent bs22GrabEvents[] = {
    {30, FrameSound, 67, 0}, {33, FrameVoice, 19, 0}, {67, FrameVisibility, 1, 1},
    {70, FrameSound, 58, 0}, {72, FrameCutEffect, 20, 0}, {74, FrameSound, 5, 0},
    {75, FrameSound, 2, 0}, {75, FrameSubjectVoice, 9, 0}, {86, FrameVisibility, 1, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

void bs22Grab(Actor *actor)
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000200;
        endAttack(actor);
        actor->flags |= 0xa0;
        actor->preAction = actor->postAction = idleActor;
        ++actor->phase;
        break;
    case 1:
        copyVector(&actor->lighting.position, &target->lighting.position);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 0);
        pairActors(actor, target);
        actor->lighting.motionFlags |= 1;
        actor->cameraMode = 0;
        actor->shotId = 0;
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame >= 72) {
            unpairActors(actor);
            actor->phase = 3;
        } else if (grabTargetReleased(actor, target)) {
            actor->phase = 4;
            break;
        }
    case 3:
        playFrameEvents(actor, bs22GrabEvents);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 4;
    case 4:
        actor->cameraMode = 0;
        actor->shotId = 0;
        actor->combatFlags &= ~64;
        actor->lighting.motionFlags &= ~1;
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 1.8730525f);
        releaseHorizontalAnchors(actor);
        resetActorAction(actor, 0, 0);
    }
}

#define BS22_THROW
#include "ayame_held.inl"
#undef BS22_THROW

void selectBs22Held(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    switch (holder->attachment->id) {
    default:
        actor->updateAction = bs22Held;
        bs22Held(actor);
        break;
    case 17: case 21:
        actor->updateAction = standardEnemyHeld;
        standardEnemyHeld(actor);
    }
}
