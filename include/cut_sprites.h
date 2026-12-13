#pragma once

#include "attachment.h"
#include "cut_commands.h"

template <int Count>
struct CutSprites {
    Vec4 position[Count], velocity[Count];
    short tile[Count];
    float radius[Count];
    unsigned char alpha[Count];
    short life[Count], phase[Count];
};

struct MothFlash : Task {
    ModelLighting *model;
    short joint;
    CutSprites<8> sprites;
    short cut;
};

struct CutDust : Task {
    Vec4 center;
    CutSprites<60> sprites;
    short time;
};

struct DarkAura : Task {
    ModelLighting *model;
    Vec4 center;
    CutSprites<32> sprites;
    short time;
};

struct HeadFlame : Task {
    ModelLighting *model;
    short joint;
    Vec4 center;
    // The timer follows phase without the trailing alignment of CutSprites.
    Vec4 position[30], velocity[30];
    short tile[30];
    float radius[30];
    unsigned char alpha[30];
    short life[30], phase[30], time;
};

struct Curse : Task {
    EquipmentAttachment *item;
    Vec4 span, base;
    short unknown44, time;
    CutSprites<32> sprites;
};

void updateMothFlash(void *data);
void updateCutDust(void *data);
void updateDarkAura(void *data);
void updateHeadFlame(void *data);
void updateCurse(void *data);
void stepCurse(Curse *effect, CutSprites<32> *sprites);
void drawMothFlash(void *data);
void drawCutDust(void *data);
void drawDarkAura(void *data);
void drawHeadFlame(void *data);
void drawCurse(void *data);
