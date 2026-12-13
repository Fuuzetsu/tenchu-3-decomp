#include "fire_breath.h"
#include "gero.h"
#include "item_actions.h"
#include "model.h"
#include "results.h"
#include "save.h"
#include "stealth.h"

int applyActorDamage(Actor *actor, float damage, CollisionBody *source, unsigned flags)
{
    Actor *credit = 0;
    int index = 0;
    int gauge = 0;
    int silent = 0;
    int lethal = 0;

    switch (gameSave.data.difficulty) {
    case 0:
        damage *= isPlayerActor(actor) ? 0.8f : 1.3f;
        break;
    default:
        break;
    case 2:
        damage *= isPlayerActor(actor) ? 1.3f : 0.8f;
        break;
    }
    actor->damageSource = source;
    if (source)
        actor->damageCategory = source->category;
    else
        actor->damageCategory = -1;
    if (1.0f > actor->health) {
        actor->health = 0.0f;
        actor->previousHealth = 0.0f;
        return 1;
    }
    // Retail reads the model slot at source offset 0x178 before it
    // distinguishes actors, world items and smaller contact bodies.
    if (!(actor->combatFlags & 0x8000) && stageActors.alertLevel < 8) {
        silent = stealthModelClass(actor);
        if (source && ((Actor *)source)->lighting.modelId == 71)
            silent = 0;
    }
    if (flags & 0x20)
        silent = 0;

    if (source) {
        switch (classifyItemContact(actor, source)) {
        default:
            if (silent)
                damage = 10000.0f;
            credit = (Actor *)source;
            gauge = (((Actor *)source)->attachment->id == 17 ||
                     ((Actor *)source)->attachment->id == 21) &&
                    !(source->damageFlags & 0xf0000) ? 2 : 3;
            break;
        case 1:
            gauge = 2;
            switch (source->category) {
            case ItemCodeBase + 32:
            case ItemCodeBase + 47:
                credit = 0;
                break;
            case ItemCodeBase + 18:
            case ItemCodeBase + 31:
                credit = ((ActorAttachment *)source)->owner;
                break;
            case ItemCodeBase + 1:
            case ItemCodeBase + 7:
            case ItemCodeBase + 55:
                if (silent && actor->lighting.modelId != 43 && actor->lighting.modelId != 54) {
                    damage = 10000.0f;
                    gauge = 1;
                }
            default:
                credit = ((WorldItem *)source)->owner;
            }
            break;
        case 2:
            switch (source->category) {
            case 12000:
            case 13002:
            case 13003:
            case 13004:
            case 13005:
            case 13006:
            case 13007:
            case 13009:
            case 13010:
                break;
            case 11000:
                credit = (Actor *)((Actor *)source)->impact.source;
                gauge = 3;
                break;
            case 13000:
                credit = ((AttackBody *)source)->owner;
                gauge = 3;
                break;
            case 13001:
                credit = ((GeroContact *)source)->owner;
                gauge = 3;
                break;
            default:
                credit = ((WorldItem *)source)->owner;
                gauge = 3;
            }
        }
    }

    if (!(actor->combatFlags & 2)) {
        actor->previousHealth = actor->health;
        actor->health -= (randomUnit() * 0.3f + 0.7f) * damage;
    } else {
        actor->combatFlags &= ~2;
    }
    if (1.0f > actor->health) {
        if (!isPlayerActor(actor))
            actor->alertState = 0;
        actor->health = 0.0f;
        setActorBehavior(actor, 6);
        lethal = 1;
        if (credit) {
            if (playerActors[0] == credit && actor != playerActors[0])
                index = 0;
            else if (playerActors[1] == credit && actor != playerActors[1])
                index = 1;
            else
                index = -1;
            if (index != -1) {
                if (actor->category >= 100 && actor->category < 1000)
                    ++missionStats[index].innocentsKilled;
                else if (silent) {
                    ++missionStats[index].stealthKills;
                    addStealthGauge((short)gauge, (short)index);
                } else {
                    ++missionStats[index].regularKills;
                    actor->funds = 0;
                }
            }
        }
        // Healing checks the contact itself, even when its owner received credit.
        if (!(flags & 0x10))
            healAttacker((Actor *)source, silent ? 40.0f : 20.0f);
    }
    if (actor->playerIndex < 2) {
        if (autoRevive[actor->playerIndex] && 0.0f >= actor->health) {
            actor->health = actor->maxHealth;
            lethal = 0;
        }
        if (actorEffect(actor))
            playerStatus[actor->playerIndex] = 33;
        else
            playerStatus[actor->playerIndex] |= 16;
        healthBeforeChange[actor->playerIndex] = actor->previousHealth;
        healthAfterChange[actor->playerIndex] = actor->health;
        actor->appearanceTimer = 0;
        actor->lighting.instance->setCloth(0);
        actor->lighting.renderFlags &= 0x7fffffff;
    }
    return lethal;
}
