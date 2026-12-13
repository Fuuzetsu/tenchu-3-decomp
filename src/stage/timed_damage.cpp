#include "actor_events.h"
#include "enemy.h"
#include "game_state.h"
#include "hit_action.h"
#include "screen.h"

int checkActorEffect(Actor *actor)
{
    unsigned blocked;
    if (actorEffect(actor)) {
        if (missionFlags & 0x8000)
            return 0;
        if (gameFlags & 0x2000000)
            return 0;
        if (actor->effectDelay <= 0) {
            blocked = 0x41cd0c0;
            if (actor->action == 100)
                blocked &= ~0x4000000;
            if (!(actor->stateFlags & blocked) && !(actor->flags & GuardActive)) {
                if (actor->effectFlags & 2) {
                    setActorAction(actor, 91);
                    actor->effectDelay = gameFlags & Timing50Hz ? 150 : 180;
                } else {
                    setActorAction(actor, 69);
                    actor->effectDelay = gameFlags & Timing50Hz ? 75 : 90;
                }
                return 4;
            }
        }
    }
    return 0;
}

#define LAUNCH_FROM_EFFECT() \
    actor->stateFlags = 0x3200; \
    beginFallingHit(actor); \
    cry = 10; \
    damage->source = actor; \
    anim = 29; \
    damage->launchAnimation = 30; \
    damage->fallAnimation = 31; \
    damage->downAnimation = 43; \
    damage->getUpAnimation = 44; \
    damage->knockedDown = 1; \
    actor->dropSpeed = 13; \
    actor->dropAcceleration = 1; \
    actor->speedDecay = 15; \
    actor->slideSpeed = 0.92f; \
    damage->drift = 0; \
    damage->landing = landFromHit; \
    actor->postAction = moveLaunchedActor; \
    actor->launchHeading = actor->lighting.rotation.y; \
    damage->landingPhase = 0; \
    actor->combatFlags |= 8

void timedDamageAction(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    int anim, transition, cry, dead;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->lighting.renderFlags |= 0x40000000;
        endAttack(actor);
        if ((actor->combatFlags & 0x8000) && actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        endGuard(actor);
        actor->flags |= 0xa0;
        actor->lighting.motionFlags |= 1;
        actor->flags &= ~ActorInEvent;
        actor->lighting.rotation.x = 0;
        actor->impact.reactionDelay = 0;
        dead = damageActor(actor, 5, 0, 48);
        if (isPlayerActor(actor)) {
            playerStatus[actor->playerIndex] &= ~16;
            playerStatus[actor->playerIndex] |= 32;
        } else {
            displayActorHealth(actor, 0, 1, 33);
        }
        if (actor->stateFlags & 0x200) {
            // The Xbox code only assigns transition on the grounded path.
            LAUNCH_FROM_EFFECT();
            actor->phase = 4;
        } else {
            if (actor->flags & AnchorsSet)
                releaseHorizontalAnchors(actor);
            actor->stateFlags = 0x3000;
            if (dead) {
                actor->flags |= ActorInEvent;
                cry = 12;
            } else {
                cry = 8;
            }
            anim = 177;
            transition = 10;
            startActorDrop(actor);
            actor->phase = 1;
        }
        playActorVoice(actor, cry);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, anim, transition);
        playModelChannel(&actor->lighting, 0, 3, 1);
        playModelChannel(&actor->lighting, 1, 5, 1);
        actor->flags &= ~0x2000000;
        break;
    case 1:
        if (stepActorDrop(actor, 5, 0.2f)) {
            playActorAnimation(actor, 178, 0);
            ++actor->phase;
        }
        break;
    case 2:
        if (stepActorDrop(actor, 5, 0.2f)) {
            if ((actor->flags & ActorInEvent) && 1.0f > actor->health) {
                actor->cameraMode = 52;
                playActorAnimation(actor, 180, 0);
                actor->stateFlags = 0x80;
                setActorAction(actor, 24);
                break;
            }
            playActorAnimation(actor, 179, 0);
            ++actor->phase;
        }
        break;
    case 3:
        if (stepActorDrop(actor, 5, 0.2f)) {
            finishActorDrop(actor);
            actor->flags &= ~32;
            actor->lighting.motionFlags &= ~1;
            actor->stateFlags &= ~0x1000;
            releaseActorAnchors(actor);
            finishActorAction(actor, 11);
        }
        break;
    case 4:
        damage->landing(actor);
    }
}

void sourcedDamageAction(Actor *actor)
{
    ActorImpact *damage = &actor->impact;
    int anim, cry, dead;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        endAttack(actor);
        if ((actor->combatFlags & 0x8000) && actor->lighting.modelId != 15)
            setAttachmentVisibility(&actor->lighting, 1, 0);
        actor->lighting.renderFlags |= 0x40000000;
        endGuard(actor);
        actor->flags |= 0xa0;
        actor->lighting.motionFlags |= 1;
        actor->flags &= ~ActorInEvent;
        actor->lighting.rotation.x = 0;
        actor->impact.reactionDelay = 0;
        dead = damageActor(actor, 5, actor->effectSource, 48);
        if (isPlayerActor(actor)) {
            playerStatus[actor->playerIndex] &= ~16;
            playerStatus[actor->playerIndex] |= 32;
        } else {
            displayActorHealth(actor, actor->effectSource, 1, 33);
        }
        if (actor->stateFlags & 0x200) {
            LAUNCH_FROM_EFFECT();
            actor->phase = 2;
        } else {
            if (actor->flags & AnchorsSet)
                releaseHorizontalAnchors(actor);
            actor->stateFlags = 0x3000;
            if (dead) {
                actor->flags |= ActorInEvent;
                cry = 12;
                anim = 178;
            } else {
                cry = 8;
                anim = 5;
            }
            startActorDrop(actor);
            actor->phase = 1;
        }
        playActorVoice(actor, cry);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, anim, 0);
        playModelChannel(&actor->lighting, 0, 3, 1);
        playModelChannel(&actor->lighting, 1, 5, 1);
        break;
    case 1:
        if (stepActorDrop(actor, 5, 0.2f)) {
            if ((actor->flags & ActorInEvent) && 1.0f > actor->health) {
                actor->cameraMode = 52;
                playActorAnimation(actor, 180, 0);
                actor->stateFlags = 0x80;
                setActorAction(actor, 24);
            } else {
                finishActorDrop(actor);
                actor->flags &= ~32;
                actor->lighting.motionFlags &= ~1;
                actor->stateFlags &= ~0x1000;
                releaseHorizontalAnchors(actor);
                finishActorAction(actor, 11);
            }
        }
        break;
    case 2:
        damage->landing(actor);
    }
}
