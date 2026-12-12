#include "actor_events.h"
#include "bamboo.h"
#include "block_pool.h"
#include "body_list.h"
#include "legacy_files.h"
#include "model_draw.h"
#include "model_motion.h"
#include "packet_api.h"
#include "stage.h"
#include <cassert>
#include <cstdint>
#include <cstring>

void *graphicsDevice;
unsigned repeatButtons[2], stageSignals, renderFrame;
short currentStage;
unsigned short stageLayout;
static unsigned char objects[0xb0000];
unsigned char *stageObjectData = objects;
unsigned char *stageEffectData = objects;
static LegacyModel meshes[128];
static int created, released, opens, breaks, knocks, cuts, dust, shadows;

LegacyModel::LegacyModel() {}
LegacyModel::~LegacyModel() {}
int LegacyModel::close(int mode) { assert(!mode); return 0; }
int LegacyModel::open(void *, const char *name, int mode)
{
    assert(mode == 1);
    path = name;
    ++opens;
    return 1;
}

void initLegacyItem(ModelLighting *m, const int *offset, unsigned, int file, signed char mode)
{
    assert(created < 128 && mode == 1);
    m->base = (void *)offset;
    m->legacy = &meshes[created++];
    m->legacy->path = legacyFiles[file];
    m->lightScale = {128, 128, 128, 128};
}

void initBaseMotion(ModelLighting *, unsigned) {}
void releaseLegacyModel(ModelLighting *) { ++released; }
int advanceModelAnimation(ModelLighting *) { return 1; }
int drawModel(ModelLighting *, int) { return 0; }
void updateModelBounds(ModelLighting *) {}
int checkModelResource(void *data, int)
{
    assert(data >= objects && data < objects + sizeof(objects));
    return 1;
}
float terrainHeight(const Vec4 *) { return 0; }
void playActorSound(unsigned short sound, CollisionBody *)
{
    if (sound == 35) ++breaks;
    else if (sound == 55) ++knocks;
    else if (sound == 3069) ++cuts;
    else assert(false);
}
float randomUnit() { return 0.5f; }
int randomBelow(int limit) { assert(limit > 0); return 0; }
void submitPropDust(const PropDust *p, int i)
{
    assert(i == dust % 30 && p->alpha == 126 - 2 * (dust / 30));
    ++dust;
}
void drawShardShadow(const Vec4 *, float floor, int frames)
{
    assert(!floor && frames >= 0 && frames < 180);
    ++shadows;
}
PacketCursor *packetCursor;
PacketCursor *resetPacketBlend(PacketCursor *) { assert(false); }
PacketCursor *packetStatePair(PacketCursor *, unsigned, unsigned) { assert(false); }
PacketCursor *setPacketBlend(PacketCursor *, unsigned) { assert(false); }
PacketCursor *packetState(PacketCursor *, unsigned) { assert(false); }
void submitPropChips(PropChips *) { assert(false); }
int handleProp2(CollisionGroup *, unsigned char) { assert(false); }
int handleProp4(CollisionGroup *, unsigned char) { assert(false); }
int handleProp5(CollisionGroup *, unsigned char) { assert(false); }
int handleProp7(CollisionGroup *) { assert(false); }
int handleProp9(CollisionGroup *) { assert(false); }
void createStage29Prop(CollisionGroup *) { assert(false); }

void beginStageTest(int stage)
{
    currentStage = stage;
    stageSignals = created = released = 0;
    initTasks();
}

void endStageTest()
{
    assert(taskCount == 2 && created == released);
    resourcePool.release((void **)&taskHead->next);
    resourcePool.release((void **)&taskHead);
}

static void setup(int stage)
{
    beginStageTest(stage);
    initBodyLists();
    initShardSlots();
    assert(taskCount == 18 && created == 16 && !freeShardSlot());
}

static void teardown()
{
    stageSignals = 1;
    runTasks(0);
    assert(shardSlots[0].task->update == releaseShard && !shardSlots[0].task->alternate);
    runTasks(0);
    runTasks(0);
    releaseBodyLists();
    endStageTest();
}

static void hit(CollisionBody *body, CollisionBody *source)
{
    body->source = source;
    body->contactType = 1;
}

void checkProps()
{
    setup(0);
    static CollisionGroup groups[3];
    static unsigned addresses[3];
    for (int i = 0; i < 3; ++i) {
        groups[i].flags = 0x80;
        groups[i].min = {-20, -100, -30};
        groups[i].max = {20, 0, 30};
        groups[i].origin = {0, 0, 0, 1.5f};
        groups[i].index = i;
        addresses[i] = (uintptr_t)&groups[i];
    }
    groups[1].type = 3;
    collisionGroupCount = 3;
    collisionGroups = addresses;
    collisionData = groups;
    createStageProps();
    assert(secondaryBodyCount == 3);
    runTasks(0);
    auto barrel = (BreakableProp *)secondaryBodies[0];
    auto strong = (BreakableProp *)secondaryBodies[1];
    auto jar = (BreakableProp *)secondaryBodies[2];
    assert(barrel->radius == 30 && barrel->height == -90 && barrel->model.rotation.y == 1.5f);
    assert(barrel->model.base == objects + 0x4ac0 && jar->model.base == objects + 0x1be30);
    CollisionBody actor = {};
    hit(strong, &actor);
    hit(barrel, &actor);
    hit(jar, &actor);
    runTasks(0);
    assert(breaks == 2 && knocks == 1 && secondaryBodyCount == 1);
    assert((groups[0].flags & GroupDisabled) && (groups[2].flags & GroupDisabled));
    assert(strong->durability == 1 && strong->cooldown == 30);
    assert(freeShardSlot() == -1 && !opens);
    for (int i = 0; i < 16; ++i) {
        // Equal priorities run newest first. The jar takes ten slots.
        assert(shardSlots[i].prop == (i < 10 ? 2 : 0) && shardSlots[i].piece == i % 10);
        assert(shardSlots[i].task->velocity.y == -7.5f);
    }
    auto chips = (PropChips *)barrel->next;
    assert(chips->update == updatePropChips && chips->phase == 1 && !(chips->taskFlags & TaskActive));
    assert(chips->next->update == updatePropDust && ((PropDust *)chips->next)->frames == 59);
    hit(strong, &actor);
    runTasks(0);
    assert(!strong->source && strong->cooldown == 29 && strong->durability == 1 && dust == 30);
    assert(opens == 16 && released == 2);
    PropShard *first = shardSlots[0].task;
    assert(first->model.base == objects + 10 && first->model.legacy->path == legacyFiles[127]);
    assert(shardSlots[1].task->model.base == objects + 0x1b570);
    runTasks(0);
    assert(first->phase == 1 && first->frames == 180 && first->position.y == -92.5f);
    first->position.y = 1;
    runTasks(0);
    assert(first->position.y == -2.25f && first->velocity.y == -1.95f);
    first->normalX = 1;
    first->velocity.x = -1;
    first->flags = 1;
    runTasks(0);
    assert(!first->flags && first->position.x == 1);
    for (int i = 0; i < 193; ++i)
        runTasks(0);
    assert(!freeShardSlot() && shadows == 180 * 16 && dust == 59 * 30);
    assert(!strong->cooldown && !strong->model.rotation.y && taskCount == 19);
    collisionData = nullptr;
    teardown();
}

void checkBambooDisc()
{
    setup(1);
    createStageProps();
    assert(bambooCount == 10 && secondaryBodyCount == 30);
    updateBamboo();
    for (int i = 0; i < bambooCount; ++i) {
        Bamboo &plant = bamboo[i];
        assert(plant.state == 1 && plant.data == objects + bambooPlacements[i].offset[0]);
        assert(plant.full.geometry->index == i && !(plant.full.geometry->flags & GroupDisabled));
        assert(plant.shortened.geometry->index == i && (plant.shortened.geometry->flags & GroupDisabled));
        assert(plant.stump.geometry->index == i && (plant.stump.geometry->flags & GroupDisabled));
        assert(plant.full.geometry->type == 0 && plant.shortened.geometry->type == 1 && plant.stump.geometry->type == 2);
    }
    CollisionBody low = {}, high = {};
    low.category = high.category = 1;
    low.position.y = bamboo[0].full.geometry->origin.y - 300;
    high.position.y = bamboo[1].full.geometry->origin.y - 301;
    hit(&bamboo[0].full, &low);
    hit(&bamboo[1].full, &high);
    updateBamboo();
    assert(cuts == 2 && bamboo[0].state == 3 && bamboo[1].state == 2);
    assert(shardSlots[0].mode == 0 && shardSlots[1].mode == 2);
    assert(!(bamboo[0].stump.geometry->flags & GroupDisabled));
    assert(!(bamboo[1].shortened.geometry->flags & GroupDisabled));
    hit(&bamboo[1].shortened, &low);
    updateBamboo();
    assert(bamboo[1].delay == 30 && cuts == 2);
    bamboo[1].delay = 0;
    low.position.y = bamboo[1].shortened.geometry->origin.y;
    updateBamboo();
    assert(cuts == 3 && bamboo[1].state == 3 && shardSlots[2].mode == 1);
    runTasks(0);
    assert(shardSlots[0].task->model.base == objects + 0x1ce60);
    assert(shardSlots[1].task->model.base == objects + 0x1b250);
    assert(shardSlots[2].task->model.base == objects + 0x1f540);
    for (int i = 1; i < 210; ++i)
        runTasks(0);
    assert(freeShardSlot() == 3 && shardSlots[0].task->model.lightScale.w == 4);
    runTasks(0);
    assert(!freeShardSlot() && shardSlots[0].task->model.lightScale.w == 128);
    teardown();
}
