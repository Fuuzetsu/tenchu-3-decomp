#include "actor_contact.h"
#include "actor_events.h"
#include "enemy.h"
#include "linkage.h"
#include "results.h"
#include "stealth_step.h"

DATA_SECTION ActorFrameEvent tesshuAirEvents[] = {
    {158, FrameNegative, 1, 10}, {159, FrameXRay, 6, 0},
    {212, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};

void tesshuAirStealth(Actor *actor)
{
    StealthStep s;
    s.victim = actor->stealth.other;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->flags |= 0x100;
        s.victim->lighting.rotation.y = headingXZ(actor->stagePosition.x - s.victim->stagePosition.x,
                                                  actor->stagePosition.z - s.victim->stagePosition.z);
        actor->lighting.rotation.y = s.victim->lighting.rotation.y;
        actor->viewHeading = actor->lighting.rotation.y;
        copyVector(&actor->lighting.position, &s.victim->lighting.position);
        actor->stealth.heading = actor->lighting.rotation.y;
        actor->combatFlags |= 64;
        actor->stateFlags = 64;
        actor->flags |= 0x40030;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 94, 0);
        ++missionStats[actor->playerIndex].stealthKills;
        actor->appearanceTimer = 0;
        actor->preAction = actor->postAction = idleActor;
        pairActors(actor, s.victim);
        actor->shotId = 4;
        actor->stealth.turn = 0;
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~64;
            ++actor->phase;
        } else {
#include "stealth_skip.inl"
        }
        playFrameEvents(actor, tesshuAirEvents);
        break;
    case 3:
        unpairActors(actor);
        requestModelEffect(&actor->lighting, 0);
        actor->combatFlags &= ~64;
        actor->lighting.motionFlags &= ~1;
        actor->flags &= ~0x100;
        releaseActorAnchors(actor);
        if (actor->stealth.restoreHeading) {
            actor->lighting.rotation.y = actor->viewHeading;
            oppositeMotionOffset(actor, 0, &s.x, &s.z);
            actor->lighting.position.x += s.x;
            actor->lighting.position.z += s.z;
            actor->cameraMode = 10;
        }
        finishActorAction(actor, actor->landingBlend);
    }
}
