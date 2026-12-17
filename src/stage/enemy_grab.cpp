#include "attack_selection.h"
#include "camera_control.h"
#include "controller.h"
#include "damage_contact.h"
#include "enemy.h"
#include "grab_action.h"
#include "stealth.h"

void standardEnemyGrab(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->flags |= 32;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 6);
        ++actor->phase;
        break;
    case 1:
        if (actor->flags & AnimationEnded) {
            actor->combatFlags &= ~0x30040;
            releaseActorAnchors(actor);
            finishActorAction(actor, 59);
        }
    }
}

void standardEnemyHeld(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    float damage;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->cameraMode = 0;
        actor->stateFlags = 0x4000200;
        actor->flags |= 0x21a0;
        actor->combatFlags |= 64;
        actor->lighting.motionFlags |= 1;
        startActorDrop(actor);
        ++actor->phase;
        break;
    case 1:
        pairActors(holder, actor);
        copyVector(&actor->lighting.position, &holder->lighting.position);
        actor->lighting.rotation.y = turnHeading(holder->rotation.y, 0);
        actor->viewHeading = turnHeading(holder->rotation.y, 3.1415927f);
        actor->lighting.motionFlags |= 0x100;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 190, 6);
        ++actor->phase;
        break;
    case 2:
        if (actor->lighting.frame >= 18) {
            playActorSound(67, actor);
            ++actor->phase;
        }
    case 3:
        if (actor->lighting.frame >= 38) {
            unpairActors(actor->grabPartner);
            playActorSound(32, actor);
            ++actor->phase;
        }
    case 4:
        if (actor->lighting.frame >= 42) {
            actor->grabPartner->damageFlags = 0;
            actor->grabPartner->damage = 15;
            damage = protectedDamage(actor, actor->grabPartner);
            shakeCamera(-1, 1, 0, &actor->lighting.position);
            if (isPlayerActor(actor))
                vibrate(actor->playerIndex, 1, 100, 30);
            if (damageActor(actor, damage, actor->grabPartner)) {
                actor->flags |= 0x400000;
                setActorAction(actor, 23);
                break;
            }
            if (!isPlayerActor(actor))
                displayActorHealth(actor, actor->grabPartner, 1, actorEffect(actor) ? 1 : 0);
            else if (onlineSessionActive() && actor->grabPartner && isPlayerActor(actor->grabPartner))
                displayActorHealth(actor, actor->grabPartner, 1, actorEffect(actor) ? 1 : 0);
            ++actor->phase;
        }
    case 5:
        if (stepActorDrop(actor, 0.77f, 0.2f)) {
            finishActorDrop(actor);
            actor->lighting.rotation.y = wrapAngle(actor->lighting.rotation.y + 3.1415927f);
            releaseHorizontalAnchors(actor);
            actor->flags &= ~0x100;
            actor->lighting.motionFlags &= ~1;
            actor->lighting.motionFlags |= 0x100;
            finishActorAction(actor, 59);
        }
    }
}
