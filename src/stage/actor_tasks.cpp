#include "linkage.h"
#include "screen.h"
#include "stage.h"

struct DeathManager : Task {
    Actor *actors[16];
    short index;
};

struct NegativeTask : Task {
    Actor *actor;
    int action, frames;
    unsigned short flags, unknown2e;
    short player;
};

enum NegativeFlags {
    NegativeActive = 1, NegativePause = 2, NegativeIndefinite = 4
};

enum { DeathTracked = 0x40000000 };

DATA_SECTION unsigned stageSignals = 0;
DATA_SECTION short actorPauseCount = 0;
DATA_SECTION DeathManager *deathManager = 0;
DATA_SECTION NegativeTask *negativeTasks[2] = {};

void pauseActors()
{
    if (!actorPauseCount++)
        setActorSuspension(1);
}

void resumeActors()
{
    if (!--actorPauseCount)
        setActorSuspension(0);
}

short actorPauses()
{
    return actorPauseCount;
}

int deathSlotActive(Actor *actor)
{
    if (actor->flags & DeathTracked) {
        if (actor->stateFlags & 0x200)
            return 1;
        if (deathManager && deathManager->actors[deathManager->index] == actor)
            return 1;
    }
    return 0;
}

void trackDeath(Actor *actor)
{
    int i;
    if (deathManager) {
        for (i = 0; i < 16; ++i) {
            if (!deathManager->actors[i]) {
                deathManager->actors[i] = actor;
                actor->flags |= DeathTracked;
                break;
            }
        }
    }
}

void updateDeathManager(void *data)
{
    DeathManager *task = (DeathManager *)data;
    if (stageSignals & EndStage) {
        deathManager = 0;
        destroyTask((Task *)data);
        return;
    }
    ++task->index;
    if (task->index >= 16)
        task->index = 0;
}

void endDeathManager(void *data)
{
    if (stageSignals & EndStage) {
        deathManager = 0;
        destroyTask((Task *)data);
    }
}

Task *createDeathManager()
{
    int i;
    deathManager = (DeathManager *)createTask(updateDeathManager, 150, sizeof(DeathManager), "DeadM");
    if (deathManager) {
        for (i = 0; i < 16; ++i)
            deathManager->actors[i] = 0;
        deathManager->index = 0;
        deathManager->alternate = endDeathManager;
    }
    return deathManager;
}

void startNegative(Actor *actor, unsigned short pause, int frames)
{
    int player = actor->playerIndex == 1 ? 1 : 0;
    if (negativeTasks[player] && !(negativeTasks[player]->flags & NegativeActive)) {
        negativeTasks[player]->actor = actor;
        negativeTasks[player]->action = actor->action;
        negativeTasks[player]->flags |= NegativeActive;
        negativeTasks[player]->frames = frames;
        enableRamp(player);
        if (pause) {
            if (!(gameFlags & SplitScreen))
                pauseActors();
            negativeTasks[player]->flags |= NegativePause;
        } else {
            negativeTasks[player]->group = 17;
        }
        if (frames < 0) {
            negativeTasks[player]->flags |= NegativeIndefinite;
            negativeTasks[player]->frames = 10000;
        }
    }
}

void stopNegative(int player)
{
    disableRamp(player);
    if (negativeTasks[player]) {
        negativeTasks[player]->group = 3;
        negativeTasks[player]->flags &= ~(NegativeActive | NegativeIndefinite);
        if (negativeTasks[player]->flags & NegativePause) {
            negativeTasks[player]->flags &= ~NegativePause;
            if (!(gameFlags & SplitScreen))
                resumeActors();
        }
    }
}

void updateNegative(void *data)
{
    NegativeTask *task = (NegativeTask *)data;
    if (stageSignals & EndStage) {
        stopNegative(task->player);
        destroyTask((Task *)data);
        negativeTasks[task->player] = 0;
        return;
    }
    if (task->flags & NegativeActive) {
        if (task->frames <= 0 || task->actor->action != task->action)
            stopNegative(task->player);
        if (!(negativeTasks[task->player]->flags & NegativeIndefinite))
            --task->frames;
    }
}

void endNegative(void *data)
{
    NegativeTask *task = (NegativeTask *)data;
    if (stageSignals & EndStage) {
        stopNegative(task->player);
        destroyTask((Task *)data);
        negativeTasks[task->player] = 0;
    }
}

Task *createNegative(int player)
{
    // The allocation request uses pointer size. The pool rounds up to a block.
    negativeTasks[player] = (NegativeTask *)createTask(updateNegative, 150, sizeof(NegativeTask *), "NEGATE");
    if (negativeTasks[player]) {
        negativeTasks[player]->group = 3;
        negativeTasks[player]->alternate = endNegative;
        negativeTasks[player]->actor = 0;
        negativeTasks[player]->action = 0;
        negativeTasks[player]->flags = 0;
        negativeTasks[player]->unknown2e = 0;
        negativeTasks[player]->player = (short)player;
    }
    return negativeTasks[player];
}
