#include "actor_events.h"
#include "bees.h"
#include "block_pool.h"
#include "body_list.h"
#include "item_manager.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"
#include "test_view.h"
#include <cstring>

unsigned gameFlags, stageSignals;
short currentStage;
Actor *playerActors[2];
BlockPool resourcePool;
void BlockPool::resize(PoolAddress *, unsigned) { assert(false); }
LegacyModel legacyItems[72];
LegacyModel::LegacyModel() {}
LegacyModel::~LegacyModel() {}

static BeeHive task;
static Actor player;
static ActorType type;
static CollisionBody *bodies[16];
static int inactive, dieRoll, loaded, bound, animated, drawn, played, released, destroyed;

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    assert(callback == loadHive && priority == 9150 && size == sizeof task && !strcmp(name, "Bee"));
    task = {};
    task.update = callback;
    return &task;
}

void destroyTask(Task *hive)
{
    assert(hive == &task && released == 6);
    ++destroyed;
}

signed char areaIsActive(const Vec4 *, int *layer) { assert(!layer); return !inactive; }
float randomUnit() { return 0.25f; }
int randomBelow(int n) { assert(n == 4 || n == 100); return dieRoll % n; }

void playActorSound(unsigned short id, CollisionBody *source)
{
    assert(id == 0xef5 && source == task.bees);
    ++played;
}

void initSharedModel(ModelLighting *model, const int *offset, unsigned variant, LegacyModel *mesh, int mode)
{
    assert(!offset && !variant && !mode);
    assert(mesh == &legacyItems[model == &task.model ? 65 : 64]);
    ++loaded;
}

void attachModel(ModelLighting *model, ModelLighting *parent, int joint, int mode)
{
    assert(!parent && !joint && !mode && model->unknown166 == 30);
    assert(model->viewDetail[0] == 128 && model->viewDetail[1] == 128);
    ++bound;
}

void initBaseMotion(ModelLighting *model, unsigned offset) { assert(model != &task.model && !offset); }
void resetJointWorld(ModelLighting *model) { assert(model == &task.model); }
void updateModelBounds(ModelLighting *) {}

int advanceModelAnimation(ModelLighting *model)
{
    assert(model != &task.model && model->position.w == 1);
    return ++animated;
}

int drawModel(ModelLighting *model, int mode)
{
    assert(mode == 0x1002 && model->position.w == 1);
    return ++drawn;
}

void releaseLegacyModel(ModelLighting *model)
{
    assert(model == (!released ? &task.model : &task.bees[released - 1].model));
    ++released;
}

static void testDestination()
{
    Bee *bee = task.bees;
    Vec4 point;
    task.flags = HiveAttacked;
    beeDestination(bee, &point);
    assert(point.y == task.model.position.y);
    task.target = &player;
    player.type = &type;
    type.height = -100;
    player.height = -100;
    player.stagePosition.y = 20;
    player.lighting.position.y = -53;
    beeDestination(bee, &point);
    assert(point.y == -47);
    player.height = -40;
    beeDestination(bee, &point);
    assert(point.y == -53);
    player.height = -100;
    player.stateFlags = 0x8000000;
    beeDestination(bee, &point);
    assert(point.y == -53);
    player.stateFlags = 0;
    task.flags = 0;
    beeDestination(bee, &point);
    assert(point.y == task.model.position.y);
}

static void testContacts()
{
    WorldItem item = {};
    task.source = &item;
    item.category = 10005;
    assert(!hitHive(&task) && !item.flags);
    task.contactType = 1;
    item.category = 13007;
    assert(!hitHive(&task));
    for (int i = 0; i < 60; ++i) {
        item.category = 10000 + i;
        item.flags = 0;
        item.bodyType = 2;
        assert(hitHive(&task));
        bool consumed = i == 5 || i == 6 || i == 8 || i == 23 || i == 27 || i == 55;
        assert(item.flags == (consumed ? RetireItem : 0));
        assert(item.bodyType == (consumed ? 0 : 2));
    }
    task.source = 0;
    assert(!hitHive(&task));
}

ApiMatrix *apiTranslation(ApiMatrix *out, float x, float y, float z)
{
    static_cast<Matrix4 &>(*out) = identity;
    out->rows[3] = {x, y, z, 1};
    return out;
}

static void testFlight()
{
    Vec4 target = {0, -100, -100, 1};
    for (int pal = 0; pal < 2; ++pal) {
        gameFlags = pal ? Timing50Hz : 0;
        for (int i = 0; i < 5; ++i) {
            Bee bee = {};
            bee.index = i;
            assert(!steerBee(&bee, &target));
            assert(bee.flightPhase == 2 && bee.radiusXZ == 22.5f && bee.radiusY == 15.5f);
            assert(bee.center.z == (pal ? -8.4f : -7.0f));
            assert(bee.center.y == (pal ? -4.2f : -3.5f));
            assert((bee.angle > 0) == (i < 3));
            bee.remaining = 1;
            assert(!steerBee(&bee, &target) && bee.remaining == 0);
            assert(steerBee(&bee, &target) && bee.flightPhase == 1);
        }
        Bee bee = {};
        bee.hive = &task;
        bee.model.position.y = task.model.position.y + 10;
        dieRoll = 51;
        assert(!circleHive(&bee) && bee.angle < 0 && bee.radiusY == -0.5f);
        assert(bee.center.y == task.model.position.y + 9.5f && bee.position.y == bee.center.y);
        assert(bee.radiusXZ == (pal ? 9.4f : 8.0f));
        bee.remaining = 0;
        assert(circleHive(&bee) && bee.flightPhase == 1);
        bee.flightPhase = 0;
        const Vec4 before = bee.position;
        assert(!loopBee(&bee) && bee.radiusXZ == 37.5f && bee.radiusY == 42.5f);
        assert(bee.position.y == before.y && bee.model.position.y > before.y);
        bee.remaining = 0;
        assert(loopBee(&bee) && bee.flightPhase == 1);
        dieRoll = 0;
    }
    gameFlags = 0;
}

static void testSwarm()
{
    player.category = 1;
    player.health = 1;
    registerPlayer(&player, 0);
    player.position = player.stagePosition = stage3HiveSites[0];
    player.position.x += 100;
    task.source = &player;
    task.contactType = 1;
    task.update(&task);
    assert(played == 1 && task.soundDelay == 90 && task.target == &player);
    assert(task.alertTime == 360 && task.shakeTime == 7 && task.scale == 0.96f);
    assert(task.bees[0].update == chaseHiveTarget && actorBodyCount == 1);
    task.source = 0;
    for (int n = 1; n <= 91; ++n) {
        task.update(&task);
        assert(actorBodyCount == 6 && task.activeBee == n % 5);
        assert(task.alertTime == 360 - n && played == (n == 91 ? 2 : 1));
        for (int i = 0; i < 5; ++i) {
            Bee &bee = task.bees[i];
            assert(bee.shape == (i == n % 5 ? 3 : 0));
            assert(bee.flags == (BeeReady | BeeVisible | BeeRegistered));
            assert(bee.serial == i + 2);
        }
    }
    int draws = drawn;
    task.alternate(&task);
    assert(drawn == draws + 6 && task.alertTime == 269);
    gameFlags = Timing50Hz;
    task.source = &player;
    task.update(&task);
    task.source = 0;
    assert(task.alertTime == 300);
    task.update(&task);
    assert(task.alertTime == 298.8f);
    task.alertTime = 1;
    task.update(&task);
    assert(task.alertTime < 0 && (task.flags & HiveAttacked));
    task.bees[0].model.position = task.model.position;
    task.bees[1].model.position.x = task.model.position.x + 500;
    task.update(&task);
    assert(!(task.flags & HiveAttacked));
    assert(task.bees[0].update == flyAroundHive && (task.bees[0].flags & BeeRegistered));
    assert(task.bees[1].update == chaseHiveTarget && !(task.bees[1].flags & BeeRegistered));

    player.stagePosition.x += 2800;
    assert(!hiveInRange(&task));
    task.update(&task);
    assert(task.update == waitForHive && task.flags == HiveHidden && !actorBodyCount);
    player.stagePosition = stage3HiveSites[1];
    inactive = 1;
    task.update(&task);
    assert(task.update == waitForHive);
    inactive = 0;
    task.update(&task);
    assert(task.update == updateHive && task.site == 1 && actorBodyCount == 1);
    assert(task.model.position.y == -1400 && task.position.y == -1320);
    for (Bee &bee : task.bees) {
        assert(bee.model.position.x == 7533 && bee.center.y == -1400 && bee.position.z == -2379);
        assert(bee.flags == (BeeVisible | BeeReady) && !bee.phase && !bee.flightPhase);
    }
}

int main()
{
    initView();
    actorBodies = bodies;
    actorBodyCapacity = 16;
    playerActors[0] = &player;
    assert(!startStageHives());
    currentStage = 6;
    assert(startStageHives() == &task && task.siteCount == 1 && task.position.y == -4400);
    testDestination();
    testContacts();
    testFlight();

    currentStage = 3;
    assert(startStageHives() == &task && task.siteCount == 2);
    for (int i = 0; i < 5; ++i)
        task.update(&task);
    assert(loaded == 6 && bound == 6 && !animated && !drawn);
    assert(task.update == updateHive && task.alternate == redrawHive && actorBodyCount == 1);
    for (Bee &bee : task.bees) {
        assert(bee.update == flyAroundHive && bee.flags == BeeReady);
        assert(bee.category == 13007 && bee.damage == 15 && bee.hive == &task);
    }
    testSwarm();
    registerBee(task.bees);
    assert(actorBodyCount == 2);
    stageSignals = EndStage;
    task.alternate(&task);
    assert(task.update == releaseHive && !task.alternate && !released);
    assert(actorBodyCount == 1 && bodies[0] == task.bees);
    task.update(&task);
    assert(released == 6 && !destroyed);
    task.update(&task);
    assert(destroyed == 1);
}
