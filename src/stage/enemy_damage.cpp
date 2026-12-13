#include "damage_contact.h"
#include "enemy.h"
#include "hit_action.h"
#include "revival.h"

// Both groups resolve the same knockback flags after their damage rules.
#define RESOLVE_ENEMY_HIT() \
    if (actorDamageCategory(source->category)) \
        ((Actor *)source)->appearanceTimer = 0; \
    if (source->damageFlags & 16) \
        return WallImpact; \
    if (source->damageFlags & 2) \
        return Launch; \
    if (source->damageFlags & 4) \
        return KnockBack; \
    if (source->damageFlags & 0x1000) \
        return SpinHit; \
    if (source->damageFlags & 32) \
        return actor->stateFlags & 0x19080 ? NoReaction : BarrierHit; \
    if (actor->stateFlags & 0x204) \
        return Launch; \
    if (source->damageFlags & 0x400) \
        return FireHit; \
    return hit

int enemyDamage(Actor *actor, CollisionBody *source)
{
    int hit = NoReaction;
    if ((source->damageFlags & 0x200) && !(actor->stateFlags & 0x400)) {
        if (actorDamageCategory(source->category)) {
            if (1.0f > source->health)
                return NoReaction;
            if (actorSightBlocked((Actor *)source, actor, 1))
                return NoReaction;
        }
        if (actor->lighting.modelId == 43) {
            applyActorDamage(actor, source->damage, source, 0);
            return Launch;
        }
        if (source->damageFlags & 2) {
            switch (source->category) {
            case 3:
                if (!(actor->stateFlags & 0x88480)) {
                    if (actor->lighting.modelId == 19) {
                        applyActorDamage(actor, source->damage, source, 0);
                        return Launch;
                    }
                    if (actor->health > 89 || (actor->stateFlags & 0x200)) {
                        applyActorDamage(actor, source->damage, source, 0);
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
            return PairedAttack;
        }
    }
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
    if (actor->stateFlags & 0x400) {
        if (source->damageFlags & 8) {
            applyActorDamage(actor, source->damage, source, 0);
            return ProneHit;
        }
        return NoReaction;
    }
    if (actor->stateFlags & 0x10000000) {
        if (actor->stagePosition.y > source->position.y - 20)
            return NoReaction;
        if (source->damageFlags & 4) {
            applyActorDamage(actor, source->damage, source, 0);
            return KnockBack;
        }
        if (!(source->damageFlags & 0x1012)) {
            applyActorDamage(actor, source->damage, source, 0);
            return ResumeKnockBack;
        }
    } else if (actor->stateFlags & 0x2000000) {
        if (actor->stagePosition.y > source->position.y - 20)
            return NoReaction;
        if (!(source->damageFlags & 0x1012)) {
            applyActorDamage(actor, source->damage, source, 0);
            return source->damageFlags == 5 ? KnockBack : RepeatKnockBack;
        }
    } else if ((actor->stateFlags & 0x1000) && actor->impact.reactionDelay > 0) {
        return NoReaction;
    }
    hit = applyActorDamage(actor, source->damage, source, 0) ? Defeat : Flinch;
    if (hit == Defeat)
        hit = source->damageFlags & 0x1012 ? Flinch : Defeat;
resolve:
    RESOLVE_ENEMY_HIT();
}

int em05Damage(Actor *actor, CollisionBody *source)
{
    int hit = NoReaction;
    if (source->damageFlags & 0x800)
        return enemyDamage(actor, source);
    actor->previousHealth = actor->health;
    if (actor->flags & GuardActive) {
        playHitEffects(actor, source, 1);
        updateAttackerEffect(actor, source);
        actor->actorSerial = source->serial;
        displayActorHealth(actor, (Actor *)source, 1, 0);
        return NoReaction;
    }
    if (actor->stateFlags & 0x400)
        return source->damageFlags & 8 ? ProneHit : NoReaction;
    if (actor->stateFlags & 0x10000000) {
        if (actor->stagePosition.y > source->position.y - 20)
            return NoReaction;
        if (source->damageFlags & 4)
            return KnockBack;
        if (!(source->damageFlags & 0x1012))
            return ResumeKnockBack;
    }
    if (actor->stateFlags & 0x2000000) {
        if (actor->stagePosition.y > source->position.y - 20)
            return NoReaction;
        if (!(source->damageFlags & 0x1012))
            return source->damageFlags == 5 ? KnockBack : RepeatKnockBack;
    }
    if ((actor->stateFlags & 0x1000) && actor->impact.reactionDelay > 0)
        return NoReaction;
    hit = 1.0f > actor->health ? Defeat : Flinch;
    if (hit == Defeat)
        hit = source->damageFlags & 0x1012 ? Flinch : Defeat;
    RESOLVE_ENEMY_HIT();
}
