#include "damage_contact.h"
#include "enemy.h"
#include "hit_action.h"
#include "revival.h"

int playerDamage(Actor *actor, CollisionBody *source)
{
    float amount;
    int hit;
    if ((source->damageFlags & 0xf0000) == 0x60000 && ((Actor *)source)->shotTarget == actor)
        return NoReaction;
    amount = protectedDamage(actor, source);
    if (actor->flags & GuardActive) {
        actor->guardTime -= source->impactTime;
        if (40.0f > source->damage && actor->guardTime > 0) {
            hit = applyActorDamage(actor, source->damage, source, 0);
            if (hit)
                goto resolve;
            playHitEffects(actor, source, 1);
            updateAttackerEffect(actor, source);
            actor->actorSerial = source->serial;
            if (actor->preAction == idleActor) {
                actor->recoilPhase = 0;
                actor->preAction = stepHitRecoil;
            }
            return EffectsOnly;
        }
    }
    if (actor->stateFlags & StateOnCeiling) {
        applyActorDamage(actor, amount, source, 0);
        return DropHit;
    }
    if (actor->stateFlags & 0x400) {
        if (source->damageFlags & 8) {
            applyActorDamage(actor, amount, source, 0);
            return ProneHit;
        }
        return NoReaction;
    }
    if (source->damageFlags & 0x200) {
        if (actor->lighting.modelId == 43) {
            applyActorDamage(actor, 50, source, 0);
            return Launch;
        }
        if (source->damageFlags & 2) {
            if (actorDamageCategory(source->category)) {
                if (1.0f > source->health)
                    return NoReaction;
                if (actorSightBlocked((Actor *)source, actor, 1))
                    return NoReaction;
            }
            switch (source->category) {
            case 3:
                if (!(actor->stateFlags & 0x88480)) {
                    if (actor->health > amount || (actor->stateFlags & 0x200)) {
                        applyActorDamage(actor, amount, source, 0);
                        return SpinHit;
                    }
                    return PairedFinish;
                }
                return NoReaction;
            default:
                if (!(actor->stateFlags & 0x88284))
                    return PairedFinish;
            }
        } else {
            if (actorDamageCategory(source->category)) {
                if (1.0f > source->health)
                    return NoReaction;
                if (((Actor *)source)->type->appearance == 27) {
                    if (currentStage == 5 &&
                        !(actor->stagePosition.x > 4930 && 6350.0f > actor->stagePosition.x &&
                          actor->stagePosition.z > -4850 && -3650.0f > actor->stagePosition.z)) {
                        applyActorDamage(actor, amount, source, 0);
                        return WallImpact;
                    }
                    return PairedAttack;
                }
                if (actorSightBlocked((Actor *)source, actor, 1))
                    return NoReaction;
            }
            return PairedAttack;
        }
    }
    if (actor->stateFlags & 0x10000000) {
        if (source->damageFlags & 4) {
            applyActorDamage(actor, amount, source, 0);
            return KnockBack;
        }
        if (actor->stagePosition.y > source->position.y - 20)
            return NoReaction;
        if (!(source->damageFlags & 0x1012)) {
            applyActorDamage(actor, amount, source, 0);
            return ResumeKnockBack;
        }
    } else if (actor->stateFlags & 0x2000000) {
        if (actor->stagePosition.y > source->position.y - 20)
            return NoReaction;
        if (!(source->damageFlags & 0x1012)) {
            applyActorDamage(actor, amount, source, 0);
            return RepeatKnockBack;
        }
    } else if ((actor->stateFlags & 0x1000) && actor->impact.reactionDelay > 0) {
        return NoReaction;
    }
    hit = applyActorDamage(actor, amount, source, 0);
resolve:
    if (!hit) {
        if (source->damageFlags & 16)
            return WallImpact;
        if (source->damageFlags & 0x402)
            return Launch;
        if (source->damageFlags & 4)
            return KnockBack;
        if (source->damageFlags & 0x1000)
            return SpinHit;
        if (source->damageFlags & 0x2000) {
            if (1.0f > source->health)
                return NoReaction;
            if (actor->stateFlags & 0x24488ac0)
                return NoReaction;
            return PairedVictim;
        }
        if (source->damageFlags & 32)
            return actor->stateFlags & 0x19080 ? NoReaction : BarrierHit;
        if (actor->action == 71)
            return RepeatedHit;
    }
    if (actor->stateFlags & 0x204)
        return Launch;
    return hit;
}
