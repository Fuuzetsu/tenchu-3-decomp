#pragma once

#include "application.h"
#include "stage.h"

extern int titleReturn;
void resetMissionDisplay();
void beginStartup(void *data);
void returnToTitle(void *data);
void changeMissionProcess(void *data, TaskCallback next);
void resetMissionProcess(Mission *state);
void releaseMissionScene();
void loadStartupSave(void *data);
void setNextMode(signed char mode);
void loadMission(void *data);
void runMission(void *data);
void updateTitle(void *data);
void playOpening(void *data);
void openLoadingScreen(int *status, int stage);
void resetSessionFrames();
extern int sessionInterrupted;
