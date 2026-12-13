#pragma once

#include "game_math.h"
#include "task.h"

struct OfudaSmoke {
    Vec4 position[32], velocity[32];
    float angle[32], spin[32];
    short tile[32];
    float size[32];
    unsigned char alpha[32];
    short life[32], duration[32], phase[32];
};

struct FallingOfuda : Task {
    Vec4 position;
    short mode;
    Vec4 corners[4], velocity, direction, turn;
    unsigned char alpha;
    short life, phase;
    OfudaSmoke smoke;
};

Task *createOfudaEnd(Vec4 *position, short mode);
void updateOfudaEnd(void *task);
void drawOfudaEnd(void *task);
void renderOfudaEnd(FallingOfuda *ofuda);
void updateOfudaSmoke(FallingOfuda *ofuda, OfudaSmoke *smoke);
void renderOfudaSmoke(FallingOfuda *ofuda, OfudaSmoke *smoke, int screen);
