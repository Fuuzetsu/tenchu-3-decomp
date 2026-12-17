#include "bs03_actions.h"
#include "camera_control.h"
#include "enemy.h"
#include "grab_action.h"
#include "ground_effects.h"
#include "stealth.h"

void bs03Grab(Actor *actor)
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        actor->cameraMode = 49;
        actor->shotId = 32;
        endAttack(actor);
        releaseActorAnchors(actor);
        playActorAnimation(actor, 189, 8);
        ++actor->phase;
        break;
    case 1:
        playActorSound(67, actor);
        ++actor->phase;
    case 2:
        target = actor->grabPartner;
        if (grabTargetReleased(actor, target))
            actor->phase = 100;
        if (!(actor->flags & AnimationEnded))
            break;
        unpairActors(actor);
        actor->phase = 100;
    case 100:
        releaseActorAnchors(actor);
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, 0.7853982f);
        actor->combatFlags &= ~0x30040;
        finishActorAction(actor, 59);
    }
}

#define LAND_ON_SIDE(down, up, turn)                                       \
    actor->stateFlags = 0x801000;                                          \
    actor->impact.downAnimation = down;                                    \
    actor->impact.getUpAnimation = up;                                     \
    actor->impact.knockedDown = 1;                                         \
    actor->impact.drift = 0;                                               \
    actor->impact.delay = 0;                                               \
    actor->enemyDelay = 60;                                                \
    releaseActorAnchors(actor);                                            \
    actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, turn); \
    playActorAnimation(actor, actor->impact.downAnimation, 0);              \
    actor->phaseFrame = 0;                                                 \
    ++actor->phase

#define RECOVER()                                 \
    switch (actor->type->character) {             \
    case 0: case 1: case 2:                      \
        playerKnockdown(actor);                  \
        break;                                   \
    default:                                     \
        enemyKnockdown(actor);                   \
    }

#define BREAK_FREE(camera)                                                \
    actor->cameraMode = camera;                                           \
    actor->flags &= ~0x2000100;                                           \
    actor->stateFlags = 0x1200;                                           \
    actor->combatFlags &= ~64;                                            \
    actor->lighting.rotation.y = turnHeading(actor->grabPartner->rotation.y, 3.1415927f); \
    applyHitReaction(actor, actor->grabPartner, 0x8f0002);                 \
    actor->updateAction(actor)

void bs03Held(Actor *actor)
{
    Vec4 landingJoint;
    Actor *attacker = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->stateFlags = 0x4800200;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        pairActors(attacker, actor);
        copyVector(&actor->lighting.position, &attacker->lighting.position);
        actor->lighting.rotation.y = turnHeading(attacker->rotation.y, 0);
        actor->viewHeading = turnHeading(attacker->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 8);
        ++actor->phase;
        break;
    case 2:
        if (actor->flags & AnimationEnded) {
            startActorDrop(actor);
            actor->flags &= ~0x2000;
            ++actor->phase;
            break;
        }
        if (grabHolderReleased(actor, attacker))
            actor->phase = 13;
        break;
    case 3:
        if (stepActorDrop(actor, 10, 0.2f)) {
            actor->cameraMode = 0;
            finishActorDrop(actor);
            spawnMaterialEffect(actor, &actor->position);
            shakeCamera(-1, 2, 0, &actor->stagePosition);
            damageActor(actor, 20, attacker);
            playActorSound(8, actor);
            playActorVoice(actor, 9);
            if (isPlayerActor(actor))
                vibrate(actor->playerIndex, 1, 100, 3);
            actor->lighting.motionFlags |= 1;
            releaseActorAnchors(actor);
            jointPosition(&landingJoint, &actor->lighting, 1);
            actor->lighting.position.x = landingJoint.x;
            actor->lighting.position.z = landingJoint.z;
            playSharedAnimation(actor, 191, 0);
            actor->lighting.position.y = actor->landingPosition.y;
            actor->stateFlags = 0x801200;
            ++actor->phase;
        }
        break;
    case 4:
        if (!(actor->flags & AnimationEnded))
            break;
        LAND_ON_SIDE(41, 42, -0.43633232f);
    case 5:
        RECOVER();
        break;
    case 13:
        reattachActor(actor);
        BREAK_FREE(10);
    }
}

void bs03Capture(Actor *actor)
{
    Actor *other = actor->shotSubject;
    Vec4 dust;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 32;
        actor->cameraMode = 49;
        actor->shotId = 32;
        endAttack(actor);
        releaseActorAnchors(actor);
        playActorAnimation(actor, 86, 8);
        ++actor->phase;
        break;
    case 1:
        playFrameEvents(actor, bs03CaptureEvents);
        if (actor->lighting.frame == 398) {
            jointPosition(&dust, &actor->lighting, 29);
            createColoredDust(&dust, 0x303030);
            jointPosition(&dust, &actor->lighting, 24);
            createColoredDust(&dust, 0x303030);
        }
        if (other->action != 39)
            actor->phase = 100;
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        unpairActors(actor);
        actor->combatFlags &= ~0x30040;
        actor->flags &= ~32;
        finishActorAction(actor, 59);
    }
}

void bs03CaptureVictim(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    actor->lighting.viewDetail[1] = 0;
    actor->lighting.viewDetail[0] = 0;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 64;
        actor->flags |= 0x25a0;
        actor->combatFlags |= 64;
        actor->preAction = actor->postAction = idleActor;
        endAttack(actor);
        ++actor->phase;
        break;
    case 1:
        actor->cameraMode = 49;
        actor->shotId = 34;
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x101;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 87, 8);
        ++actor->phase;
        break;
    case 2:
        if (holder->phase == 1 && holder->action != 38) {
            actor->phase = 100;
            break;
        }
        if (actor->lighting.frame == 480)
            spawnMaterialEffect(actor, &actor->position);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->cameraMode = 0;
        LAND_ON_SIDE(43, 44, 1.5707964f);
    case 3:
        RECOVER();
        break;
    case 100:
        BREAK_FREE(0);
    }
}
