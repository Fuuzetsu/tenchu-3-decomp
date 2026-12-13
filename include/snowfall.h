#pragma once

#include "game_math.h"
#include "task.h"

struct SnowShelter {
    float minX, maxX, minY, maxY, minZ, maxZ;
};

extern SnowShelter snowShelters[10];

struct Snowflakes {
    Vec4 position[120];
    float speed[120], size[120];
    short tile[120];
    unsigned char alpha[120];
    short age[120], phase[120];
};

struct SnowMist {
    Vec4 position[20], velocity[20];
    float size[20];
    unsigned char alpha[20];
    short age[20], phase[20];
};

struct SnowPoints {
    Vec4 position[70], velocity[70];
    unsigned char alpha[70];
    short timer[70], phase[70];
};

struct Snowfall : Task {
    Vec4 center;
    Snowflakes flakes;
    SnowMist mist;
    SnowPoints points;
};

struct HazeParticles {
    Vec4 position[32], velocity[32];
    short tile[32];
    float size[32];
    unsigned char alpha[32];
    short timer[32], phase[32];
};

struct StageHaze : Task {
    Vec4 center;
    HazeParticles particles;
};

int snowRegion(const Vec4 *point);
int allowSnowfall(const Vec4 *center);
Snowfall *startSnowfall();
void updateSnowfall(void *data);
void drawSnowfall(void *data);
void updateSnowflakes(Snowfall *snow, Snowflakes *layer);
void drawSnowflakes(Snowfall *snow, Snowflakes *layer);
void renderSnowflakes(Snowfall *snow, Snowflakes *layer);
void updateSnowMist(Snowfall *snow, SnowMist *layer);
void drawSnowMist(Snowfall *snow, SnowMist *layer);
void renderSnowMist(Snowfall *snow, SnowMist *layer);
void updateSnowPoints(Snowfall *snow, SnowPoints *layer);
void drawSnowPoints(Snowfall *snow, SnowPoints *layer);
void renderSnowPoints(Snowfall *snow, SnowPoints *layer);

StageHaze *startStageHaze();
void updateStageHaze(void *data);
void drawStageHaze(void *data);
void updateHazeParticles(StageHaze *effect, HazeParticles *layer);
void drawHazeParticles(StageHaze *effect, HazeParticles *layer);
void renderHazeParticles(StageHaze *effect, HazeParticles *layer);
