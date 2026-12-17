#include "actor_events.h"
#include "em15_actions.h"
#include "grab_action.h"
#include "linkage.h"
#include "stealth.h"

// The Xbox track ends with the sound at 129. The next four bytes are
// zero padding before type 70. Keep the frame lookahead in bounds on host.
DATA_SECTION ActorFrameEvent em15DropEvents[] = {
    {13, FrameSound, 3882, 0}, {13, FrameSound, 33, 0}, {31, FrameSound, 48, 0},
    {37, FrameVoice, 8, 0}, {59, FrameSound, 48, 0}, {60, FrameVoice, 8, 0},
    {78, FrameSound, 48, 0}, {80, FrameVoice, 8, 0}, {100, FrameSound, 48, 0},
    {100, FrameVoice, 8, 0}, {124, FrameSound, 63, 0}, {129, FrameVoice, 9, 0},
    {129, FrameSound, 63, 0},
#ifndef _MSC_VER
    {}
#endif
};

void em15Grab(Actor *actor)
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 0x2020;
        endAttack(actor);
        releaseActorAnchors(actor);
        playActorAnimation(actor, 189, 8);
        ++actor->phase;
        break;
    case 1:
        ++actor->phase;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        unpairActors(actor);
        actor->phase = 100;
    case 100:
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~0x2020;
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x300;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
    }
}

void em15Held(Actor *actor)
{
    Actor *holder = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4800200;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 42;
        actor->lighting.motionFlags |= 0x101;
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 8);
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame >= 132) {
            damageHeldActor(actor, 20);
            ++actor->phase;
        }
    case 3:
        playFrameEvents(actor, em15DropEvents);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->cameraMode = 0;
        startActorDrop(actor);
        ++actor->phase;
    case 4:
        if (!stepActorDrop(actor, 10, 0.2f))
            break;
        finishActorDrop(actor);
        spawnMaterialEffect(actor, &actor->position);
        ++actor->phase;
    case 5:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags = 0x801000;
        actor->impact.downAnimation = 43;
        actor->impact.getUpAnimation = 44;
        actor->impact.knockedDown = 0;
        actor->impact.drift = 0;
        actor->impact.delay = 0;
        actor->enemyDelay = 0;
        releaseActorAnchors(actor);
        playActorAnimation(actor, actor->impact.downAnimation, 0);
        actor->phaseFrame = 0;
        ++actor->phase;
    case 6:
        switch (actor->type->character) {
        case 0: case 1: case 2:
            playerKnockdown(actor);
            break;
        default:
            enemyKnockdown(actor);
        }
    }
}
