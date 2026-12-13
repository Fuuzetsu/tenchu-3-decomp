#pragma once

#include "task.h"
#include "game_math.h"
#include "draw_packets.h"

struct Moon : Task {
    unsigned short phase;
    unsigned short unknown22;
    int diameter;
    float radius;
    int enabled;
    struct Camera *camera;
    struct ViewState *view;
    Vec4 position;
    unsigned char unknown48[0x40];
    Matrix4 transform;
    Vec4 offset;
    unsigned mask;
    int texture;
    SpritePacket sprite;
};

extern int moonActive;
void updateStage3Moon(void *task);
void updateStage13Moon(void *task);
void updateStage29Moon(void *task);
void updateStage30Moon(void *task);
void createAreaMoon(const Vec4 *offset, int texture, unsigned mask);
void updateAreaMoon(void *task);
