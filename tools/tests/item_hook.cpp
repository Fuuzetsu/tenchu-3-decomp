static void checkHookStrip(unsigned count, const Vec4 &first, int view)
{
    auto *words = EFFECT_WORDS(view);
    assert(effectCount[view] == 1 && words[0].bits == 23 + 6*count);
    assert(words[1].bits == EFFECT_ADDRESS(drawTrailStrip));
    assert(words[words[0].bits - 1].bits == count);
    for (unsigned i = 0; i < count; ++i) {
        auto *point = words + 22 + 6*i;
        if (!i)
            assert(point[0].scalar == first.x && point[1].scalar == -first.y && point[2].scalar == first.z);
        assert(point[3].bits == 0xffffffff);
        assert(point[4].scalar == (i%2 ? 49 : 73) / 256.0f && point[5].scalar == 123 / 256.0f);
    }
}

static void checkItemHooks()
{
    actor = {};
    actor.action = 90;
    actor.category = 3;
    for (int hz : {60, 50}) {
        for (int id : {1, 2}) {
            gameFlags = SplitScreen | (hz == 50 ? Timing50Hz : 0);
            WorldItem hook = {};
            hook.category = ItemCodeBase + id;
            hook.owner = &actor;
            hook.ownerAction = 90;
            hook.spawnMode = 6;
            hook.position = hook.lighting.position = hook.reel.anchor = {3, 4, 5, 1};
            setItemAction(&hook, itemDefinitions[id].actions[ItemReleased]);
            host = online = 1;
            clearRecordedEffects();
            for (int frame = 1; frame <= 4; ++frame) {
                motionResult = frame == 4 ? ItemHitWall : 0;
                resetEffectQueue();
                hook.action(&hook);
                assert(hook.speed == (hz == 50 ? 57.6f : 48));
                assert(id == 2 ? hook.velocity.y < 0 : hook.velocity.y == 0);
                assert(hook.shape == 2 && hook.radius == 30 && hook.damage == 10);
                assert(actorBodyCount == 1 && hook.alternate == redrawOutgoingHook);
                assert(nearValue(motionStep.z, hook.speed * hook.velocity.z * (hz == 50 ? 1.2f : 1)));
                for (int view = 0; view < 2; ++view)
                    checkHookStrip(frame, hook.reel.anchor, view);
                assert(longEffectCount == frame && longEffects[frame-1].type == 34);
                auto *vertices = EFFECT_WORDS(0) + 22;
                assert(longEffects[frame-1].value[0] == (short)vertices[0].scalar);
                assert(longEffects[frame-1].value[5] == (short)vertices[6*(frame-1)+2].scalar);
            }
            assert(hook.action == returnHook && !hook.phase && (hook.flags & ItemCanBounce));
            host = 0;
            resetEffectQueue();
            hook.alternate(&hook);
            assert(longEffectCount == 4);
            float anchorY = hook.reel.anchor.y;
            resetEffectQueue();
            hook.action(&hook);
            assert(!actorBodyCount && hook.phase == 1 && hook.alternate == redrawReturningHook);
            assert(hook.displacement.z > 0 && hook.displacement.y > 0 && anchorY < 4);
            assert(effectCount[0] == 1 && effectCount[1] == 1);
            unsigned vertices = EFFECT_WORDS(0)[EFFECT_WORDS(0)[0].bits-1].bits;
            assert(vertices >= 3 && vertices <= 5);
            host = 1;
            resetEffectQueue();
            hook.alternate(&hook);
            assert(longEffectCount == 5 && longEffects[4].type == 34 && !effectCount[1]);
            checkHookStrip(vertices, hook.position, 0);
            for (unsigned i = 0; i < vertices; ++i) {
                assert(!(hook.flags & ItemConsumed));
                resetEffectQueue();
                hook.action(&hook);
            }
            assert((hook.flags & ItemConsumed) && (hook.flags & RetireItem) && !effectCount[0]);
            host = online = 0;
        }
    }
    motionResult = gameFlags = 0;
    WorldItem hook = {};
    hook.owner = &actor;
    hook.position = {0, 1, 2, 1};
    auto *item = (WorldItem *)allocateWorldItem(emptyTask, emptyTask, ActiveItem);
    auto *blocked = (WorldItem *)allocateWorldItem(emptyTask, emptyTask, ActiveItem);
    item->position = blocked->position = hook.position;
    blocked->category = ItemCodeBase + 32;
    item->category = ItemCodeBase + 5;
    assert(!tryHookPickup(&hook));
    blocked->flags |= ItemReserved;
    item->position.x = 42;
    assert(!tryHookPickup(&hook));
    item->position.x = 41;
    assert(tryHookPickup(&hook) && !tryHookPickup(&hook));
    assert(hook.action == returnHook && (hook.flags & ItemTriggered));
    assert(item->parentItem == &hook && item->action == followRetrievingHook);
    registerWorldItem(item);
    hook.position.z = 34;
    item->action(item);
    assert(!actorBodyCount && item->owner == &actor && item->position.z == 34);
    retireWorldItem(&hook);
    item->action(item);
    assert(!(item->flags & ItemReserved) && item->action == updateDroppedItem && item->spawnMode == 5);
    hook.flags = 0;
    assert(tryHookPickup(&hook));
    hook.flags |= ItemConsumed;
    item->action(item);
    assert(lastSound == 21 && carriedCount(ItemCodeBase + 5, &actor.bag) == 1);
    assert(item->flags & RetireItem);
    releaseWorldItem(blocked);
    releaseWorldItem(item);
    assert(!itemManager->count);
    hook.shape = 2;
    stopHook(&hook);
    assert((hook.flags & RetireItem) && !hook.shape && (hook.flags & ItemCanBounce));
}
