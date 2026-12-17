#pragma once

#include "attachment.h"

struct MuramasaFire {
    Vec4 position[32], velocity[32];
    float angle[32], spin[32], radius[32];
    unsigned char alpha[32];
    short tile[32], life[32], phase[32];
};

struct MuramasaHaze {
    Vec4 position[16];
    float radius[16];
    Vec4 velocity[16];
    short life[16], phase[16];
};

struct Muramasa : Task {
    EquipmentAttachment *item;
    Vec4 base, reach, secondBase, secondReach;
    MuramasaFire fire;
    MuramasaHaze haze;
};

Muramasa *createMuramasa(EquipmentAttachment *item);
void updateMuramasa(void *data);
void drawMuramasa(void *data);
void updateMuramasaFire(Muramasa *blade, MuramasaFire *fire);
void updateMuramasaHaze(Muramasa *blade, MuramasaHaze *mist);
void drawMuramasaFire(Muramasa *blade, MuramasaFire *fire);
void drawMuramasaHaze(Muramasa *blade, MuramasaHaze *mist);
void renderMuramasaFire(Muramasa *blade, MuramasaFire *fire, int view);
void renderMuramasaHaze(Muramasa *blade, MuramasaHaze *mist, int view);
