#include "bs02_actions.h"
#include "camera_control.h"
#include "enemy.h"
#include "grab_action.h"
#include "knockback.h"
#include "stealth.h"
#include "terrain.h"

void bs02Capture(Actor *actor)
{
    Actor *target;
    float distance;
    CollisionResult hit;
    Vec4 down = {0, 15, 0, 1};
    unsigned mode;
    int contact;
    CollisionBody collisionBody;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->lighting.viewDetail[1] = 0;
        actor->lighting.viewDetail[0] = 0;
        actor->stateFlags = 0x240;
        actor->combatFlags |= 64;
        actor->flags |= 0xa0;
        actor->lighting.motionFlags |= 1;
        target = actor->shotSubject;
        actor->cameraMode = 49;
        actor->shotId = 30;
        mode = actorState(actor->shotSubject);
        if (mode == 0x200) {
            actor->phase = 6;
            break;
        }
        distance = actor->stagePosition.y - target->stagePosition.y;
        if (!(distance < -30 && distance >= -250)) {
            actor->phase = 6;
            break;
        }
        // Check the floor just beyond the two actors' combined radii.
        distance = actor->radius + target->radius + 5;
        collisionBody.position.x = sine(target->lighting.rotation.y) * distance + target->stagePosition.x;
        collisionBody.position.z = cosine(target->lighting.rotation.y) * distance + target->stagePosition.z;
        collisionBody.position.y = target->stagePosition.y - 10;
        collisionBody.position.w = 1;
        contact = testBodyContacts(&collisionBody, &down, &hit, 0x20000, 0);
        if (contact & 1) {
            actor->position.y = hit.point.y;
        } else {
            addPosition(&collisionBody.position, &down);
            distance = terrainHeight(&collisionBody.position);
            if (10 > absoluteValue(distance - target->stagePosition.y))
                actor->position.y = distance;
            else {
                actor->phase = 6;
                break;
            }
        }
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 87, 0);
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= 14) {
            target = actor->shotSubject;
            shakeCamera(-1, 0, 0, &actor->stagePosition);
            if (isPlayerActor(target))
                vibrate(target->playerIndex, 1, 100, 5);
            playActorSound(3, actor);
            ++actor->phase;
        }
    case 2:
        if (actor->lighting.frame >= 95) {
            Vec4 direction = {0, 0, 0, 1};
            Actor *victim = actor->shotSubject;
            direction.z = 1;
            createCutEffect(victim, &victim->lighting, 16, &direction, 2);
            subtractVector(&direction, &actor->shotSubject->position, &actor->position);
            createCutEffect(victim, &victim->lighting, 16, &direction, 2);
            playActorSound(1, actor);
            ++actor->phase;
        }
    case 3:
        if (actor->lighting.frame >= 105) {
            playActorVoice(actor, 21);
            ++actor->phase;
        }
    case 4:
        if (actor->lighting.frame >= 250) {
            playActorVoice(actor, 24);
            ++actor->phase;
        }
    case 5:
        if (actor->lighting.frame == 261)
            setModelEffect(&actor->lighting, 1, 0);
        if (actor->lighting.frame >= 264) {
            unpairActors(actor);
            bs02DrainHit(actor, 50, 0);
            playActorSound(5, actor);
            shakeCamera(-1, 0, 0, &actor->stagePosition);
            ++actor->phase;
        }
    case 6:
        if (actor->lighting.frame == 267)
            setModelEffect(&actor->lighting, 0, 0);
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~64;
            releaseActorAnchors(actor);
            actor->lighting.position.x = actor->lighting.origin.x;
            actor->lighting.position.z = actor->lighting.origin.z;
            actor->lighting.motionFlags &= ~1;
            finishActorAction(actor, 12);
        }
    }
}

void bs02CaptureVictim(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        ++actor->phase;
        break;
    case 1:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x80200;
        actor->preAction = actor->postAction = idleActor;
        actor->combatFlags |= 64;
        actor->flags |= 32;
        actor->lighting.motionFlags |= 1;
        // When the floor check skipped the paired clips the victim
        // still takes the shorter hit before entering knockback.
        if (holder->phase > 2) {
            if (wrapAngle(absoluteValue(actor->lighting.rotation.y - holder->lighting.rotation.y)) > 1.5707964f)
                actor->lighting.rotation.y = holder->lighting.rotation.y;
            setActorAnchors(actor, 0);
            bs02DrainHit(actor, 40, 0);
            actor->phase = 3;
            break;
        }
        actor->cameraMode = 49;
        actor->shotId = 30;
        setAttachmentVisibility(&actor->lighting, 1, 0);
        endAttack(actor);
        pairActors(holder, actor);
        actor->lighting.rotation.y = holder->lighting.rotation.y;
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->flags |= 0x100;
        actor->flags &= ~ActorLanded;
        actor->viewHeading = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 88, 0);
        ++actor->phase;
        break;
    case 2:
        if (!(actor->flags & AnimationEnded))
            break;
        ++actor->phase;
    case 3:
        actor->combatFlags &= ~64;
        releaseActorAnchors(actor);
        actor->movement.y -= 10;
        beginKnockback(actor, &actor->impact);
        actor->speedDecay = -2.8f;
        actor->dropSpeed = 6;
        actor->dropAcceleration = 0.012f;
        actor->enemyDelay = 0;
        actor->knockdownTime = 120;
        if (actor->lighting.rotation.y != holder->lighting.rotation.y) {
            actor->lighting.motionFlags |= 0x100;
            playActorAnimation(actor, 184, 0);
        } else {
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            actor->lighting.motionFlags |= 0x100;
            playActorAnimation(actor, 184, 0);
        }
        actor->impact.landing = landFrontHit;
        actor->impact.landingPhase = 0;
        ++actor->phase;
        break;
    case 4:
        actor->impact.landing(actor);
    }
}
