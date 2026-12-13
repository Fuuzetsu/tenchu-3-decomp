#pragma once

#include "item_actions.h"

struct StagePickup {
    int code;
    float x, y, z;
};

struct StageBundle {
    unsigned short code;
    short count;
    float x, y, z;
};

struct StagePickupList {
    int count;
    StagePickup *entries;
};

struct StageBundleList {
    int count;
    StageBundle *entries;
};

extern StagePickupList pickupLists[127];
extern StageBundleList bundleLists[127];
extern unsigned short bundleChoices[28][5], secondChoices[10][5], thirdChoices[10][5];
extern unsigned short lateBundleChoices[3][5], lateSecondChoices[3][5], lateThirdChoices[3][5];
WorldItem *startStageItems();
void loadStageItems(void *data);
WorldItem *spawnStagePickup(const Vec4 *position, int category);
WorldItem *spawnBundle(const Vec4 *position, unsigned short code, short count);
void setupStagePickup(void *data);
WorldItem *scatterLoadout(int player);
void dropLoadout(void *data);
WorldItem *spawnEquipment(ActorAttachment *equipment, const Vec4 *position, int category);
void updateEquipment(void *data);
