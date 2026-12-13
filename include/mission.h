#pragma once

#include "application.h"
#include "stage.h"
#include "sprite.h"

extern int titleReturn;
void resetMissionDisplay();
void beginStartup(void *data);
void returnToTitle(void *data);
void changeMissionProcess(void *data, TaskCallback next);
void resetMissionProcess(Mission *state);
void releaseMissionScene(int stage);
void loadStartupSave(void *data);
void setNextMode(signed char mode);
void loadMission(void *data);
void runMission(void *data);
void updateTitle(void *data);
void playOpening(void *data);
struct LoadingScreen;
LoadingScreen *openLoadingScreen(int *status, unsigned stage);
void resetSessionFrames();
int sessionExitRequested();
void setSessionExit(int value);
extern int sessionExit;
extern int sessionInterrupted;

struct VersusRecord {
    unsigned unknown00[3];
    unsigned char starts, firstWins, secondWins, streak, winner;
    unsigned char unknown11[3];
};

extern VersusRecord versusRecord;
struct TitleLayer;
struct TitleTask : Task {
    unsigned *choice;
    int unknown24, submenu, result;
    unsigned timeout, startTime, phase;
    float opacity, unknown40;
    unsigned short music;
    short cursor, unknown48, frames, glyphIndex, unknown4e, unknown50;
    unsigned char ready, layers;
    short unknown54;
    signed char unknown56, display, blink, lastItem, hidden, unknown5b;
    short scrollY, previous;
    unsigned char progress, unknown61[3];
    void *pages[6];
    unsigned unknown7c;
    SpritePacket sprites[18];
};

extern Loadout backupLoadouts[2];
TitleTask *startTitleMenu(int seconds, unsigned *choice);
void updateJapaneseTitle(void *data);
void updateLocalizedTitle(void *data);
void selectCharacters(void *data);
void selectMultiplayerCharacters(void *data);
void selectMission(void *data);
void showMissionPreview(void *data);
void selectMissionItems(void *data);
void updateSessionMenu(void *data);
int sessionWasInterrupted();
void setSessionInterruption(int value);
extern int returningToLobby;
void finishMission(void *data);
void playEnding(void *data);
void showCredits(void *data);
void showResults(void *data);
void showCoopResults(void *data);
void exitMission(void *data);
int saveAfterMission(Mission *state);
int missionSaveFinished(Mission *state);

void startFootprints();
void stopFootprints();
void runGameOver(void *data);
void prepareMissionMenu();
void releaseCameraControllers();

struct MissionTimer : Task {
    unsigned idleFrames, limitFrames;
    int lastInput, start;
};
extern unsigned timeLimitFlags;
void startMissionTimer(unsigned short idleSeconds, unsigned short limitSeconds);
void stopMissionTimer();
