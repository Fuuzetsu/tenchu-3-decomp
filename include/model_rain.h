#pragma once

#include "draw_packets.h"
#include "lighting.h"
#include "task.h"

struct RainBone {
    unsigned short from, to;
};

struct RainTile {
    PacketUV corners[4];
};

struct ModelDrop {
    Vec4 position;
    unsigned char unknown10[0x1c];
    float size;
    short state, phase;
    unsigned unknown34[2], flags;
};

struct ModelRain : Task {
    unsigned short phase, count;
    unsigned unknown24;
    ModelLighting *source;
    ModelDrop *drops;
    unsigned char unknown30[0x70];
    unsigned color, unknownA4, secondColor;
    unsigned char unknownAC[0x24];
    RainTile tile;
    unsigned flags;
    unsigned char unknownE4[12];
};

extern RainBone rainBones[16];
extern RainTile rainTiles[5];

Task *createRain(int amount, ModelLighting *model);
void updateModelRain(void *task);
void drawModelRain(void *task);
void renderModelRain(ModelRain *rain, int advance);
