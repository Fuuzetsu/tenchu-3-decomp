#include "audio.h"
#include "doors.h"
#include "linkage.h"
#include "model_draw.h"
#include "model_motion.h"
#include "screen.h"
#include "stage.h"

extern unsigned char *stageEffectData;

DATA_SECTION LockPlacement stage2Lock = {0, {1100, -250, -3355, 1.57079637f}};
DATA_SECTION int lockFiles[3] = {244, 245, 243};
DATA_SECTION LockPlacement stage3Locks[3] = {
    {0x251f0, {6688, -552, -7516, 0}},
    {0xf780, {6688, -552, -7516, 0}},
    {0x106c0, {17050, -600, -3920, 4.71238899f}}
};

int initStage2Lock(DoorLock *task)
{
    initLegacyItem(&task->model, (const int *)(stageEffectData + stage2Lock.offset), 0, 234, 1);
    copyVector(&task->model.position, &stage2Lock.position);
    task->model.rotation.y = task->model.position.w;
    task->model.position.w = 1.0f;
    return 1;
}

int initStage3Lock(DoorLock *task)
{
    initLegacyItem(&task->model, (const int *)(stageEffectData + stage3Locks[stageLayout].offset),
                   0, lockFiles[stageLayout], 1);
    copyVector(&task->model.position, &stage3Locks[stageLayout].position);
    task->model.rotation.y = task->model.position.w;
    task->model.position.w = 1.0f;
    return 1;
}

void releaseDoorLock(void *task)
{
    DoorLock *lock = (DoorLock *)task;
    switch (lock->phase) {
    case 0:
        releaseLegacyModel(&lock->model);
        ++lock->phase;
        break;
    default:
        destroyTask(lock);
    }
}

void updateDoorLock(void *task)
{
    DoorLock *lock = (DoorLock *)task;
    if (stageSignals & 1) {
        lock->phase = 0;
        lock->update = releaseDoorLock;
        lock->alternate = 0;
        return;
    }
    if (!lock->door->locked) {
        if (lock->played == 0.0f) {
            playEffect(3129, 0);
            lock->played = 1.0f;
        }
        return;
    }
    switch (lock->phase) {
    case 0:
        if (!lock->delay)
            ++lock->phase;
        else
            --lock->delay;
        break;
    case 1:
        lock->model.lightScale.x += 20.0f;
        if (lock->model.lightScale.x >= 200.0f) {
            lock->model.lightScale.x = 200.0f;
            ++lock->phase;
        }
        lock->model.lightScale.z = lock->model.lightScale.x;
        lock->model.lightScale.y = lock->model.lightScale.z;
        break;
    case 2:
        lock->model.lightScale.x -= 20.0f;
        if (lock->model.lightScale.x <= 128.0f) {
            lock->model.lightScale.x = 128.0f;
            if (gameFlags & Timing50Hz)
                lock->delay = 75;
            else
                lock->delay = 90;
            lock->phase = 0;
        }
        lock->model.lightScale.z = lock->model.lightScale.x;
        lock->model.lightScale.y = lock->model.lightScale.z;
    }
    animateStageModel(&lock->model, 0);
}

int animateStageModel(ModelLighting *model, int mode)
{
    advanceModelAnimation(model);
    updateModelBounds(model);
    return drawModel(model, mode);
}
