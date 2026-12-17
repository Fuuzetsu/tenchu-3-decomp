#include "defeat.h"

float healthBeforeChange[2], healthAfterChange[2];
static short pileValue[2];

WorldItem *spawnItemVariant(Actor *owner, int id, int mode, short variant)
{
    assert(owner == &first && (id == 56 || id == 57) && mode == 5 && spawned < 2);
    pileValue[spawned] = variant;
    return spawnItem(owner, id, mode);
}

static void defeatDrops()
{
    for (int amount : {99, 100}) {
        reset();
        spawned = 0;
        scattered.released = 0;
        first.bag.selected = -1;
        for (int id : {53, 1, 8, 2, 54})
            first.bag.slots[first.bag.size++] = {(short)id, (unsigned char)(id == 2 ? 2 : 1), 0};
        first.collectedFunds = amount;
        first.funds = 500;
        assert(dropDefeatedInventory(&player));
        assert(!spawned && !player.drops.phase);
        scriptDraws({{2, amount % 2}});
        assert(!dropDefeatedInventory(&first));
        assert(first.drops.phase == 1 && !first.collectedFunds && first.funds == 500);
        assert(spawned == 1 && pileValue[0] == amount);
        assert(dropped[0].category == (amount < 100 ? 10056 : 10057));
        assert(!dropDefeatedInventory(&first) && !first.funds);
        assert(spawned == 2 && dropped[1].category == 10056 && pileValue[1] == 500);
        for (int count = 1; count >= 0; --count) {
            assert(!dropDefeatedInventory(&first));
            assert(carriedCount(10002, &first.bag) == count);
            assert(dropped[spawned - 1].category == 10002);
        }
        assert(!dropDefeatedInventory(&first) && scattered.released && spawned == 4);
        assert(!dropDefeatedInventory(&first) && spawned == 5 && dropped[4].category == 10053);
        assert(dropDefeatedInventory(&first) && first.drops.phase == 4);
        assert(first.bag.size == 2 && carriedCount(10001, &first.bag) && carriedCount(10054, &first.bag));
        for (int i = 0; i < spawned; ++i) {
            float expected = (90 + 40 * (i + 1)) * pi / 180;
            assert(std::fabs(wrapAngle(dropped[i].heading - expected)) < 0.00001f);
        }
        assert(dropDefeatedInventory(&first) && spawned == 5);
    }
    assert(skipEquipmentDrop(nullptr, 10032) && !skipEquipmentDrop(&player, 10047));
}

static void stageDefeat()
{
    for (auto *actor : {&player, &first}) {
        reset();
        ActorAttachment weapon = {};
        weapon.lighting.highlighted = 1;
        actor->attachment = &weapon;
        actor->action = 80;
        actor->stageResponse = 1;
        actor->updateAction = stageDefeatAction;
        actor->updateAction(actor);
        assert(!actor->phase && actor->health == 100);
        actor->stageResponse = 2;
        actor->lighting.renderFlags = 0x300000;
        healthAfterChange[0] = 64;
        if (actor == &first)
            actor->lighting.modelId = 15;
        actor->updateAction(actor);
        assert(actor->phase == 1 && actor->updateAction == removeDefeatedActor);
        assert((actor->flags & ActorDetached) && (actor->combatFlags & ForceInactiveArea));
        assert(!actor->health && actor->previousHealth == 100 && actor->lastAttacker == actor);
        assert(!weapon.lighting.highlighted && actor->stateFlags == 0x8000);
        if (actor == &player) {
            assert(!healthAfterChange[0] && healthBeforeChange[0] == 64 && !playerBodies[0]);
            assert(!actor->lighting.renderFlags && !healthCalls);
        } else {
            assert(actor->lighting.renderFlags == 0x300000 && healthCalls == 1);
        }
        actor->updateAction(actor);
        assert(actor->previousHealth == 100);
    }
}

#include "blood_effects.h"
#include "session_packet.h"
#include "stage_items.h"
#include "stealth_gauge.h"
#include "vanish.h"

static ActorAttachment defeatWeapon;
static int penalties, vanishCount, auras, baitDrops, tracked, broken, equipmentCode, deathEffects;
static unsigned defeatSignals;
static Vec4 deathPoint;

int randomInt() { return roll; }

GaugeChange *lowerGauge(short amount, short index)
{
    assert(amount == -1 && index == 0);
    ++penalties;
    return nullptr;
}

void startDeathEffect(Vec4 *point)
{
    assert(point->w == 1);
    deathPoint = *point;
    ++deathEffects;
}

WorldItem *spawnEquipment(ActorAttachment *weapon, const Vec4 *origin, int code)
{
    assert(weapon == &defeatWeapon && origin->x == first.lighting.position.x + 3);
    equipmentCode = code;
    return nullptr;
}

Task *createVanish(ModelLighting *model)
{
    assert(model == &first.lighting);
    ++vanishCount;
    return nullptr;
}

void queueSessionSignal(unsigned flags) { defeatSignals |= flags; }
void trackDeath(Actor *owner) { assert(owner == &first); ++tracked; }
void breakModelApart(ModelLighting *model) { assert(model == &first.lighting); ++broken; }
void dropAttachedBait(ModelLighting *model) { assert(model == &first.lighting); ++baitDrops; }
Task *createDeathAura(ModelLighting *model)
{
    assert(model == &first.lighting);
    ++auras;
    return nullptr;
}

static void setupDefeat(int model = 1)
{
    resetHit();
    missionFlags = defeatSignals = 0;
    penalties = vanishCount = auras = baitDrops = tracked = broken = equipmentCode = deathEffects = 0;
    defeatVoices = defeatChannels = spawned = 0;
    defeatWeapon = {};
    stageActors.activeEnemies = 3;
    first.attachment = player.attachment = &defeatWeapon;
    first.lastAttacker = &player;
    first.action = 23;
    first.impact.source = &player;
    first.lighting.modelId = model;
    first.lighting.lightScale = {128, 128, 128, 1};
    first.lighting.position.y = -19;
    first.bodyType = 2;
    player.damageFlags = 0x20000;
}

static void lethalHits()
{
    for (int motion : {47, 48, 49, 180}) {
        setupDefeat();
        gameFlags = SplitScreen;
        if (motion == 180)
            first.impact.reaction = 1;
        else if (motion != 47) {
            first.combatFlags = 0x40000000;
            roll = motion == 48;
        }
        lethalHitAction(&first);
        assert(first.phase == 1 && first.animation == motion);
        assert(first.shotId == (motion == 180 ? 52 : motion));
        assert(first.events == (motion == 47 ? defeat47Events : motion == 49 ? defeat49Events : defeat48Events));
        assert(defeat48Events[2].frame == 253 && defeat48Events[3].frame == 235);
        assert(cutJoint == (motion == 180 ? 0 : 10) && vibrationMask == 1);
        assert(player.lighting.slowFrames == 4 && first.lighting.slowFrames == 4);
        assert(healthUpdates == 1 && defeatVoices == 1);
        assert(stageActors.activeEnemies == 2 && stageActors.defeatedEnemies == 1);
        lethalHitAction(&first);
        assert(first.phase == 1);
        first.flags &= ~AnimationBlending;
        first.lighting.frame = 9;
        lethalHitAction(&first);
        assert(first.phase == 2 && (first.flags & ActorInEvent));
        first.lighting.frame = 10;
        first.lighting.lastFrame = 100;
        first.lighting.motionFrame = 50;
        lethalHitAction(&first);
        assert(first.phase == 3 && first.bodyType == 2 && !(first.flags & ActorInEvent));
        assert(first.phaseFrame == 1 && lastEvent == FrameBlendMouth);
        first.lighting.motionFrame = 51;
        lethalHitAction(&first);
        assert(first.phase == 4 && !first.bodyType);
        first.flags |= AnimationEnded;
        lethalHitAction(&first);
        assert(first.phaseFrame == 2 && (first.flags & ActorDetached) && first.defeatDelay == 60);
        assert(deathEffects == 1 && deathPoint.y == -19 && defeatChannels == 2 && fallenCount == 1);
    }
    setupDefeat();
    first.type->character = 67;
    first.category = 9000;
    lethalHitAction(&first);
    assert(!defeatVoices && first.events == defeatType67Events);
    setupDefeat(44);
    lethalHitAction(&first);
    assert(auras == 1 && baitDrops == 1 && first.removeRequested && !first.phase);
    setupDefeat(44);
    first.changeFlags = 4;
    first.action = 24;
    stealthDefeatAction(&first);
    assert(auras == 1 && !baitDrops && first.removeRequested && stageActors.activeEnemies == 3);
}

static void finishDefeats()
{
    for (int category : {99, 100, 500, 501, 3000, 3400, 3401, 9000}) {
        setupDefeat();
        first.category = category;
        first.action = 24;
        stealthDefeatAction(&first);
        assert(first.phase == 1 && (first.flags & ActorDetached) && stageActors.defeatedEnemies == 1);
        first.flags |= AnimationEnded;
        stealthDefeatAction(&first);
        assert(penalties == (category >= 100 && category <= 500));
        assert(deathPoint.y == (category == 3400 ? -12 : -19));
        assert(fallenCount == (category < 9000 && (category < 3000 || category > 3400)));
    }

    for (int model : {1, 40, 41, 42, 43, 54, 55, 56, 57, 58}) {
        for (int hz : {50, 60}) {
            setupDefeat(model);
            gameFlags = hz == 50 ? Timing50Hz : 0;
            first.flags |= AnimationEnded;
            defeatWeapon.id = 24;
            stepDefeat(&first);
            bool fades = (model >= 40 && model <= 42) || (model >= 55 && model <= 57);
            assert(deathEffects == (model != 43 && model != 54));
            assert(first.defeatDelay == hz && first.phaseFrame == 2);
            if (fades)
                assert(std::fabs(first.lighting.lightScale.x - (hz == 50 ? 120 : 121.6f)) < 0.0001f);
            scriptDraws({{2, 0}});
            stepDefeat(&first);
            assert(equipmentCode == (model == 40 ? 0 : 10033));
            assert(vanishCount == fades && first.phaseFrame == 3);
            assert(first.defeatDelay == hz - 1);
            for (int i = 1; i < hz; ++i)
                stepDefeat(&first);
            assert(!first.defeatDelay && !first.requests && !first.removeRequested);
            assert(first.lighting.lightScale.x == (fades ? 0 : 128));
            assert(first.lighting.lightScale.z == first.lighting.lightScale.x);
            stepDefeat(&first);
            assert(first.requests == 1 && first.removeRequested == fades);
            assert(broken == (model == 54) && first.phaseFrame == (fades ? 5 : 100));
        }
    }

    for (int id : {17, 21}) {
        for (int slots = 0; slots < 4; ++slots) {
            setupDefeat();
            gameFlags = SplitScreen;
            if (!(slots & 1))
                playerActors[0] = nullptr;
            if (!(slots & 2))
                playerActors[1] = nullptr;
            defeatWeapon.id = id;
            first.phaseFrame = 2;
            first.drops.phase = 4;
            first.defeatDelay = 1;
            stepDefeat(&first);
            assert(equipmentCode == (!slots ? 0 : id == 17 ? 10032 : 10047));
        }
    }
    for (int mode : {0, 1, 2}) {
        setupDefeat();
        online = 1;
        gameFlags = SplitScreen;
        missionFlags = mode == 1 ? 2 : 0;
        player.phaseFrame = 4;
        player.bag.selected = -1;
        if (mode == 2)
            player.bag.slots[player.bag.size++] = {22, 1, 0};
        stepDefeat(&player);
        assert(player.requests == (mode == 0 ? 4 : 0));
        assert(defeatSignals == (mode == 0 ? 64u : 0u));
        assert((player.action == 78) == (mode == 2) && !player.bag.size);
    }
    for (int timing : {0, int(Timing50Hz)}) {
        setupDefeat();
        gameFlags = timing;
        first.flags |= 0x20000000;
        first.phaseFrame = 5;
        stepDefeat(&first);
        assert(tracked == 1 && first.phaseFrame == 6);
        stepDefeat(&first);
        assert(first.phaseFrame == 6);
        first.stateFlags |= 0x200;
        stepDefeat(&first);
        assert(first.phaseFrame == 7 && first.movement.y == (timing ? 0.96000004f : 0.8f));
        first.flags |= ActorLanded;
        stepDefeat(&first);
        assert(first.phaseFrame == 5 && !(first.stateFlags & 0x200));
        stepDefeat(&first);
        assert(first.phaseFrame == 100 && tracked == 1);
    }
}
