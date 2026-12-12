#pragma once

enum GameMode {
    TitleScreen = 1,
    InMission = 3,
    SkillDemonstration = 5,
    ItemScreen = 8,
    MissionScreen = 9
};

enum TimerIndex { TotalFrames, SessionFrames, MissionFrames, UnpausedFrames };

extern unsigned short gameMode, previousGameMode;
extern unsigned gameFlags, missionFlags, timerFlags;
extern int frameTimers[4];

unsigned short getGameMode();
void setGameMode(unsigned short mode);
unsigned short changeGameMode(unsigned short mode);
unsigned short swapGameMode();
void advanceTimers(int value, int unused1, int unused2);
int initTimers();
int getTimer(int timer);
