#include "damage_contact.h"
#include "enemy.h"
#include "hit_action.h"
#include "revival.h"
#include "screen.h"

// A hit during a reaction counts against the next guard check too.
#define CHECK_GUARD_LIMIT() \
    actor->previousHealth = actor->health; \
    if (actor->stateFlags & 0x1000) { \
        ++actor->guardFrame; \
        flinch = actor->guardFrame >= 4; \
    } else { \
        actor->guardTime -= source->impactTime; \
        if (actor->guardTime < 0 || source->damage > 40 || actor->guardFrame > 3) { \
            actor->guardFrame = 0; \
            flinch = 1; \
        } else { \
            flinch = 0; \
        } \
    }

int bs11Damage(Actor *actor, CollisionBody *source)
{
    int flinch, outcome;
    if (source->damageFlags & 0x800) {
        if (applyActorDamage(actor, source->damage, source, 0)) {
            outcome = actor->stateFlags & 0x204 ? Launch : Defeat;
            flinch = 2;
        } else {
            CHECK_GUARD_LIMIT()
        }
    } else {
        flinch = 0;
    }
    switch (flinch) {
    case 0:
        playHitEffects(actor, source, 1);
        updateAttackerEffect(actor, source);
        actor->actorSerial = source->serial;
        displayActorHealth(actor, (Actor *)source, 1, 0);
        outcome = NoReaction;
        break;
    case 1:
        if (source->damageFlags & 0x12c6)
            source->damageFlags |= 1;
        actor->guardTime = actor->type->guardDuration * 8;
        outcome = Flinch;
    }
    return outcome;
}

int em15Damage(Actor *actor, CollisionBody *source)
{
    int hit, flinch;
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
                break;
            default:
                if (!(actor->stateFlags & 0x88684))
                    return PairedFinish;
            }
        } else {
            return PairedAttack;
        }
    }
    if (applyActorDamage(actor, source->damage, source, 0)) {
        hit = actor->stateFlags & 0x204 ? Launch : Defeat;
    } else {
        CHECK_GUARD_LIMIT()
        if (flinch) {
            if (source->damageFlags & 0x12c6) {
                source->damageFlags |= 1;
                setDamageGrace(actor, gameFlags & Timing50Hz ? 10 : 12);
            }
            actor->guardTime = actor->type->guardDuration * 8;
            hit = Flinch;
        } else {
            playHitEffects(actor, source, 1);
            updateAttackerEffect(actor, source);
            actor->actorSerial = source->serial;
            hit = EffectsOnly;
        }
    }
    return hit;
}

int bs03Damage(Actor *actor, CollisionBody *source)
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
                if (!(actor->stateFlags & 0x88480)) {
                    if (actor->health > 89 || (actor->stateFlags & 0x200))
                        break;
                    return PairedFinish;
                }
                break;
            default:
                if (!(actor->stateFlags & 0x88684))
                    return PairedFinish;
            }
        } else {
            return PairedAttack;
        }
    }
    if (applyActorDamage(actor, source->damage, source, 0)) {
        hit = actor->stateFlags & 0x204 ? Launch : Defeat;
    } else {
        if (actor->flags & GuardActive) {
            actor->guardTime -= source->impactTime;
            if (40.0f > source->damage && actor->guardTime > 0) {
                // Retail applies damage again while the guard holds.
                hit = applyActorDamage(actor, source->damage, source, 0);
                if (hit)
                    return hit;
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
        if (source->damageFlags & 0x12c6) {
            source->damageFlags |= 1;
            setDamageGrace(actor, gameFlags & Timing50Hz ? 10 : 12);
        }
        actor->guardTime = actor->type->guardDuration * 8;
        hit = Flinch;
    }
    return hit;
}
