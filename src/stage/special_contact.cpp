#include "damage_contact.h"
#include "enemy.h"
#include "attack_body.h"
#include "gero.h"
#include "item_hook.h"
#include "revival.h"

#define ITEM ((WorldItem *)source)
#define REJECT_BUSY_ACTOR() \
    if (actor->stateFlags & 0x1000400) \
        return IgnoreContact
#define RECORD_SOURCE() \
    actor->lighting.rotation.x = 0; \
    actor->actorSerial = source->serial
#define APPLY_BLAST(reaction) \
    if (actor->stateFlags & StateOnCeiling) { \
        applyActorDamage(actor, amount, source, 0); \
        setActorAction(actor, 88); \
        return SpecialReaction; \
    } \
    if (actor->category == 9200 || (actor->flags & GuardActive)) { \
        source->damage = amount; \
        return NormalDamage; \
    } \
    if (!itemResistance(actor)) \
        applyActorDamage(actor, amount, source, 0); \
    else \
        actor->previousHealth = actor->health; \
    if (launchesOnBlast(actor, amount)) \
        setActorAction(actor, reaction); \
    else \
        setActorAction(actor, 83); \
    return SpecialReaction

int checkSpecialContact(Actor *actor, CollisionBody *source)
{
    float amount;
    WorldItem *projectile;
    int defeated;
    Actor *attacker;
    switch (source->category) {
    case 10002:
        REJECT_BUSY_ACTOR();
        if (ITEM->flags & ItemTriggered)
            return IgnoreContact;
        if (ITEM->owner == actor)
            return IgnoreContact;
        if (actor->stateFlags & 0x10000000)
            return IgnoreContact;
        if (actorDamageCategory(ITEM->owner->category))
            ITEM->owner->appearanceTimer = 0;
        if (actor->stateFlags & StateOnCeiling)
            return NormalDamage;
        RECORD_SOURCE();
        if (actor->category == 9200 || (actor->flags & GuardActive))
            return NormalDamage;
        setActorAction(actor, 79);
        ITEM->flags |= ItemTriggered;
        source->shape = 0;
        if (actor->type->appearance != 58) {
            setItemAction(ITEM, returnHook);
            return SpecialReaction;
        }
        return NormalDamage;

    case 10018: case 10042:
        REJECT_BUSY_ACTOR();
        RECORD_SOURCE();
        amount = itemBlastDamage(&actor->stagePosition, actor->radius, source);
        APPLY_BLAST(81);

    case 13002:
        ((BlastContact *)source)->flags |= 16;
    case 10009: case 10010: case 10030: case 10050:
        REJECT_BUSY_ACTOR();
        actor->lighting.rotation.x = 0;
        actor->impact.reaction = 1;
        actor->actorSerial = source->serial;
        amount = itemBlastDamage(&actor->stagePosition, actor->radius, source);
        APPLY_BLAST(73);

    case 10055:
        REJECT_BUSY_ACTOR();
        if (ITEM->owner == actor)
            return IgnoreContact;
        actor->effectSource = ITEM->owner;
        RECORD_SOURCE();
        retireWorldItem(ITEM);
        return NormalDamage;

    case 10005: case 10006:
        REJECT_BUSY_ACTOR();
        projectile = ITEM;
        if ((projectile->flags & IgnoreItemOwner) && projectile->owner == actor)
            return IgnoreContact;
        RECORD_SOURCE();
        retireWorldItem(ITEM);
        return NormalDamage;

    case 10008:
        retireWorldItem(ITEM);
        return !itemResistance(actor) && !resistsBarrier(actor) ? NormalDamage : IgnoreContact;

    case 10023: case 10027:
        RECORD_SOURCE();
        if (ITEM->owner == actor)
            return IgnoreContact;
        retireWorldItem(ITEM);
        return NormalDamage;

    case 10041:
        REJECT_BUSY_ACTOR();
        if (actor->stateFlags & 0x200)
            return IgnoreContact;
        if (actor->action == 89)
            return IgnoreContact;
        if (ITEM->trappedActor)
            return IgnoreContact;
        ITEM->flags |= ItemTriggered;
        ITEM->trappedActor = actor;
        RECORD_SOURCE();
        actor->impact.reaction = 0;
        defeated = 0;
        switch (itemResistance(actor)) {
        default:
            defeated = applyActorDamage(actor, source->damage, source, 0);
            break;
        case ImmuneToItemDamage:
            actor->previousHealth = actor->health;
            break;
        case RejectItem:
            return IgnoreContact;
        }
        if (defeated) {
            setActorAction(actor, 23);
            if (isPlayerActor(actor))
                actor->bodyType = 0;
        } else {
            setActorAction(actor, 89);
        }
        return SpecialReaction;

    case 10011: case 10022: case 10059:
        if (resistsBarrier(actor))
            return IgnoreContact;
        if (itemResistance(actor))
            return IgnoreContact;
        if (actor->lighting.modelId == 27 || (actor->flags & GuardActive))
            return IgnoreContact;
    case 10043:
        if (ITEM->owner == actor)
            return IgnoreContact;
    case 13005:
        REJECT_BUSY_ACTOR();
        if (actor->stateFlags & 0x10000)
            return IgnoreContact;
        if (actor->stateFlags & 0x1000)
            return IgnoreContact;
        if (1.0f > actor->health || (actor->stateFlags & 0x80))
            return IgnoreContact;
        setActorAction(actor, 68);
        return SpecialReaction;

    case 13006:
        REJECT_BUSY_ACTOR();
        if (actor->stateFlags & 0x200)
            return IgnoreContact;
        return NormalDamage;

    case 10054:
        REJECT_BUSY_ACTOR();
        if (ITEM->owner == actor)
            return IgnoreContact;
        RECORD_SOURCE();
        actor->impact.reaction = 1;
        amount = adjustItemDamage(actor, source->damage);
        if (actor->stateFlags & StateOnCeiling) {
            applyActorDamage(actor, amount, source, 0);
            setActorAction(actor, 88);
            return SpecialReaction;
        }
        if (actor->category == 9200 || (actor->flags & GuardActive)) {
            source->damage = amount;
            return NormalDamage;
        }
        if (!itemResistance(actor))
            applyActorDamage(actor, amount, source, 0);
        else
            actor->previousHealth = actor->health;
        setActorAction(actor, 73);
        return SpecialReaction;

    case 10031:
        REJECT_BUSY_ACTOR();
        if (((ActorAttachment *)source)->owner == actor)
            return IgnoreContact;
        if (actor->statusFlags & 1)
            return IgnoreContact;
        actor->lighting.rotation.x = 0;
        return NormalDamage;

    case 12000:
        REJECT_BUSY_ACTOR();
        if (actor->flameHits >= 3)
            return IgnoreContact;
        if (actor->category == 9200 || (actor->flags & GuardActive))
            return NormalDamage;
        actor->lighting.rotation.x = 0;
        if (!itemResistance(actor))
            applyActorDamage(actor, source->damage, source, 0);
        else
            actor->previousHealth = actor->health;
        if (actor->stateFlags & StateOnCeiling)
            setActorAction(actor, 88);
        else
            setActorAction(actor, 73);
        return SpecialReaction;

    case 11000:
        REJECT_BUSY_ACTOR();
        if (actor->stateFlags & StateOnCeiling)
            return NormalDamage;
        actor->lighting.rotation.x = 0;
        return ((Actor *)source)->impact.source == actor ? IgnoreContact : NormalDamage;

    case 13000:
        REJECT_BUSY_ACTOR();
        RECORD_SOURCE();
        if (((AttackBody *)source)->owner == actor)
            return IgnoreContact;
        ((AttackPulse *)source)->hit = 1;
        return NormalDamage;

    case 13001:
        REJECT_BUSY_ACTOR();
        RECORD_SOURCE();
        if (((GeroContact *)source)->owner == actor)
            return IgnoreContact;
        ((GeroContact *)source)->stop = 1;
        return NormalDamage;

    case 10015:
        REJECT_BUSY_ACTOR();
        RECORD_SOURCE();
        if (ITEM->owner == actor)
            return IgnoreContact;
        return NormalDamage;

    case 13003:
        REJECT_BUSY_ACTOR();
        RECORD_SOURCE();
        return NormalDamage;

    case 10032:
        REJECT_BUSY_ACTOR();
        RECORD_SOURCE();
        return NormalDamage;

    case 13010:
        actor->lighting.rotation.x = 0;
        applyActorDamage(actor, source->damage, source, 0);
        setActorAction(actor, 73);
        return SpecialReaction;

    case 13007:
        if (actor->stateFlags & 0x1019480)
            return IgnoreContact;
        RECORD_SOURCE();
        return NormalDamage;

    case 10001:
        RECORD_SOURCE();
        REJECT_BUSY_ACTOR();
        if (ITEM->owner == actor)
            return IgnoreContact;
        attacker = ITEM->owner;
        setActorBehavior(attacker, 6);
        setActorAction(attacker, 33);
        attacker->shotSubject = actor;
        attacker->shotTarget = attacker;
        setActorBehavior(actor, 6);
        actor->flags &= ~0x160000;
        actor->updateAction = attacker->type->actions[34];
        actor->action = 34;
        actor->postAction = idleActor;
        actor->preAction = actor->postAction;
        actor->sharedAnimations = attacker->type->animations;
        actor->impact.source = attacker;
        actor->impact.unknown6f5 = 0;
        actor->phase = 0;
        actor->phaseFrame = 0;
        actor->flags |= 0xa0;
        playModelChannel(&actor->lighting, 1, 2, 0);
        playModelChannel(&actor->lighting, 0, 0, 0);
        endAttack(actor);
        retireWorldItem(ITEM);
        return SpecialReaction;

    case 13004:
        actor->lighting.rotation.x = 0;
        if (actor->type->character == 10)
            return IgnoreContact;
        if (actor->stateFlags & 0x81640)
            return IgnoreContact;
        setActorAction(actor, 89);
        ((TrapContact *)source)->flags |= 1;
        return SpecialReaction;
    }
    return ActorAttack;
}
