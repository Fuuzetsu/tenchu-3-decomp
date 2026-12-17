#include "continue.h"
#include "save.h"
#include "stage_callbacks.h"
#include "test_view.h"
#include "camera_control.h"
#include "pause.h"
#include "actor_events.h"
#include "area_lights.h"
#include "audio.h"
#include "fade.h"
#include "block_pool.h"
#include "blood_effects.h"
#include "body_list.h"
#include "screen.h"
#include "stage_items.h"
#include "stage_transition.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_scenery.h"
#include <cassert>
#include <initializer_list>

unsigned repeatButtons[2], stageSignals, activeAreaMask;
int stageActive;
signed char stage7CurrentArea;
static unsigned char objects[1500000];
unsigned char *stageObjectData = objects;
static ModelLighting *mesh[32];
static int files[32], loads, releases, draws, advanced, bounds, inArea;
static int rolls;
static constexpr float degree = 0.017453292f;
static Actor player;
static Mission active;
static ActorType type;
Actor *playerActors[] = {&player, nullptr};
ActorType *actorTypes[114];
unsigned char *stageEffectData = objects;
unsigned char loadedAreas[8];
unsigned short stageEventFlags, stageLayout;
float nearestEnemyDistance[2];
static int marks, pickups, actorDraws, channels, blends;

int loadActorModel(ModelLighting *model, int id, int option)
{
    assert(!option);
    mesh[loads] = model;
    files[loads++] = id;
    model->modelId = id;
    return 1;
}
void initModelAnimation(ModelLighting *model, int bank, int clip)
{
    model->frame = clip;
    if (model->modelId == 66)
        assert(bank == 66 && clip == 2);
    else if (model->modelId == 20)
        assert(bank == 20 && clip == 10);
    else if (model->modelId == 25 && clip == 2)
        assert(bank == 89);
    else
        assert(bank == 84 && (clip == 53 || clip == 54 || clip == 57));
}
void playModelChannel(ModelLighting *, int channel, int key, int option)
{
    assert(!option && key == (channel ? 5 : 2));
    ++channels;
}
int blendModelChannel(ModelLighting *model, int channel, int key, float duration)
{
    assert(!channel && !duration && key == (model->modelId == 3));
    return ++blends;
}
int drawActorModel(ModelLighting *, int mode) { assert(mode == 2); return ++actorDraws; }
void addBloodMark(const Vec4 *p, const Vec4 *normal, float ground, short surface)
{
    assert(!ground && surface == 3 && normal->y == -1);
    assert((p->x == 15234 && p->y == -510) || (p->x == 3263 && p->y == -115));
    ++marks;
}
WorldItem *spawnStagePickup(const Vec4 *p, int code)
{
    assert(p->x == 3314 && p->z == -3206 && code == 10049);
    ++pickups;
    return nullptr;
}

signed char areaIsActive(const Vec4 *, int *) { return inArea; }
float randomUnit() { ++rolls; return 0; }
void initLegacyItem(ModelLighting *model, const int *offset, unsigned variant, int file, signed char mode)
{
    if (offset) {
        auto *p = (const unsigned char *)offset;
        assert(p >= objects && p < objects + sizeof(objects));
    }
    assert(!variant && mode == 1 && loads < 32);
    mesh[loads] = model;
    files[loads++] = file;
}
void releaseLegacyModel(ModelLighting *model)
{
    for (int i = 0; i < loads; ++i) {
        if (mesh[i] == model) {
            mesh[i] = nullptr;
            ++releases;
            return;
        }
    }
    assert(false);
}
void releaseActorModel(ModelLighting *) { ++releases; }
int advanceModelAnimation(ModelLighting *) { return ++advanced; }
void updateModelBounds(ModelLighting *) { ++bounds; }
int drawModel(ModelLighting *, int mode)
{
    ++draws;
    assert((mode == 2 || mode == 0x802) && draws == bounds);
    return 1;
}

static void begin()
{
    resourcePool.init(resourceMemory, ResourceBytes, resourceBitmap, ResourceBlockSize,
                      resourceEntries, ResourceSlots);
    initTasks();
    stageSignals = missionFlags = activeAreaMask = stage7CurrentArea = 0;
    loads = releases = draws = advanced = bounds = rolls = inArea = 0;
    marks = pickups = actorDraws = channels = blends = 0;
    mission = &active;
    mission->player = &player;
    stageEventIndex = stageLayout = stageEventFlags = gameFlags = 0;
    gameMode = InMission;
    stageActive = 1;
}

static void closeStage()
{
    stageSignals = EndStage;
    stageActive = 0;
    runTasks(0);
    assert(!releases);
    runTasks(0);
    assert(releases == loads && taskCount > 2);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

static void lamps()
{
    for (int stage : {3, 6, 29}) {
        begin();
        if (stage == 3) createStage3Lamps();
        if (stage == 6) createStage6Lamps();
        if (stage == 29) createStage29Lamps();
        assert(loads == (stage == 3 ? 9 : stage == 6 ? 10 : 7));
        stageActive = 0;
        runTasks(0);
        assert(!draws && !rolls);
        stageActive = 1;
        if (stage != 29) {
            runTasks(0);
            assert(!draws && !rolls);
        }
        activeAreaMask = 0x20000;
        runTasks(0);
        assert(draws == loads && rolls == 2 * loads);
        assert(mesh[0]->rotation.y > 0);
        if (stage == 6)
            assert(mesh[0]->rotation.x > 0 && mesh[0]->rotation.y == mesh[9]->rotation.y);
        else
            assert(mesh[loads - 1]->rotation.y == 4 * mesh[0]->rotation.y);
        float previous = mesh[0]->rotation.y;
        runTasks(1);
        assert(draws == 2 * loads && mesh[0]->rotation.y == previous);
        runTasks(0);
        assert(draws == 3 * loads && rolls == 2 * loads && mesh[0]->rotation.y > previous);
        closeStage();
    }
}

static void gears()
{
    begin();
    createStage7Gears();
    assert(loads == 4 && taskCount == 4);
    runTasks(0);
    assert(!draws);
    for (int i = 0; i < 4; ++i) {
        assert(files[i] == 388 + i);
        assert(mesh[i]->rotation.x == (i & 1 ? -degree : degree));
    }
    runTasks(1);
    assert(draws == 4 && mesh[0]->rotation.x == degree);
    stage7CurrentArea = 18;
    runTasks(0);
    assert(draws == 8 && mesh[0]->rotation.x == 2 * degree);
    closeStage();

    begin();
    createStage7LargeGear();
    runTasks(0);
    assert(loads == 10 && !draws);
    for (int area : {1, 12}) {
        stage7CurrentArea = area;
        runTasks(0);
        runTasks(1);
        for (int i = 0; i < 10; ++i) {
            assert(files[i] == 375 + i);
            int axis = i < 6 ? 1 : 0;
            int sign = i == 1 || i == 4 || i == 5 || i == 6 || i == 8 ? -1 : 1;
            assert(mesh[i]->rotationAxis[axis] == sign * degree * (area == 1 ? 1 : 2));
            assert(!mesh[i]->rotationAxis[1 - axis]);
        }
    }
    assert(draws == 40);
    closeStage();
}

static void scenery()
{
    begin();
    createStage1Door();
    createStage2Doors();
    createStage2Props();
    createStage4Locks();
    createStage8Fence();
    createStage26Grass();
    CollisionGroup group = {};
    assert(handleProp9(&group) == 1 && (group.flags & GroupDisabled));
    group.index = 1;
    assert(handleProp9(&group) == 1);
    assert(loads == 19);
    for (int i = 0; i < 4; ++i)
        assert(files[i] == 206 + i && mesh[i]->position.x == 22200 && !mesh[i]->position.w);
    assert(files[4] == 221 && files[5] == 223 && files[8] == 325 && files[18] == 432);
    runTasks(0);
    assert(draws == 10);
    activeAreaMask = 0x280;
    inArea = 1;
    missionFlags = 2;
    runTasks(0);
    assert(draws == 10 + 19);
    missionFlags = 1;
    runTasks(0);
    assert(draws == 10 + 19 + 9);
    closeStage();

    begin();
    auto *mechanism = (StageMechanism *)createTask(releaseStageMechanism, 7000, sizeof(StageMechanism), "Prop");
    auto *actor = (Actor *)createTask(releaseSceneryActor, 9400, sizeof(Actor), "Boss");
    mesh[loads++] = &mechanism->model;
    runTasks(0);
    assert(mechanism->phase == 1 && actor->phase == 1 && releases == 2);
    runTasks(0);
    runTasks(0);
    assert(taskCount == 2);
}

static void figures()
{
    begin();
    createStage3Npc();
    createStage4Bodies();
    createStage5Npc();
    assert(channels == 4 && blends == 2 && loads == 5);
    assert(files[0] == 24 && files[1] == 3 && files[2] == 16 && files[3] == 326 && files[4] == 72);
    assert(mesh[0]->position.w == 1 && mesh[0]->rotation.y > 3.12f);
    runTasks(0);
    assert(!actorDraws && !draws && !marks);
    stageEventIndex = 1;
    runTasks(0);
    assert(actorDraws == 1 && !marks);
    inArea = 1;
    stageEventIndex = 2;
    runTasks(0);
    assert(actorDraws == 5 && !draws && marks == 1);
    activeAreaMask = 0x1000;
    runTasks(1);
    assert(actorDraws == 9 && draws == 1 && marks == 1);
    missionFlags = 1;
    runTasks(0);
    assert(actorDraws == 10 && draws == 1 && marks == 1);
    closeStage();

    for (int layout : {0, 1, 2}) {
        begin();
        stageLayout = layout;
        createStage7Actors();
        bool kiku = layout != 1;
        assert(loads == 3 + kiku);
        runTasks(0);
        assert(actorDraws == kiku && draws == 3);
        assert(mesh[kiku]->position.y == (kiku ? -6088 : -6400));
        stageEventIndex = 1;
        runTasks(0);
        assert(actorDraws == 2 * kiku && draws == 6 && mesh[kiku]->position.y == -6400);
        if (kiku)
            assert(files[0] == 66 && mesh[0]->position.y == -6750.356f);
        gameMode = InCutscene;
        runTasks(1);
        assert(actorDraws == 2 * kiku && draws == 9);
        closeStage();
    }
}

static void bosses()
{
    actorTypes[30] = actorTypes[36] = &type;
    type.radius = 40;
    type.height = -180;
    type.category = 1000;
    begin();
    initBodyLists();
    createStage0Boss();
    assert(!actorBodyCount && files[0] == 20);
    stageEventIndex = 1;
    loadedAreas[0] = 1;
    runTasks(0);
    assert(!actorBodyCount);
    loadedAreas[0] = 0;
    nearestEnemyDistance[0] = 1e6f;
    runTasks(0);
    assert(actorBodyCount == 1 && actorBodies[0]->radius == 40 && nearestEnemyDistance[0] < 1e6f);
    Actor *boss = (Actor *)actorBodies[0];
    boss->source = &player;
    runTasks(0);
    assert(!boss->source && actorBodyCount == 1 && !stageEventFlags);
    boss->source = &player;
    boss->contactType = 1;
    gameFlags = GamePaused;
    runTasks(1);
    assert(advanced == 2 && actorDraws == 3);
    assert(!actorBodyCount && stageEventFlags == 0x2000);
    stageEventIndex = 2;
    runTasks(0);
    assert(boss->releasePhase == 1);
    closeStage();

    for (int path : {0, 1, 2}) {
        begin();
        initBodyLists();
        createStage2Boss();
        assert(actorBodyCount == 1 && files[0] == 25);
        boss = (Actor *)actorBodies[0];
        stageEventIndex = 1;
        player.position = {};
        boss->source = &player;
        runTasks(0);
        assert(!boss->source && actorBodyCount == 1 && !stageEventFlags);
        if (path) {
            player.position = path == 1 ? Vec4{3100, -610, -3450, 1} : Vec4{3000, 0, -3900, 1};
            boss->source = &player;
            runTasks(0);
            assert(!actorBodyCount && stageEventFlags == 0x400 && boss->lighting.frame == 57);
        }
        stageEventIndex = 2;
        runTasks(0);
        assert(!actorBodyCount && pickups == 1 && marks == 1 && !actorDraws);
        assert(boss->releasePhase == 1 && boss->lighting.frame == 54);
        inArea = 1;
        runTasks(1);
        assert(pickups == 1 && marks == 1 && actorDraws == 1);
        closeStage();
    }
}

signed char currentArea;
Stage4Group stage4Groups[2];
LightVolume lightVolumes[VolumeCount];
unsigned activeEnemyVolumes;
static int allowTransition, transition, sounds, fade;
static FadeMode fadeMode;

void startFade(int frames, FadeMode mode) { fade = frames; fadeMode = mode; }
void playActorSound(unsigned short id, CollisionBody *body)
{
    assert(id == 35 && body->category == 20000);
    ++sounds;
}
void playPositionSound(unsigned short id, const Vec4 *p)
{
    if (id == 0xcb8)
        assert(p == &mesh[0]->position || p == &mesh[1]->position);
    else
        assert((id == 0xbfb || id == 0xc73 || id == 0xc9d || id == 0xca2) && p == &mesh[0]->position);
    ++sounds;
}
int beginAreaTransition(int frames, unsigned short index, unsigned short flags)
{
    assert(frames == ((gameFlags & Timing50Hz) ? 25 : 30) && !flags);
    transition = index;
    return allowTransition;
}

static void doors()
{
    for (int i : {0, 1}) {
        begin();
        CollisionGroup group = {};
        currentArea = 45 + i;
        if (i)
            gameFlags = Timing50Hz;
        assert(handleProp2(&group, i) && loads == 1 && files[0] == 231 + i);
        float y = mesh[0]->position.y;
        sounds = transition = allowTransition = 0;
        player.rotation.y = -1.5f;
        player.stateFlags = 4;
        runTasks(0);
        assert(!draws);
        inArea = 1;
        runTasks(0);
        player.stateFlags = 0;
        player.rotation.y = 1.5f;
        runTasks(0);
        assert(!transition && draws == 2);
        player.rotation.y = -1.5f;
        runTasks(0);
        assert(transition == i + 1 && !sounds && !group.flags);
        allowTransition = 1;
        runTasks(0);
        assert(sounds == 1 && group.flags == GroupDisabled);
        runTasks(1);
        assert(mesh[0]->position.y == y);
        runTasks(0);
        assert(mesh[0]->position.y == y - 2);
        for (int n = 0; n < 30; ++n)
            runTasks(0);
        assert(mesh[0]->position.y == (i ? -543.4417f : -545.5515f));
        currentArea = 0;
        runTasks(0);
        assert(!group.flags && mesh[0]->position.y == y && sounds == 1);
        assert(handleProp2(&group, 2) && loads == 1 && group.flags == GroupDisabled);
        closeStage();
    }

    for (int layout : {0, 1, 2}) {
        begin();
        initBodyLists();
        CollisionGroup group = {};
        group.index = 3;
        stageLayout = layout;
        createStage29Prop(&group);
        assert(loads == 2 && files[0] == 466 && files[1] == 466);
        assert(mesh[0]->position.z == -5676 && mesh[1]->position.z == -5812);
        currentArea = layout == 2 ? 47 : 1;
        runTasks(0);
        runTasks(1);
        assert(draws == 4 && !group.flags);
        currentArea = 47;
        missionFlags = 1;
        runTasks(0);
        assert(draws == 6 && !group.flags);
        runTasks(0);
        assert(draws == 6 && group.flags == GroupDisabled);
        closeStage();
    }
}

static void walls()
{
    begin();
    initBodyLists();
    CollisionGroup wall = {}, light = {};
    assert(!handleProp4(&wall, 2) && handleProp4(&wall, 4));
    light.min = {1, -40, 2, 1};
    light.max = {21, 30, 32, 1};
    assert(handleProp4(&light, 5));
    assert(secondaryBodyCount == 1 && files[0] == 323);
    CollisionBody *body = secondaryBodies[0];
    assert(body->radius == 10 && body->height == -60 && body->position.x == 11);
    assert(body->position.y == 30 && body->position.z == 17);
    body->source = &player;
    sounds = fade = 0;
    loadedAreas[1] = 2;
    runTasks(0);
    assert(wall.flags == GroupDisabled && body->source == &player);
    missionFlags = 2;
    loadedAreas[1] = 0x82;
    runTasks(0);
    assert(!wall.flags && !body->source && !activeEnemyVolumes);
    body->source = &player;
    body->contactType = 1;
    runTasks(0);
    assert(activeEnemyVolumes == 0x10001 && stage4Groups[0].mask == 1);
    assert(lightVolumes[0].mask == 0x80000000 && light.flags == GroupDisabled);
    assert(!secondaryBodyCount && fade == 15 && fadeMode == FromHalfBlack && sounds == 1);
    runTasks(0);
    assert(activeEnemyVolumes == 0x10000 && !draws);
    closeStage();

    for (int rate : {0, 1}) {
        begin();
        initBodyLists();
        wall = {};
        stageLayout = 2;
        assert(handleProp4(&wall, 6) && wall.flags == GroupDisabled && !loads);
        stageLayout = 1;
        wall.flags = 0;
        gameFlags = rate ? Timing50Hz : 0;
        assert(handleProp4(&wall, 6) && files[0] == 324);
        body = secondaryBodies[0];
        body->source = &player;
        body->contactType = 1;
        player.damageFlags = 0x10000;
        runTasks(0);
        assert(body->source && !draws);
        activeAreaMask = 0x1000;
        runTasks(0);
        assert(!body->source && !wall.flags && draws == 1);
        body->source = &player;
        player.damageFlags = 0xb0004;
        runTasks(0);
        runTasks(0);
        assert(!body->source && wall.flags == GroupDisabled && draws == 2);
        assert(fadeMode == FromWhite && fade == (rate ? 50 : 60));
        closeStage();
    }
}

SaveBuffer gameSave;
static int cameraId, effects, faded, ceilingHits, ceilingShakes;
static unsigned char *cameraDone;
void startCameraEvent(int player, int id, unsigned char *finished, Vec4 *eye, unsigned char skip)
{
    assert(!player && !skip && !*finished && eye == &stage7CameraEye);
    cameraDone = finished;
    cameraId = id;
}
void endCameraEvent(int player)
{
    assert(!player && cameraId && *cameraDone);
    cameraId = 0;
}
int playEffect(unsigned short id, unsigned char source)
{
    assert(!source);
    if (id == 0xca3)
        ++ceilingHits;
    else
        assert(id == 0xca2 || id == 0xc9e || id == 0x3f4);
    return ++effects;
}
int fadeComplete() { return faded; }

static void passage()
{
    begin();
    initView();
    stageEffectFlags = 0;
    currentArea = 59;
    assert(!checkStage7Zone());
    currentArea = 70;
    assert(!checkStage7Zone());
    currentArea = 60;
    player.position = {1209, -1750, -2000, 1};
    assert(!checkStage7Zone());
    player.position.x = 1210;
    assert(checkStage7Zone() && stageEffectFlags == 1);
    player.position = player.stagePosition = player.lighting.position = {1250, -1750, -2000, 1};
    CollisionGroup group = {};
    group.index = 16;
    sounds = 0;
    createRevolvingWall(&group);
    runTasks(0);
    assert(!cameraId && files[0] == 402);
    stageEffectFlags |= 0x80000400;
    runTasks(0);
    assert(cameraId == 1 && !sounds);
    for (int i = 0; i < 30; ++i)
        runTasks(0);
    assert(!sounds && mesh[0]->rotation.y == 0);
    for (int i = 0; i < 60; ++i)
        runTasks(0);
    assert(sounds == 2 && loads == 1 && player.position.y == -1750);
    assert(absoluteValue(player.position.x - 1450.0f) < 0.01f);
    assert(absoluteValue(player.position.z + 2000.0f) < 0.01f);
    runTasks(0);
    assert(stageEffectFlags == 0x80000401);
    *cameraDone = 1;
    runTasks(0);
    assert(!cameraId && stageEffectFlags == 0x400);
    closeStage();
}

static void ceiling()
{
    begin();
    gameSave.data.difficulty = 1;
    currentArea = 68;
    stageEffectFlags = 0;
    createCeilingTrap();
    assert(files[0] == 419 && mesh[0]->position.y == -5450);
    inArea = 1;
    runTasks(1);
    assert(!draws && bounds == 1);
    inArea = 0;
    for (int i = 0; i < 122; ++i)
        runTasks(0);
    assert(effects == 1 && ceilingShakes == 16);
    runTasks(0);
    assert(effects == 2 && ceilingShakes == 17);
    for (int i = 0; i < 1800 && !(stageEffectFlags & 0x40000000); ++i)
        runTasks(0);
    player.playerIndex = 0;
    assert(stage7ActorResponse(&player, nullptr, nullptr) == 2);
    runTasks(0);
    assert(cameraId == 11 && stageEffectFlags == 0x60000000 && ceilingShakes == 41);
    for (int i = 0; i < 100; ++i)
        runTasks(0);
    assert(ceilingHits == 1 && mesh[0]->position.y == -3750);
    *cameraDone = 1;
    runTasks(0);
    assert(!cameraId);
    closeStage();

    begin();
    effects = 0;
    currentArea = 67;
    createCeilingTrap();
    inArea = 1;
    for (int i = 0; i < 62; ++i)
        runTasks(0);
    assert(draws == 62 && !effects);
    runTasks(0);
    assert(draws == 62 && !releases);
    runTasks(0);
    assert(releases == 1);

    begin();
    currentArea = 77;
    gameSave.data.difficulty = 0;
    player.health = 0;
    createCeilingTrap();
    inArea = 1;
    runTasks(0);
    assert(!effects && draws == 1);
    stageSignals = 16;
    runTasks(0);
    assert(draws == 2);
    faded = 1;
    runTasks(0);
    runTasks(0);
    runTasks(0);
    assert(draws == 3 && releases == 1 && !effects);
}

static int shakes, checkpoints;
void requestCheckpoint() { ++checkpoints; }
void shakeCamera(int player, int index, int type, const Vec4 *p)
{
    assert(player == -1 && !type && p == &mesh[0]->position);
    if (files[0] == 419) {
        assert(index >= 0 && index <= 2);
        ++ceilingShakes;
        return;
    }
    assert(index == (files[0] == 386 ? 0 : 1));
    ++shakes;
}

static void sealGates()
{
    for (int layout : {0, 1, 2}) {
        begin();
        currentArea = 0;
        stageLayout = layout;
        CollisionGroup wall = {};
        assert(!handleProp5(&wall, 9));
        assert(handleProp5(&wall, layout == 1 ? 1 : 0));
        runTasks(0);
        assert((wall.flags == GroupDisabled) == (layout != 2));
        float y = mesh[0]->position.y;
        stageEventIndex = 2;
        runTasks(0);
        assert(!wall.flags && (layout == 2 ? mesh[0]->position.y == y : mesh[0]->position.y > y));
        closeStage();
    }

    begin();
    CollisionGroup gate = {};
    stageEventFlags = 1;
    gate.type = 3;
    player.bag.size = 0;
    sounds = shakes = checkpoints = 0;
    assert(handleProp5(&gate, 1) && files[0] == 347);
    runTasks(0);
    assert(!gate.flags && !sounds);
    player.bag.size = 1;
    player.bag.slots[0].item = 52;
    player.bag.slots[0].count = 1;
    runTasks(0);
    float closed = mesh[0]->position.y;
    assert(gate.flags == GroupDisabled && sounds == 1);
    runTasks(1);
    assert(mesh[0]->position.y == closed);
    for (int i = 0; i < 30; ++i)
        runTasks(0);
    assert(shakes == 1 && checkpoints == 1);
    float open = mesh[0]->position.y;
    currentArea = 29;
    runTasks(0);
    assert(!gate.flags && mesh[0]->position.y == open + 2);
    for (int i = 0; i < 30; ++i)
        runTasks(0);
    assert(shakes == 2 && checkpoints == 2 && sounds == 2 && mesh[0]->position.y == closed);
    closeStage();

    begin();
    initBodyLists();
    stageLayout = 1;
    gate = {};
    gate.type = 1;
    currentArea = 1;
    stageEventFlags = 0x1f00;
    sounds = shakes = checkpoints = fade = 0;
    assert(handleProp5(&gate, 4) && files[0] == 350);
    CollisionGroup stones[3] = {};
    for (int i = 0; i < 3; ++i) {
        stones[i].type = i + 1;
        stones[i].origin.z = 100.0f * i;
        stones[i].max.y = 40;
        assert(handleProp5(&stones[i], 8) && files[i + 1] == 356);
        assert(mesh[i + 1]->position.z == 100.0f * i);
        CollisionBody *body = secondaryBodies[0];
        assert(body->height == -80);
        body->source = &player;
        body->contactType = 1;
        runTasks(0);
        assert(!secondaryBodyCount && stones[i].flags == GroupDisabled);
        assert(!(stageEventFlags & (0x200 << i)) && fade == 15 && fadeMode == FromWhite);
        if (i != 2)
            assert(!gate.flags);
    }
    runTasks(0);
    assert(stageEventFlags == 0x1100 && gate.flags == GroupDisabled && sounds == 4);
    for (int i = 0; i < 30; ++i)
        runTasks(0);
    currentArea = 28;
    for (int i = 0; i < 30; ++i)
        runTasks(0);
    assert(!gate.flags && sounds == 5 && checkpoints == 2 && shakes == 1);
    closeStage();
}

static void guillotines()
{
    begin();
    initBodyLists();
    createStage7Traps();
    assert(actorBodyCount == 2 && loads == 2 && files[0] == 418);
    StageMechanism *first = (StageMechanism *)actorBodies[0];
    StageMechanism *second = (StageMechanism *)actorBodies[1];
    if (first->slot) {
        StageMechanism *tmp = second;
        second = first;
        first = tmp;
    }
    assert(!first->timer && second->timer == 120);
    assert(first->shape == 3 && first->damage == 10 && first->segmentRadius == 200);
    int serial = first->serial;
    sounds = 0;
    stageLayout = 1;
    player.areaLayer = 6;
    stage7CurrentArea = 10;
    runTasks(0);
    assert(!sounds && !draws && second->timer == 120);
    stageEventIndex = 2;
    runTasks(0);
    assert(sounds == 1 && draws == 2 && second->timer == 119);
    assert(first->segmentStart.x == 2400 && first->segmentEnd.x == 2800);
    assert(first->segmentStart.y == -5345.5f && first->segmentEnd.y == -5545.5f);
    player.areaLayer = 5;
    runTasks(0);
    assert(first->model.position.y == -5642.5f && first->position.y == -5645.5f);
    assert(first->segmentStart.y == -5345.5f && draws == 2);
    player.areaLayer = 6;
    stage7CurrentArea = 0;
    for (int i = 0; i < 50 && first->phase == 1; ++i)
        runTasks(0);
    assert(first->position.y == -4725 && first->timer == 60 && draws == 2);
    for (int i = 0; i < 60; ++i)
        runTasks(0);
    assert(first->serial == serial && !first->timer);
    runTasks(0);
    assert(first->serial != serial && first->phase == 3 && sounds == 1);
    for (int i = 0; i < 231; ++i)
        runTasks(0);
    assert(first->timer == 120 && !first->phase && first->position.y == -5645.5f);
    assert(sounds == 2 && second->phase == 3);
    inArea = 1;
    player.position.y = -5501;
    runTasks(1);
    assert(draws == 2);
    player.position.y = -5500;
    runTasks(1);
    assert(draws == 4 && first->timer == 120);
    closeStage();
    assert(!actorBodyCount);

    for (int layout : {0, 1}) {
        begin();
        CollisionGroup a = {}, b = {};
        a.index = 26;
        b.index = 27;
        stageLayout = layout;
        createStage7Gate(&a);
        createStage7Gate(&b);
        assert(files[0] == 422 && files[1] == 423);
        inArea = 1;
        runTasks(0);
        assert(draws == 1 - layout && b.flags == GroupDisabled);
        stageEventIndex = 1;
        runTasks(1);
        assert(!b.flags && !!a.flags == !!layout);
        missionFlags = 1;
        runTasks(0);
        assert(!!b.flags == !layout);
        stageEventIndex = 3;
        runTasks(0);
        assert(!a.flags && b.flags == GroupDisabled);
        missionFlags = 2;
        runTasks(0);
        assert(!a.flags && !b.flags);
        closeStage();
    }
}

int stage7ZoneState[16];
StageActors stageActors;
static int rumbles;
void vibrate(int player, short small, short large, int frames)
{
    assert(!player && small == 1 && large == 60 && frames == 5);
    ++rumbles;
}

// Supply one map cell per floor. The real stage queries choose the
// floor, then test the two shipped trap volumes for that cell.
static unsigned zoneResponse(signed char area, unsigned char playerIndex, Vec4 position)
{
    struct {
        AreaMap map;
        signed char cell;
    } room = {};
    room.map.width = room.map.cellSize = 10000;
    room.map.minZ = -10000;
    room.map.layers = 1;
    room.map.layerHeight = 9000;
    room.map.layerOffsets[0] = sizeof(AreaMap);
    room.cell = area;
    for (int i = 0; i < 4; ++i)
        areaMaps[i] = &room.map;
    player.position = position;
    player.playerIndex = playerIndex;
    unsigned result = stage7ActorResponse(&player, nullptr, nullptr);
    for (int i = 0; i < 4; ++i)
        areaMaps[i] = nullptr;
    return result;
}

static void trapdoors()
{
    for (int side : {0, 1}) {
        begin();
        stageEffectFlags = 0;
        rumbles = sounds = 0;
        inArea = 1;
        CollisionGroup cover = {};
        cover.index = side;
        assert(handleProp7(&cover) && files[0] == 396 + side);
        assert(!zoneResponse(80, 0, {3150, -627, -1000, 1}));
        assert(!stage7ZoneState[0] && !stage7ZoneState[1]);
        assert(!zoneResponse(80, side ? 2 : 0, {3250.0f + side, -627.5f, -1000, 1}));
        assert(stage7ZoneState[side] == (side ? 1 : 2) && !stage7ZoneState[!side]);
        mesh[0]->lightScale.w = 40;
        runTasks(0);
        assert(rumbles == 1 - side);
        runTasks(0);
        assert(mesh[0]->position.y == (side ? -637.5f : -634.5f));
        if (!side)
            assert(mesh[0]->lightScale.x == 133 && mesh[0]->lightScale.z == 133);
        for (int i = 0; i < 29; ++i)
            runTasks(0);
        assert(!sounds && !cover.flags && mesh[0]->position.y == -637.5f);
        runTasks(0);
        assert(cover.flags == GroupDisabled && sounds == 1 && mesh[0]->position.y == -627.5f);
        for (int i = 0; i < 30; ++i)
            runTasks(0);
        assert(mesh[0]->position.y == -337.5f && !mesh[0]->lightScale.w);
        int total = draws;
        runTasks(1);
        runTasks(0);
        assert(total == draws && !stage7ZoneState[side]);
        closeStage();
    }
}

static void lift()
{
    begin();
    inArea = 1;
    currentArea = 32;
    player.areaLayer = 6;
    sounds = shakes = 0;
    CollisionGroup lower = {}, upper = {};
    lower.index = 28;
    upper.index = 31;
    assert(handleProp7(&lower) && handleProp7(&upper) && files[0] == 385);
    runTasks(0);
    assert(lower.flags == GroupDisabled && !upper.flags && !cameraId);
    player.areaLayer = 5;
    runTasks(0);
    assert(!lower.flags && upper.flags == GroupDisabled && cameraId == 12);
    assert(controlLocks == 9 && stageActors.playerLockFlags == 1);
    for (int i = 0; i < 25; ++i)
        runTasks(0);
    assert(mesh[0]->position.y == -2050.5f && sounds == 1 && shakes == 1 && controlLocks);
    *cameraDone = 1;
    runTasks(0);
    assert(!controlLocks && !cameraId && stageEffectFlags == 0x1000);
    currentArea = 73;
    for (int i = 0; i < 25; ++i)
        runTasks(0);
    assert(lower.flags == GroupDisabled && !upper.flags && !stageEffectFlags);
    assert(sounds == 2 && shakes == 2 && mesh[0]->position.y == -2353.5f);
    closeStage();
}

static void gearTraps()
{
    for (int trio : {0, 1}) {
        begin();
        CollisionGroup group = {};
        group.index = 32;
        assert(handleProp7(&group) && !loads);
        group.index = 29 + trio;
        assert(handleProp7(&group) && loads == 2 + trio && group.flags == GroupDisabled);
        sounds = shakes = 0;
        gameSave.data.difficulty = 1;
        player.flags = 0;
        controlLocks = 0;
        stageEffectFlags = 0;
        stage7CurrentArea = 9;
        const signed char area = trio ? 78 : 79;
        Vec4 contact = trio ? Vec4{2500, -3580, -200, 1} : Vec4{1900, -3200, -300, 1};
        assert(!zoneResponse(area, trio ? 2 : 0, contact));
        assert(stageEffectFlags == (trio ? 0x40000u : 0x2020000u));
        runTasks(0);
        assert(!group.flags && draws == 2 + trio);
        assert(cameraId == (trio ? 0 : 13) && !!controlLocks == !trio);
        assert(!!(player.flags & ActorRemoved) == !trio);
        int frames = trio ? 130 : 70;
        for (int i = 0; i < frames; ++i)
            runTasks(0);
        assert(mesh[0]->position.z == (trio ? -75 : 75));
        assert(mesh[1]->position.z == (trio ? -625 : -475));
        if (trio)
            assert(mesh[2]->position.x == 3025);
        assert(!sounds && !zoneResponse(area, trio ? 2 : 0, contact));
        runTasks(0);
        assert(sounds == 1 && shakes == !trio && zoneResponse(area, 0, contact) == 2);
        for (int i = 0; i < 180; ++i)
            runTasks(0);
        assert(!stageEffectFlags);
        for (int i = 0; i < frames; ++i)
            runTasks(0);
        assert(group.flags == GroupDisabled && mesh[0]->position.z == 250);
        assert(mesh[1]->position.z == (trio ? -950 : -650));
        if (trio)
            assert(mesh[2]->position.x == 3350);
        closeStage();
        cameraId = 0;
    }
}

int main()
{
    lamps();
    gears();
    scenery();
    figures();
    bosses();
    doors();
    walls();
    sealGates();
    guillotines();
    passage();
    ceiling();
    trapdoors();
    lift();
    gearTraps();
}
