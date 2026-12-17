#include "actor_events.h"
#include "attachment.h"
#include "camera_control.h"
#include "model_draw.h"
#include "model_motion.h"
#include "packet_api.h"
#include "view.h"
#include "block_pool.h"
#include "body_list.h"
#include "continue.h"
#include "item_actions.h"
#include "replay_effects.h"
#include "screen.h"
#include "stage_traps.h"
#include "test_view.h"
#include "test_vectors.h"
#include "weapon_effects.h"
#include <cassert>
#include <cmath>
#include <cstring>

unsigned gameFlags, stageSignals, stageEffectFlags;
Actor *playerActors[2];
BlockPool resourcePool;
void BlockPool::resize(PoolAddress *, unsigned) { assert(false); }
static Actor player;
static CollisionBody *bodies[32];
static TrapMaster master;
static TrapShadows shadows;
static GasTrap gas;
static MagmaTrap magma;
static TrapCannon cannons[16];
static WeaponEffect shot;
static WorldItem item;
static int cannonCount, shots, spawns, destroyed, smoke, lastSound;

Task *createTask(TaskCallback callback, short priority, unsigned size, const char *name)
{
    if (callback == drawTrapShadows) {
        assert(priority == 22000 && size == sizeof(shadows) && !std::strcmp(name, "TrapS"));
        shadows.update = callback;
        return &shadows;
    }
    assert(priority == 9150);
    if (callback == loadStageTraps) {
        assert(size == sizeof(master) && !std::strcmp(name, "Trap"));
        master.update = callback;
        return &master;
    }
    Task *task;
    if (callback == updateGasTrap) {
        assert(!std::strcmp(name, "Gus") && size == sizeof(gas));
        gas = {};
        task = &gas;
    } else if (callback == updateMagmaTrap) {
        assert(!std::strcmp(name, "MAGMA") && size == sizeof(magma));
        magma = {};
        task = &magma;
    } else {
        assert(callback == fireItemCannon || callback == fireTrapCannon);
        assert(!std::strcmp(name, "Canon") && size == sizeof(TrapCannon) && cannonCount < 16);
        task = &cannons[cannonCount++];
    }
    task->update = callback;
    return task;
}

void destroyTask(Task *) { ++destroyed; }
float randomUnit() { return 0.5f; }
void playActorSound(unsigned short id, CollisionBody *) { lastSound = id; }

void createSmokeBall(ModelLighting *owner, Vec4 *point)
{
    assert(!owner && point == &gas.position);
    ++smoke;
}

WeaponEffect *allocateWeaponEffect(int preset, unsigned short joint, ModelLighting *model, Actor *owner)
{
    assert(preset == 25 && !joint && !model && ((TrapCannon *)owner)->category == 13009);
    ++shots;
    return &shot;
}

WorldItem *spawnItemByCode(Actor *owner, int code, int mode)
{
    assert(((TrapCannon *)owner)->code == code && mode == 10);
    ++spawns;
    return &item;
}

static void gasCycle(int fps)
{
    stageSignals = stageEffectFlags = smoke = destroyed = 0;
    gameFlags = fps == 50 ? Timing50Hz : 0;
    assert(createGasTrap(&gasVent) == &gas && gas.alternate == emptyTask);
    gas.update(&gas);
    gas.update(&gas);
    assert(gas.phase == 1 && gas.category == 13005 && !actorBodyCount);
    stageEffectFlags = 0x4000;
    gas.update(&gas);
    int serial = gas.serial;
    assert(gas.registered && bodies[0] == &gas);
    gas.update(&gas);
    assert(smoke == 1 && lastSound == 9 && gas.timer == 5 * fps - 1 && gas.serial == serial + 1);
    for (int i = 1; i < 5 * fps; ++i)
        gas.update(&gas);
    assert(gas.registered && !gas.timer);
    gas.update(&gas);
    assert(!actorBodyCount && gas.phase == 5 && gas.timer == 2 * fps);
    for (int i = 0; i <= 2 * fps; ++i)
        gas.update(&gas);
    assert(!actorBodyCount && gas.phase == 1);
    gas.update(&gas);
    stageSignals = EndStage;
    gas.update(&gas);
    assert(!actorBodyCount && destroyed == 1);
}

static void magmaCycle()
{
    stageSignals = destroyed = 0;
    assert(createMagmaTrap(magmaPaths, 3, 10, magmaBounds) == &magma);
    player.stagePosition = {750, -100, -2000, 1};
    magma.update(&magma);
    assert(!magma.phase);
    player.stagePosition.x = 1500;
    magma.update(&magma);
    assert(magma.phase == 1 && magma.category == 13006 && magma.damage == 10);
    for (int i = 1; i <= 3; ++i) {
        magma.update(&magma);
        int start = (i % 3) * 2;
        assert(actorBodyCount == 1 && bodies[0] == &magma && magma.path == i % 3);
        assert(magma.position.x == magmaPaths[start].x && magma.position.y == magmaPaths[start].y - 150);
        assert(magma.segmentEnd.z == magmaPaths[start + 1].z);
        if (i == 1) {
            player.stagePosition.y = 0;
            magma.update(&magma);
            assert(!magma.registered && magma.phase == 3 && !actorBodyCount);
            player.stagePosition.y = -100;
        }
        magma.update(&magma);
        magma.update(&magma);
        assert(magma.phase == 3 && magma.registered == (i != 1));
        magma.update(&magma);
        assert(!actorBodyCount && !magma.shape && magma.delay == 60);
        for (int n = 0; n <= 60; ++n)
            magma.update(&magma);
        assert(magma.phase == 1);
    }
    magma.update(&magma);
    stageSignals = EndStage;
    magma.update(&magma);
    assert(!actorBodyCount && destroyed == 1);
}

static void cannonCycle()
{
    stageSignals = stageEffectFlags = destroyed = 0;
    TrapCannon *first = createTrapCannon(upperCannons, upperCannons + 1, 10018, 0, 1);
    TrapCannon *second = createTrapCannon(upperCannons + 2, upperCannons + 3, 10018, 0, 2);
    TrapCannon *side = createTrapCannon(sideCannon, sideCannon + 1, 10018, 0, 3);
    assert(first->update == fireTrapCannon && second->update == first->update);
    assert(std::fabs(side->rotation.y - 1.5969763f) < 0.0001f);
    stageEffectFlags = 0x8000;
    first->update(first);
    second->update(second);
    assert(first->phase == 1 && second->phase == 0);
    stageEffectFlags = 0x10000;
    first->update(first);
    second->update(second);
    assert(shots == 1 && shot.flags == 2 && shot.target.x == upperCannons[1].x);
    assert(!first->phase && first->delay == 120 && second->phase == 1);
    player.stagePosition = {1000, -3000, -4400, 1};
    side->update(side);
    assert(!side->phase);
    player.stagePosition.x = 1001;
    side->update(side);
    side->update(side);
    assert(shots == 2 && side->delay == 120 && shot.target.x == 1600);

    TrapCannon *launcher = createTrapCannon(itemCannons, &itemCannonTarget, 10011, 1, 0);
    assert(launcher->update == fireItemCannon);
    launcher->update(launcher);
    launcher->update(launcher);
    assert(spawns == 1 && launcher->item == &item && launcher->phase == 99 && !destroyed);
    item.flags = ItemTriggered;
    launcher->update(launcher);
    assert(destroyed == 1);
    stageSignals = EndStage;
    second->update(second);
    assert(destroyed == 2 && shots == 2);
}

#include "trap_rows.cpp"

int main()
{
    initView();
    actorBodies = bodies;
    actorBodyCapacity = 32;
    playerActors[0] = &player;
    gasCycle(50);
    gasCycle(60);
    magmaCycle();
    cannonCycle();
    trapRows();
}
