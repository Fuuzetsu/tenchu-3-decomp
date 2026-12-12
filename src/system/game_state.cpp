#include "game_state.h"
#include "linkage.h"
#include "screen.h"

DATA_SECTION unsigned short gameMode = 0;
DATA_SECTION unsigned short previousGameMode = 0;
DATA_SECTION unsigned gameFlags = 0;
DATA_SECTION unsigned missionFlags = 0;
DATA_SECTION unsigned timerFlags = 0;
DATA_SECTION int frameTimers[4] = {};
DATA_SECTION int timerValue = 0;

void advanceTimers(int value, int unused1, int unused2)
{
    timerValue = value;
    ++frameTimers[TotalFrames];
    ++frameTimers[SessionFrames];
    if (!(gameFlags & GamePaused)) {
        ++frameTimers[UnpausedFrames];
        if (!(timerFlags & 1))
            ++frameTimers[MissionFrames];
    }
}

int initTimers()
{
    short lines = 262;
    timerValue = 0;
    frameTimers[TotalFrames] = 0;
    frameTimers[SessionFrames] = 0;
    frameTimers[UnpausedFrames] = 0;
    return 0;
}

int getTimer(int timer)
{
    return frameTimers[timer];
}

void setGameMode(unsigned short mode)
{
    if (gameMode == 13)
        return;
    previousGameMode = mode;
    gameMode = previousGameMode;
}

unsigned short changeGameMode(unsigned short mode)
{
    if (gameMode == 12)
        return 12;
    if (gameMode == 13)
        return 13;
    previousGameMode = gameMode;
    gameMode = mode;
    return previousGameMode;
}

unsigned short swapGameMode()
{
    if (gameMode == 12)
        return 12;
    if (gameMode == 13)
        return 13;
    unsigned short old = gameMode;
    gameMode = previousGameMode;
    previousGameMode = old;
    return getGameMode();
}

unsigned short getGameMode()
{
    return gameMode;
}
