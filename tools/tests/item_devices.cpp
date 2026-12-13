// Item callbacks use the real body list, manager and sound cooldowns.
// Record requests crossing into the independently tested effect tasks.
#include "fireworks.h"

static int powderBursts, trails, bursts;
void createFireBurst(Vec4 *position)
{
    assert(position->z == 14 && position->y > -16 && position->y < -15.95f);
    ++powderBursts;
}
Firework *createFireworkTrail(const Vec4 *position, int duration)
{
    assert(position->y == -50 && duration == 20);
    ++trails;
    return nullptr;
}
Firework *createFirework(int count, const Vec4 *position, const Vec4 *start, const Vec4 *mid,
                         const Vec4 *end, float life, float speed, float size)
{
    assert(position->y == -3210 && !end->w);
    if (!(bursts & 1)) {
        assert(count == 300 && start->x == 128 && mid->y == 128 && end->z == 64);
        assert(life == 80 && speed == 40 && size == 800);
    } else {
        assert(count == 200 && start->z == 148 && mid->x == 148 && end->y == 120);
        assert(life == 100 && speed == 20 && size == 100);
    }
    ++bursts;
    return nullptr;
}

static void checkLaunch(int hz, bool ceiling)
{
    WorldItem item = {};
    item.category = ItemCodeBase + 42;
    item.lighting.position = {12, -50, 120, 1};
    int oldTrails = trails, oldBursts = bursts, oldBlasts = blasts;
    for (int i = 0; i < hz * 3; ++i)
        launchFireworks(&item);
    assert(item.phase == 1 && !item.actionTime && !actorBodyCount && trails == oldTrails);
    launchFireworks(&item);
    assert(item.phase == 2 && actorBodyCount == 1 && item.damage == 40 && lastSound == 76);
    assert(trails == oldTrails + 1 && item.position.y == -170);
    traceHit = ceiling;
    if (ceiling) {
        launchFireworks(&item);
        assert(item.phase == 10 && !item.riseDistance);
        for (int i = 0; i < hz / 6; ++i)
            launchFireworks(&item);
        assert(item.phase == 11 && item.damage == 70 && blasts == oldBlasts+1);
        assert(item.velocity.y == -170 && item.position.y == 10 && bursts == oldBursts);
        launchFireworks(&item);
        assert(item.phase == 20 && actorBodyCount == 1);
        unregisterWorldItem(&item);
    } else {
        for (int i = 0; i < 75; ++i)
            launchFireworks(&item);
        assert(item.phase == 2 && item.riseDistance == 3000);
        launchFireworks(&item);
        assert(item.phase == 3 && item.position.y == -3210);
        launchFireworks(&item);
        assert(item.phase == 20 && bursts == oldBursts + 2 && blasts == oldBlasts && !actorBodyCount);
        assert(item.position.y == -50 && lastSound == 77);
        assert(itemEffectActive() == hz*5 && itemManager->timedSource == &item.position);
        setItemEffect(0, nullptr);
    }
    item.lighting.lightScale.w = 11;
    launchFireworks(&item);
    assert(item.flags & RetireItem);
    traceHit = false;
}

static void checkDevices()
{
    actor.lighting.renderFlags = 0;
    active = 1;
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        checkLaunch(hz, false);
        checkLaunch(hz, true);

        WorldItem mine = {};
        mine.category = ItemCodeBase + 10;
        mine.owner = &actor;
        mine.flags = IgnoreItemOwner;
        mine.source = &actor;
        mine.contactType = 1;
        int oldBlasts = blasts;
        armMine(&mine);
        assert(mine.phase == 1 && mine.damage == 45 && actorBodyCount == 1);
        mine.flags &= ~IgnoreItemOwner;
        armMine(&mine);
        assert(mine.phase == 3 && mine.radius == 25 && blasts == oldBlasts + 1);
        for (int i = 0; i < hz/6; ++i)
            armMine(&mine);
        assert(mine.phase == 4 && mine.radius == 25 + 15*(hz/6));
        for (int i = 0; i < hz/6; ++i)
            armMine(&mine);
        assert(mine.flags & RetireItem);
        unregisterWorldItem(&mine);

        WorldItem box = {};
        box.category = ItemCodeBase + 50;
        box.owner = &actor;
        actor.animation = 157;
        int oldFuses = fuses, oldPowder = powderBursts;
        armPowderBox(&box);
        armPowderBox(&box);
        assert(box.phase == 1 && box.position.y == -22 && fuses == oldFuses);
        actor.animation = 0;
        armPowderBox(&box);
        assert(box.phase == 2 && (box.flags & ItemHasFuse) && fuses == oldFuses+1);
        int frames = 0;
        while (box.phase == 2 && frames < 210) {
            armPowderBox(&box);
            ++frames;
        }
        assert(box.phase == 3 && frames == (hz == 50 ? 167 : 200));
        assert((box.lighting.renderFlags & 0x400) && !(box.flags & ItemHasFuse));
        assert(powderBursts == oldPowder+1 && actorBodyCount == 1);
        for (int i = 0; i <= hz/6; ++i)
            armPowderBox(&box);
        assert(box.phase == 4 && box.radius == 350);
        for (int i = 0; i < hz/3; ++i)
            armPowderBox(&box);
        assert(box.flags & RetireItem);
        unregisterWorldItem(&box);
    }
    gameFlags = 0;
}

static void checkTransformations()
{
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        WorldItem trap = {};
        trap.owner = &actor;
        trap.category = ItemCodeBase + 41;
        trap.lighting.renderFlags = 0x400;
        int oldReleases = releases;
        actor.action = 89;
        openTrap(&trap);
        assert(trap.phase == 1 && trap.damageFlags == 0xa0000 && actorBodyCount == 1);
        trap.trappedActor = &actor;
        trap.flags |= ItemTriggered;
        openTrap(&trap);
        assert(trap.phase == 3 && !actorBodyCount && lastSound == 56);
        openTrap(&trap);
        assert(trap.phase == 5 && (trap.flags & ItemAttached) && meshId == 62);
        assert(trap.lighting.parent == &actor.lighting && trap.lighting.parentJoint == 24);
        assert(releases == oldReleases + 1);
        actor.action = 0;
        openTrap(&trap);
        assert(trap.phase == 6 && !trap.actionTime);
        trap.lighting.lightScale.w = 11.5f;
        openTrap(&trap);
        assert(bool(trap.flags & RetireItem) == (hz == 50));
        actor.lighting.renderFlags = 0x400;
        openTrap(&trap);
        assert((trap.flags & RetireItem) && trap.actionTime == 1);
        actor.lighting.renderFlags = 0;

        WorldItem egg = {};
        egg.category = ItemCodeBase + 46;
        egg.lighting.renderFlags = 0x400;
        egg.lighting.position = {11, -100, 200, 1};
        breakEgg(&egg);
        assert(egg.phase == 1 && egg.position.z == 200);
        for (int i = 0; i < (hz == 50 ? 116 : 140); ++i)
            breakEgg(&egg);
        assert(egg.phase == 3 && !egg.actionTime && meshId == 63 && releases == oldReleases+2);
        assert(egg.lighting.position.y == -100);
        breakEgg(&egg);
        assert(egg.phase == 4 && egg.actionTime == -1);
        egg.lighting.lightScale.w = 11;
        breakEgg(&egg);
        assert((egg.flags & RetireItem) && egg.actionTime == -1);

        for (auto callback : {armMine, openTrap}) {
            WorldItem floating = {};
            floating.flags = ActiveItem | ItemOnSpecialFloor;
            floating.floorTimer = 20;
            motionResult = 0;
            itemManager->floorChecked = 0;
            callback(&floating);
            assert(floating.action == throwWorldItem && !floating.phase && floating.spawnMode == 9);
            assert(!(floating.flags & ActiveItem));
            unregisterWorldItem(&floating);
        }
    }
    gameFlags = 0;
}

static void checkRevival()
{
    actor = {};
    actor.position = {21, -50, 70, 1};
    for (int hz : {60, 50}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        WorldItem item = {};
        item.owner = &actor;
        item.category = ItemCodeBase + 22;
        item.flags = IgnoreItemOwner;
        item.spawnMode = 8;
        item.lighting.lightScale.w = 12;
        setItemAction(&item, useRevivalItem);
        int effects = revivalChanges;
        item.action(&item);
        assert(item.phase == 1 && item.actionTime == hz && !item.spawnMode);
        assert(item.position.y == -50 && !(item.flags & IgnoreItemOwner));
        item.action(&item);
        assert(item.phase == 2 && item.postAction == updateRevivalContact);
        assert(revivalChanges == effects+1 && item.actionTime == hz * 3/2);
        assert(lastSound == 9 && actorBodyCount == 1 && item.radius == 200);
        int steps = motions;
        for (int i = 0; i < hz/4; ++i) {
            item.action(&item);
            assert(item.phase == 2 && motions == steps);
            item.postAction(&item);
        }
        motionResult = ItemHitCeiling;
        item.displacement.y = -1;
        item.action(&item);
        assert(item.action == bounceRevivalItem && (item.flags & ItemConsumed));
        assert(item.displacement.y == -1 && motions == steps+1);
        motionResult = 0;
        item.action(&item);
        assert(item.phase == 1 && !item.speed && item.displacement.y == -0.5f);
        motionResult = ItemHitFloor;
        item.action(&item);
        assert(item.action == landRevivalItem && !item.phase);
        item.action(&item);
        item.action(&item);
        assert(item.phase == 3 && motions == steps+3);
        while (item.actionTime > 0)
            item.postAction(&item);
        assert(actorBodyCount == 1);
        item.postAction(&item);
        assert(!actorBodyCount && !(item.flags & RetireItem));
        item.flags |= ItemTriggered;
        for (int i = 0; i < 3; ++i)
            item.postAction(&item);
        assert(item.postAction == emptyTask && (item.flags & RetireItem));
    }
    gameFlags = 0;
}
