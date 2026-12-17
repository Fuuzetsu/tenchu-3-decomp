#include "actor_contact.h"
#include "actor_events.h"
#include "frame_effects.h"
#include "results.h"
#include "stealth_step.h"

void stepGroundStealth(Actor *actor)
{
    StealthStep s;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->lighting.viewDetail[1] = 0;
        actor->lighting.viewDetail[0] = 0;
        ++missionStats[actor->playerIndex].stealthKills;
        actor->appearanceTimer = 0;
        actor->stateFlags = 64;
        actor->combatFlags |= 64;
        actor->flags |= 32;
        s.victim = actor->stealth.other;
        copyVector(&actor->lighting.position, &s.victim->lighting.position);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, actor->stealth.animation, 0);
        pairActors(actor, actor->stealth.other);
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
        break;
    case 3:
        unpairActors(actor);
        blendModelChannel(&actor->lighting, 2, 0, 1.0f);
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
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + actor->stealth.turn);
        finishActorAction(actor, actor->landingBlend);
    }
}

void stepAirStealth(Actor *actor)
{
    StealthStep s;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        s.victim = actor->stealth.other;
        s.victim->lighting.rotation.y = headingXZ(actor->stagePosition.x - s.victim->stagePosition.x,
                                                  actor->stagePosition.z - s.victim->stagePosition.z);
        actor->lighting.rotation.y = s.victim->lighting.rotation.y;
        actor->viewHeading = actor->lighting.rotation.y;
        copyVector(&actor->lighting.position, &s.victim->lighting.position);
        actor->stealth.heading = actor->lighting.rotation.y;
        actor->combatFlags |= 64;
        actor->stateFlags = 0x240;
        actor->flags |= 48;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, actor->stealth.animation, 0);
        ++missionStats[actor->playerIndex].stealthKills;
        actor->appearanceTimer = 0;
        pairActors(actor, actor->stealth.other);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        ++actor->phase;
        break;
    case 2:
        if (actor->stagePosition.y + 2 >= actor->stealth.other->position.y) {
            actor->stateFlags &= ~0x200;
            splashActorEffect(actor, 2);
            playFootstep(actor, 7);
            actor->phase = 3;
        }
        // The approach can end before or on the landing frame.
    case 3:
        if (actor->flags & AnimationEnded) {
            playActorAnimation(actor, actor->stealth.finishAnimation, 0);
            actor->lighting.motionFlags |= 1;
            actor->phase = 4;
        } else {
#include "stealth_skip.inl"
        }
        break;
    case 4:
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~64;
            ++actor->phase;
        }
        break;
    case 5:
        unpairActors(actor);
        blendModelChannel(&actor->lighting, 2, 0, 1.0f);
        requestModelEffect(&actor->lighting, 0);
        actor->combatFlags &= ~64;
        actor->lighting.motionFlags &= ~1;
        actor->flags &= ~AnchorsSet;
        releaseActorAnchors(actor);
        if (actor->stealth.restoreHeading) {
            oppositeMotionOffset(actor, 0, &s.x, &s.z);
            actor->lighting.position.x += s.x;
            actor->lighting.position.z += s.z;
            actor->cameraMode = 10;
        }
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + actor->stealth.turn);
        finishActorAction(actor, actor->landingBlend);
    }
}
