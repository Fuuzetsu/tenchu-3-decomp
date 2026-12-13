// Included in the item scheduler tests. Use the real contact, action and
// behavior selectors with a controlled stage population and visibility.
#include "fade.h"
#include "fire_breath.h"
#include "gero.h"

static int flashes, exits, healthDisplays, lastDisplayFlag;
static bool canFade;
static Actor *outsideArea, *occluded;
static void countExit(Actor *enemy)
{
    assert(enemy->action == 68 && enemy->behaviorId == 6);
    ++exits;
}
ActorAction enemyExitActions[2] = {nullptr, countExit};
int fadeComplete() { return canFade; }
void startFade(int ticks, FadeMode mode)
{
    assert(mode == FromWhite && ticks == ((gameFlags & Timing50Hz) ? 50 : 60));
    ++flashes;
}
void waitForMission(void *) { assert(false); }
int updateEnemyArea(Actor *enemy) { return enemy != outsideArea; }
int canSeePoint(Actor *enemy, const Vec4 *) { return enemy != occluded; }
void displayActorHealth(Actor *attacker, Actor *target, int extended, unsigned flags)
{
    assert(attacker == target->lastAttacker && extended == 1);
    lastDisplayFlag = flags;
    ++healthDisplays;
}

static void checkHitSources()
{
    WorldItem item = {};
    ActorAttachment attachment = {};
    AttackBody breath = {};
    GeroContact spray = {};
    Actor target = {}, owner = {};
    owner.health = 45;
    assert(attackOwner(&owner) == &owner);
    item.owner = &owner;
    item.category = ItemCodeBase + 9;
    assert(attackOwner(&item) == &owner);
    item.spawnMode = 10;
    assert(!attackOwner(&item));
    item.spawnMode = 0;
    for (int id : {10032,10047,11000,12000,13002,13003,13004,13005,13006,13007,13009,13010}) {
        item.category = id;
        assert(!attackOwner(&item));
    }
    for (int id : {10018,10031}) {
        attachment.category = id;
        attachment.owner = nullptr;
        assert(!attackOwner(&attachment));
        attachment.owner = &owner;
        owner.category = 13009;
        assert(!attackOwner(&attachment));
        owner.category = 100;
        assert(attackOwner(&attachment) == &owner);
    }
    breath.category = 13000;
    spray.category = 13001;
    breath.owner = spray.owner = &owner;
    assert(attackOwner(&breath) == &owner && attackOwner(&spray) == &owner);

    // Item 2 takes the angle from the owner but records the item as the source.
    item.category = 10002;
    item.position.z = 20;
    owner.position.z = -30;
    online = 0;
    recordActorHit(&target, &item, 0);
    assert(!healthDisplays && target.impact.offset.z == -30 && !target.impact.angle);
    assert(target.impact.source == &item && target.impact.category == 10002);
    assert(target.combatFlags & 0x40000000);
    online = 1;
    target.effectFlags = 2;
    recordActorHit(&target, &owner, 1);
    assert(healthDisplays == 1 && lastDisplayFlag == 1 && owner.previousHealth == 45);
    assert(target.impactSource == &owner && target.impact.source == &item);
    online = 0;
    owner.playerIndex = 2;
    target.effectFlags = 0;
    recordActorHit(&target, &breath, 0);
    assert(healthDisplays == 2 && !lastDisplayFlag && target.lastAttacker == &owner);
    assert(nearValue(target.impact.angle, -1.5707964f));

    ActorType type = {};
    ActorAction actions[86] = {}, behaviors[7] = {};
    type.actions = actions;
    type.behaviors = behaviors;
    target.type = &type;
    target.playerIndex = 2;
    int flags[] = {0x103e, 0x102e, 0x102a, 0x1028, 0x28, 0x20, 0};
    int selected[] = {81, 75, 73, 85, 72, 68, 71};
    for (int i = 0; i < 7; ++i) {
        applyHitReaction(&target, &item, flags[i]);
        assert(target.action == selected[i] && item.damageFlags == unsigned(flags[i]));
    }
}

static void checkFlashTargets()
{
    Actor enemies[13] = {};
    ActorType type = {};
    ActorAction actions[69] = {}, behaviors[7] = {};
    behaviors[6] = countExit;
    type.behaviors = behaviors;
    type.actions = actions;
    type.sightRange = 500;
    type.character = 1;
    for (int i = 0; i < 13; ++i) {
        Actor &enemy = enemies[i];
        stageActors.actors[i] = &enemy;
        enemy.health = 70;
        enemy.type = &type;
        enemy.playerIndex = 2;
        enemy.position.z = 400;
        enemy.behaviorTimer = 10;
    }
    stageActors.count = 13;
    stageActors.actors[0] = nullptr;
    enemies[1].update = waitForMission;
    enemies[2].health = 0;
    outsideArea = enemies + 3;
    enemies[4].stateFlags = 0x80000;
    enemies[5].position.z = 500;
    enemies[6].position = {0, 300, 100, 1};
    occluded = enemies + 7;
    enemies[8].position.z = -300;
    enemies[9].position.z = -299;
    enemies[10].position.y = 299;
    enemies[11].alertState = 8;
    WorldItem item = {};
    item.category = 10059;
    item.owner = &actor;
    active = true;
    canFade = true;
    item.timer = 3;
    int before = flashes;
    landFlashBomb(&item);
    assert(item.phase == 3 && !item.speed && flashes == before + 1 && exits == 4);
    for (int i = 0; i < 13; ++i) {
        Actor &enemy = enemies[i];
        if (i < 9) {
            assert(!enemy.action && !enemy.lastAttacker && !enemy.alertState);
            continue;
        }
        assert(enemy.previousHealth == 70 && enemy.impact.reaction == 1);
        assert(enemy.lastAttacker == &actor && enemy.impactSource == &item);
        assert(enemy.alertState == (i == 11 ? 8 : 2));
        assert(enemy.behaviorTimer == (i == 11 ? 10 : 0));
    }
    assert(!(enemies[9].combatFlags & 0x40000000));
    assert(enemies[12].combatFlags & 0x40000000);
    stageActors = {};
    outsideArea = occluded = nullptr;
    canFade = false;
}

static void checkBombArcs()
{
    actor = {};
    actor.lighting.position = {3, 4, 5, 1};
    actor.position = {31, 32, 33, 1};
    for (int hz : {50, 60}) {
        gameFlags = hz == 50 ? Timing50Hz : 0;
        float scale = hz == 50 ? 1.2f : 1.0f;
        for (int id : {9, 11, 59}) {
            bool grenade = id == 9;
            auto actions = itemDefinitions[id].actions;
            for (int mode = 0; mode <= 11; ++mode) {
                WorldItem item = {};
                item.owner = &actor;
                item.category = ItemCodeBase + id;
                item.position = {8, 0, 10, 1};
                item.radius = 100;
                item.spawnMode = mode;
                item.postAction = emptyTask;
                motionResult = 0;
                int before = fuses;
                setItemAction(&item, actions[ItemReleased]);
                item.action(&item);
                bool side = mode == 1 || mode == 2;
                bool drop = mode == 8 || mode == 9;
                assert(nearValue(motionStart.x, mode == 1 ? -12 : mode == 2 ? 28 : mode == 10 ? 31 : 3));
                float speed = drop ? 0 : mode == 10 ? 10 : side ? (grenade ? 7 : 10) : (grenade ? 18 : 12);
                assert(nearValue(motionStep.z + motionStart.z, (mode == 10 ? 33 : 10) + item.velocity.z * speed * scale));
                float rise = grenade ? (mode == 0 || drop ? 1 : -2) : side ? -2 : drop || mode == 10 ? 1 : 24;
                assert(motionStep.y == rise);
                assert(nearValue(item.displacement.y, rise + (grenade ? 0.5f : 0.5f * scale)));
                assert(item.phase == (grenade ? 2 : 1));
                assert(item.radius == (grenade ? 20 : 100) && motionRadius == (grenade ? 20 : 10));
                assert(item.postAction == (grenade ? updateGrenadeTimer : id == 11 ? updateSmokeBomb : emptyTask));
                assert(fuses == before + grenade);
                motionResult = ItemHitCeiling;
                item.action(&item);
                assert(item.action == (grenade ? bounceWorldItem : bounceSmokeBomb));
                assert(!item.displacement.y);
                item.surfaceNormal = {0, 0, 1, 0};
                motionResult = ItemHitFloor;
                item.action(&item);
                assert(item.action == actions[ItemGround]);
                for (int step = 0; step < (grenade ? 4 : 3); ++step) {
                    item.action(&item);
                    assert(item.timer == step + 1 && !item.phase);
                    if (!step)
                        assert(nearValue(motionStep.y, (grenade ? -4 : -2) * scale));
                    assert(item.radius == (grenade ? 5 : 100) && motionRadius == (grenade ? 5 : 10));
                }
                canFade = mode == 0;
                int oldFlashes = flashes;
                item.action(&item);
                assert(flashes == oldFlashes + (id == 59 && canFade));
                assert(item.phase == (id == 59 ? 3 : 2));
                if (grenade) {
                    assert(nearValue(item.shadow.center.y, item.lighting.position.y + 8));
                    item.flags |= ActiveItem | ItemOnSpecialFloor;
                    item.floorTimer = 20;
                    itemManager->floorChecked = 0;
                    motionResult = 0;
                    item.action(&item);
                    assert(item.action == throwGrenade && item.spawnMode == 9 && !(item.flags & ActiveItem));
                    item.action(&item);
                    assert(fuses == before + 1);
                } else {
                    if (id == 11) {
                        item.action(&item);
                        assert(item.phase == 2);
                        registerWorldItem(&item);
                        item.actionTime = hz * 5 + 15;
                        item.postAction(&item);
                        assert(item.phase == 3);
                    }
                    int ticks = (hz == 50 ? 66 : 80) + 2;
                    for (int frame = 1; frame <= ticks; ++frame) {
                        item.action(&item);
                        assert(item.postAction == emptyTask && !(item.flags & ItemRegistered));
                        assert(bool(item.flags & RetireItem) == (frame == ticks));
                    }
                }
                unregisterWorldItem(&item);
            }
        }
    }
    motionResult = gameFlags = 0;
}
