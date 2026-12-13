#pragma once

#include "game_math.h"
#include "task.h"

struct Steam : Task {
    Vec4 center, direction, position[40], velocity[40];
    short tile[40];
    float size[40];
    unsigned color;
    unsigned char alpha[40];
    short timer[40], phase[40], life;
};

struct LavaSpray : Task {
    Vec4 center, position[16], velocity[16];
    float angle[16], spin[16];
    short tile[16];
    float size[16];
    unsigned char alpha[16];
    short timer[16], phase[16], life;
};

struct LavaSmoke : Task {
    Vec4 center, position[50], velocity[50];
    short tile[50];
    float size[50];
    unsigned char alpha[50];
    short timer[50], phase[50];
};

struct VentTimer : Task {
    short delay;
};

extern Vec4 channelVents[16], pipeVents[17], lavaVents[10];

void startLavaEffects();
VentTimer *startChannelSteam();
VentTimer *startPipeSteam();
VentTimer *startLavaVents();
void updateChannelSteam(void *data);
void updatePipeSteam(void *data);
void updateLavaVents(void *data);

Steam *createSteam(const Vec4 *center, const Vec4 *direction, short life);
Steam *createWideSteam(const Vec4 *center, const Vec4 *direction, short life);
void updateSteam(void *data);
void updateWideSteam(void *data);
void drawSteam(void *data);
void renderSteam(Steam *effect, int screen);

LavaSpray *createLavaSpray(const Vec4 *center, short life);
void updateLavaSpray(void *data);
void drawLavaSpray(void *data);
void renderLavaSpray(LavaSpray *effect, int screen);

LavaSmoke *startLavaSmoke();
void updateLavaSmoke(void *data);
void drawLavaSmoke(void *data);
void renderLavaSmoke(LavaSmoke *effect);

struct LavaDoors : Task {
    Vec4 corners[10][4];
};

extern Vec4 lavaDoorCenters[10];
LavaDoors *startLavaDoors();
void drawLavaDoors(void *data);
void renderLavaDoors(LavaDoors *effect, int shadow);
