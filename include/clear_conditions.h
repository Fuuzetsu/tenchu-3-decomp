#pragma once

#include "clear_event.h"

enum { TargetDefeated = 0x8000 };

int clearPlayerAlive();
Actor *findClearActor(int model);
int enterClearEvent(Actor *actor);

void clearStage1Layout0(ClearEvent *event);
void clearStage1Layout1(ClearEvent *event);
void clearStage2Layout1(ClearEvent *event);
void clearStage2Layout2(ClearEvent *event);
void clearStage3Layout2(ClearEvent *event);
void clearStage4Layout1(ClearEvent *event);
void clearStage4Layout2(ClearEvent *event);
void clearStage5Layout1(ClearEvent *event);
void clearStage5Layout2(ClearEvent *event);
void clearStage6Layout1(ClearEvent *event);
void clearStage6Layout2(ClearEvent *event);
void clearStage7Layout0(ClearEvent *event);
void clearStage8Layout0(ClearEvent *event);
void clearStage8Layout1(ClearEvent *event);
void clearStage17(ClearEvent *event);

void clearStage0Layout1(ClearEvent *event);
void clearStage0Layout2(ClearEvent *event);
void clearStage2Layout0(ClearEvent *event);
int checkStage3Defeats();
void clearStage3Layout0(ClearEvent *event);
void clearStage3Layout1(ClearEvent *event);
void clearStage4Layout0(ClearEvent *event);
void clearStage6Layout0(ClearEvent *event);
void clearStage9Layout0(ClearEvent *event);
void clearStage9Layout1(ClearEvent *event);

void drawClearTime(int frames);
void drawStage7Timer(void *data);
void clearStage7Layout1(ClearEvent *event);
void clearStage26(ClearEvent *event);

struct WaveLight : Task {
    Actor *actor;
    short elapsed;
    short *active;
};

void updateWaveLight(void *data);
void clearStage5Layout0(ClearEvent *event);

int stage29DefeatPending();
void clearStage29Layout0(ClearEvent *event);
void clearStage29Layout1(ClearEvent *event);
void clearStage29Layout2(ClearEvent *event);
void clearStage30Layout0(ClearEvent *event);
void clearStage30Layout1(ClearEvent *event);
void clearStage30Layout2(ClearEvent *event);

struct ClearCondition {
    void (*update)(ClearEvent *event);
    TaskCallback draw;
    ClearZone *zone;
};

extern ClearCondition guestConditions[6];

void clearStage0Layout0(ClearEvent *event);
void clearVersus(ClearEvent *event);
void drawVersusTimer(void *data);
void drawVersusTime(int frames, int first, int second, int flash);
void clearStage16(ClearEvent *event);
void clearStage28(ClearEvent *event);
void clearStage20(ClearEvent *event);
void clearStage21(ClearEvent *event);
void clearStage22(ClearEvent *event);
void clearStage23(ClearEvent *event);
void clearStage24(ClearEvent *event);
void clearStage25(ClearEvent *event);
void drawStage20Status(void *data);
void drawStage22Status(void *data);
void drawStage23Status(void *data);
void clearGuest(ClearEvent *event);
void clearStage21Guest(ClearEvent *event);
int coopDefeatMask(ClearEvent *event);
int allStageActorsDown();
