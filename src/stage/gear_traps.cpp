#include "audio.h"
#include "camera_control.h"
#include "continue.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "save.h"
#include "stage.h"
#include "stage_control.h"
#include "stage_scenery.h"

struct GearTravel {
    int offset;
    Vec4 start;
    float stop, speed, extra;
    int direction;
};

DATA_SECTION Vec4 liftStops[] = {
    {1900, -2353.5f, -4700, 1}, {1900, -2050.5f, -4700, 1}
};

DATA_SECTION StageMechanism *stage7Lift = 0;
DATA_SECTION int movingGearFiles[] = {386, 386, 386, 386, 387};
DATA_SECTION GearTravel movingGears[] = {
    {190192, {1850, -3450, 250, 1}, 75, 2, 0.5f, 3},
    {190192, {1850, -3450, -650, 1}, -475, 2, 0.5f, 2},
    {190192, {2550, -4100, 250, 1}, -75, 2, 0.5f, 3},
    {190192, {2550, -4100, -950, 1}, -625, 2, 0.5f, 2},
    {172992, {3350, -4000, -350, 1}, 3025, 2, 0.5f, 1}
};

void drawStage7Lift(void *task)
{
    StageMechanism *lift = (StageMechanism *)task;
    if (!areaIsActive(&lift->model.position, 0))
        return;
    advanceModelAnimation(&lift->model);
    updateModelBounds(&lift->model);
    drawModel(&lift->model, 2);
}

void updateStage7Lift(void *task)
{
    StageMechanism *lift = (StageMechanism *)task;
    if (stageSignals & EndStage) {
        lift->phase = 0;
        lift->update = releaseStageMechanism;
        lift->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    switch (lift->phase) {
    case 0:
        if (currentArea != 32)
            break;
        if (playerActors[0]->areaLayer != 5)
            break;
        lift->cameraFinished = 0;
        setPlayerControlLock(1);
        startCameraEvent(0, 12, &lift->cameraFinished, &stage7CameraEye, 0);
        lift->geometry->flags &= ~GroupDisabled;
        lift->other->flags |= GroupDisabled;
        lift->speed = 0;
        ++lift->phase;
    case 1:
        lift->model.position.y += 2.0f + lift->speed;
        lift->speed += 1.0f;
        if (lift->model.position.y >= liftStops[1].y) {
            lift->model.position.y = FLOAT_COMPONENT(liftStops[1].y);
            shakeCamera(-1, 1, 0, &lift->model.position);
            playPositionSound(0xca2, &lift->model.position);
            ++lift->phase;
        } else
            break;
    case 2:
        if (!lift->cameraFinished)
            break;
        setPlayerControlLock(0);
        stageEffectFlags |= 0x1000;
        endCameraEvent(0);
        ++lift->phase;
    case 3:
        if (currentArea != 73)
            break;
        stageEffectFlags &= ~0x1000;
        lift->geometry->flags |= GroupDisabled;
        lift->other->flags &= ~GroupDisabled;
        lift->speed = 0;
        ++lift->phase;
    case 4:
        lift->model.position.y -= 2.0f + lift->speed;
        lift->speed += 1.0f;
        if (lift->model.position.y <= liftStops[0].y) {
            shakeCamera(-1, 1, 0, &lift->model.position);
            playPositionSound(0xca2, &lift->model.position);
            lift->model.position.y = FLOAT_COMPONENT(liftStops[0].y);
            lift->phase = 0;
        }
    }
    drawStage7Lift(task);
}

StageMechanism *createStage7Lift(CollisionGroup *geometry)
{
    StageMechanism *lift = (StageMechanism *)createTask(updateStage7Lift, 7000, sizeof(StageMechanism), "TRAPL");
    if (lift) {
        lift->phase = 0;
        lift->index = 0;
        lift->timer = 0;
        initLegacyItem(&lift->model, (int *)(stageObjectData + 0xb4f10), 0, 385, 1);
        lift->geometry = geometry;
        lift->other = 0;
        lift->geometry->flags |= GroupDisabled;
        copyVector(&lift->model.position, &liftStops[0]);
        lift->alternate = drawStage7Lift;
        lift->group = 16;
    }
    return lift;
}

void drawMovingGear(void *task)
{
    StageMechanism *gear = (StageMechanism *)task;
    advanceModelAnimation(&gear->model);
    updateModelBounds(&gear->model);
    drawModel(&gear->model, 2);
}

// The first trap consists of a pair. The second adds a crosswise
// gear. Each group shares one trigger, one camera and one damage bit.
enum GearSignals {
    PairTrigger = 0x20000, TrioTrigger = 0x40000,
    PairCamera = 0x2000000, TrioCamera = 0x4000000,
    PairCrush = 0x10000000, TrioCrush = 0x8000000
};

#define CLEAR_GEAR_SIGNALS() \
    if (gear->slot < 2) \
        stageEffectFlags &= ~(PairTrigger | PairCamera | PairCrush); \
    else \
        stageEffectFlags &= ~(TrioTrigger | TrioCamera | TrioCrush)

#define PATH movingGears[gear->slot]
#define ADVANCE_GEAR(axis, move, reached) \
    gear->model.position.axis move PATH.speed + PATH.extra; \
    if (gear->model.position.axis reached PATH.stop) { \
        gear->model.position.axis = PATH.stop; \
        ++gear->phase; \
    }

#define RETURN_GEAR(axis, move, reached) \
    gear->model.position.axis move PATH.speed + PATH.extra; \
    if (gear->model.position.axis reached PATH.start.axis) { \
        gear->model.position.axis = PATH.start.axis; \
        gear->phase = 0; \
    }

void updateMovingGear(void *task)
{
    StageMechanism *gear = (StageMechanism *)task;
    if (stageSignals & EndStage) {
        gear->phase = 0;
        gear->update = releaseStageMechanism;
        gear->alternate = 0;
        return;
    }
    if (!stageActive)
        return;
    switch (gear->phase) {
    case 0:
        if (gear->geometry)
            gear->geometry->flags |= GroupDisabled;
        if (gear->slot < 2) {
            if (!(stageEffectFlags & PairTrigger))
                break;
        } else {
            if (!(stageEffectFlags & TrioTrigger))
                break;
        }
        if (gear->geometry)
            gear->geometry->flags &= ~GroupDisabled;
        if (gear->slot < 2) {
            gear->cameraFinished = 0;
            if (stageEffectFlags & PairCamera) {
                startCameraEvent(0, 13, &gear->cameraFinished, &stage7CameraEye, 0);
                playerActors[0]->flags |= ActorRemoved;
                setPlayerControlLock(1);
            }
        } else {
            gear->cameraFinished = 0;
            if (stageEffectFlags & TrioCamera) {
                startCameraEvent(0, 14, &gear->cameraFinished, &stage7CameraEye, 0);
                playerActors[0]->flags |= ActorRemoved;
                setPlayerControlLock(1);
            }
        }
        gear->timer = 180;
        gear->speed = 0;
        ++gear->phase;
        break;
    case 1:
        switch (PATH.direction) {
        case 0: ADVANCE_GEAR(x, +=, >=); break;
        case 1: ADVANCE_GEAR(x, -=, <=); break;
        case 2: ADVANCE_GEAR(z, +=, >=); break;
        case 3: ADVANCE_GEAR(z, -=, <=);
        }
        break;
    case 2:
        if (gear->geometry) {
            playPositionSound(0xc73, &gear->model.position);
            if (gear->slot < 2) {
                if (stageEffectFlags & PairCamera)
                    shakeCamera(-1, 0, 0, &gear->model.position);
            } else {
                if (stageEffectFlags & TrioCamera)
                    shakeCamera(-1, 0, 0, &gear->model.position);
            }
        }
        ++gear->phase;
    case 3:
        if (gear->timer) {
            if (gear->slot < 2)
                stageEffectFlags |= PairCrush;
            else
                stageEffectFlags |= TrioCrush;
            if (gameSave.data.difficulty <= 0 && playerActors[0]->health == 0) {
                if (!(stageSignals & EndStage) && !(stageSignals & 16))
                    break;
                if (stageSignals & 16) {
                    gear->timer = 0;
                    CLEAR_GEAR_SIGNALS();
                    gear->phase = 4;
                    break;
                }
            }
            --gear->timer;
        } else {
            if (gear->cameraFinished) {
                endCameraEvent(0);
                break;
            }
            CLEAR_GEAR_SIGNALS();
            ++gear->phase;
        }
        break;
    case 4:
        if (gear->geometry)
            gear->geometry->flags |= GroupDisabled;
        switch (PATH.direction) {
        case 0: RETURN_GEAR(x, -=, <=); break;
        case 1: RETURN_GEAR(x, +=, >=); break;
        case 2: RETURN_GEAR(z, -=, <=); break;
        case 3: RETURN_GEAR(z, +=, >=);
        }
    }

    switch (gear->slot) {
    case 0: case 2:
        gear->model.rotation.y = wrapAngle(gear->model.rotation.y + 0.02617994f);
        break;
    default:
        gear->model.rotation.y = wrapAngle(gear->model.rotation.y + -0.02617994f);
    }
    if ((1 << stage7CurrentArea) & 0x40200) {
        advanceModelAnimation(&gear->model);
        updateModelBounds(&gear->model);
        drawModel(&gear->model, 0x802);
    }
}
#undef RETURN_GEAR
#undef ADVANCE_GEAR
#undef PATH
#undef CLEAR_GEAR_SIGNALS

#define CREATE_GEAR(index, groupPtr) \
    gear = (StageMechanism *)createTask(updateMovingGear, 7000, sizeof(StageMechanism), "KGER"); \
    gear->phase = 0; \
    gear->slot = index; \
    gear->geometry = groupPtr; \
    initLegacyItem(&gear->model, (int *)(stageObjectData + movingGears[index].offset), \
                   0, movingGearFiles[index], 1); \
    copyVector(&gear->model.position, &movingGears[index].start); \
    gear->alternate = drawMovingGear; \
    gear->group = 16

void createMovingGears(CollisionGroup *geometry)
{
    int base;
    StageMechanism *gear;
    if (geometry->index == 30)
        base = 2;
    else
        base = 0;
    geometry->flags |= GroupDisabled;
    CREATE_GEAR(base, geometry);
    CREATE_GEAR(base + 1, 0);
    if (geometry->index == 30) {
        CREATE_GEAR(base + 2, 0);
    }
}
#undef CREATE_GEAR

int handleProp7(CollisionGroup *geometry)
{
    if (geometry->index >= 0 && geometry->index <= 15) {
        createTrapdoor(geometry);
        return 1;
    }
    if (geometry->index >= 16 && geometry->index <= 25) {
        createRevolvingWall(geometry);
        return 1;
    }
    switch (geometry->index) {
    case 26: case 27:
        createStage7Gate(geometry);
        return 1;
    case 28:
        stage7Lift = createStage7Lift(geometry);
        return 1;
    case 29: case 30:
        createMovingGears(geometry);
        return 1;
    case 31:
        // The first group allocates the task before the second is seen.
        stage7Lift->other = geometry;
        return 1;
    }
    // This stage claims unrecognized groups as well.
    return 1;
}
