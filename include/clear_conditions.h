#pragma once

#include "clear_event.h"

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
