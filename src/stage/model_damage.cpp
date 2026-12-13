#include "damage_contact.h"
#include "enemy.h"
#include "hit_action.h"
#include "revival.h"

int em12Damage(Actor *actor, CollisionBody *source)
{
    int hit = NoReaction;
    if (actor->stateFlags & 0x400) {
        if (source->damageFlags & 8) {
            applyActorDamage(actor, source->damage, source, 0);
            return ProneHit;
        }
        return NoReaction;
    }
    if (actor->stateFlags & 0x2000000) {
        if (actor->stagePosition.y > source->position.y - 20)
            return NoReaction;
        if (!(source->damageFlags & 0x1012)) {
            applyActorDamage(actor, source->damage, source, 0);
            return source->damageFlags == 5 ? KnockBack : RepeatKnockBack;
        }
    }
    hit = applyActorDamage(actor, source->damage, source, 0) ? Defeat : Flinch;
    if (source->damageFlags & 4)
        return KnockBack;
    if (source->damageFlags & 2)
        return Launch;
    if (source->damageFlags & 0x1000)
        return SpinHit;
    if (source->damageFlags & 32)
        return actor->stateFlags & 0x19080 ? NoReaction : BarrierHit;
    if (actor->stateFlags & 0x204)
        return Launch;
    return hit;
}

int em22Damage(Actor *actor, CollisionBody *source)
{
    int hit = NoReaction;
    if ((source->damageFlags & 0x200) && !(actor->stateFlags & 0x400)) {
        if (actorDamageCategory(source->category)) {
            if (1.0f > source->health)
                return NoReaction;
            if (actorSightBlocked((Actor *)source, actor, 1))
                return NoReaction;
        }
        if (source->damageFlags & 2) {
            switch (source->category) {
            case 3:
                if (!(actor->stateFlags & 0x88684))
                    hit = applyActorDamage(actor, source->damage, source, 0) ? Defeat : Flinch;
                break;
            default:
                if (!(actor->stateFlags & 0x88684))
                    return PairedFinish;
            }
        } else {
            hit = PairedAttack;
        }
    } else {
        if (actor->stateFlags & 0x400) {
            if (source->damageFlags & 8) {
                applyActorDamage(actor, source->damage, source, 0);
                return ProneHit;
            }
            return NoReaction;
        }
        hit = applyActorDamage(actor, source->damage, source, 0) ? Defeat : Flinch;
        if (source->damageFlags & 32)
            return actor->stateFlags & 0x19080 ? NoReaction : BarrierHit;
        if (actor->stateFlags & 0x204)
            return Launch;
    }
    return hit;
}

int em06Damage(Actor *actor, CollisionBody *source)
{
    int hit = NoReaction;
    if (source->damageFlags & 0x800) {
        hit = simpleDamage(actor, source);
    } else {
        actor->previousHealth = actor->health;
        if (actor->stateFlags & 0x100) {
            playHitEffects(actor, source, 1);
            updateAttackerEffect(actor, source);
            actor->actorSerial = source->serial;
            displayActorHealth(actor, (Actor *)source, 1, 0);
            hit = NoReaction;
        } else if (actor->stateFlags & 0x400) {
            hit = source->damageFlags & 8 ? ProneHit : NoReaction;
        } else if (source->damageFlags & 32) {
            hit = NoReaction;
        } else if (actor->stateFlags & 0x204) {
            hit = Launch;
        } else {
            hit = 1.0f > actor->health ? Defeat : Flinch;
        }
    }
    return hit;
}
