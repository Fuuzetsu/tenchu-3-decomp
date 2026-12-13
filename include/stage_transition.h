#pragma once

#include "area_loading.h"
#include "fade.h"
#include "game_math.h"

struct StageIntro {
    int fade, frames;
    FadeMode mode;
    unsigned short track, music;
};

struct AreaReplacement {
    int count;
    AreaGeometry *areas;
};

struct HeightReplacement {
    int offset, bytes, slot;
};

struct HeightChange {
    int count;
    HeightReplacement *replacements;
};

enum {
    AreaFadePending = 0x1000,
    ReplacingStageData = 0x2000,
    ReplaceStageHeights = 0x4000,
    ReplaceStageAreas = 0x8000
};

extern StageIntro missionIntros[10][3], bonusIntros[2][3], otherIntros[19];
extern unsigned short stageEventFlags;
int startStageIntro(int step);
int replaceStageAreas(AreaReplacement *change);
int replaceStageHeights(HeightChange *change);
int finishAreaTransition();
void relocatePlayer(const Vec4 *destination, int fade, int resetCamera);

extern AreaReplacement stage0AreaChanges[4];
extern HeightChange stage0HeightChanges[4];
extern AreaReplacement stage0AlternateAreaChanges[1];
extern AreaReplacement stage1AreaChanges[1];
extern AreaReplacement stage2AreaChanges[3];
extern AreaReplacement stage3AreaChanges[3];
extern AreaReplacement stage5AreaChanges[1];
extern AreaReplacement stage6AreaChanges[4];
extern AreaReplacement stage7AreaChanges[2];
extern AreaReplacement stage8AreaChanges[1];
extern AreaReplacement stage9AreaChanges[1];
extern AreaReplacement stage17AreaChanges[1];
extern AreaReplacement stage29AreaChanges[2];
extern Vec4 stage0Arrivals[8];
extern Vec4 stage2Arrivals[2];
extern Vec4 stage9Arrivals[1];
extern Vec4 stage17Arrivals[1];
void relocateStage0Player();

extern unsigned short areaFadeFrames, areaChangeIndex;
int beginAreaTransition(int frames, unsigned short index, unsigned short flags);
int beginGatedAreaTransition(int frames, unsigned short index, unsigned short flags);
