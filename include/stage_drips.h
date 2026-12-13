#pragma once

#include "game_math.h"
#include "task.h"

// Stage 4 supplies the adjacent stagePosition and previousPosition of the player.
struct DripOrigin {
    Vec4 position, previousPosition;
};

struct StageDrips : Task {
    const DripOrigin *origin;
    Vec4 position[10];
    float ground[10], speed[10];
    short delay[10], phase[10];
};

StageDrips *startStageDrips(const DripOrigin *origin);
void updateStageDrips(void *data);
void drawStageDrips(void *data);
void renderStageDrip(StageDrips *effect, int i);
