// Shared with the item scheduler fixture. The geometric solver is
// exercised independently by item_motion.cpp.
static int scrollShakes;
static int motionResult, motions, fuses, smoke, blasts, shakes, gusts, noises;
static float motionRadius;
static Vec4 motionStart, motionStep, explosionPoint;
static CollisionBody *contacts[3];

int moveWorldItem(WorldItem *item, const Vec4 *step, Vec4 *out, Vec4 *normal,
                  float offset, short *flags)
{
    assert((item->category == ItemCodeBase + 54 || flags == &item->lowFlags) && (offset == 10 || offset == 0 || offset == 100));
    ++motions;
    motionStart = item->position;
    motionRadius = item->radius;
    motionStep = *step;
    addVector(out, &item->position, step);
    out->w = 1;
    if (motionResult & ItemHitWall)
        *normal = {1, 0, 0, 0};
    return motionResult;
}
CollisionBody *contactPlayerOne(CollisionBody *, short *) { return contacts[0]; }
CollisionBody *contactPlayerTwo(CollisionBody *, short *) { return contacts[1]; }
CollisionBody *findOtherContact(CollisionBody *, short *) { return contacts[2]; }

Task *createFuse(ModelLighting *, Vec4 *) { ++fuses; return nullptr; }
void createSmokeBall(ModelLighting *, Vec4 *) { ++smoke; }
void createGust(const Vec4 *, float strength, float radius, float step)
{
    assert(strength == 15 && radius == 100 && step == 13);
    ++gusts;
}
void shakeCamera(int player, int index, int type, const Vec4 *)
{
    if (player == -1 && index == 1 && !type) {
        ++scrollShakes;
        return;
    }
    assert(player == -1 && index == 2 && !type);
    ++shakes;
}
void startExplosion(Vec4 *point)
{
    explosionPoint = *point;
    ++blasts;
}
void recordNoise(const Vec4 *, float limit)
{
    assert(limit == 6250000 || limit == 1000000);
    ++noises;
}

static bool nearValue(float a, float b) { return absoluteValue(a-b) < 0.0001f; }

static void checkHolding()
{
    WorldItem item = {};
    actor.action = 80;
    actor.lighting.modelId = 47;
    item.category = ItemCodeBase + 5;
    item.joint = 7;
    giveWorldItem(&item, &actor, &actor.lighting);
    assert(item.action == holdWorldItem && item.owner == &actor && item.ownerAction == 80);
    item.action(&item);
    assert(item.phase == 1 && item.lighting.parentJoint == 11 && (item.flags & ItemAttached));
    item.action(&item);
    assert(item.phase == 1 && !itemOwnerMovedOn(&item));
    actor.action = 81;
    item.action(&item);
    assert(!item.phase && item.action == updateDroppedItem && !(item.flags & ItemAttached));

    actor.lighting.modelId = 43;
    for (int id : {0, 3, 7, 8, 9, 12, 17, 23, 26, 27, 30}) {
        item = {};
        item.category = ItemCodeBase + id;
        item.spawnMode = id == 9 ? 11 : 0;
        item.joint = 7;
        item.variant = 2;
        giveWorldItem(&item, &actor, &actor.lighting);
        item.action(&item);
        assert(item.lighting.parent == &actor.lighting);
        assert(item.lighting.parentJoint == (id == 26 ? 5 : 7));
        if (id == 27 || id == 23) {
            assert(nearValue(item.lighting.rotation.y, -1.1780972f));
            assert(item.lighting.position.z == (id == 27 ? -10 : 0));
        }
        if (id == 9) {
            assert(fuses == 1 && (item.flags & ItemHasFuse) && item.phase == 7);
            item.action(&item);
            assert(lastSound == 7 && item.position.x == 11);
        }
        ++actor.action;
        item.action(&item);
        bool retired = id == 0 || id == 3 || id == 8 || id == 23 || id == 26 || id == 27;
        assert(bool(item.flags & RetireItem) == retired);
        assert((item.action == updateDroppedItem) != retired);
    }
    item = {};
    for (int toss = 0; toss <= 1; ++toss) {
        reserveWorldItem(&item, &actor, &actor.lighting, toss);
        assert(item.flags & ItemReserved);
        item.action(&item);
        assert(item.flags & ItemReserved);
        ++actor.action;
        item.action(&item);
        assert(!(item.flags & ItemReserved));
        assert(item.action == (toss ? tossBaitAside : updatePlacedItem));
    }
    item.flags |= ItemReserved;
    discardBait(&item, &actor, &actor.lighting);
    assert(!(item.flags & ItemReserved) && item.action == tossBaitAside);
}

static void checkFlight()
{
    actor.lighting.position = {11, 0, 13, 1};
    actor.rotation.y = 0;
    for (int hz : {60, 50}) {
        WorldItem item = {};
        gameFlags = hz == 50 ? Timing50Hz : 0;
        item.category = ItemCodeBase + 51;
        item.owner = &actor;
        item.position = {21, 14, 23, 1};
        setItemAction(&item, throwWorldItem);
        motionResult = 0;
        float speed = hz == 50 ? 14.4f : 12;
        item.action(&item);
        assert(item.phase == 1 && (item.flags & ItemInFlight));
        assert(motionStart.x == 11 && motionStart.z == 13 && motionStep.y == -2);
        assert(nearValue(motionStep.x, 10 + item.velocity.x * speed));
        assert(nearValue(motionStep.z, 10 + item.velocity.z * speed));
        assert(nearValue(item.lighting.rotation.y, 1.5707964f));
        float next = speed - (hz == 50 ? 0.072f : 0.06f);
        assert(nearValue(item.speed, next) && item.displacement.y == -1.5f);
        auto position = item.position;
        motionResult = ItemHitCeiling;
        item.action(&item);
        assert(motionStart.x == position.x && motionStart.z == position.z);
        assert(nearValue(motionStep.x, next * item.velocity.x));
        assert(!item.displacement.y && item.action == bounceWorldItem);
        item.surfaceNormal = {1, 0, 0, 0};
        motionResult = ItemHitFloor;
        item.action(&item);
        assert(item.action == settleWorldItem);
        item.action(&item);
        assert(item.radius == 30 && item.height == -20 && item.shadow.center.y == item.lighting.position.y + 8);
        assert(item.flags & ActiveItem);
        unregisterWorldItem(&item);
    }
    gameFlags = 0;
    motionResult = 0;
}

static void checkSupport()
{
    WorldItem a = {}, b = {};
    a.flags = b.flags = ActiveItem | ItemOnSpecialFloor;
    a.owner = b.owner = &actor;
    setItemAction(&a, updatePlacedItem);
    setItemAction(&b, updatePlacedItem);
    int before = motions;
    for (int i = 0; i < 20; ++i) {
        a.action(&a);
        b.action(&b);
    }
    assert(motions == before && a.floorTimer == 20 && b.floorTimer == 20);
    motionResult = ItemHitFloor;
    a.action(&a);
    b.action(&b);
    assert(motions == before + 1 && !a.floorTimer && b.floorTimer == 20);
    assert(motionStep.y == 40 && itemManager->floorChecked);
    tick();
    assert(!itemManager->floorChecked);
    motionResult = 0;
    b.action(&b);
    assert(b.action == throwWorldItem && b.spawnMode == 9 && !(b.flags & ActiveItem));
    b.action(&b);
    assert(!b.speed && b.displacement.y == 1.5f);
}

static void checkDropped()
{
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        for (int mode : {0, 5, 7}) {
            WorldItem item = {};
            item.owner = &actor;
            item.category = ItemCodeBase + 12;
            item.spawnMode = mode;
            item.flags = ItemReserved;
            item.action = updateDroppedItem;
            item.action(&item);
            float scale = hz == 50 ? 1.2f : 1;
            float speed = mode == 0 ? 4 : mode == 5 ? 3 : 6;
            float rise = mode == 0 ? -9 : mode == 5 ? -8 : -10;
            assert(nearValue(motionStep.y, rise * scale));
            assert(nearValue(item.position.z, -speed * scale));
            assert(!(item.flags & ItemReserved) && item.postAction == spinDroppedItem);
            assert(noticeableItemCount == 1 && item.flags & ItemNoticeable);
            stopItemNotice(&item);
            assert(!noticeableItemCount);
        }
    }
    gameFlags = 0;
    WorldItem item = {};
    item.category = ItemCodeBase + 9;
    item.owner = &actor;
    item.spawnMode = 5;
    item.action = updateDroppedItem;
    motionResult = ItemHitFloor;
    roll = 6;
    item.action(&item);
    assert(item.action == bounceDroppedItem && item.timer == 3);
    for (int i = 0; i < 3; ++i) {
        item.action(&item);
        assert(item.timer == 2-i && !item.phase && item.action == bounceDroppedItem);
    }
    item.action(&item);
    assert(item.phase == 2 && (item.flags & ItemRegistered));
    unregisterWorldItem(&item);
    motionResult = 0;
}

static void checkTimedItems()
{
    WorldItem item = {};
    CollisionBody first = {}, second = {}, other = {};
    item.owner = &actor;
    item.source = &actor;
    item.flags = IgnoreItemOwner;
    item.contactType = 1;
    assert(!itemContactSource(&item));
    item.source = &other;
    assert(itemContactSource(&item) == &other);
    item.contactType = 0;
    contacts[2] = &other;
    contacts[1] = &second;
    assert(itemContactSource(&item) == &other);
    gameFlags = SplitScreen;
    assert(itemContactSource(&item) == &second);
    contacts[0] = &first;
    item.speed = 10;
    item.velocity.z = 1;
    assert(deflectItem(&item) && item.hitBody == &first);
    assert(!deflectItem(&item) && item.timer == 2 && item.speed == 7);
    assert(!(item.flags & IgnoreItemOwner) && item.velocity.z == -1);
    contacts[0] = contacts[1] = contacts[2] = nullptr;
    assert(nearValue(itemRebound(-2), -10.92f) && itemRebound(0) == 1.6f);

    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        item = {};
        item.category = ItemCodeBase + 11;
        int before = smoke;
        int start = hz == 50 ? 14 : 17;
        for (int i = 1; i <= hz * 5 + 16; ++i) {
            updateSmokeBomb(&item);
            assert(smoke == before + (i >= start));
            assert(item.phase == (i == hz * 5 + 16 ? 3 : 0));
        }
        assert(item.damageFlags == 0x8f0020 && item.radius == 100 && item.height == -200);
        unregisterWorldItem(&item);
        item = {};
        item.category = ItemCodeBase + 9;
        item.lighting.position.x = 19;
        roll = 1;
        startGrenadeTimer(&item);
        int duration = hz == 50 ? 360 : 300;
        assert(item.actionTime == duration);
        for (int i = 0; i <= duration; ++i)
            item.postAction(&item);
        assert(!item.action && item.actionTime == -1);
        item.postAction(&item);
        assert(item.action == explodeGrenade && item.postAction == emptyTask);
        int ticks = (hz == 50 ? 8 : 10) + 2;
        before = blasts;
        for (int i = 1; i <= ticks * 2; ++i) {
            item.action(&item);
            assert(bool(item.flags & RetireItem) == (i == ticks * 2));
        }
        assert(explosionPoint.x == 19 && blasts == before + 1 && item.damage == 50);
        assert(item.radius == 20 + 15*ticks && item.position.y == 10*ticks);
        unregisterWorldItem(&item);
        item = {};
        roll = 0;
        startGrenadeTimer(&item);
        item.actionTime = -1;
        item.postAction(&item);
        assert(!item.action && item.phase == 1 && (item.flags & ActiveItem));
        item.source = &other;
        item.contactType = 1;
        startGrenadeTimer(&item);
        item.postAction(&item);
        assert(item.action == explodeGrenade && item.postAction == emptyTask);
        unregisterWorldItem(&item);
    }
    gameFlags = 0;
}

static void checkPinwheelTriggering()
{
    WorldItem item = {};
    item.owner = &actor;
    item.category = ItemCodeBase + 30;
    item.flags = ItemReserved;
    actor.pressedButtons = RightThumb | ButtonA;
    checkPinwheelTrigger(&item);
    assert(!item.action);
    item.flags = ItemReserved | ActiveItem;
    actor.stateFlags = 0x80;
    checkPinwheelTrigger(&item);
    assert(!item.action);
    actor.stateFlags = 0;
    active = false;
    checkPinwheelTrigger(&item);
    assert(!item.action && (actor.pressedButtons & RightThumb));
    active = true;
    checkPinwheelTrigger(&item);
    assert(item.action == explodePinwheel && actor.pressedButtons == ButtonA);
    item.surfaceNormal = {1, 0, 0, 0};
    item.lighting.position.x = 15;
    item.action(&item);
    assert(item.position.x == 25 && item.phase == 1);
    item.action(&item);
    assert(item.position.x == 155 && item.position.y == 8 && item.damage == 45);
    for (int i = 0; i < 30 && !(item.flags & RetireItem); ++i)
        item.action(&item);
    assert(item.flags & RetireItem);
    unregisterWorldItem(&item);
    assert(blasts == 3 && gusts == blasts && shakes == blasts && noises == blasts);
}

#include "item_bombs.cpp"
#include "item_scatter.cpp"
#include "item_placement.cpp"
#include "item_devices.cpp"
#include "item_projectile.cpp"
#include "item_hook.cpp"
#include "item_grapple.cpp"
#include "stage_pickups.cpp"
#include "item_effect_contacts.cpp"
#include "item_use.cpp"

static void checkBehavior()
{
    startItemManager();
    checkHolding();
    checkFlight();
    checkSupport();
    checkDropped();
    checkTimedItems();
    checkPinwheelTriggering();
    checkHitSources();
    checkFlashTargets();
    checkBombArcs();
    checkBait();
    checkWhistle();
    checkCaltrops();
    checkTerrainContact();
    checkPlacements();
    checkPickups();
    checkDevices();
    checkTransformations();
    checkPotions();
    checkAimModes();
    checkProjectileFlight();
    checkFlightLimits();
    checkPinwheelFlight();
    checkRevival();
    checkSpreadShots();
    checkItemHooks();
    checkGrappleTarget();
    checkGrappleMotion();
    checkAimMarker();
    checkStagePickups();
    checkItemEffectContacts();
    checkItemUse();
    assert(!actorBodyCount);
    finish();
}
