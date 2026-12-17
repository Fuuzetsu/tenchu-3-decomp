#include "actor_events.h"
#include "block_pool.h"
#include "body_list.h"
#include "charm_shots.h"
#include "ofuda_flight.h"
#include "screen.h"
#include "terrain.h"
#include <cassert>
#include <initializer_list>

unsigned repeatButtons[2], stageSignals;
static Actor owner, target;
static ActorType type;
static FlyingOfuda sprite;
static int contacts, impact, sounds, advances;
static float ground;
static Vec4 step;

int traceBodyFiltered(CollisionBody *body, const Vec4 *motion, CollisionResult *hit,
                      unsigned mask, unsigned flags, int strict)
{
    assert(mask == 0xffffff && flags == 0x800000 && !strict);
    ++contacts;
    step = *motion;
    hit->point = body->position;
    return impact;
}
float terrainHeight(const Vec4 *) { return ground; }
void jointPosition(Vec4 *out, ModelLighting *model, int joint)
{
    assert(model == &owner.lighting && joint == 4);
    *out = {0, -100, 0, 1};
}
void playActorSound(unsigned short id, CollisionBody *body)
{
    assert(id == 0xc38 && body->category == 13000);
    ++sounds;
}
Task *createOfuda(Vec4 *position, Vec4 *direction, short mode)
{
    assert(direction->w == 1);
    sprite.source = position;
    sprite.mode = mode;
    return &sprite;
}
void advanceOfuda(FlyingOfuda **effect)
{
    assert(*effect == &sprite);
    ++advances;
    if (sprite.mode != CharmSpread || advances > 1)
        *effect = nullptr;
}

static CharmShot *launch(int mode, unsigned flags = 0)
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    initBodyLists();
    owner.type = &type;
    owner.enemyTarget = &target;
    owner.buttons = 0;
    target.position.z = -1000;
    contacts = impact = sounds = advances = stageSignals = 0;
    ground = 0;
    gameFlags = flags;
    shootCharm(&owner, mode, 0);
    assert(taskCount == 3 && sprite.mode == mode);
    CharmShot *shot = (CharmShot *)taskHead->next;
    assert(shot->owner == &owner && &shot->position == sprite.source);
    assert(shot->flags9a == !(flags & SplitScreen));
    assert(shot->speed == ((flags & Timing50Hz) ? 18 : 15));
    assert(shot->damage == (mode ? 18 : 1) && shot->radius == (mode ? 10 : 60));
    assert(actorBodyCount == !!mode);
    return shot;
}

static void delayed()
{
    CharmShot *shot = launch(CharmDelayed);
    for (int i = 0; i < 40; ++i)
        runTasks(0);
    assert(contacts == 40 && !step.z && !shot->position.z && shot->distance == 600);
    runTasks(0);
    assert(shot->position.z == 25 && step.z == -15);
    impact = 1;
    runTasks(0);
    assert(shot->phase == 3 && !actorBodyCount && sounds == 1 && !advances);
    runTasks(0);
    assert(advances == 1 && !shot->effect);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);

    shot = launch(CharmDelayed, Timing50Hz);
    ground = -100;
    runTasks(0);
    assert(shot->stopped && !actorBodyCount && sounds == 1);
}

static void spread()
{
    for (unsigned mode : {0u, (unsigned)SplitScreen}) {
        CharmShot *shot = launch(CharmSpread, mode);
        runTasks(0);
        assert(shot->phase == 1 && shot->position.z == 40 && contacts == 1);
        target.position.z = -80;
        runTasks(0);
        assert(contacts == 2 && !actorBodyCount);
        if (mode) {
            target.position.z = -1000;
            owner.buttons = ButtonX;
        }
        runTasks(0);
        assert(actorBodyCount == 1 && shot->phase == 2 && advances == 1);
        for (int i = 0; i < 70; ++i)
            runTasks(0);
        assert(!actorBodyCount && shot->phase == 5 && advances == 2);
        runTasks(0);
        runTasks(0);
        assert(taskCount == 2);
    }
    CharmShot *shot = launch(CharmSpread);
    impact = 1;
    runTasks(0);
    assert(shot->triggered && shot->phase == 2 && advances == 1 && !actorBodyCount);
    stageSignals = EndStage;
    runTasks(0);
    assert(advances == 2);
}

static void dive()
{
    CharmShot *shot = launch(CharmDive);
    runTasks(0);
    assert(!contacts && shot->position.z == 60 && !shot->distance);
    for (int i = 0; i < 40; ++i)
        runTasks(0);
    assert(shot->distance == 600 && actorBodyCount == 1);
    runTasks(0);
    assert(actorBodyCount == 2 && actorBodies[0] == actorBodies[1]);
    for (int i = 0; i < 72; ++i)
        runTasks(0);
    assert(!actorBodyCount && taskCount == 2);
    shot = launch(CharmDive, Timing50Hz);
    runTasks(0);
    impact = 1;
    runTasks(0);
    assert(shot->phase == 100 && actorBodyCount == 1);
    runTasks(0);
    assert(!actorBodyCount && advances == 1);
}

int main()
{
    delayed();
    spread();
    dive();
}
