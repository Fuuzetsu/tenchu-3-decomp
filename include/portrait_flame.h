#pragma once

#include "game_math.h"
#include "task.h"

// Shared by the single-player and multiplayer character selectors.
struct PortraitFlame : Task {
    Vec4 origin;
    Vec4 position[500], velocity[500];
    float angle[500], spin[500], size[500];
    unsigned char alpha[500];
    short tile[500], active[500], life[500];
    short burst, unknown63ce;
    unsigned color;
    float width;
    int count;
};

PortraitFlame *startPortraitFlame(const Vec4 *origin, float width, int count);
void updatePortraitFlame(void *data);
void drawPortraitFlame(void *data);
void drawPortraitParticle(PortraitFlame *flame, int index);

PortraitFlame *startPortraitHaze(const Vec4 *origin, float width, int count);
void updatePortraitHaze(void *data);
void drawPortraitHaze(void *data);
void drawHazeParticle(PortraitFlame *flame, int index);
