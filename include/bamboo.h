#pragma once

#include "stage_props.h"

struct BambooForm : CollisionBody {
    CollisionGroup *geometry;
};

struct Bamboo {
    unsigned char *data;
    BambooForm full, shortened, stump;
    Vec4 position;
    unsigned char state, flags;
    unsigned short delay;
    int variety;
};

struct BambooPlacement {
    int offset[3];
    Vec4 position;
    int variety;
};

extern int bambooCount;
extern Bamboo bamboo[10];
extern BambooPlacement bambooPlacements[10];
extern ModelLighting bambooModels[10][3];
extern int bambooFiles[10][3];
void registerStage1Prop(CollisionGroup *geometry);
void updateBamboo();
