#include "actor_contact.h"
#include "actor_events.h"
#include "actor_fall.h"
#include "character.h"
#include "enemy.h"
#include "linkage.h"
#include "results.h"
#include "stealth_step.h"

DATA_SECTION ActorFrameEvent rikimaruStepKill[] = {
    {144, FrameClearState, 64, 0}, {162, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent ayameStepKill[] = {
    {144, FrameClearState, 64, 0}, {162, FrameUnpair, 0, 0}, {-1, FrameEnd, ~0u, ~0u}
};
DATA_SECTION ActorFrameEvent tesshuStepKill[] = {
    {134, FrameXRay, 3, 0}, {160, FrameClearState, 64, 0}, {214, FrameUnpair, 0, 0},
    {-1, FrameEnd, ~0u, ~0u}
};

void ayameAirStealth(Actor *actor)
{
    StealthStep s;
    s.victim = actor->stealth.other;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->combatFlags |= 64;
        actor->stateFlags = 0x240;
        s.victim->lighting.rotation.y = headingXZ(actor->stagePosition.x - s.victim->stagePosition.x,
                                                  actor->stagePosition.z - s.victim->stagePosition.z);
        actor->lighting.rotation.y = s.victim->lighting.rotation.y;
        actor->viewHeading = actor->lighting.rotation.y;
        copyVector(&actor->lighting.position, &s.victim->lighting.position);
        actor->flags |= 0x40030;
        actor->lighting.motionFlags |= 1;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 94, 0);
        ++missionStats[actor->playerIndex].stealthKills;
        actor->appearanceTimer = 0;
        actor->preAction = actor->postAction = idleActor;
        pairActors(actor, s.victim);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 4;
        ++actor->phase;
    case 2:
        actor->movement.y = s.victim->stagePosition.y - s.victim->previousPosition.y;
        if (actor->lighting.frame > 108) {
            unpairActors(actor);
            actor->stateFlags &= ~0x200;
            ++actor->phase;
            break;
        }
    case 3:
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~64;
            ++actor->phase;
        } else {
#include "stealth_skip.inl"
        }
        break;
    case 4:
        requestModelEffect(&actor->lighting, 0);
        actor->combatFlags &= ~64;
        actor->lighting.motionFlags &= ~1;
        releaseActorAnchors(actor);
        if (actor->stealth.restoreHeading) {
            oppositeMotionOffset(actor, 0, &s.x, &s.z);
            actor->lighting.position.x += s.x;
            actor->lighting.position.z += s.z;
            actor->cameraMode = 10;
        }
        actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 2.4434609f);
        finishActorAction(actor, 16);
    }
}

void acrossStepStealth(Actor *actor)
{
    Actor *victim = actor->stealth.other;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x240;
        actor->combatFlags |= 64;
        actor->flags |= 0xa0;
        victim->lighting.rotation.y = headingXZ(actor->stagePosition.x - victim->stagePosition.x,
                                                actor->stagePosition.z - victim->stagePosition.z);
        actor->lighting.rotation.y = victim->lighting.rotation.y;
        actor->viewHeading = actor->lighting.rotation.y;
        copyVector(&actor->lighting.position, &victim->lighting.position);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 96, 0);
        ++missionStats[actor->playerIndex].stealthKills;
        actor->appearanceTimer = 0;
        pairActors(actor, actor->stealth.other);
        actor->preAction = actor->postAction = idleActor;
        switch (actor->type->character) {
        default:
            actor->events = rikimaruStepKill;
            actor->unpairFrame = 162;
            break;
        case Ayame:
            actor->events = ayameStepKill;
            actor->unpairFrame = 162;
            break;
        case Tesshu:
            createStealthNeedle(actor, 5);
            blendModelChannel(&actor->lighting, 2, 4, 10);
            actor->events = tesshuStepKill;
            actor->unpairFrame = 214;
        }
        ++actor->phase;
        break;
    case 1:
        copyVector(&actor->lighting.position, &victim->lighting.position);
        actor->cameraMode = 49;
        actor->shotId = 5;
        actor->lighting.motionFlags |= 1;
        ++actor->phase;
        break;
    case 2:
        if (actor->pressedButtons & ButtonB) {
            skipStealthAttack(actor);
            break;
        }
        playFrameEvents(actor, actor->events);
        if (actor->lighting.frame < actor->unpairFrame)
            copyVector(&actor->lighting.position, &victim->lighting.position);
        if (!(actor->flags & AnimationEnded))
            break;
        startActorDrop(actor);
        unpairActors(actor);
        actor->stateFlags &= ~64;
        actor->flags &= ~0x80;
        actor->speedDecay = actor->type->character == Tesshu ? 8.0f : 0.0f;
        actor->cameraMode = 0;
        ++actor->phase;
    case 3:
        addActorMovement(actor, actor->lighting.rotation.y, actor->speedDecay);
        actor->speedDecay *= 0.9f;
        if (stepActorDrop(actor, 9, 0.2f)) {
            finishActorDrop(actor);
            actor->preAction = actor->postAction = idleActor;
            actor->flags &= ~0x60100;
            actor->stateFlags &= ~0x200;
            actor->lighting.motionFlags &= ~1;
            releaseHorizontalAnchors(actor);
            actor->combatFlags |= 8;
            actor->lighting.position.y = actor->landingPosition.y;
            playActorAnimation(actor, actor->type->character == Tesshu ? 106 : 70, 0);
            ++actor->phase;
        } else if (actor->buttons & ButtonA)
            skipStealthAttack(actor);
        break;
    case 4:
        playFrameEvents(actor, landingEvents);
        if (actor->flags & AnimationEnded) {
            blendModelChannel(&actor->lighting, 2, 0, 1);
            requestModelEffect(&actor->lighting, 0);
            actor->flags &= ~0x100;
            resetActorAction(actor, 0, 0);
        }
    }
}
