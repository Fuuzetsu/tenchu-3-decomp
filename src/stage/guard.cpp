#include "actor_contact.h"
#include "actor_events.h"
#include "character.h"
#include "guard.h"
#include "item_use.h"

int checkPlayerGuard(Actor *actor, CollisionBody *source)
{
    ActorImpact *impact = &actor->impact;
    float angle;
    if (!hasActorAction(actor, 29))
        return NoGuard;
    if (actor->stateFlags & 0x1000000)
        return AlreadyParrying;
    if (actor->stateFlags & 0x4000)
        return GuardHit;
    if (source->damageFlags & 0x80)
        return NoGuard;
    if ((unsigned)actor->action < 3 || grabCanBeReversed(actor)) {
        angle = relativeHitAngle(source->position.x - actor->position.x,
                                 source->position.z - actor->position.z, actor->lighting.rotation.y);
        if (angle >= -1.5707964f && 1.5707964f >= angle) {
            if (!isPlayerActor(actor) && !(inputCodes & BoostDamage))
                actor->type->behaviors[7](actor);
            if (actor->buttons & ButtonB) {
                actor->impactDuration -= source->impactTime;
                if ((source->damageFlags & 64) || actor->impactDuration <= 0) {
                    actor->impactDuration = actor->type->impactDuration * 8;
                    return GuardBroken;
                }
                return (activeSkills[actor->playerIndex] & Block) && actor->buttonBWindow > 0
                    ? AttackParried : GuardHit;
            }
            if (actor->statusFlags & 1)
                return randomBelow(100) < 20;
        }
    }
    return NoGuard;
}

int checkEnemyGuard(Actor *actor, CollisionBody *source)
{
    ActorImpact *impact = &actor->impact;
    float angle;
    if (actor->stateFlags & 0x1000000)
        return AlreadyParrying;
    if (actor->stateFlags & 0x4000)
        return GuardHit;
    if (source->damageFlags & 0x80)
        return NoGuard;
    if ((actor->action != 18 && (unsigned)actor->action < 23) || grabCanBeReversed(actor)) {
        if (actor->attachment) {
            switch (actor->attachment->id) {
            case 22: case 24:
                return NoGuard;
            }
        }
        angle = relativeHitAngle(source->position.x - actor->position.x,
                                 source->position.z - actor->position.z, actor->lighting.rotation.y);
        if (angle >= -1.5707964f && 1.5707964f >= angle) {
            if (!(inputCodes & BoostDamage))
                actor->type->behaviors[7](actor);
            if (actor->buttons & ButtonB) {
                actor->impactDuration -= source->impactTime;
                if ((source->damageFlags & 64) || actor->impactDuration <= 0) {
                    actor->impactDuration = actor->type->impactDuration * 8;
                    return GuardBroken;
                }
                return GuardHit;
            }
        }
    }
    return NoGuard;
}

void deflectAttack(Actor *attacker, Actor *defender)
{
    attacker->shotTarget = defender;
    attacker->shotSubject = attacker;
    attacker->impact.source = defender;
    attacker->lastAttacker = defender;
    switch (attacker->lighting.modelId) {
    case 47: case 48:
        defender->damage = 0;
        applyHitReaction(attacker, defender, 0x8f0002);
        playActorSound(27, attacker);
        break;
    case 41: case 55: case 56:
        defender->damage = 0;
        applyHitReaction(attacker, defender, 0x8f0001);
        playActorSound(27, attacker);
        break;
    default:
        if (attacker->stateFlags & 0x200) {
            applyHitReaction(attacker, defender, 0x8f0004);
            playActorSound(27, attacker);
        } else {
            setActorAction(attacker, 87);
        }
    }
    setActorBehavior(attacker, 6);
}
