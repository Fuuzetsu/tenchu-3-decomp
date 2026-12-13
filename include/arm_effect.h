#pragma once

#include "cut_actions.h"
#include "replay_effects.h"

struct ArmArcs {
    Vec4 point[20][8], step[20];
    float width[20][8];
    short life[20], delay[20], phase[20];
};

struct ArmSpark : Task {
    ModelLighting *model, *target;
    Vec4 center;
    short active, step, phase, life;
    ArmArcs arcs;
};

struct ArmLoops {
    Vec4 point[3][8];
    short life[3], phase[3], delay[3];
};

struct ArmStreaks {
    Vec4 center, ends[8][2], velocity[8];
    short life[8];
    unsigned char alpha[8];
    short phase, timer;
};

struct ArmEffect : Task {
    ModelLighting *model;
    float *health;
    unsigned color;
    Vec4 center, previous;
    short visible;
    ArmLoops loops;
    ArmStreaks streaks;
};

struct GuardRings {
    Vec4 corners[2][4];
    float angle[2][4];
    unsigned char alpha;
};

struct MagicGuard : Task {
    ModelLighting *model;
    Vec4 center;
    float radius;
    short visible, life;
    GuardRings rings;
};

void updateArmSpark(void *data);
void drawArmSpark(void *data);
void updateArmArcs(ArmSpark *effect, ArmArcs *bolt);
void drawArmArcs(ArmSpark *effect, ArmArcs *bolt);
void renderArmArcs(ArmSpark *effect, ArmArcs *bolt, int screen);
void renderArmPoints(ArmSpark *effect, ArmArcs *bolt, int screen);

Task *createArmEffect(ModelLighting *model, float *health);
void updateArmEffect(void *data);
void drawArmEffect(void *data);
void updateArmLoops(ArmEffect *effect, ArmLoops *loops);
void drawArmLoops(ArmEffect *effect, ArmLoops *loops);
void renderArmLoops(ArmEffect *effect, ArmLoops *loops);
void renderArmGlints(ArmEffect *effect, ArmLoops *loops, int screen);
void updateArmStreaks(ArmEffect *effect, ArmStreaks *streaks);
void drawArmStreaks(ArmEffect *effect, ArmStreaks *streaks);
void renderArmStreaks(ArmEffect *effect, ArmStreaks *streaks);

void updateMagicGuard(void *data);
void drawMagicGuard(void *data);
void updateGuardRings(MagicGuard *effect, GuardRings *rings);
void drawGuardRings(MagicGuard *effect, GuardRings *rings);
void renderGuardRings(MagicGuard *effect, GuardRings *rings);
