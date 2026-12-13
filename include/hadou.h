#pragma once

#include "replay_effects.h"

struct HadouShell {
    float radius;
    Vec4 center[3];
    float size[3];
    unsigned char alpha;
    short timer, phase;
};

struct HadouArcs {
    Vec4 point[4][8], rotation[4];
    float angle[4], unusedAngle[4], width[4][8];
    short life[4], delay[4], phase[4];
};

struct Hadou : Task {
    Vec4 *source;
    Vec4 center, previous;
    float radius;
    short released, life;
    HadouShell core, halo;
    HadouArcs arcs;
    unsigned char id;
};

void releaseHadou(Hadou *effect);
void updateHadou(void *data);
void drawHadou(void *data);
void updateHadouCore(Hadou *effect, HadouShell *shell);
void updateHadouHalo(Hadou *effect, HadouShell *shell);
void drawHadouShell(Hadou *effect, HadouShell *shell, int outer);
void renderHadouShell(Hadou *effect, HadouShell *shell, int screen, int outer);
void updateHadouArcs(Hadou *effect, HadouArcs *bolt);
void drawHadouArcs(Hadou *effect, HadouArcs *bolt);
void renderHadouArcs(Hadou *effect, HadouArcs *bolt, int screen);
