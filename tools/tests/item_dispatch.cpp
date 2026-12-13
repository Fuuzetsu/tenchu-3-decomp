// Connect the selected item in the loadout to actor action 90 and the
// scheduler's held / released callbacks. Supply the per-item action
// directly until the remaining action 90 handlers are linked here.
static int dispatchCode;
void changeEquipmentAction(Actor *owner)
{
    assert(owner == &actor && actor.action == 84);
    dispatchCode = actor.actionItemCode;
}

static int ordinaryUse(int item)
{
    assert(item == actor.bag.slots[0].item);
    return -1;
}

static void selectForUse(short id, ActorAction action)
{
    prepareUse();
    actor.action = 3;
    actor.bag.size = 1;
    actor.bag.slots[0] = {id, 2, 0};
    actor.bag.stageAction = ordinaryUse;
    actionsForUse[90] = action;
    itemManager->usesThisFrame = 0;
}

static void checkItemDispatch()
{
    selectForUse(11, useSmokeBomb);
    itemManager->usesThisFrame = 6;
    assert(!useActorItem(&actor) && actor.bag.slots[0].count == 2);
    updateItemManager(itemManager);
    assert(!itemManager->usesThisFrame);
    actor.statusFlags = 8;
    assert(!useActorItem(&actor) && actor.actionItemCode == 0xffff && actor.action == 3);
    assert(!startItemAction(&actor, 10049));
    itemManager->soundDelay[4] = 0;
    assert(!startItemAction(&actor, 10044) && itemManager->soundDelay[4]);
    selectForUse(34, idleActor);
    actor.bag.equipped = 10035;
    assert(useActorItem(&actor) && dispatchCode == 10034);
    assert(actor.bag.equipped == 10034 && actor.bag.slots[0].item == 35);

    struct Throw {
        short item;
        ActorAction callback;
        int frames[3];
    } throws[] = {
        {9, useGrenade, {39, 32, 39}},
        {11, useSmokeBomb, {37, 33, 39}},
        {12, usePoisonedRice, {37, 32, 40}},
        {24, useDogWhistle, {37, 32, 38}},
        {51, useScroll51, {35, 32, 38}},
        {59, useFlashBomb, {37, 33, 39}}
    };
    for (auto test : throws) {
        for (int index = 0; index < 3; ++index) {
            selectForUse(test.item, test.callback);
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
        selectForUse(11, useSmokeBomb);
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
    selectForUse(8, useCaltrop);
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
