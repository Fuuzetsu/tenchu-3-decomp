#pragma once

#include "draw_packets.h"
#include "task.h"

enum { CreditPages = 17, CreditScrollFrames = 13950 };

struct Credits : Task {
    unsigned short phase, unknown22;
    unsigned startFrame;
    int unknown28, unknown2c;
    unsigned *finished;
    unsigned char unknown34[0x44];
    int unknown78;
    signed char unknown7c, eventMode;
    short unknown7e;
    float speed;
    TexturedPoint pages[CreditPages][4];
};

Credits *startCredits(unsigned *finished, int mode);
void updateCredits(void *data);
