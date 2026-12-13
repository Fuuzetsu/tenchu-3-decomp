#pragma once

#include "game_math.h"
#include "task.h"

struct RiverCell {
    Vec4 unused00[4];
    struct { unsigned color, unused; } vertex[4];
    unsigned char unused60[32];
    struct { short u, v; } uv[4];
    unsigned texture;
    unsigned char unused94[12];
};

template<int Columns, int Rows>
struct RiverGrid {
    RiverCell cells[Columns * Rows];
    int cellCount;
    // Four slots are reserved per cell even though neighbours share points.
    Vec4 points[Columns * Rows * 4];
    int pointCount;
};

struct FallWater : Task {
    short cut, unused22;
    float scroll, fastScroll;
    unsigned char intensity;
    signed char descending;
    unsigned char delay;
    RiverGrid<18, 18> grid;
};

struct Stage26River : Task {
    float scroll, fastScroll;
    unsigned char intensity;
    signed char descending;
    unsigned char delay;
    RiverGrid<8, 22> grid;
};

struct RiverEdge : Task {
    float scroll, fastScroll;
    unsigned char intensity;
    signed char descending;
    unsigned char delay;
    RiverGrid<8, 4> grid;
};

void createStage26FallWater();
void initFallWater(void *data);
void updateFallWater(void *data);
void drawFallWater(void *data);
void renderFallWater(FallWater *water, int screen);

void createStage26River();
void initStage26River(void *data);
void updateStage26River(void *data);
void drawStage26River(void *data);
void renderStage26River(Stage26River *water, int screen);

void createRiverEdge();
void initRiverEdge(void *data);
void updateRiverEdge(void *data);
void drawRiverEdge(void *data);
void renderRiverEdge(RiverEdge *water, int screen);

struct RiverLip : Task {
    float scroll;
    RiverGrid<6, 1> grid;
};

void createRiverLip();
void initRiverLip(void *data);
void updateRiverLip(void *data);
void drawRiverLip(void *data);
void renderRiverLip(RiverLip *water, int screen);

void createFallSmoke();
void createRiverSplash(const Vec4 *position);

struct FallSmoke : Task {
    int frame;
    Vec4 position[32];
    short life[32], delay;
    signed char tile[32];
    Vec4 foam[48];
    short foamLife[48], foamDelay;
    float size[48];
};

struct RiverSplash : Task {
    Vec4 origin;
    Vec4 position[8], velocity[8];
    unsigned char life[8], delay;
    Vec4 surface[4];
    float drift[8];
    unsigned char ringLife[4], ringDelay;
};

void updateFallSmoke(void *data);
void drawFallSmoke(void *data);
void renderFallSmoke(FallSmoke *effect, int screen);
void updateRiverSplash(void *data);
void drawRiverSplash(void *data);
void renderRiverSplash(RiverSplash *effect, int screen);
