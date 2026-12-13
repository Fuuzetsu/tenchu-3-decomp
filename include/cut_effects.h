#pragma once

#include "task.h"

struct CutEffects : Task {
    signed char event;
    short cut, frame;
    short unknown26;
};

#define CUT_EFFECTS(n) \
    void startStage##n##Cuts(); \
    void updateStage##n##Cuts(void *task)
CUT_EFFECTS(0);
CUT_EFFECTS(1);
CUT_EFFECTS(3);
CUT_EFFECTS(4);
CUT_EFFECTS(5);
CUT_EFFECTS(6);
CUT_EFFECTS(7);
CUT_EFFECTS(8);
CUT_EFFECTS(9);
CUT_EFFECTS(16);
CUT_EFFECTS(26);
CUT_EFFECTS(30);
#undef CUT_EFFECTS

void startStage2Cuts();
void startStage29Cuts();
void trackCutTime(void *task);
