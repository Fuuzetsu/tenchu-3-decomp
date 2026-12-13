#include "player_camera.h"
#include "stage_collision.h"

static int impactLights;
void createItemLight(Vec4 *) { ++impactLights; }

static bool dartHit;
static int projectileTraces;
static int revivalWalls, revivalProbes;
static unsigned revivalFloor;
int collectStageHits(CollisionBody *body, const Vec4 *step, CollisionResult *hit, unsigned mask,
                     unsigned flags, StageHit *hits, int capacity, int *count)
{
    if (mask == 0x860080) {
        assert(body == &actor && !flags && capacity == 16 && step->y == 240);
        ++revivalProbes;
        hit->count = revivalFloor != 0;
        hit->face.flags = revivalFloor;
        hit->point.y = 10;
        static StageTriangle walls[2];
        for (int i = 0; i < revivalWalls; ++i) {
            walls[i].b = {0, 0, 1, 0};
            walls[i].c = {0, i ? -1.0f : 1.0f, 0, 0};
            *(unsigned *)&walls[i].a.w = 0x840000;
            hits[i].triangle = &walls[i];
            hits[i].distance = 7;
        }
        *count = revivalWalls;
        return hit->count || *count;
    }
    assert(mask == 0x60000 && !flags && capacity == 16);
    assert(body->category == ItemCodeBase + 7 || body->category == ItemCodeBase + 23 ||
           body->category == ItemCodeBase + 27);
    ++projectileTraces;
    *count = 0;
    if (dartHit) {
        hit->count = 1;
        hit->point = {1, -10, 20, 1};
    }
    return dartHit;
}

static void checkPotions()
{
    actor = {};
    actor.lighting.position = {11, 0, 6, 1};
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        for (int id : {3, 4}) {
            WorldItem item = {};
            item.category = ItemCodeBase + id;
            item.owner = &actor;
            item.position = {12, -50, 14, 1};
            if (id == 3)
                item.flags = ItemConsumed;
            setItemAction(&item, tossPotion);
            motionResult = 0;
            item.action(&item);
            assert(item.phase == 1 && motionStart.x == 11 && motionStart.z == 6);
            assert(motionStep.y == 8 && item.displacement.y == 8.5f);
            assert(item.speed == (hz == 50 ? 8.4f : 7));
            motionResult = ItemHitFloor;
            item.action(&item);
            assert(!item.phase && item.action == landPotion);
            item.rotation.y = 0.5f;
            for (int n = 1; n <= 3; ++n) {
                item.action(&item);
                assert(!item.phase && item.action == landPotion && item.timer == n);
                assert(motionStep.x == motionStep.z && motionStep.x < 0 && motionStep.y < 0);
            }
            float y = item.position.y;
            item.action(&item);
            assert(item.phase == 2 && item.position.y == y-2 && !item.lighting.rotation.x);
            item.action(&item);
            if (id == 3) {
                assert(item.phase == 3 && !(item.flags & ActiveItem));
                while (item.actionTime < 40)
                    item.action(&item);
                assert(!(item.flags & RetireItem));
                item.action(&item);
                assert((item.flags & RetireItem) && !actorBodyCount);
            } else {
                assert(item.phase == 4 && (item.flags & ActiveItem) && actorBodyCount == 1);
                unregisterWorldItem(&item);
                setItemAction(&item, tossPotion);
                motionResult = ItemHitCeiling;
                item.action(&item);
                assert(item.action == bounceWorldItem && !item.displacement.y);
            }
        }
    }
    gameFlags = 0;
}

static void checkAimModes()
{
    WorldItem item = {};
    Actor owner = {};
    Vec4 target;
    item.owner = &owner;
    owner.playerIndex = 2;
    owner.enemyTarget = &actor;
    owner.statusFlags = 0x40;
    aimProjectile(&item, &target, 10);
    assert(nearValue(target.x, 600) && nearValue(target.y, 800));
    assert(nearValue(item.displacement.x, 9) && nearValue(item.displacement.y, 12));
    aimDart(&item, &target);
    assert(target.x == 3000 && target.y == 4000 && nearValue(item.displacement.x, 21.6f));

    PlayerCamera view = {};
    view.flags = LockView;
    playerCameras[0] = &view;
    owner.playerIndex = 0;
    owner.cameraSlot = &primaryCamera;
    primaryCamera->eye = {0, -10, 0, 1};
    primaryCamera->target = {0, 0, 0, 1};
    floorHeight = 2000;
    placementFloor.count = 1;
    placementFloor.point = {6, 0, 8, 1};
    aimProjectile(&item, &target, 20);
    assert(target.x == 6 && target.z == 8 && nearValue(item.displacement.x, 18));
    aimDart(&item, &target);
    assert(nearValue(target.x, 600) && nearValue(target.z, 800));
    playerCameras[0] = nullptr;
    primaryCamera->eye = {};
    placementFloor.count = 0;
}

static void checkProjectileFlight()
{
    actor = {};
    actor.category = 3;
    actor.lighting.position = {5, -10, 10, 1};
    active = true;
    floorHeight = 1000;
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        for (int id : {5, 6, 7, 25}) {
            WorldItem item = {};
            item.owner = &actor;
            item.category = ItemCodeBase + id;
            item.lighting.position = item.position = {8, -10, 12, 1};
            item.lighting.transform = identity;
            auto callbacks = itemDefinitions[id].actions;
            setItemAction(&item, callbacks[ItemReleased]);
            motionResult = 0;
            layout = hz == 60;
            dartHit = false;
            int oldLights = impactLights;
            resetEffectQueue();
            item.action(&item);
            assert(item.phase == 1 && (item.flags & ItemInRing) && (item.flags & IgnoreItemOwner));
            assert(item.flags & ItemInFlight);
            assert(item.damage == (id == 5 ? 12 : id == 6 ? 10 : id == 7 ? 1 : 0));
            assert(actorBodyCount == 1 && !effectCount[0]);
            assert(item.alternate == (id == 7 ? redrawDart : redrawSpinningItem));
            auto &trail = itemManager->trails[item.alternateRingIndex];
            assert(trail.frame == 1 && trail.edge[0].x == -2 && trail.startColor.w == 128);
            float scale = 1;
            if (id == 5 || id == 25)
                scale -= (hz == 50 ? 0.00006f : 0.00005f) * (id == 25 ? 2 : 1);
            assert(nearValue(item.travelScale, scale));
            if (id == 7) {
                assert(item.position.z == -12 && item.displacement.z == -24);
                dartHit = true;
            } else {
                assert(motionStart.x == 5 && motionStart.z == 10 && motionStep.x == 3);
                assert(nearValue(motionStep.z, item.displacement.z + 2));
                float speed = hz == 50 ? 28.8f : 24;
                assert(nearValue(item.displacement.z, -8 * speed / squareRoot(65) * scale * scale));
                if (id == 5)
                    assert((item.lighting.rotation.z < 0) == (layout != 0));
                motionResult = ItemHitWall;
            }
            item.action(&item);
            assert(trail.frame == 2 && effectCount[0] == 1);
            if (id == 7) {
                assert(item.action == hitDart && item.position.z == 20);
                item.action(&item);
                assert((item.flags & RetireItem) && impactLights == oldLights+1);
                unregisterWorldItem(&item);
                untrackWorldItem(&item, item.alternateRingIndex);
                continue;
            }
            assert(item.action == callbacks[ItemObstacle] && !item.phase);
            motionResult = ItemHitFloor;
            item.action(&item);
            assert(item.action == callbacks[ItemGround]);
            assert(nearValue(motionStep.x, hz == 50 ? 2.4f : 2));
            assert(nearValue(motionStep.y, hz == 50 && id != 5 ? 14.4f : 12));
            assert(impactLights == oldLights + (id != 25));
            assert(nearValue(item.lighting.position.y, item.position.y - 10));
            item.action(&item);
            assert(actorBodyCount == 1 && item.alternate == drawWorldItem && !(item.flags & ItemInRing));
            assert(item.flags & ActiveItem);
            assert(nearValue(item.shadow.center.y, item.position.y - 2));
            if (id == 25) {
                assert((item.flags & ItemNoticeable) && !(item.flags & ItemRegistered));
                assert(noticeableItemCount == 1 && noticeableItems[0] == &item);
                stopItemNotice(&item);
            } else {
                assert(item.flags & ItemRegistered);
                unregisterWorldItem(&item);
            }
            assert(!actorBodyCount && !noticeableItemCount);
        }
    }
    WorldItem magazine = {};
    magazine.source = &actor;
    magazine.contactType = 1;
    magazine.surfaceNormal = {1, -1, 0, 0};
    assert(checkMagazineContact(&magazine) && magazine.action == bounceMagazine);
    assert(magazine.surfaceNormal.x == -1 && magazine.surfaceNormal.y == 1);
    gameFlags = 0;
}

static int muzzleEffects;
void createGunFire(ModelLighting *model, Vec4 *direction)
{
    assert(model == &actor.lighting && direction->z == -1);
    ++muzzleEffects;
}

static void checkFlightLimits()
{
    actor = {};
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        WorldItem shot = {};
        shot.owner = &actor;
        shot.category = ItemCodeBase + 26;
        shot.position.z = 5;
        motionResult = ItemHitWall;
        int before = motions, effects = muzzleEffects;
        fireBambooGun(&shot);
        float speed = hz == 50 ? 72 : 60;
        assert(muzzleEffects == effects + 1 && shot.phase == 1 && shot.alternate == emptyTask);
        assert(!shot.travelDistance && motionStep.z == 5-speed && shot.damage == 120);
        int frames = hz == 50 ? 7 : 9;
        for (int i = 0; i < frames; ++i) {
            fireBambooGun(&shot);
            assert(shot.travelDistance == speed*(i+1) && motionStep.z == -speed);
        }
        assert(shot.phase == 2 && !(shot.flags & RetireItem));
        fireBambooGun(&shot);
        assert((shot.flags & RetireItem) && motions == before + frames + 1);
        unregisterWorldItem(&shot);

        motionResult = 0;
        for (int id : {5, 6, 25}) {
            WorldItem item = {};
            item.owner = &actor;
            item.category = ItemCodeBase + id;
            item.phase = 1;
            item.arcFrames = 5;
            item.arcAngle = 3.0f;
            item.verticalDrift = 100.0f;
            item.travelScale = 1.0f;
            item.flags = ItemInFlight;
            item.displacement = {0, 1, -2, 0};
            auto callback = itemDefinitions[id].actions[ItemReleased];
            callback(&item);
            assert(item.phase == 2 && motionStep.y == (hz == 50 ? 35 : 45));
            item.travelScale = 0.00001f;
            callback(&item);
            assert(!item.travelScale && !motionStep.z);
        }
    }
    gameFlags = 0;
}

static void checkPinwheelFlight()
{
    actor = {};
    active = true;
    pinTarget.category = 100;
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        WorldItem wheel = {};
        JointPose root = {};
        wheel.lighting.joints = &root;
        wheel.lighting.transform = identity;
        wheel.owner = &actor;
        wheel.category = ItemCodeBase + 30;
        wheel.position = {1, -10, 200, 1};
        motionResult = 0;
        setItemAction(&wheel, launchPinwheel);
        wheel.action(&wheel);
        assert(wheel.phase == 1 && wheel.postAction == checkPinwheelTrigger);
        assert(nearValue(wheel.speed, (hz == 50 ? 28.8f : 24) - 0.06f));
        assert(!wheel.gravity && actorBodyCount == 1);
        wheel.source = &actor;
        wheel.action(&wheel);
        assert(!wheel.hitBody && wheel.gravity == 0.008f);
        wheel.source = &pinTarget;
        pinTarget.lighting.renderFlags = 0;
        pinTarget.lighting.jointCount = 8;
        assert(!attachPinwheel(&wheel));
        pinTarget.lighting.jointCount = 12;
        pinJoints[8] = pinJoints[9] = {200, 0, 0, 1};
        pinJoints[10] = pinJoints[11] = wheel.position;
        float gap = hz == 50 ? 21 : 20;
        pinJoints[10].x -= gap;
        pinJoints[11].x -= gap;
        wheel.contactType = 1;
        assert(!attachPinwheel(&wheel));
        wheel.contactType = 0;
        wheel.action(&wheel);
        assert(wheel.action == landPinwheel && wheel.hitBody == &pinTarget && !actorBodyCount);
        assert((wheel.flags & ItemAttached) && (wheel.flags & NoItemShadow));
        assert(wheel.lighting.parentJoint == 10 && wheel.lighting.parent == &pinTarget.lighting);
        float offset = gap * (gap > 20 ? 0.35f : 0.7f);
        assert(nearValue(wheel.lighting.position.x, offset));
        assert(nearValue(root.current.rows[3].x, offset) && nearValue(root.current.rows[1].y, 0.5f));
        pinJoints[10].x += 20;
        int oldBindings = bindings;
        wheel.action(&wheel);
        assert(wheel.position.x == pinJoints[10].x && bindings == oldBindings + 1);
        assert(nearValue(wheel.lighting.transform.rows[3].x, pinJoints[10].x + offset));
        pinTarget.lighting.renderFlags = 0x400;
        wheel.action(&wheel);
        assert(wheel.flags & RetireItem);
    }
    gameFlags = 0;
    for (int result : {ItemHitFloor, ItemHitWall}) {
        WorldItem wheel = {};
        wheel.category = ItemCodeBase + 30;
        wheel.flags = ItemOnSpecialWall;
        wheel.owner = &actor;
        wheel.position = {0, -50, 0, 1};
        motionResult = result;
        movePinwheel(&wheel);
        if (result == ItemHitWall) {
            assert(wheel.action == bouncePinwheel);
            motionResult = 0;
            wheel.action(&wheel);
            assert(wheel.phase == 1 && !wheel.gravity && !wheel.speed);
            wheel.action(&wheel);
            assert(wheel.gravity == 0.008f && wheel.displacement.y == 0.008f);
            wheel.flags &= ~ItemOnSpecialWall;
            motionResult = ItemHitWall;
            movePinwheel(&wheel);
        }
        assert(wheel.action == landPinwheel && actorBodyCount == 1);
        assert(wheel.height == -10 && wheel.position.y == wheel.lighting.position.y);
        wheel.lighting.rotation.x = 0;
        wheel.action(&wheel);
        assert(nearValue(wheel.lighting.rotation.x, 1.0471976f));
        unregisterWorldItem(&wheel);
    }
}

static void checkSpreadShots()
{
    actor = {};
    actor.action = 90;
    int original = itemManager->count;
    assert(!original);
    for (int id : {23, 27}) {
        gameFlags = id == 27 ? Timing50Hz : 0;
        actor.actionItemCode = ItemCodeBase + id;
        auto *group = createSpreadGroup(&actor, actionItem(&actor));
        assert(group && group->category == 13011 && group->needles == (id == 27));
        WorldItem *shots[8];
        for (int i = 0; i < 8; ++i) {
            group->update(group);
            assert(group->count == i+1 && itemManager->count == i+2);
            auto *part = shots[i] = group->shots[i];
            assert(part->category == actor.actionItemCode && part->variant == i);
            part->update(part);
            part->action(part);
            assert(part->flags & ItemAttached);
        }
        group->update(group);
        assert(group->phase == 1 && itemManager->count == 9);
        group->flags |= ItemTriggered;
        group->update(group);
        assert(itemManager->count == 8);
        for (int i = 0; i < 8; ++i) {
            auto *part = shots[i];
            assert(part->action == throwSpreadShot && !(part->flags & ItemAttached));
            assert(part->traceNext == (i%2 == 0));
            float angle = (3.5f-i) * 0.2617994f;
            assert(nearValue(part->rotation.y, angle));
            assert(nearValue(part->turnStep, -angle / (id == 23 ? 26 : 21.666666f)));
            releaseWorldItem(part);
        }
    }
    auto *pending = createSpreadGroup(&actor, actor.actionItemCode);
    actor.action = 0;
    assert(actionItem(&actor) == 0xffff);
    pending->update(pending);
    assert(!itemManager->count);

    // The original status lookup crosses a WorldItem boundary. Overlay a
    // whole actor for this test so both status values are within storage.
    for (int id : {23, 27}) {
        union {
            WorldItem item;
            Actor status;
        } storage = {};
        WorldItem &piece = storage.item;
        auto *flag = &storage.status.statusFlags;
        assert((unsigned char *)flag >= (unsigned char *)&piece + sizeof(piece));
        *flag = id == 23 ? 0x40 : 0;
        gameFlags = id == 27 ? Timing50Hz : 0;
        piece.owner = &actor;
        piece.category = ItemCodeBase + id;
        piece.turnStep = 0.3f;
        piece.traceNext = 0;
        actor.buttons = id == 27 ? WhiteButton : 0;
        actor.cameraSlot = &primaryCamera;
        primaryCamera->eye = {};
        primaryCamera->target = {0, 3, 4, 1};
        floorHeight = 1000;
        int before = projectileTraces;
        resetEffectQueue();
        dartHit = false;
        throwSpreadShot(&piece);
        assert(piece.phase == 1 && piece.traceNext && actorBodyCount == 1);
        assert(nearValue(piece.speed, id == 23 ? 48 : 38.4f));
        assert(nearValue(piece.position.y, id == 23 ? 2 : 12.8f));
        assert(projectileTraces == before && piece.alternate == redrawSpreadShot);
        throwSpreadShot(&piece);
        assert(piece.phase == 2 && !piece.traceNext && projectileTraces == before+1);
        assert(effectCount[0] == 1 && nearValue(piece.rotation.y, 0.6f));
        assert(nearValue(piece.arcAngle, 0.6f));
        dartHit = true;
        throwSpreadShot(&piece);
        assert(piece.traceNext && projectileTraces == before+1);
        throwSpreadShot(&piece);
        assert(piece.action == hitSpreadShot && projectileTraces == before+2);
        int oldLights = impactLights;
        piece.action(&piece);
        assert((piece.flags & RetireItem) && impactLights == oldLights+1);
        piece.action(&piece);
        assert(impactLights == oldLights+1);
        unregisterWorldItem(&piece);
        untrackWorldItem(&piece, piece.ringIndex);
    }
    gameFlags = 0;
    dartHit = false;
}
