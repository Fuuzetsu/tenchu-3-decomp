#include "item_use.h"
#include "item_actions.h"
#include "controller.h"
#include "screen.h"
#include "sinm.h"

void restoreActorHealth(Actor *actor, float amount)
{
    actor->previousHealth = actor->health;
    actor->health += amount;
    if (actor->health > actor->maxHealth)
        actor->health = actor->maxHealth;
    if (isPlayerActor(actor)) {
        healthAfterChange[actor->playerIndex] = actor->health;
        healthBeforeChange[actor->playerIndex] = actor->previousHealth;
        if (onlineSessionActive()) {
            if (!actor->playerIndex)
                queueHealthDisplay(1, actor, 1, actorEffect(actor) ? 1 : 0);
            else if (actor->playerIndex == 1)
                queueHealthDisplay(0, actor, 1, actorEffect(actor) ? 1 : 0);
        }
    } else {
        queueHealthDisplay(actor->playerIndex, actor, 1, actorEffect(actor) ? 1 : 0);
    }
    createSinm(&actor->stagePosition);
    playActorSound(51, actor);
}

void eatFood(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        actor->stateFlags = 0x100000;
        playActorAnimation(actor, actor->itemMotion.animation, 0);
        actor->interactionItem = spawnItem(actor, actor->itemMotion.item, 0);
        animation = &actor->animations[53];
        if (animation->modelId == 6)
            actor->itemMotion.releaseFrame = 82;
        else
            actor->itemMotion.releaseFrame = 90;
        ++actor->phase;
        break;
    case 1:
        if (actor->lighting.frame >= actor->itemMotion.releaseFrame) {
            restoreActorHealth(actor, actor->itemMotion.recovery);
            actor->stateFlags &= ~0x100000;
            retireHeldItem(actor);
            ++actor->phase;
        }
    case 2:
        if (actor->flags & AnimationEnded)
            finishActorAction(actor, 41);
    }
}

void useEgg(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->itemMotion.animation = 53;
        actor->itemMotion.item = 46;
        actor->itemMotion.recovery = 50;
    }
    eatFood(actor);
}

void useRiceBall(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->itemMotion.animation = 53;
        actor->itemMotion.item = 48;
        actor->itemMotion.recovery = 30;
    }
    eatFood(actor);
}

// Apply the potion only once. The hand motion still needs to run
// until the bottle is released, possibly in a later phase.
#define POTION_TIMING(id)                                                 \
    actor->stateFlags = 0x100000;                                         \
    actor->itemMotion.animation = 53;                                     \
    actor->itemMotion.item = id;                                          \
    animation = &actor->animations[53];                                    \
    if (animation->modelId == 6) {                                        \
        actor->itemMotion.releaseFrame = 133;                             \
        actor->itemMotion.showFrame = 82;                                 \
    } else {                                                              \
        actor->itemMotion.releaseFrame = 111;                             \
        actor->itemMotion.showFrame = 63;                                 \
    }                                                                     \
    actor->itemMotion.applied = 0;                                        \
    actor->landingBlend = 41

void useHealingPotion(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        POTION_TIMING(3);
        break;
    case 1: case 2:
        if (actor->lighting.frame >= actor->itemMotion.showFrame && !actor->itemMotion.applied) {
            restoreActorHealth(actor, 10000);
            if (actor->interactionItem)
                actor->interactionItem->flags |= ItemConsumed;
            actor->stateFlags &= ~0x100000;
            actor->itemMotion.applied = 1;
        }
    }
    tossHandItem(actor);
}

void useLongevityPotion(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        POTION_TIMING(58);
        break;
    case 1: case 2:
        if (actor->lighting.frame >= actor->itemMotion.showFrame && !actor->itemMotion.applied) {
            actor->statusFlags |= 2;
            actor->previousHealth = actor->health;
            actor->health = 1;
            if (isPlayerActor(actor)) {
                healthAfterChange[actor->playerIndex] = actor->health;
                healthBeforeChange[actor->playerIndex] = actor->previousHealth;
            }
            if (actor->interactionItem) {
                actor->interactionItem->flags |= ItemConsumed;
                if (actor->goldTime < 3)
                    actor->goldAura = 0;
                actor->goldTime = (gameFlags & Timing50Hz ? 50 : 60) * 15;
                attachGoldSinm(&actor->stagePosition, &actor->lighting, actor->goldTime, &actor->goldAura);
            }
            actor->stateFlags &= ~0x100000;
            actor->itemMotion.applied = 1;
        }
    }
    tossHandItem(actor);
}

void useAntidote(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        POTION_TIMING(4);
        break;
    case 1: case 2:
        if (actor->lighting.frame >= actor->itemMotion.showFrame && !actor->itemMotion.applied) {
            clearActorEffect(actor);
            actor->stateFlags &= ~0x100000;
            if (actor->interactionItem) {
                createVioletSinm(&actor->stagePosition);
                actor->interactionItem->flags |= ItemConsumed;
            }
            if (isPlayerActor(actor))
                playerStatus[actor->playerIndex] &= ~1;
            actor->itemMotion.applied = 1;
            playActorSound(51, actor);
        }
    }
    tossHandItem(actor);
}

void useStrengthPotion(Actor *actor)
{
    ActorAnimation *animation;
    switch (actor->phase) {
    case 0:
        POTION_TIMING(14);
        break;
    case 1: case 2:
        if (actor->lighting.frame >= actor->itemMotion.showFrame && !actor->itemMotion.applied) {
            actor->statusFlags |= 4;
            actor->stateFlags &= ~0x100000;
            if (actor->interactionItem) {
                actor->interactionItem->flags |= ItemConsumed;
                if (actor->strengthTime < 3)
                    actor->strengthAura = 0;
                actor->strengthTime = (gameFlags & Timing50Hz ? 50 : 60) * 15;
                attachSinm(&actor->stagePosition, &actor->lighting, actor->strengthTime, &actor->strengthAura);
            }
            actor->itemMotion.applied = 1;
            playActorSound(51, actor);
        }
    }
    tossHandItem(actor);
}
