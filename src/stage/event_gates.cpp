#include "game_state.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "stage.h"
#include "stage_callbacks.h"
#include "stage_props.h"

struct GatePosition {
    float x, y, z;
};

DATA_SECTION GatePosition stage4GatePositions[] = {
    {10220.02f, -3806.396f, -9890.999f},
    {10365.022f, -3783.6833f, -9899.105f},
    {10220.02f, -3806.396f, -9890.999f}
};
DATA_SECTION GatePosition stage30GatePositions[] = {
    {3108, -1655, -1995}, {3108, -1655, -2205}
};

#define SET_GATE(prop, point, angle) \
    prop->model.position.x = FLOAT_COMPONENT(point.x); \
    prop->model.position.y = FLOAT_COMPONENT(point.y); \
    prop->model.position.z = FLOAT_COMPONENT(point.z); \
    prop->model.rotation.y = angle

#define CHECK_GATE() \
    StagePropTask *prop = (StagePropTask *)task; \
    if (stageSignals & EndStage) { \
        prop->phase = 0; \
        prop->update = releaseStageProp; \
        prop->alternate = 0; \
        return; \
    } \
    if (!stageActive) \
        return

#define DRAW_GATE() \
    if (missionFlags & 1) \
        return; \
    advanceModelAnimation(&prop->model); \
    updateModelBounds(&prop->model); \
    drawModel(&prop->model, 2)

void updateStage4Gate(void *task)
{
    CHECK_GATE();
    switch (prop->phase) {
    case 0:
        DRAW_GATE();
        if (stageEventIndex == 2) {
            SET_GATE(prop, stage4GatePositions[2], -1.7104228f);
            ++prop->phase;
        }
        break;
    case 1:
        DRAW_GATE();
    }
}

void updateStage4Key(void *task)
{
    CHECK_GATE();
    switch (prop->phase) {
    case 0:
        DRAW_GATE();
        if (stageEventIndex == 2)
            ++prop->phase;
    }
}

void updateStage30Gate(void *task)
{
    CHECK_GATE();
    switch (prop->phase) {
    case 0:
        DRAW_GATE();
    }
}
#undef CHECK_GATE
#undef DRAW_GATE

// Both constructors set the alternate callback and group on the
// first task a second time after creating the second task.
void createStage4Gate()
{
    StagePropTask *door, *key;
    if (stageLayout == 1) {
        door = (StagePropTask *)createTask(updateStage4Gate, 7000, sizeof(StagePropTask), "JDOOR");
        if (door) {
            door->phase = 0;
            door->delay = 0;
            initLegacyItem(&door->model, 0, 0, 333, 1);
            SET_GATE(door, stage4GatePositions[0], 0.0f);
            door->alternate = updateStage4Gate;
            door->group = 17;
        }
        key = (StagePropTask *)createTask(updateStage4Key, 7000, sizeof(StagePropTask), "JKEY");
        if (key) {
            key->phase = 0;
            key->delay = 0;
            initLegacyItem(&key->model, 0, 0, 334, 1);
            SET_GATE(key, stage4GatePositions[1], 0.0f);
            door->alternate = updateStage4Key;
            door->group = 17;
        }
    }
}

void createStage30Gate()
{
    StagePropTask *door, *farDoor;
    door = (StagePropTask *)createTask(updateStage30Gate, 7000, sizeof(StagePropTask), "MDOOR");
    if (door) {
        door->phase = 0;
        door->delay = 0;
        initLegacyItem(&door->model, 0, 0, 483, 1);
        SET_GATE(door, stage30GatePositions[0], 0.0f);
        door->alternate = updateStage30Gate;
        door->group = 17;
    }
    farDoor = (StagePropTask *)createTask(updateStage30Gate, 7000, sizeof(StagePropTask), "MDOOR");
    if (farDoor) {
        farDoor->phase = 0;
        farDoor->delay = 0;
        initLegacyItem(&farDoor->model, 0, 0, 484, 1);
        SET_GATE(farDoor, stage30GatePositions[1], 0.0f);
        door->alternate = updateStage30Gate;
        door->group = 17;
    }
}
#undef SET_GATE
