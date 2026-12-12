#include "audio.h"
#include "doors.h"
#include "legacy_files.h"
#include "model.h"
#include "results.h"
#include "screen.h"
#include "stage.h"
#include <cassert>
#include <cstring>

void beginStageTest(int stage);
void endStageTest();
unsigned gameFlags, missionFlags;
unsigned short stageEventFlags;
Actor *playerActors[2];
MissionStats missionStats[2];
static Actor player;
static Mission level;
static int clicks, doorSounds;

int playEffect(unsigned short sound, unsigned char source)
{
    assert(sound == 3129 && !source);
    return ++clicks;
}

void playPositionSound(unsigned short sound, const Vec4 *position)
{
    assert((sound == 3068 || sound == 3131) && position->w == 1);
    ++doorSounds;
}

signed char areaIsActive(const Vec4 *, const int *) { return 1; }

static void beginDoors(int stage, int layout, bool pal)
{
    beginStageTest(stage);
    drawStageModel = animateStageModel;
    mission = &level;
    playerActors[0] = level.player = &player;
    player = {};
    stageLayout = layout;
    gameFlags = pal ? Timing50Hz : 0;
    stageActive = missionFlags = clicks = doorSounds = 0;
    currentArea = -1;
    createDoors();
    assert(doorManager && keyDoors == doorManager && !doorManager->count);
    assert(doorManager->blockDelay == (pal ? 25 : 30));
}

static void endDoors()
{
    stageActive = stageSignals = 1;
    for (int i = 0; i < 4; ++i)
        runTasks(0);
    endStageTest();
}

static void checkZone()
{
    DoorZone zone = {0, 100, -80, -100, 80, 20};
    Vec4 p = {0, 0, 0, 1};
    assert(approachDoor(&p, nullptr) && insideDoorZone(&p, nullptr));
    assert(doorFacing(nullptr) == 5);
    float &yaw = player.lighting.rotation.y;
    yaw = 0.78539819f;
    assert(doorFacing(&player) == 1 && approachDoor(&p, &zone));
    yaw = -0.78539819f;
    assert(doorFacing(&player) == 3 && !approachDoor(&p, &zone));
    p.x = -1;
    assert(approachDoor(&p, &zone));
    player.stateFlags = 8;
    p.x = 5;
    assert(!approachDoor(&p, &zone) && insideDoorZone(&p, &zone));
    p.z = 100;
    assert(approachDoor(&p, &zone) && insideDoorZone(&p, &zone));
    p.z = 101;
    assert(!approachDoor(&p, &zone) && !insideDoorZone(&p, &zone));
    zone.axis = 1;
    p.z = -10;
    p.x = -120;
    yaw = 0;
    assert(approachDoor(&p, &zone) && insideDoorZone(&p, &zone));
    p.x = 120;
    p.z = 10;
    yaw = -2.3561945f;
    assert(doorFacing(&player) == 2 && approachDoor(&p, &zone));
    p.x = 121;
    assert(!approachDoor(&p, &zone) && !insideDoorZone(&p, &zone));
}

static unsigned faceMask(const StageTriangle &triangle)
{
    unsigned mask;
    memcpy(&mask, &triangle.a.w, 4);
    return mask;
}

void checkDoorMotion()
{
    beginDoors(0, 0, false);
    checkZone();
    endDoors();
    for (int pal = 0; pal < 2; ++pal) {
        for (int type = 0; type < 10; ++type) {
            beginDoors(3, 0, pal);
            struct {
                CollisionGroup group;
                StageTriangle faces[2];
            } g = {};
            g.group.count = 2;
            g.group.type = type;
            g.group.index = 3;
            g.group.flags = 0x40;
            unsigned original = 0x40002;
            memcpy(&g.faces[1].a.w, &original, 4);
            createStageDoor(&g.group);
            assert(doorManager->count == 1);
            Door &door = doorManager->doors[0];
            DoorZone zone = {0, 10, -10, -10, 10, 0};
            DoorDefinition definition = {};
            definition.zone = &zone;
            definition.travel = type >= 8 ? -60 : 60;
            definition.area = currentArea = 42;
            definition.sound = 3068;
            doorManager->definitions = &definition;
            door.definition = 0;
            door.first.position = door.second.position = {0, 0, 0, 1};
            player.lighting.rotation.y = 1.5f;
            player.position.x = 1;
            runTasks(0);
            assert(!doorManager->phase && !door.open);
            stageActive = 1;
            player.position.y = -101;
            runTasks(0);
            assert(!door.open);
            player.position.y = -100;
            bool alongX = type == 1 || type == 4 || type == 5 || type == 7 || type == 9;
            float &first = alongX ? door.first.position.x : door.first.position.z;
            float &second = alongX ? door.second.position.x : door.second.position.z;
            for (int frame = 1; frame <= 5; ++frame) {
                runTasks(0);
                assert(door.open && doorSounds == 1 && (g.group.flags & GroupDisabled));
                float distance = frame < 4 ? frame * 15 : 60;
                float half = distance > 30 ? distance - 30 : 0;
                if (type == 2 || type == 4)
                    assert(first == half && second == distance);
                else if (type == 3 || type == 5)
                    assert(first == -distance && second == -half);
                else {
                    assert(first == (type >= 8 ? -distance : distance));
                    assert(second == (type < 2 ? -distance : 0));
                }
            }
            currentArea = -1;
            int delay = pal ? 25 : 30;
            for (int i = 1; i <= 2 * delay; ++i) {
                runTasks(0);
                assert(door.open && doorSounds == 1);
                assert(bool(g.group.flags & GroupDisabled) == (i < delay));
                unsigned bit = i >= delay && i < 2 * delay ? 4 : 0;
                assert(faceMask(g.faces[0]) == bit && faceMask(g.faces[1]) == (original | bit));
            }
            for (int i = 0; i < 4; ++i)
                runTasks(0);
            assert(!door.open && doorSounds == 2 && !first && !second);
            endDoors();
        }
    }
}

static void tryKey(int stage, int layout, bool pal)
{
    DoorLock *lock = (DoorLock *)taskHead->next;
    assert(lock->update == updateDoorLock && lock->door->locked && lock->door->resettable);
    assert(lock->delay == (pal ? 75 : 90));
    for (int i = 0; i < (pal ? 76 : 91); ++i)
        runTasks(0);
    assert(lock->phase == 1 && !lock->delay);
    for (int i = 0; i < 4; ++i)
        runTasks(0);
    assert(lock->model.lightScale.x == 200 && lock->model.lightScale.y == 200);
    for (int i = 0; i < 4; ++i)
        runTasks(0);
    assert(lock->model.lightScale.z == 128 && !lock->phase);

    int (*use)(int) = stage == 2 ? stage2ItemAction : stage3ItemAction;
    if (stage == 2) {
        currentArea = 55;
        assert(lock->door->definition == 1 && !use(49));
        player.position = {950, -100, -3500, 1};
        assert(lock->model.legacy->path == legacyFiles[234]);
    } else {
        currentArea = layout == 2 ? 78 : 93;
        assert(lock->door->definition == (layout == 2 ? 18 : 33) && !use(49));
        player.position = layout == 2 ? Vec4{17050, -500, -4100, 1} : Vec4{6688, -500, -7550, 1};
        missionStats[0].character = layout == 2 ? 0 : 2;
        assert(!use(49));
        missionStats[0].character = layout;
        int files[3] = {244, 245, 243};
        assert(lock->model.legacy->path == legacyFiles[files[layout]]);
    }
    assert(use(48) == -1 && use(49) == 1 && !use(49) && !lock->door->locked);
    runTasks(0);
    runTasks(0);
    assert(clicks == 1);
    resetDoorLocks();
    assert(lock->door->locked && use(49) == 1);
    runTasks(0);
    assert(clicks == 1);
}

void checkDoorDisc(int stage)
{
    int expected = 0;
    switch (stage) {
    case 0: expected = 4; break;
    case 2: expected = 13; break;
    case 3: expected = 26; break;
    case 16: case 29: expected = 2; break;
    case 17: case 30: expected = 1; break;
    }
    for (int layout = 0; layout < (stage == 2 || stage == 3 ? 3 : 1); ++layout) {
        bool pal = layout == 1;
        beginDoors(stage, layout, pal);
        int groups = 0;
        for (int i = 0; i < collisionGroupCount; ++i) {
            CollisionGroup *group = BOH_GROUP(i);
            if (group->flags & 0x40) {
                ++groups;
                createStageDoor(group);
            }
        }
        // The dispatcher excludes these slots even with door groups present.
        if (stage == 19 || stage == 27)
            assert(groups == 4);
        else if (stage == 28)
            assert(groups == 2 && !doorManager->definitions);
        else
            assert(groups == expected);
        assert(doorManager->count == expected);
        for (int i = 0; i < expected; ++i) {
            Door &door = doorManager->doors[i];
            DoorDefinition &def = doorManager->definitions[door.definition];
            assert(door.type == door.geometry->type && door.definition == door.geometry->index);
            assert(door.first.position.x == def.x && door.first.position.y == def.y);
            assert(door.first.position.z == def.z && door.first.rotation.y == def.yaw);
            assert(door.first.base == stageObjectData + def.offset && door.first.legacy->path);
            if (door.type < 6) {
                assert(door.second.position.x == def.secondX && door.second.position.z == def.secondZ);
                assert(door.second.base == stageObjectData + def.secondOffset && door.second.legacy->path);
            }
        }
        if ((stage == 2 && !layout) || stage == 3)
            tryKey(stage, layout, pal);
        else
            assert(taskCount == 3);
        endDoors();
    }
}
