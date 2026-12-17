#include "actor_commands.h"
#include "actor_profiles.h"
#include "attachment.h"
#include "equipment.h"

static DirectionHistory directionHistory;
static int durationSeen;
ActorAttachment *replaceAttachment(int id, int mode, ActorAttachment *old)
{
    assert(old == &equipmentForUse && (mode == 5 || (id == 18 && mode == 4)));
    old->id = id;
    old->mode = mode;
    return old;
}

void applyTimedEffect(Actor *owner, short duration, short delay, unsigned char flags, Actor *source)
{
    if (flags == 1) {
        assert(owner == &actor && !delay && source == actor.baitOwner);
        durationSeen = duration;
        return;
    }
    assert(owner == &actor && delay == 120 && flags == 2 && !source);
    durationSeen = duration;
}

static int ordinaryUse(int item)
{
    assert(item == actor.bag.slots[0].item);
    return -1;
}

static void selectForUse(short id)
{
    prepareUse();
    equipmentForUse = {};
    actor.directions = &directionHistory;
    if (id >= 34 && id <= 36)
        typeForUse.character = Rikimaru;
    if (id == 40)
        typeForUse.character = Tesshu;
    actor.action = 3;
    actor.bag.size = 1;
    actor.bag.slots[0] = {id, 2, 0};
    actor.bag.stageAction = ordinaryUse;
    actionsForUse[90] = dispatchItemAction;
    itemManager->usesThisFrame = 0;
}

static void checkItemRestrictions()
{
    // Shuriken are blocked on walls and ceilings. Caltrops are allowed
    // there, but blocked in a low stance. Only the first state wins.
    selectForUse(5);
    assert(useSelectedItem(8, &actor.bag) == -1);
    assert(useSelectedItem(0x08000000, &actor.bag) == -1);
    assert(useSelectedItem(0x20000000, &actor.bag) == 10005);
    assert(actor.bag.slots[0].count == 1);

    selectForUse(8);
    assert(useSelectedItem(0x20000000, &actor.bag) == -1);
    assert(useSelectedItem(0x20000008, &actor.bag) == 10008);
    assert(actor.bag.slots[0].count == 1);

    selectForUse(3);
    assert(useSelectedItem(0x800, &actor.bag) == -1);
    assert(useSelectedItem(0x200000, &actor.bag) == -1);
    assert(useSelectedItem(0x40000000, &actor.bag) == 10003);
    assert(actor.bag.slots[0].count == 1);
}

static void checkItemDispatch()
{
    checkItemRestrictions();
    selectForUse(11);
    itemManager->usesThisFrame = 6;
    assert(!useActorItem(&actor) && actor.bag.slots[0].count == 2);
    updateItemManager(itemManager);
    assert(!itemManager->usesThisFrame);
    actor.statusFlags = 8;
    assert(!useActorItem(&actor) && actor.actionItemCode == 0xffff && actor.action == 3);
    assert(!startItemAction(&actor, 10049));
    itemManager->soundDelay[4] = 0;
    assert(!startItemAction(&actor, 10044) && itemManager->soundDelay[4]);
    selectForUse(34);
    actor.bag.equipped = 10035;
    assert(useActorItem(&actor) && actor.attachment->id == 1 && actor.updateAction == swapEquipmentModel);
    assert(actor.bag.equipped == 10034 && actor.bag.slots[0].item == 35);

    struct Throw {
        short item;
        int frames[3];
    } throws[] = {
        {9, {39, 32, 39}},
        {11, {37, 33, 39}},
        {12, {37, 32, 40}},
        {24, {37, 32, 38}},
        {51, {35, 32, 38}},
        {59, {37, 33, 39}}
    };
    for (auto test : throws) {
        for (int index = 0; index < 3; ++index) {
            selectForUse(test.item);
            actor.animations[102].modelId = index == 0 ? 5 : index == 1 ? 6 : 9;
            actor.stateFlags = 2;
            assert(useActorItem(&actor) && actor.action == 90 && actor.previousAction == 3);
            assert(actor.itemMotion.code == ItemCodeBase + test.item && actor.bag.slots[0].count == 1);
            assert(actor.animation == 102 && blendFrames == 10 && !(actor.stateFlags & 2));
            assert(actor.itemMotion.releaseFrame == test.frames[index] && itemManager->usesThisFrame == 1);
            auto *item = actor.interactionItem;
            assert(item && item->category == actor.itemMotion.code);
            setupWorldItem(item);
            item->joint = 7;
            bool simple = test.item == 24 || test.item == 51;
            if (!simple) {
                assert(item->flags & ItemCulled);
                actor.lighting.frame = 16;
                actor.updateAction(&actor);
                assert(!(item->flags & ItemCulled));
            }
            actor.lighting.frame = test.frames[index] - 1;
            actor.updateAction(&actor);
            assert(actor.interactionItem == item);
            ++actor.lighting.frame;
            actor.updateAction(&actor);
            assert(!actor.interactionItem && lastSound == 40);
            assert(item->action == itemDefinitions[test.item].actions[ItemReleased]);
            assert(eventList == (simple ? whistleEvents : throwingEvents));
            actor.flags |= AnimationEnded;
            actor.updateAction(&actor);
            assert(actor.action == 3);
            releaseWorldItem(item);
        }
    }

    for (int side : {1, 2, 8}) {
        selectForUse(11);
        actor.animations[102].modelId = 6;
        actor.stateFlags = side == 8 ? 0x8000000 : 8;
        actor.itemMotion.side = side;
        actor.itemMotion.animation = side == 2 ? 151 : 152;
        actor.itemMotion.resumeAction = 63;
        actor.itemMotion.resumeAnimation = 148;
        actor.itemMotion.resumeState = 2;
        actor.wall.state = 3;
        assert(useActorItem(&actor));
        auto *item = actor.interactionItem;
        assert(item && item->spawnMode == side && actor.itemMotion.releaseFrame == (side == 8 ? 42 : side == 2 ? 33 : 31));
        setupWorldItem(item);
        item->joint = 7;
        actor.lighting.frame = 50;
        actor.flags |= AnimationEnded;
        actor.updateAction(&actor);
        assert(!actor.interactionItem && actor.phase == 2 && actor.wall.state == 3);
        assert(actor.animation == 148 && actor.action == (side == 8 ? 22 : 63));
        releaseWorldItem(item);
    }
    selectForUse(8);
    actor.animations[156].modelId = 6;
    assert(useActorItem(&actor) && actor.itemMotion.releaseFrame == 26);
    auto *group = actor.caltrops;
    assert(group && !group->released);
    actor.lighting.frame = 26;
    actor.updateAction(&actor);
    assert(group->released && actor.phase == 2);
    releaseWorldItem(group);
    actor.animations[102].modelId = actor.animations[156].modelId = 0;
}

// Phase zero of the blowpipe and fire arrow replaces the table callback
// with a stance-specific one before startItemAction returns.
void fireDart(Actor *);
void fireArrow(Actor *);

static void checkItemTable()
{
    const ActorAction expected[60] = {
        useGrapple, useIronSpike, useRetrievingHook, useHealingPotion, useAntidote,
        useShuriken, useNeedle, fireDart, useCaltrop, useGrenade,
        useMine, useSmokeBomb, usePoisonedRice, useColoredRice, useStrengthPotion,
        useKaryuScroll, nullptr, useCamouflageScroll, fireArrow, nullptr,
        useDisguise, nullptr, useRevival, useSpreadShot, useDogWhistle,
        useMagazine, useBambooGun, useSpreadShot, nullptr, useDisguise,
        usePinwheel, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
        nullptr, useTrap, useFireworks, useCharm, nullptr, nullptr, useEgg, nullptr, useRiceBall, nullptr,
        usePowderBox, useScroll51, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
        useLongevityPotion, useFlashBomb
    };
    int normal = 0, equipment = 0;
    for (short id = 0; id < 60; ++id) {
        selectForUse(id);
        int code = ItemCodeBase + id;
        int result = startItemAction(&actor, code);
        assert(actor.actionItemCode == code);
        if (id == 22) {
            // The item menu refuses revival. The entry remains callable
            // from the dispatcher, and defeat uses action 78 directly.
            assert(!result && actor.action == 3);
            setActorAction(&actor, 90);
            actor.updateAction(&actor);
            assert(actor.updateAction == useRevival);
        } else if (expected[id]) {
            assert(result && actor.action == 90 && actor.updateAction == expected[id]);
            ++normal;
        } else if ((id >= 32 && id <= 40) || id == 47) {
            assert(result && actor.action == 84);
            if (id == 33) {
                assert(actor.updateAction == useBow && actor.attachment->id == 18);
                actor.action = 3;
                tick();
                tick();
            } else if (id == 32 || id == 40 || id == 47)
                assert(actor.updateAction == switchEquipmentSet);
            else
                assert(actor.updateAction == swapEquipmentModel);
            ++equipment;
        } else {
            assert(!result && actor.action == 3);
        }
        while (itemManager->first)
            releaseWorldItem(itemManager->first);
    }
    assert(normal == 35 && equipment == 10);
}
