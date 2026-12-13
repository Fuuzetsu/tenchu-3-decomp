#include "actor_events.h"
#include "enemy.h"
#include "kumihimo.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION ActorFrameEvent cordSounds[] = {
    {1, FrameSound, 0xdec}, {43, FrameSound, 0x43}, {45, FrameSound, 0xde9},
    {100, FrameSound, 0xdea}, {100, FrameSound, 0xdeb}, {253, FrameSound, 0xdec},
    {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent cordVictimEvents[] = {
    {1, FrameVoice, 8}, {1, FrameBlendEyes, 7, 10}, {1, FrameBlendMouth, 1, 10},
    {45, FrameVoice, 8}, {100, FrameVoice, 9}, {120, FrameVoice, 8},
    {180, FrameVoice, 9}, {274, FrameVoice, 8},
    {380, FrameFootstep, 8}, {380, FrameEffect, 4}, {-1, FrameEnd, ~0u, ~0u}
};

DATA_SECTION ActorFrameEvent cordReleaseEvents[] = {
    {-1, FrameEnd, ~0u, ~0u}
};

void cordAttack(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->combatFlags |= 0x30000;
        actor->stateFlags = 0x4000000;
        actor->cameraMode = 49;
        actor->shotId = 13;
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        endAttack(actor);
        actor->combatFlags |= 0x40;
        actor->flags |= 0x20;
        actor->flags &= ~0x100;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 197, 0);
        actor->cord = createKumihimo(actor, 0);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= 278) {
            actor->cord->release = 1;
            ++actor->phase;
        }
    case 2:
        playFrameEvents(actor, cordSounds);
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~0x30040;
            releaseActorAnchors(actor);
            resetActorAction(actor, 4, 4);
        }
    }
}

void caughtByCord(Actor *actor)
{
    ActorImpact *fall = &actor->impact;
    Actor *attacker;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->combatFlags |= 0x30000;
        actor->stateFlags = 0x4000200;
        actor->cameraMode = 0;
        if (actor->combatFlags & 0x8000)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        endAttack(actor);
        if (actor->flags & AnchorsSet)
            releaseActorAnchors(actor);
        actor->flags |= 0x20020a0;
        playSharedAnimation(actor, 198, 0);
        actor->combatFlags |= 0x40;
        actor->lighting.motionFlags |= 1;
        actor->viewHeight = actor->lighting.position.y;
        actor->cord = createKumihimo(actor, 1);
        ++actor->phase;
        break;
    case 1:
        attacker = actor->lastAttacker;
        if (actor->lighting.frame >= 280) {
            damageActor(actor, 20.0f, fall->source);
            displayActorHealth(actor, attacker, 1, actorEffect(actor) ? 1 : 0);
            actor->flags |= 0x40000;
            ++actor->phase;
        } else if (attacker->action != 33) {
            actor->cord->release = 1;
            releaseActorAnchors(actor);
            setActorAnchors(actor, 0);
            playSharedAnimation(actor, 199, 0);
            startActorDrop(actor);
            actor->phase = 10;
            // The current update still runs the victim events below.
        }
    case 2:
        if (actor->lighting.frame >= 380) {
            actor->cord->release = 1;
            ++actor->phase;
        }
    case 3:
        playFrameEvents(actor, cordVictimEvents);
        if (actor->flags & AnimationEnded) {
            startActorDrop(actor);
            actor->phase = 4;
        }
        break;
    case 4:
        if (stepActorDrop(actor, 2.0f, 0.2f)) {
            finishActorDrop(actor);
            actor->flags &= ~ActorInEvent;
            actor->stateFlags = 0x801400;
            actor->lighting.motionFlags &= ~1;
            actor->flags &= ~0x90;
            fall->fallAnimation = 31;
            fall->downAnimation = 43;
            fall->getUpAnimation = 44;
            fall->knockedDown = 1;
            fall->drift = 0.0f;
            fall->delay = 0;
            releaseHorizontalAnchors(actor);
            playActorAnimation(actor, actor->impact.downAnimation, 0);
            actor->enemyDelay = isPlayerActor(actor) ? 0 : (gameFlags & Timing50Hz ? 16 : 20);
            ++actor->phase;
        }
        break;
    case 5:
        if (1.0f > actor->health) {
            actor->flags |= 0x2400;
            actor->stateFlags = 0x80;
            actor->lighting.motionFlags |= 1;
            actor->combatFlags |= 8;
            actor->alertState = 16;
            setActorAction(actor, 24);
            actor->shotTarget = actor;
            actor->shotSubject = actor;
            break;
        }
        ++actor->phase;
        actor->phaseFrame = 0;
    case 6:
        if (isPlayerActor(actor))
            playerKnockdown(actor);
        else
            enemyKnockdown(actor);
        break;
    case 10:
        playFrameEvents(actor, cordReleaseEvents);
        if (stepActorDrop(actor, 2.0f, 0.2f)) {
            finishActorDrop(actor);
            actor->combatFlags &= ~0x30040;
            releaseHorizontalAnchors(actor);
            resetActorAction(actor, 8, 8);
        }
    }
}
