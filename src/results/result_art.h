#pragma once

#include "archive.h"
#include "sprite.h"

struct ResultGroup {
    unsigned offset, length;
};

// The first eleven groups are stage specific. The two extremes
// of the rank scale each have their own scene instead.
enum ResultScene { MasterScene = 11, MonzenScene = 12 };
extern const char *resultPaths[6];
extern ResultGroup resultGroups[6][3][13];
extern int resultTextureCounts[3][5];
extern ArchiveEntry stageResults[6][3][11][19];
extern ArchiveEntry masterResults[7][3][14];
extern ArchiveEntry monzenResults[6][3][12];
extern SpriteLayout resultLabels[17], rankLabels[5], tesshuRankLabels[5];

extern SpriteLayout rewardLabels[13], moneyLabels[15], masterItemLabels[60][2];
extern SpriteLayout tesshuBackdrop[3], stageBackdrop[16], masterBackdrop;
