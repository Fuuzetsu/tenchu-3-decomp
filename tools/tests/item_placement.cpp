// Shared with the item scheduler fixture. Supply a map cell and collision
// results, then run the game's projection, placement and inventory logic.
#include "results.h"
#include "stage_maps.h"

Actor *playerActors[2];
MissionStats missionStats[2];
float heightMapSpacing = 10.0f;
static Vec4 cell[4], clearance;
static CollisionResult grappleContact;
static Vec4 grappleTrace;
static bool hasCell, blocked;

int terrainQuadMaterial(const Vec4 *, Vec4 *out, unsigned char *material)
{
    if (!hasCell)
        return 0;
    *material = 7;
    for (int i = 0; i < 4; ++i)
        out[i] = cell[i];
    return 1;
}

static int blockedRevivalLine, revivalLines;
int traceStageLine(CollisionBody *body, const Vec4 *step, CollisionResult *hit, unsigned mask, unsigned flags)
{
    if (mask == 0x860000) {
        assert(!flags && body == &actor);
        hit->count = ++revivalLines == blockedRevivalLine;
        return hit->count;
    }
    if (mask == 0x60000) {
        assert(!flags);
        grappleTrace = *step;
        *hit = grappleContact;
        return hit->count || hit->normalCount;
    }
    assert(mask == 0x40000 && !flags);
    clearance = *step;
    hit->count = blocked;
    return blocked;
}

static void flatCell(float height)
{
    hasCell = true;
    for (int i = 0; i < 4; ++i)
        cell[i] = {float(10 * (i & 1)), height, float(10 * (i >> 1)), 1};
}

static void checkTerrainContact()
{
    Vec4 p = {5, 10, 5, 1}, normal = {1, 2, 3, 4};
    unsigned char material = 0;
    int steep = 1;
    assert(terrainContactHeight(&p, &normal, &steep, &material) == 1);
    assert(!steep && normal.y == 2 && !material);
    flatCell(0);
    cell[1].y = 10;
    cell[2].y = 20;
    cell[3].y = 30;
    assert(terrainContactHeight(&p, &normal, &steep, &material) == 15);
    assert(!steep && normal.y == 2 && material == 7);
    p.x = -100;
    assert(terrainContactHeight(&p, &normal, &steep, &material) == 0);
    p.x = 100;
    assert(terrainContactHeight(&p, &normal, &steep, &material) == 30);
    for (int corner = 0; corner < 4; ++corner) {
        flatCell(0);
        p = cell[corner];
        cell[corner].y = 100;
        normal = {};
        assert(terrainContactHeight(&p, &normal, &steep, &material) == 100);
        assert(steep && normal.y < 0 && nearValue(dotXYZ(&normal, &normal), 1));
        p.y = -1;
        terrainContactHeight(&p, &normal, &steep, &material);
        assert(!steep);
    }
    for (float spacing : {10.0f, 50.0f}) {
        heightMapSpacing = spacing;
        float threshold = spacing == 10 ? 60 : 86;
        p = {};
        flatCell(0);
        cell[0].y = threshold;
        terrainContactHeight(&p, &normal, &steep, &material);
        assert(!steep);
        ++cell[0].y;
        terrainContactHeight(&p, &normal, &steep, &material);
        assert(steep);
    }
    heightMapSpacing = 10;
}

static void checkPlacements()
{
    actor = {};
    actor.position = {2, 3, 4, 1};
    actor.radius = 20;
    WorldItem item = {};
    item.owner = &actor;
    item.actionTime = 99;
    flatCell(50);
    assert(tryPlaceItem(&item) == 2 && !item.actionTime);
    assert(clearance.x == 0 && clearance.z == -60 && clearance.y == 0);
    assert(item.position.x == 2 && item.position.y == 50 && item.position.z == -36);
    assert(item.lighting.position.y == 50);
    placementFloor.count = 1;
    placementFloor.face.flags = 0x420000;
    placementFloor.point.y = 3;
    assert(tryPlaceItem(&item) == 2 && item.position.y == 3 && (item.flags & ItemOnSpecialFloor));
    placementFloor.point.y = 70;
    assert(tryPlaceItem(&item) == 2 && item.position.y == 50);
    placementFloor.face.flags = 0x40000;
    placementFloor.point.y = 0;
    assert(tryPlaceItem(&item) == 1);
    placementFloor = {};
    flatCell(1000);
    assert(tryPlaceItem(&item) == 1);
    flatCell(-110);
    assert(tryPlaceItem(&item) == 1);
    flatCell(10);
    item.position = {};
    Vec4 point = {49, 0, 0, 1};
    assert(itemBlastDamage(&point, 0, &item) == 50);
    point.x = 50;
    point.z = 10;
    assert(itemBlastDamage(&point, 0, &item) == 30);
    point.x = 100;
    assert(itemBlastDamage(&point, 0, &item) == 20);

    for (int hz : {50, 60}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        for (int id : {10, 13, 41, 42, 50}) {
            actor.bag = {};
            item = {};
            item.category = ItemCodeBase + id;
            item.owner = &actor;
            auto actions = itemDefinitions[id].actions;
            item.action = actions[ItemHeld];
            int before = sounds;
            item.action(&item);
            assert(item.phase == 2);
            item.action(&item);
            assert(item.action == actions[ItemGround] && !item.phase && lastSound == 23 && sounds == before + 1);
            if (id == 13) {
                item.action(&item);
                assert((item.flags & ActiveItem) && (item.flags & ItemRegistered));
                unregisterWorldItem(&item);
            }
            blocked = true;
            setItemAction(&item, actions[ItemHeld]);
            item.action(&item);
            assert(item.phase == 1);
            int delay = hz == 50 ? 10 : 12;
            for (int i = 0; i < delay; ++i)
                item.action(&item);
            assert(!(item.flags & RetireItem));
            item.action(&item);
            if (id == 41 && hz == 50) {
                for (int i = 0; i < 100; ++i)
                    item.action(&item);
                assert(!(item.flags & RetireItem) && !actor.bag.size);
            } else {
                assert(item.flags & RetireItem);
                assert(carriedCount(ItemCodeBase + id, &actor.bag) == 1);
            }
            blocked = false;
        }
    }
    gameFlags = 0;
}

static void checkPickups()
{
    Actor player = {}, second = {}, enemy = {};
    ActorType type = {};
    ActorAction actions[71] = {};
    type.actions = actions;
    player.type = second.type = enemy.type = &type;
    playerActors[0] = &player;
    playerActors[1] = &second;
    player.health = second.health = 5;
    second.playerIndex = 1;
    enemy.playerIndex = 2;
    WorldItem object = {};
    auto prepare = [&](Actor &target, int id) {
        object = {};
        object.category = ItemCodeBase + id;
        object.owner = &actor;
        object.flags = ActiveItem;
        target.contactType = 0;
        target.action = 0;
        target.source = &object;
        target.interactionItem = nullptr;
        target.bag = {};
        target.baitOwner = nullptr;
    };
    for (int id = -1; id <= 60; ++id) {
        prepare(player, id);
        int expected = id < 0 || (id >= 34 && id < 41) ? 3 : 1;
        assert(classifyItemContact(&player, &object) == expected);
    }
    object.category = 11000;
    assert(classifyItemContact(&player, &object) == 2);
    object.category = 20000;
    assert(!classifyItemContact(&player, &object));

    prepare(player, 9);
    object.flags = 0;
    assert(!checkItemContact(&player));
    object.flags = ActiveItem;
    player.health = 0;
    assert(!checkItemContact(&player));
    player.health = 1;
    gameFlags = SplitScreen;
    second.health = 0;
    assert(!checkItemContact(&player));
    gameFlags = 0;
    second.health = 1;
    player.action = 17;
    assert(!checkItemContact(&player));
    player.action = 0;
    player.contactType = 1;
    assert(!checkItemContact(&player));
    player.contactType = 0;
    assert(checkItemContact(&player) == 8);
    assert(player.interactionItem == &object && player.action == 25);
    assert(object.owner == &player && object.action == waitToReplaceItem);
    assert(object.flags & ItemReserved);
    second.source = &object;
    assert(!checkItemContact(&second));
    extraItems[0] = {};
    collectWorldItem(&player, &object);
    assert(carriedCount(10009, &player.bag) == 1 && extraItems[0].slots[0].item == 9);

    for (int id : {32, 33, 47}) {
        prepare(player, id);
        type.character = 100;
        assert(!canPickUpItem(&player, &object));
        int result = checkItemContact(&player);
        assert(result == (id == 33 ? 8 : 0));
        type.character = 0;
        prepare(player, id);
        assert(checkItemContact(&player) == 8);
        assert(object.owner == &player && object.ownerAction == 25 && !object.action);
    }
    for (int id : {56, 57}) {
        prepare(player, id);
        player.bag.size = MaxCarriedTypes;
        type.character = 10;
        assert(canPickUpItem(&player, &object) && checkItemContact(&player) == 8);
        object.variant = 700;
        collectWorldItem(&player, &object);
    }
    assert(player.collectedFunds == 1000 && missionStats[0].collectedFunds == 1000);
    assert(extraItems[0].size == 2 && extraItems[0].slots[1].item == 56);

    for (int split : {0, 1}) {
        gameFlags = split ? SplitScreen : 0;
        prepare(player, 53);
        type.character = 2;
        object.contents = 10005;
        object.quantity = 7;
        assert(canPickUpItem(&player, &object) && checkItemContact(&player) == 8);
        assert(object.contents == (split ? 10005 : 10006));
        collectWorldItem(&player, &object);
        assert(carriedCount(object.contents, &player.bag) == 7);
    }
    gameFlags = 0;
    prepare(player, 53);
    object.contents = 10003;
    addItem(10003, &player.bag, MaxStack);
    assert(!canPickUpItem(&player, &object));
    assert(!checkItemContact(&player) && object.contents == 10003);
    assert(player.bag.pickupTimer == 60 && !player.bag.pickupStatus);
    prepare(player, 50);
    player.bag.size = MaxCarriedTypes;
    extraItems[0] = {};
    assert(!checkItemContact(&player));
    collectWorldItem(&player, &object);
    assert(!carriedCount(10050, &player.bag) && extraItems[0].slots[0].item == 50);
    assert(player.bag.pickupTimer == 60 && player.bag.pickupStatus == 1);
    prepare(player, 45);
    collectWorldItem(&player, &object);
    assert(player.statusFlags & 0x40);

    for (int character = 0; character < 114; ++character) {
        bool refuses = character == 10 || character == 37 || (character >= 76 && character <= 78);
        bool noOwner = (character >= 57 && character <= 59) || character == 61 ||
                       character == 63 || character == 72;
        type.character = character;
        prepare(enemy, 12);
        int result = checkItemContact(&enemy);
        if (refuses)
            assert(!result && !(object.flags & ItemReserved));
        else {
            assert(result == 8 && enemy.action == 70 && object.action == waitToTossBait);
            assert(enemy.baitOwner == (noOwner ? nullptr : &actor));
        }
        prepare(enemy, 9);
        assert(checkItemContact(&enemy) == (refuses || noOwner ? 0 : 8));
    }
    type.character = 0;
    prepare(enemy, 12);
    enemy.combatFlags = 0x8000;
    assert(!checkItemContact(&enemy) && object.action == tossBaitAside);
    enemy.combatFlags = 0;
    for (int model : {43, 54}) {
        prepare(enemy, 12);
        enemy.lighting.modelId = model;
        assert(checkItemContact(&enemy) == 8 && enemy.action == 25);
    }
    for (int id = 0; id < 60; ++id) {
        prepare(enemy, id);
        enemy.interactionItem = &object;
        enemy.alertState = 1;
        alertOnPickup(&enemy);
        bool alert = false;
        for (int known : {5, 6, 9, 11, 13, 15, 17, 19, 20, 22, 24, 26, 27, 29, 30, 59})
            if (known == id)
                alert = true;
        assert(enemy.alertState == (alert ? 2 : 1));
        enemy.alertState = 8;
        alertOnPickup(&enemy);
        assert(enemy.alertState == 8);
    }
    prepare(enemy, 9);
    assert(checkItemContact(&enemy) == 8);
    enemy.alertState = 0;
    enemy.category = 5100;
    collectWorldItem(&enemy, &object);
    assert(!enemy.alertState);
    enemy.category = 5301;
    collectWorldItem(&enemy, &object);
    assert(enemy.alertState == 2);
    playerActors[0] = playerActors[1] = nullptr;
}
