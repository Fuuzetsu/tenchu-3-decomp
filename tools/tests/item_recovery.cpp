#include "health_display.h"
#include "sinm.h"

int recordingFrame, viewPlaybackFrame;
float healthBeforeChange[2], healthAfterChange[2];
static PowerAura redAura, goldAura;
static int blueBursts, violetBursts;

static int appearanceId;
int setActorAppearance(ModelLighting *model, int id)
{
    assert(model == &actor.lighting);
    appearanceId = id;
    return 1;
}

Task *createSinm(Vec4 *position)
{
    assert(position == &actor.stagePosition);
    ++blueBursts;
    return nullptr;
}

Task *createVioletSinm(Vec4 *position)
{
    assert(position == &actor.stagePosition);
    ++violetBursts;
    return nullptr;
}

Task *attachSinm(Vec4 *position, ModelLighting *model, int duration, Task **linked)
{
    assert(position == &actor.stagePosition && model == &actor.lighting && !*linked);
    redAura.life = duration;
    *linked = &redAura;
    return nullptr;
}

Task *attachGoldSinm(Vec4 *position, ModelLighting *model, int duration, Task **linked)
{
    assert(position == &actor.stagePosition && model == &actor.lighting && !*linked);
    goldAura.life = duration;
    *linked = &goldAura;
    return nullptr;
}

static void checkHealthNotices()
{
    prepareUse();
    actor.actorIndex = 5;
    actor.previousHealth = 17.75f;
    actor.health = 7.9f;
    actor.maxHealth = 100;
    pendingHealth = {};
    queueHealthDisplay(0, &actor, 1, 33);
    auto &entry = pendingHealth.entries[0];
    assert(pendingHealth.count == 1 && entry.flags == 33 && entry.actorIndex == 5);
    assert(entry.duration == 360 && entry.intensity == 255 && entry.delay == 30);
    assert(entry.previous == 17 && entry.maximum == 100 && entry.current == 7);
    queueHealthDisplay(1, &actor, 0, 32);
    assert(pendingHealth.count == 1 && entry.player == 2 && !entry.flags && !entry.current);
    assert(entry.duration == 180);
    for (int index = 0; index < 9; ++index) {
        actor.actorIndex = index + 10;
        queueHealthDisplay(index & 1, &actor, 1, 1);
    }
    actor.actorIndex = 5;
    queueHealthDisplay(0, &actor, 1, 1);
    assert(pendingHealth.count == 10 && !entry.current);
    healthLists[0].count = healthLists[1].count = 1;
    healthLists[0].entries[0].actorIndex = 11;
    healthLists[1].entries[0].actorIndex = 10;
    shareHealthDisplays();
    assert(pendingHealth.entries[1].player == 2 && pendingHealth.entries[2].player == 2);
    assert(pendingHealth.entries[3].player == 0);
    healthLists[0] = healthLists[1] = {};
    pendingHealth = {};

    Actor other = {}, enemy = {};
    other.playerIndex = 1;
    other.actorIndex = 7;
    enemy.playerIndex = 2;
    enemy.actorIndex = 9;
    playerActors[0] = &actor;
    playerActors[1] = &other;
    stageActors.actors[9] = &enemy;
    recordingFrame = viewPlaybackFrame = 199;
    host = online = 1;
    queueHealthDisplay(1, &actor, 1, 32);
    queueHealthDisplay(1, &other, 0, 0);
    queueHealthDisplay(1, &enemy, 1, 1);
    enemy.actorIndex = 10;
    queueHealthDisplay(1, &enemy, 1, 0);
    queueHealthDisplay(1, &actor, 0, 0);
    enemy.actorIndex = 9;
    auto &frame = healthFrames[199];
    assert(frame.count == 4 && !pendingHealth.count);
    assert(frame.actors[0] == 128 && frame.actors[1] == 64 && frame.actors[2] == 9);
    assert(frame.flags[0] == 0xc1 && frame.flags[1] == 1 && frame.flags[3] == 0x41);
    host = 0;
    stageActors.actors[10] = nullptr;
    playHealthDisplays();
    assert(pendingHealth.count == 3 && entry.flags == 1 && entry.player == 1);
    assert(pendingHealth.entries[1].actorIndex == 7 && pendingHealth.entries[2].actorIndex == 9);
    playerActors[0] = playerActors[1] = stageActors.actors[9] = nullptr;
    pendingHealth = {};
    frame = {};
    recordingFrame = viewPlaybackFrame = 0;
    online = 0;
}

static void checkDrinkingPotions()
{
    const struct { short id; ActorAction action; } potions[] = {
        {3, useHealingPotion}, {4, useAntidote}, {14, useStrengthPotion}, {58, useLongevityPotion}
    };
    for (auto potion : potions) {
        for (int model : {5, 6}) {
            for (int hz : {50, 60}) {
                selectForUse(potion.id, potion.action);
                gameFlags = hz == 50 ? Timing50Hz : 0;
                actor.health = 40;
                actor.maxHealth = 90;
                actor.effectFlags = 3;
                actor.effectTimer = 14;
                playerStatus[0] = 1;
                actor.animations[53].modelId = model;
                int blue = blueBursts;
                int violet = violetBursts;
                assert(useActorItem(&actor));
                auto *item = actor.interactionItem;
                setupWorldItem(item);
                item->joint = 7;
                assert(actor.animation == 53 && actor.itemMotion.showFrame == (model == 6 ? 82 : 63));
                assert(actor.itemMotion.releaseFrame == (model == 6 ? 133 : 111));
                actor.lighting.frame = actor.itemMotion.showFrame - 1;
                actor.updateAction(&actor);
                assert(!actor.itemMotion.applied && actor.health == 40);
                ++actor.lighting.frame;
                actor.updateAction(&actor);
                actor.updateAction(&actor);
                assert(actor.itemMotion.applied && (item->flags & ItemConsumed) && !actor.stateFlags);
                assert(actor.interactionItem == item);
                if (potion.id == 3) {
                    assert(actor.health == 90 && healthBeforeChange[0] == 40 && healthAfterChange[0] == 90);
                    assert(blueBursts == blue + 1);
                } else if (potion.id == 4) {
                    assert(!actorEffect(&actor) && !playerStatus[0] && violetBursts == violet + 1);
                } else if (potion.id == 14) {
                    assert((actor.statusFlags & 4) && actor.strengthTime == hz * 15);
                    assert(actor.strengthAura == &redAura && redAura.life == hz * 15);
                } else {
                    assert(actor.health == 1 && (actor.statusFlags & 2));
                    assert(actor.goldTime == hz * 15 && actor.goldAura == &goldAura && goldAura.life == hz * 15);
                    actor.health = 2;
                    updateActorTimers(&actor);
                    assert(!goldAura.life && !(actor.statusFlags & 2) && !actor.goldTime);
                }
                actor.lighting.frame = actor.itemMotion.releaseFrame;
                actor.updateAction(&actor);
                assert(!actor.interactionItem && actor.phase == 2);
                releaseWorldItem(item);
            }
        }
    }
    playerStatus[0] = actor.animations[53].modelId = 0;
}

static void checkPlacedItems()
{
    const struct { short id; ActorAction action; } items[] = {
        {10, useMine}, {13, useColoredRice}, {41, useTrap}, {42, useFireworks}, {50, usePowderBox}
    };
    for (auto test : items) {
        selectForUse(test.id, test.action);
        assert(useActorItem(&actor) && actor.animation == 157);
        auto *item = actor.interactionItem;
        assert(item && item->category == ItemCodeBase + test.id);
        actor.lighting.frame = 31;
        actor.updateAction(&actor);
        assert(item->flags & ItemCulled);
        ++actor.lighting.frame;
        actor.updateAction(&actor);
        assert(actor.phase == 2 && !(item->flags & ItemCulled));
        actor.flags |= AnimationEnded;
        actor.updateAction(&actor);
        assert(actor.action == 3);
        releaseWorldItem(item);
    }
    for (int model : {5, 6}) {
        selectForUse(43, useCharm);
        actor.animations[218].modelId = model;
        assert(useActorItem(&actor) && actor.animation == 218);
        auto *charm = actor.interactionItem;
        assert(actor.itemMotion.releaseFrame == (model == 6 ? 110 : 102));
        actor.lighting.frame = actor.itemMotion.releaseFrame;
        actor.updateAction(&actor);
        assert(!actor.interactionItem && (charm->flags & RetireItem));
        assert(eventList == (model == 6 ? ayameCharmEvents : charmEvents));
        auto *barrier = itemManager->first;
        assert(barrier != charm && barrier->update == updateKekkaiContact);
        releaseWorldItem(barrier);
        releaseWorldItem(charm);
    }
    for (int id : {46, 48}) {
        selectForUse(id, id == 46 ? useEgg : useRiceBall);
        actor.animations[53].modelId = id == 46 ? 6 : 5;
        actor.health = 10;
        actor.maxHealth = 100;
        online = host = 1;
        assert(useActorItem(&actor) && actor.animation == 53);
        auto *food = actor.interactionItem;
        actor.lighting.frame = id == 46 ? 82 : 90;
        actor.updateAction(&actor);
        assert(actor.health == (id == 46 ? 60 : 40));
        assert(!actor.interactionItem && (food->flags & RetireItem));
        assert(healthFrames[0].count == 1 && !pendingHealth.count);
        releaseWorldItem(food);
        healthFrames[0] = {};
    }
    actor.animations[53].modelId = actor.animations[218].modelId = 0;
    online = host = 0;
}

static void checkItemRecovery()
{
    checkHealthNotices();
    checkDrinkingPotions();
    checkPlacedItems();
}
