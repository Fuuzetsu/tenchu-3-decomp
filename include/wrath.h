#pragma once

#include "replay_effects.h"

struct WrathGlow {
    Vec4 position[3];
    float size[3];
    unsigned char alpha;
    short phase;
};

struct WrathArcs {
    Vec4 point[10][10], step[10];
    float width[10][10];
    short life[10], delay[10], phase[10], ready;
};

struct WrathBolts {
    Vec4 point[4][12];
    float width[4][12];
    short life[4], phase[4];
};

struct WrathSparks {
    Vec4 position[6], velocity[6];
    float size[6];
    unsigned char alpha[6];
    short life[6], phase[6];
};

struct WrathRings {
    Vec4 point[2][4];
    float angle[2][4];
    unsigned char alpha;
    short phase;
};

struct WrathPlanes {
    Vec4 center, point[4][4];
    float angle[4][4], spin[4];
    Vec4 rotation[4];
    float radius[4];
    unsigned char alpha;
    short phase;
};

struct Wrath : Task {
    Vec4 center;
    float radius;
    unsigned color;
    short life;
    WrathGlow glow;
    WrathArcs arcs;
    WrathBolts bolts;
    WrathSparks sparks;
    WrathRings rings;
    WrathPlanes planes;
};

struct WrathSmoke : Task {
    Vec4 center, position[30], velocity[30];
    float size[30];
    short tile[30];
    unsigned char alpha[30];
    short remaining[30], emission, life, phase[30];
};

extern short wrathCount;
void updateWrath(void *task);
void drawWrath(void *task);
Task *createWrathSmoke(Vec4 *position);
void updateWrathSmoke(void *task);
void drawWrathSmoke(void *task);
void renderWrathSmoke(WrathSmoke *smoke, int screen);

void updateWrathGlow(Wrath *cast, WrathGlow *glow);
void drawWrathGlow(Wrath *cast, WrathGlow *glow);
void renderWrathGlow(Wrath *cast, WrathGlow *glow);

void updateWrathArcs(Wrath *cast, WrathArcs *arcs);
void drawWrathArcs(Wrath *cast, WrathArcs *arcs);
void renderWrathArcs(Wrath *cast, WrathArcs *arcs, int screen);
void renderWrathArcsGlow(Wrath *cast, WrathArcs *arcs, int screen);

void updateWrathBolts(Wrath *cast, WrathBolts *bolts);
void drawWrathBolts(Wrath *cast, WrathBolts *bolts);
void renderWrathBolts(Wrath *cast, WrathBolts *bolts, int screen);
void renderWrathBoltsGlow(Wrath *cast, WrathBolts *bolts, int screen);

void updateWrathSparks(Wrath *cast, WrathSparks *sparks);
void drawWrathSparks(Wrath *cast, WrathSparks *sparks);
void renderWrathSparks(Wrath *cast, WrathSparks *sparks, int screen);

void updateWrathRings(Wrath *cast, WrathRings *rings);
void drawWrathRings(Wrath *cast, WrathRings *rings);
void renderWrathRings(Wrath *cast, WrathRings *rings);

void updateWrathPlanes(Wrath *cast, WrathPlanes *planes);
void drawWrathPlanes(Wrath *cast, WrathPlanes *planes);
void renderWrathPlanes(Wrath *cast, WrathPlanes *planes);
