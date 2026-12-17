#include "actor_events.h"
#include "damage_contact.h"
#include "em09_actions.h"
#include "enemy_behavior.h"
#include "grab_action.h"
#include "stealth.h"

void em09CaptureHit(Actor *actor)
{
    float amount;
    int killed = 0;
    Actor *victim;
    Vec4 cut;
    actor->damage = 3;
    actor->damageFlags = 0;
    victim = actor->enemyTarget;
    amount = protectedDamage(victim, actor);
    victim->impact.reaction = 0;
    killed = damageActor(victim, amount, actor);
    if (killed)
        setActorAction(victim, 23);
    subtractVector(&cut, &actor->position, &victim->position);
    createCutEffect(victim, &victim->lighting, 10, &cut, 0);
}

void em09Capture(Actor *actor)
{
    if (actor->phase > 1 && actor->enemyTarget->action != 39)
        stageActors.pairedAttackDelay = 0;
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x4000100;
        actor->flags |= 32;
        actor->combatFlags |= 0x10040;
        actor->blockedFrames = 0;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        actor->slideSpeed = 7;
        setActorAnchors(actor, 0);
        playActorAnimation(actor, 189, 8);
        ++actor->phase;
        break;
    case 1:
        if (!(actor->flags & AnimationEnded))
            break;
        playActorAnimation(actor, 190, 4);
        ++actor->phase;
    case 2:
        turnTowardTarget(actor);
        if (!(actorState(actor->enemyTarget) & 0x200))
            beginAttack(actor, 1, 0x2080, 0x70000, 100);
        addActorMovement(actor, actor->lighting.rotation.y, actor->slideSpeed);
        if (hitPlayerBody(actor) && 20 > absoluteValue(actor->position.y - actor->enemyTarget->position.y)) {
            actor->flags |= ActorInEvent;
            copyVector(&actor->lighting.position, &actor->enemyTarget->lighting.position);
            playActorAnimation(actor, 191, 4);
            endAttack(actor);
            stageActors.pairedAttackDelay = 180;
            ++actor->phase;
            break;
        }
        if (actor->flags & MovementBlocked) {
            ++actor->blockedFrames;
            if (actor->blockedFrames > 10) {
                playActorAnimation(actor, 192, 0);
                endAttack(actor);
                actor->phase = 50;
                break;
            }
        } else {
            actor->blockedFrames = 0;
        }
        if (actor->attack.timer++ < 90)
            break;
        actor->phase = 50;
        break;
    case 3:
        if (!(stageActors.pairedAttackDelay % 32))
            em09CaptureHit(actor);
        if (stageActors.pairedAttackDelay > 0)
            break;
        playActorAnimation(actor, 192, 4);
        actor->phase = 50;
    case 50:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= ~0x4000100;
        actor->flags &= ~0x2020;
        actor->combatFlags &= ~0x10040;
        releaseActorAnchors(actor);
        finishActorAction(actor, 52);
    }
}

void em09Captured(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->stateFlags |= 0x1000;
        actor->flags |= 0x2020;
        actor->combatFlags |= 0x30040;
        actor->blockedFrames = 0;
        actor->attack.timer = 0;
        actor->attack.step = 0;
        actor->phaseFrame = 0;
        actor->attack.escapePresses = 0;
        actor->slideSpeed = 7;
        actor->lighting.motionFlags &= ~1;
        playSharedAnimation(actor, 193, 8);
        ++actor->phase;
        break;
    case 1:
        if ((actor->pressedButtons & 0xf00) || stickPressed[actor->playerIndex])
            ++actor->attack.escapePresses;
        if (actor->attack.escapePresses >= 4) {
            stageActors.pairedAttackDelay -= 8;
            actor->attack.escapePresses = 0;
        }
        if (stageActors.pairedAttackDelay-- >= 0)
            break;
        actor->phase = 50;
    case 50:
        releaseActorAnchors(actor);
        playSharedAnimation(actor, 194, 8);
        ++actor->phase;
        break;
    case 51:
        if (!(actor->flags & AnimationEnded))
            break;
        actor->stateFlags &= 0x4000000;
        actor->flags &= ~0x2020;
        actor->combatFlags &= ~0x30040;
        finishActorAction(actor, 59);
    }
}
