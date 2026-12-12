#pragma once

struct Vec4;
struct Actor;

extern Vec4 stageFocus;
extern void (*updateStageArea)(Vec4 *position);
extern int (*stageBoxQuery)(Vec4 *position);
extern int (*stageZoneCheck)();
extern unsigned short stageViewMode;
extern unsigned stage7AreaFlags;
extern signed char stage5LastArea, stage5EnteredArea, stage7CurrentArea;
extern int stageMeshReserve;

int inStageBox();
int queryStageBox(Vec4 *position);
int checkStageZone();
void updateStage(Actor *actor);
int releaseStage();
void resetStageResources();
void initStage();
void resetStage();
void resetMissionScript();
int stageScriptReleased();

int loadStage();
int loadStageScene();
int initStage0();
int initStage1();
int initStage2();
int initStage3();
int initStage4();
int initStage5();
int initStage6();
int initStage7();
int initStage8();
int initStage9();
int initStage10();
int initStage11();
int initStage12();
int initStage17();
int initStage18();
int initStage26();
int initStage29();
int initStage30();

void resetAreaDraws();
void drawSingleArea(Vec4 *position);
void drawStage12(Vec4 *position);
int startSingleArea();
int startStage12();
int startStage13();
int startStageScene(int stage);
int startStage0();
int startStage1();
int startStage2();
int startStage3();
int startStage4();
int startStage5();
int startStage6();
int startStage7();
int startStage8();
int startStage9();
int startStage17();
int startStage18();
int startStage26();
int startStage29();
int startStage30();
