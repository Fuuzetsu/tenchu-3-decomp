#include "actor_events.h"
#include "damage_contact.h"
#include "em22_actions.h"
#include "grab_action.h"
#include "hit_action.h"
#include "stealth.h"

void em22GrabHit(Actor *actor)
{
    float amount;
    int killed = 0;
    Actor *victim;
    Vec4 cut;
    actor->damage = 5;
    actor->damageFlags = 0;
    victim = actor->shotSubject;
    amount = protectedDamage(victim, actor);
    victim->impact.reaction = 0;
    killed = damageActor(victim, amount, actor);
    subtractVector(&cut, &actor->position, &actor->shotSubject->position);
    createCutEffect(victim, &victim->lighting, 10, &cut, 0);
}

void em22Grab(Actor *actor)
{
    Actor *target = actor->grabPartner;
    switch (actor->phase) {
    case 0:
        setActorBehavior(actor, 6);
        actor->stateFlags = 0x4000000;
        actor->combatFlags |= 0x30040;
        actor->flags |= 48;
        endAttack(actor);
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 8);
        pairActors(actor, target);
        copyVector(&target->lighting.position, &actor->lighting.position);
        target->lighting.rotation.y = turnHeading(actor->rotation.y, 0);
        target->viewHeading = turnHeading(actor->rotation.y, 3.1415927f);
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame == 13)
            playActorSound(0xd5a, actor);
        if (actor->lighting.frame == 70)
            playActorSound(8, actor);
        if (!(actor->flags & AnimationEnded))
            break;
        playActorSound(0x3ed, actor);
        playActorAnimation(actor, 190, 0);
        ++actor->phase;
    case 2:
        if (actor->lighting.frame == 40)
            playActorSound(0xd5a, actor);
        if (target->animation != 193) {
            playActorAnimation(actor, 191, 0);
            unpairActors(actor);
            ++actor->phase;
        }
        break;
    case 3:
        if (actor->lighting.frame == 68)
            playActorSound(0xd5a, actor);
        if (!(actor->flags & AnimationEnded))
            break;
        actor->phase = 100;
    case 100:
        actor->combatFlags &= ~0x30040;
        releaseActorAnchors(actor);
        finishActorAction(actor, 59);
    }
}

void em22Held(Actor *actor)
{
    Actor *holder = actor->shotTarget;
    if (actor->phase > 1 && actor->phase < 4 && grabHolderReleased(actor, holder)) {
        playSharedAnimation(actor, 194, 0);
        actor->phase = 50;
        return;
    }
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x1000;
        actor->flags |= 0x2020;
        actor->combatFlags |= 0x30040;
        actor->holdTicks = 120;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        actor->attack.escapePresses = 0;
        setActorAnchors(actor, 0);
        playSharedAnimation(actor, 192, 8);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playSharedAnimation(actor, 193, 8);
        ++actor->phase;
    case 2:
        if (!(actor->holdTicks % 32))
            em22GrabHit(actor);
        if (!(actor->holdTicks % 60))
            playActorSound(0x3eb, actor);
        if ((actor->pressedButtons & 0xf00) || stickPressed[actor->playerIndex])
            ++actor->attack.escapePresses;
        if (actor->attack.escapePresses >= 4) {
            actor->holdTicks -= 8;
            actor->attack.escapePresses = 0;
        }
        if (actor->holdTicks-- >= 0)
            break;
        actor->phase = 50;
    case 50:
        actor->lighting.motionFlags |= 1;
        releaseActorAnchors(actor);
        playSharedAnimation(actor, 194, 8);
        ++actor->phase;
        break;
    case 51:
        if (actor->lighting.frame == 65)
            spawnMaterialEffect(actor, &actor->position);
        if (!(actor->flags & AnimationEnded))
            break;
        ++actor->phase;
        break;
    case 52:
        actor->impact.launchAnimation = 27;
        actor->impact.fallAnimation = 28;
        actor->impact.downAnimation = 41;
        actor->impact.getUpAnimation = 42;
        actor->impact.knockedDown = 0;
        actor->impact.drift = 0;
        actor->impact.delay = 0;
        ++actor->phase;
        break;
    case 53:
        playActorSound(0x3ed, actor);
        actor->cameraMode = 0;
        actor->flags &= ~0x2000100;
        actor->stateFlags = 0x1200;
        actor->lighting.rotation.y = turnHeading(actor->lighting.rotation.y, -1.5707964f);
        playActorAnimation(actor, actor->impact.launchAnimation, 0);
        actor->lighting.motionFlags |= 1;
        actor->dropSpeed = 13.5f;
        actor->dropAcceleration = 1;
        actor->speedDecay = 20;
        actor->slideSpeed = 0.9f;
        actor->postAction = moveLaunchedActor;
        actor->launchHeading = -actor->lighting.rotation.y;
        actor->impact.landingPhase = 0;
        ++actor->phase;
    case 54:
        landFromHit(actor);
    }
}
