#include "actor_events.h"
#include "enemy.h"
#include "knockdown.h"
#include "screen.h"

void enemyKnockdown(Actor *actor)
{
    ActorImpact *hit = &actor->impact;
    switch (actor->phaseFrame) {
    case 0:
        if (actor->combatFlags & Hovering)
            actor->hoverOffset = 0;
        if (actor->health < 1) {
            setActorBehavior(actor, 6);
            actor->bodyType = 0;
            if (actor->flags & AnchorsSet)
                releaseHorizontalAnchors(actor);
            if (actor->flags & 0x400000) {
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
                actor->flags &= ~0x400000;
            }
            actor->flags |= ActorInEvent;
            actor->stateFlags = 0x80;
            actor->lighting.motionFlags |= 1;
            actor->combatFlags |= 8;
            actor->lighting.motionFlags |= 0x300;
            setActorAnchors(actor, 0);
            if (actor->impact.getUpAnimation == 44) {
                playActorAnimation(actor, 216, 0);
                actor->shotId = 50;
            } else {
                playActorAnimation(actor, 217, 0);
                actor->shotId = 51;
            }
            actor->flags |= 0x400;
            setActorAction(actor, 24);
            actor->cameraMode = 49;
            actor->shotTarget = actor;
            actor->shotSubject = actor;
            if (!(actor->changeFlags & 64)) {
                if (actor->category >= 9000 && actor->category <= 9200) {
                    if (actor->enemyTarget && actor->enemyTarget->health >= 1)
                        playActorVoice(actor, 12);
                } else {
                    playActorVoice(actor, 12);
                }
                actor->changeFlags |= 64;
            }
            break;
        }
        if (actor->knockdownTime >= 0) {
            actor->enemyDelay = actor->knockdownTime;
            actor->knockdownTime = -1;
        }
        actor->stateFlags = 0x801400;
        ++actor->phaseFrame;
    case 1:
        if (--actor->enemyDelay > 0)
            break;
        ++actor->phaseFrame;
    case 2:
        if (actor->flags & AnimationEnded) {
            if (actor->flags & AnchorsSet)
                releaseHorizontalAnchors(actor);
            actor->stateFlags &= ~0x400;
            actor->flags |= ActorInEvent;
            if (actor->flags & 0x400000) {
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
                actor->flags &= ~0x400000;
            }
            setActorAnchors(actor, 0);
            playActorAnimation(actor, hit->getUpAnimation, 0);
            actor->lighting.motionFlags &= ~1;
            actor->lighting.renderFlags &= ~0x60000;
            ++actor->phaseFrame;
            if (actor->combatFlags & 0x8000)
                actor->combatFlags |= TargetVisible;
            selectGetUpEvents(actor);
        }
        break;
    case 3:
        if (actor->combatFlags & TargetVisible) {
            if (missionFlags & 2)
                turnTowardTarget(actor);
            else
                approachEnemyHeading(actor, 3.0543263f);
        }
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~0x1000;
            actor->flags &= ~ActorInEvent;
            releaseHorizontalAnchors(actor);
            playModelChannel(&actor->lighting, 0, 1, 1);
            playModelChannel(&actor->lighting, 1, 2, 1);
            recoverEnemyAlert(actor);
            actor->flameHits = 0;
            finishActorAction(actor, 58);
            if (actor->combatFlags & Hovering)
                actor->hoverOffset = 100;
            // This test follows an unconditional clear in the Xbox executable.
            if (actor->flameHits >= 3)
                setDamageGrace(actor, gameFlags & Timing50Hz ? 10 : 12);
            actor->flameHits = 0;
            resetGrabGrace(actor, gameFlags & Timing50Hz ? 50 : 60);
        }
        break;
    }
}
