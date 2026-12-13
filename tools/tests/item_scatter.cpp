// Included in the item scheduler fixture.
static void checkBait()
{
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        float scale = hz == 50 ? 1.2f : 1.0f;
        for (int mode : {0, 1, 2, 8, 9}) {
            WorldItem bait = {};
            bait.owner = &actor;
            bait.category = ItemCodeBase + 12;
            bait.spawnMode = mode;
            motionResult = ItemHitWall;
            setItemAction(&bait, throwBait);
            bait.action(&bait);
            assert(bait.action == bounceBait && bait.postAction == spinDroppedItem);
            assert((bait.flags & IgnoreItemOwner) && (bait.flags & ItemNoticeable));
            assert(motionStep.y == (mode == 1 || mode == 2 ? -2 : 1));
            float speed = (mode == 0 ? 14 : mode < 3 ? 7 : 0) * scale;
            assert(nearValue(bait.speed, speed));
            assert(noticeableItemCount == 1 && noticeableItems[0] == &bait);
            motionResult = ItemHitFloor;
            bait.action(&bait);
            assert(bait.action == landBait && nearValue(bait.speed, speed * 0.7f));
            assert(!(bait.flags & IgnoreItemOwner));
            float rise = -4;
            for (int i = 0; i < 4; ++i) {
                bait.action(&bait);
                assert(bait.timer == i + 1 && !bait.phase && bait.action == landBait);
                assert(nearValue(motionStep.y, rise) && nearValue(bait.speed, 2 * scale));
                rise *= 0.5f * scale;
            }
            bait.action(&bait);
            assert(bait.phase == 2 && bait.timer == 5 && bait.postAction == emptyTask);
            bait.flags |= ItemOnSpecialFloor;
            itemManager->floorChecked = 0;
            bait.floorTimer = 20;
            motionResult = 0;
            bait.action(&bait);
            assert(bait.action == throwBait && bait.spawnMode == 9);
            stopItemNotice(&bait);
            assert(!noticeableItemCount);
        }
    }
    gameFlags = 0;
}

static int dogAttempts, dogChanges;
static bool dogSpace;
static Vec4 dogPosition;

int spawnEnemy(int type, unsigned short id, float heading, const Vec4 *position)
{
    assert(type == 10 && id == 63 && heading == 0);
    dogPosition = *position;
    ++dogAttempts;
    return dogSpace;
}
static int revivalChanges;
Task *spawnChangeEffect(const Vec4 *position, int frames)
{
    if (frames == ((gameFlags & Timing50Hz) ? 75 : 90)) {
        assert(position->x == actor.position.x && position->z == actor.position.z);
        ++revivalChanges;
        return nullptr;
    }
    assert(position->x == dogPosition.x && position->z == dogPosition.z);
    assert(frames == ((gameFlags & Timing50Hz) ? 25 : 30));
    ++dogChanges;
    return nullptr;
}

static void checkWhistle()
{
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        for (bool success : {true, false}) {
            stageActors = {};
            dogSpace = success;
            int before = dogAttempts;
            WorldItem item = {};
            item.owner = &actor;
            item.category = ItemCodeBase + 24;
            item.action = tossDogWhistle;
            motionResult = 0;
            item.action(&item);
            int delay = hz == 50 ? 16 : 20;
            assert(item.actionTime == delay && item.postAction == updateDogWhistle);
            assert(motionStep.y == -9 && nearValue(item.speed, hz == 50 ? 7.128f : 5.94f));
            for (int i = 0; i < delay; ++i)
                item.postAction(&item);
            assert(!item.actionTime && dogAttempts == before);
            stageActors.dogActive = 1;
            item.postAction(&item);
            assert(dogAttempts == before && !(item.flags & RetireItem));
            stageActors.dogActive = 0;
            item.postAction(&item);
            assert(dogAttempts == before + 1 && dogChanges == dogAttempts);
            assert(bool(stageActors.dogActive) == success);
            assert(stageActors.dogTimer == (success ? hz * 40 : 0));
            assert(item.flags & RetireItem);
        }
        WorldItem item = {};
        item.owner = &actor;
        item.category = ItemCodeBase + 24;
        motionResult = ItemHitFloor;
        tossDogWhistle(&item);
        assert(item.action == landDogWhistle);
        motionResult = 0;
        item.action(&item);
        assert(item.timer == 1 && motionStep.y == -2);
        assert(nearValue(item.speed, hz == 50 ? 2.34f : 1.94f));
        motionResult = ItemHitFloor;
        item.action(&item);
        item.action(&item);
        assert(item.phase == 2 && item.postAction == updateDogWhistle);
        item.action(&item);
        assert(item.phase == 3 && item.postAction == emptyTask && (item.flags & ItemRegistered));
        unregisterWorldItem(&item);
    }
    motionResult = gameFlags = 0;
    stageActors = {};
}

static void checkCaltropPiece()
{
    for (int mode : {0, 1, 2, 5, 8, 9}) {
        for (int slot = 0; slot < 4; ++slot) {
            WorldItem item = {};
            item.category = ItemCodeBase + 8;
            item.part = slot;
            item.scatterMode = mode;
            item.owner = &actor;
            item.action = scatterCaltrop;
            int before = sounds;
            motionResult = 0;
            item.action(&item);
            assert(motionStep.y == (mode == 5 ? -10 : 0));
            assert(nearValue(item.speed, mode == 9 ? 0 : slot ? 4.94f : 1.44f));
            if (mode == 1 || mode == 2)
                assert(nearValue(motionStart.x, mode == 1 ? -20 : 20));
            for (int i = 0; i < 12; ++i) {
                assert(sounds == before);
                item.action(&item);
            }
            assert(item.phase == 2 && sounds == before + (slot == 0));
            if (!slot)
                assert(lastSound == 36);
            motionResult = ItemHitWall;
            item.action(&item);
            assert(item.action == bounceCaltrop);
            motionResult = ItemHitFloor;
            item.action(&item);
            assert(item.action == landCaltrop);
            for (int step = 0; step < 3; ++step)
                item.action(&item);
            assert(item.phase == 2 && item.settledCount == 1 && item.damage == 3);
            assert(item.damageFlags == 0x50000 && item.shape == 2);
            item.floorTimer = 20;
            item.flags |= ItemOnSpecialFloor;
            itemManager->floorChecked = 0;
            motionResult = 0;
            item.action(&item);
            assert(item.action == scatterCaltrop && item.spawnMode == 9 && item.scatterMode == mode);
        }
    }
}

static void checkCaltrops()
{
    checkCaltropPiece();
    for (int network : {0, 1}) {
        roll = 1 + network;
        online = network;
        auto group = createCaltropGroup(&actor, &actor.lighting, 0);
        assert(group && itemManager->count == 1 && group->flags == KeepItem);
        for (int frame = 1; frame <= 7; ++frame) {
            tick();
            assert(group->phase == frame && group->nextPart == (frame+1)/2);
            assert(itemManager->count == group->nextPart + 1 - network);
        }
        tick();
        assert(group->phase == 7 && bool(group->parts[0]) == !network);
        for (int i = network; i < 4; ++i) {
            auto part = (WorldItem *)group->parts[i];
            assert(part && part->compound == group && part->part == i && !part->settledCount);
            assert(nearValue(part->scatterAngle, network ? -0.34906587f : 0.34906587f));
        }
        motionResult = ItemHitFloor;
        group->released = 1;
        tick();
        assert(group->phase == 9 && group->expected == 4-network);
        for (int frame = 0; frame < 3; ++frame)
            tick();
        assert(group->phase == 9 && !actorBodyCount);
        for (int i = network; i < 4; ++i) {
            assert(((WorldItem *)group->parts[i])->settledCount == 1);
            group->parts[i]->position = {float(i*6), float(i), float(i*8), 1};
        }
        tick();
        assert(group->phase == 11 && actorBodyCount == 1 && actorBodies[0] == group);
        assert(group->height == network - 13 && group->position.y == 3);
        assert(group->radius == (3-network)*5 && group->position.x == (3+network)*3);
        auto part = (WorldItem *)group->parts[3];
        retireWorldItem(part);
        tick();
        assert(!group->parts[3]);
        tick();
        assert(group->phase == 10);
        tick();
        assert(group->phase == 11 && actorBodyCount == 1 && group->expected == 3-network);
        assert(group->radius == (2-network)*5 && group->position.y == 2);
        for (int i = network; i < 3; ++i)
            retireWorldItem((WorldItem *)group->parts[i]);
        tick();
        tick();
        assert(!itemManager->count && !actorBodyCount);
    }
    online = 0;
    motionResult = 0;
    auto group = createCaltropGroup(&actor, &actor.lighting, 0);
    Task *filler[63];
    for (auto &task : filler) {
        task = allocateWorldItem(emptyTask, emptyTask, KeepItem);
        assert(task);
    }
    assert(!createCaltropGroup(&actor, &actor.lighting, 0));
    group->released = 1;
    for (int frame = 0; frame < 12; ++frame)
        tick();
    assert(group->phase == 9 && group->expected == 4 && !group->parts[0]);
    for (auto task : filler)
        releaseWorldItem(task);
    stageSignals = EndStage;
    group->update(group);
    stageSignals = 0;
    assert(!itemManager->count);
}
