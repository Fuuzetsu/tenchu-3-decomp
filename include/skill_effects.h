#pragma once

#include "replay_effects.h"

struct RfsCharge : Task {
    ModelLighting *model;
    Vec4 center, position[10];
    float radius[10], speed[10], angle[10];
    Vec4 axis[10];
    float size[10];
    unsigned char alpha[10];
    short life, frame, phase[10];
};

struct SkillPrayer : Task {
    ModelLighting *model;
    int *action, initialAction;
    Vec4 first, second;
    short life, frame;
    unsigned char unused50[0x780];
    short phase;
};

struct SkillGlyphs : Task {
    ModelLighting *model;
    int *action, initialAction;
    Vec4 position[9];
    float size[9];
    unsigned char alpha[9];
    short remaining[9], phase[9], life, frame;
};

struct RfsDash : Task {
    ModelLighting *model;
    Vec4 previous, position[10], tail[10];
    unsigned char alpha[10];
    short life, phase;
};

struct DashDust : Task {
    ModelLighting *model;
    Vec4 first, second, position[4], velocity[4];
    short tile[4];
    float size[4];
    unsigned char alpha[4];
    short life, phase;
};

void updateRfsCharge(void *task);
void drawRfsCharge(void *task);
void renderRfsCharge(RfsCharge *charge, int screen);
void updateAfsPrayer(void *task);
Task *createRfsGlyphs(ModelLighting *model, int *action);
Task *createAfsGlyphs(ModelLighting *model, int *action);
void updateRfsGlyphs(void *task);
void updateAfsGlyphs(void *task);
void drawSkillGlyphs(void *task);
void renderSkillGlyphs(SkillGlyphs *marks, int screen);
void updateRfsDash(void *task);
void drawRfsDash(void *task);
void renderRfsDash(RfsDash *dash);
Task *createDashDust(ModelLighting *model);
void updateDashDust(void *task);
void drawDashDust(void *task);
void renderDashDust(DashDust *dust, int screen);
