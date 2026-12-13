#pragma once

#include "stage.h"

struct JointCloud {
    Vec4 position[8], velocity[8];
    short tile[8];
    float size[8];
    unsigned char alpha[8];
    short timer[8], phase[8];
};

struct DeathBeam {
    Vec4 top, bottom;
    float width;
    short alpha, timer, phase;
};

struct DeathAura : Task {
    ModelLighting *model;
    Vec4 center[16];
    short remaining[16], life;
    JointCloud smoke[16];
    DeathBeam beam;
};

// The near pass reads eight slots from each array. Motion only fills
// four. The last four draw slots read the following fields in the group.
struct VanishEmbers {
    union {
        struct {
            Vec4 origin[4], velocity[4];
            short atlas[4];
            float radius[4];
            unsigned char opacity[4];
            short life[4], phase[4];
        };
        Vec4 position[8];
        struct { unsigned char beforeTile[0x80]; short tile[8]; };
        struct { unsigned char beforeSize[0x88]; float size[8]; };
        struct { unsigned char beforeAlpha[0x98]; unsigned char alpha[8]; };
        struct { unsigned char beforeTimer[0x9c]; short timer[8]; };
    };
};

struct Vanish : Task {
    ModelLighting *model;
    short count;
    Vec4 center[16];
    short remaining[16], life;
    JointCloud smoke[16];
    VanishEmbers embers[32];
};

extern short vanishJoints[16], vanishDuration[16], deathAuraDuration[16];

Task *createDeathAura(ModelLighting *model);
void updateDeathAura(void *data);
void drawDeathAura(void *data);
void updateDeathSmoke(DeathAura *effect, JointCloud *layer, int index);
void drawDeathSmoke(DeathAura *effect, JointCloud *layer, int index);
void renderDeathSmoke(DeathAura *effect, JointCloud *layer, int index, int screen);
void updateDeathBeam(DeathAura *effect, DeathBeam *beam);
void drawDeathBeam(DeathAura *effect, DeathBeam *beam);
void renderDeathBeam(DeathAura *effect, DeathBeam *beam, int screen);

Task *createVanish(ModelLighting *model);
void updateVanish(void *data);
void drawVanish(void *data);
void updateVanishSmoke(Vanish *effect, JointCloud *layer, int index);
void drawVanishSmoke(Vanish *effect, JointCloud *layer, int index);
void renderVanishSmoke(Vanish *effect, JointCloud *layer, int index, int screen);
void updateVanishEmbers(Vanish *effect, VanishEmbers *layer, int index);
void drawVanishEmbers(Vanish *effect, VanishEmbers *layer, int index);
void renderVanishEmbers(Vanish *effect, VanishEmbers *layer, int screen);

void createDarkSpout(Vec4 *center);
void createJointFlash(ModelLighting *model, int joint, Vec4 *direction, int option);
