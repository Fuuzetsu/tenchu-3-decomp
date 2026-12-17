#include "actor_events.h"
#include "camera_control.h"
#include "enemy.h"
#include "grab_action.h"
#include "linkage.h"
#include "screen.h"
#include "stealth.h"

DATA_SECTION ActorFrameEvent ayameHeldEvents[] = {
    {4, FrameSound, 6}, {4, FrameBlendEyes, 7, 10}, {4, FrameBlendMouth, 1, 10},
    {49, FrameFootstep, 6}, {54, FrameSound, 32}, {54, FrameVoice, 8}, {-1, FrameEnd, ~0u, ~0u}
};

void ayameGrabAction(Actor *actor)
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000200;
        endAttack(actor);
        actor->flags |= 0xa0;
        actor->preAction = actor->postAction = idleActor;
        actor->appearanceTimer = 0;
        ++actor->phase;
        break;
    case 1:
        copyVector(&actor->lighting.position, &target->lighting.position);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 0);
        pairActors(actor, target);
        actor->lighting.motionFlags |= 1;
        actor->cameraMode = 49;
        actor->shotId = 7;
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame >= 56) {
            actor->flags |= 0x400000;
            unpairActors(actor);
            actor->phase = 3;
        } else if (grabTargetReleased(actor, target)) {
            setActorAction(actor, 28);
            break;
        }
    case 3:
        if (!(actor->flags & AnimationEnded))
            break;
        startActorDrop(actor);
        actor->phase = 4;
    case 4:
        if (absoluteValue(actor->stagePosition.y - target->stagePosition.y) > 220)
            actor->cameraMode = 0;
        if (stepActorDrop(actor, 7, 0.7f)) {
            finishActorDrop(actor);
            actor->lighting.motionFlags &= ~1;
            releaseHorizontalAnchors(actor);
            actor->lighting.position.x = actor->stagePosition.x;
            actor->lighting.position.z = actor->stagePosition.z;
            setActorAnchors(actor, 0);
            playActorAnimation(actor, 190, 0);
            actor->phase = 5;
        }
        break;
    case 5:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~64;
            actor->flags &= ~0x400000;
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            releaseHorizontalAnchors(actor);
            resetActorAction(actor, 0, 0);
        }
    }
}

#include "ayame_held.inl"
