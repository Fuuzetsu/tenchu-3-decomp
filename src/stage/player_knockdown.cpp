#include "actor_events.h"
#include "knockdown.h"
#include "screen.h"

void playerKnockdown(Actor *actor)
{
    ActorImpact *hit = &actor->impact;
    Actor *target;
    switch (actor->phaseFrame) {
    case 0:
        actor->lighting.motionFlags |= 1;
        if (actor->health < 1) {
            setActorBehavior(actor, 6);
            if (actor->flags & AnchorsSet)
                releaseActorAnchors(actor);
            if (actor->flags & 0x400000) {
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
                actor->flags &= ~0x400000;
            }
            actor->flags |= ActorInEvent;
            actor->stateFlags = 0x80;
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
            switch (actor->type->character) {
            case 95: case 100: case 103:
                actor->cameraMode = 0;
                break;
            default:
                actor->cameraMode = 49;
            }
            actor->shotTarget = actor;
            actor->shotSubject = actor;
            actor->flags |= 0x400;
            setActorAction(actor, 24);
            playActorVoice(actor, 12);
            break;
        }
        actor->stateFlags = 0x801400;
        if (actor->knockdownTime >= 0) {
            actor->enemyDelay = actor->knockdownTime;
            actor->knockdownTime = -1;
        }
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
            actor->lighting.motionFlags &= ~1;
            actor->flags |= ActorInEvent;
            if (actor->flags & 0x400000) {
                actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
                actor->flags &= ~0x400000;
            }
            setActorAnchors(actor, 0);
            playActorAnimation(actor, hit->getUpAnimation, 0);
            actor->enemyDelay = hit->getUpAnimation == 42 ? 80 : 116;
            setJointAnchors(actor);
            ++actor->phaseFrame;
            selectGetUpEvents(actor);
        }
        break;
    case 3:
        if (actor->lighting.motionFrame > actor->lighting.lastFrame * 0.7f) {
            if (actor->buttons & RightTrigger) {
                target = findGetUpTarget(actor);
                if (target)
                    faceGetUpTarget(actor, target, 0.10471976f);
            }
        }
        if (actor->lighting.frame > actor->enemyDelay && (actor->recentButtons & ButtonX)) {
            actor->stateFlags |= 2;
            actor->stateFlags &= ~0x1000;
            if (actor->stickSpeed > 0)
                actor->lighting.rotation.y = actor->stickHeading;
            setActorAction(actor, 60);
            break;
        }
        playFrameEvents(actor, actor->events);
        if (actor->flags & AnimationEnded) {
            actor->stateFlags &= ~0x801000;
            actor->flags &= ~ActorInEvent;
            actor->combatFlags |= 8;
            releaseHorizontalAnchors(actor);
            finishActorAction(actor, 58);
            playModelChannel(&actor->lighting, 0, 1, 1);
            playModelChannel(&actor->lighting, 1, 2, 1);
            setDamageGrace(actor, gameFlags & Timing50Hz ? 10 : 12);
            actor->flameHits = 0;
            resetGrabGrace(actor, gameFlags & Timing50Hz ? 50 : 60);
        }
        break;
    }
}
