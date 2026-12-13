#pragma once

#include "task.h"

struct MenuSmoke : Task {
    int depth, dark;
    float x[100], y[100], dx[100], dy[100], angle[100], spin[100];
    short tile[100];
    float size[100];
    unsigned char alpha[100];
    short fadeIn[100], active[100];
    short stop, unknownDD6;
};

MenuSmoke *startMenuSmoke(int depth);
void stopMenuSmoke(MenuSmoke *smoke);
void updateMenuSmoke(void *data);
void drawMenuSmoke(void *data);
void drawMenuWisps(MenuSmoke *smoke);
